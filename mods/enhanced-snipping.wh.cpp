// ==WindhawkMod==
// @id              enhanced-snipping
// @name            Enhanced Snipping
// @description     Modern freeze-frame snipping, Excalidraw-style vector sketch (shapes, smart arrows, rotation, labels, blur, step badges), Pin to Screen, native WinRT OCR, Eyedropper, and optional MP4 Screen Recorder
// @version         1.2027.0201
// @author          Ashix
// @github          https://github.com/k-ashix
// @twitter         https://x.com/k_ashix
// @donateUrl       https://ko-fi.com/kashix
// @license         MIT
// @include         windhawk-mod-uiaccess.exe
// @include         windhawk-mod.exe
// @include         windhawk.exe
// @compilerOptions -luser32 -lshell32 -lkernel32 -lgdi32 -ld2d1 -ldwrite -lwindowscodecs -lole32 -luuid -ladvapi32 -ldwmapi -lmfplat -lmfreadwrite -lmfuuid -lcomdlg32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Enhanced Snipping

Modern OLED-black capture, Excalidraw-style vector annotation, native WinRT OCR, Pin to Screen, Eyedropper, and MP4 Screen Recorder.

## Features

- **Zero-Flash Capture & Sketch**: Rectangle, Circle, Window, Full Screen, and Freeform capture with smooth Sketchy | Clean shapes, smart arrows, rotation, and bound labels.
- **Pre-Capture Intro Hints**: Subtle OLED-themed drag demos alternate base | Shift shapes in Pre-Capture, with a compact Color Picker hint pill; auto-skips on Low-Tier.
- **Full Inline Text & Step Callouts**: Click to place auto-fitting text or numbered `1, 2, 3...` badges with full arrow-key cursor navigation and paste.
- **Smart Blur & Upgraded Native OCR**: 3-pass Gaussian | Mosaic redaction and WIC HighQualityCubic WinRT OCR with hybrid dark | light dual-pass, junk filtering, and Clean | Code | Table | Raw modes.
- **Pin to Screen & Beautify Export**: Float rounded-corner reference snips with scroll zoom | opacity, or export studio-framed cards with drop shadows.
- **Built-In H.264 | AAC Screen Recorder**: 3-second countdown, capture-excluded `HH:MM:SS` bar, `Ctrl+Move` live laser, fail-closed Privacy Blur with unblur, and mod-owned `WhSnipRec_` cleanup.
- **UIAccess Note**: Uses `windhawk-mod-uiaccess.exe` to overlay elevated windows (requires standard Windhawk service install or elevated portable daemon; falls back automatically).

## Launch Gestures

| Icon | Shortcut | Action |
|---|---|---|
| 📷 | `PrintScreen` \| `Win+Shift+S` | Open Capture & Sketch Overlay |
| 🔤 | `PrintScreen` ×2 \| `Win+Shift+T` | Open OCR Text Extractor (auto-copies text) |
| 🎥 | `PrintScreen` *(Long-press)* \| `Win+Shift+R` | Open Screen Recorder (built-in MP4 or native) |
| 🎨 | `C + PrintScreen` *(configurable chord)* | Open Eyedropper Color Picker Loupe |

## Tools & Editing Shortcuts

| Icon | Shortcut | Action |
|---|---|---|
| ✋ | `1` \| `V` | Select \| Move shape or drag empty canvas for Lasso group |
| 🔴 | `0` \| `Q` | Crimson Laser (`Ctrl+Shift+L` \| Recording Bar \| `Hold Ctrl+Move` during recording) |
| ⬜ | `2` \| `R`, `3` \| `O`, `D` | Rectangle, Ellipse, or Diamond (`Shift` = equal, top handle rotates) |
| ↗️ | `4` \| `A`, `5` \| `L` | Smart Straight \| Curved \| Elbow \| Double-Ended Arrow or Line |
| ✏️ | `6` \| `P`, `7` \| `H` | Smooth Freehand Pen or overlap-safe Translucent Highlighter |
| 🔤 | `8` \| `T`, `N` | Text & Step Callout `1, 2, 3...` (`Shift+Click` resets to `1`) |
| 🌫️ | `B` | Gaussian \| Mosaic Blur (`Scroll` adjusts intensity, auto-blurs sensitive text) |
| 🧹 | `9` \| `E` | Object \| Stroke-Split Eraser with gliding Auto-Erase |
| 🏷️ | `Enter` \| Double-Click | Edit bound label (`← → ↑ ↓`, `Home` \| `End`, `Del`, `Ctrl+A`, `Ctrl+V`) |
| 🧭 | `← ↑ → ↓` \| `Shift + Arrows` | Nudge selected shape or Lasso group by `1px` \| `10px` |
| 📚 | `Ctrl+[` \| `Ctrl+]` \| `Ctrl+D` | Send backward \| Bring forward (Z-order) \| Duplicate selection |
| 🎚️ | `Scroll` \| `Ctrl + Scroll` | Adjust stroke width (or Blur intensity) \| Adjust opacity |
| 📌 | `Ctrl+P` | Pin cropped screenshot to screen (`Scroll` zoom, `Ctrl+Scroll` opacity) |
| 📋 | `Ctrl+C` \| `Shift+Ctrl+C` \| `Ctrl+S` | Copy image \| Copy Beautify Card \| Save PNG or JPG |
| ↩️ | `Ctrl+Z` \| `Ctrl+Y` | Undo \| Redo |
| 👁️ | `Tab` \| `F6` \| `Esc` | Toggle toolbar \| Keyboard focus toolbar \| Dismiss flyout or close |
| ✨ | `Ctrl+Shift+L` | Toggle Live Recording Laser ON \| OFF (always click-through during recording) |

## Credits

- Sketchy geometry, arrow handles, and live annotation workflow inspired by **Excalidraw** (Rough.js), **DrawPen**, and **Snipaste**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- toolbarTools:
  - showLaser: true
    $name: Show Laser
  - showRectangle: true
    $name: Show Rectangle
  - showEllipse: true
    $name: Show Ellipse (in More Tools)
  - showDiamond: true
    $name: Show Diamond
  - showArrow: true
    $name: Show Arrow
  - showLine: true
    $name: Show Line (in More Tools)
  - showPen: true
    $name: Show Pen
  - showHighlighter: true
    $name: Show Highlighter
  - showText: true
    $name: Show Text
  - showBlur: true
    $name: Show Blur
  - showStepBadge: true
    $name: Show Step Callouts (1, 2, 3...)
  - showEraser: true
    $name: Show Eraser
  $name: Toolbar Tools
- toolbarActions:
  - showFullScreen: true
    $name: Show Full Screen Button
  - showExtractText: true
    $name: Show Extract Text (OCR) Button
  - showColorPicker: true
    $name: Show Color Picker Button
  - showNativeSnip: true
    $name: Show Native Snip Button
  - showPinToScreen: true
    $name: Show Pin to Screen Button
  - showSave: true
    $name: Show Save Button
  - showCopy: true
    $name: Show Copy Button
  $name: Screenshot Toolbar Actions
- gestures:
  - enableDoublePrintScreenText: true
    $name: Double-Tap PrintScreen (Text Extractor)
  - doubleTapTimeoutMs: 260
    $name: Double-Tap Timeout (ms)
  - ignoreMouseClicksDuringDoubleTap: false
    $name: Ignore Mouse Clicks During Double-Tap
  - enableLongPressRecord: true
    $name: Long-Press PrintScreen (Screen Recording)
  - longPressMs: 500
    $name: Long-Press Duration (ms)
  - recordShortcut: disabled
    $name: Modifier + PrintScreen Recording Shortcut
    $options:
    - disabled: Disabled
    - both: Ctrl or Shift + PrintScreen
    - ctrl: Ctrl + PrintScreen
    - shift: Shift + PrintScreen
  $name: PrintScreen Gestures
- recording:
  - useEnhancedScreenRecorder: true
    $name: Use Enhanced Screen Recorder
    $description: ON (default) enables this mod's built-in H.264 | AAC MP4 recorder with 3s countdown, locked red dashed border, capture-excluded HH:MM:SS controls, toggleable Privacy Blur, and Ctrl+Scroll live Laser. OFF routes Screen Recording to Windows' native recorder.
  - postRecordingAutoOpen: false
    $name: Auto-Open Recordings Directly (Skip Flyout)
    $description: OFF (default) shows the compact fill-only Post-Recording Flyout. ON skips the flyout and opens finished recordings directly in your chosen player.
  - preferSnippingToolPlayer: true
    $name: Use Default Video Player
    $description: ON (default) opens finished recordings directly in your default video player. OFF opens the Windows "Open with" dialog so you can choose any media player.
  - micDeviceName: ""
    $name: Recording Microphone Device
    $description: Leave empty to use Windows' default microphone, or enter a full | partial microphone name (e.g. "Blue Yeti", "Realtek", "Headset"). Matched case-insensitively against active Windows capture endpoints.
  $name: Screen Recording
- capture:
  - enableSinglePrintScreen: true
    $name: Enable Single-Tap PrintScreen
  - enableAnnotationOverlay: true
    $name: Enable Fresh Sketch Overlay
  - replaceWinShiftS: true
    $name: Replace Older Win+Shift+S Overlay
  - roundedScreenshotCorners: true
    $name: Rounded Screenshot Corners
  - screenshotCornerRadius: 10
    $name: Screenshot Corner Radius (px)
  - includeToolbarInScreenshot: false
    $name: Include Toolbar in Screenshot
  - persistAcrossLockOrSleep: true
    $name: Keep Active Screenshot Across Sleep | Screen Lock
    $description: Prevents an active screenshot session from being wiped if your display sleeps or locks.
  - resetToolOnHoverOut: true
    $name: Reset Tool to Select When Hovering Outside Crop
    $description: Moving the cursor outside the active screenshot area automatically falls back to the Select | Lasso tool.
  - cardCopyPadding: 16
    $name: Card Copy Padding (px)
  - enableBeautifyCard: true
    $name: Enable Beautify Card Export (Shift+Ctrl+C)
    $description: Enables Shift+Ctrl+C Beautify Card export with rounded corners, padding, and soft drop shadow. Normal Ctrl+C always copies plain.
  - beautifyBackdrop: oled
    $name: Beautify Card Backdrop
    $options:
    - oled: OLED Dark (#0F0F12)
    - gradient: Soft Studio Gradient
    - transparent: Transparent Drop Shadow (PNG)
  - preCaptureHints: always
    $name: Pre-Capture Intro Hints
    $description: Subtle drag demo in Pre-Capture zone (alternates base | Shift shapes; auto-skips on Low-Tier).
    $options:
    - always: Always (Default)
    - onboarding: Onboarding Only (Auto-retires after 5 captures)
    - off: Off
  - escClosesAll: false
    $name: Escape Closes Everything
    $description: When enabled, pressing Esc closes the entire overlay and all open panels at once instead of closing step by step.
  $name: Capture & Export
- storage:
  - baseSaveFolder: ""
    $name: Base Save Folder
    $description: Leave empty to use Windows Downloads\Screenshots and Screen Recordings. Automatically creates Screenshots and Screen Recordings subfolders.
  - saveFormat: png
    $name: Screenshot File Format
    $options:
    - png: PNG (Default, lossless + transparent rounded corners)
    - jpg: JPG
  - use12HourFilename: true
    $name: Use 12-Hour Time in File Names
    $description: ON (default) uses 12-hour AM | PM timestamps in saved screenshot and recording filenames; OFF uses 24-hour format.
  - copyOnSave: true
    $name: Also Copy to Clipboard on Ctrl+S
  $name: Storage & Auto-Folders
- colorPicker:
  - enableColorPickerChord: true
    $name: Enable Color Picker Chord
    $description: Hold Color Picker Key + PrintScreen together to launch the Eyedropper loupe.
  - colorPickerKey: C
    $name: Color Picker Chord Key (e.g. C, +, =, Shift+=, Ctrl+Shift+C)
  - defaultColorFormat: hex
    $name: Default Color Format
    $options:
    - hex: HEX (#RRGGBB)
    - rgb: RGB (r, g, b)
    - hsl: HSL (h, s%, l%)
  $name: Color Picker
- ocr:
  - ocrAutoCopy: true
    $name: Auto-Copy Extracted Text
  - ocrRemoveLineBreaks: false
    $name: Remove Line Breaks
  - ocrOutputMode: clean
    $name: OCR Output Mode
    $description: Clean strips UI icon junk and fixes prose spacing. Code preserves indentation and exact symbols. Table aligns columns with tabs. Raw keeps unfiltered engine output.
    $options:
    - clean: Clean (Smart Junk Filter | Reading Order)
    - code: Code (Exact Symbols | Preserve Indentation)
    - table: Table (Tab-Separated Columns for Spreadsheets)
    - raw: Raw (Unfiltered Engine Output)
  - ocrJunkFilter: balanced
    $name: OCR Junk Filter Strength
    $description: Filters isolated UI icons, close buttons, divider lines, and edge noise while protecting valid single-character words and tiny crops.
    $options:
    - balanced: Balanced (Recommended)
    - strict: Strict (Drops Border-Clipped & Weak Isolated Fragments)
    - off: Off (Keep All Detected Boxes)
  - ocrLanguage: auto
    $name: OCR Language Tag
    $description: Leave as auto to use your Windows profile default OCR language, or enter an installed BCP-47 tag (e.g. en-US, de-DE, ja-JP).
  - ocrMixedThemeDualPass: auto
    $name: Mixed Dark | Light Dual-Pass OCR
    $description: Auto runs fast single-pass on uniform crops and automatically adds a second pass only when a crop mixes dark and light panels.
    $options:
    - auto: Auto (Hybrid Single | Dual Pass)
    - off: Off (Single Pass Only)
  $name: Text Extractor (OCR)
- drawing:
  - defaultSketchyStyle: true
    $name: Prefer Sketchy by Default
  - defaultStrokeWidth: 2
    $name: Default Stroke Width (px)
  - defaultFillOpacity: 28
    $name: Default Fill Opacity (%)
  - defaultStepCalloutWithText: false
    $name: Prefer Step Callout (1, 2, 3...) On With Text
    $description: ON starts the Text tool with numbered Step Callout mode enabled by default.
  $name: Drawing Defaults
- liveRecording:
  - enableLiveRecordingMode: true
    $name: Enable Live Recording & Laser Overlay (Ctrl+Shift+L)
  - autoLiveStandbyOnRecord: true
    $name: Auto-Arm Live Overlay on Screen Recording
  - laserFadeMs: 750
    $name: Laser Trail Fade Duration (ms)
  - liveAutoFadeShapes: false
    $name: Auto-Fade Shapes in Live Mode
  - liveFadeDurationMs: 3000
    $name: Live Auto-Fade Hold Duration (ms)
  $name: Live Recording & Laser
- safety:
  - fullscreenBehavior: allow
    $name: Fullscreen Behavior
    $description: Allow permits explicit PrintScreen | Win+Shift+S triggers in fullscreen while keeping passive auto-armed overlays hidden. Hide skips all overlays in fullscreen.
    $options:
    - allow: Allow Explicit | Hide Passive Auto-Armed
    - hide: Skip All Overlays in Fullscreen
  - performanceTier: auto
    $name: Device Performance Tier
    $description: Auto adapts frame rate and effects from measured frame time. Force High-Tier or Low-Tier if desired.
    $options:
    - auto: Auto (Measured Frame Time)
    - high: High-Tier (Full Effects)
    - low: Low-Tier (30 fps | Reduced Layers)
  - geometryRealizations: auto
    $name: GPU Geometry Realizations (Direct2D 1.2)
    $description: Caches GPU-tessellated Rough.js strokes and hachures with bounded VRAM caps for smoother dragging and zooming.
    $options:
    - auto: Auto (Full on High-Tier | Capped on Low-Tier)
    - off: Off (Standard Path Drawing)
  - captureBehavior: hide
    $name: Capture Guard Behavior
    $options:
    - hide: Hide and Stay Idle
    - exclude: Exclude Freeze Overlay from Capture
  - disableWinShiftS: false
    $name: Disable Physical Win+Shift+S
  - disableWinShiftT: false
    $name: Disable Physical Win+Shift+T
  - disableWinShiftR: false
    $name: Disable Physical Win+Shift+R
  $name: Safety & Native Shortcuts
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <commdlg.h>
#include <shlobj.h>
#include <d2d1.h>
#include <d2d1_1.h>
#include <d2d1_2.h>
#include <d3d11.h>
#include <dxgi1_2.h>
#include <dcomp.h>
#include <dwrite.h>
#include <wincodec.h>
#include <dwmapi.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mferror.h>
#include <mmdeviceapi.h>
#include <audioclient.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <memory>
#include <mutex>
#include <list>
#include <string>
#include <unordered_map>
#include <vector>

#ifndef WDA_EXCLUDEFROMCAPTURE
#define WDA_EXCLUDEFROMCAPTURE 0x00000011
#endif
#ifndef WS_EX_NOREDIRECTIONBITMAP
#define WS_EX_NOREDIRECTIONBITMAP 0x00200000L
#endif

// ============================================================================
// Constants & Enums
// ============================================================================

namespace {

constexpr ULONG_PTR kModExtraInfo = 0x50525453; // 'PRTS'
constexpr UINT WM_APP_RELOAD_SETTINGS = WM_APP + 1;
constexpr UINT WM_APP_OPEN_OVERLAY = WM_APP + 2;
constexpr UINT WM_APP_TRIGGER_NATIVE = WM_APP + 3;
constexpr UINT WM_APP_STOP_THREAD = WM_APP + 4;
constexpr UINT WM_APP_TOGGLE_LIVE = WM_APP + 5;
constexpr UINT WM_APP_OPEN_COLOR_PICKER = WM_APP + 6;
constexpr UINT WM_APP_OCR_DONE = WM_APP + 7;
constexpr UINT WM_APP_OPEN_OCR_OVERLAY = WM_APP + 8;
constexpr UINT WM_APP_OPEN_RECORD_OVERLAY = WM_APP + 9;
constexpr UINT WM_APP_REC_LASER_TOGGLE = WM_APP + 10;
constexpr UINT WM_APP_REC_LASER_MOVE = WM_APP + 11;
constexpr UINT WM_APP_REARM_HOOKS = WM_APP + 12;
constexpr UINT WM_APP_GESTURE_TIMER = WM_APP + 13;
constexpr UINT WM_APP_TRACK_TEMP_CLIP_REC = WM_APP + 14;
constexpr UINT WM_APP_REC_INIT_DONE = WM_APP + 15;
constexpr UINT WM_APP_REC_ABORTED = WM_APP + 16;
constexpr UINT WM_APP_WIN_MASK_KEY = WM_APP + 17;

// Deferred temp-recording cleanup entry: kept alive while CF_HDROP points to it on the clipboard,
// then deleted automatically when WM_CLIPBOARDUPDATE fires with a new clipboard sequence number.
struct PendingClipTempRec {
    std::wstring path;
    DWORD clipSeq = 0;
};
static std::vector<PendingClipTempRec> g_pendingClipTempRecs;

static void SweepPendingClipTempRecs(bool forceIfSequenceChangedOnly = true) {
    DWORD curSeq = GetClipboardSequenceNumber();
    for (auto it = g_pendingClipTempRecs.begin(); it != g_pendingClipTempRecs.end(); ) {
        if (forceIfSequenceChangedOnly && curSeq == it->clipSeq) {
            ++it;
            continue;
        }
        if (DeleteFileW(it->path.c_str()) || GetFileAttributesW(it->path.c_str()) == INVALID_FILE_ATTRIBUTES) {
            it = g_pendingClipTempRecs.erase(it);
        } else {
            // File may still be open mid-paste; retain and retry on next clipboard change or shutdown.
            ++it;
        }
    }
}

// F26: Checked 64-bit image buffer sizing & dimension guard (prevents 32-bit overflow & OOM)
static constexpr int kMaxSafeImageDim = 32768;
static constexpr uint64_t kMaxSafeImageBytes = 512ULL * 1024ULL * 1024ULL;
static inline bool CheckedImageBytes(int w, int h, uint32_t bytesPerPixel, size_t& outBytes, uint32_t* outStride = nullptr) {
    if (w <= 0 || h <= 0 || w > kMaxSafeImageDim || h > kMaxSafeImageDim || bytesPerPixel == 0 || bytesPerPixel > 16) return false;
    uint64_t stride64 = static_cast<uint64_t>(w) * static_cast<uint64_t>(bytesPerPixel);
    if (stride64 == 0 || stride64 > 0x7FFFFFFFULL) return false;
    uint64_t total64 = stride64 * static_cast<uint64_t>(h);
    if (total64 == 0 || total64 > kMaxSafeImageBytes || total64 > 0xFFFFFFFFULL) return false;
    outBytes = static_cast<size_t>(total64);
    if (outStride) *outStride = static_cast<uint32_t>(stride64);
    return true;
}

// F30: Structured low-overhead diagnostics counters (atomic, zero hot-path logging)
struct DiagMetrics {
    std::atomic<uint64_t> renderFrames{ 0 };
    std::atomic<uint64_t> renderSlowFrames{ 0 };
    std::atomic<uint64_t> renderMaxUs{ 0 };
    std::atomic<uint64_t> penGeomRebuilds{ 0 };
    std::atomic<uint64_t> recFramesEncoded{ 0 };
    std::atomic<uint64_t> recFramesDropped{ 0 };
    std::atomic<uint64_t> recFramesFailed{ 0 };
    std::atomic<uint64_t> recAudioPackets{ 0 };
    std::atomic<uint64_t> recAudioSilentPackets{ 0 };
    std::atomic<uint64_t> ocrNativeOk{ 0 };
    std::atomic<uint64_t> ocrFallbackOk{ 0 };
    std::atomic<uint64_t> ocrFailures{ 0 };
    std::atomic<LONG> lastRecHr{ S_OK };
    std::atomic<LONG> lastOcrHr{ S_OK };

    void RecordRenderUs(uint64_t us) {
        renderFrames.fetch_add(1, std::memory_order_relaxed);
        if (us > 16667ULL) renderSlowFrames.fetch_add(1, std::memory_order_relaxed);
        uint64_t prev = renderMaxUs.load(std::memory_order_relaxed);
        while (us > prev && !renderMaxUs.compare_exchange_weak(prev, us, std::memory_order_relaxed)) {}
    }

    void LogSummary(const wchar_t* tag) const {
        Wh_Log(L"[Diag:%s] render=%llu(slow=%llu,maxUs=%llu) penRebuilds=%llu rec=%llu(drop=%llu,fail=%llu,hr=0x%08lX) aud=%llu(silent=%llu) ocr=%llu/%llu(fail=%llu,hr=0x%08lX)",
               tag ? tag : L"Session",
               static_cast<unsigned long long>(renderFrames.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(renderSlowFrames.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(renderMaxUs.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(penGeomRebuilds.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(recFramesEncoded.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(recFramesDropped.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(recFramesFailed.load(std::memory_order_relaxed)),
               static_cast<unsigned long>(lastRecHr.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(recAudioPackets.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(recAudioSilentPackets.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(ocrNativeOk.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(ocrFallbackOk.load(std::memory_order_relaxed)),
               static_cast<unsigned long long>(ocrFailures.load(std::memory_order_relaxed)),
               static_cast<unsigned long>(lastOcrHr.load(std::memory_order_relaxed)));
    }
};
static DiagMetrics g_diag;

// F15: 24h age-checked sweep for mod-owned temp WhSnipRec_*.mp4 files ONLY (never touches Snipping Tool Recording_*.mp4).
static void SweepStaleTempRecordings24h() {
    PWSTR localAppData = nullptr;
    if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &localAppData)) || !localAppData) return;
    std::wstring dir = std::wstring(localAppData) + L"\\Packages\\Microsoft.ScreenSketch_8wekyb3d8bbwe\\TempState\\Recordings";
    CoTaskMemFree(localAppData);
    WIN32_FIND_DATAW fd{};
    HANDLE hf = FindFirstFileW((dir + L"\\WhSnipRec_*.mp4").c_str(), &fd);
    if (hf == INVALID_HANDLE_VALUE) return;
    FILETIME nowFt{};
    GetSystemTimeAsFileTime(&nowFt);
    ULARGE_INTEGER nowU{}; nowU.LowPart = nowFt.dwLowDateTime; nowU.HighPart = nowFt.dwHighDateTime;
    constexpr ULONGLONG k24hTicks = 24ULL * 3600ULL * 10000000ULL;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        ULARGE_INTEGER mU{}; mU.LowPart = fd.ftLastWriteTime.dwLowDateTime; mU.HighPart = fd.ftLastWriteTime.dwHighDateTime;
        if (nowU.QuadPart > mU.QuadPart && (nowU.QuadPart - mU.QuadPart) >= k24hTicks) {
            DeleteFileW((dir + L"\\" + fd.cFileName).c_str());
        }
    } while (FindNextFileW(hf, &fd));
    FindClose(hf);
}

constexpr UINT_PTR kTimerDoubleTap = 1;
constexpr UINT_PTR kTimerLongPress = 2;
constexpr UINT_PTR kTimerAnim = 3;
constexpr UINT_PTR kTimerToast = 4;
constexpr UINT_PTR kTimerOcrDelay = 5;
constexpr UINT_PTR kTimerRecTick = 6;
constexpr UINT_PTR kTimerHoverOutReset = 7;
constexpr UINT_PTR kTimerPreCaptureIdle = 8;
constexpr UINT_PTR kTimerPreCaptureIdleClose = 9;

constexpr int kMaxUndoStates = 80;
constexpr float kPi = 3.14159265358979323846f;
constexpr float kBindSnapDist = 28.0f;
constexpr float kHandleRadius = 5.0f;

constexpr wchar_t kHostClassName[] = L"WhEnhancedSnippingHost";
constexpr wchar_t kOverlayClassName[] = L"WhEnhancedSnippingOverlay";

enum class NativeAction : WPARAM {
    Snip = 1,
    TextExtractor = 2,
    ScreenRecord = 3,
};

enum class RecPhase {
    None = 0,
    Ready,
    Countdown,
    Recording,
    Paused
};

enum class OverlayMode {
    FreezeCapture = 0,
    LivePresent = 1,
    ColorPicker = 2,
};

enum class PreCapturePrimary {
    Screenshot = 0,
    ScreenRecording = 1,
    Ocr = 2,
};

enum class CaptureShapeMode {
    Rectangle = 0,
    Circle = 1,
    Window = 2,
    FullScreen = 3,
    Freeform = 4,
};

enum class ColorFormat { Hex = 0, Rgb = 1, Hsl = 2 };
enum class SaveFormat { Png = 0, Jpg = 1 };
enum class BeautifyBackdrop { OledDark = 0, SoftGradient = 1, TransparentShadow = 2 };
enum class PreCaptureHintsMode { Always = 0, Onboarding = 1, Off = 2 };
enum class RecordShortcutMode { Disabled, Both, Ctrl, Shift };
enum class FullscreenBehavior { Allow, Hide };
enum class PerformanceTier { Auto, High, Low };
enum class CaptureBehavior { Hide, Exclude };

enum class ToolType {
    Select = 0,
    Laser,
    Rect,
    Ellipse,
    Diamond,
    Arrow,
    Line,
    Pen,
    Highlighter,
    Text,
    Blur,
    StepBadge,
    Eraser,
};

enum class BlurMode { Mosaic = 0, Gaussian = 1 };

enum class StrokePattern { Solid = 0, Dashed = 1 };
enum class FillPattern { None = 0, DimmedTint = 1, Hachure = 2 };
enum class ArrowRouting { Straight = 0, Curved = 1, Elbow = 2 };
enum class EraserMode { Object = 0, StrokeSplit = 1 };
enum class AnchorSide { None = 0, Top, Right, Bottom, Left };

enum class CropHandle {
    None = -1,
    NW = 0, N = 1, NE = 2,
    E = 3, SE = 4, S = 5,
    SW = 6, W = 7,
};

struct ColorPreset {
    const wchar_t* name;
    D2D1_COLOR_F color;
};

// 8 Curated Colors + 9th slot is Custom Color Spectrum Picker
constexpr ColorPreset kPalette[] = {
    { L"Terracotta", { 0.878f, 0.424f, 0.329f, 1.0f } }, // #E06C54
    { L"Coral",      { 0.898f, 0.282f, 0.302f, 1.0f } }, // #E5484D
    { L"Amber",      { 0.961f, 0.647f, 0.141f, 1.0f } }, // #F5A524
    { L"Emerald",    { 0.188f, 0.643f, 0.424f, 1.0f } }, // #30A46C
    { L"Sky",        { 0.231f, 0.510f, 0.965f, 1.0f } }, // #3B82F6
    { L"Violet",     { 0.545f, 0.361f, 0.965f, 1.0f } }, // #8B5CF6
    { L"Warm Tan",   { 0.788f, 0.663f, 0.510f, 1.0f } }, // #C9A982
    { L"Charcoal",   { 0.140f, 0.140f, 0.150f, 1.0f } }, // #242426
};
constexpr int kPresetColorCount = static_cast<int>(sizeof(kPalette) / sizeof(kPalette[0]));

// ============================================================================
// Settings Model
// ============================================================================

struct ModSettings {
    bool showLaser = true;
    bool showRectangle = true;
    bool showEllipse = true;
    bool showDiamond = true;
    bool showArrow = true;
    bool showLine = true;
    bool showPen = true;
    bool showHighlighter = true;
    bool showText = true;
    bool showBlur = true;
    bool showStepBadge = true;
    bool showEraser = true;
    bool showActionFullScreen = true;
    bool showActionExtractText = true;
    bool showActionColorPicker = true;
    bool showActionNativeSnip = true;
    bool showActionPin = true;
    bool showActionSave = true;
    bool showActionCopy = true;

    bool useEnhancedScreenRecorder = true;
    bool postRecordingAutoOpen = false;
    bool preferSnippingToolPlayer = true;
    std::wstring micDeviceName;
    bool enableSinglePrintScreen = true;
    bool enableAnnotationOverlay = true;
    bool replaceWinShiftS = true;
    bool roundedScreenshotCorners = true;
    int screenshotCornerRadius = 10;
    bool includeToolbarInScreenshot = false;
    bool persistAcrossLockOrSleep = true;
    bool resetToolOnHoverOut = true;
    int cardCopyPadding = 16;
    bool enableBeautifyCard = true;
    BeautifyBackdrop beautifyBackdrop = BeautifyBackdrop::OledDark;
    PreCaptureHintsMode preCaptureHints = PreCaptureHintsMode::Always;
    bool escClosesAll = false;

    std::wstring baseSaveFolder;
    SaveFormat saveFormat = SaveFormat::Png;
    bool use12HourFilename = true;
    bool copyOnSave = true;

    bool enableColorPickerChord = true;
    WORD colorPickerVk = 'C';
    bool colorPickerNeedShift = false;
    bool colorPickerNeedCtrl = false;
    bool colorPickerNeedAlt = false;
    ColorFormat defaultColorFormat = ColorFormat::Hex;

    bool ocrAutoCopy = true;
    bool ocrRemoveLineBreaks = false;
    int ocrOutputMode = 0;       // 0=Clean, 1=Code, 2=Table, 3=Raw
    int ocrJunkFilter = 1;       // 0=Off, 1=Balanced, 2=Strict
    std::wstring ocrLanguage;    // empty or "auto" = Windows profile default
    bool ocrMixedThemeDualPass = true;
    bool enableGeometryRealizations = true;

    bool defaultSketchyStyle = true;
    int defaultStrokeWidth = 2; // Thin 2px default
    int defaultFillOpacity = 28;
    bool defaultStepCalloutWithText = false;

    bool enableLiveRecordingMode = true;
    bool autoLiveStandbyOnRecord = true;
    int laserFadeMs = 750;
    bool liveAutoFadeShapes = false;
    int liveFadeDurationMs = 3000;

    bool enableDoublePrintScreenText = true;
    int doubleTapTimeoutMs = 260;
    bool ignoreMouseClicksDuringDoubleTap = false;
    bool enableLongPressRecord = true;
    int longPressMs = 500;
    RecordShortcutMode recordShortcut = RecordShortcutMode::Disabled;

    FullscreenBehavior fullscreenBehavior = FullscreenBehavior::Allow;
    PerformanceTier performanceTier = PerformanceTier::Auto;
    CaptureBehavior captureBehavior = CaptureBehavior::Hide;
    bool disableWinShiftS = false;
    bool disableWinShiftT = false;
    bool disableWinShiftR = false;
};

// ============================================================================
// Geometry, Shape, Laser & Window Picker Models
// ============================================================================

struct Vec2 { float x = 0.0f; float y = 0.0f; };
struct LaserPoint { float x = 0.0f; float y = 0.0f; double timeSec = 0.0; };
struct WindowRectSnap { std::wstring title; D2D1_RECT_F rect{}; HWND hwnd = nullptr; };

struct Shape {
    uint32_t id = 0;
    uint32_t seed = 1;
    uint64_t geomRevision = 1;      // F17/F19: Monotonic revision bumped on point/geometry edits
    uint64_t transformRevision = 1; // F17: Bumped only on move/resize/rotate so completed pen chunks stay cached
    void TouchGeometry(bool transformed = false) {
        ++geomRevision;
        if (transformed) ++transformRevision;
    }
    ToolType type = ToolType::Rect;
    double createdSec = 0.0;
    bool autoFade = false;

    float x1 = 0.0f, y1 = 0.0f, x2 = 0.0f, y2 = 0.0f;
    float curveOffsetX = 0.0f, curveOffsetY = 0.0f;
    bool hasCustomCurve = false;
    float rotationDeg = 0.0f; // Excalidraw-style rotation angle in degrees for Rect/Ellipse/Diamond/Text

    std::vector<Vec2> points;

    std::wstring text;
    bool textBackdrop = false; // Plain text by default
    float fontSize = 18.0f;

    D2D1_COLOR_F color{ 0.878f, 0.424f, 0.329f, 1.0f };
    D2D1_COLOR_F fillColor{ 0.0f, 0.0f, 0.0f, 1.0f };
    bool hasCustomFillColor = false;
    float strokeWidth = 2.0f;
    float strokeOpacity = 1.0f;
    float fillOpacity = 0.28f;
    StrokePattern strokePattern = StrokePattern::Solid;
    FillPattern fillPattern = FillPattern::None;
    bool hideOutlineOnTint = false; // Tint keeps outline by default unless user explicitly hides it
    bool sketchy = true;
    ArrowRouting arrowRouting = ArrowRouting::Elbow;
    bool doubleEndedArrow = false;
    BlurMode blurMode = BlurMode::Gaussian;
    int blurIntensity = 3; // 1..10
    bool locked = false;
    bool isAutoSensitiveBlur = false;
    int stepNumber = 1;

    uint32_t startBindId = 0;
    AnchorSide startAnchor = AnchorSide::None;
    float startRelX = 0.5f, startRelY = 0.5f;
    uint32_t endBindId = 0;
    AnchorSide endAnchor = AnchorSide::None;
    float endRelX = 0.5f, endRelY = 0.5f;

    // Tight DirectWrite-measured text extents (Excalidraw-style: hugs widest line & actual line count)
    mutable float measuredW = 0.0f;
    mutable float measuredH = 0.0f;
    mutable float measuredFontSize = 0.0f;
    mutable std::wstring measuredText;

    void FallbackMultilineExtents(float& outW, float& outH) const {
        size_t maxLineChars = 0, curChars = 0, lines = 1;
        for (wchar_t ch : text) {
            if (ch == L'\n') {
                if (curChars > maxLineChars) maxLineChars = curChars;
                curChars = 0;
                ++lines;
            } else if (ch != L'\r') {
                ++curChars;
            }
        }
        if (curChars > maxLineChars) maxLineChars = curChars;
        outW = std::max(28.0f, static_cast<float>(maxLineChars) * fontSize * 0.60f);
        outH = std::max(fontSize * 1.38f, static_cast<float>(lines) * fontSize * 1.38f);
    }

    D2D1_RECT_F NormalizedRect() const {
        return D2D1::RectF(std::min(x1, x2), std::min(y1, y2), std::max(x1, x2), std::max(y1, y2));
    }

    D2D1_RECT_F GetBounds() const {
        if (type == ToolType::Pen || type == ToolType::Highlighter) {
            if (points.empty()) return NormalizedRect();
            float minX = points[0].x, maxX = minX, minY = points[0].y, maxY = minY;
            for (const auto& p : points) {
                if (p.x < minX) minX = p.x;
                if (p.x > maxX) maxX = p.x;
                if (p.y < minY) minY = p.y;
                if (p.y > maxY) maxY = p.y;
            }
            float pad = (type == ToolType::Highlighter) ? std::max(10.0f, strokeWidth * 2.2f) : std::max(4.0f, strokeWidth);
            return D2D1::RectF(minX - pad, minY - pad, maxX + pad, maxY + pad);
        }
        if (type == ToolType::StepBadge) {
            float r = std::clamp(fontSize * 0.78f, 11.0f, 34.0f);
            float rightX = x1 + r;
            float halfH = r;
            if (!text.empty()) {
                float tw = 0.0f, th = 0.0f;
                if (measuredW > 0.0f && measuredFontSize == fontSize && measuredText == text) {
                    tw = measuredW; th = measuredH;
                } else {
                    FallbackMultilineExtents(tw, th);
                }
                rightX = x1 + r + 12.0f + tw;
                halfH = std::max(r, th * 0.5f + 4.0f);
            }
            return D2D1::RectF(x1 - r, y1 - halfH, rightX, y1 + halfH);
        }
        if (type == ToolType::Text) {
            float tw = 0.0f, th = 0.0f;
            if (measuredW > 0.0f && measuredFontSize == fontSize && measuredText == text) {
                tw = measuredW; th = measuredH;
            } else {
                FallbackMultilineExtents(tw, th);
            }
            return D2D1::RectF(x1 - 4.0f, y1 - 4.0f, x1 + tw + 6.0f, y1 + th + 4.0f);
        }
        if (type == ToolType::Arrow) {
            float minX = std::min(x1, x2), maxX = std::max(x1, x2);
            float minY = std::min(y1, y2), maxY = std::max(y1, y2);
            if (hasCustomCurve || arrowRouting != ArrowRouting::Straight) {
                float mx = (x1 + x2) * 0.5f + curveOffsetX;
                float my = (y1 + y2) * 0.5f + curveOffsetY;
                minX = std::min(minX, mx); maxX = std::max(maxX, mx);
                minY = std::min(minY, my); maxY = std::max(maxY, my);
            }
            return D2D1::RectF(minX - 6.0f, minY - 6.0f, maxX + 6.0f, maxY + 6.0f);
        }
        return NormalizedRect();
    }

    // World-space AABB accounting for rotationDeg (used by Lasso, Eraser pre-check, Alignment Guides & Group Bounds)
    D2D1_RECT_F GetWorldBounds() const {
        D2D1_RECT_F b = GetBounds();
        bool canRot = (type == ToolType::Rect || type == ToolType::Ellipse || type == ToolType::Diamond || type == ToolType::Text);
        if (!canRot || std::fabs(rotationDeg) <= 0.05f) return b;
        float cx = (b.left + b.right) * 0.5f, cy = (b.top + b.bottom) * 0.5f;
        float rad = rotationDeg * (kPi / 180.0f);
        float c = std::cos(rad), s = std::sin(rad);
        float hw = (b.right - b.left) * 0.5f, hh = (b.bottom - b.top) * 0.5f;
        float ex = std::fabs(hw * c) + std::fabs(hh * s);
        float ey = std::fabs(hw * s) + std::fabs(hh * c);
        return D2D1::RectF(cx - ex, cy - ey, cx + ex, cy + ey);
    }
};

inline bool RectsIntersect(const D2D1_RECT_F& a, const D2D1_RECT_F& b) {
    return a.left <= b.right && a.right >= b.left && a.top <= b.bottom && a.bottom >= b.top;
}

inline float RectCoverageRatio(const D2D1_RECT_F& elem, const D2D1_RECT_F& marquee) {
    float ix0 = std::max(elem.left, marquee.left), iy0 = std::max(elem.top, marquee.top);
    float ix1 = std::min(elem.right, marquee.right), iy1 = std::min(elem.bottom, marquee.bottom);
    if (ix1 <= ix0 || iy1 <= iy0) return 0.0f;
    float ew = std::max(1.0f, elem.right - elem.left), eh = std::max(1.0f, elem.bottom - elem.top);
    return ((ix1 - ix0) * (iy1 - iy0)) / (ew * eh);
}

// Strict per-tool isolated style state so settings never leak between tools
struct ToolStyleState {
    float strokeWidth = 2.0f;
    float strokeOpacity = 1.0f;
    float fillOpacity = 0.28f;
    D2D1_COLOR_F fillColor{ 0.0f, 0.0f, 0.0f, 1.0f };
    bool hasCustomFillColor = false;
    StrokePattern strokePattern = StrokePattern::Solid;
    FillPattern fillPattern = FillPattern::None;
    bool hideOutlineOnTint = false;
    bool sketchy = true;
    ArrowRouting arrowRouting = ArrowRouting::Elbow;
    bool textBackdrop = false;
    float fontSize = 18.0f;
    BlurMode blurMode = BlurMode::Gaussian;
    int blurIntensity = 3;
};

// ============================================================================
// Motion Clock
// ============================================================================

struct MotionClock {
    LARGE_INTEGER freq{};
    void Init() { QueryPerformanceFrequency(&freq); }
    double NowSec() const {
        LARGE_INTEGER now{};
        QueryPerformanceCounter(&now);
        return freq.QuadPart ? static_cast<double>(now.QuadPart) / static_cast<double>(freq.QuadPart) : 0.0;
    }
    static float EaseInOutCubic(float t) {
        t = std::clamp(t, 0.0f, 1.0f);
        return t < 0.5f ? 4.0f * t * t * t : 1.0f - std::pow(-2.0f * t + 2.0f, 3.0f) * 0.5f;
    }
};

// ============================================================================
// Icons, Toolbar & Flyout Models
// ============================================================================

enum class IconKind {
    None = 0,
    VecHand,
    VecLasso,
    VecLaser,
    VecRect,
    VecEllipse,
    VecDiamond,
    VecArrow,
    VecLine,
    VecPen,
    VecHighlighter,
    VecText,
    VecBlur,
    VecBlurMosaic,
    VecBlurGaussian,
    VecEraserObject,
    VecEraserSplit,
    VecFullScreen,
    VecWindowMode,
    VecFreeformMode,
    VecTextExtractor,
    VecEyedropper,
    VecCamera,
    VecRecorder,
    VecArrowStraight,
    VecArrowCurved,
    VecArrowElbow,
    VecArrowDouble,
    VecStrokeSolid,
    VecStrokeDashed,
    VecFillOutline,
    VecFillTint,
    VecFillHachure,
    VecSketchy,
    VecClean,
    VecTextPlain,
    VecTextFilled,
    VecCheck,
    VecCancel,
    VecSliders,
    VecLockPersist,
    VecHideOutline,
    VecAutoErase,
    VecMoreDots,
    VecRecStart,
    VecRecPause,
    VecRecStop,
    VecMic,
    VecMicOff,
    VecSpeaker,
    VecSpeakerOff,
    VecStepBadge,
    VecGithub,
    VecHeart,
    FluentGlyph,
};

enum class ButtonAction {
    ToolSelect,
    ToolLaser,
    ToolRect,
    ToolEllipse,
    ToolDiamond,
    ToolArrow,
    ToolLine,
    ToolPen,
    ToolHighlighter,
    ToolText,
    ToolBlur,
    ToolStepBadge,
    ToolEraser,
    ToggleColorFlyout,
    ToggleFillColorFlyout,
    ToggleAutoFade,
    TogglePointerMode,
    Undo,
    Redo,
    RequestClearAll,
    ToggleFullScreenCrop,
    RunInCropOcr,
    OpenEyedropper,
    NativeSnip,
    PinToScreen,
    SaveFile,
    CopyClipboard,
    ToggleExpand,
    ToggleSettingsFlyout,
    CloseOverlay,
    // Pre-capture icon-first primary & secondary controls
    PrePrimaryScreenshot,
    PrePrimaryRecording,
    PrePrimaryOcr,
    PreShapeRect,
    PreShapeCircle,
    PreShapeWindow,
    PreShapeFull,
    PreShapeFreeform,
    PreEyedropper,
    PreOcrMenu,
    PreClose,
    RecStart,
    RecPauseResume,
    RecStop,
    RecToggleMic,
    RecToggleSysAudio,
    RecDiscard,
    RecToggleLaser,
    RecTogglePrivacyBlur,
    RecUnblurLast,
};

enum class FlyoutAction {
    EditSelectedLabel,
    ToggleArrowDoubleEnded,
    SetArrowStraight,
    SetArrowCurved,
    SetArrowElbow,
    SetStrokeSolid,
    SetStrokeDashed,
    SetFillNone,
    SetFillDimmed,
    SetFillHachure,
    ToggleHideOutlineOnTint,
    SetSketchyOn,
    SetSketchyOff,
    SliderStrokeWidth,
    SliderFillOpacity,
    SliderFontSize,
    SetTextPlain,
    SetTextFilled,
    SetBlurMosaic,
    SetBlurGaussian,
    SliderBlurIntensity,
    AutoBlurSensitive,
    ToggleBlurLock,
    SetEraserObject,
    SetEraserSplit,
    ToggleAutoErase,
    PickPresetColor,
    OpenCustomSpectrum,
    PickSpectrumColor,
    ConfirmClearYes,
    ConfirmClearNo,
    PickWindowItem,
    ToggleSettingRoundedCorners,
    ToggleSettingIncludeToolbar,
    ToggleSettingPersistSleep,
    ToggleSettingResetHoverOut,
    ToggleSettingPostRecAutoOpen,
    ToggleSettingBeautifyCard,
    CycleSettingPreCaptureHints,
    ToggleSettingEscClosesAll,
    ToggleSettingOcrAutoCopy,
    ToggleSettingOcrRemoveBreaks,
    CycleSettingOcrOutputMode,
    ToggleSettingShowLine,
    ToggleSettingShowPen,
    ToggleSettingShowHighlighter,
    ToggleSettingShowText,
    ToggleSettingShowBlur,
    ToggleSettingShowEraser,
    ToggleSettingShowActionFullScreen,
    ToggleSettingShowActionExtractText,
    ToggleSettingShowActionColorPicker,
    ToggleSettingShowActionNativeSnip,
    ToggleSettingShowActionPin,
    ToggleSettingShowActionSave,
    ToggleSettingShowActionCopy,
    ResetStepCounter,
    SelectShapeRect,
    SelectShapeEllipse,
    SelectShapeDiamond,
    ToggleTextStepMode,
    ToggleSettingPreferSnippingPlayer,
    ToggleSettingAutoLiveStandby,
    ToggleSettingRecMuteMic,
    ToggleSettingRecMuteSys,
    OpenCreditGithub,
    OpenCreditDonate,
};

struct ToolbarButton {
    D2D1_RECT_F rect{};
    ButtonAction action = ButtonAction::ToolSelect;
    IconKind icon = IconKind::None;
    const wchar_t* glyph = L"";
    const wchar_t* tooltip = L"";
    bool isActive = false;
    bool isColorDot = false;
    bool isPrimary = false;
    bool isDanger = false;
    float alphaScale = 1.0f;
};

struct FlyoutItem {
    D2D1_RECT_F rect{};
    FlyoutAction action = FlyoutAction::SetStrokeSolid;
    int param = 0;
    IconKind icon = IconKind::None;
    const wchar_t* label = L"";
    const wchar_t* tooltip = L"";
    bool isActive = false;
    bool isSwatch = false;
    bool isCustomSwatch = false;
    bool isSlider = false;
    bool isSpectrum = false;
    bool isDanger = false;
    float sliderVal = 0.5f; // normalized 0..1
    const wchar_t* sublabel = L"";
    bool isHeader = false;
    bool isToggleRow = false;
    bool isInfoCard = false;
    const wchar_t* glyph = L"";
};

// ============================================================================
// Global State
// ============================================================================

HMODULE g_modInstance = nullptr;
HANDLE g_workerThread = nullptr;
DWORD g_workerThreadId = 0;
HANDLE g_hookThread = nullptr;
DWORD g_hookThreadId = 0;
HANDLE g_hookInitEvent = nullptr;
std::atomic<bool> g_hookInitOk{ false };
HANDLE g_initDoneEvent = nullptr;
std::atomic<bool> g_initSuccess{ false };
std::atomic<bool> g_stopping{ false };

std::atomic<HWND> g_hostWnd{ nullptr };
std::mutex g_hostWndMtx;
static inline bool PostToHostWnd(UINT msg, WPARAM wp = 0, LPARAM lp = 0) {
    std::lock_guard<std::mutex> lk(g_hostWndMtx);
    HWND h = g_hostWnd.load(std::memory_order_acquire);
    return (h && IsWindow(h)) ? (PostMessageW(h, msg, wp, lp) != FALSE) : false;
}
HHOOK g_kbdHook = nullptr;
HHOOK g_mouseHook = nullptr;
ModSettings g_settings;
MotionClock g_clock;

// Lock-free atomic snapshot read by HookThreadProc so LL hooks never race on g_settings or g_overlay
struct HookStateSnapshot {
    std::atomic<bool> overlayActive{ false };
    std::atomic<int> overlayMode{ 0 };
    std::atomic<int> recPhase{ 0 };
    std::atomic<bool> recLaserEnabled{ false };
    std::atomic<bool> isLaserDown{ false };

    std::atomic<bool> ignoreMouseClicksDuringDoubleTap{ false };
    std::atomic<bool> enableColorPickerChord{ true };
    std::atomic<WORD> colorPickerVk{ 'C' };
    std::atomic<bool> colorPickerNeedShift{ false };
    std::atomic<bool> colorPickerNeedCtrl{ false };
    std::atomic<bool> colorPickerNeedAlt{ false };
    std::atomic<bool> enableLiveRecordingMode{ true };
    std::atomic<bool> disableWinShiftS{ false };
    std::atomic<bool> disableWinShiftT{ false };
    std::atomic<bool> disableWinShiftR{ false };
    std::atomic<bool> replaceWinShiftS{ true };
    std::atomic<bool> enableAnnotationOverlay{ true };
    std::atomic<bool> useEnhancedScreenRecorder{ true };
    std::atomic<int> recordShortcut{ 0 };
    std::atomic<bool> enableSinglePrintScreen{ true };
    std::atomic<bool> enableDoublePrintScreenText{ true };
    std::atomic<int> doubleTapTimeoutMs{ 260 };
    std::atomic<bool> enableLongPressRecord{ true };
    std::atomic<int> longPressMs{ 500 };

    void SyncFromSettings(const ModSettings& s) {
        ignoreMouseClicksDuringDoubleTap.store(s.ignoreMouseClicksDuringDoubleTap, std::memory_order_relaxed);
        enableColorPickerChord.store(s.enableColorPickerChord, std::memory_order_relaxed);
        colorPickerVk.store(s.colorPickerVk, std::memory_order_relaxed);
        colorPickerNeedShift.store(s.colorPickerNeedShift, std::memory_order_relaxed);
        colorPickerNeedCtrl.store(s.colorPickerNeedCtrl, std::memory_order_relaxed);
        colorPickerNeedAlt.store(s.colorPickerNeedAlt, std::memory_order_relaxed);
        enableLiveRecordingMode.store(s.enableLiveRecordingMode, std::memory_order_relaxed);
        disableWinShiftS.store(s.disableWinShiftS, std::memory_order_relaxed);
        disableWinShiftT.store(s.disableWinShiftT, std::memory_order_relaxed);
        disableWinShiftR.store(s.disableWinShiftR, std::memory_order_relaxed);
        replaceWinShiftS.store(s.replaceWinShiftS, std::memory_order_relaxed);
        enableAnnotationOverlay.store(s.enableAnnotationOverlay, std::memory_order_relaxed);
        useEnhancedScreenRecorder.store(s.useEnhancedScreenRecorder, std::memory_order_relaxed);
        recordShortcut.store(static_cast<int>(s.recordShortcut), std::memory_order_relaxed);
        enableSinglePrintScreen.store(s.enableSinglePrintScreen, std::memory_order_relaxed);
        enableDoublePrintScreenText.store(s.enableDoublePrintScreenText, std::memory_order_relaxed);
        doubleTapTimeoutMs.store(s.doubleTapTimeoutMs, std::memory_order_relaxed);
        enableLongPressRecord.store(s.enableLongPressRecord, std::memory_order_relaxed);
        longPressMs.store(s.longPressMs, std::memory_order_relaxed);
    }
};
HookStateSnapshot g_hookState;

struct AuxThreadEntry {
    HANDLE handle = nullptr;
    DWORD threadId = 0;
};
std::mutex g_auxThreadsMtx;
std::vector<AuxThreadEntry> g_auxThreads;
std::vector<HWND> g_auxWindows;

void TrackAuxThread(HANDLE h, DWORD tid = 0) {
    if (!h) return;
    if (tid == 0) tid = GetThreadId(h);
    std::lock_guard<std::mutex> lk(g_auxThreadsMtx);
    g_auxThreads.erase(std::remove_if(g_auxThreads.begin(), g_auxThreads.end(), [](const AuxThreadEntry& e) {
        if (e.handle && WaitForSingleObject(e.handle, 0) == WAIT_OBJECT_0) { CloseHandle(e.handle); return true; }
        return !e.handle;
    }), g_auxThreads.end());
    g_auxThreads.push_back({ h, tid });
}

void RegisterAuxWindow(HWND h) {
    if (!h) return;
    std::lock_guard<std::mutex> lk(g_auxThreadsMtx);
    if (std::find(g_auxWindows.begin(), g_auxWindows.end(), h) == g_auxWindows.end()) {
        g_auxWindows.push_back(h);
    }
}

void UnregisterAuxWindow(HWND h) {
    if (!h) return;
    std::lock_guard<std::mutex> lk(g_auxThreadsMtx);
    g_auxWindows.erase(std::remove(g_auxWindows.begin(), g_auxWindows.end(), h), g_auxWindows.end());
}

void JoinAllAuxThreads(DWORD warnTimeoutMs = 4500) {
    // F02: Signal all aux UI windows and message loops to close, then join EVERY handle in chunks
    // of MAXIMUM_WAIT_OBJECTS deterministically (never drop >64 handles or close a live thread handle).
    for (int round = 0; ; ++round) {
        std::vector<HWND> wins;
        std::vector<AuxThreadEntry> pending;
        {
            std::lock_guard<std::mutex> lk(g_auxThreadsMtx);
            wins = g_auxWindows;
            pending.swap(g_auxThreads);
        }
        for (HWND w : wins) {
            if (w && IsWindow(w)) PostMessageW(w, WM_CLOSE, 0, 0);
        }
        if (pending.empty()) break;
        for (const auto& e : pending) {
            if (e.threadId) PostThreadMessageW(e.threadId, WM_QUIT, 0, 0);
        }
        size_t idx = 0;
        while (idx < pending.size()) {
            // MsgWaitForMultipleObjects reserves 1 slot for the message queue (max MAXIMUM_WAIT_OBJECTS - 1).
            size_t batch = std::min<size_t>(pending.size() - idx, MAXIMUM_WAIT_OBJECTS - 1);
            std::vector<HANDLE> hs(batch);
            for (size_t i = 0; i < batch; ++i) hs[i] = pending[idx + i].handle;
            // N10: Pump incoming sent messages (QS_SENDMESSAGE) while joining so COM/SendMessageW cannot deadlock shutdown.
            auto waitBatchPumping = [&](DWORD maxMs) -> bool {
                ULONGLONG tStart = GetTickCount64();
                std::vector<HANDLE> alive = hs;
                while (!alive.empty()) {
                    DWORD elapsed = static_cast<DWORD>(GetTickCount64() - tStart);
                    DWORD rem = (maxMs == INFINITE) ? INFINITE : ((elapsed < maxMs) ? (maxMs - elapsed) : 0);
                    DWORD wr = MsgWaitForMultipleObjects(static_cast<DWORD>(alive.size()), alive.data(), FALSE, rem, QS_SENDMESSAGE);
                    if (wr >= WAIT_OBJECT_0 && wr < WAIT_OBJECT_0 + static_cast<DWORD>(alive.size())) {
                        alive.erase(alive.begin() + (wr - WAIT_OBJECT_0));
                    } else if (wr == WAIT_OBJECT_0 + static_cast<DWORD>(alive.size())) {
                        MSG sm{};
                        PeekMessageW(&sm, nullptr, 0, 0, PM_NOREMOVE);
                    } else if (wr == WAIT_TIMEOUT) {
                        return false;
                    } else {
                        Wh_Log(L"[F02/N21] MsgWaitForMultipleObjects failed in JoinAllAuxThreads (wr=%lu, err=%lu)", wr, GetLastError());
                        return false;
                    }
                }
                return alive.empty();
            };
            if (!waitBatchPumping(warnTimeoutMs)) {
                Wh_Log(L"[F02/N10] Waiting for %zu aux thread(s) to exit cleanly (round %d)...", batch, round);
                for (size_t i = 0; i < batch; ++i) {
                    if (pending[idx + i].threadId) PostThreadMessageW(pending[idx + i].threadId, WM_QUIT, 0, 0);
                }
                waitBatchPumping(INFINITE);
            }
            for (size_t i = 0; i < batch; ++i) {
                if (hs[i]) CloseHandle(hs[i]);
            }
            idx += batch;
        }
        // Check if any aux thread spawned another aux thread (e.g. FinalizeRecWorkerProc) before exiting
        std::lock_guard<std::mutex> lk(g_auxThreadsMtx);
        if (g_auxThreads.empty()) break;
    }
}

struct GestureState {
    std::atomic<bool> prtScDown{ false };
    std::atomic<bool> colorKeyDown{ false };
    std::atomic<bool> longPressFired{ false };
    std::atomic<bool> waitingSecondTap{ false };
    std::atomic<ULONGLONG> firstTapUpMs{ 0 };
    std::atomic<ULONGLONG> downStartMs{ 0 };
    void Reset() {
        prtScDown.store(false);
        colorKeyDown.store(false);
        longPressFired.store(false);
        waitingSecondTap.store(false);
        firstTapUpMs.store(0);
        downStartMs.store(0);
    }
};
GestureState g_gesture;

// ============================================================================
// Utility, Color & Theme Helpers
// ============================================================================

template <typename T>
void SafeRelease(T** ppT) {
    if (ppT && *ppT) { (*ppT)->Release(); *ppT = nullptr; }
}

uint32_t NextRand(uint32_t& state) {
    state ^= state << 13; state ^= state >> 17; state ^= state << 5;
    return state ? state : 1u;
}

float Dist2D(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1, dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
}

float PointToSegmentDist(float px, float py, float x1, float y1, float x2, float y2) {
    float dx = x2 - x1, dy = y2 - y1;
    float lenSq = dx * dx + dy * dy;
    if (lenSq < 1e-4f) return Dist2D(px, py, x1, y1);
    float t = std::clamp(((px - x1) * dx + (py - y1) * dy) / lenSq, 0.0f, 1.0f);
    return Dist2D(px, py, x1 + t * dx, y1 + t * dy);
}

bool PointInRectF(float x, float y, const D2D1_RECT_F& r) {
    return x >= r.left && x <= r.right && y >= r.top && y <= r.bottom;
}

Vec2 RotatePoint(float px, float py, float cx, float cy, float deg) {
    if (std::fabs(deg) < 0.01f) return { px, py };
    float rad = deg * (kPi / 180.0f);
    float c = std::cos(rad), s = std::sin(rad);
    float dx = px - cx, dy = py - cy;
    return { cx + dx * c - dy * s, cy + dx * s + dy * c };
}

bool IsModifierDown(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

bool IsWindowsDarkMode() {
    DWORD val = 0, sz = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &val, &sz) == ERROR_SUCCESS) {
        return val == 0;
    }
    return true;
}

D2D1_COLOR_F HsvToColorF(float hDeg, float s, float v) {
    float c = v * s;
    float x = c * (1.0f - std::fabs(std::fmod(hDeg / 60.0f, 2.0f) - 1.0f));
    float m = v - c;
    float r = 0, g = 0, b = 0;
    if (hDeg < 60) { r = c; g = x; }
    else if (hDeg < 120) { r = x; g = c; }
    else if (hDeg < 180) { g = c; b = x; }
    else if (hDeg < 240) { g = x; b = c; }
    else if (hDeg < 300) { r = x; b = c; }
    else { r = c; b = x; }
    return D2D1::ColorF(r + m, g + m, b + m, 1.0f);
}

// Compute a control-dot color that NEVER matches the user's chosen shape color
D2D1_COLOR_F DistinctControlDotColor(const D2D1_COLOR_F& shapeCol, bool isMidpoint) {
    bool isWarm = (shapeCol.r > shapeCol.b + 0.15f);
    if (isMidpoint) {
        return isWarm ? D2D1::ColorF(0.05f, 0.85f, 0.92f, 1.0f) : D2D1::ColorF(1.0f, 0.55f, 0.12f, 1.0f);
    }
    return isWarm ? D2D1::ColorF(0.0f, 0.78f, 1.0f, 1.0f) : D2D1::ColorF(1.0f, 0.30f, 0.56f, 1.0f);
}

// Bounded retry helper defeats transient Windows clipboard locks (Win+V Clipboard History, Phone Link, RDP, browsers)
static bool OpenClipboardWithRetry(HWND preferredOwner = nullptr, int maxAttempts = 12, DWORD delayMs = 12) {
    HWND owner = (preferredOwner && IsWindow(preferredOwner)) ? preferredOwner : g_hostWnd.load(std::memory_order_acquire);
    if (owner && !IsWindow(owner)) owner = nullptr;
    for (int i = 0; i < maxAttempts; ++i) {
        if (OpenClipboard(owner)) return true;
        Sleep(delayMs);
    }
    return false;
}

void CopyTextToClipboard(const std::wstring& text) {
    if (text.empty()) return;
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!hMem) return;
    if (void* ptr = GlobalLock(hMem)) {
        memcpy(ptr, text.c_str(), bytes);
        GlobalUnlock(hMem);
        if (OpenClipboardWithRetry()) {
            EmptyClipboard();
            if (!SetClipboardData(CF_UNICODETEXT, hMem)) GlobalFree(hMem);
            CloseClipboard();
            return;
        }
    }
    GlobalFree(hMem);
}

void RgbToHsl(int r, int g, int b, int& outH, int& outS, int& outL) {
    float rf = r / 255.0f, gf = g / 255.0f, bf = b / 255.0f;
    float mx = std::max({ rf, gf, bf }), mn = std::min({ rf, gf, bf });
    float h = 0, s = 0, l = (mx + mn) * 0.5f;
    if (mx != mn) {
        float d = mx - mn;
        s = (l > 0.5f) ? d / (2.0f - mx - mn) : d / (mx + mn);
        if (mx == rf) h = (gf - bf) / d + (gf < bf ? 6.0f : 0.0f);
        else if (mx == gf) h = (bf - rf) / d + 2.0f;
        else h = (rf - gf) / d + 4.0f;
        h /= 6.0f;
    }
    outH = static_cast<int>(std::round(h * 360.0f));
    outS = static_cast<int>(std::round(s * 100.0f));
    outL = static_cast<int>(std::round(l * 100.0f));
}

// ============================================================================
// Settings Loader (Synced YAML + Runtime Wh_GetIntValue)
// ============================================================================

std::wstring FormatTimestampForFilename() {
    SYSTEMTIME st{}; GetLocalTime(&st);
    wchar_t buf[64]{};
    if (g_settings.use12HourFilename) {
        WORD h12 = st.wHour % 12;
        if (h12 == 0) h12 = 12;
        const wchar_t* ampm = (st.wHour >= 12) ? L"PM" : L"AM";
        swprintf_s(buf, L"%04u-%02u-%02u_%02u-%02u-%02u-%03u_%s",
            st.wYear, st.wMonth, st.wDay, h12, st.wMinute, st.wSecond, st.wMilliseconds, ampm);
    } else {
        swprintf_s(buf, L"%04u-%02u-%02u_%02u-%02u-%02u-%03u",
            st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    }
    return buf;
}

bool ReadSyncedBool(const wchar_t* yamlKey, const wchar_t* runtimeKey, bool preferYaml = false) {
    int defVal = Wh_GetIntSetting(yamlKey) != 0 ? 1 : 0;
    if (preferYaml) {
        Wh_SetIntValue(runtimeKey, defVal);
        return defVal != 0;
    }
    int stored = Wh_GetIntValue(runtimeKey, -1);
    return (stored == -1) ? (defVal != 0) : (stored != 0);
}

void WriteSyncedBool(const wchar_t* runtimeKey, bool value) {
    Wh_SetIntValue(runtimeKey, value ? 1 : 0);
}

int ReadSyncedEnum(int yamlVal, const wchar_t* runtimeKey, int minVal, int maxVal, bool preferYaml = false) {
    int clamped = std::clamp(yamlVal, minVal, maxVal);
    if (preferYaml) {
        Wh_SetIntValue(runtimeKey, clamped);
        return clamped;
    }
    int stored = Wh_GetIntValue(runtimeKey, -1);
    return (stored < minVal || stored > maxVal) ? clamped : stored;
}

void WriteSyncedEnum(const wchar_t* runtimeKey, int value) {
    Wh_SetIntValue(runtimeKey, value);
}

void LoadSettings(bool fromWindhawkSettings = false) {
    ModSettings s;
    s.showLaser = Wh_GetIntSetting(L"toolbarTools.showLaser") != 0;
    s.showRectangle = Wh_GetIntSetting(L"toolbarTools.showRectangle") != 0;
    s.showEllipse = ReadSyncedBool(L"toolbarTools.showEllipse", L"rt_showEllipse", fromWindhawkSettings);
    s.showDiamond = ReadSyncedBool(L"toolbarTools.showDiamond", L"rt_showDiamond", fromWindhawkSettings);
    s.showArrow = Wh_GetIntSetting(L"toolbarTools.showArrow") != 0;
    s.showLine = ReadSyncedBool(L"toolbarTools.showLine", L"rt_showLine", fromWindhawkSettings);
    s.showPen = ReadSyncedBool(L"toolbarTools.showPen", L"rt_showPen", fromWindhawkSettings);
    s.showHighlighter = ReadSyncedBool(L"toolbarTools.showHighlighter", L"rt_showHighlighter", fromWindhawkSettings);
    s.showText = ReadSyncedBool(L"toolbarTools.showText", L"rt_showText", fromWindhawkSettings);
    s.showBlur = ReadSyncedBool(L"toolbarTools.showBlur", L"rt_showBlur", fromWindhawkSettings);
    s.showStepBadge = ReadSyncedBool(L"toolbarTools.showStepBadge", L"rt_showStepBadge", fromWindhawkSettings);
    s.showEraser = ReadSyncedBool(L"toolbarTools.showEraser", L"rt_showEraser", fromWindhawkSettings);
    s.showActionFullScreen = ReadSyncedBool(L"toolbarActions.showFullScreen", L"rt_showActionFullScreen", fromWindhawkSettings);
    s.showActionExtractText = ReadSyncedBool(L"toolbarActions.showExtractText", L"rt_showActionExtractText", fromWindhawkSettings);
    s.showActionColorPicker = ReadSyncedBool(L"toolbarActions.showColorPicker", L"rt_showActionColorPicker", fromWindhawkSettings);
    s.showActionNativeSnip = ReadSyncedBool(L"toolbarActions.showNativeSnip", L"rt_showActionNativeSnip", fromWindhawkSettings);
    s.showActionPin = ReadSyncedBool(L"toolbarActions.showPinToScreen", L"rt_showActionPin", fromWindhawkSettings);
    s.showActionSave = ReadSyncedBool(L"toolbarActions.showSave", L"rt_showActionSave", fromWindhawkSettings);
    s.showActionCopy = ReadSyncedBool(L"toolbarActions.showCopy", L"rt_showActionCopy", fromWindhawkSettings);

    s.useEnhancedScreenRecorder = Wh_GetIntSetting(L"recording.useEnhancedScreenRecorder") != 0;
    s.postRecordingAutoOpen = ReadSyncedBool(L"recording.postRecordingAutoOpen", L"rt_postRecAutoOpen", fromWindhawkSettings);
    s.preferSnippingToolPlayer = ReadSyncedBool(L"recording.preferSnippingToolPlayer", L"rt_preferSnippingPlayer", fromWindhawkSettings);
    {
        WindhawkUtils::StringSetting mic = WindhawkUtils::StringSetting::make(L"recording.micDeviceName");
        s.micDeviceName = mic.get() ? mic.get() : L"";
    }
    s.enableSinglePrintScreen = Wh_GetIntSetting(L"capture.enableSinglePrintScreen") != 0;
    s.enableAnnotationOverlay = Wh_GetIntSetting(L"capture.enableAnnotationOverlay") != 0;
    s.replaceWinShiftS = Wh_GetIntSetting(L"capture.replaceWinShiftS") != 0;
    s.roundedScreenshotCorners = ReadSyncedBool(L"capture.roundedScreenshotCorners", L"rt_roundedCorners", fromWindhawkSettings);
    s.screenshotCornerRadius = std::clamp(Wh_GetIntSetting(L"capture.screenshotCornerRadius"), 0, 32);
    s.includeToolbarInScreenshot = ReadSyncedBool(L"capture.includeToolbarInScreenshot", L"rt_includeToolbar", fromWindhawkSettings);
    s.persistAcrossLockOrSleep = ReadSyncedBool(L"capture.persistAcrossLockOrSleep", L"rt_persistSleep", fromWindhawkSettings);
    s.resetToolOnHoverOut = ReadSyncedBool(L"capture.resetToolOnHoverOut", L"rt_resetHoverOut", fromWindhawkSettings);
    s.cardCopyPadding = std::clamp(Wh_GetIntSetting(L"capture.cardCopyPadding"), 0, 64);
    s.enableBeautifyCard = ReadSyncedBool(L"capture.enableBeautifyCard", L"rt_beautifyCard", fromWindhawkSettings);
    {
        WindhawkUtils::StringSetting bd = WindhawkUtils::StringSetting::make(L"capture.beautifyBackdrop");
        if (wcscmp(bd.get(), L"gradient") == 0) s.beautifyBackdrop = BeautifyBackdrop::SoftGradient;
        else if (wcscmp(bd.get(), L"transparent") == 0) s.beautifyBackdrop = BeautifyBackdrop::TransparentShadow;
        else s.beautifyBackdrop = BeautifyBackdrop::OledDark;
    }
    {
        WindhawkUtils::StringSetting ph = WindhawkUtils::StringSetting::make(L"capture.preCaptureHints");
        int yamlMode = 0;
        if (ph.get() && wcscmp(ph.get(), L"onboarding") == 0) yamlMode = 1;
        else if (ph.get() && wcscmp(ph.get(), L"off") == 0) yamlMode = 2;
        int resolved = ReadSyncedEnum(yamlMode, L"rt_preCaptureHints", 0, 2, fromWindhawkSettings);
        s.preCaptureHints = static_cast<PreCaptureHintsMode>(resolved);
    }
    s.escClosesAll = ReadSyncedBool(L"capture.escClosesAll", L"rt_escClosesAll", fromWindhawkSettings);

    {
        WindhawkUtils::StringSetting base = WindhawkUtils::StringSetting::make(L"storage.baseSaveFolder");
        s.baseSaveFolder = base.get() ? base.get() : L"";
    }
    {
        WindhawkUtils::StringSetting fmt = WindhawkUtils::StringSetting::make(L"storage.saveFormat");
        s.saveFormat = (wcscmp(fmt.get(), L"jpg") == 0) ? SaveFormat::Jpg : SaveFormat::Png;
    }
    s.use12HourFilename = Wh_GetIntSetting(L"storage.use12HourFilename") != 0;
    s.copyOnSave = Wh_GetIntSetting(L"storage.copyOnSave") != 0;

    s.enableColorPickerChord = Wh_GetIntSetting(L"colorPicker.enableColorPickerChord") != 0;
    {
        WindhawkUtils::StringSetting ck = WindhawkUtils::StringSetting::make(L"colorPicker.colorPickerKey");
        std::wstring raw = ck.get() ? ck.get() : L"C";
        std::wstring up;
        for (wchar_t ch : raw) if (ch != L' ') up.push_back(towupper(ch));
        // Support multi-key chords like "C", "+", "=", "Shift+=", "Ctrl+Shift+C", "Shift++"
        if (up == L"+") {
            s.colorPickerNeedShift = true; s.colorPickerVk = VK_OEM_PLUS;
        } else if (up == L"=") {
            s.colorPickerVk = VK_OEM_PLUS;
        } else {
            size_t pos = 0;
            std::wstring keyTok = up;
            while ((pos = keyTok.find(L'+')) != std::wstring::npos && pos + 1 < keyTok.size()) {
                std::wstring mod = keyTok.substr(0, pos);
                if (mod == L"SHIFT") s.colorPickerNeedShift = true;
                else if (mod == L"CTRL" || mod == L"CONTROL") s.colorPickerNeedCtrl = true;
                else if (mod == L"ALT") s.colorPickerNeedAlt = true;
                keyTok = keyTok.substr(pos + 1);
            }
            if (keyTok == L"+" || keyTok == L"PLUS") { s.colorPickerNeedShift = true; s.colorPickerVk = VK_OEM_PLUS; }
            else if (keyTok == L"=" || keyTok == L"EQUALS") s.colorPickerVk = VK_OEM_PLUS;
            else if (keyTok == L"-" || keyTok == L"MINUS") s.colorPickerVk = VK_OEM_MINUS;
            else if (keyTok.size() == 1 && ((keyTok[0] >= L'A' && keyTok[0] <= L'Z') || (keyTok[0] >= L'0' && keyTok[0] <= L'9')))
                s.colorPickerVk = static_cast<WORD>(keyTok[0]);
        }
    }
    {
        WindhawkUtils::StringSetting cf = WindhawkUtils::StringSetting::make(L"colorPicker.defaultColorFormat");
        if (wcscmp(cf.get(), L"rgb") == 0) s.defaultColorFormat = ColorFormat::Rgb;
        else if (wcscmp(cf.get(), L"hsl") == 0) s.defaultColorFormat = ColorFormat::Hsl;
        else s.defaultColorFormat = ColorFormat::Hex;
    }

    s.ocrAutoCopy = ReadSyncedBool(L"ocr.ocrAutoCopy", L"rt_ocrAutoCopy", fromWindhawkSettings);
    s.ocrRemoveLineBreaks = ReadSyncedBool(L"ocr.ocrRemoveLineBreaks", L"rt_ocrRemoveBreaks", fromWindhawkSettings);
    {
        WindhawkUtils::StringSetting om = WindhawkUtils::StringSetting::make(L"ocr.ocrOutputMode");
        int yamlMode = 0;
        if (om.get() && wcscmp(om.get(), L"code") == 0) yamlMode = 1;
        else if (om.get() && wcscmp(om.get(), L"table") == 0) yamlMode = 2;
        else if (om.get() && wcscmp(om.get(), L"raw") == 0) yamlMode = 3;
        s.ocrOutputMode = ReadSyncedEnum(yamlMode, L"rt_ocrOutputMode", 0, 3, fromWindhawkSettings);
    }
    {
        WindhawkUtils::StringSetting jf = WindhawkUtils::StringSetting::make(L"ocr.ocrJunkFilter");
        if (jf.get() && wcscmp(jf.get(), L"off") == 0) s.ocrJunkFilter = 0;
        else if (jf.get() && wcscmp(jf.get(), L"strict") == 0) s.ocrJunkFilter = 2;
        else s.ocrJunkFilter = 1;
    }
    {
        WindhawkUtils::StringSetting ol = WindhawkUtils::StringSetting::make(L"ocr.ocrLanguage");
        std::wstring raw = ol.get() ? ol.get() : L"";
        while (!raw.empty() && iswspace(raw.front())) raw.erase(raw.begin());
        while (!raw.empty() && iswspace(raw.back())) raw.pop_back();
        if (_wcsicmp(raw.c_str(), L"auto") == 0) raw.clear();
        s.ocrLanguage = std::move(raw);
    }
    {
        WindhawkUtils::StringSetting dp = WindhawkUtils::StringSetting::make(L"ocr.ocrMixedThemeDualPass");
        s.ocrMixedThemeDualPass = !(dp.get() && wcscmp(dp.get(), L"off") == 0);
    }
    {
        WindhawkUtils::StringSetting gr = WindhawkUtils::StringSetting::make(L"safety.geometryRealizations");
        s.enableGeometryRealizations = !(gr.get() && wcscmp(gr.get(), L"off") == 0);
    }

    s.defaultSketchyStyle = Wh_GetIntSetting(L"drawing.defaultSketchyStyle") != 0;
    s.defaultStrokeWidth = std::clamp(Wh_GetIntSetting(L"drawing.defaultStrokeWidth"), 1, 12);
    s.defaultFillOpacity = std::clamp(Wh_GetIntSetting(L"drawing.defaultFillOpacity"), 10, 80);
    s.defaultStepCalloutWithText = Wh_GetIntSetting(L"drawing.defaultStepCalloutWithText") != 0;

    s.enableLiveRecordingMode = Wh_GetIntSetting(L"liveRecording.enableLiveRecordingMode") != 0;
    s.autoLiveStandbyOnRecord = ReadSyncedBool(L"liveRecording.autoLiveStandbyOnRecord", L"rt_autoLiveStandby", fromWindhawkSettings);
    s.laserFadeMs = std::clamp(Wh_GetIntSetting(L"liveRecording.laserFadeMs"), 250, 2000);
    s.liveAutoFadeShapes = Wh_GetIntSetting(L"liveRecording.liveAutoFadeShapes") != 0;
    s.liveFadeDurationMs = std::clamp(Wh_GetIntSetting(L"liveRecording.liveFadeDurationMs"), 1000, 10000);

    s.enableDoublePrintScreenText = Wh_GetIntSetting(L"gestures.enableDoublePrintScreenText") != 0;
    s.doubleTapTimeoutMs = std::clamp(Wh_GetIntSetting(L"gestures.doubleTapTimeoutMs"), 120, 350);
    s.ignoreMouseClicksDuringDoubleTap = Wh_GetIntSetting(L"gestures.ignoreMouseClicksDuringDoubleTap") != 0;
    s.enableLongPressRecord = Wh_GetIntSetting(L"gestures.enableLongPressRecord") != 0;
    s.longPressMs = std::clamp(Wh_GetIntSetting(L"gestures.longPressMs"), 350, 1200);
    {
        WindhawkUtils::StringSetting rec = WindhawkUtils::StringSetting::make(L"gestures.recordShortcut");
        if (wcscmp(rec.get(), L"both") == 0) s.recordShortcut = RecordShortcutMode::Both;
        else if (wcscmp(rec.get(), L"ctrl") == 0) s.recordShortcut = RecordShortcutMode::Ctrl;
        else if (wcscmp(rec.get(), L"shift") == 0) s.recordShortcut = RecordShortcutMode::Shift;
        else s.recordShortcut = RecordShortcutMode::Disabled;
    }

    {
        WindhawkUtils::StringSetting fs = WindhawkUtils::StringSetting::make(L"safety.fullscreenBehavior");
        s.fullscreenBehavior = (wcscmp(fs.get(), L"hide") == 0) ? FullscreenBehavior::Hide : FullscreenBehavior::Allow;
    }
    {
        WindhawkUtils::StringSetting pt = WindhawkUtils::StringSetting::make(L"safety.performanceTier");
        if (wcscmp(pt.get(), L"low") == 0) s.performanceTier = PerformanceTier::Low;
        else if (wcscmp(pt.get(), L"high") == 0) s.performanceTier = PerformanceTier::High;
        else s.performanceTier = PerformanceTier::Auto;
    }
    {
        WindhawkUtils::StringSetting cap = WindhawkUtils::StringSetting::make(L"safety.captureBehavior");
        s.captureBehavior = (wcscmp(cap.get(), L"exclude") == 0) ? CaptureBehavior::Exclude : CaptureBehavior::Hide;
    }
    s.disableWinShiftS = Wh_GetIntSetting(L"safety.disableWinShiftS") != 0;
    s.disableWinShiftT = Wh_GetIntSetting(L"safety.disableWinShiftT") != 0;
    s.disableWinShiftR = Wh_GetIntSetting(L"safety.disableWinShiftR") != 0;

    g_settings = std::move(s);
    g_hookState.SyncFromSettings(g_settings);
    Wh_Log(L"Settings loaded: enhancedRec=%d singlePrtSc=%d overlay=%d dblTap=%d longPress=%d colorChord=%d",
        g_settings.useEnhancedScreenRecorder ? 1 : 0,
        g_settings.enableSinglePrintScreen ? 1 : 0,
        g_settings.enableAnnotationOverlay ? 1 : 0,
        g_settings.enableDoublePrintScreenText ? 1 : 0,
        g_settings.enableLongPressRecord ? 1 : 0,
        g_settings.enableColorPickerChord ? 1 : 0);
}

// ============================================================================
// Capture Guard, Fullscreen Gate & Safe Native Shortcuts
// ============================================================================

bool IsNativeCaptureOverlayActive() {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    DWORD pid = 0; GetWindowThreadProcessId(fg, &pid);
    if (!pid) return false;
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) return false;
    wchar_t path[MAX_PATH]{}; DWORD len = ARRAYSIZE(path);
    bool isCap = false;
    if (QueryFullProcessImageNameW(hProc, 0, path, &len)) {
        const wchar_t* name = wcsrchr(path, L'\\'); name = name ? name + 1 : path;
        if (_wcsicmp(name, L"ScreenClippingHost.exe") == 0 || _wcsicmp(name, L"GameBar.exe") == 0) {
            isCap = true;
        } else if (_wcsicmp(name, L"SnippingTool.exe") == 0) {
            // Only block when Snipping Tool is showing an active borderless topmost capture overlay,
            // NEVER when the user is viewing a post-recording or post-screenshot editor window!
            LONG_PTR st = GetWindowLongPtrW(fg, GWL_STYLE);
            LONG_PTR ex = GetWindowLongPtrW(fg, GWL_EXSTYLE);
            if ((ex & WS_EX_TOPMOST) != 0 && (st & WS_CAPTION) == 0) isCap = true;
        }
    }
    CloseHandle(hProc);
    return isCap;
}

bool IsFullscreenAppActive() {
    QUERY_USER_NOTIFICATION_STATE state = QUNS_ACCEPTS_NOTIFICATIONS;
    if (SUCCEEDED(SHQueryUserNotificationState(&state))) {
        if (state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN || state == QUNS_PRESENTATION_MODE) return true;
    }
    HWND fg = GetForegroundWindow();
    if (!fg || fg == GetDesktopWindow() || fg == GetShellWindow()) return false;
    DWORD fgPid = 0; GetWindowThreadProcessId(fg, &fgPid);
    if (fgPid == GetCurrentProcessId()) return false;
    wchar_t cls[64]{};
    if (GetClassNameW(fg, cls, ARRAYSIZE(cls)) && (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0)) return false;
    RECT wr{}; if (!GetWindowRect(fg, &wr)) return false;
    HMONITOR mon = MonitorFromWindow(fg, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{}; mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(mon, &mi)) return false;
    return ((GetWindowLongW(fg, GWL_STYLE) & WS_CAPTION) == 0) &&
           wr.left <= mi.rcMonitor.left && wr.top <= mi.rcMonitor.top &&
           wr.right >= mi.rcMonitor.right && wr.bottom >= mi.rcMonitor.bottom;
}

void SendWinShiftKey(WORD vk) {
    std::vector<INPUT> seq;
    std::vector<WORD> releasedMods;
    auto pushKey = [&](WORD key, bool up) {
        INPUT in{}; in.type = INPUT_KEYBOARD; in.ki.wVk = key;
        in.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0; in.ki.dwExtraInfo = kModExtraInfo;
        seq.push_back(in);
    };
    const WORD kMods[] = { VK_LCONTROL, VK_RCONTROL, VK_LMENU, VK_RMENU };
    for (WORD m : kMods) {
        if (IsModifierDown(m)) {
            pushKey(m, true);
            releasedMods.push_back(m);
        }
    }
    pushKey(VK_LWIN, false); pushKey(VK_LSHIFT, false);
    pushKey(vk, false); pushKey(vk, true);
    pushKey(VK_LSHIFT, true); pushKey(VK_LWIN, true);
    UINT sent = SendInput(static_cast<UINT>(seq.size()), seq.data(), sizeof(INPUT));
    if (sent != static_cast<UINT>(seq.size())) {
        Wh_Log(L"[F16/N19] SendWinShiftKey(0x%02X) partial SendInput: %u/%zu (err=%lu)",
               static_cast<unsigned>(vk), sent, seq.size(), GetLastError());
        // N19: Release any synthetic keys whose key-down was injected without its matching key-up
        std::vector<WORD> stuckKeys;
        for (UINT i = 0; i < sent && i < static_cast<UINT>(seq.size()); ++i) {
            WORD k = seq[i].ki.wVk;
            bool isUp = (seq[i].ki.dwFlags & KEYEVENTF_KEYUP) != 0;
            if (!isUp) {
                stuckKeys.push_back(k);
            } else {
                auto it = std::find(stuckKeys.begin(), stuckKeys.end(), k);
                if (it != stuckKeys.end()) stuckKeys.erase(it);
            }
        }
        if (!stuckKeys.empty()) {
            std::vector<INPUT> rollback;
            for (auto it = stuckKeys.rbegin(); it != stuckKeys.rend(); ++it) {
                INPUT in{}; in.type = INPUT_KEYBOARD; in.ki.wVk = *it;
                in.ki.dwFlags = KEYEVENTF_KEYUP; in.ki.dwExtraInfo = kModExtraInfo;
                rollback.push_back(in);
            }
            SendInput(static_cast<UINT>(rollback.size()), rollback.data(), sizeof(INPUT));
        }
    }
    // F16: Restore any modifier keys that the user is still physically holding
    if (!releasedMods.empty()) {
        std::vector<INPUT> restore;
        for (WORD m : releasedMods) {
            if (GetAsyncKeyState(m) & 0x8000) {
                INPUT in{}; in.type = INPUT_KEYBOARD; in.ki.wVk = m;
                in.ki.dwFlags = 0; in.ki.dwExtraInfo = kModExtraInfo;
                restore.push_back(in);
            }
        }
        if (!restore.empty()) {
            SendInput(static_cast<UINT>(restore.size()), restore.data(), sizeof(INPUT));
        }
    }
}

// ============================================================================
// Vector Renderer (Rough.js Engine + Direct2D Icon Library)
// ============================================================================

struct RoughOptions {
    float roughness = 1.0f;
    float bowing = 1.0f;
    float maxRandomnessOffset = 2.0f;
    int curveStepCount = 9;
    float curveFitting = 0.95f;
    bool disableMultiStroke = false;
};

class VectorRenderer {
public:
    ID2D1Factory* factory = nullptr;
    IDWriteFactory* dwrite = nullptr;
    ID2D1StrokeStyle* solidStyle = nullptr;
    ID2D1StrokeStyle* dashedStyle = nullptr;
    ID2D1StrokeStyle* cropDashStyle = nullptr;

    bool Init() {
        if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &factory))) return false;
        if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(&dwrite)))) {
            Shutdown(); return false;
        }
        D2D1_STROKE_STYLE_PROPERTIES solidProps = D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND, 10.0f, D2D1_DASH_STYLE_SOLID, 0.0f);
        factory->CreateStrokeStyle(solidProps, nullptr, 0, &solidStyle);

        const float dashPattern[] = { 4.2f, 3.0f };
        D2D1_STROKE_STYLE_PROPERTIES dashProps = D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND, 10.0f, D2D1_DASH_STYLE_CUSTOM, 0.0f);
        factory->CreateStrokeStyle(dashProps, dashPattern, ARRAYSIZE(dashPattern), &dashedStyle);

        const float cropDash[] = { 6.0f, 4.0f };
        D2D1_STROKE_STYLE_PROPERTIES cropProps = D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_FLAT, D2D1_CAP_STYLE_FLAT, D2D1_CAP_STYLE_FLAT, D2D1_LINE_JOIN_MITER, 10.0f, D2D1_DASH_STYLE_CUSTOM, 0.0f);
        factory->CreateStrokeStyle(cropProps, cropDash, ARRAYSIZE(cropDash), &cropDashStyle);
        return true;
    }

    struct CachedTextFmt {
        int sizeKey = 0;
        bool centered = false;
        bool isCountdown = false;
        IDWriteTextFormat* fmt = nullptr;
    };
    mutable std::vector<CachedTextFmt> textFmtCache;

    // Device-independent DirectWrite format cache (Microsoft Learn: reuse IDWriteTextFormat across frames)
    IDWriteTextFormat* GetCachedHandwritingFormat(float fontSize, bool centered) const {
        if (!dwrite) return nullptr;
        int key = std::clamp(static_cast<int>(std::round(fontSize * 2.0f)), 16, 200);
        for (const auto& e : textFmtCache) {
            if (!e.isCountdown && e.sizeKey == key && e.centered == centered && e.fmt) return e.fmt;
        }
        IDWriteTextFormat* fmt = nullptr;
        if (SUCCEEDED(dwrite->CreateTextFormat(L"Segoe Print", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, key * 0.5f, L"en-us", &fmt)) && fmt) {
            if (centered) {
                fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
            if (textFmtCache.size() >= 24) { SafeRelease(&textFmtCache.front().fmt); textFmtCache.erase(textFmtCache.begin()); }
            textFmtCache.push_back({ key, centered, false, fmt });
            return fmt;
        }
        return nullptr;
    }

    IDWriteTextFormat* GetCachedCountdownFormat(float fontSize) const {
        if (!dwrite) return nullptr;
        int key = std::clamp(static_cast<int>(std::round(fontSize * 2.0f)), 24, 240);
        for (const auto& e : textFmtCache) {
            if (e.isCountdown && e.sizeKey == key && e.fmt) return e.fmt;
        }
        IDWriteTextFormat* fmt = nullptr;
        if (SUCCEEDED(dwrite->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, key * 0.5f, L"en-us", &fmt)) && fmt) {
            fmt->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            fmt->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            if (textFmtCache.size() >= 24) { SafeRelease(&textFmtCache.front().fmt); textFmtCache.erase(textFmtCache.begin()); }
            textFmtCache.push_back({ key, true, true, fmt });
            return fmt;
        }
        return nullptr;
    }

    // N07 + P02: O(1) LRU Direct2D path geometry cache for Rough.js & chunked vector strokes
    struct CachedGeom {
        uint64_t key = 0;
        ID2D1PathGeometry* path = nullptr;
    };
    mutable std::list<CachedGeom> geomCache;
    mutable std::unordered_map<uint64_t, std::list<CachedGeom>::iterator> geomIndex;
    static constexpr size_t kMaxGeomCache = 1024;

    static uint64_t MixHash64(uint64_t h, uint64_t v) {
        h ^= v + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
        return h;
    }

    static uint64_t FloatKey(float f) {
        int32_t q = static_cast<int32_t>(std::round(f * 16.0f));
        return static_cast<uint64_t>(static_cast<uint32_t>(q));
    }

    ID2D1PathGeometry* FindCachedGeom(uint64_t key) const {
        auto it = geomIndex.find(key);
        if (it == geomIndex.end() || !it->second->path) return nullptr;
        geomCache.splice(geomCache.begin(), geomCache, it->second);
        return it->second->path;
    }

    void StoreCachedGeom(uint64_t key, ID2D1PathGeometry* path) const {
        if (!path) return;
        auto it = geomIndex.find(key);
        if (it != geomIndex.end()) {
            SafeRelease(&it->second->path);
            it->second->path = path;
            geomCache.splice(geomCache.begin(), geomCache, it->second);
            return;
        }
        while (geomCache.size() >= kMaxGeomCache) {
            auto& back = geomCache.back();
            geomIndex.erase(back.key);
            SafeRelease(&back.path);
            geomCache.pop_back();
        }
        geomCache.push_front({ key, path });
        geomIndex[key] = geomCache.begin();
    }

    struct CachedBlurBmp {
        uint64_t key = 0;
        uint32_t shapeId = 0;
        ID2D1Bitmap* bmp = nullptr;
        ID2D1BitmapBrush* bmpBrush = nullptr;
    };
    mutable std::list<CachedBlurBmp> blurCache;
    mutable std::unordered_map<uint64_t, std::list<CachedBlurBmp>::iterator> blurIndex;
    static constexpr size_t kMaxBlurCache = 48;

    // D2D1.2 Geometry Realizations cache (device-dependent GPU tessellation cache with Low-Tier / High-Tier caps)
    struct CachedRealization {
        uint64_t key = 0;
        ID2D1GeometryRealization* real = nullptr;
    };
    mutable std::list<CachedRealization> realizationCache;
    mutable std::unordered_map<uint64_t, std::list<CachedRealization>::iterator> realizationIndex;
    static constexpr size_t kMaxRealizationHigh = 192;
    static constexpr size_t kMaxRealizationLow = 48;

    // Pooled scratch buffers for Laser DrawTaperedRibbon (zero per-frame heap allocations)
    mutable std::vector<Vec2> scratchLeftEdge;
    mutable std::vector<Vec2> scratchRightEdge;

    CachedBlurBmp* FindCachedBlurEntry(uint64_t key) const {
        auto it = blurIndex.find(key);
        if (it == blurIndex.end() || !it->second->bmp) return nullptr;
        blurCache.splice(blurCache.begin(), blurCache, it->second);
        return &(*it->second);
    }

    CachedBlurBmp* StoreCachedBlur(uint64_t key, uint32_t shapeId, ID2D1RenderTarget* rt, ID2D1Bitmap* bmp) const {
        if (!bmp) return nullptr;
        ID2D1BitmapBrush* bb = nullptr;
        if (rt) {
            D2D1_BITMAP_BRUSH_PROPERTIES bbp = D2D1::BitmapBrushProperties(
                D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            rt->CreateBitmapBrush(bmp, &bbp, nullptr, &bb);
        }
        auto it = blurIndex.find(key);
        if (it != blurIndex.end()) {
            SafeRelease(&it->second->bmpBrush);
            SafeRelease(&it->second->bmp);
            it->second->shapeId = shapeId;
            it->second->bmp = bmp;
            it->second->bmpBrush = bb;
            blurCache.splice(blurCache.begin(), blurCache, it->second);
            return &(*it->second);
        }
        while (blurCache.size() >= kMaxBlurCache) {
            auto& back = blurCache.back();
            blurIndex.erase(back.key);
            SafeRelease(&back.bmpBrush);
            SafeRelease(&back.bmp);
            blurCache.pop_back();
        }
        blurCache.push_front({ key, shapeId, bmp, bb });
        blurIndex[key] = blurCache.begin();
        return &blurCache.front();
    }

    void InvalidateBlurForShape(uint32_t shapeId) const {
        if (shapeId == 0) return;
        for (auto it = blurCache.begin(); it != blurCache.end(); ) {
            if (it->shapeId == shapeId) {
                blurIndex.erase(it->key);
                SafeRelease(&it->bmpBrush);
                SafeRelease(&it->bmp);
                it = blurCache.erase(it);
            } else {
                ++it;
            }
        }
    }

    void DrawPathOptimized(ID2D1RenderTarget* rt, ID2D1PathGeometry* path, uint64_t geomKey,
                           ID2D1Brush* brush, float strokeWidth, ID2D1StrokeStyle* style, bool lowTier) const {
        if (!rt || !path || !brush) return;
        if (g_settings.enableGeometryRealizations) {
            ID2D1DeviceContext1* dc1 = nullptr;
            if (SUCCEEDED(rt->QueryInterface(__uuidof(ID2D1DeviceContext1), reinterpret_cast<void**>(&dc1))) && dc1) {
                uint64_t rKey = MixHash64(0x5245414CULL, static_cast<uint64_t>(reinterpret_cast<uintptr_t>(rt)));
                rKey = MixHash64(rKey, geomKey);
                rKey = MixHash64(rKey, FloatKey(strokeWidth));
                rKey = MixHash64(rKey, static_cast<uint64_t>(reinterpret_cast<uintptr_t>(style)));
                ID2D1GeometryRealization* real = nullptr;
                auto it = realizationIndex.find(rKey);
                if (it != realizationIndex.end() && it->second->real) {
                    realizationCache.splice(realizationCache.begin(), realizationCache, it->second);
                    real = it->second->real;
                } else {
                    if (SUCCEEDED(dc1->CreateStrokedGeometryRealization(
                            path, D2D1_DEFAULT_FLATTENING_TOLERANCE, strokeWidth, style, &real)) && real) {
                        size_t cap = lowTier ? kMaxRealizationLow : kMaxRealizationHigh;
                        while (realizationCache.size() >= cap) {
                            auto& back = realizationCache.back();
                            realizationIndex.erase(back.key);
                            SafeRelease(&back.real);
                            realizationCache.pop_back();
                        }
                        realizationCache.push_front({ rKey, real });
                        realizationIndex[rKey] = realizationCache.begin();
                    }
                }
                if (real) {
                    dc1->DrawGeometryRealization(real, brush);
                    dc1->Release();
                    return;
                }
                dc1->Release();
            }
        }
        rt->DrawGeometry(path, brush, strokeWidth, style);
    }

    struct CachedTextLayout {
        uint64_t key = 0;
        IDWriteTextLayout* layout = nullptr;
    };
    mutable std::list<CachedTextLayout> textLayoutCache;
    mutable std::unordered_map<uint64_t, std::list<CachedTextLayout>::iterator> textLayoutIndex;
    static constexpr size_t kMaxTextLayoutCache = 256;

    IDWriteTextLayout* GetCachedTextLayout(const std::wstring& txt, IDWriteTextFormat* fmt, float fontSize, bool centered, float maxW, float maxH, bool nearPara, bool wordWrap = false) const {
        if (!dwrite || !fmt || txt.empty()) return nullptr;
        uint64_t key = MixHash64(0x544C4159ULL, FloatKey(fontSize));
        key = MixHash64(key, (centered ? 4ULL : 0ULL) | (nearPara ? 2ULL : 0ULL) | (wordWrap ? 1ULL : 0ULL));
        key = MixHash64(key, FloatKey(maxW));
        key = MixHash64(key, FloatKey(maxH));
        key = MixHash64(key, static_cast<uint64_t>(txt.size()));
        for (wchar_t ch : txt) key = MixHash64(key, static_cast<uint64_t>(ch));
        auto it = textLayoutIndex.find(key);
        if (it != textLayoutIndex.end() && it->second->layout) {
            textLayoutCache.splice(textLayoutCache.begin(), textLayoutCache, it->second);
            return it->second->layout;
        }
        IDWriteTextLayout* tl = nullptr;
        if (SUCCEEDED(dwrite->CreateTextLayout(txt.c_str(), static_cast<UINT32>(txt.size()), fmt, maxW, maxH, &tl)) && tl) {
            if (nearPara) tl->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            if (wordWrap) tl->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
            while (textLayoutCache.size() >= kMaxTextLayoutCache) {
                auto& back = textLayoutCache.back();
                textLayoutIndex.erase(back.key);
                SafeRelease(&back.layout);
                textLayoutCache.pop_back();
            }
            textLayoutCache.push_front({ key, tl });
            textLayoutIndex[key] = textLayoutCache.begin();
            return tl;
        }
        return nullptr;
    }

    void ClearDeviceCaches() const {
        for (auto& b : blurCache) { SafeRelease(&b.bmpBrush); SafeRelease(&b.bmp); }
        blurCache.clear();
        blurIndex.clear();
        for (auto& r : realizationCache) SafeRelease(&r.real);
        realizationCache.clear();
        realizationIndex.clear();
    }

    void Shutdown() {
        ClearDeviceCaches();
        for (auto& tl : textLayoutCache) SafeRelease(&tl.layout);
        textLayoutCache.clear();
        textLayoutIndex.clear();
        for (auto& g : geomCache) SafeRelease(&g.path);
        geomCache.clear();
        geomIndex.clear();
        for (auto& e : textFmtCache) SafeRelease(&e.fmt);
        textFmtCache.clear();
        SafeRelease(&cropDashStyle); SafeRelease(&dashedStyle); SafeRelease(&solidStyle);
        SafeRelease(&dwrite); SafeRelease(&factory);
    }

    ID2D1StrokeStyle* GetStrokeStyle(StrokePattern p) const { return (p == StrokePattern::Dashed) ? dashedStyle : solidStyle; }

    static RoughOptions MakeOptions(bool sketchy, bool lowTier) {
        RoughOptions o;
        o.roughness = sketchy ? 1.38f : 0.0f;
        o.bowing = sketchy ? 1.28f : 0.0f;
        o.maxRandomnessOffset = 2.2f;
        o.disableMultiStroke = lowTier;
        return o;
    }

    static float RoughOffset(float minVal, float maxVal, const RoughOptions& o, uint32_t& rng, float gain = 1.0f) {
        return o.roughness * gain * ((static_cast<float>(NextRand(rng) & 0xFFFF) / 65535.0f) * (maxVal - minVal) + minVal);
    }

    static float RoughOffsetOpt(float x, const RoughOptions& o, uint32_t& rng, float gain = 1.0f) { return RoughOffset(-x, x, o, rng, gain); }

    void AddRoughLineToSink(ID2D1GeometrySink* sink, float x1, float y1, float x2, float y2, const RoughOptions& o, uint32_t& rng, bool overlay) const {
        float lenSq = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2), len = std::sqrt(lenSq);
        float gain = (len < 200.0f) ? 1.0f : (len > 500.0f ? 0.4f : (-0.0016668f * len + 1.233334f));
        float offset = o.maxRandomnessOffset;
        if ((offset * offset * 100.0f) > lenSq) offset = len / 10.0f;
        float halfOffset = offset * 0.5f;
        float diverge = 0.2f + (static_cast<float>(NextRand(rng) & 0xFFFF) / 65535.0f) * 0.2f;
        float midX = RoughOffsetOpt(o.bowing * o.maxRandomnessOffset * (y2 - y1) / 200.0f, o, rng, gain);
        float midY = RoughOffsetOpt(o.bowing * o.maxRandomnessOffset * (x1 - x2) / 200.0f, o, rng, gain);
        auto j = [&]() { return RoughOffsetOpt(overlay ? halfOffset : offset, o, rng, gain); };
        sink->BeginFigure(D2D1::Point2F(x1 + j(), y1 + j()), D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddBezier(D2D1::BezierSegment(
            D2D1::Point2F(midX + x1 + (x2 - x1) * diverge + j(), midY + y1 + (y2 - y1) * diverge + j()),
            D2D1::Point2F(midX + x1 + 2.0f * (x2 - x1) * diverge + j(), midY + y1 + 2.0f * (y2 - y1) * diverge + j()),
            D2D1::Point2F(x2 + j(), y2 + j())));
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
    }

    // A1: Local-space canonical horizontal segment (0,0)->(len,0) reused at any position/angle via GPU Rotation*Translation
    void DrawRoughSegment(ID2D1RenderTarget* rt, ID2D1Brush* brush, ID2D1StrokeStyle* style, float x1, float y1, float x2, float y2, float width, bool sketchy, uint32_t& rng, bool lowTier) const {
        RoughOptions o = MakeOptions(sketchy, lowTier);
        float dx = x2 - x1, dy = y2 - y1;
        float len = std::sqrt(dx * dx + dy * dy);
        if (o.roughness <= 0.01f || len < 4.0f) {
            rt->DrawLine(D2D1::Point2F(x1, y1), D2D1::Point2F(x2, y2), brush, width, style);
            return;
        }
        uint32_t localRng = rng;
        rng = NextRand(rng);
        // Key ONLY on canonical length + seed + tier (translation & rotation invariant for arrowheads, lines, diamonds!)
        uint64_t key = MixHash64(0x53454732ULL, FloatKey(len));
        key = MixHash64(key, (static_cast<uint64_t>(localRng) << 1) | (lowTier ? 1ULL : 0ULL));
        ID2D1PathGeometry* path = FindCachedGeom(key);
        if (!path) {
            if (SUCCEEDED(factory->CreatePathGeometry(&path)) && path) {
                ID2D1GeometrySink* sink = nullptr;
                if (SUCCEEDED(path->Open(&sink))) {
                    AddRoughLineToSink(sink, 0.0f, 0.0f, len, 0.0f, o, localRng, false);
                    if (!o.disableMultiStroke) AddRoughLineToSink(sink, 0.0f, 0.0f, len, 0.0f, o, localRng, true);
                    sink->Close(); sink->Release();
                }
                StoreCachedGeom(key, path);
            }
        }
        if (path) {
            D2D1_MATRIX_3X2_F prevTf{};
            rt->GetTransform(&prevTf);
            float angleDeg = std::atan2(dy, dx) * (180.0f / kPi);
            rt->SetTransform(D2D1::Matrix3x2F::Rotation(angleDeg) * D2D1::Matrix3x2F::Translation(x1, y1) * prevTf);
            DrawPathOptimized(rt, path, key, brush, width, style, lowTier);
            rt->SetTransform(prevTf);
        }
    }

    // A1: Local-space canonical (0,0)->(w,h) Rough.js rectangle reused at any position via GPU Translation
    void DrawSmoothRoughRect(ID2D1RenderTarget* rt, ID2D1Brush* brush, ID2D1StrokeStyle* style, const D2D1_RECT_F& r, float width, bool sketchy, uint32_t& rng, bool lowTier) const {
        float w = r.right - r.left, h = r.bottom - r.top;
        if (!sketchy || w < 10.0f || h < 10.0f) {
            rt->DrawRectangle(r, brush, width, style);
            return;
        }
        uint32_t localRng = rng;
        rng = NextRand(rng);
        // Key ONLY on local (w, h, seed, tier) so moving or duplicating a rectangle is a 100% GPU-transform cache hit!
        uint64_t key = MixHash64(0x52454356ULL, FloatKey(w));
        key = MixHash64(key, FloatKey(h));
        key = MixHash64(key, (static_cast<uint64_t>(localRng) << 1) | (lowTier ? 1ULL : 0ULL));
        ID2D1PathGeometry* path = FindCachedGeom(key);
        if (!path) {
            float cr = std::min(14.0f, std::min(w, h) * 0.22f);
            RoughOptions o = MakeOptions(true, lowTier);
            int passes = o.disableMultiStroke ? 1 : 2;
            const float k = 0.5522847f;
            if (SUCCEEDED(factory->CreatePathGeometry(&path)) && path) {
                ID2D1GeometrySink* sink = nullptr;
                if (SUCCEEDED(path->Open(&sink))) {
                    auto addRoughArc = [&](float sx, float sy, float c1x, float c1y, float c2x, float c2y, float ex, float ey, bool overlay) {
                        float aOff = overlay ? (o.maxRandomnessOffset * 0.42f) : (o.maxRandomnessOffset * 0.72f);
                        auto aj = [&]() { return RoughOffsetOpt(aOff, o, localRng, 0.85f); };
                        sink->BeginFigure(D2D1::Point2F(sx + aj(), sy + aj()), D2D1_FIGURE_BEGIN_HOLLOW);
                        sink->AddBezier(D2D1::BezierSegment(
                            D2D1::Point2F(c1x + aj(), c1y + aj()),
                            D2D1::Point2F(c2x + aj(), c2y + aj()),
                            D2D1::Point2F(ex + aj(), ey + aj())));
                        sink->EndFigure(D2D1_FIGURE_END_OPEN);
                    };
                    for (int p = 0; p < passes; ++p) {
                        bool overlay = (p == 1);
                        // 4 authentic Rough.js cubic-Bezier sides in local (0,0)->(w,h) space
                        AddRoughLineToSink(sink, cr, 0.0f,     w - cr, 0.0f,   o, localRng, overlay);
                        AddRoughLineToSink(sink, w, cr,        w, h - cr,      o, localRng, overlay);
                        AddRoughLineToSink(sink, w - cr, h,    cr, h,          o, localRng, overlay);
                        AddRoughLineToSink(sink, 0.0f, h - cr, 0.0f, cr,       o, localRng, overlay);
                        // 4 hand-jittered rounded corner arcs in local space
                        addRoughArc(w - cr, 0.0f, w - cr * (1 - k), 0.0f, w, cr * (1 - k),     w, cr,        overlay);
                        addRoughArc(w, h - cr,    w, h - cr * (1 - k),    w - cr * (1 - k), h, w - cr, h,    overlay);
                        addRoughArc(cr, h,        cr * (1 - k), h,        0.0f, h - cr * (1 - k), 0.0f, h - cr, overlay);
                        addRoughArc(0.0f, cr,     0.0f, cr * (1 - k),     cr * (1 - k), 0.0f,  cr, 0.0f,     overlay);
                    }
                    sink->Close(); sink->Release();
                }
                StoreCachedGeom(key, path);
            }
        }
        if (path) {
            D2D1_MATRIX_3X2_F prevTf{};
            rt->GetTransform(&prevTf);
            rt->SetTransform(D2D1::Matrix3x2F::Translation(r.left, r.top) * prevTf);
            DrawPathOptimized(rt, path, key, brush, width, style, lowTier);
            rt->SetTransform(prevTf);
        }
    }

    void AddCatmullRomCurveToSink(ID2D1GeometrySink* sink, const std::vector<Vec2>& pts) const {
        size_t n = pts.size();
        if (n < 4) return;
        sink->BeginFigure(D2D1::Point2F(pts[1].x, pts[1].y), D2D1_FIGURE_BEGIN_HOLLOW);
        for (size_t i = 1; i + 2 < n; ++i) {
            const Vec2& p0 = pts[i - 1], &p1 = pts[i], &p2 = pts[i + 1], &p3 = pts[i + 2];
            sink->AddBezier(D2D1::BezierSegment(
                D2D1::Point2F(p1.x + (p2.x - p0.x) / 6.0f, p1.y + (p2.y - p0.y) / 6.0f),
                D2D1::Point2F(p2.x - (p3.x - p1.x) / 6.0f, p2.y - (p3.y - p1.y) / 6.0f),
                D2D1::Point2F(p2.x, p2.y)));
        }
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
    }

    // A1: Local-space canonical (0,0)-centered Rough.js ellipse reused at any position via GPU Translation
    void DrawRoughEllipse(ID2D1RenderTarget* rt, ID2D1Brush* brush, ID2D1StrokeStyle* style, float cx, float cy, float rx, float ry, float width, bool sketchy, uint32_t& rng, bool lowTier) const {
        if (!sketchy || rx < 4.0f || ry < 4.0f) {
            rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), rx, ry), brush, width, style);
            return;
        }
        uint32_t localRng = rng;
        rng = NextRand(rng);
        // Key ONLY on local radii (rx, ry, seed, tier) so moving/duplicating an ellipse hits cache 100%!
        uint64_t key = MixHash64(0x454C4C51ULL, FloatKey(rx));
        key = MixHash64(key, FloatKey(ry));
        key = MixHash64(key, (static_cast<uint64_t>(localRng) << 1) | (lowTier ? 1ULL : 0ULL));
        ID2D1PathGeometry* path = FindCachedGeom(key);
        if (!path) {
            RoughOptions o = MakeOptions(true, lowTier);
            float inc = (2.0f * kPi) / static_cast<float>(o.curveStepCount);
            float rxFit = rx + RoughOffsetOpt(rx * (1.0f - o.curveFitting), o, localRng);
            float ryFit = ry + RoughOffsetOpt(ry * (1.0f - o.curveFitting), o, localRng);
            auto buildRing = [&](float radOff, float overlapMul) {
                std::vector<Vec2> pts;
                for (float a = -inc; a <= 2.0f * kPi + inc * overlapMul + 0.001f; a += inc) {
                    pts.push_back({ (rxFit + RoughOffsetOpt(radOff, o, localRng)) * std::cos(a), (ryFit + RoughOffsetOpt(radOff, o, localRng)) * std::sin(a) });
                }
                return pts;
            };
            if (SUCCEEDED(factory->CreatePathGeometry(&path)) && path) {
                ID2D1GeometrySink* sink = nullptr;
                if (SUCCEEDED(path->Open(&sink))) {
                    AddCatmullRomCurveToSink(sink, buildRing(1.55f, 1.0f));
                    if (!o.disableMultiStroke) AddCatmullRomCurveToSink(sink, buildRing(2.15f, 0.55f));
                    sink->Close(); sink->Release();
                }
                StoreCachedGeom(key, path);
            }
        }
        if (path) {
            D2D1_MATRIX_3X2_F prevTf{};
            rt->GetTransform(&prevTf);
            rt->SetTransform(D2D1::Matrix3x2F::Translation(cx, cy) * prevTf);
            DrawPathOptimized(rt, path, key, brush, width, style, lowTier);
            rt->SetTransform(prevTf);
        }
    }

    ID2D1PathGeometry* CreateDiamondGeometry(const D2D1_RECT_F& r) const {
        ID2D1PathGeometry* pg = nullptr;
        if (SUCCEEDED(factory->CreatePathGeometry(&pg)) && pg) {
            ID2D1GeometrySink* sk = nullptr;
            if (SUCCEEDED(pg->Open(&sk))) {
                float cx = (r.left + r.right) * 0.5f, cy = (r.top + r.bottom) * 0.5f;
                sk->BeginFigure(D2D1::Point2F(cx, r.top), D2D1_FIGURE_BEGIN_FILLED);
                sk->AddLine(D2D1::Point2F(r.right, cy));
                sk->AddLine(D2D1::Point2F(cx, r.bottom));
                sk->AddLine(D2D1::Point2F(r.left, cy));
                sk->EndFigure(D2D1_FIGURE_END_CLOSED);
                sk->Close(); sk->Release();
            }
        }
        return pg;
    }

    void DrawRoughDiamond(ID2D1RenderTarget* rt, ID2D1Brush* brush, ID2D1StrokeStyle* style, const D2D1_RECT_F& r, float width, bool sketchy, uint32_t& rng, bool lowTier) const {
        float cx = (r.left + r.right) * 0.5f, cy = (r.top + r.bottom) * 0.5f;
        DrawRoughSegment(rt, brush, style, cx, r.top, r.right, cy, width, sketchy, rng, lowTier);
        DrawRoughSegment(rt, brush, style, r.right, cy, cx, r.bottom, width, sketchy, rng, lowTier);
        DrawRoughSegment(rt, brush, style, cx, r.bottom, r.left, cy, width, sketchy, rng, lowTier);
        DrawRoughSegment(rt, brush, style, r.left, cy, cx, r.top, width, sketchy, rng, lowTier);
    }

    void DrawInsetFill(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, const D2D1_RECT_F& rect, int shapeKind, FillPattern fill, D2D1_COLOR_F baseColor, float fillOpacity, float strokeWidth, bool sketchy, uint32_t& rng, bool lowTier = false) const {
        if (fill == FillPattern::None) return;
        // shapeKind: 0 = Rect, 1 = Ellipse, 2 = Diamond
        float inset = (fill == FillPattern::DimmedTint) ? 0.0f : (strokeWidth * 0.50f + 0.5f);
        D2D1_RECT_F inner = D2D1::RectF(rect.left + inset, rect.top + inset, rect.right - inset, rect.bottom - inset);
        float w = inner.right - inner.left, h = inner.bottom - inner.top;
        if (w < 3.0f || h < 3.0f) return;

        float rad = sketchy ? std::min(14.0f, std::min(w, h) * 0.22f) : 0.0f;
        if (fill == FillPattern::DimmedTint) {
            D2D1_COLOR_F tint = baseColor;
            tint.a = std::clamp(fillOpacity, 0.08f, 0.90f) * baseColor.a;
            brush->SetColor(tint);
            if (shapeKind == 1) rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F((inner.left + inner.right) * 0.5f, (inner.top + inner.bottom) * 0.5f), w * 0.5f, h * 0.5f), brush);
            else if (shapeKind == 2) {
                uint64_t dKey = MixHash64(0x4449414DULL, FloatKey(w));
                dKey = MixHash64(dKey, FloatKey(h));
                ID2D1PathGeometry* dg = FindCachedGeom(dKey);
                if (!dg) {
                    dg = CreateDiamondGeometry(D2D1::RectF(0.0f, 0.0f, w, h));
                    if (dg) StoreCachedGeom(dKey, dg);
                }
                if (dg) {
                    D2D1_MATRIX_3X2_F prevTf;
                    rt->GetTransform(&prevTf);
                    rt->SetTransform(D2D1::Matrix3x2F::Translation(inner.left, inner.top) * prevTf);
                    rt->FillGeometry(dg, brush);
                    rt->SetTransform(prevTf);
                }
            } else if (rad > 0.5f) rt->FillRoundedRectangle(D2D1::RoundedRect(inner, rad, rad), brush);
            else rt->FillRectangle(inner, brush);
            return;
        }

        D2D1_COLOR_F fillCol = baseColor;
        fillCol.a = std::clamp(fillOpacity * 1.35f, 0.16f, 0.90f) * baseColor.a;
        brush->SetColor(fillCol);

        // Build and cache the entire Hachure fill as ONE analytically-clipped ID2D1PathGeometry
        // (eliminates per-frame CreateLayer/PushLayer offscreen allocations and geomCache thrashing on large shapes).
        float fillW = std::max(1.1f, strokeWidth * 0.55f);
        float cx = (inner.left + inner.right) * 0.5f, cy = (inner.top + inner.bottom) * 0.5f;
        uint32_t seedSnapshot = rng;
        uint64_t key = 0x4841434855524502ULL;
        key = MixHash64(key, static_cast<uint64_t>(shapeKind));
        key = MixHash64(key, FloatKey(w));
        key = MixHash64(key, FloatKey(h));
        key = MixHash64(key, FloatKey(strokeWidth));
        key = MixHash64(key, sketchy ? 1ULL : 0ULL);
        key = MixHash64(key, static_cast<uint64_t>(seedSnapshot));

        auto drawHachureAtCenter = [&](ID2D1PathGeometry* g) {
            D2D1_MATRIX_3X2_F prevTf;
            rt->GetTransform(&prevTf);
            rt->SetTransform(D2D1::Matrix3x2F::Translation(cx, cy) * prevTf);
            DrawPathOptimized(rt, g, key, brush, fillW, solidStyle, lowTier);
            rt->SetTransform(prevTf);
        };
        if (ID2D1PathGeometry* cached = FindCachedGeom(key)) {
            drawHachureAtCenter(cached);
            return;
        }

        ID2D1PathGeometry* path = nullptr;
        if (!factory || FAILED(factory->CreatePathGeometry(&path)) || !path) return;
        ID2D1GeometrySink* sink = nullptr;
        if (FAILED(path->Open(&sink)) || !sink) { path->Release(); return; }

        float rx = w * 0.5f, ry = h * 0.5f;
        float diag = std::sqrt(w * w + h * h) * 0.55f;
        // Scale hachure spacing mildly on very large shapes so stroke count stays bounded on Low-Tier GPUs
        float gap = std::max(std::max(6.5f, strokeWidth * 3.4f), diag / 85.0f);
        float ang = -41.0f * (kPi / 180.0f);
        float dx = std::cos(ang), dy = std::sin(ang), nx = -dy, ny = dx;

        auto clipCornerCircle = [&](float ox, float oy, float& tMin, float& tMax) {
            if (rad <= 0.5f) return;
            float irx = rx - rad, iry = ry - rad;
            auto trimEnd = [&](float& t, bool isMin) {
                float px = ox + dx * t, py = oy + dy * t;
                if (std::fabs(px) <= irx || std::fabs(py) <= iry) return;
                float ccx = (px >= 0.0f) ? irx : -irx;
                float ccy = (py >= 0.0f) ? iry : -iry;
                float fx = ox - ccx, fy = oy - ccy;
                float b = 2.0f * (fx * dx + fy * dy);
                float c = fx * fx + fy * fy - rad * rad;
                float disc = b * b - 4.0f * c;
                if (disc <= 0.0f) { tMin = 1.0f; tMax = -1.0f; return; }
                float sq = std::sqrt(disc);
                float r0 = (-b - sq) * 0.5f, r1 = (-b + sq) * 0.5f;
                if (isMin) t = std::max(t, r0);
                else       t = std::min(t, r1);
            };
            trimEnd(tMin, true);
            if (tMin < tMax) trimEnd(tMax, false);
        };

        uint32_t localRng = seedSnapshot;
        for (float d = -diag; d <= diag; d += gap) {
            float ox = nx * d, oy = ny * d;
            float tMin = -diag, tMax = diag;
            bool ok = true;

            if (shapeKind == 1) {
                // Analytical line vs ellipse intersection
                float invRx2 = 1.0f / (rx * rx), invRy2 = 1.0f / (ry * ry);
                float a = dx * dx * invRx2 + dy * dy * invRy2;
                float b = 2.0f * (ox * dx * invRx2 + oy * dy * invRy2);
                float c = ox * ox * invRx2 + oy * oy * invRy2 - 1.0f;
                float disc = b * b - 4.0f * a * c;
                if (disc <= 0.0f) { ok = false; }
                else {
                    float sq = std::sqrt(disc);
                    tMin = (-b - sq) / (2.0f * a);
                    tMax = (-b + sq) / (2.0f * a);
                }
            } else if (shapeKind == 2) {
                // Analytical line vs diamond (|x|/rx + |y|/ry <= 1)
                const float signs[4][2] = { { 1, 1 }, { 1, -1 }, { -1, 1 }, { -1, -1 } };
                for (int k = 0; k < 4; ++k) {
                    float sx = signs[k][0] / rx, sy = signs[k][1] / ry;
                    float num = 1.0f - (sx * ox + sy * oy);
                    float den = sx * dx + sy * dy;
                    if (std::fabs(den) < 1e-5f) { if (num < 0.0f) { ok = false; break; } }
                    else if (den > 0.0f) tMax = std::min(tMax, num / den);
                    else                 tMin = std::max(tMin, num / den);
                }
            } else {
                // Analytical line vs rectangle (plus rounded corner trim when sketchy)
                if (std::fabs(dx) < 1e-5f) { if (std::fabs(ox) > rx) ok = false; }
                else {
                    float t0 = (-rx - ox) / dx, t1 = (rx - ox) / dx;
                    tMin = std::max(tMin, std::min(t0, t1));
                    tMax = std::min(tMax, std::max(t0, t1));
                }
                if (ok) {
                    if (std::fabs(dy) < 1e-5f) { if (std::fabs(oy) > ry) ok = false; }
                    else {
                        float t0 = (-ry - oy) / dy, t1 = (ry - oy) / dy;
                        tMin = std::max(tMin, std::min(t0, t1));
                        tMax = std::min(tMax, std::max(t0, t1));
                    }
                }
                if (ok && tMin < tMax) clipCornerCircle(ox, oy, tMin, tMax);
            }

            if (!ok || tMax - tMin < 1.5f) continue;
            float x0 = ox + dx * tMin, y0 = oy + dy * tMin;
            float x1 = ox + dx * tMax, y1 = oy + dy * tMax;
            sink->BeginFigure(D2D1::Point2F(x0, y0), D2D1_FIGURE_BEGIN_HOLLOW);
            if (sketchy) {
                float wob = std::min(2.2f, (tMax - tMin) * 0.015f);
                float rxWob = ((static_cast<float>(NextRand(localRng) & 0xFFFF) / 65535.0f) * 2.0f - 1.0f) * wob;
                float ryWob = ((static_cast<float>(NextRand(localRng) & 0xFFFF) / 65535.0f) * 2.0f - 1.0f) * wob;
                float mx = (x0 + x1) * 0.5f + rxWob;
                float my = (y0 + y1) * 0.5f + ryWob;
                sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(mx, my), D2D1::Point2F(x1, y1)));
            } else {
                sink->AddLine(D2D1::Point2F(x1, y1));
            }
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
        }

        sink->Close();
        sink->Release();
        drawHachureAtCenter(path);
        StoreCachedGeom(key, path);
    }

    static Vec2 ComputeCurveControl(const Shape& s) {
        float mx = (s.x1 + s.x2) * 0.5f, my = (s.y1 + s.y2) * 0.5f;
        if (s.hasCustomCurve) return { mx + s.curveOffsetX, my + s.curveOffsetY };
        if (s.arrowRouting == ArrowRouting::Straight) return { mx, my };
        float dx = s.x2 - s.x1, dy = s.y2 - s.y1, len = std::sqrt(dx * dx + dy * dy);
        if (len < 1.0f) return { mx, my };
        float bend = std::min(54.0f, len * 0.22f);
        // Direction-aware arc: follow the natural travel sweep (upward vs downward, left vs right)
        float nx = -dy / len, ny = dx / len;
        if (std::fabs(dx) >= std::fabs(dy)) {
            if ((dy < -6.0f && ny > 0.0f) || (dy >= -6.0f && ny < 0.0f)) { nx = -nx; ny = -ny; }
        } else {
            if ((dx < -6.0f && nx > 0.0f) || (dx >= -6.0f && nx < 0.0f)) { nx = -nx; ny = -ny; }
        }
        return { mx + nx * bend, my + ny * bend };
    }

    // Point directly on the quadratic Bezier curve at t = 0.5 so handle sits on the stroke
    static Vec2 ComputeCurveMidpoint(const Shape& s) {
        Vec2 c = ComputeCurveControl(s);
        return { 0.25f * s.x1 + 0.5f * c.x + 0.25f * s.x2, 0.25f * s.y1 + 0.5f * c.y + 0.25f * s.y2 };
    }

    static Vec2 AnchorNormal(AnchorSide side) {
        switch (side) {
            case AnchorSide::Top:    return { 0.0f, -1.0f };
            case AnchorSide::Right:  return { 1.0f,  0.0f };
            case AnchorSide::Bottom: return { 0.0f,  1.0f };
            case AnchorSide::Left:   return { -1.0f, 0.0f };
            default:                 return { 0.0f,  0.0f };
        }
    }

    static bool IsElbowPreferHorizFirst(const Shape& s) {
        if (s.startAnchor == AnchorSide::Left || s.startAnchor == AnchorSide::Right) return true;
        if (s.startAnchor == AnchorSide::Top || s.startAnchor == AnchorSide::Bottom) return false;
        return std::fabs(s.x2 - s.x1) >= std::fabs(s.y2 - s.y1);
    }

    // Heading-aware orthogonal elbow router: respects both startAnchor & endAnchor normals and collapses degenerate segments
    static std::vector<Vec2> ComputeElbowPoints(const Shape& s) {
        std::vector<Vec2> raw;
        raw.reserve(6);
        float directDist = Dist2D(s.x1, s.y1, s.x2, s.y2);
        if (directDist < 12.0f) {
            return { { s.x1, s.y1 }, { s.x2, s.y2 } };
        }

        bool startHoriz = (s.startAnchor == AnchorSide::Left || s.startAnchor == AnchorSide::Right);
        bool startVert  = (s.startAnchor == AnchorSide::Top  || s.startAnchor == AnchorSide::Bottom);
        bool endHoriz   = (s.endAnchor == AnchorSide::Left   || s.endAnchor == AnchorSide::Right);
        bool endVert    = (s.endAnchor == AnchorSide::Top    || s.endAnchor == AnchorSide::Bottom);
        float stub = std::min(22.0f, directDist * 0.30f);

        raw.push_back({ s.x1, s.y1 });

        if ((startHoriz && endVert) || (startVert && endHoriz)) {
            // Perpendicular anchor headings: clean 1-corner L-route if unobstructed, else 3-turn stubbed route
            Vec2 sn = AnchorNormal(s.startAnchor);
            Vec2 en = AnchorNormal(s.endAnchor);
            Vec2 pStart{ s.x1 + sn.x * stub, s.y1 + sn.y * stub };
            Vec2 pEnd{ s.x2 + en.x * stub, s.y2 + en.y * stub };
            bool forwardOk = startHoriz
                ? (((s.x2 - s.x1) * sn.x > stub) && ((s.y1 - s.y2) * en.y > stub))
                : (((s.y2 - s.y1) * sn.y > stub) && ((s.x1 - s.x2) * en.x > stub));
            if (forwardOk && !s.hasCustomCurve) {
                if (startHoriz) raw.push_back({ s.x2, s.y1 });
                else            raw.push_back({ s.x1, s.y2 });
            } else {
                raw.push_back(pStart);
                if (startHoriz) {
                    float midY = (pStart.y + pEnd.y) * 0.5f + s.curveOffsetY;
                    raw.push_back({ pStart.x, midY });
                    raw.push_back({ pEnd.x, midY });
                } else {
                    float midX = (pStart.x + pEnd.x) * 0.5f + s.curveOffsetX;
                    raw.push_back({ midX, pStart.y });
                    raw.push_back({ midX, pEnd.y });
                }
                raw.push_back(pEnd);
            }
        } else {
            bool preferHorizFirst = IsElbowPreferHorizFirst(s);
            if (preferHorizFirst) {
                Vec2 sn = AnchorNormal(s.startAnchor), en = AnchorNormal(s.endAnchor);
                bool wrapAround = (startHoriz && ((s.x2 - s.x1) * sn.x < stub)) ||
                                  (endHoriz   && ((s.x1 - s.x2) * en.x < stub));
                if (wrapAround && !s.hasCustomCurve) {
                    float sx = startHoriz ? (s.x1 + sn.x * stub) : s.x1;
                    float ex = endHoriz   ? (s.x2 + en.x * stub) : s.x2;
                    float detY = (std::fabs(s.y2 - s.y1) < 24.0f) ? (std::min(s.y1, s.y2) - 34.0f) : ((s.y1 + s.y2) * 0.5f);
                    detY += s.curveOffsetY;
                    raw.push_back({ sx, s.y1 });
                    raw.push_back({ sx, detY });
                    raw.push_back({ ex, detY });
                    raw.push_back({ ex, s.y2 });
                } else {
                    float midX = (s.x1 + s.x2) * 0.5f + s.curveOffsetX;
                    raw.push_back({ midX, s.y1 });
                    raw.push_back({ midX, s.y2 });
                }
            } else {
                Vec2 sn = AnchorNormal(s.startAnchor), en = AnchorNormal(s.endAnchor);
                bool wrapAround = (startVert && ((s.y2 - s.y1) * sn.y < stub)) ||
                                  (endVert   && ((s.y1 - s.y2) * en.y < stub));
                if (wrapAround && !s.hasCustomCurve) {
                    float sy = startVert ? (s.y1 + sn.y * stub) : s.y1;
                    float ey = endVert   ? (s.y2 + en.y * stub) : s.y2;
                    float detX = (std::fabs(s.x2 - s.x1) < 24.0f) ? (std::min(s.x1, s.x2) - 34.0f) : ((s.x1 + s.x2) * 0.5f);
                    detX += s.curveOffsetX;
                    raw.push_back({ s.x1, sy });
                    raw.push_back({ detX, sy });
                    raw.push_back({ detX, ey });
                    raw.push_back({ s.x2, ey });
                } else {
                    float midY = (s.y1 + s.y2) * 0.5f + s.curveOffsetY;
                    raw.push_back({ s.x1, midY });
                    raw.push_back({ s.x2, midY });
                }
            }
        }
        raw.push_back({ s.x2, s.y2 });

        // Collapse duplicate / zero-length and collinear vertices so arrowhead tangents never degenerate
        std::vector<Vec2> clean;
        clean.reserve(raw.size());
        for (const auto& pt : raw) {
            if (!clean.empty() && Dist2D(clean.back().x, clean.back().y, pt.x, pt.y) < 0.75f) continue;
            if (clean.size() >= 2) {
                const Vec2& a = clean[clean.size() - 2];
                const Vec2& b = clean.back();
                bool sameX = (std::fabs(a.x - b.x) < 0.5f && std::fabs(b.x - pt.x) < 0.5f);
                bool sameY = (std::fabs(a.y - b.y) < 0.5f && std::fabs(b.y - pt.y) < 0.5f);
                if (sameX || sameY) { clean.back() = pt; continue; }
            }
            clean.push_back(pt);
        }
        if (clean.size() < 2) return { { s.x1, s.y1 }, { s.x2, s.y2 } };
        return clean;
    }

    // Midpoint locked strictly onto the active middle elbow segment (fixes detached floating dot)
    static Vec2 ComputeElbowMidpoint(const Shape& s) {
        auto pts = ComputeElbowPoints(s);
        if (pts.size() >= 3) {
            size_t midSeg = (pts.size() - 1) / 2;
            return { (pts[midSeg].x + pts[midSeg + 1].x) * 0.5f, (pts[midSeg].y + pts[midSeg + 1].y) * 0.5f };
        }
        return { (s.x1 + s.x2) * 0.5f, (s.y1 + s.y2) * 0.5f };
    }

    static bool IsElbowMidSegmentVertical(const Shape& s) {
        auto pts = ComputeElbowPoints(s);
        if (pts.size() >= 3) {
            size_t midSeg = (pts.size() - 1) / 2;
            return std::fabs(pts[midSeg + 1].y - pts[midSeg].y) >= std::fabs(pts[midSeg + 1].x - pts[midSeg].x);
        }
        return IsElbowPreferHorizFirst(s);
    }

    static Vec2 GetShapeLabelCenter(const Shape& s) {
        if (s.type == ToolType::Rect || s.type == ToolType::Ellipse || s.type == ToolType::Diamond) {
            D2D1_RECT_F r = s.NormalizedRect();
            return { (r.left + r.right) * 0.5f, (r.top + r.bottom) * 0.5f };
        }
        if (s.type == ToolType::Arrow) {
            if (s.arrowRouting == ArrowRouting::Elbow) return ComputeElbowMidpoint(s);
            if (s.arrowRouting == ArrowRouting::Curved || s.hasCustomCurve) return ComputeCurveMidpoint(s);
        }
        return { (s.x1 + s.x2) * 0.5f, (s.y1 + s.y2) * 0.5f };
    }

    // Apex-pinned rough wing: keeps (tipX, tipY) exact so arrowhead wings never split into a forked gap
    // R07 + A1: Canonical local-space arrowhead wing (0,0)->(len,0) with 8-variant organic seed pool reused across all arrows via GPU Rotation*Translation
    void DrawApexPinnedWing(ID2D1RenderTarget* rt, ID2D1Brush* brush, float tipX, float tipY, float tailX, float tailY, float width, bool sketchy, uint32_t& rng, bool lowTier) const {
        RoughOptions o = MakeOptions(sketchy, lowTier);
        float dx = tailX - tipX, dy = tailY - tipY;
        float len = std::sqrt(dx * dx + dy * dy);
        if (o.roughness <= 0.01f || len < 4.0f) {
            rt->DrawLine(D2D1::Point2F(tipX, tipY), D2D1::Point2F(tailX, tailY), brush, width, solidStyle);
            return;
        }
        uint32_t variant = rng & 7u;
        rng = NextRand(rng);
        uint32_t localRng = 0xA1107000u | variant;
        uint64_t key = MixHash64(0x57494E48ULL, FloatKey(len));
        key = MixHash64(key, (static_cast<uint64_t>(variant) << 1) | (lowTier ? 1ULL : 0ULL));
        ID2D1PathGeometry* path = FindCachedGeom(key);
        if (!path) {
            if (SUCCEEDED(factory->CreatePathGeometry(&path)) && path) {
                ID2D1GeometrySink* sink = nullptr;
                if (SUCCEEDED(path->Open(&sink))) {
                    int passes = o.disableMultiStroke ? 1 : 2;
                    for (int p = 0; p < passes; ++p) {
                        float off = (p == 0) ? 0.9f : 0.45f;
                        float mx = len * 0.5f + RoughOffsetOpt(off, o, localRng);
                        float my = RoughOffsetOpt(off, o, localRng);
                        float tx = len + RoughOffsetOpt(off, o, localRng);
                        float ty = RoughOffsetOpt(off, o, localRng);
                        sink->BeginFigure(D2D1::Point2F(0.0f, 0.0f), D2D1_FIGURE_BEGIN_HOLLOW);
                        sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(mx, my), D2D1::Point2F(tx, ty)));
                        sink->EndFigure(D2D1_FIGURE_END_OPEN);
                    }
                    sink->Close(); sink->Release();
                }
                StoreCachedGeom(key, path);
            }
        }
        if (path) {
            D2D1_MATRIX_3X2_F prevTf{};
            rt->GetTransform(&prevTf);
            float angleDeg = std::atan2(dy, dx) * (180.0f / kPi);
            rt->SetTransform(D2D1::Matrix3x2F::Rotation(angleDeg) * D2D1::Matrix3x2F::Translation(tipX, tipY) * prevTf);
            rt->DrawGeometry(path, brush, width, solidStyle);
            rt->SetTransform(prevTf);
        }
    }

    void DrawArrowHead(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, float tipX, float tipY, float fromX, float fromY, float width, bool sketchy, uint32_t& rng, bool lowTier, float totalLen = 100.0f) const {
        if (Dist2D(fromX, fromY, tipX, tipY) < 0.5f) return;
        float angle = std::atan2(tipY - fromY, tipX - fromX);
        float baseLen = std::max(13.0f, width * 4.4f);
        // Excalidraw-style proportional short-arrow cap scaling so tiny arrows never turn into oversized triangles
        float headLen = std::min(baseLen, std::max(6.5f, totalLen * 0.42f));
        float spread = 0.44f;
        DrawApexPinnedWing(rt, brush, tipX, tipY, tipX - headLen * std::cos(angle - spread), tipY - headLen * std::sin(angle - spread), width, sketchy, rng, lowTier);
        DrawApexPinnedWing(rt, brush, tipX, tipY, tipX - headLen * std::cos(angle + spread), tipY - headLen * std::sin(angle + spread), width, sketchy, rng, lowTier);
    }

    void DrawTaperedRibbon(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, const std::vector<Vec2>& pts, const std::vector<float>& radii) const {
        size_t n = pts.size();
        if (n < 2) return;
        scratchLeftEdge.resize(n); scratchRightEdge.resize(n);
        auto& leftEdge = scratchLeftEdge; auto& rightEdge = scratchRightEdge;
        for (size_t i = 0; i < n; ++i) {
            float dx = (i == 0) ? (pts[1].x - pts[0].x) : (i == n - 1 ? pts[n - 1].x - pts[n - 2].x : pts[i + 1].x - pts[i - 1].x);
            float dy = (i == 0) ? (pts[1].y - pts[0].y) : (i == n - 1 ? pts[n - 1].y - pts[n - 2].y : pts[i + 1].y - pts[i - 1].y);
            float len = std::sqrt(dx * dx + dy * dy);
            float nx = (len > 1e-4f) ? (-dy / len) : 0.0f, ny = (len > 1e-4f) ? (dx / len) : 1.0f;
            leftEdge[i]  = { pts[i].x + nx * radii[i], pts[i].y + ny * radii[i] };
            rightEdge[i] = { pts[i].x - nx * radii[i], pts[i].y - ny * radii[i] };
        }
        ID2D1PathGeometry* path = nullptr;
        if (SUCCEEDED(factory->CreatePathGeometry(&path))) {
            ID2D1GeometrySink* sink = nullptr;
            if (SUCCEEDED(path->Open(&sink))) {
                sink->SetFillMode(D2D1_FILL_MODE_WINDING);
                sink->BeginFigure(D2D1::Point2F(leftEdge[0].x, leftEdge[0].y), D2D1_FIGURE_BEGIN_FILLED);
                for (size_t i = 1; i + 1 < n; ++i) {
                    Vec2 mid{ (leftEdge[i].x + leftEdge[i + 1].x) * 0.5f, (leftEdge[i].y + leftEdge[i + 1].y) * 0.5f };
                    sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(leftEdge[i].x, leftEdge[i].y), D2D1::Point2F(mid.x, mid.y)));
                }
                sink->AddLine(D2D1::Point2F(leftEdge.back().x, leftEdge.back().y));
                sink->AddLine(D2D1::Point2F(rightEdge.back().x, rightEdge.back().y));
                for (size_t i = n - 1; i > 1; --i) {
                    Vec2 mid{ (rightEdge[i - 1].x + rightEdge[i - 2].x) * 0.5f, (rightEdge[i - 1].y + rightEdge[i - 2].y) * 0.5f };
                    sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(rightEdge[i - 1].x, rightEdge[i - 1].y), D2D1::Point2F(mid.x, mid.y)));
                }
                sink->AddLine(D2D1::Point2F(rightEdge[0].x, rightEdge[0].y));
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close(); sink->Release();
            }
            rt->FillGeometry(path, brush);
            path->Release();
        }
        // Polished rounded caps at both tail and head so laser trail never ends sharply
        if (radii.front() > 0.35f)
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(pts.front().x, pts.front().y), radii.front(), radii.front()), brush);
        if (radii.back() > 0.35f)
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(pts.back().x, pts.back().y), radii.back(), radii.back()), brush);
    }

    // Fast real Mosaic & separable Gaussian blur redaction sampled directly from frozenBits
    void DrawBlurRedact(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, const Shape& s, const void* frozenBg, int bgW, int bgH) const {
        D2D1_RECT_F r = s.NormalizedRect();
        if ((r.right - r.left) < 2.0f || (r.bottom - r.top) < 2.0f) return;
        float blurRad = std::min(10.0f, std::min(r.right - r.left, r.bottom - r.top) * 0.25f);
        if (!frozenBg || bgW < 2 || bgH < 2) {
            brush->SetColor(D2D1::ColorF(0.10f, 0.10f, 0.12f, 0.92f));
            if (blurRad >= 1.5f) rt->FillRoundedRectangle(D2D1::RoundedRect(r, blurRad, blurRad), brush);
            else rt->FillRectangle(r, brush);
            return;
        }
        int x0 = std::clamp(static_cast<int>(std::floor(r.left)), 0, bgW - 1);
        int y0 = std::clamp(static_cast<int>(std::floor(r.top)), 0, bgH - 1);
        int x1 = std::clamp(static_cast<int>(std::ceil(r.right)), std::min(bgW, x0 + 1), bgW);
        int y1 = std::clamp(static_cast<int>(std::ceil(r.bottom)), std::min(bgH, y0 + 1), bgH);
        int rw = x1 - x0, rh = y1 - y0;
        if (rw < 2 || rh < 2) return;
        auto drawRoundedBlurBmp = [&](ID2D1Bitmap* bmp, ID2D1BitmapBrush* bb, D2D1_BITMAP_INTERPOLATION_MODE interp) {
            if (blurRad >= 1.5f && bb && bmp) {
                D2D1_SIZE_F bSz = bmp->GetSize();
                if (bSz.width > 0.5f && bSz.height > 0.5f) {
                    bb->SetInterpolationMode(interp);
                    bb->SetTransform(D2D1::Matrix3x2F::Scale((r.right - r.left) / bSz.width, (r.bottom - r.top) / bSz.height) *
                                     D2D1::Matrix3x2F::Translation(r.left, r.top));
                    rt->FillRoundedRectangle(D2D1::RoundedRect(r, blurRad, blurRad), bb);
                    return;
                }
            }
            rt->DrawBitmap(bmp, r, 1.0f, interp);
        };
        const uint32_t* src = static_cast<const uint32_t*>(frozenBg);
        int intensity = std::clamp(s.blurIntensity, 1, 10);

        uint64_t bKey = MixHash64(0x424C5552ULL, static_cast<uint64_t>(reinterpret_cast<uintptr_t>(rt)));
        bKey = MixHash64(bKey, static_cast<uint64_t>(x0) | (static_cast<uint64_t>(y0) << 16) | (static_cast<uint64_t>(x1) << 32) | (static_cast<uint64_t>(y1) << 48));
        bKey = MixHash64(bKey, (static_cast<uint64_t>(s.blurMode) << 8) | static_cast<uint64_t>(intensity));
        if (CachedBlurBmp* cached = FindCachedBlurEntry(bKey)) {
            drawRoundedBlurBmp(cached->bmp, cached->bmpBrush, (s.blurMode == BlurMode::Mosaic) ? D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR : D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            return;
        }

        if (s.blurMode == BlurMode::Mosaic) {
            int blk = std::max(7, intensity * 4 + 3);
            int gw = std::max(1, (rw + blk - 1) / blk);
            int gh = std::max(1, (rh + blk - 1) / blk);
            std::vector<uint32_t> grid(static_cast<size_t>(gw) * gh, 0xFF000000u);
            for (int gy = 0; gy < gh; ++gy) {
                int sy0 = y0 + gy * blk, sy1 = std::min(y1, sy0 + blk);
                for (int gx = 0; gx < gw; ++gx) {
                    int sx0 = x0 + gx * blk, sx1 = std::min(x1, sx0 + blk);
                    uint64_t sb = 0, sg = 0, sr = 0, cnt = 0;
                    for (int py = sy0; py < sy1; py += 2) {
                        const uint32_t* row = src + static_cast<size_t>(py) * bgW;
                        for (int px = sx0; px < sx1; px += 2) {
                            uint32_t p = row[px];
                            sb += (p & 0xFF); sg += ((p >> 8) & 0xFF); sr += ((p >> 16) & 0xFF);
                            ++cnt;
                        }
                    }
                    if (cnt == 0) cnt = 1;
                    grid[static_cast<size_t>(gy) * gw + gx] = 0xFF000000u |
                        (static_cast<uint32_t>(sr / cnt) << 16) |
                        (static_cast<uint32_t>(sg / cnt) << 8) |
                        static_cast<uint32_t>(sb / cnt);
                }
            }
            ID2D1Bitmap* bmp = nullptr;
            D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
            if (SUCCEEDED(rt->CreateBitmap(D2D1::SizeU(static_cast<UINT32>(gw), static_cast<UINT32>(gh)), grid.data(), static_cast<UINT32>(gw * 4), props, &bmp)) && bmp) {
                CachedBlurBmp* entry = StoreCachedBlur(bKey, s.id, rt, bmp);
                drawRoundedBlurBmp(bmp, entry ? entry->bmpBrush : nullptr, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
            }
        } else {
            // Strong 3-pass separable Gaussian-approximating blur (unreadable even at default intensity 3)
            int ds = std::max(2, intensity + 1);
            int gw = std::max(2, rw / ds);
            int gh = std::max(2, rh / ds);
            std::vector<uint32_t> bufA(static_cast<size_t>(gw) * gh, 0xFF000000u);
            std::vector<uint32_t> bufB(static_cast<size_t>(gw) * gh, 0xFF000000u);
            for (int gy = 0; gy < gh; ++gy) {
                int sy = std::min(y1 - 1, y0 + (gy * rh) / gh);
                const uint32_t* row = src + static_cast<size_t>(sy) * bgW;
                for (int gx = 0; gx < gw; ++gx) {
                    int sx = std::min(x1 - 1, x0 + (gx * rw) / gw);
                    bufA[static_cast<size_t>(gy) * gw + gx] = row[sx] | 0xFF000000u;
                }
            }
            int rad = std::clamp(2 + (intensity / 2), 2, 6);
            uint32_t win = static_cast<uint32_t>(rad * 2 + 1);
            for (int pass = 0; pass < 3; ++pass) {
                // O(1)-per-pixel sliding-window horizontal pass (bit-for-bit identical to clamped box sum)
                for (int gy = 0; gy < gh; ++gy) {
                    const uint32_t* rowIn = bufA.data() + static_cast<size_t>(gy) * gw;
                    uint32_t* rowOut = bufB.data() + static_cast<size_t>(gy) * gw;
                    uint32_t sr = 0, sg = 0, sb = 0;
                    for (int k = -rad; k <= rad; ++k) {
                        uint32_t p = rowIn[std::clamp(k, 0, gw - 1)];
                        sb += (p & 0xFF); sg += ((p >> 8) & 0xFF); sr += ((p >> 16) & 0xFF);
                    }
                    for (int gx = 0; gx < gw; ++gx) {
                        rowOut[gx] = 0xFF000000u | ((sr / win) << 16) | ((sg / win) << 8) | (sb / win);
                        uint32_t pRem = rowIn[std::clamp(gx - rad, 0, gw - 1)];
                        uint32_t pAdd = rowIn[std::clamp(gx + rad + 1, 0, gw - 1)];
                        sb = sb - (pRem & 0xFF) + (pAdd & 0xFF);
                        sg = sg - ((pRem >> 8) & 0xFF) + ((pAdd >> 8) & 0xFF);
                        sr = sr - ((pRem >> 16) & 0xFF) + ((pAdd >> 16) & 0xFF);
                    }
                }
                // O(1)-per-pixel sliding-window vertical pass
                for (int gx = 0; gx < gw; ++gx) {
                    uint32_t sr = 0, sg = 0, sb = 0;
                    for (int k = -rad; k <= rad; ++k) {
                        uint32_t p = bufB[static_cast<size_t>(std::clamp(k, 0, gh - 1)) * gw + gx];
                        sb += (p & 0xFF); sg += ((p >> 8) & 0xFF); sr += ((p >> 16) & 0xFF);
                    }
                    for (int gy = 0; gy < gh; ++gy) {
                        bufA[static_cast<size_t>(gy) * gw + gx] = 0xFF000000u | ((sr / win) << 16) | ((sg / win) << 8) | (sb / win);
                        uint32_t pRem = bufB[static_cast<size_t>(std::clamp(gy - rad, 0, gh - 1)) * gw + gx];
                        uint32_t pAdd = bufB[static_cast<size_t>(std::clamp(gy + rad + 1, 0, gh - 1)) * gw + gx];
                        sb = sb - (pRem & 0xFF) + (pAdd & 0xFF);
                        sg = sg - ((pRem >> 8) & 0xFF) + ((pAdd >> 8) & 0xFF);
                        sr = sr - ((pRem >> 16) & 0xFF) + ((pAdd >> 16) & 0xFF);
                    }
                }
            }
            ID2D1Bitmap* bmp = nullptr;
            D2D1_BITMAP_PROPERTIES props = D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
            if (SUCCEEDED(rt->CreateBitmap(D2D1::SizeU(static_cast<UINT32>(gw), static_cast<UINT32>(gh)), bufA.data(), static_cast<UINT32>(gw * 4), props, &bmp)) && bmp) {
                CachedBlurBmp* entry = StoreCachedBlur(bKey, s.id, rt, bmp);
                drawRoundedBlurBmp(bmp, entry ? entry->bmpBrush : nullptr, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            }
        }
    }

    void DrawShape(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, const Shape& s, float opacityMul, bool lowTier, const void* frozenBg = nullptr, int bgW = 0, int bgH = 0, const D2D1_RECT_F* clipBounds = nullptr) const {
        D2D1_COLOR_F baseColor = s.color;
        baseColor.a *= opacityMul;
        ID2D1StrokeStyle* style = GetStrokeStyle(s.strokePattern);
        uint32_t rng = s.seed ? s.seed : 1337u;

        bool canRotate = (s.type == ToolType::Rect || s.type == ToolType::Ellipse || s.type == ToolType::Diamond || s.type == ToolType::Text);
        bool rotated = canRotate && std::fabs(s.rotationDeg) > 0.05f;
        D2D1_MATRIX_3X2_F savedTf{};
        if (rotated) {
            D2D1_RECT_F rb = (s.type == ToolType::Text) ? s.GetBounds() : s.NormalizedRect();
            D2D1_POINT_2F ctr = D2D1::Point2F((rb.left + rb.right) * 0.5f, (rb.top + rb.bottom) * 0.5f);
            rt->GetTransform(&savedTf);
            rt->SetTransform(D2D1::Matrix3x2F::Rotation(s.rotationDeg, ctr) * savedTf);
        }
        struct RestoreTfGuard {
            ID2D1RenderTarget* rt; D2D1_MATRIX_3X2_F tf; bool active;
            ~RestoreTfGuard() { if (active) rt->SetTransform(tf); }
        } tfGuard{ rt, savedTf, rotated };

        if (s.type == ToolType::Blur) {
            DrawBlurRedact(rt, brush, s, frozenBg, bgW, bgH);
            return;
        }
        if (s.type == ToolType::StepBadge) {
            float sOp = std::clamp(s.strokeOpacity, 0.10f, 1.0f);
            D2D1_COLOR_F badgeCol = baseColor; badgeCol.a *= sOp;
            float r = std::clamp(s.fontSize * 0.78f, 11.0f, 34.0f);
            D2D1_ELLIPSE ell = D2D1::Ellipse(D2D1::Point2F(s.x1, s.y1), r, r);
            // Soft outer halo so badge stays legible on any bright or dark background
            brush->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.28f * sOp * opacityMul));
            rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(s.x1, s.y1 + 1.5f), r + 1.5f, r + 1.5f), brush);
            brush->SetColor(badgeCol);
            rt->FillEllipse(ell, brush);
            float lum = 0.299f * baseColor.r + 0.587f * baseColor.g + 0.114f * baseColor.b;
            D2D1_COLOR_F fg = (lum > 0.62f) ? D2D1::ColorF(0.08f, 0.08f, 0.10f, sOp * opacityMul) : D2D1::ColorF(1.0f, 1.0f, 1.0f, sOp * opacityMul);
            brush->SetColor(D2D1::ColorF(fg.r, fg.g, fg.b, 0.85f * sOp * opacityMul));
            rt->DrawEllipse(ell, brush, 1.5f);
            wchar_t nbuf[16]{};
            swprintf_s(nbuf, L"%d", std::max(1, s.stepNumber));
            if (IDWriteTextFormat* fmt = GetCachedCountdownFormat(r * 1.08f)) {
                brush->SetColor(fg);
                rt->DrawTextW(nbuf, static_cast<UINT32>(wcslen(nbuf)), fmt, D2D1::RectF(s.x1 - r, s.y1 - r, s.x1 + r, s.y1 + r), brush);
            }
            if (!s.text.empty() && dwrite) {
                if (IDWriteTextFormat* tf = GetCachedHandwritingFormat(s.fontSize, false)) {
                    float pad = 8.0f;
                    float rightAvail = clipBounds ? std::max(40.0f, clipBounds->right - (s.x1 + r + 14.0f)) : 1200.0f;
                    float leftAvail  = clipBounds ? std::max(40.0f, (s.x1 - r - 14.0f) - clipBounds->left) : 0.0f;
                    bool placeLeft = false;
                    float wrapW = rightAvail;
                    // P04/N24: Reuse O(1) LRU cached text layouts for Step Badge measurement & rendering
                    if (clipBounds) {
                        if (IDWriteTextLayout* probe = GetCachedTextLayout(s.text, tf, s.fontSize, false, 1600.0f, 800.0f, false, false)) {
                            DWRITE_TEXT_METRICS pm{}; probe->GetMetrics(&pm);
                            if (pm.widthIncludingTrailingWhitespace > rightAvail && leftAvail > rightAvail + 24.0f) {
                                placeLeft = true;
                                wrapW = leftAvail;
                            }
                        }
                    }
                    if (IDWriteTextLayout* layout = GetCachedTextLayout(s.text, tf, s.fontSize, false, wrapW, 800.0f, false, true)) {
                        DWRITE_TEXT_METRICS m{}; layout->GetMetrics(&m);
                        float textW = std::min(wrapW, m.widthIncludingTrailingWhitespace);
                        s.measuredW = std::max(12.0f, textW);
                        s.measuredH = std::max(s.fontSize * 1.25f, m.height);
                        s.measuredFontSize = s.fontSize;
                        s.measuredText = s.text;
                        float tx = placeLeft ? (s.x1 - r - pad - textW) : (s.x1 + r + pad);
                        float ty = s.y1 - m.height * 0.5f;
                        if (clipBounds) {
                            tx = std::clamp(tx, clipBounds->left + 6.0f, std::max(clipBounds->left + 6.0f, clipBounds->right - textW - 6.0f));
                            ty = std::clamp(ty, clipBounds->top + 4.0f, std::max(clipBounds->top + 4.0f, clipBounds->bottom - m.height - 4.0f));
                        }
                        if (s.textBackdrop) {
                            D2D1_RECT_F bg = D2D1::RectF(tx - 6.0f, ty - 3.0f, tx + textW + 8.0f, ty + m.height + 3.0f);
                            float bgA = std::clamp(s.fillOpacity, 0.15f, 0.96f) * opacityMul;
                            D2D1_COLOR_F bgCol = s.hasCustomFillColor ? D2D1::ColorF(s.fillColor.r, s.fillColor.g, s.fillColor.b, bgA) : D2D1::ColorF(0.0f, 0.0f, 0.0f, bgA);
                            brush->SetColor(bgCol);
                            rt->FillRoundedRectangle(D2D1::RoundedRect(bg, 6.0f, 6.0f), brush);
                        }
                        brush->SetColor(badgeCol);
                        rt->DrawTextLayout(D2D1::Point2F(tx, ty), layout, brush);
                    }
                }
            }
            return;
        }
        if (s.type == ToolType::Rect) {
            D2D1_RECT_F r = s.NormalizedRect();
            bool skipOutline = (s.fillPattern == FillPattern::DimmedTint && s.hideOutlineOnTint);
            D2D1_COLOR_F fCol = s.hasCustomFillColor ? D2D1::ColorF(s.fillColor.r, s.fillColor.g, s.fillColor.b, s.fillColor.a * opacityMul) : baseColor;
            DrawInsetFill(rt, brush, r, 0, s.fillPattern, fCol, s.fillOpacity, skipOutline ? 0.0f : s.strokeWidth, s.sketchy, rng, lowTier);
            if (!skipOutline) {
                D2D1_COLOR_F outlineCol = baseColor;
                outlineCol.a *= std::clamp(s.strokeOpacity, 0.10f, 1.0f);
                brush->SetColor(outlineCol);
                DrawSmoothRoughRect(rt, brush, style, r, s.strokeWidth, s.sketchy, rng, lowTier);
            }
        } else if (s.type == ToolType::Ellipse) {
            D2D1_RECT_F r = s.NormalizedRect();
            bool skipOutline = (s.fillPattern == FillPattern::DimmedTint && s.hideOutlineOnTint);
            D2D1_COLOR_F fCol = s.hasCustomFillColor ? D2D1::ColorF(s.fillColor.r, s.fillColor.g, s.fillColor.b, s.fillColor.a * opacityMul) : baseColor;
            DrawInsetFill(rt, brush, r, 1, s.fillPattern, fCol, s.fillOpacity, skipOutline ? 0.0f : s.strokeWidth, s.sketchy, rng, lowTier);
            if (!skipOutline) {
                D2D1_COLOR_F outlineCol = baseColor;
                outlineCol.a *= std::clamp(s.strokeOpacity, 0.10f, 1.0f);
                brush->SetColor(outlineCol);
                DrawRoughEllipse(rt, brush, style, (r.left + r.right) * 0.5f, (r.top + r.bottom) * 0.5f, (r.right - r.left) * 0.5f, (r.bottom - r.top) * 0.5f, s.strokeWidth, s.sketchy, rng, lowTier);
            }
        } else if (s.type == ToolType::Diamond) {
            D2D1_RECT_F r = s.NormalizedRect();
            bool skipOutline = (s.fillPattern == FillPattern::DimmedTint && s.hideOutlineOnTint);
            D2D1_COLOR_F fCol = s.hasCustomFillColor ? D2D1::ColorF(s.fillColor.r, s.fillColor.g, s.fillColor.b, s.fillColor.a * opacityMul) : baseColor;
            DrawInsetFill(rt, brush, r, 2, s.fillPattern, fCol, s.fillOpacity, skipOutline ? 0.0f : s.strokeWidth, s.sketchy, rng, lowTier);
            if (!skipOutline) {
                D2D1_COLOR_F outlineCol = baseColor;
                outlineCol.a *= std::clamp(s.strokeOpacity, 0.10f, 1.0f);
                brush->SetColor(outlineCol);
                DrawRoughDiamond(rt, brush, style, r, s.strokeWidth, s.sketchy, rng, lowTier);
            }
        } else if (s.type == ToolType::Line) {
            D2D1_COLOR_F lineCol = baseColor; lineCol.a *= std::clamp(s.strokeOpacity, 0.10f, 1.0f);
            brush->SetColor(lineCol);
            DrawRoughSegment(rt, brush, style, s.x1, s.y1, s.x2, s.y2, s.strokeWidth, s.sketchy, rng, lowTier);
        } else if (s.type == ToolType::Arrow) {
            auto renderArrowPass = [&](D2D1_COLOR_F col, float w, uint32_t passRng) {
                brush->SetColor(col);
                if (s.arrowRouting == ArrowRouting::Straight && !s.hasCustomCurve) {
                    float len = Dist2D(s.x1, s.y1, s.x2, s.y2);
                    DrawRoughSegment(rt, brush, style, s.x1, s.y1, s.x2, s.y2, w, s.sketchy, passRng, lowTier);
                    DrawArrowHead(rt, brush, s.x2, s.y2, s.x1, s.y1, w, s.sketchy, passRng, lowTier, len);
                    if (s.doubleEndedArrow) DrawArrowHead(rt, brush, s.x1, s.y1, s.x2, s.y2, w, s.sketchy, passRng, lowTier, len);
                } else if (s.arrowRouting == ArrowRouting::Elbow) {
                    auto pts = ComputeElbowPoints(s);
                    float totalLen = 0.0f;
                    for (size_t i = 0; i + 1 < pts.size(); ++i) {
                        totalLen += Dist2D(pts[i].x, pts[i].y, pts[i + 1].x, pts[i + 1].y);
                        DrawRoughSegment(rt, brush, style, pts[i].x, pts[i].y, pts[i + 1].x, pts[i + 1].y, w, s.sketchy, passRng, lowTier);
                    }
                    Vec2 fromPt{ s.x1, s.y1 };
                    for (size_t i = pts.size() - 1; i > 0; --i) {
                        if (Dist2D(pts[i - 1].x, pts[i - 1].y, pts[i].x, pts[i].y) >= 1.0f) { fromPt = pts[i - 1]; break; }
                    }
                    DrawArrowHead(rt, brush, s.x2, s.y2, fromPt.x, fromPt.y, w, s.sketchy, passRng, lowTier, totalLen);
                    if (s.doubleEndedArrow && pts.size() >= 2) {
                        Vec2 startFrom = pts[1];
                        for (size_t i = 1; i < pts.size(); ++i) {
                            if (Dist2D(pts[0].x, pts[0].y, pts[i].x, pts[i].y) >= 1.0f) { startFrom = pts[i]; break; }
                        }
                        DrawArrowHead(rt, brush, s.x1, s.y1, startFrom.x, startFrom.y, w, s.sketchy, passRng, lowTier, totalLen);
                    }
                } else {
                    Vec2 ctrl = ComputeCurveControl(s);
                    float approxLen = 0.5f * (Dist2D(s.x1, s.y1, s.x2, s.y2) + Dist2D(s.x1, s.y1, ctrl.x, ctrl.y) + Dist2D(ctrl.x, ctrl.y, s.x2, s.y2));
                    RoughOptions o = MakeOptions(s.sketchy, lowTier);
                    uint32_t localRng = passRng;
                    passRng = NextRand(passRng);
                    float lcx = ctrl.x - s.x1, lcy = ctrl.y - s.y1;
                    float lx2 = s.x2 - s.x1, ly2 = s.y2 - s.y1;
                    uint64_t cKey = MixHash64(0x43415253ULL, FloatKey(lcx));
                    cKey = MixHash64(cKey, FloatKey(lcy));
                    cKey = MixHash64(cKey, FloatKey(lx2));
                    cKey = MixHash64(cKey, FloatKey(ly2));
                    cKey = MixHash64(cKey, (static_cast<uint64_t>(localRng) << 2) | (s.sketchy ? 2ULL : 0ULL) | (lowTier ? 1ULL : 0ULL));
                    auto drawCurvedAtOrigin = [&](ID2D1PathGeometry* g) {
                        D2D1_MATRIX_3X2_F prevTf;
                        rt->GetTransform(&prevTf);
                        rt->SetTransform(D2D1::Matrix3x2F::Translation(s.x1, s.y1) * prevTf);
                        DrawPathOptimized(rt, g, cKey, brush, w, style, lowTier);
                        rt->SetTransform(prevTf);
                    };
                    if (ID2D1PathGeometry* cached = FindCachedGeom(cKey)) {
                        drawCurvedAtOrigin(cached);
                    } else {
                        int passes = (!s.sketchy || o.disableMultiStroke) ? 1 : 2;
                        ID2D1PathGeometry* path = nullptr;
                        if (SUCCEEDED(factory->CreatePathGeometry(&path)) && path) {
                            ID2D1GeometrySink* sink = nullptr;
                            if (SUCCEEDED(path->Open(&sink))) {
                                for (int p = 0; p < passes; ++p) {
                                    float off = (p == 0) ? 1.3f : 0.65f;
                                    float ox = RoughOffsetOpt(off, o, localRng), oy = RoughOffsetOpt(off, o, localRng);
                                    sink->BeginFigure(D2D1::Point2F(ox, oy), D2D1_FIGURE_BEGIN_HOLLOW);
                                    sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(lcx + ox * 1.3f, lcy + oy * 1.3f), D2D1::Point2F(lx2 + ox, ly2 + oy)));
                                    sink->EndFigure(D2D1_FIGURE_END_OPEN);
                                }
                                sink->Close(); sink->Release();
                            }
                            drawCurvedAtOrigin(path);
                            StoreCachedGeom(cKey, path);
                        }
                    }
                    Vec2 tanFrom = (Dist2D(ctrl.x, ctrl.y, s.x2, s.y2) >= 1.5f) ? ctrl : Vec2{ s.x1, s.y1 };
                    DrawArrowHead(rt, brush, s.x2, s.y2, tanFrom.x, tanFrom.y, w, s.sketchy, passRng, lowTier, approxLen);
                    if (s.doubleEndedArrow) {
                        Vec2 tanStart = (Dist2D(ctrl.x, ctrl.y, s.x1, s.y1) >= 1.5f) ? ctrl : Vec2{ s.x2, s.y2 };
                        DrawArrowHead(rt, brush, s.x1, s.y1, tanStart.x, tanStart.y, w, s.sketchy, passRng, lowTier, approxLen);
                    }
                }
            };
            D2D1_COLOR_F arrCol = baseColor; arrCol.a *= std::clamp(s.strokeOpacity, 0.10f, 1.0f);
            renderArrowPass(arrCol, s.strokeWidth, rng);
        } else if (s.type == ToolType::Pen || s.type == ToolType::Highlighter) {
            if (s.points.size() < 2) return;
            float drawW = s.strokeWidth;
            float hlOpacity = 1.0f;
            if (s.type == ToolType::Pen) {
                D2D1_COLOR_F penCol = baseColor; penCol.a *= std::clamp(s.strokeOpacity, 0.10f, 1.0f);
                brush->SetColor(penCol);
            } else {
                // N06: Single-pass uniform translucency via ID2D1Layer when chunked, so 64-pt chunks NEVER show alpha seams!
                hlOpacity = 0.34f * std::clamp(s.strokeOpacity, 0.15f, 1.0f) * opacityMul;
                D2D1_COLOR_F col = baseColor; col.a = hlOpacity;
                brush->SetColor(col);
                drawW = std::max(14.0f, s.strokeWidth * 4.2f);
            }
            // F17 + F19 + N06: Incremental 64-point chunked geometry for BOTH Pen & long Highlighter strokes (O(1) amortized append).
            constexpr size_t kPenChunkPts = 64;
            auto buildSegmentGeom = [&](size_t startIdx, size_t endIdx, bool isFinalTail) -> ID2D1PathGeometry* {
                ID2D1PathGeometry* path = nullptr;
                if (SUCCEEDED(factory->CreatePathGeometry(&path)) && path) {
                    ID2D1GeometrySink* sink = nullptr;
                    if (SUCCEEDED(path->Open(&sink))) {
                        D2D1_POINT_2F startPt = (startIdx == 0)
                            ? D2D1::Point2F(s.points[0].x, s.points[0].y)
                            : D2D1::Point2F((s.points[startIdx - 1].x + s.points[startIdx].x) * 0.5f,
                                            (s.points[startIdx - 1].y + s.points[startIdx].y) * 0.5f);
                        sink->BeginFigure(startPt, D2D1_FIGURE_BEGIN_HOLLOW);
                        size_t loopStart = (startIdx == 0) ? 1 : startIdx;
                        size_t loopEnd = isFinalTail ? (endIdx - 1) : endIdx;
                        for (size_t i = loopStart; i < loopEnd && i + 1 < s.points.size(); ++i) {
                            sink->AddQuadraticBezier(D2D1::QuadraticBezierSegment(
                                D2D1::Point2F(s.points[i].x, s.points[i].y),
                                D2D1::Point2F((s.points[i].x + s.points[i + 1].x) * 0.5f,
                                              (s.points[i].y + s.points[i + 1].y) * 0.5f)));
                        }
                        if (isFinalTail) {
                            sink->AddLine(D2D1::Point2F(s.points.back().x, s.points.back().y));
                        }
                        sink->EndFigure(D2D1_FIGURE_END_OPEN);
                        sink->Close(); sink->Release();
                    }
                    g_diag.penGeomRebuilds.fetch_add(1, std::memory_order_relaxed);
                }
                return path;
            };
            if (s.points.size() > kPenChunkPts) {
                bool useHlLayer = (s.type == ToolType::Highlighter);
                ID2D1Layer* hlLayer = nullptr;
                bool layerPushed = false;
                if (useHlLayer && SUCCEEDED(rt->CreateLayer(nullptr, &hlLayer)) && hlLayer) {
                    // R01: Use GetBounds() (iterates s.points) so long Highlighter strokes (>64 pts) are never clipped to start point!
                    D2D1_RECT_F lBounds = s.GetBounds();
                    float pad = drawW + 8.0f;
                    lBounds.left -= pad; lBounds.top -= pad; lBounds.right += pad; lBounds.bottom += pad;
                    D2D1_LAYER_PARAMETERS lp = D2D1::LayerParameters(lBounds, nullptr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE, D2D1::IdentityMatrix(), hlOpacity);
                    rt->PushLayer(lp, hlLayer);
                    layerPushed = true;
                    D2D1_COLOR_F opaqueCol = baseColor; opaqueCol.a = 1.0f;
                    brush->SetColor(opaqueCol);
                }
                if (!useHlLayer || layerPushed) {
                    size_t nPts = s.points.size();
                    size_t chunkIdx = 0;
                    for (size_t start = 0; start < nPts; start += kPenChunkPts, ++chunkIdx) {
                        size_t end = std::min(nPts, start + kPenChunkPts);
                        bool isTail = (end == nPts);
                        uint64_t cKey = MixHash64(useHlLayer ? 0x484C434BULL : 0x50454E43ULL, static_cast<uint64_t>(s.id));
                        cKey = MixHash64(cKey, s.transformRevision);
                        cKey = MixHash64(cKey, static_cast<uint64_t>(chunkIdx));
                        if (isTail) {
                            cKey = MixHash64(cKey, s.geomRevision);
                            cKey = MixHash64(cKey, static_cast<uint64_t>(end - start));
                        }
                        if (ID2D1PathGeometry* cached = FindCachedGeom(cKey)) {
                            rt->DrawGeometry(cached, brush, drawW, solidStyle);
                        } else if (ID2D1PathGeometry* path = buildSegmentGeom(start, end, isTail)) {
                            rt->DrawGeometry(path, brush, drawW, solidStyle);
                            StoreCachedGeom(cKey, path);
                        }
                    }
                    if (layerPushed) rt->PopLayer();
                    SafeRelease(&hlLayer);
                } else {
                    SafeRelease(&hlLayer);
                    uint64_t pKey = MixHash64(0x50454E50ULL, static_cast<uint64_t>(s.id));
                    pKey = MixHash64(pKey, s.transformRevision);
                    pKey = MixHash64(pKey, s.geomRevision);
                    pKey = MixHash64(pKey, static_cast<uint64_t>(s.points.size()));
                    if (ID2D1PathGeometry* cached = FindCachedGeom(pKey)) {
                        rt->DrawGeometry(cached, brush, drawW, solidStyle);
                    } else if (ID2D1PathGeometry* path = buildSegmentGeom(0, s.points.size(), true)) {
                        rt->DrawGeometry(path, brush, drawW, solidStyle);
                        StoreCachedGeom(pKey, path);
                    }
                }
            } else {
                uint64_t pKey = MixHash64(0x50454E50ULL, static_cast<uint64_t>(s.id));
                pKey = MixHash64(pKey, s.transformRevision);
                pKey = MixHash64(pKey, s.geomRevision);
                pKey = MixHash64(pKey, static_cast<uint64_t>(s.points.size()));
                if (ID2D1PathGeometry* cached = FindCachedGeom(pKey)) {
                    rt->DrawGeometry(cached, brush, drawW, solidStyle);
                } else if (ID2D1PathGeometry* path = buildSegmentGeom(0, s.points.size(), true)) {
                    rt->DrawGeometry(path, brush, drawW, solidStyle);
                    StoreCachedGeom(pKey, path);
                }
            }
        } else if (s.type == ToolType::Text) {
            if (s.text.empty()) return;
            if (IDWriteTextFormat* fmt = GetCachedHandwritingFormat(s.fontSize, false)) {
                if (IDWriteTextLayout* layout = GetCachedTextLayout(s.text, fmt, s.fontSize, false, 1200.0f, 800.0f, false)) {
                    DWRITE_TEXT_METRICS m{}; layout->GetMetrics(&m);
                    s.measuredW = std::max(12.0f, m.widthIncludingTrailingWhitespace);
                    s.measuredH = std::max(s.fontSize * 1.25f, m.height);
                    s.measuredFontSize = s.fontSize;
                    s.measuredText = s.text;
                    if (s.textBackdrop) {
                        D2D1_RECT_F bg = D2D1::RectF(s.x1 - 8, s.y1 - 4, s.x1 + m.widthIncludingTrailingWhitespace + 8, s.y1 + m.height + 4);
                        float bgA = std::clamp(s.fillOpacity, 0.15f, 0.96f) * opacityMul;
                        D2D1_COLOR_F bgCol = s.hasCustomFillColor ? D2D1::ColorF(s.fillColor.r, s.fillColor.g, s.fillColor.b, bgA) : D2D1::ColorF(0.0f, 0.0f, 0.0f, bgA);
                        brush->SetColor(bgCol);
                        rt->FillRoundedRectangle(D2D1::RoundedRect(bg, 6.0f, 6.0f), brush);
                    }
                    D2D1_COLOR_F txtCol = baseColor; txtCol.a *= std::clamp(s.strokeOpacity, 0.10f, 1.0f);
                    brush->SetColor(txtCol);
                    rt->DrawTextLayout(D2D1::Point2F(s.x1, s.y1), layout, brush);
                }
            }
        }

        // Excalidraw-style bound text labels inside Rect/Ellipse and centered on Arrow/Line midpoints!
        if (s.type != ToolType::Text && !s.text.empty() && dwrite) {
            if (IDWriteTextFormat* fmt = GetCachedHandwritingFormat(s.fontSize, true)) {
                float maxW = (s.type == ToolType::Rect || s.type == ToolType::Ellipse || s.type == ToolType::Diamond) ? std::max(60.0f, std::fabs(s.x2 - s.x1) - 20.0f) : 420.0f;
                if (IDWriteTextLayout* layout = GetCachedTextLayout(s.text, fmt, s.fontSize, true, maxW, 400.0f, true)) {
                    DWRITE_TEXT_METRICS m{}; layout->GetMetrics(&m);
                    Vec2 ctr = GetShapeLabelCenter(s);
                    float bx = ctr.x - maxW * 0.5f;
                    float by = ctr.y - (m.top + m.height * 0.5f);
                    if (s.type == ToolType::Arrow || s.type == ToolType::Line) {
                        float halfW = std::max(14.0f, m.widthIncludingTrailingWhitespace * 0.5f) + 8.0f;
                        float halfH = std::max(10.0f, m.height * 0.5f) + 3.5f;
                        D2D1_RECT_F pill = D2D1::RectF(ctr.x - halfW, ctr.y - halfH, ctr.x + halfW, ctr.y + halfH);
                        brush->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.84f * opacityMul));
                        rt->FillRoundedRectangle(D2D1::RoundedRect(pill, 6.0f, 6.0f), brush);
                        brush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.14f * opacityMul));
                        rt->DrawRoundedRectangle(D2D1::RoundedRect(pill, 6.0f, 6.0f), brush, 1.0f);
                    }
                    brush->SetColor(baseColor);
                    rt->DrawTextLayout(D2D1::Point2F(bx, by), layout, brush);
                }
            }
        }
    }

    void DrawVectorIcon(ID2D1RenderTarget* rt, ID2D1SolidColorBrush* brush, IconKind kind, const D2D1_RECT_F& r, float dpiScale) const {
        float cx = (r.left + r.right) * 0.5f, cy = (r.top + r.bottom) * 0.5f;
        float s = 7.2f * dpiScale, sw = 1.6f * dpiScale;

        switch (kind) {
            case IconKind::VecHand: {
                // Clean pointer cursor icon for single-element select/move
                ID2D1PathGeometry* p = nullptr;
                if (SUCCEEDED(factory->CreatePathGeometry(&p))) {
                    ID2D1GeometrySink* sk = nullptr;
                    if (SUCCEEDED(p->Open(&sk))) {
                        sk->BeginFigure(D2D1::Point2F(cx - s * 0.45f, cy - s * 0.75f), D2D1_FIGURE_BEGIN_HOLLOW);
                        sk->AddLine(D2D1::Point2F(cx - s * 0.45f, cy + s * 0.62f));
                        sk->AddLine(D2D1::Point2F(cx - s * 0.05f, cy + s * 0.25f));
                        sk->AddLine(D2D1::Point2F(cx + s * 0.52f, cy + s * 0.25f));
                        sk->EndFigure(D2D1_FIGURE_END_CLOSED);
                        sk->Close(); sk->Release();
                    }
                    rt->DrawGeometry(p, brush, sw, solidStyle);
                    p->Release();
                }
                break;
            }
            case IconKind::VecLasso:
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy - s * 0.10f), s * 0.78f, s * 0.58f), brush, sw, dashedStyle);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + s * 0.45f, cy + s * 0.52f), 2.2f * dpiScale, 2.2f * dpiScale), brush);
                break;
            case IconKind::VecLaser:
                rt->DrawLine(D2D1::Point2F(cx - s * 0.75f, cy + s * 0.75f), D2D1::Point2F(cx + s * 0.30f, cy - s * 0.30f), brush, sw, solidStyle);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + s * 0.48f, cy - s * 0.48f), 2.8f * dpiScale, 2.8f * dpiScale), brush);
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx + s * 0.48f, cy - s * 0.48f), 5.0f * dpiScale, 5.0f * dpiScale), brush, 1.0f * dpiScale);
                break;
            case IconKind::VecRect:
                rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - s * 0.82f, cy - s * 0.62f, cx + s * 0.82f, cy + s * 0.62f), 2.0f * dpiScale, 2.0f * dpiScale), brush, sw);
                break;
            case IconKind::VecEllipse:
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), s * 0.78f, s * 0.64f), brush, sw);
                break;
            case IconKind::VecDiamond: {
                float dx = s * 0.80f, dy = s * 0.76f;
                rt->DrawLine(D2D1::Point2F(cx, cy - dy), D2D1::Point2F(cx + dx, cy), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + dx, cy), D2D1::Point2F(cx, cy + dy), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx, cy + dy), D2D1::Point2F(cx - dx, cy), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - dx, cy), D2D1::Point2F(cx, cy - dy), brush, sw, solidStyle);
                break;
            }
            case IconKind::VecArrow:
            case IconKind::VecArrowStraight: {
                D2D1_POINT_2F p0{ cx - s * 0.75f, cy + s * 0.68f }, p1{ cx + s * 0.75f, cy - s * 0.68f };
                rt->DrawLine(p0, p1, brush, sw, solidStyle);
                rt->DrawLine(p1, D2D1::Point2F(p1.x - s * 0.58f, p1.y + s * 0.06f), brush, sw, solidStyle);
                rt->DrawLine(p1, D2D1::Point2F(p1.x - s * 0.06f, p1.y + s * 0.58f), brush, sw, solidStyle);
                break;
            }
            case IconKind::VecArrowDouble: {
                D2D1_POINT_2F p0{ cx - s * 0.78f, cy + s * 0.68f }, p1{ cx + s * 0.78f, cy - s * 0.68f };
                rt->DrawLine(p0, p1, brush, sw, solidStyle);
                // Top-right arrowhead
                rt->DrawLine(p1, D2D1::Point2F(p1.x - s * 0.54f, p1.y + s * 0.05f), brush, sw, solidStyle);
                rt->DrawLine(p1, D2D1::Point2F(p1.x - s * 0.05f, p1.y + s * 0.54f), brush, sw, solidStyle);
                // Bottom-left arrowhead
                rt->DrawLine(p0, D2D1::Point2F(p0.x + s * 0.54f, p0.y - s * 0.05f), brush, sw, solidStyle);
                rt->DrawLine(p0, D2D1::Point2F(p0.x + s * 0.05f, p0.y - s * 0.54f), brush, sw, solidStyle);
                break;
            }
            case IconKind::VecArrowCurved: {
                ID2D1PathGeometry* p = nullptr;
                if (SUCCEEDED(factory->CreatePathGeometry(&p))) {
                    ID2D1GeometrySink* sk = nullptr;
                    if (SUCCEEDED(p->Open(&sk))) {
                        sk->BeginFigure(D2D1::Point2F(cx - s * 0.75f, cy + s * 0.55f), D2D1_FIGURE_BEGIN_HOLLOW);
                        sk->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(cx - s * 0.1f, cy - s * 0.85f), D2D1::Point2F(cx + s * 0.75f, cy - s * 0.25f)));
                        sk->EndFigure(D2D1_FIGURE_END_OPEN);
                        sk->Close(); sk->Release();
                    }
                    rt->DrawGeometry(p, brush, sw, solidStyle);
                    p->Release();
                }
                rt->DrawLine(D2D1::Point2F(cx + s * 0.75f, cy - s * 0.25f), D2D1::Point2F(cx + s * 0.28f, cy - s * 0.55f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.75f, cy - s * 0.25f), D2D1::Point2F(cx + s * 0.38f, cy + s * 0.20f), brush, sw, solidStyle);
                break;
            }
            case IconKind::VecArrowElbow:
                rt->DrawLine(D2D1::Point2F(cx - s * 0.75f, cy + s * 0.55f), D2D1::Point2F(cx, cy + s * 0.55f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx, cy + s * 0.55f), D2D1::Point2F(cx, cy - s * 0.45f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx, cy - s * 0.45f), D2D1::Point2F(cx + s * 0.75f, cy - s * 0.45f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.75f, cy - s * 0.45f), D2D1::Point2F(cx + s * 0.35f, cy - s * 0.80f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.75f, cy - s * 0.45f), D2D1::Point2F(cx + s * 0.35f, cy - s * 0.10f), brush, sw, solidStyle);
                break;
            case IconKind::VecLine:
                // Previous icon: plain diagonal line (cx-s*0.75, cy+s*0.68) -> (cx+s*0.75, cy-s*0.68)
                // Updated with crisp endpoint dots so Line is visually unmistakable from Pen
                rt->DrawLine(D2D1::Point2F(cx - s * 0.62f, cy + s * 0.56f), D2D1::Point2F(cx + s * 0.62f, cy - s * 0.56f), brush, sw, solidStyle);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - s * 0.66f, cy + s * 0.60f), 2.3f * dpiScale, 2.3f * dpiScale), brush);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + s * 0.66f, cy - s * 0.60f), 2.3f * dpiScale, 2.3f * dpiScale), brush);
                break;
            case IconKind::VecStrokeSolid:
                rt->DrawLine(D2D1::Point2F(cx - s * 0.82f, cy), D2D1::Point2F(cx + s * 0.82f, cy), brush, sw * 1.2f, solidStyle);
                break;
            case IconKind::VecStrokeDashed: {
                // 2 bold dashes separated by a clear wide center gap so it reads unmistakably as Dashed
                rt->DrawLine(D2D1::Point2F(cx - s * 0.86f, cy), D2D1::Point2F(cx - s * 0.24f, cy), brush, sw * 1.3f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.24f, cy), D2D1::Point2F(cx + s * 0.86f, cy), brush, sw * 1.3f, solidStyle);
                break;
            }
            case IconKind::VecFillOutline:
                rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - s * 0.68f, cy - s * 0.68f, cx + s * 0.68f, cy + s * 0.68f), 2.0f * dpiScale, 2.0f * dpiScale), brush, sw);
                break;
            case IconKind::VecFillTint: {
                D2D1_RECT_F b = D2D1::RectF(cx - s * 0.68f, cy - s * 0.68f, cx + s * 0.68f, cy + s * 0.68f);
                D2D1_COLOR_F orig = brush->GetColor(), t = orig; t.a *= 0.40f;
                brush->SetColor(t); rt->FillRoundedRectangle(D2D1::RoundedRect(b, 2.0f * dpiScale, 2.0f * dpiScale), brush);
                brush->SetColor(orig); rt->DrawRoundedRectangle(D2D1::RoundedRect(b, 2.0f * dpiScale, 2.0f * dpiScale), brush, sw);
                break;
            }
            case IconKind::VecFillHachure: {
                D2D1_RECT_F b = D2D1::RectF(cx - s * 0.68f, cy - s * 0.68f, cx + s * 0.68f, cy + s * 0.68f);
                rt->DrawRoundedRectangle(D2D1::RoundedRect(b, 2.0f * dpiScale, 2.0f * dpiScale), brush, sw);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.55f, cy + s * 0.15f), D2D1::Point2F(cx + s * 0.15f, cy - s * 0.55f), brush, sw * 0.8f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.20f, cy + s * 0.55f), D2D1::Point2F(cx + s * 0.55f, cy - s * 0.20f), brush, sw * 0.8f, solidStyle);
                break;
            }
            case IconKind::VecSketchy: {
                ID2D1PathGeometry* p = nullptr;
                if (SUCCEEDED(factory->CreatePathGeometry(&p))) {
                    ID2D1GeometrySink* sk = nullptr;
                    if (SUCCEEDED(p->Open(&sk))) {
                        sk->BeginFigure(D2D1::Point2F(cx - s * 0.8f, cy + s * 0.2f), D2D1_FIGURE_BEGIN_HOLLOW);
                        sk->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(cx - s * 0.3f, cy - s * 0.6f), D2D1::Point2F(cx, cy)));
                        sk->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(cx + s * 0.3f, cy + s * 0.6f), D2D1::Point2F(cx + s * 0.8f, cy - s * 0.2f)));
                        sk->EndFigure(D2D1_FIGURE_END_OPEN);
                        sk->Close(); sk->Release();
                    }
                    rt->DrawGeometry(p, brush, sw, solidStyle);
                    p->Release();
                }
                break;
            }
            case IconKind::VecClean:
                rt->DrawRectangle(D2D1::RectF(cx - s * 0.68f, cy - s * 0.55f, cx + s * 0.68f, cy + s * 0.55f), brush, sw);
                break;
            case IconKind::VecPen:
                rt->DrawLine(D2D1::Point2F(cx - s * 0.62f, cy + s * 0.62f), D2D1::Point2F(cx + s * 0.55f, cy - s * 0.55f), brush, sw * 1.25f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.78f, cy + s * 0.78f), D2D1::Point2F(cx - s * 0.50f, cy + s * 0.50f), brush, sw * 0.85f, solidStyle);
                break;
            case IconKind::VecHighlighter:
                rt->DrawLine(D2D1::Point2F(cx - s * 0.22f, cy + s * 0.22f), D2D1::Point2F(cx + s * 0.62f, cy - s * 0.62f), brush, sw * 1.7f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.76f, cy + s * 0.66f), D2D1::Point2F(cx + s * 0.55f, cy + s * 0.66f), brush, sw * 1.4f, solidStyle);
                break;
            case IconKind::VecText:
            case IconKind::VecTextPlain:
                rt->DrawLine(D2D1::Point2F(cx - s * 0.65f, cy - s * 0.65f), D2D1::Point2F(cx + s * 0.65f, cy - s * 0.65f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx, cy - s * 0.65f), D2D1::Point2F(cx, cy + s * 0.70f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.26f, cy + s * 0.70f), D2D1::Point2F(cx + s * 0.26f, cy + s * 0.70f), brush, sw * 0.9f, solidStyle);
                break;
            case IconKind::VecTextFilled: {
                D2D1_RECT_F pill = D2D1::RectF(cx - s * 0.85f, cy - s * 0.65f, cx + s * 0.85f, cy + s * 0.65f);
                D2D1_COLOR_F orig = brush->GetColor(), bg = orig; bg.a *= 0.28f;
                brush->SetColor(bg); rt->FillRoundedRectangle(D2D1::RoundedRect(pill, 3 * dpiScale, 3 * dpiScale), brush);
                brush->SetColor(orig);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.45f, cy - s * 0.35f), D2D1::Point2F(cx + s * 0.45f, cy - s * 0.35f), brush, sw * 0.95f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx, cy - s * 0.35f), D2D1::Point2F(cx, cy + s * 0.40f), brush, sw * 0.95f, solidStyle);
                break;
            }
            case IconKind::VecBlur:
            case IconKind::VecBlurMosaic: {
                float b = s * 0.44f;
                rt->FillRectangle(D2D1::RectF(cx - b * 1.6f, cy - b * 1.6f, cx - b * 0.2f, cy - b * 0.2f), brush);
                rt->FillRectangle(D2D1::RectF(cx + b * 0.2f, cy + b * 0.2f, cx + b * 1.6f, cy + b * 1.6f), brush);
                D2D1_COLOR_F orig = brush->GetColor(), dim = orig; dim.a *= 0.42f;
                brush->SetColor(dim);
                rt->FillRectangle(D2D1::RectF(cx + b * 0.2f, cy - b * 1.6f, cx + b * 1.6f, cy - b * 0.2f), brush);
                rt->FillRectangle(D2D1::RectF(cx - b * 1.6f, cy + b * 0.2f, cx - b * 0.2f, cy + b * 1.6f), brush);
                brush->SetColor(orig);
                break;
            }
            case IconKind::VecBlurGaussian: {
                D2D1_COLOR_F orig = brush->GetColor();
                D2D1_COLOR_F outer = orig; outer.a *= 0.28f;
                brush->SetColor(outer);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), s * 0.84f, s * 0.84f), brush);
                D2D1_COLOR_F mid = orig; mid.a *= 0.56f;
                brush->SetColor(mid);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), s * 0.54f, s * 0.54f), brush);
                brush->SetColor(orig);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), s * 0.26f, s * 0.26f), brush);
                break;
            }
            case IconKind::VecStepBadge: {
                float r = s * 0.86f;
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), brush, sw);
                // Crisp '1' numeral inside the circle
                rt->DrawLine(D2D1::Point2F(cx, cy - r * 0.48f), D2D1::Point2F(cx, cy + r * 0.46f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - r * 0.24f, cy - r * 0.24f), D2D1::Point2F(cx, cy - r * 0.48f), brush, sw * 0.9f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - r * 0.26f, cy + r * 0.46f), D2D1::Point2F(cx + r * 0.28f, cy + r * 0.46f), brush, sw * 0.9f, solidStyle);
                break;
            }
            case IconKind::VecEraserObject:
                rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - s * 0.72f, cy - s * 0.42f, cx + s * 0.72f, cy + s * 0.42f), 2 * dpiScale, 2 * dpiScale), brush, sw);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.12f, cy - s * 0.42f), D2D1::Point2F(cx - s * 0.12f, cy + s * 0.42f), brush, sw * 0.85f);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.72f, cy + s * 0.72f), D2D1::Point2F(cx + s * 0.72f, cy + s * 0.72f), brush, sw * 0.85f, solidStyle);
                break;
            case IconKind::VecEraserSplit:
                rt->DrawLine(D2D1::Point2F(cx - s * 0.80f, cy + s * 0.45f), D2D1::Point2F(cx - s * 0.22f, cy + s * 0.10f), brush, sw * 1.15f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.22f, cy - s * 0.10f), D2D1::Point2F(cx + s * 0.80f, cy - s * 0.45f), brush, sw * 1.15f, solidStyle);
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), s * 0.30f, s * 0.30f), brush, sw * 0.9f, dashedStyle);
                break;
            case IconKind::VecFullScreen:
                rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - s * 0.88f, cy - s * 0.65f, cx + s * 0.88f, cy + s * 0.52f), 2.5f * dpiScale, 2.5f * dpiScale), brush, sw);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.32f, cy + s * 0.80f), D2D1::Point2F(cx + s * 0.32f, cy + s * 0.80f), brush, sw, solidStyle);
                break;
            case IconKind::VecWindowMode: {
                D2D1_RECT_F w = D2D1::RectF(cx - s * 0.84f, cy - s * 0.66f, cx + s * 0.84f, cy + s * 0.66f);
                rt->DrawRoundedRectangle(D2D1::RoundedRect(w, 2.5f * dpiScale, 2.5f * dpiScale), brush, sw);
                rt->DrawLine(D2D1::Point2F(w.left, w.top + s * 0.38f), D2D1::Point2F(w.right, w.top + s * 0.38f), brush, sw * 0.85f);
                break;
            }
            case IconKind::VecFreeformMode: {
                ID2D1PathGeometry* p = nullptr;
                if (SUCCEEDED(factory->CreatePathGeometry(&p))) {
                    ID2D1GeometrySink* sk = nullptr;
                    if (SUCCEEDED(p->Open(&sk))) {
                        sk->BeginFigure(D2D1::Point2F(cx - s * 0.7f, cy - s * 0.2f), D2D1_FIGURE_BEGIN_HOLLOW);
                        sk->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(cx - s * 0.3f, cy - s * 0.9f), D2D1::Point2F(cx + s * 0.5f, cy - s * 0.5f)));
                        sk->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(cx + s * 0.9f, cy + s * 0.2f), D2D1::Point2F(cx + s * 0.1f, cy + s * 0.7f)));
                        sk->AddQuadraticBezier(D2D1::QuadraticBezierSegment(D2D1::Point2F(cx - s * 0.8f, cy + s * 0.6f), D2D1::Point2F(cx - s * 0.7f, cy - s * 0.2f)));
                        sk->EndFigure(D2D1_FIGURE_END_CLOSED);
                        sk->Close(); sk->Release();
                    }
                    rt->DrawGeometry(p, brush, sw, dashedStyle);
                    p->Release();
                }
                break;
            }
            case IconKind::VecTextExtractor: {
                float b = s * 0.80f, c = s * 0.32f;
                rt->DrawLine(D2D1::Point2F(cx - b, cy - b), D2D1::Point2F(cx - b + c, cy - b), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - b, cy - b), D2D1::Point2F(cx - b, cy - b + c), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + b, cy + b), D2D1::Point2F(cx + b - c, cy + b), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + b, cy + b), D2D1::Point2F(cx + b, cy + b - c), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.42f, cy - s * 0.24f), D2D1::Point2F(cx + s * 0.42f, cy - s * 0.24f), brush, sw * 0.9f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.42f, cy + s * 0.24f), D2D1::Point2F(cx + s * 0.22f, cy + s * 0.24f), brush, sw * 0.9f, solidStyle);
                break;
            }
            case IconKind::VecEyedropper:
                rt->DrawLine(D2D1::Point2F(cx - s * 0.68f, cy + s * 0.68f), D2D1::Point2F(cx + s * 0.32f, cy - s * 0.32f), brush, sw * 1.15f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.05f, cy - s * 0.45f), D2D1::Point2F(cx + s * 0.45f, cy - s * 0.05f), brush, sw, solidStyle);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + s * 0.50f, cy - s * 0.50f), 2.8f * dpiScale, 2.8f * dpiScale), brush);
                break;
            case IconKind::VecCamera: {
                D2D1_RECT_F body = D2D1::RectF(cx - s * 0.85f, cy - s * 0.45f, cx + s * 0.85f, cy + s * 0.68f);
                rt->DrawRoundedRectangle(D2D1::RoundedRect(body, 2.5f * dpiScale, 2.5f * dpiScale), brush, sw);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.38f, cy - s * 0.45f), D2D1::Point2F(cx - s * 0.22f, cy - s * 0.72f), brush, sw * 0.9f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.22f, cy - s * 0.72f), D2D1::Point2F(cx + s * 0.22f, cy - s * 0.72f), brush, sw * 0.9f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.22f, cy - s * 0.72f), D2D1::Point2F(cx + s * 0.38f, cy - s * 0.45f), brush, sw * 0.9f, solidStyle);
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy + s * 0.12f), s * 0.32f, s * 0.32f), brush, sw * 0.95f);
                break;
            }
            case IconKind::VecRecorder:
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), s * 0.76f, s * 0.76f), brush, sw);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), s * 0.36f, s * 0.36f), brush);
                break;
            case IconKind::VecCheck:
                rt->DrawLine(D2D1::Point2F(cx - s * 0.62f, cy + s * 0.05f), D2D1::Point2F(cx - s * 0.15f, cy + s * 0.55f), brush, sw * 1.2f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.15f, cy + s * 0.55f), D2D1::Point2F(cx + s * 0.68f, cy - s * 0.50f), brush, sw * 1.2f, solidStyle);
                break;
            case IconKind::VecCancel:
                rt->DrawLine(D2D1::Point2F(cx - s * 0.52f, cy - s * 0.52f), D2D1::Point2F(cx + s * 0.52f, cy + s * 0.52f), brush, sw * 1.1f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.52f, cy - s * 0.52f), D2D1::Point2F(cx - s * 0.52f, cy + s * 0.52f), brush, sw * 1.1f, solidStyle);
                break;
            case IconKind::VecSliders: {
                float y1 = cy - s * 0.42f, y2 = cy + s * 0.42f;
                rt->DrawLine(D2D1::Point2F(cx - s * 0.78f, y1), D2D1::Point2F(cx + s * 0.78f, y1), brush, sw * 0.9f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.78f, y2), D2D1::Point2F(cx + s * 0.78f, y2), brush, sw * 0.9f, solidStyle);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - s * 0.25f, y1), 2.4f * dpiScale, 2.4f * dpiScale), brush);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + s * 0.28f, y2), 2.4f * dpiScale, 2.4f * dpiScale), brush);
                break;
            }
            case IconKind::VecHideOutline: {
                D2D1_RECT_F b = D2D1::RectF(cx - s * 0.66f, cy - s * 0.66f, cx + s * 0.66f, cy + s * 0.66f);
                D2D1_COLOR_F orig = brush->GetColor(), t = orig; t.a *= 0.42f;
                brush->SetColor(t); rt->FillRoundedRectangle(D2D1::RoundedRect(b, 2.5f * dpiScale, 2.5f * dpiScale), brush);
                brush->SetColor(orig);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.72f, cy + s * 0.72f), D2D1::Point2F(cx + s * 0.72f, cy - s * 0.72f), brush, sw * 0.95f, solidStyle);
                break;
            }
            case IconKind::VecAutoErase:
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), s * 0.72f, s * 0.72f), brush, sw, dashedStyle);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 2.4f * dpiScale, 2.4f * dpiScale), brush);
                break;
            case IconKind::VecMoreDots:
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx - s * 0.55f, cy), 1.7f * dpiScale, 1.7f * dpiScale), brush);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), 1.7f * dpiScale, 1.7f * dpiScale), brush);
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx + s * 0.55f, cy), 1.7f * dpiScale, 1.7f * dpiScale), brush);
                break;
            case IconKind::VecRecStart:
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), s * 0.62f, s * 0.62f), brush);
                break;
            case IconKind::VecRecPause:
                rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - s * 0.52f, cy - s * 0.62f, cx - s * 0.14f, cy + s * 0.62f), 1.5f * dpiScale, 1.5f * dpiScale), brush);
                rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx + s * 0.14f, cy - s * 0.62f, cx + s * 0.52f, cy + s * 0.62f), 1.5f * dpiScale, 1.5f * dpiScale), brush);
                break;
            case IconKind::VecRecStop:
                rt->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - s * 0.56f, cy - s * 0.56f, cx + s * 0.56f, cy + s * 0.56f), 2.0f * dpiScale, 2.0f * dpiScale), brush);
                break;
            case IconKind::VecMic:
            case IconKind::VecMicOff: {
                // Crisp modern studio mic: capsule + U-cradle arc + stem + base
                rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - s * 0.28f, cy - s * 0.76f, cx + s * 0.28f, cy + s * 0.06f), s * 0.28f, s * 0.28f), brush, sw);
                ID2D1PathGeometry* arcG = nullptr;
                if (SUCCEEDED(factory->CreatePathGeometry(&arcG))) {
                    ID2D1GeometrySink* sk = nullptr;
                    if (SUCCEEDED(arcG->Open(&sk))) {
                        sk->BeginFigure(D2D1::Point2F(cx - s * 0.56f, cy - s * 0.12f), D2D1_FIGURE_BEGIN_HOLLOW);
                        sk->AddArc(D2D1::ArcSegment(D2D1::Point2F(cx + s * 0.56f, cy - s * 0.12f), D2D1::SizeF(s * 0.56f, s * 0.56f), 0.0f, D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
                        sk->EndFigure(D2D1_FIGURE_END_OPEN); sk->Close(); sk->Release();
                    }
                    rt->DrawGeometry(arcG, brush, sw, solidStyle);
                    arcG->Release();
                }
                rt->DrawLine(D2D1::Point2F(cx, cy + s * 0.44f), D2D1::Point2F(cx, cy + s * 0.78f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.34f, cy + s * 0.78f), D2D1::Point2F(cx + s * 0.34f, cy + s * 0.78f), brush, sw, solidStyle);
                if (kind == IconKind::VecMicOff)
                    rt->DrawLine(D2D1::Point2F(cx - s * 0.76f, cy + s * 0.76f), D2D1::Point2F(cx + s * 0.76f, cy - s * 0.76f), brush, sw * 1.15f, solidStyle);
                break;
            }
            case IconKind::VecSpeaker:
            case IconKind::VecSpeakerOff:
                rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - s * 0.75f, cy - s * 0.30f, cx - s * 0.28f, cy + s * 0.30f), 1.2f * dpiScale, 1.2f * dpiScale), brush, sw);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.28f, cy - s * 0.30f), D2D1::Point2F(cx + s * 0.20f, cy - s * 0.65f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.20f, cy - s * 0.65f), D2D1::Point2F(cx + s * 0.20f, cy + s * 0.65f), brush, sw, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.20f, cy + s * 0.65f), D2D1::Point2F(cx - s * 0.28f, cy + s * 0.30f), brush, sw, solidStyle);
                if (kind == IconKind::VecSpeaker) {
                    rt->DrawLine(D2D1::Point2F(cx + s * 0.50f, cy - s * 0.30f), D2D1::Point2F(cx + s * 0.50f, cy + s * 0.30f), brush, sw, solidStyle);
                } else {
                    rt->DrawLine(D2D1::Point2F(cx - s * 0.75f, cy + s * 0.75f), D2D1::Point2F(cx + s * 0.75f, cy - s * 0.75f), brush, sw * 1.1f, solidStyle);
                }
                break;
            case IconKind::VecLockPersist:
                rt->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(cx - s * 0.60f, cy - s * 0.10f, cx + s * 0.60f, cy + s * 0.72f), 2 * dpiScale, 2 * dpiScale), brush, sw);
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy - s * 0.35f), s * 0.35f, s * 0.35f), brush, sw * 0.9f);
                break;
            case IconKind::VecGithub: {
                // Clean code/repo brackets < / > inside subtle circle for GitHub
                rt->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), s * 0.88f, s * 0.88f), brush, sw * 0.85f);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.18f, cy - s * 0.34f), D2D1::Point2F(cx - s * 0.48f, cy), brush, sw * 0.9f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx - s * 0.48f, cy), D2D1::Point2F(cx - s * 0.18f, cy + s * 0.34f), brush, sw * 0.9f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.18f, cy - s * 0.34f), D2D1::Point2F(cx + s * 0.48f, cy), brush, sw * 0.9f, solidStyle);
                rt->DrawLine(D2D1::Point2F(cx + s * 0.48f, cy), D2D1::Point2F(cx + s * 0.18f, cy + s * 0.34f), brush, sw * 0.9f, solidStyle);
                break;
            }
            case IconKind::VecHeart: {
                ID2D1PathGeometry* hp = nullptr;
                if (SUCCEEDED(factory->CreatePathGeometry(&hp))) {
                    ID2D1GeometrySink* sk = nullptr;
                    if (SUCCEEDED(hp->Open(&sk))) {
                        sk->BeginFigure(D2D1::Point2F(cx, cy + s * 0.68f), D2D1_FIGURE_BEGIN_HOLLOW);
                        sk->AddBezier(D2D1::BezierSegment(D2D1::Point2F(cx - s * 0.92f, cy + s * 0.12f), D2D1::Point2F(cx - s * 0.86f, cy - s * 0.72f), D2D1::Point2F(cx, cy - s * 0.24f)));
                        sk->AddBezier(D2D1::BezierSegment(D2D1::Point2F(cx + s * 0.86f, cy - s * 0.72f), D2D1::Point2F(cx + s * 0.92f, cy + s * 0.12f), D2D1::Point2F(cx, cy + s * 0.68f)));
                        sk->EndFigure(D2D1_FIGURE_END_CLOSED);
                        sk->Close(); sk->Release();
                    }
                    rt->DrawGeometry(hp, brush, sw, solidStyle);
                    hp->Release();
                }
                break;
            }
            default: break;
        }
    }
};

// ============================================================================
// In-Crop Windows OCR Background Helper
// ============================================================================

struct OcrWordBox {
    D2D1_RECT_F rect{};
    std::wstring text;
    bool selected = false;
    bool sensitive = false;
};

struct OcrDonePayload {
    std::wstring fullText;
    std::vector<OcrWordBox> words;
    bool autoBlurOnComplete = false;
    uint64_t sessionGen = 0;              // N04/N31: Recording-session generation token to reject stale OCR results
    uint64_t ocrSessionGen = 0;           // FreezeCapture OCR generation token to reject stale cross-session/mode OCR results
    std::vector<uint32_t> capturedBgBits; // F22: Returned from background privacy capture
    int capturedBgW = 0;
    int capturedBgH = 0;
    bool skippedUnchanged = false;
};

struct OcrTaskParams {
    std::vector<uint32_t> bgraPixels;
    bool needsAlphaFixup = false;         // F22: Offload |= 0xFF000000u loop off UI thread
    bool captureScreenInWorker = false;   // F22: Offload live privacy BitBlt off UI thread
    int screenCapX = 0;
    int screenCapY = 0;
    int cropW = 0;
    int cropH = 0;
    std::wstring pngPath;
    bool autoCopy = true;
    bool removeLineBreaks = false;
    float originX = 0.0f;
    float originY = 0.0f;
    bool autoBlurOnComplete = false;
    uint64_t sessionGen = 0;              // N04/N31: Session generation tag
    uint64_t ocrSessionGen = 0;           // FreezeCapture OCR generation tag
    int ocrOutputMode = 0;                // 0=Clean, 1=Code, 2=Table, 3=Raw
    int ocrJunkFilter = 1;                // 0=Off, 1=Balanced, 2=Strict
    std::wstring ocrLanguage;             // empty = OS profile default
    bool mixedThemeDualPass = true;
};

// F13 + F14 + N17 + N18: Per-process private OCR temp directory with verified owner-only DACL & reparse-point check
static std::wstring GetIsolatedOcrTempDir(bool createIfMissing = true) {
    wchar_t baseTmp[MAX_PATH]{};
    DWORD n = GetTempPathW(ARRAYSIZE(baseTmp), baseTmp);
    if (n == 0 || n >= ARRAYSIZE(baseTmp)) return L"";
    std::wstring rootDir = std::wstring(baseTmp) + L"WhEnhancedSnipping_Ocr";
    std::wstring pidDir = rootDir + L"\\pid_" + std::to_wstring(GetCurrentProcessId());
    if (!createIfMissing) return pidDir;
    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    PSECURITY_DESCRIPTOR psd = nullptr;
    using ConvertSddlFn = BOOL(WINAPI*)(LPCWSTR, DWORD, PSECURITY_DESCRIPTOR*, PULONG);
    static ConvertSddlFn pConvertSddl = []() -> ConvertSddlFn {
        HMODULE adv = GetModuleHandleW(L"advapi32.dll");
        if (!adv) adv = LoadLibraryW(L"advapi32.dll");
        return adv ? reinterpret_cast<ConvertSddlFn>(GetProcAddress(adv, "ConvertStringSecurityDescriptorToSecurityDescriptorW")) : nullptr;
    }();
    // N18: Fail closed if owner-only DACL cannot be constructed
    if (!pConvertSddl || !pConvertSddl(L"D:P(A;;GA;;;OW)", 1 /*SDDL_REVISION_1*/, &psd, nullptr) || !psd) {
        if (psd) LocalFree(psd);
        return L"";
    }
    sa.lpSecurityDescriptor = psd;
    auto ensureSecureDir = [&](const std::wstring& path) -> bool {
        if (!CreateDirectoryW(path.c_str(), &sa)) {
            if (GetLastError() != ERROR_ALREADY_EXISTS) return false;
        }
        DWORD attrs = GetFileAttributesW(path.c_str());
        if (attrs == INVALID_FILE_ATTRIBUTES) return false;
        if ((attrs & FILE_ATTRIBUTE_DIRECTORY) == 0) return false;
        if ((attrs & FILE_ATTRIBUTE_REPARSE_POINT) != 0) return false; // Reject symlink/junction redirection
        return true;
    };
    bool ok = ensureSecureDir(rootDir) && ensureSecureDir(pidDir);
    LocalFree(psd);
    return ok ? pidDir : L"";
}

static std::wstring MakeUniqueTempToken() {
    GUID g{};
    if (SUCCEEDED(CoCreateGuid(&g))) {
        wchar_t buf[64]{};
        swprintf_s(buf, L"%08lX%04X%04X%02X%02X%02X%02X%02X%02X%02X%02X",
                   g.Data1, g.Data2, g.Data3,
                   g.Data4[0], g.Data4[1], g.Data4[2], g.Data4[3],
                   g.Data4[4], g.Data4[5], g.Data4[6], g.Data4[7]);
        return buf;
    }
    return std::to_wstring(GetCurrentProcessId()) + L"_" + std::to_wstring(GetTickCount64());
}

static void SweepOcrTempDir() {
    std::wstring dir = GetIsolatedOcrTempDir(false);
    if (dir.empty()) return;
    WIN32_FIND_DATAW fd{};
    HANDLE hf = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (hf == INVALID_HANDLE_VALUE) return;
    do {
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        DeleteFileW((dir + L"\\" + fd.cFileName).c_str());
    } while (FindNextFileW(hf, &fd));
    FindClose(hf);
    RemoveDirectoryW(dir.c_str());
}

// SSOT OCR PNG encoder (used only by shell fallback if native WinRT OCR is unavailable).
static bool SaveRawCropPngForOcrFree(const uint32_t* srcBgra, int srcStridePx, int cropX, int cropY, int cropW, int cropH, const std::wstring& outPng) {
    size_t byteLen = 0; uint32_t strideBytes = 0;
    if (!srcBgra || outPng.empty() || !CheckedImageBytes(cropW, cropH, 4, byteLen, &strideBytes)) return false;
    std::vector<uint32_t> tight(static_cast<size_t>(cropW) * static_cast<size_t>(cropH));
    for (int y = 0; y < cropH; ++y) {
        const uint32_t* row = srcBgra + static_cast<size_t>(cropY + y) * static_cast<size_t>(srcStridePx) + cropX;
        uint32_t* dst = tight.data() + static_cast<size_t>(y) * static_cast<size_t>(cropW);
        for (int x = 0; x < cropW; ++x) dst[x] = row[x] | 0xFF000000u;
    }
    bool saved = false;
    IWICImagingFactory* wic = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))) && wic) {
        IWICBitmap* bmp = nullptr;
        if (SUCCEEDED(wic->CreateBitmapFromMemory(static_cast<UINT>(cropW), static_cast<UINT>(cropH), GUID_WICPixelFormat32bppBGRA,
                strideBytes, static_cast<UINT>(byteLen), reinterpret_cast<BYTE*>(tight.data()), &bmp)) && bmp) {
            IWICStream* stream = nullptr; IWICBitmapEncoder* enc = nullptr; IWICBitmapFrameEncode* fr = nullptr;
            if (SUCCEEDED(wic->CreateStream(&stream)) && SUCCEEDED(stream->InitializeFromFilename(outPng.c_str(), GENERIC_WRITE)) &&
                SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc)) && SUCCEEDED(enc->Initialize(stream, WICBitmapEncoderNoCache)) &&
                SUCCEEDED(enc->CreateNewFrame(&fr, nullptr)) && SUCCEEDED(fr->Initialize(nullptr)) &&
                SUCCEEDED(fr->WriteSource(bmp, nullptr)) && SUCCEEDED(fr->Commit()) && SUCCEEDED(enc->Commit())) {
                saved = true;
            }
            SafeRelease(&fr); SafeRelease(&enc); SafeRelease(&stream);
            bmp->Release();
        }
        wic->Release();
    }
    return saved;
}

bool IsSensitiveOcrToken(const std::wstring& raw) {
    if (raw.size() < 5) return false;
    // Strip leading/trailing brackets, quotes & punctuation (including <user@gmail.com>)
    size_t a = 0, b = raw.size();
    while (a < b && (raw[a] == L'(' || raw[a] == L'[' || raw[a] == L'<' || raw[a] == L'"' || raw[a] == L'\'' || raw[a] == L',' || raw[a] == L';')) ++a;
    while (b > a && (raw[b - 1] == L')' || raw[b - 1] == L']' || raw[b - 1] == L'>' || raw[b - 1] == L'"' || raw[b - 1] == L'\'' || raw[b - 1] == L',' || raw[b - 1] == L'.' || raw[b - 1] == L';' || raw[b - 1] == L':')) --b;
    if (b <= a) return false;
    std::wstring s = raw.substr(a, b - a);
    if (s.size() < 5) return false;

    std::wstring low;
    low.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        wchar_t ch = s[i];
        if (ch >= L'A' && ch <= L'Z') ch = static_cast<wchar_t>(ch - L'A' + L'a');
        if (ch == L'\u00A9' || ch == L'\u00AE') { low.push_back(L'@'); continue; } // OCR misreads '@' as © or ®
        if (ch == L'(' && i + 2 < s.size() && (s[i + 1] == L'a' || s[i + 1] == L'A') && s[i + 2] == L')') {
            low.push_back(L'@'); i += 2; continue;
        }
        low.push_back(ch);
    }
    if (low.size() > 7 && low.compare(0, 7, L"mailto:") == 0) low = low.substr(7);

    // 1. Email address (local@domain.tld, OCR-mangled ',', or known email domains)
    size_t at = low.find(L'@');
    if (at != std::wstring::npos && at + 3 < low.size()) {
        size_t dot = low.find(L'.', at + 1);
        if (dot == std::wstring::npos) dot = low.find(L',', at + 1);
        if (dot != std::wstring::npos && dot > at + 1 && dot + 1 < low.size()) return true;
        // Also catch "@gmail" / "@outlook" / "@yahoo" even if OCR truncated ".com"
        const wchar_t* atProvs[] = { L"@gmail", L"@outlook", L"@hotmail", L"@yahoo", L"@icloud", L"@proton", L"@live", L"@zoho", L"@yandex" };
        for (const wchar_t* ap : atProvs) if (low.find(ap) != std::wstring::npos) return true;
    }
    const wchar_t* emailDomains[] = {
        L"gmail.com", L"googlemail.com", L"outlook.com", L"hotmail.com", L"yahoo.com",
        L"icloud.com", L"proton.me", L"protonmail.com", L"live.com", L"msn.com",
        L"zoho.com", L"rediffmail.com", L"yandex.com"
    };
    for (const wchar_t* dom : emailDomains) {
        if (low.find(dom) != std::wstring::npos) return true;
    }
    // 2. Known secret / API token prefixes & PEM / URL credential patterns (F12)
    if (low.find(L"://") != std::wstring::npos && low.find(L'@') != std::wstring::npos) {
        size_t schemeEnd = low.find(L"://") + 3;
        size_t atPos = low.find(L'@', schemeEnd);
        size_t slashPos = low.find(L'/', schemeEnd);
        if (atPos != std::wstring::npos && (slashPos == std::wstring::npos || atPos < slashPos)) return true;
    }
    if (s.find(L"-----BEGIN") != std::wstring::npos || low.find(L"private_key") != std::wstring::npos) return true;
    const wchar_t* prefixes[] = {
        L"sk-", L"sk_live_", L"sk_test_", L"rk_live_", L"pk_", L"pk_live_", L"pk_test_",
        L"ghp_", L"gho_", L"ghu_", L"ghs_", L"ghr_", L"github_pat_",
        L"AIza", L"ya29.", L"xoxb-", L"xoxp-", L"xoxa-", L"xoxr-",
        L"eyJ", L"AKIA", L"ASIA", L"AIDA", L"sq0atp-", L"SG.", L"hf_"
    };
    for (const wchar_t* pf : prefixes) {
        size_t plen = wcslen(pf);
        if (s.size() >= plen + 6 && wcsncmp(s.c_str(), pf, plen) == 0) return true;
    }
    // 2b. JWT (3 base64url segments separated by dots, starting with eyJ)
    if (s.size() >= 24 && wcsncmp(s.c_str(), L"eyJ", 3) == 0) {
        size_t d1 = s.find(L'.');
        if (d1 != std::wstring::npos && s.find(L'.', d1 + 1) != std::wstring::npos) return true;
    }
    // 3. IPv4 address (e.g. 192.168.1.1) or IPv6 literal (>= 3 colons, hex + colons)
    {
        int dots = 0, segVal = 0, segDigits = 0;
        bool okIp = true;
        for (wchar_t ch : s) {
            if (ch >= L'0' && ch <= L'9') {
                segVal = segVal * 10 + (ch - L'0');
                if (++segDigits > 3 || segVal > 255) { okIp = false; break; }
            } else if (ch == L'.') {
                if (segDigits == 0) { okIp = false; break; }
                ++dots; segVal = 0; segDigits = 0;
            } else { okIp = false; break; }
        }
        if (okIp && dots == 3 && segDigits > 0) return true;
    }
    {
        int colons = 0, hexChars = 0;
        bool okV6 = true;
        for (wchar_t ch : s) {
            if (ch == L':') ++colons;
            else if ((ch >= L'0' && ch <= L'9') || (ch >= L'a' && ch <= L'f') || (ch >= L'A' && ch <= L'F')) ++hexChars;
            else { okV6 = false; break; }
        }
        if (okV6 && colons >= 3 && hexChars >= 4) return true;
    }
    // 3b. US SSN (XXX-XX-XXXX)
    if (s.size() == 11 && s[3] == L'-' && s[6] == L'-') {
        bool allD = true;
        for (size_t i = 0; i < 11; ++i) {
            if (i == 3 || i == 6) continue;
            if (s[i] < L'0' || s[i] > L'9') { allD = false; break; }
        }
        if (allD) return true;
    }
    // 4. Phone number / credit-card (Luhn-checked 13..19 digits) / long digit runs (>= 9 digits)
    int digits = 0, letters = 0, other = 0;
    std::string onlyDigits;
    for (wchar_t ch : s) {
        if (ch >= L'0' && ch <= L'9') { ++digits; onlyDigits.push_back(static_cast<char>('0' + (ch - L'0'))); }
        else if ((ch >= L'A' && ch <= L'Z') || (ch >= L'a' && ch <= L'z')) { ++letters; }
        else if (ch != L'-' && ch != L'+' && ch != L'(' && ch != L')' && ch != L'_' && ch != L'.' && ch != L'/') ++other;
    }
    if (onlyDigits.size() >= 13 && onlyDigits.size() <= 19 && letters == 0 && other == 0) {
        int sum = 0; bool dbl = false;
        for (int i = static_cast<int>(onlyDigits.size()) - 1; i >= 0; --i) {
            int d = onlyDigits[i] - '0';
            if (dbl) { d *= 2; if (d > 9) d -= 9; }
            sum += d; dbl = !dbl;
        }
        if ((sum % 10) == 0) return true;
    }
    if (digits >= 9 && letters == 0 && other == 0) return true;
    // 5. High-entropy secret/token (>= 20 chars with mixed classes or >= 32 hex chars)
    if (s.size() >= 20 && digits >= 4 && letters >= 6 && other <= 1) return true;
    if (s.size() >= 32 && digits >= 4 && letters >= 4) {
        bool allHex = true;
        for (wchar_t ch : s) {
            if (!((ch >= L'0' && ch <= L'9') || (ch >= L'a' && ch <= L'f') || (ch >= L'A' && ch <= L'F') || ch == L'-')) { allHex = false; break; }
        }
        if (allHex) return true;
    }
    return false;
}


// Native C++ WinRT ABI OCR (combase.dll dynamic load, zero disk I/O, zero PowerShell).
namespace NativeWinRtOcr {
struct WinRtRect { float X, Y, Width, Height; };
using HSTRING_RAW = void*;

struct IInspectableAbi : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetIids(ULONG*, GUID**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetRuntimeClassName(HSTRING_RAW*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetTrustLevel(INT32*) = 0;
};
struct IClosableAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
};
struct IBufferByteAccessAbi : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Buffer(BYTE** value) = 0;
};
struct IBufferAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE get_Capacity(UINT32* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Length(UINT32* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Length(UINT32 value) = 0;
};
struct IBufferFactoryAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE Create(UINT32 capacity, IBufferAbi** value) = 0;
};
struct ISoftwareBitmapStaticsAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE Copy(IUnknown*, IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Convert(IUnknown*, INT32, IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ConvertWithAlpha(IUnknown*, INT32, INT32, IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateCopyFromBuffer(IBufferAbi*, INT32, INT32, INT32, IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE CreateCopyWithAlphaFromBuffer(IBufferAbi*, INT32, INT32, INT32, INT32, IUnknown**) = 0;
};
struct IAsyncInfoAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE get_Id(UINT32*) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Status(INT32* status) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ErrorCode(HRESULT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Cancel() = 0;
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
};
// F01 Verified against Windows SDK windows.foundation.collections.h:
// Every WinRT interface inherits directly from IInspectable (vtable slots 0..5), NOT IAsyncInfo.
// IAsyncInfo is obtained via QueryInterface(IID_IAsyncInfo); IAsyncOperation<T> slots are 6, 7, 8.
struct IAsyncOperationAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE put_Completed(IUnknown*) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults(IUnknown** results) = 0;
};
struct IVectorViewAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE GetAt(UINT32 index, IUnknown** item) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Size(UINT32* size) = 0;
};
struct IOcrWordAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE get_BoundingRect(WinRtRect* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Text(HSTRING_RAW* value) = 0;
};
struct IOcrLineAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE get_Words(IVectorViewAbi** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Text(HSTRING_RAW* value) = 0;
};
struct IOcrResultAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE get_Lines(IVectorViewAbi** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_TextAngle(IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Text(HSTRING_RAW* value) = 0;
};
struct IOcrEngineAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE RecognizeAsync(IUnknown* bitmap, IAsyncOperationAbi** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_RecognizerLanguage(IUnknown**) = 0;
};
struct IOcrEngineStaticsAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE get_MaxImageDimension(UINT32* value) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_AvailableRecognizerLanguages(IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE IsLanguageSupported(IUnknown*, BOOLEAN*) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryCreateFromLanguage(IUnknown*, IOcrEngineAbi**) = 0;
    virtual HRESULT STDMETHODCALLTYPE TryCreateFromUserProfileLanguages(IOcrEngineAbi** result) = 0;
};

struct ILanguageFactoryAbi : IInspectableAbi {
    virtual HRESULT STDMETHODCALLTYPE CreateLanguage(HSTRING_RAW languageTag, IUnknown** result) = 0;
};

struct OcrOptions {
    int outputMode = 0;          // 0=Clean, 1=Code, 2=Table, 3=Raw
    int junkFilter = 1;          // 0=Off, 1=Balanced, 2=Strict
    std::wstring languageTag;    // empty = Windows profile default
    bool mixedThemeDualPass = true;
    bool removeLineBreaks = false;
    bool privacyScan = false;    // true during live privacy-blur scans (skip prose rewrites)
};

// WIC HighQualityCubic (official Microsoft Learn WICBitmapInterpolationModeHighQualityCubic) scaler with bilinear fallback
static bool ScaleBgraHighQuality(const uint32_t* src, int srcW, int srcH, int dstW, int dstH, std::vector<uint32_t>& out) {
    if (!src || srcW <= 0 || srcH <= 0 || dstW <= 0 || dstH <= 0) return false;
    out.resize(static_cast<size_t>(dstW) * static_cast<size_t>(dstH));
    if (srcW == dstW && srcH == dstH) {
        memcpy(out.data(), src, out.size() * sizeof(uint32_t));
        return true;
    }
    bool wicOk = false;
    IWICImagingFactory* wic = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))) && wic) {
        IWICBitmap* wicBmp = nullptr;
        if (SUCCEEDED(wic->CreateBitmapFromMemory(
                static_cast<UINT>(srcW), static_cast<UINT>(srcH),
                GUID_WICPixelFormat32bppBGRA, static_cast<UINT>(srcW * 4),
                static_cast<UINT>(srcW * srcH * 4),
                reinterpret_cast<BYTE*>(const_cast<uint32_t*>(src)), &wicBmp)) && wicBmp) {
            IWICBitmapScaler* scaler = nullptr;
            if (SUCCEEDED(wic->CreateBitmapScaler(&scaler)) && scaler) {
                // MinGW-w64 wincodec.h stops at Fant (0x3); official WinSDK WICBitmapInterpolationModeHighQualityCubic is 0x4
                constexpr WICBitmapInterpolationMode kWicHighQualityCubic = static_cast<WICBitmapInterpolationMode>(0x4);
                HRESULT hrScale = scaler->Initialize(wicBmp, static_cast<UINT>(dstW), static_cast<UINT>(dstH), kWicHighQualityCubic);
                if (FAILED(hrScale)) hrScale = scaler->Initialize(wicBmp, static_cast<UINT>(dstW), static_cast<UINT>(dstH), WICBitmapInterpolationModeFant);
                if (FAILED(hrScale)) hrScale = scaler->Initialize(wicBmp, static_cast<UINT>(dstW), static_cast<UINT>(dstH), WICBitmapInterpolationModeCubic);
                if (SUCCEEDED(hrScale)) {
                    WICRect rc{ 0, 0, dstW, dstH };
                    if (SUCCEEDED(scaler->CopyPixels(&rc, static_cast<UINT>(dstW * 4),
                            static_cast<UINT>(dstW * dstH * 4), reinterpret_cast<BYTE*>(out.data())))) {
                        wicOk = true;
                    }
                }
                scaler->Release();
            }
            wicBmp->Release();
        }
        wic->Release();
    }
    if (!wicOk) {
        // Bilinear fallback (never nearest-neighbor)
        float sxRatio = static_cast<float>(srcW) / static_cast<float>(dstW);
        float syRatio = static_cast<float>(srcH) / static_cast<float>(dstH);
        for (int y = 0; y < dstH; ++y) {
            float fy = (static_cast<float>(y) + 0.5f) * syRatio - 0.5f;
            int y0 = std::clamp(static_cast<int>(std::floor(fy)), 0, srcH - 1);
            int y1 = std::min(srcH - 1, y0 + 1);
            float wy = std::clamp(fy - static_cast<float>(y0), 0.0f, 1.0f);
            const uint32_t* r0 = src + static_cast<size_t>(y0) * srcW;
            const uint32_t* r1 = src + static_cast<size_t>(y1) * srcW;
            uint32_t* dstRow = out.data() + static_cast<size_t>(y) * dstW;
            for (int x = 0; x < dstW; ++x) {
                float fx = (static_cast<float>(x) + 0.5f) * sxRatio - 0.5f;
                int x0 = std::clamp(static_cast<int>(std::floor(fx)), 0, srcW - 1);
                int x1 = std::min(srcW - 1, x0 + 1);
                float wx = std::clamp(fx - static_cast<float>(x0), 0.0f, 1.0f);
                uint32_t c00 = r0[x0], c10 = r0[x1], c01 = r1[x0], c11 = r1[x1];
                auto lerpCh = [&](int sh) -> uint32_t {
                    float v00 = static_cast<float>((c00 >> sh) & 0xFFu);
                    float v10 = static_cast<float>((c10 >> sh) & 0xFFu);
                    float v01 = static_cast<float>((c01 >> sh) & 0xFFu);
                    float v11 = static_cast<float>((c11 >> sh) & 0xFFu);
                    float top = v00 + (v10 - v00) * wx;
                    float bot = v01 + (v11 - v01) * wx;
                    int iv = static_cast<int>(std::lround(top + (bot - top) * wy));
                    return static_cast<uint32_t>(std::clamp(iv, 0, 255)) << sh;
                };
                dstRow[x] = 0xFF000000u | lerpCh(16) | lerpCh(8) | lerpCh(0);
            }
        }
    }
    return true;
}

struct LumaStats {
    bool preferInvert = false;
    bool isMixedTheme = false;
    uint8_t lowPct = 0;
    uint8_t highPct = 255;
    int bgR = 255, bgG = 255, bgB = 255;
};

static LumaStats AnalyzeCropLuma(const uint32_t* px, int w, int h) {
    LumaStats st{};
    if (!px || w <= 0 || h <= 0) return st;
    uint32_t hist[256]{};
    uint32_t total = 0, darkCnt = 0, lightCnt = 0;
    int step = std::max(1, static_cast<int>(std::sqrt(static_cast<double>(w) * h / 16384.0)));
    for (int y = 0; y < h; y += step) {
        const uint32_t* row = px + static_cast<size_t>(y) * w;
        for (int x = 0; x < w; x += step) {
            uint32_t c = row[x];
            uint32_t b = c & 0xFFu, g = (c >> 8) & 0xFFu, r = (c >> 16) & 0xFFu;
            uint32_t luma = (r * 77u + g * 150u + b * 29u) >> 8;
            ++hist[luma];
            ++total;
            if (luma < 85u) ++darkCnt;
            else if (luma > 170u) ++lightCnt;
        }
    }
    if (total == 0) return st;
    uint32_t p01Target = std::max<uint32_t>(1, total / 100);
    uint32_t p50Target = total / 2;
    uint32_t p99Target = total - p01Target;
    uint32_t acc = 0;
    uint8_t median = 128;
    bool gotLow = false, gotMed = false;
    for (int i = 0; i < 256; ++i) {
        acc += hist[i];
        if (!gotLow && acc >= p01Target) { st.lowPct = static_cast<uint8_t>(i); gotLow = true; }
        if (!gotMed && acc >= p50Target) { median = static_cast<uint8_t>(i); gotMed = true; }
        if (acc >= p99Target) { st.highPct = static_cast<uint8_t>(i); break; }
    }
    if (st.highPct <= st.lowPct + 12) { st.lowPct = 0; st.highPct = 255; }
    st.preferInvert = (median < 112);
    float darkFrac = static_cast<float>(darkCnt) / static_cast<float>(total);
    float lightFrac = static_cast<float>(lightCnt) / static_cast<float>(total);
    st.isMixedTheme = (darkFrac >= 0.18f && lightFrac >= 0.18f);

    // Estimate dominant background RGB from perimeter pixels (for color-contrast preservation on syntax-highlighted / colored text)
    uint64_t sumR = 0, sumG = 0, sumB = 0, bCnt = 0;
    int bStepX = std::max(1, w / 32), bStepY = std::max(1, h / 32);
    auto accumBg = [&](uint32_t c) {
        sumB += (c & 0xFFu); sumG += ((c >> 8) & 0xFFu); sumR += ((c >> 16) & 0xFFu); ++bCnt;
    };
    for (int x = 0; x < w; x += bStepX) { accumBg(px[x]); accumBg(px[static_cast<size_t>(h - 1) * w + x]); }
    for (int y = 0; y < h; y += bStepY) { accumBg(px[static_cast<size_t>(y) * w]); accumBg(px[static_cast<size_t>(y) * w + (w - 1)]); }
    if (bCnt > 0) {
        st.bgR = static_cast<int>(sumR / bCnt);
        st.bgG = static_cast<int>(sumG / bCnt);
        st.bgB = static_cast<int>(sumB / bCnt);
    }
    return st;
}

static void BuildPreprocessedOcrBuffer(const std::vector<uint32_t>& scaled, int sw, int sh,
                                       int padPx, bool invertLuma, const LumaStats& lumaSt,
                                       std::vector<uint32_t>& outBuf) {
    int outW = sw + padPx * 2;
    int outH = sh + padPx * 2;
    outBuf.assign(static_cast<size_t>(outW) * static_cast<size_t>(outH), 0xFFFFFFFFu);
    float invSpan = 255.0f / static_cast<float>(std::max<int>(16, static_cast<int>(lumaSt.highPct) - static_cast<int>(lumaSt.lowPct)));
    const bool useColorDist = !lumaSt.isMixedTheme;

    // Convert to contrast-stretched grayscale with chromatic-distance boost so red/blue/cyan syntax text stays crisp dark-on-white
    std::vector<uint8_t> gray(static_cast<size_t>(sw) * static_cast<size_t>(sh));
    for (size_t i = 0; i < gray.size(); ++i) {
        uint32_t c = scaled[i];
        int b = static_cast<int>(c & 0xFFu), g = static_cast<int>((c >> 8) & 0xFFu), r = static_cast<int>((c >> 16) & 0xFFu);
        int luma = (r * 77 + g * 150 + b * 29) >> 8;
        int stretched = std::clamp(static_cast<int>(std::lround((luma - static_cast<int>(lumaSt.lowPct)) * invSpan)), 0, 255);
        if (invertLuma) stretched = 255 - stretched;
        if (useColorDist) {
            int maxCh = std::max(r, std::max(g, b));
            int minCh = std::min(r, std::min(g, b));
            if ((maxCh - minCh) >= 42) {
                int dr = r - lumaSt.bgR, dg = g - lumaSt.bgG, db = b - lumaSt.bgB;
                int dist = static_cast<int>(std::sqrt(static_cast<float>(dr * dr + dg * dg + db * db) / 3.0f));
                int colorInk = std::clamp(255 - static_cast<int>(dist * 1.35f), 0, 255);
                if (colorInk < stretched) stretched = colorInk;
            }
        }
        gray[i] = static_cast<uint8_t>(stretched);
    }

    // Mild 3x3 unsharp boost on interior pixels to preserve thin Segoe UI / monospace glyph stems
    for (int y = 0; y < sh; ++y) {
        uint32_t* dstRow = outBuf.data() + static_cast<size_t>(y + padPx) * outW + padPx;
        const uint8_t* gRow = gray.data() + static_cast<size_t>(y) * sw;
        const uint8_t* gUp = (y > 0) ? (gRow - sw) : gRow;
        const uint8_t* gDn = (y + 1 < sh) ? (gRow + sw) : gRow;
        for (int x = 0; x < sw; ++x) {
            int c = gRow[x];
            int blur = (gUp[x] + gDn[x] + gRow[x > 0 ? x - 1 : x] + gRow[x + 1 < sw ? x + 1 : x]) >> 2;
            int sharp = std::clamp(c + ((c - blur) * 3) / 8, 0, 255);
            uint32_t v = static_cast<uint32_t>(sharp);
            dstRow[x] = 0xFF000000u | (v << 16) | (v << 8) | v;
        }
    }
}

static bool IsLikelyJunkSymbolOnly(const std::wstring& txt) {
    if (txt.empty()) return true;
    for (wchar_t ch : txt) {
        if (iswalnum(ch)) return false;
        // Preserve common meaningful code/math/currency operators when on a text line
        if (ch == L'+' || ch == L'=' || ch == L'$' || ch == L'%' || ch == L'/' || ch == L'\\' ||
            ch == L'-' || ch == L'@' || ch == L'#' || ch == L'&' || ch == L'*' || ch == L'<' || ch == L'>') {
            return false;
        }
    }
    return true;
}

static float ComputeRectIoU(const D2D1_RECT_F& a, const D2D1_RECT_F& b) {
    float ix0 = std::max(a.left, b.left), iy0 = std::max(a.top, b.top);
    float ix1 = std::min(a.right, b.right), iy1 = std::min(a.bottom, b.bottom);
    if (ix1 <= ix0 || iy1 <= iy0) return 0.0f;
    float inter = (ix1 - ix0) * (iy1 - iy0);
    float areaA = std::max(1.0f, (a.right - a.left) * (a.bottom - a.top));
    float areaB = std::max(1.0f, (b.right - b.left) * (b.bottom - b.top));
    return inter / std::max(1.0f, areaA + areaB - inter);
}

static int ScoreWordQuality(const std::wstring& s) {
    int score = 0;
    for (wchar_t ch : s) {
        if (iswalnum(ch)) score += 3;
        else if (ch == L'.' || ch == L',' || ch == L'-' || ch == L':' || ch == L'/' || ch == L'@') score += 1;
        else score -= 1;
    }
    return score;
}

static std::wstring FormatOcrOutputWords(std::vector<OcrWordBox>& words, const OcrOptions& opts,
                                         float originX, float originY, int srcW, int srcH) {
    if (words.empty()) return L"";

    // Compute median word height for scale-adaptive junk filtering & line clustering
    std::vector<float> heights;
    heights.reserve(words.size());
    for (const auto& w : words) heights.push_back(std::max(1.0f, w.rect.bottom - w.rect.top));
    std::nth_element(heights.begin(), heights.begin() + heights.size() / 2, heights.end());
    float medianH = std::max(6.0f, heights[heights.size() / 2]);

    // 1. Smart Junk Filter (skipped in Raw mode or junkFilter == 0)
    if (opts.outputMode != 3 && opts.junkFilter > 0 && words.size() > 3) {
        std::vector<OcrWordBox> kept;
        kept.reserve(words.size());
        const float cropRight = originX + static_cast<float>(srcW);
        const float cropBottom = originY + static_cast<float>(srcH);
        const bool dropBorderClipped = (opts.outputMode == 0 || opts.junkFilter == 2) && !opts.privacyScan;

        for (size_t i = 0; i < words.size(); ++i) {
            const auto& w = words[i];
            float ww = std::max(0.5f, w.rect.right - w.rect.left);
            float wh = std::max(0.5f, w.rect.bottom - w.rect.top);
            float aspect = ww / wh;

            // Check if this word shares a horizontal text baseline with any neighbor
            bool hasLineNeighbor = false;
            float cy = (w.rect.top + w.rect.bottom) * 0.5f;
            for (size_t j = 0; j < words.size(); ++j) {
                if (i == j) continue;
                const auto& o = words[j];
                float ocy = (o.rect.top + o.rect.bottom) * 0.5f;
                if (std::fabs(cy - ocy) <= medianH * 0.65f) {
                    float gapX = std::max(0.0f, std::max(o.rect.left - w.rect.right, w.rect.left - o.rect.right));
                    if (gapX <= medianH * 6.0f) { hasLineNeighbor = true; break; }
                }
            }

            // Drop extreme-aspect divider/scrollbar artifacts
            if (aspect > 14.0f || aspect < 0.07f) {
                if (IsLikelyJunkSymbolOnly(w.text) || w.text.size() <= 2) continue;
            }
            // Drop isolated non-alphanumeric symbols (close X, bullets, pipes, checkboxes)
            if (!hasLineNeighbor && w.text.size() <= 2 && IsLikelyJunkSymbolOnly(w.text)) continue;
            // Drop tiny isolated specks far smaller than median text height
            if (!hasLineNeighbor && wh < medianH * 0.35f && w.text.size() <= 2) continue;
            // Strict mode: drop isolated single-char fragments that aren't digits or common words
            if (opts.junkFilter == 2 && !hasLineNeighbor && w.text.size() == 1 && !iswdigit(w.text[0]) &&
                w.text[0] != L'I' && w.text[0] != L'a' && w.text[0] != L'A') {
                continue;
            }
            // Optional border-clipped fragment drop (only isolated 1-2 char stubs touching outer 2px edge)
            if (dropBorderClipped && !hasLineNeighbor && w.text.size() <= 2) {
                bool touchesEdge = (w.rect.left <= originX + 2.0f) || (w.rect.right >= cropRight - 2.0f) ||
                                   (w.rect.top <= originY + 2.0f) || (w.rect.bottom >= cropBottom - 2.0f);
                if (touchesEdge && !w.sensitive) continue;
            }
            kept.push_back(w);
        }
        if (!kept.empty()) words.swap(kept);
    }

    // 2. Group words into visual reading-order lines (top-to-bottom, left-to-right)
    std::vector<size_t> order(words.size());
    for (size_t i = 0; i < words.size(); ++i) order[i] = i;
    std::sort(order.begin(), order.end(), [&](size_t a, size_t b) {
        float ya = (words[a].rect.top + words[a].rect.bottom) * 0.5f;
        float yb = (words[b].rect.top + words[b].rect.bottom) * 0.5f;
        if (std::fabs(ya - yb) > medianH * 0.52f) return ya < yb;
        return words[a].rect.left < words[b].rect.left;
    });

    struct VisualLine {
        float yCenter = 0.0f;
        float avgH = 0.0f;
        std::vector<size_t> idxs;
    };
    std::vector<VisualLine> lines;
    for (size_t idx : order) {
        const auto& w = words[idx];
        float cy = (w.rect.top + w.rect.bottom) * 0.5f;
        float wh = std::max(1.0f, w.rect.bottom - w.rect.top);
        bool placed = false;
        for (auto& ln : lines) {
            if (std::fabs(cy - ln.yCenter) <= std::max(medianH, ln.avgH) * 0.55f) {
                float n = static_cast<float>(ln.idxs.size());
                ln.yCenter = (ln.yCenter * n + cy) / (n + 1.0f);
                ln.avgH = (ln.avgH * n + wh) / (n + 1.0f);
                ln.idxs.push_back(idx);
                placed = true;
                break;
            }
        }
        if (!placed) lines.push_back({ cy, wh, { idx } });
    }
    std::sort(lines.begin(), lines.end(), [](const VisualLine& a, const VisualLine& b) { return a.yCenter < b.yCenter; });
    for (auto& ln : lines) {
        std::sort(ln.idxs.begin(), ln.idxs.end(), [&](size_t a, size_t b) {
            return words[a].rect.left < words[b].rect.left;
        });
    }

    // Estimate monospace char width & left margin for Code / Table modes
    float minLeft = originX + static_cast<float>(srcW);
    double charWidthSum = 0.0;
    size_t charCount = 0;
    for (const auto& w : words) {
        minLeft = std::min(minLeft, w.rect.left);
        if (!w.text.empty()) {
            charWidthSum += static_cast<double>(std::max(1.0f, w.rect.right - w.rect.left));
            charCount += w.text.size();
        }
    }
    float estCharW = (charCount > 0) ? std::max(4.0f, static_cast<float>(charWidthSum / static_cast<double>(charCount))) : (medianH * 0.55f);

    std::wstring out;
    for (size_t li = 0; li < lines.size(); ++li) {
        const auto& ln = lines[li];
        std::wstring lineStr;
        if (opts.outputMode == 1 && !ln.idxs.empty()) {
            // Code mode: preserve leading indentation relative to leftmost line
            float indentPx = std::max(0.0f, words[ln.idxs[0]].rect.left - minLeft);
            int indentSpaces = std::clamp(static_cast<int>(std::round(indentPx / estCharW)), 0, 48);
            if (indentSpaces > 0) lineStr.append(static_cast<size_t>(indentSpaces), L' ');
        }
        for (size_t wi = 0; wi < ln.idxs.size(); ++wi) {
            const auto& w = words[ln.idxs[wi]];
            if (wi > 0) {
                const auto& prev = words[ln.idxs[wi - 1]];
                float gap = w.rect.left - prev.rect.right;
                if (opts.outputMode == 2 && gap >= estCharW * 1.9f) {
                    lineStr.push_back(L'\t');
                } else if (opts.outputMode == 1 && gap >= estCharW * 1.8f) {
                    int gapSpaces = std::clamp(static_cast<int>(std::round(gap / estCharW)), 1, 16);
                    lineStr.append(static_cast<size_t>(gapSpaces), L' ');
                } else if (opts.outputMode == 0 && gap >= estCharW * 4.5f) {
                    lineStr += L"  ";
                } else {
                    lineStr.push_back(L' ');
                }
            }
            lineStr += w.text;
        }
        // Safe deterministic cleanup ONLY in Clean mode (never alters Code/Table/Raw)
        if (opts.outputMode == 0 && !opts.privacyScan) {
            auto replaceAll = [](std::wstring& s, const wchar_t* from, const wchar_t* to) {
                size_t fl = wcslen(from), tl = wcslen(to), pos = 0;
                while ((pos = s.find(from, pos)) != std::wstring::npos) {
                    s.replace(pos, fl, to);
                    pos += tl;
                }
            };
            replaceAll(lineStr, L"http;//", L"http://");
            replaceAll(lineStr, L"https;//", L"https://");
            replaceAll(lineStr, L" ,", L",");
            replaceAll(lineStr, L" .", L".");
            replaceAll(lineStr, L" ;", L";");
            replaceAll(lineStr, L" !", L"!");
            replaceAll(lineStr, L" ?", L"?");
        }
        if (!lineStr.empty()) {
            if (!out.empty()) {
                if (opts.removeLineBreaks && opts.outputMode == 0) {
                    if (out.size() >= 2 && out.back() == L'-' && iswalpha(out[out.size() - 2]) && iswalpha(lineStr.front())) {
                        out.pop_back();
                    } else {
                        out.push_back(L' ');
                    }
                } else {
                    out += L"\r\n";
                }
            }
            out += lineStr;
        }
    }
    return out;
}

static bool TryRecognize(const std::vector<uint32_t>& srcBgra, int srcW, int srcH,
                         float originX, float originY, const OcrOptions& opts,
                         OcrDonePayload& payload) {
    if (srcBgra.empty() || srcW <= 0 || srcH <= 0) return false;
    HMODULE combase = LoadLibraryW(L"combase.dll");
    if (!combase) return false;

    using RoInitFn = HRESULT(WINAPI*)(INT32);
    using RoUninitFn = void(WINAPI*)();
    using RoGetFactoryFn = HRESULT(WINAPI*)(HSTRING_RAW, REFIID, void**);
    using WinCreateStrFn = HRESULT(WINAPI*)(LPCWSTR, UINT32, HSTRING_RAW*);
    using WinDeleteStrFn = HRESULT(WINAPI*)(HSTRING_RAW);
    using WinGetRawFn = PCWSTR(WINAPI*)(HSTRING_RAW, UINT32*);

    auto pRoInit = reinterpret_cast<RoInitFn>(GetProcAddress(combase, "RoInitialize"));
    auto pRoUninit = reinterpret_cast<RoUninitFn>(GetProcAddress(combase, "RoUninitialize"));
    auto pRoGetFactory = reinterpret_cast<RoGetFactoryFn>(GetProcAddress(combase, "RoGetActivationFactory"));
    auto pCreateStr = reinterpret_cast<WinCreateStrFn>(GetProcAddress(combase, "WindowsCreateString"));
    auto pDeleteStr = reinterpret_cast<WinDeleteStrFn>(GetProcAddress(combase, "WindowsDeleteString"));
    auto pGetRaw = reinterpret_cast<WinGetRawFn>(GetProcAddress(combase, "WindowsGetStringRawBuffer"));
    if (!pRoInit || !pRoUninit || !pRoGetFactory || !pCreateStr || !pDeleteStr || !pGetRaw) {
        FreeLibrary(combase);
        return false;
    }

    HRESULT hrRo = pRoInit(1 /* RO_INIT_MULTITHREADED */);
    bool didRoInit = SUCCEEDED(hrRo);
    if (FAILED(hrRo) && hrRo != RPC_E_CHANGED_MODE) {
        FreeLibrary(combase);
        return false;
    }

    static constexpr GUID IID_IBufferFactory = { 0x71AF914D, 0xC10F, 0x484B, { 0xBC, 0x50, 0x14, 0xBC, 0x62, 0x3B, 0x3A, 0x27 } };
    static constexpr GUID IID_IBufferByteAccess = { 0x905A0FEF, 0xBC53, 0x11DF, { 0x8C, 0x49, 0x00, 0x1E, 0x4F, 0xC6, 0x86, 0xDA } };
    static constexpr GUID IID_ISoftwareBitmapStatics = { 0xDF0385DB, 0x672F, 0x4A9D, { 0x80, 0x6E, 0xC2, 0x44, 0x2F, 0x34, 0x3E, 0x86 } };
    static constexpr GUID IID_IOcrEngineStatics = { 0x5BFFA85A, 0x3384, 0x3540, { 0x99, 0x40, 0x69, 0x91, 0x20, 0xD4, 0x28, 0xA8 } };
    static constexpr GUID IID_ILanguageFactory = { 0x9B0252AC, 0x0C27, 0x44F8, { 0xB7, 0x92, 0x97, 0x93, 0xFB, 0x66, 0xC6, 0x3E } };
    static constexpr GUID IID_IAsyncInfo = { 0x00000036, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 } };
    static constexpr GUID IID_IClosable = { 0x30D5A829, 0x7FA4, 0x4026, { 0x83, 0xBB, 0xD7, 0x5B, 0xAE, 0x4E, 0xA9, 0x9E } };

    auto getFactory = [&](const wchar_t* cls, REFIID iid, void** out) -> bool {
        HSTRING_RAW hs = nullptr;
        if (FAILED(pCreateStr(cls, static_cast<UINT32>(wcslen(cls)), &hs))) return false;
        HRESULT hr = pRoGetFactory(hs, iid, out);
        pDeleteStr(hs);
        return SUCCEEDED(hr) && *out != nullptr;
    };

    IOcrEngineStaticsAbi* ocrStatics = nullptr;
    IOcrEngineAbi* ocrEngine = nullptr;
    IBufferFactoryAbi* bufFactory = nullptr;
    ISoftwareBitmapStaticsAbi* bmpStatics = nullptr;
    bool nativeOk = false;

    do {
        if (!getFactory(L"Windows.Media.Ocr.OcrEngine", IID_IOcrEngineStatics, reinterpret_cast<void**>(&ocrStatics))) break;
        UINT32 maxDim = 2600;
        ocrStatics->get_MaxImageDimension(&maxDim);
        if (maxDim < 256) maxDim = 2600;

        // Hybrid Language Selection: optional user BCP-47 tag -> Windows OS profile default -> first available recognizer
        if (!opts.languageTag.empty()) {
            ILanguageFactoryAbi* langFac = nullptr;
            if (getFactory(L"Windows.Globalization.Language", IID_ILanguageFactory, reinterpret_cast<void**>(&langFac))) {
                HSTRING_RAW hTag = nullptr;
                if (SUCCEEDED(pCreateStr(opts.languageTag.c_str(), static_cast<UINT32>(opts.languageTag.size()), &hTag)) && hTag) {
                    IUnknown* langObj = nullptr;
                    if (SUCCEEDED(langFac->CreateLanguage(hTag, &langObj)) && langObj) {
                        ocrStatics->TryCreateFromLanguage(langObj, &ocrEngine);
                        langObj->Release();
                    }
                    pDeleteStr(hTag);
                }
                langFac->Release();
            }
        }
        if (!ocrEngine && (FAILED(ocrStatics->TryCreateFromUserProfileLanguages(&ocrEngine)) || !ocrEngine)) {
            IUnknown* rawLangs = nullptr;
            if (SUCCEEDED(ocrStatics->get_AvailableRecognizerLanguages(&rawLangs)) && rawLangs) {
                auto* langsView = static_cast<IVectorViewAbi*>(rawLangs);
                UINT32 langCount = 0;
                if (SUCCEEDED(langsView->get_Size(&langCount)) && langCount > 0) {
                    IUnknown* firstLang = nullptr;
                    if (SUCCEEDED(langsView->GetAt(0, &firstLang)) && firstLang) {
                        ocrStatics->TryCreateFromLanguage(firstLang, &ocrEngine);
                        firstLang->Release();
                    }
                }
                langsView->Release();
            }
        }
        if (!ocrEngine) break;

        if (!getFactory(L"Windows.Storage.Streams.Buffer", IID_IBufferFactory, reinterpret_cast<void**>(&bufFactory))) break;
        if (!getFactory(L"Windows.Graphics.Imaging.SoftwareBitmap", IID_ISoftwareBitmapStatics, reinterpret_cast<void**>(&bmpStatics))) break;

        // Dynamic font-aware scaling with WIC HighQualityCubic (never nearest-neighbor)
        const int padPx = (opts.outputMode == 3) ? 12 : 24;
        const int maxInner = std::max(128, static_cast<int>(maxDim) - padPx * 2);
        int maxSide = std::max(srcW, srcH);
        float scale = 1.0f;
        if (maxSide > maxInner) {
            scale = static_cast<float>(maxInner) / static_cast<float>(maxSide);
        } else if (srcH <= 64 || srcW <= 220) {
            scale = 3.0f;
        } else if (maxSide <= 1100) {
            scale = 2.0f;
        } else if (maxSide <= 1700) {
            scale = 1.5f;
        }
        if (static_cast<int>(std::ceil(srcW * scale)) > maxInner || static_cast<int>(std::ceil(srcH * scale)) > maxInner) {
            scale = std::min(static_cast<float>(maxInner) / static_cast<float>(srcW),
                             static_cast<float>(maxInner) / static_cast<float>(srcH));
        }
        int scaledW = std::max(1, static_cast<int>(std::lround(srcW * scale)));
        int scaledH = std::max(1, static_cast<int>(std::lround(srcH * scale)));
        float invScaleX = static_cast<float>(srcW) / static_cast<float>(scaledW);
        float invScaleY = static_cast<float>(srcH) / static_cast<float>(scaledH);

        std::vector<uint32_t> scaledRgb;
        if (!ScaleBgraHighQuality(srcBgra.data(), srcW, srcH, scaledW, scaledH, scaledRgb)) break;

        LumaStats luma = AnalyzeCropLuma(scaledRgb.data(), scaledW, scaledH);
        int useW = scaledW + padPx * 2;
        int useH = scaledH + padPx * 2;

        auto runSinglePass = [&](const std::vector<uint32_t>& passBuf, std::vector<OcrWordBox>& outWords, std::wstring& rawText) -> bool {
            IBufferAbi* rtBuf = nullptr;
            IBufferByteAccessAbi* byteAccess = nullptr;
            IUnknown* swBmp = nullptr;
            IAsyncOperationAbi* asyncOp = nullptr;
            IAsyncInfoAbi* asyncInfo = nullptr;
            IOcrResultAbi* ocrResult = nullptr;
            IVectorViewAbi* linesView = nullptr;
            bool ok = false;
            do {
                UINT32 byteLen = static_cast<UINT32>(passBuf.size() * sizeof(uint32_t));
                if (FAILED(bufFactory->Create(byteLen, &rtBuf)) || !rtBuf) break;
                if (FAILED(rtBuf->QueryInterface(IID_IBufferByteAccess, reinterpret_cast<void**>(&byteAccess))) || !byteAccess) break;
                BYTE* dstBytes = nullptr;
                if (FAILED(byteAccess->Buffer(&dstBytes)) || !dstBytes) break;
                memcpy(dstBytes, passBuf.data(), byteLen);
                if (FAILED(rtBuf->put_Length(byteLen))) break;
                if (FAILED(bmpStatics->CreateCopyWithAlphaFromBuffer(rtBuf, 87, useW, useH, 2, &swBmp)) || !swBmp) break;
                if (FAILED(ocrEngine->RecognizeAsync(swBmp, &asyncOp)) || !asyncOp) break;
                if (FAILED(asyncOp->QueryInterface(IID_IAsyncInfo, reinterpret_cast<void**>(&asyncInfo))) || !asyncInfo) break;

                ULONGLONG tStart = GetTickCount64();
                INT32 status = 0;
                while (!g_stopping.load()) {
                    if (FAILED(asyncInfo->get_Status(&status)) || status != 0) break;
                    if ((GetTickCount64() - tStart) >= 8000ULL) { asyncInfo->Cancel(); status = 2; break; }
                    Sleep(6);
                }
                if (status != 1) {
                    HRESULT asyncErr = S_OK;
                    if (SUCCEEDED(asyncInfo->get_ErrorCode(&asyncErr)) && FAILED(asyncErr)) {
                        g_diag.lastOcrHr.store(asyncErr, std::memory_order_relaxed);
                        Wh_Log(L"[F01] WinRT OCR async status=%d error=0x%08lX", status, static_cast<unsigned long>(asyncErr));
                    }
                    break;
                }
                IUnknown* rawRes = nullptr;
                if (FAILED(asyncOp->GetResults(&rawRes)) || !rawRes) break;
                ocrResult = static_cast<IOcrResultAbi*>(rawRes);
                if (FAILED(ocrResult->get_Lines(&linesView)) || !linesView) break;

                UINT32 lineCount = 0;
                if (FAILED(linesView->get_Size(&lineCount))) break;
                for (UINT32 li = 0; li < lineCount; ++li) {
                    IUnknown* rawLine = nullptr;
                    if (FAILED(linesView->GetAt(li, &rawLine)) || !rawLine) continue;
                    auto* line = static_cast<IOcrLineAbi*>(rawLine);
                    IVectorViewAbi* wordsView = nullptr;
                    if (SUCCEEDED(line->get_Words(&wordsView)) && wordsView) {
                        UINT32 wordCount = 0;
                        bool lineFirst = true;
                        if (SUCCEEDED(wordsView->get_Size(&wordCount))) {
                            for (UINT32 wi = 0; wi < wordCount; ++wi) {
                                IUnknown* rawWord = nullptr;
                                if (FAILED(wordsView->GetAt(wi, &rawWord)) || !rawWord) continue;
                                auto* word = static_cast<IOcrWordAbi*>(rawWord);
                                WinRtRect rc{};
                                HSTRING_RAW hTxt = nullptr;
                                if (SUCCEEDED(word->get_BoundingRect(&rc)) && SUCCEEDED(word->get_Text(&hTxt)) && hTxt) {
                                    UINT32 tLen = 0;
                                    PCWSTR rawStr = pGetRaw(hTxt, &tLen);
                                    if (rawStr && tLen > 0 && rc.Width > 0.5f && rc.Height > 0.5f) {
                                        float wx = std::max(0.0f, rc.X - static_cast<float>(padPx)) * invScaleX + originX;
                                        float wy = std::max(0.0f, rc.Y - static_cast<float>(padPx)) * invScaleY + originY;
                                        float ww = rc.Width * invScaleX;
                                        float wh = rc.Height * invScaleY;
                                        OcrWordBox wb;
                                        wb.rect = D2D1::RectF(wx, wy, wx + ww, wy + wh);
                                        wb.text.assign(rawStr, tLen);
                                        wb.sensitive = IsSensitiveOcrToken(wb.text);
                                        outWords.push_back(std::move(wb));
                                        if (!lineFirst) rawText.push_back(L' ');
                                        rawText.append(rawStr, tLen);
                                        lineFirst = false;
                                    }
                                    pDeleteStr(hTxt);
                                }
                                word->Release();
                            }
                        }
                        wordsView->Release();
                    }
                    line->Release();
                    if (!rawText.empty() && li + 1 < lineCount) rawText += (opts.removeLineBreaks ? L" " : L"\r\n");
                }
                ok = true;
            } while (false);

            if (asyncInfo) asyncInfo->Close();
            if (swBmp) {
                IClosableAbi* cl = nullptr;
                if (SUCCEEDED(swBmp->QueryInterface(IID_IClosable, reinterpret_cast<void**>(&cl))) && cl) {
                    cl->Close(); cl->Release();
                }
            }
            SafeRelease(&linesView);
            SafeRelease(&ocrResult);
            SafeRelease(&asyncInfo);
            SafeRelease(&asyncOp);
            SafeRelease(&swBmp);
            SafeRelease(&byteAccess);
            SafeRelease(&rtBuf);
            return ok;
        };

        std::vector<uint32_t> passBuf;
        BuildPreprocessedOcrBuffer(scaledRgb, scaledW, scaledH, padPx, luma.preferInvert, luma, passBuf);
        std::vector<OcrWordBox> words1;
        std::wstring rawText1;
        if (!runSinglePass(passBuf, words1, rawText1)) break;

        // Hybrid Dual-Pass: run second inverted pass ONLY when crop mixes dark & light panels (or pass 1 returned 0 words)
        bool shouldDualPass = (opts.mixedThemeDualPass && (luma.isMixedTheme || words1.empty())) && !g_stopping.load();
        if (shouldDualPass) {
            std::vector<uint32_t> passBuf2;
            BuildPreprocessedOcrBuffer(scaledRgb, scaledW, scaledH, padPx, !luma.preferInvert, luma, passBuf2);
            std::vector<OcrWordBox> words2;
            std::wstring rawText2;
            if (runSinglePass(passBuf2, words2, rawText2) && !words2.empty()) {
                for (auto& w2 : words2) {
                    bool merged = false;
                    for (auto& w1 : words1) {
                        float iou = ComputeRectIoU(w1.rect, w2.rect);
                        float ix0 = std::max(w1.rect.left, w2.rect.left), iy0 = std::max(w1.rect.top, w2.rect.top);
                        float ix1 = std::min(w1.rect.right, w2.rect.right), iy1 = std::min(w1.rect.bottom, w2.rect.bottom);
                        float inter = (ix1 > ix0 && iy1 > iy0) ? ((ix1 - ix0) * (iy1 - iy0)) : 0.0f;
                        float minArea = std::max(1.0f, std::min((w1.rect.right - w1.rect.left) * (w1.rect.bottom - w1.rect.top), (w2.rect.right - w2.rect.left) * (w2.rect.bottom - w2.rect.top)));
                        if (iou >= 0.35f || (inter / minArea) >= 0.72f) {
                            if (ScoreWordQuality(w2.text) > ScoreWordQuality(w1.text)) {
                                w1 = w2;
                            }
                            merged = true;
                            break;
                        }
                    }
                    if (!merged) words1.push_back(std::move(w2));
                }
            }
        }

        payload.words = std::move(words1);
        if (opts.outputMode == 3 && !shouldDualPass) {
            payload.fullText = std::move(rawText1);
        } else {
            payload.fullText = FormatOcrOutputWords(payload.words, opts, originX, originY, srcW, srcH);
        }
        nativeOk = true;
    } while (false);

    SafeRelease(&bmpStatics);
    SafeRelease(&bufFactory);
    SafeRelease(&ocrEngine);
    SafeRelease(&ocrStatics);
    if (didRoInit) pRoUninit();
    FreeLibrary(combase);
    return nativeOk;
}
} // namespace NativeWinRtOcr

static void MergeAdjacentSensitiveOcrWords(OcrDonePayload* payload) {
    if (!payload) return;
    auto sameLineNear = [](const D2D1_RECT_F& a, const D2D1_RECT_F& b) {
        float ah = std::max(1.0f, a.bottom - a.top);
        float bh = std::max(1.0f, b.bottom - b.top);
        float cyA = (a.top + a.bottom) * 0.5f, cyB = (b.top + b.bottom) * 0.5f;
        if (std::fabs(cyA - cyB) > std::max(ah, bh) * 0.65f) return false;
        float gap = b.left - a.right;
        return gap >= -4.0f && gap <= std::max(12.0f, std::max(ah, bh) * 0.90f);
    };
    auto countNumericOnly = [](const std::wstring& s, int& outDigits) {
        outDigits = 0;
        for (wchar_t ch : s) {
            if (ch >= L'0' && ch <= L'9') ++outDigits;
            else if (ch != L'+' && ch != L'-' && ch != L'(' && ch != L')' && ch != L'.' && ch != L' ') return false;
        }
        return outDigits > 0;
    };
    size_t nw = payload->words.size();
    auto isKnownMailDomainOnly = [](const std::wstring& w) {
        std::wstring lo = w;
        for (wchar_t& ch : lo) if (ch >= L'A' && ch <= L'Z') ch = static_cast<wchar_t>(ch - L'A' + L'a');
        const wchar_t* doms[] = { L"gmail.com", L"googlemail.com", L"outlook.com", L"hotmail.com", L"yahoo.com", L"icloud.com", L"proton.me", L"protonmail.com" };
        for (const wchar_t* d : doms) if (lo == d || lo == (std::wstring(L"@") + d)) return true;
        return false;
    };
    auto isSecretContextLabel = [](const std::wstring& w) {
        std::wstring lo;
        lo.reserve(w.size());
        for (wchar_t ch : w) {
            if (ch >= L'A' && ch <= L'Z') lo.push_back(static_cast<wchar_t>(ch - L'A' + L'a'));
            else if ((ch >= L'a' && ch <= L'z') || ch == L'_') lo.push_back(ch);
        }
        static const wchar_t* kLabels[] = {
            L"password", L"passwd", L"passcode", L"secret", L"token", L"bearer",
            L"apikey", L"api_key", L"access_key", L"client_secret", L"pin", L"otp", L"cvv", L"ssn"
        };
        for (const wchar_t* lbl : kLabels) if (lo == lbl) return true;
        return false;
    };
    for (size_t i = 0; i < nw; ++i) {
        const std::wstring& curTxt = payload->words[i].text;
        // F12: Mask value immediately following a contextual secret label (e.g., "Password: mySecret123")
        if (isSecretContextLabel(curTxt) && i + 1 < nw && sameLineNear(payload->words[i].rect, payload->words[i + 1].rect)) {
            payload->words[i + 1].sensitive = true;
        }
        if (!payload->words[i].sensitive && curTxt.size() >= 2) {
            std::wstring joined = curTxt;
            for (size_t j = i + 1; j < std::min(nw, i + 4); ++j) {
                if (!sameLineNear(payload->words[j - 1].rect, payload->words[j].rect)) break;
                joined += payload->words[j].text;
                bool hasAtOrDom = (joined.find(L'@') != std::wstring::npos ||
                                   joined.find(L"gmail") != std::wstring::npos ||
                                   joined.find(L"Gmail") != std::wstring::npos ||
                                   joined.find(L"outlook") != std::wstring::npos ||
                                   joined.find(L"yahoo") != std::wstring::npos ||
                                   joined.find(L"proton") != std::wstring::npos ||
                                   joined.find(L"icloud") != std::wstring::npos);
                if (hasAtOrDom && IsSensitiveOcrToken(joined)) {
                    for (size_t k = i; k <= j; ++k) payload->words[k].sensitive = true;
                    break;
                }
            }
        }
        if (isKnownMailDomainOnly(curTxt)) {
            payload->words[i].sensitive = true;
            if (i > 0 && sameLineNear(payload->words[i - 1].rect, payload->words[i].rect) && payload->words[i - 1].text.size() >= 2) {
                payload->words[i - 1].sensitive = true;
            }
        }
        size_t atPos = curTxt.find(L'@');
        if (atPos != std::wstring::npos) {
            bool startsAt = (atPos == 0);
            bool endsAt = (atPos + 1 == curTxt.size());
            if (startsAt && i > 0 && sameLineNear(payload->words[i - 1].rect, payload->words[i].rect)) {
                std::wstring comb = payload->words[i - 1].text + curTxt;
                if (IsSensitiveOcrToken(comb)) {
                    payload->words[i - 1].sensitive = true;
                    payload->words[i].sensitive = true;
                }
            }
            if (endsAt && i + 1 < nw && sameLineNear(payload->words[i].rect, payload->words[i + 1].rect)) {
                std::wstring comb = curTxt + payload->words[i + 1].text;
                if (IsSensitiveOcrToken(comb)) {
                    payload->words[i].sensitive = true;
                    payload->words[i + 1].sensitive = true;
                }
                if (startsAt && i > 0 && sameLineNear(payload->words[i - 1].rect, payload->words[i].rect)) {
                    std::wstring comb3 = payload->words[i - 1].text + curTxt + payload->words[i + 1].text;
                    if (IsSensitiveOcrToken(comb3)) {
                        payload->words[i - 1].sensitive = true;
                        payload->words[i].sensitive = true;
                        payload->words[i + 1].sensitive = true;
                    }
                }
            }
        }
        if (!payload->words[i].sensitive) {
            int d0 = 0;
            bool hasPhonePrefix = (!curTxt.empty() && (curTxt[0] == L'+' || curTxt[0] == L'('));
            if (countNumericOnly(curTxt, d0) && (d0 >= 3 || hasPhonePrefix)) {
                int totalD = d0;
                size_t endIdx = i;
                for (size_t j = i + 1; j < std::min(nw, i + 4); ++j) {
                    if (payload->words[j].sensitive) break;
                    int dj = 0;
                    if (!sameLineNear(payload->words[j - 1].rect, payload->words[j].rect)) break;
                    if (!countNumericOnly(payload->words[j].text, dj)) break;
                    totalD += dj;
                    endIdx = j;
                }
                if (totalD >= 9 && endIdx > i) {
                    for (size_t k = i; k <= endIdx; ++k) payload->words[k].sensitive = true;
                    i = endIdx;
                }
            }
        }
    }
}

struct PrivacyFrameDiffState {
    std::mutex mtx;
    uint64_t sessionGen = 0;
    int w = 0, h = 0;
    std::array<uint8_t, 64 * 36> thumb{};
    bool valid = false;
};
static PrivacyFrameDiffState g_privacyFrameDiff;
static void ResetPrivacyFrameDiff() {
    std::lock_guard<std::mutex> lk(g_privacyFrameDiff.mtx);
    g_privacyFrameDiff.valid = false;
    g_privacyFrameDiff.sessionGen = 0;
    g_privacyFrameDiff.w = g_privacyFrameDiff.h = 0;
}

static bool IsPrivacyFrameUnchanged(uint64_t sessionGen, const std::vector<uint32_t>& bgra, int w, int h) {
    if (bgra.empty() || w <= 0 || h <= 0) return false;
    std::array<uint8_t, 64 * 36> cur{};
    for (int ty = 0; ty < 36; ++ty) {
        int sy = std::min(h - 1, (ty * h) / 36);
        const uint32_t* row = bgra.data() + static_cast<size_t>(sy) * w;
        for (int tx = 0; tx < 64; ++tx) {
            int sx = std::min(w - 1, (tx * w) / 64);
            uint32_t c = row[sx];
            uint32_t b = c & 0xFFu, g = (c >> 8) & 0xFFu, r = (c >> 16) & 0xFFu;
            cur[static_cast<size_t>(ty) * 64 + tx] = static_cast<uint8_t>((r * 77u + g * 150u + b * 29u) >> 8);
        }
    }
    std::lock_guard<std::mutex> lk(g_privacyFrameDiff.mtx);
    if (g_privacyFrameDiff.valid && g_privacyFrameDiff.sessionGen == sessionGen &&
        g_privacyFrameDiff.w == w && g_privacyFrameDiff.h == h) {
        int changedCells = 0;
        for (size_t i = 0; i < cur.size(); ++i) {
            if (std::abs(static_cast<int>(cur[i]) - static_cast<int>(g_privacyFrameDiff.thumb[i])) > 4) {
                if (++changedCells >= 6) break;
            }
        }
        if (changedCells < 6) return true;
    }
    g_privacyFrameDiff.sessionGen = sessionGen;
    g_privacyFrameDiff.w = w;
    g_privacyFrameDiff.h = h;
    g_privacyFrameDiff.thumb = cur;
    g_privacyFrameDiff.valid = true;
    return false;
}

DWORD WINAPI OcrWorkerProc(LPVOID param) {
    std::unique_ptr<OcrTaskParams> p(static_cast<OcrTaskParams*>(param));
    auto* payload = new OcrDonePayload{};
    payload->autoBlurOnComplete = p->autoBlurOnComplete;
    payload->sessionGen = p->sessionGen;
    payload->ocrSessionGen = p->ocrSessionGen;
    bool extracted = false;

    // F22 + F23 + F26: Offload live privacy screen capture & alpha fixup off UI thread!
    if (!g_stopping.load() && p->captureScreenInWorker && p->cropW > 0 && p->cropH > 0) {
        size_t capBytes = 0;
        if (CheckedImageBytes(p->cropW, p->cropH, 4, capBytes)) {
            HDC screenDC = GetDC(nullptr);
            HDC memDC = screenDC ? CreateCompatibleDC(screenDC) : nullptr;
            BITMAPINFO bmi{}; bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = p->cropW; bmi.bmiHeader.biHeight = -p->cropH; bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32; bmi.bmiHeader.biCompression = BI_RGB;
            void* bits = nullptr;
            HBITMAP dib = memDC ? CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
            if (memDC && dib && bits) {
                HGDIOBJ old = SelectObject(memDC, dib);
                if (old && old != HGDI_ERROR) {
                    // F11: Omit CAPTUREBLT so BitBlt sees through our own WS_EX_LAYERED Privacy Veil / blur boxes to the underlying desktop!
                    if (BitBlt(memDC, 0, 0, p->cropW, p->cropH, screenDC, p->screenCapX, p->screenCapY, SRCCOPY)) {
                        size_t totalPx = static_cast<size_t>(p->cropW) * static_cast<size_t>(p->cropH);
                        p->bgraPixels.resize(totalPx);
                        const uint32_t* srcPx = static_cast<const uint32_t*>(bits);
                        for (size_t i = 0; i < totalPx; ++i) p->bgraPixels[i] = srcPx[i] | 0xFF000000u;
                        payload->capturedBgBits = p->bgraPixels;
                        payload->capturedBgW = p->cropW;
                        payload->capturedBgH = p->cropH;
                    }
                    SelectObject(memDC, old);
                }
            }
            if (dib) DeleteObject(dib);
            if (memDC) DeleteDC(memDC);
            if (screenDC) ReleaseDC(nullptr, screenDC);
        }
    } else if (!g_stopping.load() && p->needsAlphaFixup && !p->bgraPixels.empty()) {
        for (uint32_t& px : p->bgraPixels) px |= 0xFF000000u;
    }

    // 0. Live Privacy-Blur 64x36 frame-diff gate: skip OCR completely when pixels haven't changed
    bool usedNative = false;
    if (!g_stopping.load() && p->captureScreenInWorker && !p->bgraPixels.empty() &&
        IsPrivacyFrameUnchanged(p->sessionGen, p->bgraPixels, p->cropW, p->cropH)) {
        payload->skippedUnchanged = true;
        payload->capturedBgBits.clear();
        usedNative = true;
        extracted = true;
    }
    // 1. Primary path: Native C++ WinRT ABI OCR (in-memory, zero disk I/O, zero PowerShell)
    if (!usedNative && !g_stopping.load() && !p->bgraPixels.empty() && p->cropW > 0 && p->cropH > 0) {
        NativeWinRtOcr::OcrOptions ocrOpts;
        ocrOpts.outputMode = p->captureScreenInWorker ? 0 : p->ocrOutputMode;
        ocrOpts.junkFilter = p->ocrJunkFilter;
        ocrOpts.languageTag = p->ocrLanguage;
        ocrOpts.mixedThemeDualPass = p->mixedThemeDualPass;
        ocrOpts.removeLineBreaks = p->removeLineBreaks;
        ocrOpts.privacyScan = p->captureScreenInWorker;
        usedNative = NativeWinRtOcr::TryRecognize(
            p->bgraPixels, p->cropW, p->cropH, p->originX, p->originY, ocrOpts, *payload);
        if (usedNative) {
            g_diag.ocrNativeOk.fetch_add(1, std::memory_order_relaxed);
            MergeAdjacentSensitiveOcrWords(payload);
            if (!payload->fullText.empty()) {
                // Clipboard write moved to WM_APP_OCR_DONE on UI thread after ocrSessionGen check (prevents stale worker clobbering clipboard)
                extracted = true;
            } else if (p->captureScreenInWorker) {
                // Privacy scan succeeded with 0 words on screen (valid empty frame, not an OCR failure)
                extracted = true;
            }
        } else {
            Wh_Log(L"Native WinRT OCR unavailable; falling back to shell OCR");
        }
    }

    // 2. Fallback path: F13 + F14 hardened isolated temp dir + GUID filenames + absolute powershell.exe path
    if (!usedNative && !g_stopping.load()) {
        HRESULT fbCoHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        std::wstring isoDir = GetIsolatedOcrTempDir(true);
        std::wstring tok = MakeUniqueTempToken();
        bool havePng = !p->pngPath.empty() && GetFileAttributesW(p->pngPath.c_str()) != INVALID_FILE_ATTRIBUTES;
        if (!havePng && !isoDir.empty() && !p->bgraPixels.empty() && p->cropW > 0 && p->cropH > 0) {
            if (p->pngPath.empty()) {
                p->pngPath = isoDir + L"\\ocr_" + tok + L".png";
            }
            havePng = SaveRawCropPngForOcrFree(p->bgraPixels.data(), p->cropW, 0, 0, p->cropW, p->cropH, p->pngPath);
        }
        if (havePng && !isoDir.empty()) {
    std::wstring txtPath = isoDir + L"\\ocr_" + tok + L".tsv";
    DeleteFileW(txtPath.c_str());

    // N05: Use UTF-16LE Base64 -EncodedCommand (zero outer-quote / $ / backtick injection surface!)
    auto escapePsSingle = [](const std::wstring& s) {
        std::wstring out; out.reserve(s.size() + 4);
        for (wchar_t ch : s) { out.push_back(ch); if (ch == L'\'') out.push_back(L'\''); }
        return out;
    };
    auto encodeUtf16LeBase64 = [](const std::wstring& ws) -> std::wstring {
        static constexpr wchar_t kB64[] = L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(ws.data());
        size_t len = ws.size() * sizeof(wchar_t);
        std::wstring out;
        out.reserve(((len + 2) / 3) * 4);
        for (size_t i = 0; i < len; i += 3) {
            uint32_t v = static_cast<uint32_t>(bytes[i]) << 16;
            if (i + 1 < len) v |= static_cast<uint32_t>(bytes[i + 1]) << 8;
            if (i + 2 < len) v |= static_cast<uint32_t>(bytes[i + 2]);
            out.push_back(kB64[(v >> 18) & 0x3F]);
            out.push_back(kB64[(v >> 12) & 0x3F]);
            out.push_back((i + 1 < len) ? kB64[(v >> 6) & 0x3F] : L'=');
            out.push_back((i + 2 < len) ? kB64[v & 0x3F] : L'=');
        }
        return out;
    };
    std::wstring safePng = escapePsSingle(p->pngPath);
    std::wstring safeTxt = escapePsSingle(txtPath);
    std::wstring psScript =
        L"Add-Type -AssemblyName System.Runtime.WindowsRuntime; "
        L"$null = [Windows.Media.Ocr.OcrEngine,Windows.Foundation,ContentType=WindowsRuntime]; "
        L"$null = [Windows.Graphics.Imaging.BitmapDecoder,Windows.Foundation,ContentType=WindowsRuntime]; "
        L"$null = [Windows.Storage.StorageFile,Windows.Foundation,ContentType=WindowsRuntime]; "
        L"$asTask = ([System.WindowsRuntimeSystemExtensions].GetMethods() | ? { $_.Name -eq 'AsTask' -and $_.GetParameters().Count -eq 1 -and $_.GetParameters()[0].ParameterType.Name -eq 'IAsyncOperation`1' })[0]; "
        L"Function Await($op, $t) { $m = $asTask.MakeGenericMethod($t); $task = $m.Invoke($null, @($op)); $task.Wait(-1) | Out-Null; $task.Result }; "
        L"$f = Await ([Windows.Storage.StorageFile]::GetFileFromPathAsync('" + safePng + L"')) ([Windows.Storage.StorageFile]); "
        L"$s = Await ($f.OpenAsync([Windows.Storage.FileAccessMode]::Read)) ([Windows.Storage.Streams.IRandomAccessStream]); "
        L"$d = Await ([Windows.Graphics.Imaging.BitmapDecoder]::CreateAsync($s)) ([Windows.Graphics.Imaging.BitmapDecoder]); "
        L"$b = Await ($d.GetSoftwareBitmapAsync()) ([Windows.Graphics.Imaging.SoftwareBitmap]); "
        L"$e = [Windows.Media.Ocr.OcrEngine]::TryCreateFromUserProfileLanguages(); "
        L"$r = Await ($e.RecognizeAsync($b)) ([Windows.Media.Ocr.OcrResult]); "
        L"$out = New-Object System.Collections.Generic.List[string]; "
        L"foreach ($ln in $r.Lines) { "
        L"  foreach ($wd in $ln.Words) { "
        L"    $rc = $wd.BoundingRect; "
        L"    $out.Add(('{0}|{1}|{2}|{3}|{4}' -f [int]$rc.X, [int]$rc.Y, [int]$rc.Width, [int]$rc.Height, ($wd.Text -replace '[\r\n|]',' '))); "
        L"  } "
        L"  $out.Add('---NL---'); "
        L"} "
        L"$out.Add('===WH_OCR_EOF==='); "
        L"[System.IO.File]::WriteAllText('" + safeTxt + L"', ($out -join [Environment]::NewLine), [System.Text.Encoding]::Unicode)";
    std::wstring cmd = L"powershell.exe -NoProfile -NonInteractive -WindowStyle Hidden -EncodedCommand " + encodeUtf16LeBase64(psScript);

    // F13: Resolve absolute %SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe and pass as lpApplicationName!
    wchar_t sysDir[MAX_PATH]{};
    UINT sysLen = GetSystemDirectoryW(sysDir, ARRAYSIZE(sysDir));
    std::wstring psExe = (sysLen > 0 && sysLen < ARRAYSIZE(sysDir))
        ? (std::wstring(sysDir) + L"\\WindowsPowerShell\\v1.0\\powershell.exe")
        : L"";
    STARTUPINFOW si{}; si.cb = sizeof(si); si.dwFlags = STARTF_USESHOWWINDOW; si.wShowWindow = SW_HIDE;
    PROCESS_INFORMATION pi{};
    std::vector<wchar_t> cmdBuf(cmd.begin(), cmd.end()); cmdBuf.push_back(L'\0');

    if (!g_stopping.load() && !psExe.empty() &&
        CreateProcessW(psExe.c_str(), cmdBuf.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        ULONGLONG startWait = GetTickCount64();
        bool finished = false;
        while (!g_stopping.load()) {
            DWORD wr = WaitForSingleObject(pi.hProcess, 50);
            if (wr == WAIT_OBJECT_0) { finished = true; break; }
            if ((GetTickCount64() - startWait) >= 10000ULL) break;
        }
        DWORD exitCode = 1;
        bool psOk = false;
        if (!finished) {
            TerminateProcess(pi.hProcess, 1);
            WaitForSingleObject(pi.hProcess, 1000);
        } else {
            psOk = (GetExitCodeProcess(pi.hProcess, &exitCode) && exitCode == 0);
        }
        CloseHandle(pi.hProcess); CloseHandle(pi.hThread);
        HANDLE hFile = psOk ? CreateFileW(txtPath.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr) : INVALID_HANDLE_VALUE;
        if (hFile != INVALID_HANDLE_VALUE) {
            DWORD sz = GetFileSize(hFile, nullptr);
            if (sz > 2 && sz < 2 * 1024 * 1024) {
                std::vector<BYTE> buf(sz); DWORD read = 0;
                if (ReadFile(hFile, buf.data(), sz, &read, nullptr) && read >= 2) {
                    const wchar_t* wptr = reinterpret_cast<const wchar_t*>(buf.data());
                    size_t wlen = read / sizeof(wchar_t);
                    if (wlen > 0 && wptr[0] == 0xFEFF) { wptr++; wlen--; }
                    std::wstring raw(wptr, wlen);
                    size_t pos = 0;
                    bool lineFirst = true;
                    bool sawEofSentinel = false;
                    while (pos < raw.size()) {
                        size_t eol = raw.find(L'\n', pos);
                        if (eol == std::wstring::npos) eol = raw.size();
                        std::wstring line = raw.substr(pos, eol - pos);
                        if (!line.empty() && line.back() == L'\r') line.pop_back();
                        pos = (eol < raw.size()) ? (eol + 1) : raw.size();
                        if (line.empty()) continue;
                        if (line == L"===WH_OCR_EOF===") {
                            sawEofSentinel = true;
                            break;
                        }
                        if (line == L"---NL---") {
                            if (!payload->fullText.empty()) payload->fullText += (p->removeLineBreaks ? L" " : L"\r\n");
                            lineFirst = true;
                            continue;
                        }
                        size_t p1 = line.find(L'|');
                        size_t p2 = (p1 != std::wstring::npos) ? line.find(L'|', p1 + 1) : std::wstring::npos;
                        size_t p3 = (p2 != std::wstring::npos) ? line.find(L'|', p2 + 1) : std::wstring::npos;
                        size_t p4 = (p3 != std::wstring::npos) ? line.find(L'|', p3 + 1) : std::wstring::npos;
                        if (p4 != std::wstring::npos) {
                            float wx = static_cast<float>(_wtoi(line.substr(0, p1).c_str())) + p->originX;
                            float wy = static_cast<float>(_wtoi(line.substr(p1 + 1, p2 - p1 - 1).c_str())) + p->originY;
                            float ww = static_cast<float>(_wtoi(line.substr(p2 + 1, p3 - p2 - 1).c_str()));
                            float wh = static_cast<float>(_wtoi(line.substr(p3 + 1, p4 - p3 - 1).c_str()));
                            std::wstring wtxt = line.substr(p4 + 1);
                            if (!wtxt.empty() && ww > 1.0f && wh > 1.0f) {
                                OcrWordBox wb;
                                wb.rect = D2D1::RectF(wx, wy, wx + ww, wy + wh);
                                wb.text = wtxt;
                                wb.sensitive = IsSensitiveOcrToken(wtxt);
                                payload->words.push_back(std::move(wb));
                                if (!lineFirst) payload->fullText.push_back(L' ');
                                payload->fullText += wtxt;
                                lineFirst = false;
                            }
                        }
                    }
                    if (sawEofSentinel) {
                        MergeAdjacentSensitiveOcrWords(payload);
                        g_diag.ocrFallbackOk.fetch_add(1, std::memory_order_relaxed);
                        if (!payload->fullText.empty()) {
                            extracted = true;
                        } else if (p->captureScreenInWorker) {
                            extracted = true;
                        }
                    } else {
                        payload->fullText.clear();
                        payload->words.clear();
                    }
                }
            }
            CloseHandle(hFile);
        }
    }
    DeleteFileW(txtPath.c_str());
        }
        if (!p->pngPath.empty()) DeleteFileW(p->pngPath.c_str());
        if (SUCCEEDED(fbCoHr)) CoUninitialize();
    }
    if (!extracted) g_diag.ocrFailures.fetch_add(1, std::memory_order_relaxed);
    if (!g_stopping.load()) {
        if (!PostToHostWnd(WM_APP_OCR_DONE, extracted ? 1 : 0, reinterpret_cast<LPARAM>(payload))) {
            delete payload;
        }
    } else {
        delete payload;
    }
    return 0;
}


// ============================================================================
// Native Screen Recorder (DXGI / GDI + Media Foundation H.264 MP4 + WASAPI)
// ============================================================================

class NativeScreenRecorder {
public:
    // F04/F05: Immutable per-session ownership so Start/Stop races can never mutate fields in use by a worker.
    struct RecSession {
        std::atomic<bool> running{ true };
        std::atomic<bool> paused{ false };
        std::atomic<bool> muteMic{ false };
        std::atomic<bool> muteSys{ false };
        std::atomic<bool> discardOnStop{ false };
        std::atomic<double> elapsedSec{ 0.0 };
        std::atomic<bool> initOk{ false };
        std::atomic<HRESULT> initHr{ S_OK };
        HANDLE initDoneEvent = nullptr;
        uint64_t sessionGen = 0;
        bool notifyHostOnInit = false;

        RECT srcRect{};      // F25: Exact user-requested crop bounds (never expanded beyond selection)
        int srcW = 0;
        int srcH = 0;
        int encW = 0;        // H.264 encoded even dimensions >= 16 (black-padded when srcW/srcH < 16)
        int encH = 0;
        std::wstring outputPath;
        std::wstring preferredMicName;

        struct OverlaySnap {
            bool privacyBlurEnabled = false;
            bool failClosedVeil = false;
            BlurMode blurMode = BlurMode::Gaussian;
            int blurIntensity = 4;
            std::vector<RECT> privacyBoxes;
            std::vector<LaserPoint> laserTrail;
            bool isLaserDown = false;
            float laserStrokeWidth = 3.0f;
            float dpiScale = 1.0f;
            int laserFadeMs = 900;
        };
        std::mutex overlayMtx;
        OverlaySnap overlaySnap;

        ~RecSession() {
            if (initDoneEvent) { CloseHandle(initDoneEvent); initDoneEvent = nullptr; }
        }
    };

    std::atomic<bool> running{ false };
    std::atomic<double> elapsedSec{ 0.0 };

private:
    // N12: Encapsulated control flags so callers MUST use SetPaused/SetMuteMic/SetMuteSys
    std::atomic<bool> paused{ false };
    std::atomic<bool> muteMic{ false };
    std::atomic<bool> muteSys{ false };
    std::atomic<bool> discardOnStop{ false };
    std::mutex stopMtx;      // N01: Serializes concurrent Start/Stop waits to prevent handle use-after-close
    std::mutex lifecycleMtx;
    HANDLE workerThread = nullptr;
    std::shared_ptr<RecSession> activeSession;

public:
    bool IsRunning() const { return running.load(std::memory_order_acquire); }
    bool IsPaused() const { return paused.load(); }

    void SetPaused(bool p) {
        paused.store(p);
        std::lock_guard<std::mutex> lk(lifecycleMtx);
        if (activeSession) activeSession->paused.store(p);
    }
    void SetMuteMic(bool m) {
        muteMic.store(m);
        std::lock_guard<std::mutex> lk(lifecycleMtx);
        if (activeSession) activeSession->muteMic.store(m);
    }
    void SetMuteSys(bool m) {
        muteSys.store(m);
        std::lock_guard<std::mutex> lk(lifecycleMtx);
        if (activeSession) activeSession->muteSys.store(m);
    }
    void UpdateOverlayComposite(bool privacyBlur, bool failClosedVeil, BlurMode bMode, int bIntensity,
                                const std::vector<RECT>& boxes, const std::vector<LaserPoint>& trail,
                                bool laserDown, float laserStrokeW, float dpiSc, int fadeMs) {
        std::shared_ptr<RecSession> sess;
        {
            std::lock_guard<std::mutex> lk(lifecycleMtx);
            sess = activeSession;
        }
        if (!sess) return;
        std::lock_guard<std::mutex> olk(sess->overlayMtx);
        sess->overlaySnap.privacyBlurEnabled = privacyBlur;
        sess->overlaySnap.failClosedVeil = failClosedVeil;
        sess->overlaySnap.blurMode = bMode;
        sess->overlaySnap.blurIntensity = bIntensity;
        sess->overlaySnap.privacyBoxes = boxes;
        sess->overlaySnap.laserTrail = trail;
        sess->overlaySnap.isLaserDown = laserDown;
        sess->overlaySnap.laserStrokeWidth = laserStrokeW;
        sess->overlaySnap.dpiScale = dpiSc;
        sess->overlaySnap.laserFadeMs = fadeMs;
    }

    bool Start(const RECT& region, const std::wstring& outFile, bool startMuteMic, bool startMuteSys, const std::wstring& micName = L"") {
        return StartInternal(region, outFile, startMuteMic, startMuteSys, micName, false, 0);
    }

private:
    bool StartInternal(const RECT& region, const std::wstring& outFile, bool startMuteMic, bool startMuteSys, const std::wstring& micName, bool asyncNotify, uint64_t sessionGen) {
        // Never flip discardOnStop=true on an in-flight recording that FinalizeRecWorkerProc is saving.
        Stop(false);
        std::unique_lock<std::mutex> lk(lifecycleMtx);
        // F25 + F26: Preserve exact user crop (srcW x srcH); pad internally to even >= 16 for H.264 without reading outside selection!
        int rawW = std::max(1, static_cast<int>(region.right - region.left));
        int rawH = std::max(1, static_cast<int>(region.bottom - region.top));
        int encW = std::max(16, (rawW + 1) & ~1);
        int encH = std::max(16, (rawH + 1) & ~1);
        size_t checkBytes = 0;
        if (!CheckedImageBytes(encW, encH, 4, checkBytes)) {
            Wh_Log(L"[F26] Recording dimensions rejected: %dx%d", encW, encH);
            return false;
        }
        auto sess = std::make_shared<RecSession>();
        sess->srcRect = { region.left, region.top, region.left + rawW, region.top + rawH };
        sess->srcW = rawW;
        sess->srcH = rawH;
        sess->encW = encW;
        sess->encH = encH;
        sess->outputPath = outFile;
        sess->preferredMicName = micName;
        sess->muteMic.store(startMuteMic);
        sess->muteSys.store(startMuteSys);
        sess->paused.store(false);
        sess->discardOnStop.store(false);
        sess->elapsedSec.store(0.0);
        sess->notifyHostOnInit = asyncNotify;
        sess->sessionGen = sessionGen;
        sess->initDoneEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!sess->initDoneEvent) return false;

        muteMic.store(startMuteMic);
        muteSys.store(startMuteSys);
        paused.store(false);
        discardOnStop.store(false);
        elapsedSec.store(0.0);
        running.store(true);
        activeSession = sess;

        struct ThreadStartArg {
            NativeScreenRecorder* owner;
            std::shared_ptr<RecSession> session;
            static DWORD WINAPI Entry(LPVOID lp) {
                std::unique_ptr<ThreadStartArg> a(static_cast<ThreadStartArg*>(lp));
                return RecorderThreadProc(a->owner, a->session);
            }
        };
        auto* arg = new ThreadStartArg{ this, sess };
        workerThread = CreateThread(nullptr, 0, &ThreadStartArg::Entry, arg, 0, nullptr);
        if (!workerThread) {
            delete arg;
            activeSession.reset();
            running.store(false);
            return false;
        }
        HANDLE waitInit = sess->initDoneEvent;
        lk.unlock();
        if (asyncNotify) return true;

        // F05: Confirm Media Foundation + SinkWriter + GDI setup succeeded before reporting Start() == true!
        DWORD wr = WaitForSingleObject(waitInit, 4500);
        if (wr != WAIT_OBJECT_0 || !sess->initOk.load()) {
            Wh_Log(L"[F05] Recorder init failed (wait=%lu, hr=0x%08lX)", wr, static_cast<unsigned long>(sess->initHr.load()));
            Stop(true);
            return false;
        }
        return true;
    }

public:
    // N14: Non-blocking asynchronous recorder startup (posts WM_APP_REC_INIT_DONE to host window; zero UI thread stall!)
    bool StartAsync(const RECT& region, const std::wstring& outFile, bool startMuteMic, bool startMuteSys, const std::wstring& micName, uint64_t sessionGen) {
        return StartInternal(region, outFile, startMuteMic, startMuteSys, micName, true, sessionGen);
    }

    void Stop(bool discard = false) {
        // F04 + N01: Serialize Stop() via stopMtx so concurrent callers never wait on a closed handle.
        {
            std::lock_guard<std::mutex> lk(lifecycleMtx);
            if (discard) discardOnStop.store(true);
            running.store(false);
            if (activeSession) {
                if (discard) activeSession->discardOnStop.store(true);
                activeSession->running.store(false);
            }
        }
        std::lock_guard<std::mutex> stopLk(stopMtx);
        HANDLE hToWait = nullptr;
        {
            std::lock_guard<std::mutex> lk(lifecycleMtx);
            hToWait = workerThread;
            if (!hToWait) {
                activeSession.reset();
                return;
            }
        }
        DWORD wr = WaitForSingleObject(hToWait, 5000);
        if (wr == WAIT_TIMEOUT) {
            Wh_Log(L"[F04/N01] Recorder worker exceeded 5s finalize wait; waiting deterministically for exit...");
            WaitForSingleObject(hToWait, INFINITE);
        }
        {
            std::lock_guard<std::mutex> lk(lifecycleMtx);
            if (workerThread == hToWait) {
                CloseHandle(workerThread);
                workerThread = nullptr;
            }
            activeSession.reset();
        }
    }

private:
    struct WasapiCapture {
        IMMDevice* dev = nullptr;
        IAudioClient* client = nullptr;
        IAudioCaptureClient* cap = nullptr;
        WAVEFORMATEX* wfx = nullptr;
        bool active = false;
        // N11/N28: Fixed-capacity circular buffer (O(1) push/pop, zero per-packet vector::erase shifts)
        struct AudioRingFifo {
            static constexpr size_t kCap = 96000; // 1.0s stereo at 48kHz
            std::vector<float> buf;
            size_t head = 0;
            size_t count = 0;
            AudioRingFifo() : buf(kCap, 0.0f) {}
            size_t size() const { return count; }
            bool empty() const { return count == 0; }
            void clear() { head = 0; count = 0; }
            void push(float v) {
                if (count == kCap) {
                    head = (head + 1) % kCap;
                    --count;
                }
                buf[(head + count) % kCap] = v;
                ++count;
            }
            void pushSilence(size_t n) {
                if (n >= kCap) {
                    std::fill(buf.begin(), buf.end(), 0.0f);
                    head = 0; count = kCap;
                    return;
                }
                for (size_t i = 0; i < n; ++i) push(0.0f);
            }
            void trimToMax(size_t maxFloats) {
                if (count > maxFloats) {
                    size_t drop = count - maxFloats;
                    head = (head + drop) % kCap;
                    count = maxFloats;
                }
            }
            void popMixInto(std::vector<float>& outStereo, size_t stereoSamples) {
                size_t avail = std::min(count, stereoSamples);
                for (size_t i = 0; i < avail; ++i) {
                    outStereo[i] += buf[(head + i) % kCap];
                }
                head = (head + avail) % kCap;
                count -= avail;
            }
        } fifo;

        bool Init(bool loopback, const std::wstring& preferredDeviceName = L"") {
            Shutdown();
            IMMDeviceEnumerator* en = nullptr;
            if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL, IID_PPV_ARGS(&en))) || !en) return false;
            HRESULT hr = E_FAIL;
            if (!loopback && !preferredDeviceName.empty()) {
                IMMDeviceCollection* col = nullptr;
                if (SUCCEEDED(en->EnumAudioEndpoints(eCapture, DEVICE_STATE_ACTIVE, &col)) && col) {
                    UINT cnt = 0; col->GetCount(&cnt);
                    std::wstring wantLow = preferredDeviceName;
                    for (wchar_t& c : wantLow) if (c >= L'A' && c <= L'Z') c = static_cast<wchar_t>(c - L'A' + L'a');
                    for (UINT i = 0; i < cnt; ++i) {
                        IMMDevice* cand = nullptr;
                        if (SUCCEEDED(col->Item(i, &cand)) && cand) {
                            IPropertyStore* ps = nullptr;
                            if (SUCCEEDED(cand->OpenPropertyStore(STGM_READ, &ps)) && ps) {
                                // Inline PKEY_Device_FriendlyName ({a45c254e-df1c-4efd-8020-67d146a850e0}, pid 14) avoids missing DevPKey header/propsys link.
                                static constexpr PROPERTYKEY kPkeyDeviceFriendlyName = { { 0xa45c254e, 0xdf1c, 0x4efd, { 0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0 } }, 14 };
                                PROPVARIANT pv{}; PropVariantInit(&pv);
                                if (SUCCEEDED(ps->GetValue(kPkeyDeviceFriendlyName, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) {
                                    std::wstring nm = pv.pwszVal;
                                    for (wchar_t& c : nm) if (c >= L'A' && c <= L'Z') c = static_cast<wchar_t>(c - L'A' + L'a');
                                    if (nm.find(wantLow) != std::wstring::npos) { dev = cand; dev->AddRef(); hr = S_OK; }
                                }
                                PropVariantClear(&pv);
                                ps->Release();
                            }
                            cand->Release();
                            if (SUCCEEDED(hr)) break;
                        }
                    }
                    col->Release();
                }
            }
            if (!dev) {
                hr = en->GetDefaultAudioEndpoint(loopback ? eRender : eCapture, eConsole, &dev);
            }
            en->Release();
            if (FAILED(hr) || !dev) return false;
            if (FAILED(dev->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&client))) || !client) { Shutdown(); return false; }
            if (FAILED(client->GetMixFormat(&wfx)) || !wfx) { Shutdown(); return false; }
            DWORD flags = loopback ? AUDCLNT_STREAMFLAGS_LOOPBACK : 0;
            if (FAILED(client->Initialize(AUDCLNT_SHAREMODE_SHARED, flags, 2000000, 0, wfx, nullptr))) { Shutdown(); return false; }
            if (FAILED(client->GetService(__uuidof(IAudioCaptureClient), reinterpret_cast<void**>(&cap))) || !cap) { Shutdown(); return false; }
            if (FAILED(client->Start())) { Shutdown(); return false; }
            active = true;
            return true;
        }

        // F09 + F10: Handle AUDCLNT_BUFFERFLAGS_SILENT even when data==nullptr, support 8/16/24/32 PCM + 32/64 float,
        // and perform proper ITU-R BS.775 multi-channel to stereo downmix.
        static float ReadChannelSample(const BYTE* framePtr, int chIdx, bool isFloat32, bool isFloat64, int bitsPerSample) {
            if (isFloat32) {
                float v = 0.0f;
                memcpy(&v, framePtr + chIdx * 4, 4);
                return std::isfinite(v) ? v : 0.0f;
            }
            if (isFloat64) {
                double v = 0.0;
                memcpy(&v, framePtr + chIdx * 8, 8);
                return std::isfinite(v) ? static_cast<float>(v) : 0.0f;
            }
            if (bitsPerSample == 32) {
                int32_t v = 0;
                memcpy(&v, framePtr + chIdx * 4, 4);
                return static_cast<float>(v) / 2147483648.0f;
            }
            if (bitsPerSample == 24) {
                const BYTE* p = framePtr + chIdx * 3;
                uint32_t u24 = static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) | (static_cast<uint32_t>(p[2]) << 16);
                int32_t v = (u24 & 0x00800000U) ? static_cast<int32_t>(u24 | 0xFF000000U) : static_cast<int32_t>(u24);
                return static_cast<float>(v) / 8388608.0f;
            }
            if (bitsPerSample == 16) {
                int16_t v = 0;
                memcpy(&v, framePtr + chIdx * 2, 2);
                return static_cast<float>(v) / 32768.0f;
            }
            if (bitsPerSample == 8) {
                return (static_cast<float>(framePtr[chIdx]) - 128.0f) / 128.0f;
            }
            return 0.0f;
        }

        void DrainToFifo(bool muted, UINT32 targetSampleRate = 48000) {
            if (!active || !cap || !wfx) return;
            UINT32 pkt = 0;
            while (SUCCEEDED(cap->GetNextPacketSize(&pkt)) && pkt > 0) {
                BYTE* data = nullptr; UINT32 frames = 0; DWORD flags = 0;
                if (FAILED(cap->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) break;
                g_diag.recAudioPackets.fetch_add(1, std::memory_order_relaxed);
                if (frames > 0) {
                    UINT32 srcRate = wfx->nSamplesPerSec ? wfx->nSamplesPerSec : targetSampleRate;
                    UINT32 outFrames = (srcRate == targetSampleRate || targetSampleRate == 0)
                        ? frames
                        : std::max<UINT32>(1, static_cast<UINT32>(std::round(static_cast<double>(frames) * targetSampleRate / srcRate)));
                    bool isSilent = muted || ((flags & AUDCLNT_BUFFERFLAGS_SILENT) != 0) || (data == nullptr);
                    if (isSilent) {
                        g_diag.recAudioSilentPackets.fetch_add(1, std::memory_order_relaxed);
                        fifo.pushSilence(static_cast<size_t>(outFrames) * 2);
                    } else {
                        static constexpr GUID kSubFormatFloat = { 0x00000003, 0x0000, 0x0010, { 0x80, 0x00, 0x00, 0xAA, 0x00, 0x38, 0x9B, 0x71 } };
                        static constexpr GUID kSubFormatPcm   = { 0x00000001, 0x0000, 0x0010, { 0x80, 0x00, 0x00, 0xAA, 0x00, 0x38, 0x9B, 0x71 } };
                        int ch = std::max<int>(1, wfx->nChannels);
                        int bps = wfx->wBitsPerSample;
                        int bytesPerSample = std::max(1, bps / 8);
                        size_t frameStride = wfx->nBlockAlign ? static_cast<size_t>(wfx->nBlockAlign) : static_cast<size_t>(ch * bytesPerSample);
                        bool isFloat32 = (wfx->wFormatTag == WAVE_FORMAT_IEEE_FLOAT && bps == 32);
                        bool isFloat64 = (wfx->wFormatTag == WAVE_FORMAT_IEEE_FLOAT && bps == 64);
                        bool isPcm = (wfx->wFormatTag == WAVE_FORMAT_PCM);
                        DWORD chMask = 0;
                        if (wfx->wFormatTag == WAVE_FORMAT_EXTENSIBLE && wfx->cbSize >= 22) {
                            const auto* wfxe = reinterpret_cast<const WAVEFORMATEXTENSIBLE*>(wfx);
                            chMask = wfxe->dwChannelMask;
                            if (IsEqualGUID(wfxe->SubFormat, kSubFormatFloat)) {
                                isFloat32 = (bps == 32);
                                isFloat64 = (bps == 64);
                            } else if (IsEqualGUID(wfxe->SubFormat, kSubFormatPcm)) {
                                isPcm = true;
                            }
                        }
                        bool strideOk = frameStride >= static_cast<size_t>(ch) * static_cast<size_t>(bytesPerSample);
                        bool formatSupported = strideOk && (isFloat32 || isFloat64 || (isPcm && (bps == 8 || bps == 16 || bps == 24 || bps == 32)));
                        auto sampleAt = [&](UINT32 idx, float& l, float& r) {
                            if (!formatSupported) { l = r = 0.0f; return; }
                            idx = std::min(idx, frames - 1);
                            const BYTE* fptr = data + static_cast<size_t>(idx) * frameStride;
                            if (ch == 1) {
                                l = r = ReadChannelSample(fptr, 0, isFloat32, isFloat64, bps);
                            } else if (ch == 2) {
                                l = ReadChannelSample(fptr, 0, isFloat32, isFloat64, bps);
                                r = ReadChannelSample(fptr, 1, isFloat32, isFloat64, bps);
                            } else {
                                // F10 + N12: Speaker-mask-aware ITU-R BS.775 multi-channel downmix (5.1, 7.1, quad, extensible)
                                float sumL = 0.0f, sumR = 0.0f;
                                if (chMask != 0) {
                                    int mappedCh = 0;
                                    for (int bit = 0; bit < 32 && mappedCh < ch; ++bit) {
                                        DWORD spk = (1UL << bit);
                                        if ((chMask & spk) == 0) continue;
                                        float s = ReadChannelSample(fptr, mappedCh++, isFloat32, isFloat64, bps);
                                        switch (spk) {
                                            case 0x00000001UL: sumL += s; break;                   // SPEAKER_FRONT_LEFT
                                            case 0x00000002UL: sumR += s; break;                   // SPEAKER_FRONT_RIGHT
                                            case 0x00000004UL: sumL += 0.7071f * s; sumR += 0.7071f * s; break; // FRONT_CENTER
                                            case 0x00000008UL: break;                              // LFE (omitted per BS.775)
                                            case 0x00000010UL: sumL += 0.7071f * s; break;         // BACK_LEFT
                                            case 0x00000020UL: sumR += 0.7071f * s; break;         // BACK_RIGHT
                                            case 0x00000040UL: sumL += 0.85f * s; sumR += 0.25f * s; break; // FRONT_LEFT_OF_CENTER
                                            case 0x00000080UL: sumL += 0.25f * s; sumR += 0.85f * s; break; // FRONT_RIGHT_OF_CENTER
                                            case 0x00000100UL: sumL += 0.5f * s; sumR += 0.5f * s; break;   // BACK_CENTER
                                            case 0x00000200UL: sumL += 0.7071f * s; break;         // SIDE_LEFT
                                            case 0x00000400UL: sumR += 0.7071f * s; break;         // SIDE_RIGHT
                                            default:           sumL += 0.5f * s; sumR += 0.5f * s; break;
                                        }
                                    }
                                    float norm = 1.0f / std::sqrt(std::max(2.0f, static_cast<float>(ch) * 0.5f));
                                    sumL *= norm;
                                    sumR *= norm;
                                } else {
                                    sumL = ReadChannelSample(fptr, 0, isFloat32, isFloat64, bps);
                                    sumR = ReadChannelSample(fptr, 1, isFloat32, isFloat64, bps);
                                    for (int c = 2; c < ch; ++c) {
                                        float s = ReadChannelSample(fptr, c, isFloat32, isFloat64, bps);
                                        if ((c & 1) == 0) sumL += 0.7071f * s;
                                        else sumR += 0.7071f * s;
                                    }
                                    float norm = 1.0f / std::sqrt(static_cast<float>(ch) * 0.5f);
                                    sumL *= norm;
                                    sumR *= norm;
                                }
                                l = std::clamp(sumL, -1.0f, 1.0f);
                                r = std::clamp(sumR, -1.0f, 1.0f);
                            }
                        };
                        for (UINT32 i = 0; i < outFrames; ++i) {
                            float l = 0.0f, r = 0.0f;
                            if (srcRate == targetSampleRate || outFrames == 1) {
                                sampleAt(i, l, r);
                            } else {
                                double srcPos = static_cast<double>(i) * (frames - 1) / static_cast<double>(outFrames - 1);
                                UINT32 i0 = static_cast<UINT32>(srcPos);
                                float frac = static_cast<float>(srcPos - i0);
                                float l0 = 0.0f, r0 = 0.0f, l1 = 0.0f, r1 = 0.0f;
                                sampleAt(i0, l0, r0);
                                sampleAt(i0 + 1, l1, r1);
                                l = l0 + (l1 - l0) * frac;
                                r = r0 + (r1 - r0) * frac;
                            }
                            fifo.push(l);
                            fifo.push(r);
                        }
                    }
                    size_t maxFloats = static_cast<size_t>(targetSampleRate / 4) * 2;
                    fifo.trimToMax(maxFloats);
                }
                cap->ReleaseBuffer(frames);
            }
        }

        void PopMixInto(std::vector<float>& outStereo, size_t stereoSamples) {
            fifo.popMixInto(outStereo, stereoSamples);
        }

        void Shutdown() {
            active = false;
            fifo.clear();
            if (client) client->Stop();
            if (wfx) { CoTaskMemFree(wfx); wfx = nullptr; }
            SafeRelease(&cap); SafeRelease(&client); SafeRelease(&dev);
        }
    };

    // F08: Cursor hotspot cache avoids repeated GetIconInfo + GDI HBITMAP create/delete 30x/sec
    struct CursorHotspotEntry {
        HCURSOR hCursor = nullptr;
        int hotX = 0;
        int hotY = 0;
    };

    static DWORD WINAPI RecorderThreadProc(NativeScreenRecorder* owner, const std::shared_ptr<RecSession>& sess) {
        HRESULT coHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
        bool coInited = SUCCEEDED(coHr);
        bool coReady = coInited || (coHr == RPC_E_CHANGED_MODE);
        HRESULT mfHr = coReady ? MFStartup(MF_VERSION) : coHr;
        bool mfStarted = SUCCEEDED(mfHr);

        int w = sess->encW;
        int h = sess->encH;
        int srcW = sess->srcW;
        int srcH = sess->srcH;
        size_t frameBytesSz = 0;
        if (!CheckedImageBytes(w, h, 4, frameBytesSz)) {
            sess->initHr.store(E_INVALIDARG);
            sess->running.store(false);
            if (owner) {
                std::lock_guard<std::mutex> lk(owner->lifecycleMtx);
                if (owner->activeSession == sess) owner->running.store(false, std::memory_order_release);
            }
            if (sess->initDoneEvent) SetEvent(sess->initDoneEvent);
            if (sess->notifyHostOnInit && !g_stopping.load()) {
                PostToHostWnd(WM_APP_REC_INIT_DONE, 0, static_cast<LPARAM>(sess->sessionGen));
            }
            if (mfStarted) MFShutdown();
            if (coInited) CoUninitialize();
            return 1;
        }
        DWORD frameBytes = static_cast<DWORD>(frameBytesSz);

        constexpr UINT32 kFps = 30;
        constexpr LONGLONG kFrameDur = 10000000LL / kFps;
        IMFSinkWriter* writer = nullptr;
        DWORD videoStream = 0, audioStream = 0;
        bool hasAudioStream = false;
        HRESULT lastHr = mfHr;

        IMFAttributes* attrs = nullptr;
        if (mfStarted && SUCCEEDED(lastHr = MFCreateAttributes(&attrs, 2)) && attrs) {
            attrs->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, TRUE);
            attrs->SetUINT32(MF_SINK_WRITER_DISABLE_THROTTLING, TRUE);
            lastHr = MFCreateSinkWriterFromURL(sess->outputPath.c_str(), nullptr, attrs, &writer);
            if (FAILED(lastHr) || !writer) {
                attrs->SetUINT32(MF_READWRITE_ENABLE_HARDWARE_TRANSFORMS, FALSE);
                lastHr = MFCreateSinkWriterFromURL(sess->outputPath.c_str(), nullptr, attrs, &writer);
            }
            attrs->Release();
        }

        WasapiCapture sysCap, micCap;
        bool pipelineReady = false;
        HDC screenDC = nullptr;
        HDC memDC = nullptr;
        HBITMAP dib = nullptr;
        HGDIOBJ oldBmp = nullptr;
        void* bits = nullptr;
        UINT32 sampleRate = 48000;

        if (writer) {
            bool videoStreamOk = false;
            IMFMediaType* mtOut = nullptr;
            if (SUCCEEDED(lastHr = MFCreateMediaType(&mtOut)) && mtOut) {
                if (SUCCEEDED(lastHr = mtOut->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video)) &&
                    SUCCEEDED(lastHr = mtOut->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_H264)) &&
                    SUCCEEDED(lastHr = mtOut->SetUINT32(MF_MT_AVG_BITRATE, 6000000)) &&
                    SUCCEEDED(lastHr = mtOut->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive)) &&
                    SUCCEEDED(lastHr = MFSetAttributeSize(mtOut, MF_MT_FRAME_SIZE, static_cast<UINT32>(w), static_cast<UINT32>(h))) &&
                    SUCCEEDED(lastHr = MFSetAttributeRatio(mtOut, MF_MT_FRAME_RATE, kFps, 1)) &&
                    SUCCEEDED(lastHr = MFSetAttributeRatio(mtOut, MF_MT_PIXEL_ASPECT_RATIO, 1, 1)) &&
                    SUCCEEDED(lastHr = writer->AddStream(mtOut, &videoStream))) {
                    videoStreamOk = true;
                }
                mtOut->Release();
            }
            IMFMediaType* mtIn = nullptr;
            if (videoStreamOk && SUCCEEDED(lastHr = MFCreateMediaType(&mtIn)) && mtIn) {
                if (FAILED(lastHr = mtIn->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video)) ||
                    FAILED(lastHr = mtIn->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_RGB32)) ||
                    FAILED(lastHr = mtIn->SetUINT32(MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive)) ||
                    FAILED(lastHr = MFSetAttributeSize(mtIn, MF_MT_FRAME_SIZE, static_cast<UINT32>(w), static_cast<UINT32>(h))) ||
                    FAILED(lastHr = MFSetAttributeRatio(mtIn, MF_MT_FRAME_RATE, kFps, 1)) ||
                    FAILED(lastHr = MFSetAttributeRatio(mtIn, MF_MT_PIXEL_ASPECT_RATIO, 1, 1)) ||
                    FAILED(lastHr = writer->SetInputMediaType(videoStream, mtIn, nullptr))) {
                    videoStreamOk = false;
                }
                mtIn->Release();
            } else {
                videoStreamOk = false;
            }

            if (videoStreamOk) {
                bool sysOk = sysCap.Init(true);
                bool micOk = micCap.Init(false, sess->preferredMicName);
                sampleRate = (sysOk && sysCap.wfx) ? sysCap.wfx->nSamplesPerSec : ((micOk && micCap.wfx) ? micCap.wfx->nSamplesPerSec : 48000);
                if (sampleRate != 44100 && sampleRate != 48000) sampleRate = 48000;
                if (sysOk || micOk) {
                    IMFMediaType* aOut = nullptr; IMFMediaType* aIn = nullptr;
                    if (SUCCEEDED(MFCreateMediaType(&aOut)) && SUCCEEDED(MFCreateMediaType(&aIn))) {
                        if (SUCCEEDED(aOut->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio)) &&
                            SUCCEEDED(aOut->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_AAC)) &&
                            SUCCEEDED(aOut->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16)) &&
                            SUCCEEDED(aOut->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, sampleRate)) &&
                            SUCCEEDED(aOut->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, 2)) &&
                            SUCCEEDED(aOut->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, 16000)) &&
                            SUCCEEDED(aIn->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio)) &&
                            SUCCEEDED(aIn->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM)) &&
                            SUCCEEDED(aIn->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16)) &&
                            SUCCEEDED(aIn->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, sampleRate)) &&
                            SUCCEEDED(aIn->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, 2)) &&
                            SUCCEEDED(aIn->SetUINT32(MF_MT_AUDIO_BLOCK_ALIGNMENT, 4)) &&
                            SUCCEEDED(aIn->SetUINT32(MF_MT_AUDIO_AVG_BYTES_PER_SECOND, sampleRate * 4)) &&
                            SUCCEEDED(writer->AddStream(aOut, &audioStream)) &&
                            SUCCEEDED(writer->SetInputMediaType(audioStream, aIn, nullptr))) {
                            hasAudioStream = true;
                        }
                    }
                    SafeRelease(&aOut); SafeRelease(&aIn);
                }

                // F06: Validate GDI capture setup BEFORE BeginWriting() and BEFORE signaling initOk!
                screenDC = GetDC(nullptr);
                memDC = screenDC ? CreateCompatibleDC(screenDC) : nullptr;
                BITMAPINFO bmi{}; bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bmi.bmiHeader.biWidth = w; bmi.bmiHeader.biHeight = h; // bottom-up matches MFVideoFormat_RGB32
                bmi.bmiHeader.biPlanes = 1; bmi.bmiHeader.biBitCount = 32; bmi.bmiHeader.biCompression = BI_RGB;
                dib = memDC ? CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
                oldBmp = (memDC && dib) ? SelectObject(memDC, dib) : nullptr;
                bool gdiOk = (screenDC && memDC && dib && bits && oldBmp && oldBmp != HGDI_ERROR);
                if (gdiOk) {
                    memset(bits, 0, frameBytes); // F25: Pre-zero black border for padded small selections
                    if (SUCCEEDED(lastHr = writer->BeginWriting())) {
                        pipelineReady = true;
                    }
                } else {
                    lastHr = E_OUTOFMEMORY;
                }
            }
        }

        // F05 + N14: Signal startup handshake immediately (async post to host UI thread if non-blocking StartAsync)
        sess->initOk.store(pipelineReady);
        sess->initHr.store(lastHr);
        g_diag.lastRecHr.store(lastHr, std::memory_order_relaxed);
        if (sess->initDoneEvent) SetEvent(sess->initDoneEvent);
        if (sess->notifyHostOnInit && !g_stopping.load()) {
            PostToHostWnd(WM_APP_REC_INIT_DONE, pipelineReady ? 1 : 0, static_cast<LPARAM>(sess->sessionGen));
        }

        if (pipelineReady) {
            std::vector<CursorHotspotEntry> cursorCache;
            cursorCache.reserve(16);

            LONGLONG videoPts = 0, lastVideoPts = -1, audioPts = 0;
            double recStartSec = g_clock.NowSec();
            double pausedAccumSec = 0.0;
            double pauseStartSec = 0.0;
            bool wasPaused = false;
            int consecutiveWriteFails = 0;
            bool abortedByWriteError = false;
            uint64_t loopIter = 0;
            bool backpressureActive = false;
            int bpStatsFailCount = 0;
            ULONGLONG bpEnteredMs = 0;
            std::vector<float> mixBuf;
            std::vector<uint32_t> blurTmp1, blurTmp2;

            while (sess->running.load() && !g_stopping.load()) {
                double now = g_clock.NowSec();
                if (sess->paused.load()) {
                    if (!wasPaused) { wasPaused = true; pauseStartSec = now; }
                    sysCap.DrainToFifo(true, sampleRate); sysCap.fifo.clear();
                    micCap.DrainToFifo(true, sampleRate); micCap.fifo.clear();
                    mixBuf.clear();
                    Sleep(25);
                    continue;
                }
                if (wasPaused) {
                    pausedAccumSec += std::max(0.0, now - pauseStartSec);
                    wasPaused = false;
                }

                // F07 + N07 + N13: Sticky hysteresis backpressure with GetStatistics failure & stall-timeout recovery
                bool dropVideoForBackpressure = false;
                if (backpressureActive || ((loopIter++ % 4) == 0)) {
                    MF_SINK_WRITER_STATISTICS stats{};
                    stats.cb = sizeof(stats);
                    if (SUCCEEDED(writer->GetStatistics(videoStream, &stats))) {
                        bpStatsFailCount = 0;
                        ULONGLONG queuedSamples = (stats.qwNumSamplesReceived > stats.qwNumSamplesEncoded)
                            ? (stats.qwNumSamplesReceived - stats.qwNumSamplesEncoded) : 0;
                        LONGLONG lag100ns = (stats.llLastTimestampReceived > stats.llLastTimestampEncoded)
                            ? (stats.llLastTimestampReceived - stats.llLastTimestampEncoded) : 0;
                        if (!backpressureActive && (queuedSamples > 8 || lag100ns > 3000000LL)) {
                            backpressureActive = true;
                            bpEnteredMs = GetTickCount64();
                        } else if (backpressureActive && queuedSamples <= 3 && lag100ns <= 1200000LL) {
                            backpressureActive = false;
                            bpEnteredMs = 0;
                        }
                    } else if (backpressureActive && ++bpStatsFailCount >= 3) {
                        Wh_Log(L"[N13] GetStatistics failed 3x during backpressure; recovering video stream");
                        backpressureActive = false;
                        bpEnteredMs = 0;
                    }
                    if (backpressureActive && bpEnteredMs > 0 && (GetTickCount64() - bpEnteredMs) > 3000ULL) {
                        Wh_Log(L"[N13] Backpressure exceeded 3s recovery window; resuming video frames");
                        backpressureActive = false;
                        bpEnteredMs = 0;
                    }
                }
                if (backpressureActive) {
                    dropVideoForBackpressure = true;
                    g_diag.recFramesDropped.fetch_add(1, std::memory_order_relaxed);
                }

                double activeSec = std::max(0.0, (now - recStartSec) - pausedAccumSec);
                LONGLONG curPts = static_cast<LONGLONG>(activeSec * 10000000.0);
                if (lastVideoPts >= 0 && curPts <= lastVideoPts) curPts = lastVideoPts + 1;
                LONGLONG dur = (lastVideoPts >= 0) ? std::clamp<LONGLONG>(curPts - lastVideoPts, 10000LL, 5000000LL) : kFrameDur;

                if (!dropVideoForBackpressure) {
                    // F06 + F25: Copy ONLY exact user crop (srcW x srcH) and validate BitBlt() before encoding!
                    BOOL bltOk = BitBlt(memDC, 0, 0, srcW, srcH, screenDC, sess->srcRect.left, sess->srcRect.top, SRCCOPY | CAPTUREBLT);
                    if (!bltOk) {
                        g_diag.recFramesFailed.fetch_add(1, std::memory_order_relaxed);
                    } else {
                        RecSession::OverlaySnap ovSnap;
                        {
                            std::lock_guard<std::mutex> olk(sess->overlayMtx);
                            ovSnap = sess->overlaySnap;
                        }
                        uint32_t* framePx = static_cast<uint32_t*>(bits);
                        // Composite Privacy Blur directly onto captured bottom-up RGB32 frame (overlay is WDA_EXCLUDEFROMCAPTURE!)
                        if (ovSnap.privacyBlurEnabled && framePx) {
                            if (ovSnap.failClosedVeil) {
                                for (int y = 0; y < srcH; ++y) {
                                    uint32_t* row = framePx + static_cast<size_t>(h - 1 - y) * static_cast<size_t>(w);
                                    for (int x = 0; x < srcW; ++x) row[x] = 0xFF101014u;
                                }
                            } else if (!ovSnap.privacyBoxes.empty()) {
                                int bInt = std::clamp(std::max(4, ovSnap.blurIntensity), 1, 10);
                                for (const RECT& sb : ovSnap.privacyBoxes) {
                                    int x0 = std::clamp(static_cast<int>(sb.left - sess->srcRect.left) - 4, 0, srcW);
                                    int y0 = std::clamp(static_cast<int>(sb.top - sess->srcRect.top) - 3, 0, srcH);
                                    int x1 = std::clamp(static_cast<int>(sb.right - sess->srcRect.left) + 4, 0, srcW);
                                    int y1 = std::clamp(static_cast<int>(sb.bottom - sess->srcRect.top) + 3, 0, srcH);
                                    int bw = x1 - x0, bh = y1 - y0;
                                    if (bw <= 1 || bh <= 1) continue;
                                    if (ovSnap.blurMode == BlurMode::Mosaic) {
                                        int blk = std::clamp(bInt * 2 + 4, 6, 24);
                                        for (int by = y0; by < y1; by += blk) {
                                            int byEnd = std::min(y1, by + blk);
                                            for (int bx = x0; bx < x1; bx += blk) {
                                                int bxEnd = std::min(x1, bx + blk);
                                                uint32_t sr = 0, sg = 0, sbb = 0, cnt = 0;
                                                for (int py = by; py < byEnd; ++py) {
                                                    uint32_t* row = framePx + static_cast<size_t>(h - 1 - py) * static_cast<size_t>(w);
                                                    for (int px = bx; px < bxEnd; ++px) {
                                                        uint32_t c = row[px];
                                                        sbb += (c & 0xFFu); sg += ((c >> 8) & 0xFFu); sr += ((c >> 16) & 0xFFu); ++cnt;
                                                    }
                                                }
                                                uint32_t avg = cnt ? (0xFF000000u | ((sr / cnt) << 16) | ((sg / cnt) << 8) | (sbb / cnt)) : 0xFF101014u;
                                                for (int py = by; py < byEnd; ++py) {
                                                    uint32_t* row = framePx + static_cast<size_t>(h - 1 - py) * static_cast<size_t>(w);
                                                    for (int px = bx; px < bxEnd; ++px) row[px] = avg;
                                                }
                                            }
                                        }
                                    } else {
                                        int rad = std::clamp(bInt * 2 + 2, 4, 20);
                                        size_t needPx = static_cast<size_t>(bw) * static_cast<size_t>(bh);
                                        if (blurTmp1.size() < needPx) blurTmp1.resize(needPx);
                                        if (blurTmp2.size() < needPx) blurTmp2.resize(needPx);
                                        for (int ly = 0; ly < bh; ++ly) {
                                            const uint32_t* row = framePx + static_cast<size_t>(h - 1 - (y0 + ly)) * static_cast<size_t>(w) + x0;
                                            memcpy(blurTmp1.data() + static_cast<size_t>(ly) * bw, row, static_cast<size_t>(bw) * 4);
                                        }
                                        for (int pass = 0; pass < 2; ++pass) {
                                            for (int ly = 0; ly < bh; ++ly) {
                                                const uint32_t* sRow = blurTmp1.data() + static_cast<size_t>(ly) * bw;
                                                uint32_t* dRow = blurTmp2.data() + static_cast<size_t>(ly) * bw;
                                                for (int lx = 0; lx < bw; ++lx) {
                                                    int a = std::max(0, lx - rad), b = std::min(bw - 1, lx + rad);
                                                    uint32_t sr = 0, sg = 0, sbb = 0, cnt = static_cast<uint32_t>(b - a + 1);
                                                    for (int k = a; k <= b; ++k) {
                                                        uint32_t c = sRow[k];
                                                        sbb += (c & 0xFFu); sg += ((c >> 8) & 0xFFu); sr += ((c >> 16) & 0xFFu);
                                                    }
                                                    dRow[lx] = 0xFF000000u | ((sr / cnt) << 16) | ((sg / cnt) << 8) | (sbb / cnt);
                                                }
                                            }
                                            for (int lx = 0; lx < bw; ++lx) {
                                                for (int ly = 0; ly < bh; ++ly) {
                                                    int a = std::max(0, ly - rad), b = std::min(bh - 1, ly + rad);
                                                    uint32_t sr = 0, sg = 0, sbb = 0, cnt = static_cast<uint32_t>(b - a + 1);
                                                    for (int k = a; k <= b; ++k) {
                                                        uint32_t c = blurTmp2[static_cast<size_t>(k) * bw + lx];
                                                        sbb += (c & 0xFFu); sg += ((c >> 8) & 0xFFu); sr += ((c >> 16) & 0xFFu);
                                                    }
                                                    blurTmp1[static_cast<size_t>(ly) * bw + lx] = 0xFF000000u | ((sr / cnt) << 16) | ((sg / cnt) << 8) | (sbb / cnt);
                                                }
                                            }
                                        }
                                        for (int ly = 0; ly < bh; ++ly) {
                                            uint32_t* row = framePx + static_cast<size_t>(h - 1 - (y0 + ly)) * static_cast<size_t>(w) + x0;
                                            memcpy(row, blurTmp1.data() + static_cast<size_t>(ly) * bw, static_cast<size_t>(bw) * 4);
                                        }
                                    }
                                }
                            }
                        }
                        CURSORINFO ci{}; ci.cbSize = sizeof(ci);
                        if (GetCursorInfo(&ci) && (ci.flags & CURSOR_SHOWING) && ci.hCursor) {
                            int hotX = 0, hotY = 0;
                            bool foundHot = false;
                            for (const auto& ce : cursorCache) {
                                if (ce.hCursor == ci.hCursor) { hotX = ce.hotX; hotY = ce.hotY; foundHot = true; break; }
                            }
                            if (!foundHot) {
                                ICONINFO ii{};
                                if (GetIconInfo(ci.hCursor, &ii)) {
                                    hotX = static_cast<int>(ii.xHotspot);
                                    hotY = static_cast<int>(ii.yHotspot);
                                    if (ii.hbmMask) DeleteObject(ii.hbmMask);
                                    if (ii.hbmColor) DeleteObject(ii.hbmColor);
                                    if (cursorCache.size() >= 16) cursorCache.erase(cursorCache.begin());
                                    cursorCache.push_back({ ci.hCursor, hotX, hotY });
                                    foundHot = true;
                                }
                            }
                            if (foundHot) {
                                int cx = ci.ptScreenPos.x - sess->srcRect.left - hotX;
                                int cy = ci.ptScreenPos.y - sess->srcRect.top - hotY;
                                if (cx < srcW && cy < srcH) {
                                    DrawIconEx(memDC, cx, cy, ci.hCursor, 0, 0, 0, nullptr, DI_NORMAL);
                                }
                            }
                        }

                        // Composite live Crimson Laser trail directly onto captured bottom-up RGB32 frame
                        if (!ovSnap.laserTrail.empty() && framePx) {
                            double fadeSec = std::max(0.1, static_cast<double>(ovSnap.laserFadeMs) / 1000.0);
                            float maxR = std::max(3.0f, ovSnap.laserStrokeWidth * 1.65f) * ovSnap.dpiScale;
                            auto blendDisk = [&](float cx, float cy, float rad, uint8_t cr, uint8_t cg, uint8_t cb, float alpha) {
                                if (rad < 0.6f || alpha <= 0.01f) return;
                                int rx0 = std::max(0, static_cast<int>(std::floor(cx - rad - 1.0f)));
                                int rx1 = std::min(srcW - 1, static_cast<int>(std::ceil(cx + rad + 1.0f)));
                                int ry0 = std::max(0, static_cast<int>(std::floor(cy - rad - 1.0f)));
                                int ry1 = std::min(srcH - 1, static_cast<int>(std::ceil(cy + rad + 1.0f)));
                                float r2 = rad * rad;
                                for (int py = ry0; py <= ry1; ++py) {
                                    float dy = (static_cast<float>(py) + 0.5f) - cy;
                                    uint32_t* row = framePx + static_cast<size_t>(h - 1 - py) * static_cast<size_t>(w);
                                    for (int px = rx0; px <= rx1; ++px) {
                                        float dx = (static_cast<float>(px) + 0.5f) - cx;
                                        float d2 = dx * dx + dy * dy;
                                        if (d2 > r2) continue;
                                        float edge = 1.0f - (d2 / std::max(1.0f, r2));
                                        float a = std::clamp(alpha * std::min(1.0f, edge * 2.2f), 0.0f, 1.0f);
                                        float invA = 1.0f - a;
                                        uint32_t dst = row[px];
                                        uint32_t ob = static_cast<uint32_t>((dst & 0xFFu) * invA + cb * a);
                                        uint32_t og = static_cast<uint32_t>(((dst >> 8) & 0xFFu) * invA + cg * a);
                                        uint32_t orr = static_cast<uint32_t>(((dst >> 16) & 0xFFu) * invA + cr * a);
                                        row[px] = 0xFF000000u | (std::min<uint32_t>(255u, orr) << 16) | (std::min<uint32_t>(255u, og) << 8) | std::min<uint32_t>(255u, ob);
                                    }
                                }
                            };
                            float lastX = 0.0f, lastY = 0.0f, lastLife = 0.0f;
                            bool hasPrev = false;
                            for (const auto& lp : ovSnap.laserTrail) {
                                float life = 1.0f - static_cast<float>((now - lp.timeSec) / fadeSec);
                                if (life <= 0.02f) continue;
                                float lx = lp.x - static_cast<float>(sess->srcRect.left);
                                float ly = lp.y - static_cast<float>(sess->srcRect.top);
                                float sm = std::pow(MotionClock::EaseInOutCubic(life), 1.35f);
                                if (hasPrev) {
                                    float dist = Dist2D(lastX, lastY, lx, ly);
                                    int steps = std::clamp(static_cast<int>(dist / 4.0f), 1, 16);
                                    for (int s = 1; s <= steps; ++s) {
                                        float u = static_cast<float>(s) / static_cast<float>(steps);
                                        float ix = lastX + (lx - lastX) * u;
                                        float iy = lastY + (ly - lastY) * u;
                                        float il = lastLife + (sm - lastLife) * u;
                                        blendDisk(ix, iy, maxR * 2.1f * il, 239, 68, 68, 0.16f * il);
                                        blendDisk(ix, iy, maxR * il, 239, 68, 68, 0.88f * il);
                                    }
                                } else {
                                    blendDisk(lx, ly, maxR * 2.1f * sm, 239, 68, 68, 0.18f * sm);
                                    blendDisk(lx, ly, maxR * sm, 239, 68, 68, 0.90f * sm);
                                }
                                lastX = lx; lastY = ly; lastLife = sm; hasPrev = true;
                            }
                            if (hasPrev && ovSnap.isLaserDown) {
                                blendDisk(lastX, lastY, maxR * 0.58f, 255, 245, 240, 0.94f * lastLife);
                            }
                        }

                        // N02: Allocate fresh MF sample & buffer per frame (zero COM refcount assumptions or async encoder reuse hazards)
                        IMFSample* sample = nullptr;
                        IMFMediaBuffer* buf = nullptr;
                        if (FAILED(MFCreateMemoryBuffer(frameBytes, &buf)) || FAILED(MFCreateSample(&sample)) ||
                            FAILED(sample->AddBuffer(buf))) {
                            SafeRelease(&buf); SafeRelease(&sample);
                        }
                        if (sample && buf) {
                            BYTE* dst = nullptr;
                            HRESULT wHr = buf->Lock(&dst, nullptr, nullptr);
                            if (SUCCEEDED(wHr) && dst) {
                                memcpy(dst, bits, frameBytes);
                                HRESULT uHr = buf->Unlock();
                                HRESULT lHr = buf->SetCurrentLength(frameBytes);
                                HRESULT tHr = sample->SetSampleTime(curPts);
                                HRESULT dHr = sample->SetSampleDuration(dur);
                                if (SUCCEEDED(uHr) && SUCCEEDED(lHr) && SUCCEEDED(tHr) && SUCCEEDED(dHr)) {
                                    wHr = writer->WriteSample(videoStream, sample);
                                } else {
                                    wHr = FAILED(uHr) ? uHr : (FAILED(lHr) ? lHr : (FAILED(tHr) ? tHr : dHr));
                                }
                            }
                            if (SUCCEEDED(wHr)) {
                                consecutiveWriteFails = 0;
                                g_diag.recFramesEncoded.fetch_add(1, std::memory_order_relaxed);
                            } else {
                                g_diag.recFramesFailed.fetch_add(1, std::memory_order_relaxed);
                                g_diag.lastRecHr.store(wHr, std::memory_order_relaxed);
                                if (++consecutiveWriteFails >= 12) {
                                    Wh_Log(L"[F06] Aborting recording after 12 consecutive WriteSample failures (hr=0x%08lX)", static_cast<unsigned long>(wHr));
                                    abortedByWriteError = true;
                                    sess->running.store(false);
                                }
                            }
                            SafeRelease(&buf); SafeRelease(&sample);
                        }
                    }
                    lastVideoPts = curPts;
                    videoPts = curPts + dur;
                    double elSec = static_cast<double>(videoPts) / 10000000.0;
                    sess->elapsedSec.store(elSec);
                    if (owner) owner->elapsedSec.store(elSec);
                }

                // Mix & write WASAPI System + Mic audio (resampled to sampleRate & PTS-aligned to video)
                if (hasAudioStream) {
                    sysCap.DrainToFifo(sess->muteSys.load(), sampleRate);
                    micCap.DrainToFifo(sess->muteMic.load(), sampleRate);
                    size_t chunkFloats = std::max(sysCap.fifo.size(), micCap.fifo.size());
                    if (sysCap.active && micCap.active && !sysCap.fifo.empty() && !micCap.fifo.empty()) {
                        chunkFloats = std::min(sysCap.fifo.size(), micCap.fifo.size());
                    }
                    chunkFloats &= ~static_cast<size_t>(1);
                    mixBuf.assign(chunkFloats, 0.0f);
                    if (chunkFloats > 0) {
                        sysCap.PopMixInto(mixBuf, chunkFloats);
                        micCap.PopMixInto(mixBuf, chunkFloats);
                    }
                    if (!mixBuf.empty()) {
                        if (audioPts + (2 * kFrameDur) < videoPts) audioPts = videoPts;
                        DWORD aBytes = static_cast<DWORD>(mixBuf.size() * sizeof(int16_t));
                        UINT32 frames = static_cast<UINT32>(mixBuf.size() / 2);
                        LONGLONG aDur = (static_cast<LONGLONG>(frames) * 10000000LL) / sampleRate;
                        IMFSample* aSamp = nullptr; IMFMediaBuffer* aBuf = nullptr;
                        if (SUCCEEDED(MFCreateMemoryBuffer(aBytes, &aBuf)) && SUCCEEDED(MFCreateSample(&aSamp))) {
                            BYTE* dst = nullptr;
                            if (SUCCEEDED(aBuf->Lock(&dst, nullptr, nullptr)) && dst) {
                                auto* out16 = reinterpret_cast<int16_t*>(dst);
                                for (size_t i = 0; i < mixBuf.size(); ++i)
                                    out16[i] = static_cast<int16_t>(std::clamp(mixBuf[i], -1.0f, 1.0f) * 32767.0f);
                                if (SUCCEEDED(aBuf->Unlock()) &&
                                    SUCCEEDED(aBuf->SetCurrentLength(aBytes)) &&
                                    SUCCEEDED(aSamp->AddBuffer(aBuf)) &&
                                    SUCCEEDED(aSamp->SetSampleTime(audioPts)) &&
                                    SUCCEEDED(aSamp->SetSampleDuration(aDur))) {
                                    HRESULT aHr = writer->WriteSample(audioStream, aSamp);
                                    if (SUCCEEDED(aHr)) audioPts += aDur;
                                    else g_diag.lastRecHr.store(aHr, std::memory_order_relaxed);
                                }
                            }
                        }
                        SafeRelease(&aBuf); SafeRelease(&aSamp);
                    }
                }

                double frameElapsed = (g_clock.NowSec() - now) * 1000.0;
                double waitMs = (1000.0 / kFps) - frameElapsed;
                if (waitMs > 1.0) Sleep(static_cast<DWORD>(waitMs));
            }

            HRESULT finHr = writer->Finalize();
            if (FAILED(finHr)) {
                g_diag.lastRecHr.store(finHr, std::memory_order_relaxed);
                Wh_Log(L"[F06] IMFSinkWriter::Finalize failed (hr=0x%08lX)", static_cast<unsigned long>(finHr));
            }
            g_diag.LogSummary(L"RecorderStop");
            if (abortedByWriteError && !g_stopping.load()) {
                PostToHostWnd(WM_APP_REC_ABORTED, 0, static_cast<LPARAM>(sess->sessionGen));
            }
        }

        if (memDC && oldBmp && oldBmp != HGDI_ERROR) SelectObject(memDC, oldBmp);
        if (dib) DeleteObject(dib);
        if (memDC) DeleteDC(memDC);
        if (screenDC) ReleaseDC(nullptr, screenDC);
        sysCap.Shutdown();
        micCap.Shutdown();
        SafeRelease(&writer);

        if ((sess->discardOnStop.load() || !pipelineReady) && !sess->outputPath.empty()) {
            DeleteFileW(sess->outputPath.c_str());
        }
        sess->running.store(false);
        if (owner) {
            std::lock_guard<std::mutex> lk(owner->lifecycleMtx);
            if (owner->activeSession == sess) owner->running.store(false, std::memory_order_release);
        }
        if (mfStarted) MFShutdown();
        if (coInited) CoUninitialize();
        return pipelineReady ? 0 : 1;
    }
};

NativeScreenRecorder g_recorder;

// ============================================================================
// Overlay Session
// ============================================================================

class SketchOverlay {
public:
    HWND hwnd = nullptr;
    bool active = false;
    bool releasingCapture = false;
    OverlayMode mode = OverlayMode::FreezeCapture;
    PreCapturePrimary prePrimary = PreCapturePrimary::Screenshot;
    CaptureShapeMode captureShape = CaptureShapeMode::Rectangle;
    ColorFormat pickerFormat = ColorFormat::Hex;
    bool isDarkTheme = true;
    bool pointerPassThrough = false;
    bool liveAutoFade = false;

    int vx = 0, vy = 0, vw = 0, vh = 0;

    HBITMAP frozenDib = nullptr;
    void* frozenBits = nullptr;
    HDC layeredDC = nullptr;
    HBITMAP layeredDib = nullptr;
    HGDIOBJ oldLayeredBmp = nullptr;
    void* layeredBits = nullptr;
    ID2D1HwndRenderTarget* rt = nullptr;
    ID2D1DCRenderTarget* dcRT = nullptr;
    ID2D1Bitmap* frozenBitmap = nullptr;
    // GPU DirectComposition LivePresent surface (zero UpdateLayeredWindow flash)
    bool usingDComp = false;
    bool preferDComp = false;
    ID3D11Device* d3dDevice = nullptr;
    ID2D1Device* d2dDevice = nullptr;
    ID2D1DeviceContext* d2dCtx = nullptr;
    IDXGISwapChain1* dcompSwapChain = nullptr;
    ID2D1Bitmap1* dcompBackBuf = nullptr;
    IDCompositionDevice* dcompDevice = nullptr;
    IDCompositionTarget* dcompTarget = nullptr;
    IDCompositionVisual* dcompVisual = nullptr;
    // F18: Cached crop mask geometries & offscreen static committed-shapes layer
    ID2D1PathGeometry* cachedCropMaskGeom = nullptr;
    ID2D1PathGeometry* cachedCropOutlineGeom = nullptr;
    uint64_t cachedCropMaskKey = 0;
    ID2D1BitmapRenderTarget* staticShapesRT = nullptr;
    ID2D1SolidColorBrush* staticShapesBrush = nullptr;
    uint64_t staticShapesKey = 0;
    int staticShapesW = 0;
    int staticShapesH = 0;
    ID2D1SolidColorBrush* brush = nullptr;
    IDWriteTextFormat* uiFont = nullptr;
    IDWriteTextFormat* headingFont = nullptr;
    IDWriteTextFormat* subFont = nullptr;
    IDWriteTextFormat* iconFont = nullptr;

    VectorRenderer renderer;

    // Interactive open-window picker list
    std::vector<WindowRectSnap> windowSnaps;
    bool showWindowPicker = false;
    D2D1_RECT_F hoveredWindowRect{};
    HWND hoveredWindowHwnd = nullptr;
    bool hasHoveredWindow = false;
    bool hoverOutTimerArmed = false;
    bool preCaptureIdleTimerArmed = false;
    Vec2 preCaptureIdleLastPos{ -9999.0f, -9999.0f };
    double preHintStartSec = 0.0;
    float preHintFadeAlpha = 0.0f;
    bool preHintDismissed = false;
    int preHintCapturesDone = 0;
    static constexpr int kPreHintOnboardingLimit = 5;

    // Freeform crop polygon
    std::vector<Vec2> freeformPoly;
    bool hasFreeformCrop = false;
    bool hasCircleCrop = false;

    // Crop selection & 8-handle scaling (NEVER moved by Lasso/Hand!)
    bool hasSelection = false;
    bool selectingRegion = false;
    bool isFullScreenToggled = false;
    bool hasPrevCrop = false;
    D2D1_RECT_F prevCropRect{};
    CropHandle activeCropHandle = CropHandle::None;
    D2D1_RECT_F cropRect{};
    D2D1_RECT_F dragStartCrop{};
    Vec2 dragStart{};

    // Active tool & styles
    ToolType currentTool = ToolType::Select;
    D2D1_COLOR_F currentColor = kPalette[0].color;
    D2D1_COLOR_F currentFillColor = kPalette[4].color;
    bool currentHasCustomFillColor = false;
    float currentStrokeWidth = 2.0f;
    float currentStrokeOpacity = 1.0f;
    float currentFillOpacity = 0.28f;
    float currentFontSize = 18.0f;
    StrokePattern currentStrokePattern = StrokePattern::Solid;
    FillPattern currentFillPattern = FillPattern::None;
    bool currentSketchy = true;
    ArrowRouting currentArrowRouting = ArrowRouting::Elbow;
    bool currentDoubleEndedArrow = false;
    bool hasSnapGuideX = false, hasSnapGuideY = false;
    float snapGuideX = 0.0f, snapGuideY = 0.0f;
    bool currentHideOutlineOnTint = false;
    bool currentTextBackdrop = false;
    BlurMode currentBlurMode = BlurMode::Gaussian;
    int currentBlurIntensity = 3;
    bool blurLockDefault = true;
    EraserMode currentEraserMode = EraserMode::Object;
    bool autoEraseMode = true; // Auto-Erase glides without holding click (mutually active with Object or Stroke)
    float eraserSpinAngle = 0.0f;
    bool inlineColorSampling = false; // Non-destructive eyedropper inside active screenshot/live session
    bool openedDirectlyAsOcr = false;
    bool openedDirectlyAsRecording = false;
    bool showOcrMiniMenu = false;
    bool ocrExtracting = false;
    bool ocrDelayPending = false;
    float ocrAnimPhase = 0.0f;
    std::vector<OcrWordBox> ocrWords;
    bool showOcrOverlay = false;
    bool ocrOverlayFromAutoBlur = false;
    bool ocrAutoScanTriggered = false;

    // Native Screen Recording Session state (Zero Snipping Tool fallback!)
    RecPhase recPhase = RecPhase::None;
    int recCountdownVal = 3;
    double recCountdownStartSec = 0.0;
    bool recMuteMic = true;  // Mic muted by default!
    bool recMuteSys = false;
    bool recLaserEnabled = false; // Toggled via Ctrl+Shift+L | Recording Bar during active recording
    bool recPrivacyBlur = false;  // Toggleable OCR-based Privacy Blur shield (uses Screenshot Blur SSOT!)
    bool recPrivacyScanning = false;
    bool recPrivacyFailClosedVeil = false; // F11: Full-region fail-closed veil while scanning or if OCR fails
    bool recWaitingForPrivacyOcr = false;
    uint64_t recSessionGen = 0; // N04: Monotonic recording-session generation for OCR gating
    enum class PendingExportAfterOcr { None, CopyImage, CopyCard, SaveFile, PinToScreen };
    uint64_t ocrSessionGen = 0; // Monotonic FreezeCapture OCR generation for stale-result gating
    bool ocrPendingAutoBlur = false;
    bool pendingCopyAfterOcr = false;
    PendingExportAfterOcr pendingExportAfterOcr = PendingExportAfterOcr::None;

    void InvalidateActiveOcrSession(bool clearOverlay = false) {
        ++ocrSessionGen;
        ocrExtracting = false;
        ocrDelayPending = false;
        ocrPendingAutoBlur = false;
        pendingCopyAfterOcr = false;
        pendingExportAfterOcr = PendingExportAfterOcr::None;
        if (hwnd) KillTimer(hwnd, kTimerOcrDelay);
        if (clearOverlay) {
            ocrWords.clear();
            showOcrOverlay = false;
            ocrOverlayFromAutoBlur = false;
        }
    }
    double recLastPrivacyScanSec = 0.0; // N20: Periodic live privacy re-scan cadence
    bool recStartingAsync = false;      // N14: True while MF encoder initializes asynchronously
    int recPrivacyConsecFails = 0;      // R03: Tolerate transient periodic OCR hiccups mid-recording
    RECT recPendingReg{};
    std::vector<D2D1_RECT_F> recPrivacyBoxes;
    std::vector<int> recPrivacyBoxGrace;
    std::vector<uint32_t> recPrivacyBgBits;
    bool recLastPushedLaserActive = false;
    int recPrivacyBgW = 0, recPrivacyBgH = 0;
    std::wstring lastRecordedFile;
    HWND recTargetHwnd = nullptr;
    HWND recBarHwnd = nullptr;
    ID2D1HwndRenderTarget* recBarRT = nullptr;
    ID2D1SolidColorBrush* recBarBrush = nullptr;
    std::vector<ToolbarButton> recBarButtons;
    int hoveredRecBarBtn = -1;
    int focusedRecBarBtn = -1;
    HWND recTipHwnd = nullptr;
    std::wstring recTipText;
    HFONT recTipFont = nullptr;
    float recTipFontDpi = 0.0f;

    // Isolated per-tool style storage (indexed by ToolType) so settings NEVER leak between tools
    ToolStyleState toolStyles[13]{};
    bool toolStylesInit = false;
    int nextStepNumber = 1;
    ToolType activeShapeKind = ToolType::Rect;
    bool textStepCalloutMode = false;
    std::vector<ToolType> toolOrder = {
        ToolType::Select, ToolType::Laser, ToolType::Rect, ToolType::Ellipse, ToolType::Diamond,
        ToolType::Arrow, ToolType::Line, ToolType::Pen, ToolType::Highlighter,
        ToolType::Text, ToolType::Blur, ToolType::StepBadge, ToolType::Eraser
    };
    int draggingToolIdx = -1;
    float draggingToolStartX = 0.0f;
    bool isReorderingToolbar = false;
    bool interactionIntentActive = false; // Only auto-hide toolbar once pointer actually drags >= 5px!

    void InitToolStyles() {
        if (toolStylesInit) return;
        toolStylesInit = true;
        for (int i = 0; i < 13; ++i) {
            toolStyles[i].strokeWidth = static_cast<float>(g_settings.defaultStrokeWidth);
            toolStyles[i].strokeOpacity = 1.0f;
            toolStyles[i].fillOpacity = static_cast<float>(g_settings.defaultFillOpacity) / 100.0f;
            toolStyles[i].strokePattern = StrokePattern::Dashed; // Dashed-first default across all tools!
            toolStyles[i].fillPattern = FillPattern::None;
            toolStyles[i].hideOutlineOnTint = false;
            toolStyles[i].sketchy = g_settings.defaultSketchyStyle;
            toolStyles[i].arrowRouting = ArrowRouting::Elbow;
            toolStyles[i].textBackdrop = false;
            toolStyles[i].fontSize = 18.0f;
        }
        toolStyles[static_cast<int>(ToolType::Arrow)].strokeWidth = 4.0f;
        toolStyles[static_cast<int>(ToolType::Ellipse)].strokeWidth = 3.0f;
        toolStyles[static_cast<int>(ToolType::Diamond)].strokeWidth = 3.0f;
        toolStyles[static_cast<int>(ToolType::Highlighter)].strokeWidth = 4.0f;
        toolStyles[static_cast<int>(ToolType::Laser)].strokeWidth = 3.0f;
        toolStyles[static_cast<int>(ToolType::Text)].fillOpacity = 0.82f;
        toolStyles[static_cast<int>(ToolType::StepBadge)].fillOpacity = 0.82f;
    }

    void SaveCurrentToolStyle() {
        int idx = static_cast<int>(currentTool);
        if (idx < 0 || idx >= 13) return;
        auto& st = toolStyles[idx];
        st.strokeWidth = currentStrokeWidth;
        st.strokeOpacity = currentStrokeOpacity;
        st.fillOpacity = currentFillOpacity;
        st.fillColor = currentFillColor;
        st.hasCustomFillColor = currentHasCustomFillColor;
        st.strokePattern = currentStrokePattern;
        st.fillPattern = currentFillPattern;
        st.hideOutlineOnTint = currentHideOutlineOnTint;
        st.sketchy = currentSketchy;
        st.arrowRouting = currentArrowRouting;
        st.textBackdrop = currentTextBackdrop;
        st.fontSize = currentFontSize;
        st.blurMode = currentBlurMode;
        st.blurIntensity = currentBlurIntensity;
    }

    void LoadToolStyle(ToolType t) {
        InitToolStyles();
        int idx = static_cast<int>(t);
        if (idx < 0 || idx >= 13) return;
        const auto& st = toolStyles[idx];
        currentStrokeWidth = st.strokeWidth;
        currentStrokeOpacity = st.strokeOpacity;
        currentFillOpacity = st.fillOpacity;
        currentFillColor = st.fillColor;
        currentHasCustomFillColor = st.hasCustomFillColor;
        currentStrokePattern = st.strokePattern;
        currentFillPattern = st.fillPattern;
        currentHideOutlineOnTint = st.hideOutlineOnTint;
        currentSketchy = st.sketchy;
        currentArrowRouting = st.arrowRouting;
        currentTextBackdrop = st.textBackdrop;
        currentFontSize = st.fontSize;
        currentBlurMode = st.blurMode;
        currentBlurIntensity = st.blurIntensity;
    }

    // Measure text and shift it cleanly inside cropRect on editing end (no broken words!)
    void AutoFitTextInsideCrop(uint32_t shapeId) {
        if (mode != OverlayMode::FreezeCapture || !hasSelection || !renderer.dwrite) return;
        Shape* s = FindShapeById(shapeId);
        if (!s || s->type != ToolType::Text || s->text.empty()) return;
        float tw = std::max(48.0f, static_cast<float>(s->text.size()) * s->fontSize * 0.62f);
        float th = s->fontSize * 1.55f;
        if (IDWriteTextFormat* fmt = renderer.GetCachedHandwritingFormat(s->fontSize, false)) {
            IDWriteTextLayout* layout = nullptr;
            if (SUCCEEDED(renderer.dwrite->CreateTextLayout(s->text.c_str(), static_cast<UINT32>(s->text.size()), fmt, 1600.0f, 900.0f, &layout))) {
                DWRITE_TEXT_METRICS m{}; layout->GetMetrics(&m);
                s->measuredW = std::max(12.0f, m.widthIncludingTrailingWhitespace);
                s->measuredH = std::max(s->fontSize * 1.25f, m.height);
                s->measuredFontSize = s->fontSize;
                s->measuredText = s->text;
                tw = m.widthIncludingTrailingWhitespace + 12.0f;
                th = m.height + 8.0f;
                layout->Release();
            }
        }
        float pad = 8.0f;
        if (s->x1 + tw > cropRect.right - pad) s->x1 = std::max(cropRect.left + pad, cropRect.right - pad - tw);
        if (s->y1 + th > cropRect.bottom - pad) s->y1 = std::max(cropRect.top + pad, cropRect.bottom - pad - th);
        if (s->x1 < cropRect.left + pad) s->x1 = cropRect.left + pad;
        if (s->y1 < cropRect.top + pad) s->y1 = cropRect.top + pad;
    }

    // Toolbar, flyouts & custom spectrum picker
    bool toolbarManualHide = false;
    bool toolbarExpanded = false;
    bool showColorFlyout = false;
    bool showFillColorFlyout = false;
    bool showCustomSpectrum = false;
    bool showSettingsFlyout = false;
    bool showClearConfirm = false;
    bool hideToolFlyoutOnMore = false;
    std::vector<ToolbarButton> toolbarButtons;
    std::vector<ToolbarButton> preCaptureButtons;
    std::vector<float> toolbarSeparators;
    std::vector<float> flyoutSeparators;
    D2D1_RECT_F toolbarRect{};
    D2D1_RECT_F preCaptureRect{};
    std::vector<FlyoutItem> flyoutItems;
    D2D1_RECT_F flyoutRect{};
    int hoveredButton = -1, pressedButton = -1, focusedToolbarBtn = -1;
    int hoveredPreBtn = -1, pressedPreBtn = -1;
    int hoveredFlyout = -1, pressedFlyout = -1;
    int draggingSliderIdx = -1;
    Vec2 lastMouse{};

    // F20: Structural-sharing Copy-on-Write Undo/Redo with 16 MB memory budget
    struct UndoSnapshot {
        std::vector<std::shared_ptr<const Shape>> items;
        size_t approxBytes = 0;
    };
    static constexpr size_t kMaxUndoBytes = 16ULL * 1024ULL * 1024ULL;
    std::vector<Shape> shapes;
    std::vector<UndoSnapshot> undoStack;
    std::vector<UndoSnapshot> redoStack;
    size_t undoTotalBytes = 0;
    size_t redoTotalBytes = 0;

    static size_t EstimateShapeBytes(const Shape& s) {
        return sizeof(Shape) + s.points.size() * sizeof(Vec2) + s.text.size() * sizeof(wchar_t);
    }

    static bool ShapesIdenticalForUndo(const Shape& a, const Shape& b) {
        return a.id == b.id && a.seed == b.seed && a.geomRevision == b.geomRevision && a.transformRevision == b.transformRevision &&
               a.type == b.type && a.autoFade == b.autoFade &&
               a.x1 == b.x1 && a.y1 == b.y1 && a.x2 == b.x2 && a.y2 == b.y2 &&
               a.rotationDeg == b.rotationDeg && a.strokeWidth == b.strokeWidth &&
               a.strokeOpacity == b.strokeOpacity && a.fillOpacity == b.fillOpacity &&
               a.fontSize == b.fontSize && a.textBackdrop == b.textBackdrop &&
               a.blurIntensity == b.blurIntensity && a.blurMode == b.blurMode &&
               a.locked == b.locked && a.isAutoSensitiveBlur == b.isAutoSensitiveBlur && a.stepNumber == b.stepNumber &&
               a.points.size() == b.points.size() && a.text == b.text &&
               a.color.r == b.color.r && a.color.g == b.color.g && a.color.b == b.color.b && a.color.a == b.color.a &&
               a.hasCustomFillColor == b.hasCustomFillColor && a.hideOutlineOnTint == b.hideOutlineOnTint &&
               a.fillColor.r == b.fillColor.r && a.fillColor.g == b.fillColor.g && a.fillColor.b == b.fillColor.b && a.fillColor.a == b.fillColor.a &&
               a.fillPattern == b.fillPattern && a.strokePattern == b.strokePattern &&
               a.sketchy == b.sketchy && a.arrowRouting == b.arrowRouting &&
               a.doubleEndedArrow == b.doubleEndedArrow && a.hasCustomCurve == b.hasCustomCurve &&
               a.curveOffsetX == b.curveOffsetX && a.curveOffsetY == b.curveOffsetY &&
               a.startBindId == b.startBindId && a.startAnchor == b.startAnchor && a.startRelX == b.startRelX && a.startRelY == b.startRelY &&
               a.endBindId == b.endBindId && a.endAnchor == b.endAnchor && a.endRelX == b.endRelX && a.endRelY == b.endRelY;
    }

    UndoSnapshot CaptureUndoSnapshot(const std::vector<Shape>& current, const UndoSnapshot* prev) const {
        UndoSnapshot snap;
        snap.items.reserve(current.size());
        // N09: O(S) lookup by shape ID instead of O(S^2) linear scan
        std::unordered_map<uint32_t, std::shared_ptr<const Shape>> prevById;
        if (prev && !prev->items.empty()) {
            prevById.reserve(prev->items.size());
            for (const auto& p : prev->items) {
                if (p) prevById.emplace(p->id, p);
            }
        }
        for (const auto& s : current) {
            std::shared_ptr<const Shape> reused;
            auto it = prevById.find(s.id);
            if (it != prevById.end() && ShapesIdenticalForUndo(*it->second, s)) {
                reused = it->second;
            }
            if (reused) {
                snap.items.push_back(std::move(reused));
                snap.approxBytes += sizeof(std::shared_ptr<const Shape>);
            } else {
                snap.items.push_back(std::make_shared<const Shape>(s));
                snap.approxBytes += EstimateShapeBytes(s);
            }
        }
        return snap;
    }

    static void TrimHistoryStack(std::vector<UndoSnapshot>& stack, size_t& totalBytes) {
        while (stack.size() > 1 &&
               (static_cast<int>(stack.size()) > kMaxUndoStates || totalBytes > kMaxUndoBytes)) {
            size_t dropped = stack.front().approxBytes;
            totalBytes = (totalBytes > dropped) ? (totalBytes - dropped) : 0;
            stack.erase(stack.begin());
        }
    }

    static std::vector<Shape> MaterializeUndoSnapshot(const UndoSnapshot& snap) {
        std::vector<Shape> out;
        out.reserve(snap.items.size());
        for (const auto& p : snap.items) {
            if (p) out.push_back(*p);
        }
        return out;
    }
    uint32_t nextShapeId = 1;
    uint32_t selectedShapeId = 0;
    std::vector<uint32_t> selectedIds;

    // Drawing / editing states
    bool isDrawing = false;
    bool isTwoClickArrow = false; // Double-click start -> click end arrow mode
    Shape draftShape;
    bool isDraggingShape = false;
    bool isDraggingGroup = false;
    int activeGroupHandle = -1; // 0=NW, 1=SE, 3=NE, 4=SW proportional Excalidraw-style group resize
    D2D1_RECT_F dragOrigGroupBounds{};
    bool isCloningDrag = false;
    bool isLassoDragging = false;
    D2D1_RECT_F lassoRect{};
    int activeShapeHandle = -1;
    Shape dragOrigShape;
    std::vector<Shape> dragOrigGroup;
    bool isErasing = false;
    bool eraserUndoPushed = false;
    double lastErasePaintSec = 0.0;
    double lastAutoEraseHitSec = 0.0;
    bool isLaserDown = false;
    std::vector<LaserPoint> laserTrail;

    // Inline text editing (shared across Text, Step Callout, and Arrow/Line/Shape bound labels)
    struct TextEditSnapshot {
        std::wstring text;
        size_t caret = 0;
    };
    bool isEditingText = false;
    uint32_t editingTextId = 0;
    size_t textCaretPos = 0;
    bool textSelectAll = false;
    std::vector<TextEditSnapshot> textUndoStack;
    std::vector<TextEditSnapshot> textRedoStack;
    bool textLastActionWasTyping = false;

    void PushTextUndo(const Shape* s) {
        if (!s) return;
        if (!textUndoStack.empty() && textUndoStack.back().text == s->text) return;
        if (textUndoStack.size() >= 64) textUndoStack.erase(textUndoStack.begin());
        textUndoStack.push_back({ s->text, std::min(textCaretPos, s->text.size()) });
        textRedoStack.clear();
    }

    void BeginInlineTextEdit(uint32_t shapeId) {
        isEditingText = true;
        editingTextId = shapeId;
        textSelectAll = false;
        textUndoStack.clear();
        textRedoStack.clear();
        textLastActionWasTyping = false;
        if (Shape* s = FindShapeById(shapeId)) {
            textCaretPos = s->text.size();
            textUndoStack.push_back({ s->text, textCaretPos });
        } else {
            textCaretPos = 0;
        }
        StartAnimTimer();
    }

    // Smooth Motion & DPI
    float dpiScale = 1.0f;
    UINT cachedAnimIntervalMs = 16;
    double lastAnimSec = 0.0;
    float toolbarAnimT = 0.0f;
    float toolbarAnimAlpha = 0.0f;
    float toolbarTargetAlpha = 0.0f;
    float toolbarVisualW = 0.0f;
    float fillColorSlotT = 0.0f;
    float fillColorSlotAlpha = 0.0f;
    float fillColorSlotTarget = 0.0f;
    float expandSlotT = 0.0f;
    float expandSlotAlpha = 0.0f;
    float dimBadgeT = 0.0f;
    float dimBadgeAlpha = 0.0f;
    float dimBadgeTarget = 0.0f;
    float hoverPillX = 0.0f, hoverPillW = 0.0f, hoverPillAlpha = 0.0f; // X is relative to toolbarRect.left
    bool hoverPillDanger = false;
    float activePillX = 0.0f, activePillW = 0.0f; // X is relative to toolbarRect.left (Tier-1 tools)
    bool activePillInitialized = false;
    float preAnimT = 0.0f, preAnimAlpha = 0.0f, preVisualW = 0.0f;
    float preHoverX = 0.0f, preHoverW = 0.0f, preHoverAlpha = 0.0f;
    ULONGLONG lastCreditClickMs = 0;
    FlyoutAction lastCreditClickAct = FlyoutAction::SetStrokeSolid;
    bool preHoverDanger = false;
    float flyoutVisualX = 0.0f, flyoutVisualY = 0.0f, flyoutVisualW = 0.0f, flyoutVisualH = 0.0f;
    float flyoutAnimT = 0.0f, flyoutAnimAlpha = 0.0f;
    bool flyoutVisualInitialized = false;
    float flyoutHoverX = 0.0f, flyoutHoverY = 0.0f, flyoutHoverW = 0.0f, flyoutHoverH = 0.0f, flyoutHoverAlpha = 0.0f;
    float settingsScrimT = 0.0f, settingsScrimAlpha = 0.0f;
    float customHue = 0.04f;
    bool animating = false;
    bool layoutFreshThisFrame = false;
    uint64_t lastLayoutStateKey = 0;
    uint64_t layoutEpoch = 1;
    bool hasLastLayeredDirty = false;
    RECT lastLayeredDirtyRect{};
    bool lowTier = false;
    int lowTierSpikeCount = 0;

    std::wstring tipVisualText;
    float tipVisualX = 0.0f, tipVisualY = 0.0f, tipVisualW = 0.0f;
    float tipVisualT = 0.0f, tipVisualAlpha = 0.0f;
    bool tipVisualInit = false;

    std::wstring toastText;
    double toastStartSec = 0.0;
    double toastFadeOutStartSec = 0.0;
    double toastEndSec = 0.0;

    // ------------------------------------------------------------------------
    // Lifecycle
    // ------------------------------------------------------------------------

    static std::wstring FriendlyAppNameForHwnd(HWND w) {
        DWORD pid = 0; GetWindowThreadProcessId(w, &pid);
        std::wstring stem;
        if (pid) {
            HANDLE hp = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            if (hp) {
                wchar_t path[MAX_PATH]{}; DWORD sz = ARRAYSIZE(path);
                if (QueryFullProcessImageNameW(hp, 0, path, &sz) && sz > 0) {
                    const wchar_t* slash = wcsrchr(path, L'\\');
                    stem = slash ? (slash + 1) : path;
                    if (stem.size() > 4 && _wcsicmp(stem.c_str() + stem.size() - 4, L".exe") == 0)
                        stem.resize(stem.size() - 4);
                }
                CloseHandle(hp);
            }
        }
        if (stem.empty()) return L"Application";
        if (_wcsicmp(stem.c_str(), L"Code") == 0) return L"Visual Studio Code";
        if (_wcsicmp(stem.c_str(), L"explorer") == 0) return L"File Explorer";
        if (_wcsicmp(stem.c_str(), L"chrome") == 0) return L"Google Chrome";
        if (_wcsicmp(stem.c_str(), L"msedge") == 0) return L"Microsoft Edge";
        if (_wcsicmp(stem.c_str(), L"WindowsTerminal") == 0) return L"Windows Terminal";
        if (_wcsicmp(stem.c_str(), L"ApplicationFrameHost") == 0) {
            wchar_t t[64]{}; if (GetWindowTextW(w, t, ARRAYSIZE(t)) > 0) return t;
        }
        if (!stem.empty()) stem[0] = towupper(stem[0]);
        return stem;
    }

    static BOOL CALLBACK EnumWindowsSnapProc(HWND w, LPARAM lp) {
        auto* out = reinterpret_cast<SketchOverlay*>(lp);
        if (!IsWindowVisible(w) || IsIconic(w)) return TRUE;
        DWORD cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) && cloaked != 0) return TRUE;
        if (GetWindowLongW(w, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) return TRUE;
        if (GetWindowTextLengthW(w) <= 0) return TRUE;
        RECT rc{};
        if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &rc, sizeof(rc)))) {
            if (!GetWindowRect(w, &rc)) return TRUE;
        }
        if ((rc.right - rc.left) > 80 && (rc.bottom - rc.top) > 60) {
            std::wstring appName = FriendlyAppNameForHwnd(w);
            if (out->windowSnaps.size() < 48) {
                out->windowSnaps.push_back({ appName, D2D1::RectF(
                    static_cast<float>(rc.left - out->vx), static_cast<float>(rc.top - out->vy),
                    static_cast<float>(rc.right - out->vx), static_cast<float>(rc.bottom - out->vy)), w });
            }
        }
        return TRUE;
    }

    void SetPointerMode(bool passThrough) {
        if (!hwnd || mode != OverlayMode::LivePresent) return;
        pointerPassThrough = passThrough;
        LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
        if (passThrough) { ex |= (WS_EX_TRANSPARENT | WS_EX_NOACTIVATE); toolbarTargetAlpha = 0.0f; }
        else { ex &= ~(WS_EX_TRANSPARENT | WS_EX_NOACTIVATE); toolbarTargetAlpha = 1.0f; }
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, ex);
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_FRAMECHANGED | (passThrough ? SWP_NOACTIVATE : 0));
        if (!passThrough) { SetForegroundWindow(hwnd); SetFocus(hwnd); }
        StartAnimTimer();
        ShowToast(passThrough ? L"Pointer Mode (Click-Through)" : L"Live Laser & Sketch Mode", 1.1);
        RequestRepaint();
    }

    void ToggleLiveMode() {
        if (!active) { Open(OverlayMode::LivePresent, false); return; }
        if (mode == OverlayMode::LivePresent) { SetPointerMode(!pointerPassThrough); return; }
        Close(); Open(OverlayMode::LivePresent, false);
    }

    bool Open(OverlayMode targetMode = OverlayMode::FreezeCapture, bool startPointerMode = false, PreCapturePrimary startPrimary = PreCapturePrimary::Screenshot, bool isPassiveAutoTrigger = false) {
        // Edge case: if Color Picker is active and user presses PrintScreen, close Color Picker cleanly first!
        if (active && mode == OverlayMode::ColorPicker && targetMode != OverlayMode::ColorPicker) {
            Close();
            return false;
        }
        if (active) {
            if (mode == targetMode) {
                if (mode == OverlayMode::LivePresent) SetPointerMode(startPointerMode);
                return true;
            }
            Close();
        }
        // Fullscreen Gate: allow explicit manual triggers by default, but always hide passive/auto-armed overlays in fullscreen
        if (isPassiveAutoTrigger && IsFullscreenAppActive()) return false;
        if (g_settings.fullscreenBehavior == FullscreenBehavior::Hide && IsFullscreenAppActive()) {
            if (targetMode == OverlayMode::FreezeCapture) {
                PostToHostWnd( WM_APP_TRIGGER_NATIVE, static_cast<WPARAM>(NativeAction::Snip), 0);
            }
            return false;
        }
        if (targetMode == OverlayMode::FreezeCapture) {
            if (g_settings.captureBehavior == CaptureBehavior::Hide && IsNativeCaptureOverlayActive()) return false;
        }

        mode = targetMode;
        prePrimary = startPrimary;
        openedDirectlyAsOcr = (startPrimary == PreCapturePrimary::Ocr);
        openedDirectlyAsRecording = (startPrimary == PreCapturePrimary::ScreenRecording);
        showOcrMiniMenu = false;
        inlineColorSampling = false;
        activePillInitialized = false;
        flyoutVisualInitialized = false;
        interactionIntentActive = false;
        InitToolStyles();
        LoadToolStyle(currentTool);
        captureShape = CaptureShapeMode::Rectangle;
        pickerFormat = g_settings.defaultColorFormat;
        isDarkTheme = IsWindowsDarkMode();
        preferDComp = false;
        pointerPassThrough = (mode == OverlayMode::LivePresent) && startPointerMode;
        liveAutoFade = g_settings.liveAutoFadeShapes;

        vx = GetSystemMetrics(SM_XVIRTUALSCREEN); vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
        vw = GetSystemMetrics(SM_CXVIRTUALSCREEN); vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
        if (vw <= 0 || vh <= 0) return false;

        windowSnaps.clear();
        if (mode == OverlayMode::FreezeCapture) {
            EnumWindows(EnumWindowsSnapProc, reinterpret_cast<LPARAM>(this));
            // Prioritize the application currently under the pointer at the top of the Window Picker list!
            POINT curPt{}; GetCursorPos(&curPt);
            float px = static_cast<float>(curPt.x - vx), py = static_cast<float>(curPt.y - vy);
            for (size_t i = 1; i < windowSnaps.size(); ++i) {
                if (PointInRectF(px, py, windowSnaps[i].rect)) {
                    WindowRectSnap under = std::move(windowSnaps[i]);
                    windowSnaps.erase(windowSnaps.begin() + i);
                    windowSnaps.insert(windowSnaps.begin(), std::move(under));
                    break;
                }
            }
        }
        if ((mode == OverlayMode::FreezeCapture || mode == OverlayMode::ColorPicker) && !CaptureVirtualDesktop()) return false;
        if (!renderer.Init()) { Close(); return false; }

        DWORD exStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
        if (mode == OverlayMode::LivePresent) {
            exStyle |= WS_EX_LAYERED;
            if (pointerPassThrough) exStyle |= (WS_EX_TRANSPARENT | WS_EX_NOACTIVATE);
        }

        hwnd = CreateWindowExW(exStyle, kOverlayClassName, L"PrintScreen Sketch", WS_POPUP, vx, vy, vw, vh, nullptr, nullptr, g_modInstance, this);
        if (!hwnd) { Close(); return false; }

        if (mode == OverlayMode::FreezeCapture && g_settings.captureBehavior == CaptureBehavior::Exclude)
            SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
        if (!CreateDeviceResources()) { Close(); return false; }

        shapes.clear();
        undoStack.clear();
        redoStack.clear();
        undoTotalBytes = 0;
        redoTotalBytes = 0;
        laserTrail.clear();
        freeformPoly.clear();
        selectedIds.clear();
        ocrWords.clear();
        showOcrOverlay = false;
        ocrOverlayFromAutoBlur = false;
        ocrAutoScanTriggered = false;
        nextStepNumber = 1;
        textStepCalloutMode = g_settings.defaultStepCalloutWithText;
        nextShapeId = 1; selectedShapeId = 0;
        hasSelection = selectingRegion = hasFreeformCrop = hasCircleCrop = isFullScreenToggled = hasPrevCrop = hasHoveredWindow = false;
        showWindowPicker = toolbarManualHide = toolbarExpanded = showColorFlyout = showFillColorFlyout = showCustomSpectrum = showSettingsFlyout = showClearConfirm = hideToolFlyoutOnMore = false;
        activeCropHandle = CropHandle::None;
        isDrawing = isTwoClickArrow = isDraggingShape = isDraggingGroup = isCloningDrag = isLassoDragging = isEditingText = isErasing = eraserUndoPushed = isLaserDown = false;
        activeShapeHandle = activeGroupHandle = -1;
        hasSnapGuideX = hasSnapGuideY = false;
        hoveredWindowHwnd = nullptr;
        InvalidateActiveOcrSession(true);
        recPhase = RecPhase::None;
        editingTextId = 0; textCaretPos = 0; textSelectAll = false; textLastActionWasTyping = false;
        textUndoStack.clear(); textRedoStack.clear(); dragOrigGroup.clear();
        toastText.clear(); toastStartSec = toastEndSec = toastFadeOutStartSec = 0.0;
        hoveredButton = pressedButton = focusedToolbarBtn = hoveredPreBtn = pressedPreBtn = hoveredFlyout = pressedFlyout = draggingSliderIdx = -1;
        hoverPillAlpha = dimBadgeT = dimBadgeAlpha = dimBadgeTarget = toolbarVisualW = 0.0f;
        hoverPillW = 0.0f; hoverPillDanger = false;
        fillColorSlotT = fillColorSlotAlpha = fillColorSlotTarget = 0.0f;
        expandSlotT = expandSlotAlpha = 0.0f;
        preAnimT = preAnimAlpha = preVisualW = preHoverAlpha = preHoverW = 0.0f; preHoverDanger = false;
        lastCreditClickMs = 0;
        tipVisualText.clear(); tipVisualX = tipVisualY = tipVisualW = tipVisualT = tipVisualAlpha = 0.0f; tipVisualInit = false;
        flyoutVisualX = flyoutVisualY = flyoutVisualW = flyoutVisualH = flyoutAnimT = flyoutAnimAlpha = 0.0f;
        flyoutHoverX = flyoutHoverY = flyoutHoverW = flyoutHoverH = flyoutHoverAlpha = 0.0f;
        settingsScrimT = settingsScrimAlpha = 0.0f;
        toolbarAnimT = 0.0f;
        lowTier = (g_settings.performanceTier == PerformanceTier::Low);
        lowTierSpikeCount = 0;
        RefreshAnimIntervalCache();
        lastAnimSec = g_clock.NowSec();

        currentTool = (mode == OverlayMode::LivePresent) ? ToolType::Laser : ToolType::Select;
        int savedRgb = Wh_GetIntValue(L"rt_lastColorRgb", -1);
        if (savedRgb >= 0) {
            currentColor = D2D1::ColorF(((savedRgb >> 16) & 0xFF) / 255.0f, ((savedRgb >> 8) & 0xFF) / 255.0f, (savedRgb & 0xFF) / 255.0f, 1.0f);
        } else {
            currentColor = isDarkTheme ? kPalette[0].color : kPalette[7].color;
        }
        LoadToolStyle(currentTool);

        toolbarTargetAlpha = (mode == OverlayMode::LivePresent && !pointerPassThrough) ? 1.0f : 0.0f;
        toolbarAnimAlpha = 0.0f;
        if (toolbarTargetAlpha > 0.0f || mode == OverlayMode::FreezeCapture) StartAnimTimer();

        POINT pt{}; GetCursorPos(&pt);
        lastMouse = { static_cast<float>(pt.x - vx), static_cast<float>(pt.y - vy) };

        active = true;
        g_hookState.overlayActive.store(true);
        g_hookState.overlayMode.store(static_cast<int>(mode));
        g_hookState.recPhase.store(static_cast<int>(recPhase));
        // Cloak before showing and paint initial frame first -> zero open flash!
        BOOL cloak = TRUE;
        DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
        ShowWindow(hwnd, pointerPassThrough ? SW_SHOWNOACTIVATE : SW_SHOW);
        Render();
        cloak = FALSE;
        DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
        if (!pointerPassThrough) { SetForegroundWindow(hwnd); SetFocus(hwnd); }
        preHintDismissed = false;
        preHintFadeAlpha = 0.0f;
        preHintStartSec = g_clock.NowSec();
        preHintCapturesDone = Wh_GetIntValue(L"rt_preHintCaptures", 0);
        preCaptureIdleLastPos = lastMouse;
        RefreshPreCaptureIdleTimer();
        return true;
    }

    bool IsPreCaptureIdleEligible() const {
        return active && hwnd && mode == OverlayMode::FreezeCapture &&
               !hasSelection && !selectingRegion &&
               recPhase == RecPhase::None && !showWindowPicker && !showOcrMiniMenu &&
               !showSettingsFlyout && captureShape == CaptureShapeMode::Rectangle;
    }

    void CancelPreCaptureIdleTimer() {
        if (hwnd) {
            if (preCaptureIdleTimerArmed) KillTimer(hwnd, kTimerPreCaptureIdle);
            KillTimer(hwnd, kTimerPreCaptureIdleClose);
        }
        preCaptureIdleTimerArmed = false;
    }

    void RefreshPreCaptureIdleTimer() {
        if (!hwnd) return;
        KillTimer(hwnd, kTimerPreCaptureIdleClose);
        if (IsPreCaptureIdleEligible()) {
            SetTimer(hwnd, kTimerPreCaptureIdle, 10000, nullptr);
            preCaptureIdleTimerArmed = true;
        } else {
            CancelPreCaptureIdleTimer();
        }
    }

    void CancelHoverOutTimer() {
        if (hoverOutTimerArmed && hwnd) KillTimer(hwnd, kTimerHoverOutReset);
        hoverOutTimerArmed = false;
    }

    bool IsPreCaptureHintAllowed() const {
        if (lowTier) return false;
        if (g_settings.preCaptureHints == PreCaptureHintsMode::Off) return false;
        if (g_settings.preCaptureHints == PreCaptureHintsMode::Onboarding && preHintCapturesDone >= kPreHintOnboardingLimit) return false;
        return true;
    }

    bool IsPreCaptureHintAnimActive() const {
        if (!active || preHintDismissed || !IsPreCaptureHintAllowed()) return false;
        if (mode != OverlayMode::FreezeCapture || hasSelection || selectingRegion || recPhase != RecPhase::None) return false;
        if (showSettingsFlyout || showWindowPicker || showOcrMiniMenu) return false;
        if (prePrimary == PreCapturePrimary::Ocr) return captureShape == CaptureShapeMode::Rectangle;
        if (prePrimary == PreCapturePrimary::ScreenRecording) {
            return captureShape == CaptureShapeMode::Rectangle || captureShape == CaptureShapeMode::Circle;
        }
        return captureShape == CaptureShapeMode::Rectangle ||
               captureShape == CaptureShapeMode::Circle ||
               captureShape == CaptureShapeMode::Freeform;
    }

    void ResetPreCaptureHintCycle() {
        if (!preHintDismissed) {
            preHintStartSec = g_clock.NowSec();
            if (IsPreCaptureHintAnimActive()) StartAnimTimer();
        }
    }

    void DismissPreCaptureHint() {
        if (!preHintDismissed) {
            preHintDismissed = true;
            if (preHintFadeAlpha > 0.005f) StartAnimTimer();
        }
    }

    void RecordPreCaptureHintCapture() {
        if (preHintCapturesDone < kPreHintOnboardingLimit) {
            ++preHintCapturesDone;
            Wh_SetIntValue(L"rt_preHintCaptures", preHintCapturesDone);
        }
    }

    // Smoothly bring a chosen background window to the top and recapture its actual live frame!
    void BringWindowToFrontAndRecapture(HWND targetW, D2D1_RECT_F& outRect) {
        if (!targetW || !IsWindow(targetW) || !hwnd) return;
        BOOL cloak = TRUE;
        DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
        SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_HIDEWINDOW | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);

        if (IsIconic(targetW)) ShowWindow(targetW, SW_RESTORE);
        SetWindowPos(targetW, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
        BringWindowToTop(targetW);
        SetForegroundWindow(targetW);
        DwmFlush();
        Sleep(65); // Let DWM present the surfaced window cleanly before recapturing

        RECT rc{};
        if (FAILED(DwmGetWindowAttribute(targetW, DWMWA_EXTENDED_FRAME_BOUNDS, &rc, sizeof(rc))))
            GetWindowRect(targetW, &rc);
        if ((rc.right - rc.left) > 40 && (rc.bottom - rc.top) > 40) {
            outRect = D2D1::RectF(
                std::clamp(static_cast<float>(rc.left - vx), 0.0f, static_cast<float>(vw)),
                std::clamp(static_cast<float>(rc.top - vy), 0.0f, static_cast<float>(vh)),
                std::clamp(static_cast<float>(rc.right - vx), 0.0f, static_cast<float>(vw)),
                std::clamp(static_cast<float>(rc.bottom - vy), 0.0f, static_cast<float>(vh)));
        }

        // Recapture virtual desktop so frozenBitmap shows the actual surfaced window!
        if (frozenDib) { DeleteObject(frozenDib); frozenDib = nullptr; frozenBits = nullptr; }
        if (CaptureVirtualDesktop() && rt && frozenBits) {
            renderer.ClearDeviceCaches();
            SafeRelease(&frozenBitmap);
            D2D1_BITMAP_PROPERTIES bmpProps = D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
            rt->CreateBitmap(D2D1::SizeU(static_cast<UINT32>(vw), static_cast<UINT32>(vh)), frozenBits, static_cast<UINT32>(vw * 4), bmpProps, &frozenBitmap);
        }

        ShowWindow(hwnd, SW_SHOW);
        Render();
        cloak = FALSE;
        DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
        SetForegroundWindow(hwnd);
        SetFocus(hwnd);
    }

    void Close(bool stopRecorderSync = true) {
        // F24: Always clean up partially initialized resources even if Open() failed before setting active/hwnd.
        if (!active && !hwnd && !frozenDib && !renderer.factory && !rt && !dcRT && !d2dCtx && !dcompSwapChain && !layeredDib && !recBarHwnd) return;
        active = false;
        g_hookState.overlayActive.store(false);
        g_hookState.recPhase.store(static_cast<int>(RecPhase::None));
        g_hookState.recLaserEnabled.store(false);
        g_hookState.isLaserDown.store(false);
        InvalidateActiveOcrSession(true);
        ResetPrivacyFrameDiff();
        StopAnimTimer();
        if (hwnd) {
            KillTimer(hwnd, kTimerToast);
            KillTimer(hwnd, kTimerOcrDelay);
            KillTimer(hwnd, kTimerRecTick);
            CancelHoverOutTimer();
            CancelPreCaptureIdleTimer();
            // Cloak + hide without activating or invalidating underlying windows -> eliminates close flash!
            BOOL cloak = TRUE;
            DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
            SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_HIDEWINDOW | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            ReleaseDeviceResources();
            DestroyWindow(hwnd);
            hwnd = nullptr;
        } else {
            ReleaseDeviceResources();
        }
        renderer.Shutdown();
        if (frozenDib) { DeleteObject(frozenDib); frozenDib = nullptr; frozenBits = nullptr; }
        if (stopRecorderSync) g_recorder.Stop(false);
        recPhase = RecPhase::None;
        recLaserEnabled = false;
        recPrivacyBlur = false;
        recPrivacyScanning = false;
        recPrivacyFailClosedVeil = false;
        recWaitingForPrivacyOcr = false;
        recStartingAsync = false;
        recPrivacyConsecFails = 0;
        recPrivacyBoxes.clear();
        recPrivacyBoxGrace.clear();
        recLastPushedLaserActive = false;
        recPrivacyBgBits.clear(); recPrivacyBgW = recPrivacyBgH = 0;
        hasLastLayeredDirty = false;
        lastLayeredDirtyRect = {};
        layoutFreshThisFrame = false;
        lastLayoutStateKey = 0;
        recTargetHwnd = nullptr;
        DestroyRecBar();
        isDrawing = isTwoClickArrow = isDraggingShape = isDraggingGroup = isCloningDrag = isLassoDragging = isEditingText = isErasing = eraserUndoPushed = isLaserDown = false;
        activeShapeHandle = activeGroupHandle = -1;
        hasSnapGuideX = hasSnapGuideY = false;
        hoveredWindowHwnd = nullptr;
        editingTextId = 0; textCaretPos = 0; textSelectAll = false; textLastActionWasTyping = false;
        textUndoStack.clear(); textRedoStack.clear(); dragOrigGroup.clear();
        toastText.clear(); toastStartSec = toastEndSec = toastFadeOutStartSec = 0.0;
        shapes.clear();
        undoStack.clear();
        redoStack.clear();
        undoTotalBytes = 0;
        redoTotalBytes = 0;
        laserTrail.clear();
        freeformPoly.clear();
        windowSnaps.clear();
        selectedIds.clear();
        ocrWords.clear();
        showOcrOverlay = false;
        ocrOverlayFromAutoBlur = false;
        ocrAutoScanTriggered = false;
        nextStepNumber = 1;
    }

    static LRESULT CALLBACK RecBarWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp);

    static LRESULT CALLBACK RecTipWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
        if (msg == WM_CREATE) {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
            SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            return 0;
        }
        if (msg == WM_ERASEBKGND) return 1;
        if (msg == WM_PAINT) {
            auto* self = reinterpret_cast<SketchOverlay*>(GetWindowLongPtrW(h, GWLP_USERDATA));
            PAINTSTRUCT ps{}; HDC dc = BeginPaint(h, &ps);
            RECT rc{}; GetClientRect(h, &rc);
            SetDCBrushColor(dc, RGB(12, 12, 15));
            FillRect(dc, &rc, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
            SetDCPenColor(dc, RGB(52, 52, 60));
            HGDIOBJ op = SelectObject(dc, GetStockObject(DC_PEN)), ob = SelectObject(dc, GetStockObject(NULL_BRUSH));
            RoundRect(dc, 0, 0, rc.right, rc.bottom, 8, 8);
            SelectObject(dc, ob); SelectObject(dc, op);
            SetBkMode(dc, TRANSPARENT);
            HFONT hf = nullptr;
            if (self) {
                if (!self->recTipFont || std::fabs(self->recTipFontDpi - self->dpiScale) > 0.01f) {
                    if (self->recTipFont) { DeleteObject(self->recTipFont); self->recTipFont = nullptr; }
                    self->recTipFont = CreateFontW(-static_cast<int>(std::round(12.0f * self->dpiScale)), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
                    self->recTipFontDpi = self->dpiScale;
                }
                hf = self->recTipFont;
            }
            HGDIOBJ of = hf ? SelectObject(dc, hf) : nullptr;
            SetTextColor(dc, RGB(246, 244, 242));
            if (self) DrawTextW(dc, self->recTipText.c_str(), -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            if (of) SelectObject(dc, of);
            EndPaint(h, &ps);
            return 0;
        }
        return DefWindowProcW(h, msg, wp, lp);
    }

    void UpdateRecTip(int hovIdx) {
        if (hovIdx < 0 || hovIdx >= static_cast<int>(recBarButtons.size()) || !recBarHwnd) {
            if (recTipHwnd) ShowWindow(recTipHwnd, SW_HIDE);
            return;
        }
        const wchar_t* tip = recBarButtons[hovIdx].tooltip;
        if (!tip || !tip[0]) { if (recTipHwnd) ShowWindow(recTipHwnd, SW_HIDE); return; }
        recTipText = tip;
        if (!recTipHwnd) {
            {
                WNDCLASSEXW wc{}; wc.cbSize = sizeof(wc); wc.lpfnWndProc = RecTipWndProc;
                wc.hInstance = g_modInstance; wc.lpszClassName = L"WhPrtScnRecTipClass";
                RegisterClassExW(&wc);
            }
            recTipHwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                L"WhPrtScnRecTipClass", L"", WS_POPUP, 0, 0, 120, 26, nullptr, nullptr, g_modInstance, this);
            if (recTipHwnd) {
                DWM_WINDOW_CORNER_PREFERENCE pref = DWMWCP_ROUND;
                DwmSetWindowAttribute(recTipHwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
                SetWindowDisplayAffinity(recTipHwnd, WDA_EXCLUDEFROMCAPTURE);
            }
        }
        if (recTipHwnd) {
            RECT barRc{}; GetWindowRect(recBarHwnd, &barRc);
            const auto& br = recBarButtons[hovIdx].rect;
            int tw = std::max(84, static_cast<int>((wcslen(tip) * 7 + 20) * dpiScale));
            int th = static_cast<int>(26 * dpiScale);
            MONITORINFO mi{}; mi.cbSize = sizeof(mi);
            HMONITOR mon = MonitorFromWindow(recBarHwnd, MONITOR_DEFAULTTONEAREST);
            int mL = vx, mR = vx + vw, mB = vy + vh;
            if (mon && GetMonitorInfoW(mon, &mi)) { mL = mi.rcWork.left; mR = mi.rcWork.right; mB = mi.rcWork.bottom; }
            int tx = std::clamp<int>(static_cast<int>(barRc.left) + static_cast<int>((br.left + br.right) * 0.5f) - tw / 2, mL + 8, std::max(mL + 8, mR - tw - 8));
            int ty = barRc.bottom + static_cast<int>(6 * dpiScale);
            if (ty + th > mB - 8) ty = barRc.top - th - static_cast<int>(6 * dpiScale);
            SetWindowPos(recTipHwnd, HWND_TOPMOST, tx, ty, tw, th, SWP_NOACTIVATE | SWP_SHOWWINDOW);
            InvalidateRect(recTipHwnd, nullptr, FALSE);
        }
    }

    void DestroyRecBar() {
        if (recTipHwnd) { DestroyWindow(recTipHwnd); recTipHwnd = nullptr; }
        if (recTipFont) { DeleteObject(recTipFont); recTipFont = nullptr; recTipFontDpi = 0.0f; }
        SafeRelease(&recBarBrush);
        SafeRelease(&recBarRT);
        if (recBarHwnd) {
            BOOL cloak = TRUE; DwmSetWindowAttribute(recBarHwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
            DestroyWindow(recBarHwnd);
            recBarHwnd = nullptr;
        }
        recBarButtons.clear();
        hoveredRecBarBtn = -1;
        focusedRecBarBtn = -1;
    }

    void EnterRecordingReady() {
        recPhase = RecPhase::Ready;
        hasSelection = true;
        UpdateToolbarVisibilityTarget();
        RequestRepaint();
    }

    void StartRecordingCountdown() {
        recPhase = RecPhase::Countdown;
        recCountdownVal = 3;
        recCountdownStartSec = g_clock.NowSec();
        StartAnimTimer();
        RequestRepaint();
    }

    void SyncRecorderOverlayComposite() {
        if (recPhase != RecPhase::Recording && recPhase != RecPhase::Paused) return;
        std::vector<RECT> screenBoxes;
        screenBoxes.reserve(recPrivacyBoxes.size());
        for (const auto& b : recPrivacyBoxes) {
            screenBoxes.push_back(RECT{
                static_cast<LONG>(std::floor(b.left)) + vx,
                static_cast<LONG>(std::floor(b.top)) + vy,
                static_cast<LONG>(std::ceil(b.right)) + vx,
                static_cast<LONG>(std::ceil(b.bottom)) + vy
            });
        }
        std::vector<LaserPoint> screenTrail;
        screenTrail.reserve(laserTrail.size());
        for (const auto& lp : laserTrail) {
            screenTrail.push_back({ lp.x + static_cast<float>(vx), lp.y + static_cast<float>(vy), lp.timeSec });
        }
        float laserThick = (currentTool == ToolType::Laser) ? currentStrokeWidth : toolStyles[static_cast<int>(ToolType::Laser)].strokeWidth;
        recLastPushedLaserActive = !screenTrail.empty() || isLaserDown;
        g_recorder.UpdateOverlayComposite(
            recPrivacyBlur, recPrivacyFailClosedVeil, currentBlurMode, currentBlurIntensity,
            screenBoxes, screenTrail, isLaserDown, laserThick, dpiScale, g_settings.laserFadeMs);
    }

    bool StartNativeRecorderSession() {
        recWaitingForPrivacyOcr = false;
        recStartingAsync = true;
        // N14: Launch Media Foundation initialization asynchronously so the UI thread never blocks!
        if (!g_recorder.StartAsync(recPendingReg, lastRecordedFile, recMuteMic, recMuteSys, g_settings.micDeviceName, recSessionGen)) {
            recStartingAsync = false;
            recPhase = RecPhase::Ready;
            recLaserEnabled = false;
            isLaserDown = false;
            g_hookState.recPhase.store(static_cast<int>(RecPhase::Ready));
            g_hookState.recLaserEnabled.store(false);
            g_hookState.isLaserDown.store(false);
            DestroyRecBar();
            ShowToast(L"Recording failed to start (encoder unavailable)", 2.8);
            RequestRepaint();
            return false;
        }
        SyncRecorderOverlayComposite();
        RenderRecBar();
        RequestRepaint();
        return true;
    }

    void BeginActiveNativeRecording() {
        std::wstring dir;
        if (!GetScreenSketchRecordingDir(dir) || dir.empty()) {
            dir = ResolveRecordingsDir();
        }
        // F15: Use mod-owned WhSnipRec_ prefix inside ScreenSketch TempState\Recordings
        std::wstring fname = L"WhSnipRec_" + FormatTimestampForFilename() + L".mp4";
        lastRecordedFile = dir.empty() ? fname : (dir + L"\\" + fname);

        recPendingReg = RECT{
            static_cast<LONG>(std::round(cropRect.left)) + vx,
            static_cast<LONG>(std::round(cropRect.top)) + vy,
            static_cast<LONG>(std::round(cropRect.right)) + vx,
            static_cast<LONG>(std::round(cropRect.bottom)) + vy
        };

        // CRITICAL FIX: Recreate a fresh WS_EX_LAYERED HWND for LivePresent recording!
        // Mutating an existing D2D HwndRenderTarget HWND into WS_EX_LAYERED makes UpdateLayeredWindow fail on Windows 11 DWM!
        StopAnimTimer();
        ++recSessionGen;
        recPhase = RecPhase::Recording;
        recLaserEnabled = false;
        recPrivacyScanning = false;
        recPrivacyFailClosedVeil = recPrivacyBlur;
        recWaitingForPrivacyOcr = recPrivacyBlur;
        recPrivacyBoxes.clear();
        recPrivacyBoxGrace.clear();
        recLastPushedLaserActive = false;
        recPrivacyBgBits.clear(); recPrivacyBgW = recPrivacyBgH = 0;
        mode = OverlayMode::LivePresent;
        g_hookState.overlayMode.store(static_cast<int>(mode));
        g_hookState.recPhase.store(static_cast<int>(recPhase));
        g_hookState.recLaserEnabled.store(false);
        g_hookState.isLaserDown.store(false);
        pointerPassThrough = true;
        laserTrail.clear();
        if (frozenDib) { DeleteObject(frozenDib); frozenDib = nullptr; frozenBits = nullptr; }
        ReleaseDeviceResources();
        if (hwnd) {
            BOOL cloak = TRUE; DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &cloak, sizeof(cloak));
            DestroyWindow(hwnd);
            hwnd = nullptr;
        }
        // Find underlying app under the recording region before creating the live overlay so scrolling/clicks work immediately
        HWND restoreHwnd = (recTargetHwnd && IsWindow(recTargetHwnd)) ? recTargetHwnd : nullptr;
        if (!restoreHwnd) {
            POINT midPt{ (recPendingReg.left + recPendingReg.right) / 2, (recPendingReg.top + recPendingReg.bottom) / 2 };
            HWND hitW = WindowFromPoint(midPt);
            if (hitW) {
                HWND rootW = GetAncestor(hitW, GA_ROOT);
                if (rootW && IsWindow(rootW) && IsWindowVisible(rootW)) {
                    DWORD hitPid = 0; GetWindowThreadProcessId(rootW, &hitPid);
                    if (hitPid != GetCurrentProcessId()) restoreHwnd = rootW;
                }
            }
        }
        preferDComp = true;
        DWORD recEx = WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOREDIRECTIONBITMAP | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE;
        hwnd = CreateWindowExW(recEx, kOverlayClassName, L"PrintScreen Live Laser", WS_POPUP, vx, vy, vw, vh, nullptr, nullptr, g_modInstance, this);
        if (!hwnd) { Close(); return; }
        // Exclude live recording overlay from capture: eliminates DWM/BitBlt laser flash AND lets OCR always see clean unblurred desktop!
        SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
        if (!CreateDeviceResources()) { Close(); return; }
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
        Render(); // Paint locked red dashed border (+ fail-closed veil if Privacy Blur is on) immediately!

        // Keep chosen recording window (or underlying region app) focused cleanly so scrolling/interaction never blocks!
        if (restoreHwnd && IsWindow(restoreHwnd)) {
            if (IsIconic(restoreHwnd)) ShowWindow(restoreHwnd, SW_RESTORE);
            SetWindowPos(restoreHwnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
            BringWindowToTop(restoreHwnd);
            SetForegroundWindow(restoreHwnd);
        }

        // Create floating capture-excluded Recording Control Bar strictly above overlay Z-order
        CreateRecBarWindow();
        if (recPrivacyBlur) {
            // F11 Hybrid Fail-Closed: Hold recorder start until OCR completes (full-region veil is already painted)
            ShowToast(L"Privacy Blur: Scanning before recording...", 2.5);
            TriggerLivePrivacyBlurScan();
        } else {
            StartNativeRecorderSession();
        }
    }

    void CreateRecBarWindow() {
        DestroyRecBar();
        {
            WNDCLASSEXW wc{}; wc.cbSize = sizeof(wc); wc.lpfnWndProc = RecBarWndProc;
            wc.hInstance = g_modInstance; wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
            wc.lpszClassName = L"WhPrtScnRecBarClass";
            RegisterClassExW(&wc);
        }
        D2D1_RECT_F monLocal = GetActiveMonitorRect(true);
        int mL = static_cast<int>(monLocal.left) + vx, mT = static_cast<int>(monLocal.top) + vy;
        int mR = static_cast<int>(monLocal.right) + vx, mB = static_cast<int>(monLocal.bottom) + vy;
        int barW = static_cast<int>(454 * dpiScale), barH = static_cast<int>(46 * dpiScale);
        int bx = std::clamp(static_cast<int>((cropRect.left + cropRect.right) * 0.5f) + vx - barW / 2, mL + 12, std::max(mL + 12, mR - barW - 12));
        int by = static_cast<int>(cropRect.top) + vy - barH - static_cast<int>(12 * dpiScale);
        if (by < mT + 12) by = static_cast<int>(cropRect.bottom) + vy + static_cast<int>(12 * dpiScale);
        by = std::clamp(by, mT + 12, std::max(mT + 12, mB - barH - 12));

        recBarHwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
            L"WhPrtScnRecBarClass", L"Recording Controls", WS_POPUP, bx, by, barW, barH, nullptr, nullptr, g_modInstance, this);
        if (recBarHwnd) {
            DWM_WINDOW_CORNER_PREFERENCE pref = DWMWCP_ROUND;
            DwmSetWindowAttribute(recBarHwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
            // Exclude control bar from the recorded MP4 video!
            SetWindowDisplayAffinity(recBarHwnd, WDA_EXCLUDEFROMCAPTURE);
            if (renderer.factory) {
                RECT rc{}; GetClientRect(recBarHwnd, &rc);
                renderer.factory->CreateHwndRenderTarget(D2D1::RenderTargetProperties(),
                    D2D1::HwndRenderTargetProperties(recBarHwnd, D2D1::SizeU(rc.right, rc.bottom)), &recBarRT);
                if (recBarRT) {
                    // CRITICAL: Force 96 DPI so pixel coordinates match dpiScale 1:1 (fixes DPI misplacement!)
                    recBarRT->SetDpi(96.0f, 96.0f);
                    recBarRT->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &recBarBrush);
                }
            }
            ShowWindow(recBarHwnd, SW_SHOWNOACTIVATE);
            RenderRecBar();
        }
    }

    void RenderRecBar() {
        if (!recBarHwnd || !recBarRT || !recBarBrush) return;
        RECT rc{}; GetClientRect(recBarHwnd, &rc);
        float w = static_cast<float>(rc.right), h = static_cast<float>(rc.bottom);
        recBarButtons.clear();

        recBarRT->BeginDraw();
        recBarRT->Clear(D2D1::ColorF(0, 0, 0, 1.0f));
        recBarBrush->SetColor(D2D1::ColorF(1, 1, 1, 0.14f));
        recBarRT->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(0.5f, 0.5f, w - 0.5f, h - 0.5f), 10 * dpiScale, 10 * dpiScale), recBarBrush, 1.0f);

        // Exact order: [Pause] [Stop & Save Pill] | [HH:MM:SS] | [Laser] [Privacy] [Mic] [System] | [Discard]
        bool isPaused = (recPhase == RecPhase::Paused);
        float btnW = 32 * dpiScale, stopBtnW = 74 * dpiScale, btnH = 30 * dpiScale, gap = 4 * dpiScale, timerW = 74 * dpiScale, sepW = 10 * dpiScale;
        float totalContent = btnW * 7 + stopBtnW + gap * 7 + timerW + sepW * 2.4f;
        float bx = (w - totalContent) * 0.5f;
        float by = (h - btnH) * 0.5f;

        auto drawBtn = [&](int idx, ButtonAction a, IconKind ic, const wchar_t* tip, bool isStop, bool active, bool danger) {
            float curW = isStop ? stopBtnW : btnW;
            D2D1_RECT_F br = D2D1::RectF(bx, by, bx + curW, by + btnH);
            recBarButtons.push_back({ br, a, ic, L"", tip, active, false, isStop, danger });
            if (isStop) {
                recBarBrush->SetColor(idx == hoveredRecBarBtn ? D2D1::ColorF(0.95f, 0.28f, 0.28f, 0.98f) : D2D1::ColorF(0.86f, 0.24f, 0.24f, 0.92f));
                recBarRT->FillRoundedRectangle(D2D1::RoundedRect(br, 7 * dpiScale, 7 * dpiScale), recBarBrush);
                recBarBrush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.98f));
                D2D1_RECT_F icR = D2D1::RectF(br.left + 6 * dpiScale, br.top, br.left + 26 * dpiScale, br.bottom);
                renderer.DrawVectorIcon(recBarRT, recBarBrush, ic, icR, dpiScale * 0.78f);
                if (uiFont) {
                    const wchar_t* stopLbl = L"Stop";
                    recBarRT->DrawTextW(stopLbl, 4, uiFont, D2D1::RectF(br.left + 24 * dpiScale, br.top, br.right - 6 * dpiScale, br.bottom), recBarBrush);
                }
                bx += curW + gap;
                return;
            } else if (idx == hoveredRecBarBtn || idx == focusedRecBarBtn) {
                recBarBrush->SetColor(danger ? D2D1::ColorF(0.90f, 0.28f, 0.30f, 0.34f) : D2D1::ColorF(0.788f, 0.663f, 0.510f, idx == focusedRecBarBtn ? 0.30f : 0.16f));
                recBarRT->FillRoundedRectangle(D2D1::RoundedRect(br, 6 * dpiScale, 6 * dpiScale), recBarBrush);
            } else if (active) {
                recBarBrush->SetColor(D2D1::ColorF(0.784f, 0.427f, 0.318f, 0.34f));
                recBarRT->FillRoundedRectangle(D2D1::RoundedRect(br, 6 * dpiScale, 6 * dpiScale), recBarBrush);
            }
            recBarBrush->SetColor(danger ? D2D1::ColorF(0.93f, 0.34f, 0.35f, 1.0f) : D2D1::ColorF(0.97f, 0.96f, 0.95f, 1.0f));
            renderer.DrawVectorIcon(recBarRT, recBarBrush, ic, br, dpiScale * 0.92f);
            bx += curW + gap;
        };

        drawBtn(0, ButtonAction::RecPauseResume, isPaused ? IconKind::VecRecStart : IconKind::VecRecPause, isPaused ? L"Resume" : L"Pause", false, isPaused, false);
        drawBtn(1, ButtonAction::RecStop, IconKind::VecRecStop, L"Stop & Save MP4", true, false, false);

        // Clean centered HH:MM:SS timer (shows hovered button ARIA/tooltip label when hovering a button!)
        bx += sepW * 0.5f;
        int secs = static_cast<int>(g_recorder.elapsedSec.load());
        int hh = secs / 3600, mm = (secs % 3600) / 60, ss = secs % 60;
        wchar_t tbuf[32]{}; swprintf_s(tbuf, L"%02d:%02d:%02d", hh, mm, ss);
        if (uiFont) {
            recBarBrush->SetColor(isPaused ? D2D1::ColorF(0.95f, 0.75f, 0.38f, 1.0f) : D2D1::ColorF(0.97f, 0.96f, 0.95f, 1.0f));
            recBarRT->DrawTextW(tbuf, static_cast<UINT32>(wcslen(tbuf)), uiFont, D2D1::RectF(bx, 0, bx + timerW, h), recBarBrush);
        }
        bx += timerW + sepW * 0.5f;

        drawBtn(2, ButtonAction::RecToggleLaser, IconKind::VecLaser, L"Laser (Ctrl+Shift+L | Hold Ctrl)", false, recLaserEnabled, false);
        drawBtn(3, ButtonAction::RecTogglePrivacyBlur, currentBlurMode == BlurMode::Gaussian ? IconKind::VecBlurGaussian : IconKind::VecBlurMosaic, recPrivacyBlur ? L"Disable Blur (Screenshot SSOT)" : L"Auto-Blur Sensitive (Gaussian | Mosaic)", false, recPrivacyBlur, false);
        drawBtn(4, ButtonAction::RecUnblurLast, IconKind::VecEraserObject, L"Unblur Last Sensitive Box (Shift = All)", false, !recPrivacyBoxes.empty(), false);
        drawBtn(5, ButtonAction::RecToggleMic, recMuteMic ? IconKind::VecMicOff : IconKind::VecMic, recMuteMic ? L"Unmute Mic" : L"Mute Mic", false, !recMuteMic, false);
        drawBtn(6, ButtonAction::RecToggleSysAudio, recMuteSys ? IconKind::VecSpeakerOff : IconKind::VecSpeaker, recMuteSys ? L"Unmute Audio" : L"Mute Audio", false, !recMuteSys, false);
        bx += sepW * 0.4f;
        drawBtn(7, ButtonAction::RecDiscard, IconKind::VecCancel, L"Discard", false, false, true);

        if (recBarRT->EndDraw() == D2DERR_RECREATE_TARGET) {
            SafeRelease(&recBarBrush);
            SafeRelease(&recBarRT);
            if (renderer.factory && recBarHwnd) {
                RECT rrc{}; GetClientRect(recBarHwnd, &rrc);
                if (SUCCEEDED(renderer.factory->CreateHwndRenderTarget(D2D1::RenderTargetProperties(),
                        D2D1::HwndRenderTargetProperties(recBarHwnd, D2D1::SizeU(rrc.right, rrc.bottom)), &recBarRT)) && recBarRT) {
                    recBarRT->SetDpi(96.0f, 96.0f);
                    recBarRT->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &recBarBrush);
                }
            }
        }
    }


    // Copy a saved file path to Windows Clipboard as CF_HDROP (paste directly into apps/Explorer!)
    static void CopyFilePathToClipboard(const std::wstring& filePath) {
        if (filePath.empty()) return;
        size_t bytes = sizeof(DROPFILES) + (filePath.size() + 2) * sizeof(wchar_t);
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE | GMEM_ZEROINIT, bytes);
        if (!hMem) return;
        if (auto* df = static_cast<DROPFILES*>(GlobalLock(hMem))) {
            df->pFiles = sizeof(DROPFILES);
            df->fWide = TRUE;
            memcpy(reinterpret_cast<BYTE*>(df) + sizeof(DROPFILES), filePath.c_str(), filePath.size() * sizeof(wchar_t));
            GlobalUnlock(hMem);
            if (OpenClipboardWithRetry()) {
                EmptyClipboard();
                if (!SetClipboardData(CF_HDROP, hMem)) GlobalFree(hMem);
                CloseClipboard();
                return;
            }
        }
        GlobalFree(hMem);
    }

    enum class PostRecState { Saving, Ready, Failed };
    static constexpr UINT kPostRecMsgReady = WM_APP + 61;
    static constexpr UINT_PTR kPostRecTimerAnim = 101;
    static constexpr UINT_PTR kPostRecTimerStatus = 102;

    struct PostRecData {
        std::wstring filePath;
        int durationSec = 0;
        ULONGLONG fileSizeBytes = 0;
        PostRecState state = PostRecState::Saving;
        int animTick = 0;
        HWND hwnd = nullptr;
        float dpiScale = 1.0f;
        bool isDark = true;
        int hoveredBtn = -1; // 0=Copy, 1=SaveAs, 2=Folder, 3=Delete, 4=Close, 5=MimicPreviewArea
        RECT fillAreaRect{};
        RECT btns[5]{};
        std::wstring statusMsg;
        std::wstring previewHeadline; // Live action headline shown inside preview area
        bool isTemporary = true;
        bool keepFileOnClose = false;
        bool copiedToClipboard = false;
        DWORD copiedClipSeq = 0;
        bool preferDefaultPlayer = true;
        std::wstring recordingsDir;

        // Drag-anywhere state (Cursor Anchor + 5px click-vs-drag threshold)
        bool mouseDown = false;
        bool isDragging = false;
        int downHit = -1;
        POINT dragStartScreen{};
        POINT winStartOrigin{};

        // Cached per-window GDI fonts & D2D play-triangle resources (eliminates per-WM_PAINT recreation)
        HFONT hfTitle = nullptr;
        HFONT hfSub = nullptr;
        HFONT hfIcon = nullptr;
        float cachedFontDpi = 0.0f;
        ID2D1Factory* d2dFac = nullptr;
        ID2D1DCRenderTarget* d2dRT = nullptr;
        ID2D1SolidColorBrush* d2dBr = nullptr;
        ID2D1StrokeStyle* d2dRound = nullptr;
        HDC backDC = nullptr;
        HBITMAP backBmp = nullptr;
        HGDIOBJ oldBackBmp = nullptr;
        int backW = 0, backH = 0;

        HDC EnsureBackbuffer(HDC refDc, int w, int h) {
            if (backDC && backBmp && backW == w && backH == h) return backDC;
            if (backDC && oldBackBmp) { SelectObject(backDC, oldBackBmp); oldBackBmp = nullptr; }
            if (backBmp) { DeleteObject(backBmp); backBmp = nullptr; }
            if (backDC)  { DeleteDC(backDC); backDC = nullptr; }
            backW = backH = 0;
            backDC = CreateCompatibleDC(refDc);
            if (!backDC) return nullptr;
            backBmp = CreateCompatibleBitmap(refDc, w, h);
            if (!backBmp) { DeleteDC(backDC); backDC = nullptr; return nullptr; }
            oldBackBmp = SelectObject(backDC, backBmp);
            backW = w; backH = h;
            return backDC;
        }

        void EnsureCachedPaintResources() {
            if (std::fabs(cachedFontDpi - dpiScale) > 0.01f || !hfTitle || !hfSub || !hfIcon) {
                if (hfTitle) { DeleteObject(hfTitle); hfTitle = nullptr; }
                if (hfSub)   { DeleteObject(hfSub);   hfSub = nullptr; }
                if (hfIcon)  { DeleteObject(hfIcon);  hfIcon = nullptr; }
                hfTitle = CreateFontW(-static_cast<int>(13.5f * dpiScale), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
                hfSub   = CreateFontW(-static_cast<int>(11.5f * dpiScale), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
                hfIcon  = CreateFontW(-static_cast<int>(15 * dpiScale),    0, 0, 0, FW_NORMAL,   FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe Fluent Icons");
                cachedFontDpi = dpiScale;
            }
            if (!d2dFac && SUCCEEDED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &d2dFac)) && d2dFac) {
                D2D1_STROKE_STYLE_PROPERTIES ssp = D2D1::StrokeStyleProperties(
                    D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_LINE_JOIN_ROUND);
                d2dFac->CreateStrokeStyle(ssp, nullptr, 0, &d2dRound);
            }
            if (d2dFac && !d2dRT) {
                D2D1_RENDER_TARGET_PROPERTIES rtp = D2D1::RenderTargetProperties(
                    D2D1_RENDER_TARGET_TYPE_DEFAULT,
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE), 96.0f, 96.0f);
                if (SUCCEEDED(d2dFac->CreateDCRenderTarget(&rtp, &d2dRT)) && d2dRT) {
                    d2dRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                    d2dRT->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &d2dBr);
                }
            }
        }

        void ReleaseCachedPaintResources() {
            if (hfTitle) { DeleteObject(hfTitle); hfTitle = nullptr; }
            if (hfSub)   { DeleteObject(hfSub);   hfSub = nullptr; }
            if (hfIcon)  { DeleteObject(hfIcon);  hfIcon = nullptr; }
            SafeRelease(&d2dBr);
            SafeRelease(&d2dRT);
            SafeRelease(&d2dRound);
            SafeRelease(&d2dFac);
            if (backDC && oldBackBmp) { SelectObject(backDC, oldBackBmp); oldBackBmp = nullptr; }
            if (backBmp) { DeleteObject(backBmp); backBmp = nullptr; }
            if (backDC)  { DeleteDC(backDC); backDC = nullptr; }
            backW = backH = 0;
        }
    };

    static void SetPostRecFeedback(HWND h, PostRecData* d, const wchar_t* headline, const wchar_t* badge) {
        if (!d) return;
        d->previewHeadline = headline ? headline : L"";
        d->statusMsg = badge ? badge : L"";
        SetTimer(h, kPostRecTimerStatus, 2400, nullptr);
        InvalidateRect(h, nullptr, FALSE);
    }

    static bool GetScreenSketchRecordingDir(std::wstring& out) {
        out.clear();
        PWSTR localAppData = nullptr;
        if (FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, nullptr, &localAppData)) || !localAppData) {
            return false;
        }
        std::wstring pkgRoot = std::wstring(localAppData) + L"\\Packages\\Microsoft.ScreenSketch_8wekyb3d8bbwe";
        CoTaskMemFree(localAppData);
        DWORD attr = GetFileAttributesW(pkgRoot.c_str());
        if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY) == 0) {
            return false;
        }
        std::wstring tempState = pkgRoot + L"\\TempState";
        CreateDirectoryW(tempState.c_str(), nullptr);
        std::wstring recDir = tempState + L"\\Recordings";
        CreateDirectoryW(recDir.c_str(), nullptr);
        DWORD recAttr = GetFileAttributesW(recDir.c_str());
        if (recAttr == INVALID_FILE_ATTRIBUTES || (recAttr & FILE_ATTRIBUTE_DIRECTORY) == 0) {
            return false;
        }
        out = std::move(recDir);
        return true;
    }

    static bool IsPathInsideDir(const std::wstring& filePath, const std::wstring& dir) {
        if (filePath.size() <= dir.size() || dir.empty()) return false;
        if (_wcsnicmp(filePath.c_str(), dir.c_str(), dir.size()) != 0) return false;
        wchar_t sep = filePath[dir.size()];
        return sep == L'\\' || sep == L'/';
    }

    // Post-Recording MP4 Playback — Architectural Rationale:
    // We intentionally open finished MP4 recordings via ShellExecuteW("open", mp4) (the user's
    // default Windows video player) or SHOpenWithDialog ("Open with" when the toggle is OFF)
    // instead of handing off to Windows Snipping Tool (Microsoft.ScreenSketch):
    //   1. No .mp4 FileTypeAssociation: Microsoft.ScreenSketch's AppxManifest.xml (verified on
    //      11.2608.41.0 and 11.2610.23.0) registers only image formats (.bmp-.dng), so
    //      IApplicationActivationManager::ActivateForFile cannot activate Snipping Tool for .mp4.
    //   2. ms-screensketch:edit? is image-only for external callers: launching without /uri opens
    //      an empty Snipping Tool window, while launching SnippingTool.exe /uri "ms-screensketch:edit?..."
    //      (even with Windows' own natively recorded MP4 in Videos\Screen Recordings or
    //      TempState\Recordings, with source=SnipOverlay or source=Toast&saved=true&autoSaveResult=Success)
    //      stalls indefinitely on "Just a moment, we're getting your image ready".
    //   3. In-process session binding: Snipping Tool's PlaybackViewModel and trim bar only bind
    //      inside its own live ms-screenclip:?clippingMode=Recording session, not from external
    //      Win32 launches. If Microsoft later adds .mp4 to AppxManifest.xml or a dedicated video
    //      URI route, that can be re-evaluated here without changing the temporary-until-saved
    //      lifecycle (GetScreenSketchRecordingDir / IsPathInsideDir).
    //   4. Backward compatibility: the YAML key stays `preferSnippingToolPlayer` so existing
    //      saved user configs keep working seamlessly while the UI exposes "Use Default Video Player".
    static bool LaunchRecordingInPlayer(HWND parent, const std::wstring& path, bool /*isTemporary*/ = true, bool preferDefaultPlayer = true) {
        if (path.empty()) return false;
        if (preferDefaultPlayer) {
            HINSTANCE res = ShellExecuteW(parent, L"open", path.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
            return reinterpret_cast<INT_PTR>(res) > 32;
        }
        OPENASINFO oai{};
        oai.pcszFile = path.c_str();
        oai.pcszClass = nullptr;
        oai.oaifInFlags = OAIF_EXEC;
        return SUCCEEDED(SHOpenWithDialog(parent, &oai));
    }

    static LRESULT CALLBACK PostRecWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
        auto* d = reinterpret_cast<PostRecData*>(GetWindowLongPtrW(h, GWLP_USERDATA));
        switch (msg) {
            case WM_CREATE: {
                auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
                auto* created = reinterpret_cast<PostRecData*>(cs->lpCreateParams);
                SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(created));
                if (created) {
                    created->hwnd = h;
                    created->dpiScale = std::max(1.0f, static_cast<float>(GetDpiForWindow(h)) / 96.0f);
                    created->isDark = IsWindowsDarkMode();
                    if (created->state == PostRecState::Saving) {
                        SetTimer(h, kPostRecTimerAnim, 180, nullptr);
                    }
                }
                DWM_WINDOW_CORNER_PREFERENCE pref = DWMWCP_ROUND;
                DwmSetWindowAttribute(h, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
                return 0;
            }
            case kPostRecMsgReady: {
                if (d) {
                    KillTimer(h, kPostRecTimerAnim);
                    bool ok = (wp != 0);
                    d->fileSizeBytes = static_cast<ULONGLONG>(lp);
                    d->state = (ok && d->fileSizeBytes > 0) ? PostRecState::Ready : PostRecState::Failed;
                    d->previewHeadline.clear();
                    d->statusMsg = (d->state == PostRecState::Ready) ? L"Recording saved" : L"Could not save MP4";
                    if (d->state == PostRecState::Ready) {
                        SetTimer(h, kPostRecTimerStatus, 2200, nullptr);
                    }
                    InvalidateRect(h, nullptr, FALSE);
                }
                return 0;
            }
            case WM_TIMER: {
                if (d && wp == kPostRecTimerAnim && d->state == PostRecState::Saving) {
                    d->animTick = (d->animTick + 1) % 4;
                    InvalidateRect(h, &d->fillAreaRect, FALSE);
                } else if (d && wp == kPostRecTimerStatus) {
                    KillTimer(h, kPostRecTimerStatus);
                    d->statusMsg.clear();
                    d->previewHeadline.clear();
                    InvalidateRect(h, &d->fillAreaRect, FALSE);
                }
                return 0;
            }
            case WM_DPICHANGED: {
                if (d) d->dpiScale = std::max(1.0f, static_cast<float>(HIWORD(wp)) / 96.0f);
                const RECT* suggested = reinterpret_cast<const RECT*>(lp);
                SetWindowPos(h, nullptr, suggested->left, suggested->top,
                    suggested->right - suggested->left, suggested->bottom - suggested->top,
                    SWP_NOZORDER | SWP_NOACTIVATE);
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            }
            case WM_SETTINGCHANGE:
                if (d) { d->isDark = IsWindowsDarkMode(); InvalidateRect(h, nullptr, FALSE); }
                return 0;
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT: {
                PAINTSTRUCT ps{}; HDC hdc = BeginPaint(h, &ps);
                RECT rc{}; GetClientRect(h, &rc);
                int w = std::max<int>(1, rc.right), ht = std::max<int>(1, rc.bottom);
                HDC dc = d ? d->EnsureBackbuffer(hdc, w, ht) : nullptr;
                if (!dc) { EndPaint(h, &ps); return 0; }

                // Pure fill-only palette (OLED Black dark / soft studio light — zero borders or lines!)
                bool dark = d ? d->isDark : true;
                COLORREF shellBg    = dark ? RGB(0, 0, 0)       : RGB(248, 248, 250);
                COLORREF surfaceBg  = dark ? RGB(22, 22, 26)    : RGB(234, 236, 242);
                COLORREF surfaceHov = dark ? RGB(32, 30, 34)    : RGB(224, 227, 235);
                COLORREF pillBg     = dark ? RGB(10, 10, 12)    : RGB(248, 248, 250);
                COLORREF gripCol    = dark ? RGB(92, 96, 108)   : RGB(164, 168, 178);
                COLORREF fgMain     = dark ? RGB(246, 244, 242) : RGB(22, 22, 26);
                COLORREF fgMuted    = dark ? RGB(162, 164, 174) : RGB(96, 100, 112);
                COLORREF fgDisabled = dark ? RGB(74, 76, 86)    : RGB(170, 174, 184);
                COLORREF btnHovBg   = dark ? RGB(40, 40, 48)    : RGB(218, 221, 230);

                SetDCBrushColor(dc, shellBg);
                FillRect(dc, &rc, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));

                if (d) {
                    float sc = d->dpiScale;
                    int pad = static_cast<int>(10 * sc);
                    int barH = static_cast<int>(48 * sc);
                    int gapY = static_cast<int>(6 * sc);
                    bool isReady = (d->state == PostRecState::Ready);

                    auto fillPill = [&](const RECT& r, COLORREF col, int rad) {
                        SetDCBrushColor(dc, col);
                        SetDCPenColor(dc, col);
                        HGDIOBJ ob = SelectObject(dc, GetStockObject(DC_BRUSH)), op = SelectObject(dc, GetStockObject(DC_PEN));
                        RoundRect(dc, r.left, r.top, r.right, r.bottom, rad, rad);
                        SelectObject(dc, op); SelectObject(dc, ob);
                    };

                    SetBkMode(dc, TRANSPARENT);
                    d->EnsureCachedPaintResources();
                    HFONT hfTitle = d->hfTitle;
                    HFONT hfSub   = d->hfSub;
                    HFONT hfIcon  = d->hfIcon;

                    // TOP: Pure fill-only Buttons Area (5 crisp icons — no duplicate Play icon!)
                    RECT topStrip{ 0, 0, w, barH };
                    SetDCBrushColor(dc, surfaceBg);
                    FillRect(dc, &topStrip, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));

                    // Minimal vertical drag pill indicator on far left (matches reference visual hierarchy)
                    int gW = std::max<int>(3, static_cast<int>(4 * sc));
                    int gH = static_cast<int>(20 * sc);
                    RECT gripRc{ static_cast<int>(10 * sc), (barH - gH) / 2, static_cast<int>(10 * sc) + gW, (barH + gH) / 2 };
                    fillPill(gripRc, gripCol, gW);

                    // 5 Modern Fluent Icons: [Copy (terracotta)] [Save As] [Open Folder] [Delete] [Close]
                    int btnW = static_cast<int>(40 * sc), btnH = static_cast<int>(34 * sc), gap = static_cast<int>(8 * sc);
                    int btnY = (barH - btnH) / 2;
                    int totalBtnsW = btnW * 5 + gap * 4;
                    int bx = (w - totalBtnsW) / 2 + static_cast<int>(4 * sc);
                    const wchar_t* icons[5] = { L"\xE8C8", L"\xE74E", L"\xE8B7", L"\xE74D", L"\xE711" };
                    HGDIOBJ oldF = SelectObject(dc, hfIcon);
                    for (int i = 0; i < 5; ++i) {
                        d->btns[i] = { bx, btnY, bx + btnW, btnY + btnH };
                        bx += btnW + gap;
                        bool enabled = (i == 4) || isReady;
                        bool hov = enabled && (d->hoveredBtn == i);
                        COLORREF fill = surfaceBg, fg = enabled ? fgMain : fgDisabled;
                        if (enabled) {
                            if (i == 0) { // Copy primary terracotta fill tile
                                fill = hov ? RGB(218, 122, 94) : RGB(196, 108, 82);
                                fg = RGB(255, 255, 255);
                            } else if (i == 3) { // Delete danger
                                if (hov) { fill = RGB(165, 44, 48); fg = RGB(255, 255, 255); }
                                else { fg = RGB(224, 92, 96); }
                            } else if (hov) {
                                fill = btnHovBg;
                            }
                        }
                        if (fill != surfaceBg) fillPill(d->btns[i], fill, static_cast<int>(8 * sc));
                        SelectObject(dc, hfIcon);
                        SetTextColor(dc, fg);
                        DrawTextW(dc, icons[i], -1, &d->btns[i], DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    }

                    // BOTTOM: Square-edged pure fill-only Mimic Preview area with live state feedback
                    d->fillAreaRect = { 0, barH + gapY, w, ht };
                    bool areaHov = isReady && (d->hoveredBtn == 5);
                    SetDCBrushColor(dc, areaHov ? surfaceHov : surfaceBg);
                    FillRect(dc, &d->fillAreaRect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));

                    int areaH = d->fillAreaRect.bottom - d->fillAreaRect.top;
                    int iconH = static_cast<int>(38 * sc);
                    int noteH = static_cast<int>(22 * sc);
                    int bH = static_cast<int>(24 * sc);
                    int sp1 = static_cast<int>(10 * sc), sp2 = static_cast<int>(8 * sc);
                    int stackH = iconH + sp1 + noteH + sp2 + bH;
                    int stackTop = d->fillAreaRect.top + std::max<int>(static_cast<int>(10 * sc), (areaH - stackH) / 2);
                    int playCx = w / 2, playCy = stackTop + iconH / 2;

                    if (d->state == PostRecState::Ready) {
                        // Crisp, anti-aliased thick play triangle using cached per-window D2D resources
                        bool drewD2D = false;
                        if (d->d2dFac && d->d2dRT && d->d2dBr) {
                            RECT bindR{ 0, 0, w, ht };
                            if (SUCCEEDED(d->d2dRT->BindDC(dc, &bindR))) {
                                ID2D1PathGeometry* pTri = nullptr;
                                if (SUCCEEDED(d->d2dFac->CreatePathGeometry(&pTri)) && pTri) {
                                    ID2D1GeometrySink* sk = nullptr;
                                    if (SUCCEEDED(pTri->Open(&sk))) {
                                        float s = (areaHov ? 14.5f : 13.5f) * sc;
                                        float ox = 2.0f * sc;
                                        sk->BeginFigure(D2D1::Point2F(playCx - s * 0.72f + ox, playCy - s * 0.88f), D2D1_FIGURE_BEGIN_FILLED);
                                        sk->AddLine(D2D1::Point2F(playCx + s * 0.95f + ox, static_cast<float>(playCy)));
                                        sk->AddLine(D2D1::Point2F(playCx - s * 0.72f + ox, playCy + s * 0.88f));
                                        sk->EndFigure(D2D1_FIGURE_END_CLOSED);
                                        sk->Close(); sk->Release();
                                    }
                                    D2D1_COLOR_F triCol = dark
                                        ? (areaHov ? D2D1::ColorF(1.0f, 0.99f, 0.98f, 1.0f) : D2D1::ColorF(0.92f, 0.91f, 0.90f, 0.95f))
                                        : (areaHov ? D2D1::ColorF(0.08f, 0.08f, 0.10f, 1.0f) : D2D1::ColorF(0.18f, 0.18f, 0.22f, 0.95f));
                                    d->d2dBr->SetColor(triCol);
                                    d->d2dRT->BeginDraw();
                                    d->d2dRT->FillGeometry(pTri, d->d2dBr);
                                    d->d2dRT->DrawGeometry(pTri, d->d2dBr, 3.2f * sc, d->d2dRound);
                                    HRESULT d2dHr = d->d2dRT->EndDraw();
                                    if (SUCCEEDED(d2dHr)) drewD2D = true;
                                    else if (d2dHr == D2DERR_RECREATE_TARGET) { SafeRelease(&d->d2dBr); SafeRelease(&d->d2dRT); }
                                    pTri->Release();
                                }
                            }
                        }
                        if (!drewD2D) {
                            int ts = static_cast<int>(13 * sc);
                            POINT pts[3] = { { playCx - ts / 2, playCy - ts }, { playCx + ts, playCy }, { playCx - ts / 2, playCy + ts } };
                            SetDCBrushColor(dc, fgMain);
                            SetDCPenColor(dc, fgMain);
                            HGDIOBJ ob = SelectObject(dc, GetStockObject(DC_BRUSH)), op = SelectObject(dc, GetStockObject(DC_PEN));
                            Polygon(dc, pts, 3);
                            SelectObject(dc, op); SelectObject(dc, ob);
                        }
                    } else {
                        const wchar_t* centerGlyph = (d->state == PostRecState::Saving) ? L"\xE895" : L"\xE783";
                        SelectObject(dc, hfIcon);
                        SetTextColor(dc, (d->state == PostRecState::Failed) ? RGB(232, 108, 112) : RGB(224, 168, 110));
                        RECT rGlyph{ playCx - iconH / 2, stackTop, playCx + iconH / 2, stackTop + iconH };
                        DrawTextW(dc, centerGlyph, -1, &rGlyph, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    }

                    SelectObject(dc, hfTitle);
                    SetTextColor(dc, fgMain);
                    std::wstring headline;
                    if (d->state == PostRecState::Saving) {
                        const wchar_t* dots[4] = { L"", L".", L"..", L"..." };
                        headline = std::wstring(L"Finalizing recording") + dots[d->animTick & 3];
                    } else if (d->state == PostRecState::Failed) {
                        headline = L"Recording could not be saved";
                    } else if (!d->previewHeadline.empty()) {
                        headline = d->previewHeadline;
                    } else {
                        headline = d->preferDefaultPlayer
                            ? L"Plays in Default Player"
                            : L"Choose Player to Play";
                    }
                    RECT rNote{ pad, stackTop + iconH + sp1, w - pad, stackTop + iconH + sp1 + noteH };
                    DrawTextW(dc, headline.c_str(), -1, &rNote, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

                    // Compact status/meta pill badge (clean tonal fill, zero border, guaranteed inside bounds)
                    wchar_t badgeTxt[128]{};
                    COLORREF badgeFg = fgMuted;
                    if (d->state == PostRecState::Saving) {
                        swprintf_s(badgeTxt, L"Saving MP4  •  %02d:%02d", d->durationSec / 60, d->durationSec % 60);
                        badgeFg = RGB(224, 168, 110);
                    } else if (d->state == PostRecState::Failed) {
                        wcsncpy_s(badgeTxt, L"Check save folder permissions", _TRUNCATE);
                        badgeFg = RGB(232, 108, 112);
                    } else if (!d->statusMsg.empty()) {
                        wcsncpy_s(badgeTxt, d->statusMsg.c_str(), _TRUNCATE);
                        badgeFg = RGB(224, 132, 94);
                    } else if (d->hoveredBtn >= 0 && d->hoveredBtn < 5) {
                        const wchar_t* tips[5] = { L"Copy MP4 (Ctrl+C)", L"Save As", L"Open Folder", L"Delete", L"Close (Esc)" };
                        wcsncpy_s(badgeTxt, tips[d->hoveredBtn], _TRUNCATE);
                    } else {
                        double mb = static_cast<double>(d->fileSizeBytes) / (1024.0 * 1024.0);
                        swprintf_s(badgeTxt, L"%02d:%02d  •  %.2f MB", d->durationSec / 60, d->durationSec % 60, mb);
                    }
                    int bW = std::min<int>(w - pad * 2, std::max<int>(static_cast<int>(132 * sc), static_cast<int>((wcslen(badgeTxt) * 7 + 28) * sc)));
                    RECT rBadge{ (w - bW) / 2, rNote.bottom + sp2, (w + bW) / 2, rNote.bottom + sp2 + bH };
                    fillPill(rBadge, pillBg, bH);
                    SelectObject(dc, hfSub);
                    SetTextColor(dc, badgeFg);
                    DrawTextW(dc, badgeTxt, -1, &rBadge, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);

                    SelectObject(dc, oldF);
                }

                BitBlt(hdc, 0, 0, w, ht, dc, 0, 0, SRCCOPY);
                EndPaint(h, &ps);
                return 0;
            }
            case WM_LBUTTONDOWN:
                if (d) {
                    POINT pt{ GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
                    int hit = -1;
                    for (int i = 0; i < 5; ++i) if (PtInRect(&d->btns[i], pt)) { hit = i; break; }
                    if (hit < 0 && PtInRect(&d->fillAreaRect, pt)) hit = 5;
                    d->mouseDown = true;
                    d->isDragging = false;
                    d->downHit = hit;
                    GetCursorPos(&d->dragStartScreen);
                    RECT wr{}; GetWindowRect(h, &wr);
                    d->winStartOrigin = { wr.left, wr.top };
                    SetCapture(h);
                }
                return 0;
            case WM_MOUSEMOVE:
                if (d) {
                    if (d->mouseDown) {
                        POINT cur{}; GetCursorPos(&cur);
                        int dx = cur.x - d->dragStartScreen.x, dy = cur.y - d->dragStartScreen.y;
                        if (!d->isDragging && (dx * dx + dy * dy) >= 25) d->isDragging = true;
                        if (d->isDragging) {
                            // Drag-anywhere with exact Cursor Anchor & zero client repaints (SWP_NOREDRAW)
                            SetWindowPos(h, nullptr, d->winStartOrigin.x + dx, d->winStartOrigin.y + dy, 0, 0,
                                SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
                            return 0;
                        }
                    }
                    TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, h, 0 }; TrackMouseEvent(&tme);
                    POINT pt{ GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
                    int hov = -1;
                    for (int i = 0; i < 5; ++i) if (PtInRect(&d->btns[i], pt)) { hov = i; break; }
                    if (hov < 0 && PtInRect(&d->fillAreaRect, pt)) hov = 5;
                    if (hov != d->hoveredBtn) { d->hoveredBtn = hov; InvalidateRect(h, nullptr, FALSE); }
                    bool actionable = (hov == 4) || (hov >= 0 && d->state == PostRecState::Ready);
                    SetCursor(LoadCursorW(nullptr, actionable ? IDC_HAND : IDC_SIZEALL));
                }
                return 0;
            case WM_MOUSELEAVE:
                if (d && !d->mouseDown && d->hoveredBtn != -1) { d->hoveredBtn = -1; InvalidateRect(h, nullptr, FALSE); }
                return 0;
            case WM_CAPTURECHANGED:
                if (d) { d->mouseDown = false; d->isDragging = false; }
                return 0;
            case WM_LBUTTONUP:
                if (d) {
                    bool wasDrag = d->isDragging;
                    d->mouseDown = false;
                    d->isDragging = false;
                    if (GetCapture() == h) ReleaseCapture();
                    if (wasDrag) {
                        // Persist remembered position safely clamped to the active monitor's work area
                        RECT wr{}; GetWindowRect(h, &wr);
                        int rw = wr.right - wr.left, rh = wr.bottom - wr.top;
                        POINT ctr{ (wr.left + wr.right) / 2, (wr.top + wr.bottom) / 2 };
                        HMONITOR mon = MonitorFromPoint(ctr, MONITOR_DEFAULTTONEAREST);
                        MONITORINFO mi{}; mi.cbSize = sizeof(mi);
                        int nx = wr.left, ny = wr.top;
                        if (mon && GetMonitorInfoW(mon, &mi)) {
                            nx = std::clamp<int>(wr.left, mi.rcWork.left, std::max<int>(mi.rcWork.left, mi.rcWork.right - rw));
                            ny = std::clamp<int>(wr.top,  mi.rcWork.top,  std::max<int>(mi.rcWork.top,  mi.rcWork.bottom - rh));
                            if (nx != wr.left || ny != wr.top)
                                SetWindowPos(h, nullptr, nx, ny, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                        }

                        return 0;
                    }
                    POINT pt{ GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
                    int hit = -1;
                    for (int i = 0; i < 5; ++i) if (PtInRect(&d->btns[i], pt)) { hit = i; break; }
                    if (hit < 0 && PtInRect(&d->fillAreaRect, pt)) hit = 5;
                    if (hit == 4) {
                        DestroyWindow(h);
                        return 0;
                    }
                    if (d->state != PostRecState::Ready) return 0;
                    if (hit == 5) {
                        d->keepFileOnClose = true;
                        SetPostRecFeedback(h, d,
                            d->preferDefaultPlayer ? L"Opening in Default Player..." : L"Opening player picker...",
                            L"Launching playback");
                        if (!LaunchRecordingInPlayer(h, d->filePath, d->isTemporary, d->preferDefaultPlayer)) {
                            SetPostRecFeedback(h, d, L"Could Not Open Player", L"Check default MP4 app in Windows");
                        }
                    } else if (hit == 0) {
                        CopyFilePathToClipboard(d->filePath);
                        if (d->isTemporary) {
                            d->copiedToClipboard = true;
                            d->copiedClipSeq = GetClipboardSequenceNumber();
                        }
                        d->keepFileOnClose = true;
                        SetPostRecFeedback(h, d, L"Copied to Clipboard", L"Paste MP4 anywhere (Ctrl+V)");
                    } else if (hit == 1) {
                        std::wstring defDir = d->recordingsDir;
                        const wchar_t* slash = wcsrchr(d->filePath.c_str(), L'\\');
                        std::wstring leaf = slash ? (slash + 1) : d->filePath;
                        std::wstring initPath = defDir.empty() ? d->filePath : (defDir + L"\\" + leaf);
                        wchar_t dst[MAX_PATH]{}; wcsncpy_s(dst, initPath.c_str(), _TRUNCATE);
                        OPENFILENAMEW ofn{}; ofn.lStructSize = sizeof(ofn); ofn.hwndOwner = h;
                        ofn.lpstrFilter = L"MP4 Video (*.mp4)\0*.mp4\0"; ofn.lpstrFile = dst; ofn.nMaxFile = MAX_PATH;
                        ofn.Flags = OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR | OFN_PATHMUSTEXIST; ofn.lpstrDefExt = L"mp4";
                        if (GetSaveFileNameW(&ofn)) {
                            if (CopyFileW(d->filePath.c_str(), dst, FALSE)) {
                                if (d->isTemporary && _wcsicmp(d->filePath.c_str(), dst) != 0) {
                                    DeleteFileW(d->filePath.c_str());
                                }
                                d->filePath = dst;
                                d->isTemporary = false;
                                d->copiedToClipboard = false;
                                d->keepFileOnClose = true;
                                SetPostRecFeedback(h, d, L"Saved Recording", L"Saved to chosen folder");
                            }
                        }
                    } else if (hit == 2) {
                        d->keepFileOnClose = true;
                        std::wstring arg = L"/select,\"" + d->filePath + L"\"";
                        ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(), nullptr, SW_SHOWNORMAL);
                        SetPostRecFeedback(h, d, L"Opened in File Explorer", L"Folder highlighted");
                    } else if (hit == 3) {
                        d->keepFileOnClose = false;
                        DeleteFileW(d->filePath.c_str());
                        DestroyWindow(h);
                    }
                }
                return 0;
            case WM_KEYDOWN:
                if (d) {
                    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
                    if (wp == VK_ESCAPE) DestroyWindow(h);
                    else if (d->state == PostRecState::Ready && (wp == VK_SPACE || wp == VK_RETURN)) {
                        d->keepFileOnClose = true;
                        SetPostRecFeedback(h, d,
                            d->preferDefaultPlayer ? L"Opening in Default Player..." : L"Opening player picker...",
                            L"Launching playback");
                        if (!LaunchRecordingInPlayer(h, d->filePath, d->isTemporary, d->preferDefaultPlayer)) {
                            SetPostRecFeedback(h, d, L"Could Not Open Player", L"Check default MP4 app in Windows");
                        }
                    } else if (d->state == PostRecState::Ready && ctrl && wp == 'C') {
                        CopyFilePathToClipboard(d->filePath);
                        if (d->isTemporary) {
                            d->copiedToClipboard = true;
                            d->copiedClipSeq = GetClipboardSequenceNumber();
                        }
                        d->keepFileOnClose = true;
                        SetPostRecFeedback(h, d, L"Copied to Clipboard", L"Paste MP4 anywhere (Ctrl+V)");
                    }
                }
                return 0;
            case WM_NCDESTROY:
                UnregisterAuxWindow(h);
                KillTimer(h, kPostRecTimerAnim);
                KillTimer(h, kPostRecTimerStatus);
                if (d && d->isTemporary && !d->filePath.empty()) {
                    if (d->copiedToClipboard && !g_stopping.load() && g_hostWnd.load(std::memory_order_acquire)) {
                        // Keep file alive while CF_HDROP is on clipboard; HostWnd deletes it on WM_CLIPBOARDUPDATE.
                        auto* entry = new PendingClipTempRec{ d->filePath, d->copiedClipSeq };
                        if (!PostToHostWnd(WM_APP_TRACK_TEMP_CLIP_REC, 0, reinterpret_cast<LPARAM>(entry))) {
                            delete entry;
                        }
                    } else if (!d->keepFileOnClose || (d->copiedToClipboard && g_stopping.load())) {
                        DeleteFileW(d->filePath.c_str());
                    }
                }
                if (d) d->ReleaseCachedPaintResources();
                delete d;
                PostQuitMessage(0);
                return 0;
        }
        return DefWindowProcW(h, msg, wp, lp);
    }

    struct FinalizeRecWorkerParams {
        HWND targetHwnd = nullptr;
        std::wstring filePath;
    };

    static DWORD WINAPI FinalizeRecWorkerProc(LPVOID lp) {
        HRESULT coHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        auto* fp = static_cast<FinalizeRecWorkerParams*>(lp);
        g_recorder.Stop(false);
        WIN32_FILE_ATTRIBUTE_DATA fad{};
        ULONGLONG sz = 0;
        bool ok = false;
        if (!fp->filePath.empty() && GetFileAttributesExW(fp->filePath.c_str(), GetFileExInfoStandard, &fad)) {
            sz = (static_cast<ULONGLONG>(fad.nFileSizeHigh) << 32) | fad.nFileSizeLow;
            ok = (sz > 0);
        }
        if (fp->targetHwnd && IsWindow(fp->targetHwnd)) {
            PostMessageW(fp->targetHwnd, kPostRecMsgReady, ok ? 1 : 0, static_cast<LPARAM>(sz));
        }
        delete fp;
        if (SUCCEEDED(coHr)) CoUninitialize();
        return 0;
    }

    struct AsyncFinishRecParams {
        bool discard = false;
        std::wstring filePath;
        bool autoOpen = false;
        bool preferDefaultPlayer = true;
        std::wstring recordingsDir;
    };

    static DWORD WINAPI AsyncFinishRecProc(LPVOID lp) {
        HRESULT coHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        std::unique_ptr<AsyncFinishRecParams> p(static_cast<AsyncFinishRecParams*>(lp));
        int dur = static_cast<int>(g_recorder.elapsedSec.load());
        if (p->discard || p->filePath.empty()) {
            g_recorder.Stop(p->discard);
            if (SUCCEEDED(coHr)) CoUninitialize();
            return 0;
        }
        if (p->autoOpen) {
            g_recorder.Stop(false);
            LaunchRecordingInPlayer(nullptr, p->filePath, true, p->preferDefaultPlayer);
            if (SUCCEEDED(coHr)) CoUninitialize();
            return 0;
        }

        // Show the Post-Recording Flyout IMMEDIATELY in Saving state (zero blank screen!),
        // then finalize the MP4 on a background worker and transition live to Ready.
        {
            WNDCLASSEXW wc{}; wc.cbSize = sizeof(wc); wc.style = CS_HREDRAW | CS_VREDRAW;
            wc.lpfnWndProc = PostRecWndProc;
            wc.hInstance = g_modInstance; wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
            wc.lpszClassName = L"WhPrtScnPostRecReview";
            RegisterClassExW(&wc);
        }
        auto* data = new PostRecData{};
        data->filePath = p->filePath;
        data->durationSec = dur;
        data->fileSizeBytes = 0;
        data->state = PostRecState::Saving;
        data->preferDefaultPlayer = p->preferDefaultPlayer;
        data->recordingsDir = p->recordingsDir;
        std::wstring skDir;
        data->isTemporary = GetScreenSketchRecordingDir(skDir) && IsPathInsideDir(p->filePath, skDir);

        POINT cur{}; GetCursorPos(&cur);
        HMONITOR mon = MonitorFromPoint(cur, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{}; mi.cbSize = sizeof(mi);
        float monSc = 1.0f;
        if (mon) {
            UINT dx = 96, dy = 96;
            if (auto pGetDpi = GetDpiForMonitorProc(); pGetDpi && SUCCEEDED(pGetDpi(mon, 0, &dx, &dy)) && dx >= 72) monSc = std::max(1.0f, static_cast<float>(dx) / 96.0f);
        }
        int rw = static_cast<int>(std::round(380.0f * monSc));
        int rh = static_cast<int>(std::round(238.0f * monSc));
        // Spawn directly near the current cursor position, clamped safely inside the active monitor work area
        int sx = cur.x - rw / 2;
        int sy = cur.y - rh / 2;
        if (mon && GetMonitorInfoW(mon, &mi)) {
            int padEdge = static_cast<int>(12 * monSc);
            sx = std::clamp<int>(sx, mi.rcWork.left + padEdge, std::max<int>(mi.rcWork.left + padEdge, mi.rcWork.right - rw - padEdge));
            sy = std::clamp<int>(sy, mi.rcWork.top + padEdge,  std::max<int>(mi.rcWork.top + padEdge,  mi.rcWork.bottom - rh - padEdge));
        }
        HWND rhWnd = CreateWindowExW(WS_EX_TOOLWINDOW, L"WhPrtScnPostRecReview", L"",
            WS_POPUP, sx, sy, rw, rh, nullptr, nullptr, g_modInstance, data);
        if (rhWnd) {
            RegisterAuxWindow(rhWnd);
            ShowWindow(rhWnd, SW_SHOW);
            SetForegroundWindow(rhWnd);
            auto* fp = new FinalizeRecWorkerParams{ rhWnd, p->filePath };
            HANDLE fw = CreateThread(nullptr, 0, FinalizeRecWorkerProc, fp, 0, nullptr);
            if (fw) TrackAuxThread(fw);
            else { FinalizeRecWorkerProc(fp); }
            MSG m{};
            while (GetMessageW(&m, nullptr, 0, 0) > 0) { TranslateMessage(&m); DispatchMessageW(&m); }
        } else {
            g_recorder.Stop(false);
            delete data;
        }
        if (SUCCEEDED(coHr)) CoUninitialize();
        return 0;
    }

    void FinishNativeRecording(bool discard) {
        ++recSessionGen;
        ResetPrivacyFrameDiff();
        bool wasWaitingOcr = recWaitingForPrivacyOcr;
        recWaitingForPrivacyOcr = false;
        recStartingAsync = false;
        recPrivacyConsecFails = 0;
        recPhase = RecPhase::None;
        recLaserEnabled = false;
        if (wasWaitingOcr && !g_recorder.IsRunning()) {
            DestroyRecBar();
            Close(false);
            return;
        }
        std::wstring saved = lastRecordedFile;
        lastRecordedFile.clear();
        DestroyRecBar();
        Close(false); // Never block UI thread waiting for Media Foundation MP4 finalize!
        // Snapshot settings on UI thread so PostRec background thread never races on g_settings
        auto* params = new AsyncFinishRecParams{
            discard, saved,
            g_settings.postRecordingAutoOpen,
            g_settings.preferSnippingToolPlayer,
            ResolveRecordingsDir()
        };
        HANDLE th = CreateThread(nullptr, 0, AsyncFinishRecProc, params, 0, nullptr);
        if (th) TrackAuxThread(th);
        else { AsyncFinishRecProc(params); }
    }


    // ------------------------------------------------------------------------
    // Capture & Device Resources
    // ------------------------------------------------------------------------

    bool CaptureVirtualDesktop() {
        if (frozenDib) { DeleteObject(frozenDib); frozenDib = nullptr; frozenBits = nullptr; }
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        size_t imgBytes = 0;
        if (!CheckedImageBytes(vw, vh, 4, imgBytes)) return false;
        HDC screenDC = GetDC(nullptr); if (!screenDC) return false;
        HDC memDC = CreateCompatibleDC(screenDC); if (!memDC) { ReleaseDC(nullptr, screenDC); return false; }
        BITMAPINFO bmi{}; bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bmi.bmiHeader.biWidth = vw;
        bmi.bmiHeader.biHeight = -vh;
        bmi.bmiHeader.biPlanes = 1;
        bmi.bmiHeader.biBitCount = 32;
        bmi.bmiHeader.biCompression = BI_RGB;
        frozenDib = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &frozenBits, nullptr, 0);
        if (!frozenDib || !frozenBits) { DeleteDC(memDC); ReleaseDC(nullptr, screenDC); return false; }
        HGDIOBJ oldObj = SelectObject(memDC, frozenDib);
        bool ok = (oldObj && oldObj != HGDI_ERROR) &&
                  (BitBlt(memDC, 0, 0, vw, vh, screenDC, vx, vy, SRCCOPY | CAPTUREBLT) != FALSE);
        if (oldObj && oldObj != HGDI_ERROR) SelectObject(memDC, oldObj);
        DeleteDC(memDC); ReleaseDC(nullptr, screenDC);
        if (!ok) {
            DeleteObject(frozenDib); frozenDib = nullptr; frozenBits = nullptr;
            return false;
        }
        return true;
    }

    bool CreateDirectCompositionResources() {
        if (!hwnd || !renderer.factory || vw <= 0 || vh <= 0) return false;
        using D3D11CreateDeviceFn = HRESULT(WINAPI*)(IDXGIAdapter*, D3D_DRIVER_TYPE, HMODULE, UINT, const D3D_FEATURE_LEVEL*, UINT, UINT, ID3D11Device**, D3D_FEATURE_LEVEL*, ID3D11DeviceContext**);
        using DCompCreateDeviceFn = HRESULT(WINAPI*)(IDXGIDevice*, REFIID, void**);
        static D3D11CreateDeviceFn pD3D11Create = []() -> D3D11CreateDeviceFn {
            HMODULE m = LoadLibraryW(L"d3d11.dll");
            return m ? reinterpret_cast<D3D11CreateDeviceFn>(GetProcAddress(m, "D3D11CreateDevice")) : nullptr;
        }();
        static DCompCreateDeviceFn pDCompCreate = []() -> DCompCreateDeviceFn {
            HMODULE m = LoadLibraryW(L"dcomp.dll");
            return m ? reinterpret_cast<DCompCreateDeviceFn>(GetProcAddress(m, "DCompositionCreateDevice")) : nullptr;
        }();
        if (!pD3D11Create || !pDCompCreate) return false;

        ID2D1Factory1* factory1 = nullptr;
        if (FAILED(renderer.factory->QueryInterface(__uuidof(ID2D1Factory1), reinterpret_cast<void**>(&factory1))) || !factory1) return false;

        UINT flags = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
        D3D_FEATURE_LEVEL levels[] = { D3D_FEATURE_LEVEL_11_1, D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0 };
        HRESULT hr = pD3D11Create(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, levels, ARRAYSIZE(levels), D3D11_SDK_VERSION, &d3dDevice, nullptr, nullptr);
        if (FAILED(hr) || !d3dDevice) {
            hr = pD3D11Create(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, flags, levels, ARRAYSIZE(levels), D3D11_SDK_VERSION, &d3dDevice, nullptr, nullptr);
        }
        IDXGIDevice* dxgiDev = nullptr;
        IDXGIAdapter* dxgiAdp = nullptr;
        IDXGIFactory2* dxgiFac = nullptr;
        IDXGISurface* dxgiSurf = nullptr;
        bool ok = false;
        do {
            if (FAILED(hr) || !d3dDevice) break;
            if (FAILED(d3dDevice->QueryInterface(__uuidof(IDXGIDevice), reinterpret_cast<void**>(&dxgiDev))) || !dxgiDev) break;
            if (FAILED(dxgiDev->GetAdapter(&dxgiAdp)) || !dxgiAdp) break;
            if (FAILED(dxgiAdp->GetParent(__uuidof(IDXGIFactory2), reinterpret_cast<void**>(&dxgiFac))) || !dxgiFac) break;
            DXGI_SWAP_CHAIN_DESC1 scd{};
            scd.Width = static_cast<UINT>(vw);
            scd.Height = static_cast<UINT>(vh);
            scd.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            scd.Stereo = FALSE;
            scd.SampleDesc.Count = 1;
            scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            scd.BufferCount = 2;
            scd.Scaling = DXGI_SCALING_STRETCH;
            scd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
            scd.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
            if (FAILED(dxgiFac->CreateSwapChainForComposition(dxgiDev, &scd, nullptr, &dcompSwapChain)) || !dcompSwapChain) break;
            if (FAILED(factory1->CreateDevice(dxgiDev, &d2dDevice)) || !d2dDevice) break;
            if (FAILED(d2dDevice->CreateDeviceContext(D2D1_DEVICE_CONTEXT_OPTIONS_NONE, &d2dCtx)) || !d2dCtx) break;
            if (FAILED(dcompSwapChain->GetBuffer(0, __uuidof(IDXGISurface), reinterpret_cast<void**>(&dxgiSurf))) || !dxgiSurf) break;
            D2D1_BITMAP_PROPERTIES1 bp = D2D1::BitmapProperties1(
                D2D1_BITMAP_OPTIONS_TARGET | D2D1_BITMAP_OPTIONS_CANNOT_DRAW,
                D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
            if (FAILED(d2dCtx->CreateBitmapFromDxgiSurface(dxgiSurf, &bp, &dcompBackBuf)) || !dcompBackBuf) break;
            d2dCtx->SetTarget(dcompBackBuf);
            d2dCtx->SetDpi(96.0f, 96.0f);
            d2dCtx->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            if (FAILED(d2dCtx->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &brush)) || !brush) break;
            if (FAILED(pDCompCreate(dxgiDev, __uuidof(IDCompositionDevice), reinterpret_cast<void**>(&dcompDevice))) || !dcompDevice) break;
            if (FAILED(dcompDevice->CreateTargetForHwnd(hwnd, TRUE, &dcompTarget)) || !dcompTarget) break;
            if (FAILED(dcompDevice->CreateVisual(&dcompVisual)) || !dcompVisual) break;
            if (FAILED(dcompVisual->SetContent(dcompSwapChain))) break;
            if (FAILED(dcompTarget->SetRoot(dcompVisual))) break;
            if (FAILED(dcompDevice->Commit())) break;
            usingDComp = true;
            ok = true;
        } while (false);
        SafeRelease(&dxgiSurf); SafeRelease(&dxgiFac); SafeRelease(&dxgiAdp); SafeRelease(&dxgiDev); SafeRelease(&factory1);
        if (!ok) {
            if (d2dCtx) d2dCtx->SetTarget(nullptr);
            SafeRelease(&brush); SafeRelease(&dcompBackBuf); SafeRelease(&d2dCtx); SafeRelease(&d2dDevice);
            SafeRelease(&dcompVisual); SafeRelease(&dcompTarget); SafeRelease(&dcompDevice);
            SafeRelease(&dcompSwapChain); SafeRelease(&d3dDevice);
            usingDComp = false;
        }
        return ok;
    }

    bool CreateDeviceResources() {
        if (!hwnd || !renderer.factory) return false;
        if (mode == OverlayMode::LivePresent) {
            if (preferDComp && CreateDirectCompositionResources()) {
                RebuildFontsForDpi();
                return true;
            }
            // Fallback to WS_EX_LAYERED GDI DC render target if DirectComposition is unavailable
            LONG_PTR ex = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
            if ((ex & WS_EX_NOREDIRECTIONBITMAP) != 0 || (ex & WS_EX_LAYERED) == 0) {
                bool keepPass = pointerPassThrough;
                DestroyWindow(hwnd);
                DWORD fbEx = WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | (keepPass ? (WS_EX_TRANSPARENT | WS_EX_NOACTIVATE) : 0);
                hwnd = CreateWindowExW(fbEx, kOverlayClassName, L"PrintScreen Live Laser", WS_POPUP, vx, vy, vw, vh, nullptr, nullptr, g_modInstance, this);
                if (!hwnd) return false;
                if (recPhase == RecPhase::Recording || recPhase == RecPhase::Paused) {
                    SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
                    SetTimer(hwnd, kTimerRecTick, 250, nullptr);
                }
                if (animating) SetTimer(hwnd, kTimerAnim, ComputeNativeAnimIntervalMs(), nullptr);
                ShowWindow(hwnd, keepPass ? SW_SHOWNOACTIVATE : SW_SHOW);
                if (recBarHwnd && IsWindow(recBarHwnd)) {
                    SetWindowPos(recBarHwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                }
            }
            HDC screenDC = GetDC(nullptr);
            layeredDC = CreateCompatibleDC(screenDC);
            BITMAPINFO bmi{}; bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = vw;
            bmi.bmiHeader.biHeight = -vh;
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            layeredDib = CreateDIBSection(screenDC, &bmi, DIB_RGB_COLORS, &layeredBits, nullptr, 0);
            ReleaseDC(nullptr, screenDC);
            if (!layeredDC || !layeredDib || !layeredBits) { ReleaseDeviceResources(); return false; }
            oldLayeredBmp = SelectObject(layeredDC, layeredDib);
            D2D1_RENDER_TARGET_PROPERTIES dcProps = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
            if (FAILED(renderer.factory->CreateDCRenderTarget(&dcProps, &dcRT))) { ReleaseDeviceResources(); return false; }
            dcRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            if (FAILED(dcRT->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &brush))) { ReleaseDeviceResources(); return false; }
        } else {
            D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);
            D2D1_HWND_RENDER_TARGET_PROPERTIES hwndProps = D2D1::HwndRenderTargetProperties(hwnd, D2D1::SizeU(static_cast<UINT32>(vw), static_cast<UINT32>(vh)), D2D1_PRESENT_OPTIONS_IMMEDIATELY);
            if (FAILED(renderer.factory->CreateHwndRenderTarget(rtProps, hwndProps, &rt))) { ReleaseDeviceResources(); return false; }
            rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            if (FAILED(rt->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &brush))) { ReleaseDeviceResources(); return false; }
            size_t bmpBytes = 0; uint32_t bmpStride = 0;
            if (!CheckedImageBytes(vw, vh, 4, bmpBytes, &bmpStride)) { ReleaseDeviceResources(); return false; }
            D2D1_BITMAP_PROPERTIES bmpProps = D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
            if (FAILED(rt->CreateBitmap(D2D1::SizeU(static_cast<UINT32>(vw), static_cast<UINT32>(vh)), frozenBits, bmpStride, bmpProps, &frozenBitmap))) { ReleaseDeviceResources(); return false; }
        }
        RebuildFontsForDpi();
        return true;
    }

    using GetDpiForMonitorFn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static GetDpiForMonitorFn GetDpiForMonitorProc() {
        static GetDpiForMonitorFn pFn = []() -> GetDpiForMonitorFn {
            HMODULE sh = GetModuleHandleW(L"shcore.dll");
            if (!sh) sh = LoadLibraryW(L"shcore.dll");
            return sh ? reinterpret_cast<GetDpiForMonitorFn>(GetProcAddress(sh, "GetDpiForMonitor")) : nullptr;
        }();
        return pFn;
    }

    float GetMonitorDpiScaleAt(float refX, float refY) const {
        auto pGetDpiForMonitor = GetDpiForMonitorProc();
        POINT pt{ static_cast<LONG>(std::round(refX)) + vx, static_cast<LONG>(std::round(refY)) + vy };
        HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        if (mon && pGetDpiForMonitor) {
            UINT dpiX = 96, dpiY = 96;
            if (SUCCEEDED(pGetDpiForMonitor(mon, 0, &dpiX, &dpiY)) && dpiX >= 72 && dpiX <= 480) {
                return std::max(1.0f, static_cast<float>(dpiX) / 96.0f);
            }
        }
        UINT dpi = hwnd ? GetDpiForWindow(hwnd) : 96;
        return std::max(1.0f, static_cast<float>(dpi) / 96.0f);
    }

    float GetActiveMonitorDpiScale() const {
        if (hasSelection && mode == OverlayMode::FreezeCapture) {
            return GetMonitorDpiScaleAt((cropRect.left + cropRect.right) * 0.5f, (cropRect.top + cropRect.bottom) * 0.5f);
        }
        return GetMonitorDpiScaleAt(lastMouse.x, lastMouse.y);
    }

    void SyncActiveMonitorDpi() {
        float targetScale = GetActiveMonitorDpiScale();
        if (std::fabs(targetScale - dpiScale) > 0.02f) {
            RebuildFontsForDpi(targetScale);
        }
    }

    void RefreshAnimIntervalCache() {
        DEVMODEW dm{}; dm.dmSize = sizeof(dm);
        DWORD hz = 60;
        if (EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &dm) && dm.dmDisplayFrequency >= 30) {
            hz = std::min<DWORD>(dm.dmDisplayFrequency, 60);
        }
        cachedAnimIntervalMs = std::max<UINT>(16, static_cast<UINT>(1000 / hz));
    }

    void RebuildFontsForDpi(float overrideScale = 0.0f) {
        dpiScale = (overrideScale >= 1.0f) ? overrideScale : GetActiveMonitorDpiScale();
        RefreshAnimIntervalCache();
        SafeRelease(&iconFont); SafeRelease(&uiFont); SafeRelease(&headingFont); SafeRelease(&subFont);
        if (!renderer.dwrite) return;
        renderer.dwrite->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 12.5f * dpiScale, L"en-us", &uiFont);
        if (uiFont) { uiFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER); uiFont->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); }
        renderer.dwrite->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_BOLD, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 11.5f * dpiScale, L"en-us", &headingFont);
        if (headingFont) { headingFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING); headingFont->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); }
        renderer.dwrite->CreateTextFormat(L"Segoe UI", nullptr, DWRITE_FONT_WEIGHT_REGULAR, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 10.8f * dpiScale, L"en-us", &subFont);
        if (subFont) { subFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING); subFont->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); }
        const wchar_t* iconFamily = L"Segoe Fluent Icons";
        IDWriteFontCollection* sysFonts = nullptr;
        if (SUCCEEDED(renderer.dwrite->GetSystemFontCollection(&sysFonts)) && sysFonts) {
            UINT32 idx = 0; BOOL exists = FALSE;
            if (FAILED(sysFonts->FindFamilyName(L"Segoe Fluent Icons", &idx, &exists)) || !exists) iconFamily = L"Segoe MDL2 Assets";
            sysFonts->Release();
        }
        renderer.dwrite->CreateTextFormat(iconFamily, nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, 14.5f * dpiScale, L"en-us", &iconFont);
        if (iconFont) { iconFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER); iconFont->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); }
    }

    void ReleaseDeviceResources() {
        renderer.ClearDeviceCaches();
        SafeRelease(&cachedCropMaskGeom); SafeRelease(&cachedCropOutlineGeom); cachedCropMaskKey = 0;
        SafeRelease(&staticShapesBrush); SafeRelease(&staticShapesRT); staticShapesKey = 0; staticShapesW = staticShapesH = 0;
        SafeRelease(&iconFont); SafeRelease(&uiFont); SafeRelease(&headingFont); SafeRelease(&subFont); SafeRelease(&frozenBitmap);
        if (d2dCtx) d2dCtx->SetTarget(nullptr);
        SafeRelease(&brush); SafeRelease(&dcRT); SafeRelease(&rt);
        SafeRelease(&dcompBackBuf); SafeRelease(&d2dCtx); SafeRelease(&d2dDevice);
        SafeRelease(&dcompVisual); SafeRelease(&dcompTarget); SafeRelease(&dcompDevice);
        SafeRelease(&dcompSwapChain); SafeRelease(&d3dDevice);
        usingDComp = false;
        if (layeredDC && oldLayeredBmp) { SelectObject(layeredDC, oldLayeredBmp); oldLayeredBmp = nullptr; }
        if (layeredDib) { DeleteObject(layeredDib); layeredDib = nullptr; layeredBits = nullptr; }
        if (layeredDC)  { DeleteDC(layeredDC); layeredDC = nullptr; }
    }

    // ------------------------------------------------------------------------
    // Helpers, Auto-Hide (Excluded for Eraser!), Clamping & Undo/Redo
    // ------------------------------------------------------------------------

    bool IsActivelyInteracting() const {
        // Only auto-hide toolbar once drag/draw intent is actually detected (>= 5px move); never flash on single/double clicks!
        if (selectingRegion || activeCropHandle != CropHandle::None || isLaserDown || isLassoDragging) return true;
        return interactionIntentActive && (isDrawing || isDraggingShape || isDraggingGroup);
    }

    Vec2 ClampToScreenshotArea(float x, float y) const {
        if (mode == OverlayMode::FreezeCapture && hasSelection) {
            return {
                std::clamp(x, std::min(cropRect.left, cropRect.right), std::max(cropRect.left, cropRect.right)),
                std::clamp(y, std::min(cropRect.top, cropRect.bottom), std::max(cropRect.top, cropRect.bottom))
            };
        }
        return { std::clamp(x, 0.0f, static_cast<float>(vw)), std::clamp(y, 0.0f, static_cast<float>(vh)) };
    }

    void UpdateToolbarVisibilityTarget() {
        if (mode == OverlayMode::ColorPicker || toolbarManualHide) { toolbarTargetAlpha = 0.0f; StartAnimTimer(); return; }
        if (mode == OverlayMode::LivePresent) toolbarTargetAlpha = (pointerPassThrough || IsActivelyInteracting()) ? 0.0f : 1.0f;
        else toolbarTargetAlpha = (hasSelection && prePrimary != PreCapturePrimary::Ocr && !IsActivelyInteracting()) ? 1.0f : 0.0f;
        StartAnimTimer();
    }

    UINT ComputeNativeAnimIntervalMs() const {
        if (lowTier) return 33; // 30 fps on Low-Tier
        return std::max<UINT>(16, cachedAnimIntervalMs);
    }

    void StartAnimTimer() {
        if (hwnd && !animating) {
            animating = true;
            lastAnimSec = g_clock.NowSec();
            SetTimer(hwnd, kTimerAnim, ComputeNativeAnimIntervalMs(), nullptr);
        }
    }
    void StopAnimTimer() { if (hwnd && animating) { KillTimer(hwnd, kTimerAnim); animating = false; } }

    void RequestRepaint() {
        if (!hwnd || !active) return;
        if (mode == OverlayMode::LivePresent) Render();
        else InvalidateRect(hwnd, nullptr, FALSE);
    }

    // N08: Dirty-region invalidation for FreezeCapture active drawing (avoids full-desktop invalidation on mouse moves)
    void RequestRepaintRect(const D2D1_RECT_F& r, float pad = 32.0f) {
        if (!hwnd || !active) return;
        if (mode == OverlayMode::LivePresent) {
            RECT d{};
            d.left   = std::max(0, static_cast<int>(std::floor(r.left - pad)));
            d.top    = std::max(0, static_cast<int>(std::floor(r.top - pad)));
            d.right  = std::min(vw, static_cast<int>(std::ceil(r.right + pad)));
            d.bottom = std::min(vh, static_cast<int>(std::ceil(r.bottom + pad)));
            if (d.right > d.left && d.bottom > d.top) { lastLayeredDirtyRect = d; hasLastLayeredDirty = true; }
            Render(); return;
        }
        RECT dirty{};
        dirty.left   = std::max(0, static_cast<int>(std::floor(r.left - pad)));
        dirty.top    = std::max(0, static_cast<int>(std::floor(r.top - pad)));
        dirty.right  = std::min(vw, static_cast<int>(std::ceil(r.right + pad)));
        dirty.bottom = std::min(vh, static_cast<int>(std::ceil(r.bottom + pad)));
        if (dirty.right > dirty.left && dirty.bottom > dirty.top) {
            InvalidateRect(hwnd, &dirty, FALSE);
        } else {
            InvalidateRect(hwnd, nullptr, FALSE);
        }
    }

    // Resolve the monitor containing (refX, refY) in overlay-local coordinates (work area or full bounds)
    D2D1_RECT_F GetMonitorRectAt(float refX, float refY, bool workArea = true) const {
        POINT pt{ static_cast<LONG>(std::round(refX)) + vx, static_cast<LONG>(std::round(refY)) + vy };
        HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{}; mi.cbSize = sizeof(mi);
        if (mon && GetMonitorInfoW(mon, &mi)) {
            const RECT& r = workArea ? mi.rcWork : mi.rcMonitor;
            return D2D1::RectF(
                static_cast<float>(r.left - vx), static_cast<float>(r.top - vy),
                static_cast<float>(r.right - vx), static_cast<float>(r.bottom - vy));
        }
        return D2D1::RectF(0.0f, 0.0f, static_cast<float>(vw), static_cast<float>(vh));
    }

    // Active monitor for UI chrome: follows cropRect when selected, otherwise follows cursor
    D2D1_RECT_F GetActiveMonitorRect(bool workArea = true) const {
        if (hasSelection && mode == OverlayMode::FreezeCapture) {
            return GetMonitorRectAt((cropRect.left + cropRect.right) * 0.5f, (cropRect.top + cropRect.bottom) * 0.5f, workArea);
        }
        return GetMonitorRectAt(lastMouse.x, lastMouse.y, workArea);
    }

    D2D1_RECT_F ToastBounds() const {
        D2D1_RECT_F mon = GetActiveMonitorRect(true);
        float w = 270.0f * dpiScale, h = 32.0f * dpiScale;
        float cx = (mon.left + mon.right) * 0.5f;
        float y = mon.bottom - h - 22.0f * dpiScale;
        if (toolbarRect.bottom > y - 20.0f * dpiScale && toolbarRect.left < mon.right && toolbarRect.right > mon.left)
            y = mon.top + 20.0f * dpiScale;
        float x0 = std::clamp(cx - w * 0.5f, mon.left + 8.0f * dpiScale, std::max(mon.left + 8.0f * dpiScale, mon.right - w - 8.0f * dpiScale));
        return D2D1::RectF(x0, y, x0 + w, y + h);
    }

    void ShowToast(const wchar_t* msg, double durationSec = 1.4) {
        double now = g_clock.NowSec();
        toastText = msg;
        toastStartSec = now;
        toastFadeOutStartSec = now + std::max(0.25, durationSec);
        toastEndSec = toastFadeOutStartSec + 0.22;
        if (hwnd) {
            SetTimer(hwnd, kTimerToast, static_cast<UINT>(std::max(250.0, durationSec * 1000.0)), nullptr);
            StartAnimTimer();
            RequestRepaint();
        }
    }

    bool ComputeTargetTooltip(const wchar_t*& outTxt, float& outX, float& outY, float& outW) const {
        outTxt = nullptr;
        D2D1_RECT_F tipAnchor{};
        if (IsActivelyInteracting()) return false;
        if (hoveredFlyout >= 0 && hoveredFlyout < static_cast<int>(flyoutItems.size()) && !showWindowPicker) {
            outTxt = flyoutItems[hoveredFlyout].tooltip; tipAnchor = flyoutItems[hoveredFlyout].rect;
        } else if (hoveredButton >= 0 && hoveredButton < static_cast<int>(toolbarButtons.size())) {
            outTxt = toolbarButtons[hoveredButton].tooltip; tipAnchor = toolbarButtons[hoveredButton].rect;
        } else if (hoveredPreBtn >= 0 && hoveredPreBtn < static_cast<int>(preCaptureButtons.size())) {
            outTxt = preCaptureButtons[hoveredPreBtn].tooltip; tipAnchor = preCaptureButtons[hoveredPreBtn].rect;
        } else if (focusedToolbarBtn >= 0 && focusedToolbarBtn < static_cast<int>(toolbarButtons.size())) {
            outTxt = toolbarButtons[focusedToolbarBtn].tooltip; tipAnchor = toolbarButtons[focusedToolbarBtn].rect;
        }
        if (!outTxt || !outTxt[0]) return false;
        D2D1_RECT_F mon = GetMonitorRectAt((tipAnchor.left + tipAnchor.right) * 0.5f, (tipAnchor.top + tipAnchor.bottom) * 0.5f, true);
        float tipH = 24.0f * dpiScale;
        outW = std::max(72.0f, static_cast<float>(wcslen(outTxt)) * 7.0f) * dpiScale;
        outX = std::clamp((tipAnchor.left + tipAnchor.right - outW) * 0.5f, mon.left + 8.0f, std::max(mon.left + 8.0f, mon.right - outW - 8.0f));
        outY = tipAnchor.top - tipH - 10.0f * dpiScale;
        if (outY < mon.top + 8.0f) outY = tipAnchor.bottom + 10.0f * dpiScale;
        return true;
    }

    void PruneEmptyTextShapes() {
        shapes.erase(std::remove_if(shapes.begin(), shapes.end(), [](const Shape& s) { return s.type == ToolType::Text && s.text.empty(); }), shapes.end());
    }

    bool NeedsAnimationFrame() const {
        if (std::fabs(toolbarAnimT - toolbarTargetAlpha) > 0.003f) return true;
        if (std::fabs(fillColorSlotT - fillColorSlotTarget) > 0.003f) return true;
        if (std::fabs(expandSlotT - (toolbarExpanded ? 1.0f : 0.0f)) > 0.003f) return true;
        if (std::fabs(dimBadgeT - dimBadgeTarget) > 0.003f) return true;
        if (toolbarRect.right > toolbarRect.left && std::fabs(toolbarVisualW - (toolbarRect.right - toolbarRect.left)) > 0.35f) return true;
        auto isTier1Tool = [](ButtonAction a) {
            return a >= ButtonAction::ToolSelect && a <= ButtonAction::ToolEraser;
        };
        float hoverTargetA = 0.0f;
        if (hoveredButton >= 0 && hoveredButton < static_cast<int>(toolbarButtons.size())) {
            const auto& hb = toolbarButtons[hoveredButton];
            if (!hb.isActive && !hb.isPrimary && hb.alphaScale >= 0.35f) {
                hoverTargetA = 1.0f;
                float relX = hb.rect.left - toolbarRect.left;
                if (std::fabs(hoverPillX - relX) > 0.35f || std::fabs(hoverPillW - (hb.rect.right - hb.rect.left)) > 0.35f)
                    return true;
            }
        }
        if (std::fabs(hoverPillAlpha - hoverTargetA) > 0.008f) return true;
        for (const auto& b : toolbarButtons) {
            if (b.isActive && isTier1Tool(b.action) && activePillInitialized) {
                float relX = b.rect.left - toolbarRect.left;
                if (std::fabs(activePillX - relX) > 0.35f || std::fabs(activePillW - (b.rect.right - b.rect.left)) > 0.35f)
                    return true;
                break;
            }
        }
        float preTarget = (!preCaptureButtons.empty()) ? 1.0f : 0.0f;
        if (std::fabs(preAnimT - preTarget) > 0.003f) return true;
        if (!preCaptureButtons.empty() && preVisualW > 1.0f && std::fabs(preVisualW - (preCaptureRect.right - preCaptureRect.left)) > 0.35f) return true;
        float preHovTarget = (hoveredPreBtn >= 0 && hoveredPreBtn < static_cast<int>(preCaptureButtons.size()) && !preCaptureButtons[hoveredPreBtn].isActive) ? 1.0f : 0.0f;
        if (std::fabs(preHoverAlpha - preHovTarget) > 0.008f) return true;
        if (preHovTarget > 0.5f) {
            const auto& pb = preCaptureButtons[hoveredPreBtn];
            if (std::fabs(preHoverX - pb.rect.left) > 0.35f || std::fabs(preHoverW - (pb.rect.right - pb.rect.left)) > 0.35f)
                return true;
        }
        bool flyoutVisible = !flyoutItems.empty() && !inlineColorSampling;
        if (std::fabs(flyoutAnimT - (flyoutVisible ? 1.0f : 0.0f)) > 0.003f) return true;
        if (flyoutVisible && flyoutVisualInitialized &&
            (std::fabs(flyoutVisualX - flyoutRect.left) > 0.35f ||
             std::fabs(flyoutVisualY - flyoutRect.top) > 0.35f ||
             std::fabs(flyoutVisualW - (flyoutRect.right - flyoutRect.left)) > 0.35f ||
             std::fabs(flyoutVisualH - (flyoutRect.bottom - flyoutRect.top)) > 0.35f))
            return true;
        if (std::fabs(settingsScrimT - (showSettingsFlyout ? 1.0f : 0.0f)) > 0.003f) return true;
        bool wantFlyHover = (hoveredFlyout >= 0 && hoveredFlyout < static_cast<int>(flyoutItems.size()) &&
                             !showSettingsFlyout && !showWindowPicker &&
                             !flyoutItems[hoveredFlyout].isSlider && !flyoutItems[hoveredFlyout].isSpectrum &&
                             !flyoutItems[hoveredFlyout].isSwatch && !flyoutItems[hoveredFlyout].isCustomSwatch &&
                             !flyoutItems[hoveredFlyout].isActive && !flyoutItems[hoveredFlyout].isDanger);
        if (std::fabs(flyoutHoverAlpha - (wantFlyHover ? 1.0f : 0.0f)) > 0.008f) return true;
        if (wantFlyHover) {
            const auto& hf = flyoutItems[hoveredFlyout];
            if (std::fabs(flyoutHoverX - (hf.rect.left - flyoutRect.left)) > 0.35f ||
                std::fabs(flyoutHoverY - (hf.rect.top - flyoutRect.top)) > 0.35f)
                return true;
        }
        const wchar_t* tipTxt = nullptr; float tx = 0, ty = 0, tw = 0;
        bool hasTip = ComputeTargetTooltip(tipTxt, tx, ty, tw);
        if (std::fabs(tipVisualT - (hasTip ? 1.0f : 0.0f)) > 0.003f) return true;
        if (hasTip && tipVisualInit && (std::fabs(tipVisualX - tx) > 0.35f || std::fabs(tipVisualY - ty) > 0.35f || std::fabs(tipVisualW - tw) > 0.35f))
            return true;
        if (!toastText.empty()) {
            double now = g_clock.NowSec();
            if (now < toastStartSec + 0.17 || (now >= toastFadeOutStartSec && now < toastEndSec + 0.02))
                return true;
        }
        if (IsPreCaptureHintAnimActive() || preHintFadeAlpha > 0.005f) return true;
        if (!laserTrail.empty()) return true;
        if (isEditingText || ocrExtracting || ocrDelayPending || recPhase == RecPhase::Countdown) return true;
        if (currentTool == ToolType::Eraser && autoEraseMode && hasSelection) return true;
        for (const auto& s : shapes) if (s.autoFade) return true;
        return false;
    }

    void PushUndo() {
        const UndoSnapshot* prev = undoStack.empty() ? nullptr : &undoStack.back();
        UndoSnapshot snap = CaptureUndoSnapshot(shapes, prev);
        undoTotalBytes += snap.approxBytes;
        undoStack.push_back(std::move(snap));
        TrimHistoryStack(undoStack, undoTotalBytes);
        redoStack.clear();
        redoTotalBytes = 0;
    }

    void Undo() {
        if (undoStack.empty()) return;
        const UndoSnapshot* prevRedo = redoStack.empty() ? nullptr : &redoStack.back();
        UndoSnapshot rSnap = CaptureUndoSnapshot(shapes, prevRedo);
        redoTotalBytes += rSnap.approxBytes;
        redoStack.push_back(std::move(rSnap));
        TrimHistoryStack(redoStack, redoTotalBytes);
        UndoSnapshot restore = std::move(undoStack.back());
        undoTotalBytes = (undoTotalBytes > restore.approxBytes) ? (undoTotalBytes - restore.approxBytes) : 0;
        undoStack.pop_back();
        shapes = MaterializeUndoSnapshot(restore);
        eraserUndoPushed = false;
        selectedShapeId = 0; selectedIds.clear(); isEditingText = false;
        RequestRepaint();
    }

    void Redo() {
        if (redoStack.empty()) return;
        const UndoSnapshot* prevUndo = undoStack.empty() ? nullptr : &undoStack.back();
        UndoSnapshot curSnap = CaptureUndoSnapshot(shapes, prevUndo);
        undoTotalBytes += curSnap.approxBytes;
        undoStack.push_back(std::move(curSnap));
        TrimHistoryStack(undoStack, undoTotalBytes);
        UndoSnapshot restore = std::move(redoStack.back());
        redoTotalBytes = (redoTotalBytes > restore.approxBytes) ? (redoTotalBytes - restore.approxBytes) : 0;
        redoStack.pop_back();
        shapes = MaterializeUndoSnapshot(restore);
        eraserUndoPushed = false;
        selectedShapeId = 0; selectedIds.clear(); isEditingText = false;
        RequestRepaint();
    }

    Shape* FindShapeById(uint32_t id) { for (auto& s : shapes) if (s.id == id) return &s; return nullptr; }
    const Shape* FindShapeById(uint32_t id) const { for (const auto& s : shapes) if (s.id == id) return &s; return nullptr; }

    static float BindingGapForShape(const Shape& box) {
        // Excalidraw-style gap: BASE_BINDING_GAP (5px) + strokeWidth / 2 so arrowheads never stab into borders
        bool noOutline = (box.fillPattern == FillPattern::DimmedTint && box.hideOutlineOnTint);
        return 5.0f + (noOutline ? 0.0f : (box.strokeWidth * 0.5f));
    }

    static Vec2 GetAnchorPoint(const Shape& box, AnchorSide side) {
        D2D1_RECT_F r = box.NormalizedRect();
        float cx = (r.left + r.right) * 0.5f, cy = (r.top + r.bottom) * 0.5f;
        float gap = BindingGapForShape(box);
        switch (side) {
            case AnchorSide::Top:    return { cx, r.top - gap };
            case AnchorSide::Right:  return { r.right + gap, cy };
            case AnchorSide::Bottom: return { cx, r.bottom + gap };
            case AnchorSide::Left:   return { r.left - gap, cy };
            default:                 return { cx, cy };
        }
    }

    // Excalidraw-style proportional edge/body binding with gap & true ellipse perimeter projection
    bool FindSnapAnchor(float px, float py, uint32_t ignoreId, uint32_t& outShapeId, AnchorSide& outSide, Vec2& outPt, float* outRelX = nullptr, float* outRelY = nullptr) const {
        float bestDist = std::max(24.0f, kBindSnapDist);
        bool found = false;
        const AnchorSide sides[] = { AnchorSide::Top, AnchorSide::Right, AnchorSide::Bottom, AnchorSide::Left };
        for (int i = static_cast<int>(shapes.size()) - 1; i >= 0; --i) {
            const auto& s = shapes[i];
            if (s.id == ignoreId || (s.type != ToolType::Rect && s.type != ToolType::Ellipse && s.type != ToolType::Diamond)) continue;
            D2D1_RECT_F r = s.NormalizedRect();
            float rcx = (r.left + r.right) * 0.5f, rcy = (r.top + r.bottom) * 0.5f;
            Vec2 lp = (std::fabs(s.rotationDeg) > 0.05f) ? RotatePoint(px, py, rcx, rcy, -s.rotationDeg) : Vec2{ px, py };
            float rw = std::max(1.0f, r.right - r.left), rh = std::max(1.0f, r.bottom - r.top);
            float gap = BindingGapForShape(s);
            // 1. Prefer snapping to the 4 cardinal edge midpoints (in local space, rotated back to world)
            for (AnchorSide side : sides) {
                Vec2 aLocal = GetAnchorPoint(s, side);
                float d = Dist2D(lp.x, lp.y, aLocal.x, aLocal.y);
                if (d < bestDist) {
                    bestDist = d; outShapeId = s.id; outSide = side;
                    outPt = (std::fabs(s.rotationDeg) > 0.05f) ? RotatePoint(aLocal.x, aLocal.y, rcx, rcy, s.rotationDeg) : aLocal;
                    if (outRelX) *outRelX = (aLocal.x - r.left) / rw;
                    if (outRelY) *outRelY = (aLocal.y - r.top) / rh;
                    found = true;
                }
            }
            if (found) continue;
            // 2. Otherwise project onto true ellipse perimeter or rect perimeter/interior (within 18px)
            if (s.type == ToolType::Ellipse) {
                float rx = std::max(2.0f, rw * 0.5f), ry = std::max(2.0f, rh * 0.5f);
                float dx = lp.x - rcx, dy = lp.y - rcy;
                float normDist = std::sqrt((dx * dx) / ((rx + 18.0f) * (rx + 18.0f)) + (dy * dy) / ((ry + 18.0f) * (ry + 18.0f)));
                if (normDist <= 1.0f) {
                    float ang = std::atan2(dy * rx, dx * ry);
                    float ex = rcx + (rx + gap) * std::cos(ang);
                    float ey = rcy + (ry + gap) * std::sin(ang);
                    outShapeId = s.id; outSide = AnchorSide::None;
                    outPt = (std::fabs(s.rotationDeg) > 0.05f) ? RotatePoint(ex, ey, rcx, rcy, s.rotationDeg) : Vec2{ ex, ey };
                    if (outRelX) *outRelX = (ex - r.left) / rw;
                    if (outRelY) *outRelY = (ey - r.top) / rh;
                    return true;
                }
            } else if (PointInRectF(lp.x, lp.y, D2D1::RectF(r.left - 18.0f, r.top - 18.0f, r.right + 18.0f, r.bottom + 18.0f))) {
                float cx = std::clamp(lp.x, r.left, r.right), cy = std::clamp(lp.y, r.top, r.bottom);
                outShapeId = s.id; outSide = AnchorSide::None;
                outPt = (std::fabs(s.rotationDeg) > 0.05f) ? RotatePoint(cx, cy, rcx, rcy, s.rotationDeg) : Vec2{ cx, cy };
                if (outRelX) *outRelX = (cx - r.left) / rw;
                if (outRelY) *outRelY = (cy - r.top) / rh;
                return true;
            }
        }
        return found;
    }

    void UpdateBoundArrows() {
        for (auto& s : shapes) {
            if (s.type != ToolType::Arrow) continue;
            if (s.startBindId != 0) {
                if (Shape* t = FindShapeById(s.startBindId)) {
                    D2D1_RECT_F r = t->NormalizedRect();
                    Vec2 pt = (s.startAnchor != AnchorSide::None)
                        ? GetAnchorPoint(*t, s.startAnchor)
                        : Vec2{ r.left + s.startRelX * (r.right - r.left), r.top + s.startRelY * (r.bottom - r.top) };
                    if (std::fabs(t->rotationDeg) > 0.05f) {
                        pt = RotatePoint(pt.x, pt.y, (r.left + r.right) * 0.5f, (r.top + r.bottom) * 0.5f, t->rotationDeg);
                    }
                    s.x1 = pt.x; s.y1 = pt.y;
                } else { s.startBindId = 0; s.startAnchor = AnchorSide::None; }
            }
            if (s.endBindId != 0) {
                if (Shape* t = FindShapeById(s.endBindId)) {
                    D2D1_RECT_F r = t->NormalizedRect();
                    Vec2 pt = (s.endAnchor != AnchorSide::None)
                        ? GetAnchorPoint(*t, s.endAnchor)
                        : Vec2{ r.left + s.endRelX * (r.right - r.left), r.top + s.endRelY * (r.bottom - r.top) };
                    if (std::fabs(t->rotationDeg) > 0.05f) {
                        pt = RotatePoint(pt.x, pt.y, (r.left + r.right) * 0.5f, (r.top + r.bottom) * 0.5f, t->rotationDeg);
                    }
                    s.x2 = pt.x; s.y2 = pt.y;
                } else { s.endBindId = 0; s.endAnchor = AnchorSide::None; }
            }
        }
    }

    // ------------------------------------------------------------------------
    // Hit Testing & Fast Non-Laggy Stroke-Split Eraser
    // ------------------------------------------------------------------------

    CropHandle HitTestCropHandle(float x, float y) const {
        if (!hasSelection || mode != OverlayMode::FreezeCapture) return CropHandle::None;
        const float hr = 9.0f * dpiScale;
        float mx = (cropRect.left + cropRect.right) * 0.5f, my = (cropRect.top + cropRect.bottom) * 0.5f;
        if (Dist2D(x, y, cropRect.left, cropRect.top) <= hr) return CropHandle::NW;
        if (Dist2D(x, y, cropRect.right, cropRect.top) <= hr) return CropHandle::NE;
        if (Dist2D(x, y, cropRect.right, cropRect.bottom) <= hr) return CropHandle::SE;
        if (Dist2D(x, y, cropRect.left, cropRect.bottom) <= hr) return CropHandle::SW;
        if (Dist2D(x, y, mx, cropRect.top) <= hr) return CropHandle::N;
        if (Dist2D(x, y, cropRect.right, my) <= hr) return CropHandle::E;
        if (Dist2D(x, y, mx, cropRect.bottom) <= hr) return CropHandle::S;
        if (Dist2D(x, y, cropRect.left, my) <= hr) return CropHandle::W;
        if (std::fabs(y - cropRect.top) <= 5.0f && x >= cropRect.left && x <= cropRect.right) return CropHandle::N;
        if (std::fabs(y - cropRect.bottom) <= 5.0f && x >= cropRect.left && x <= cropRect.right) return CropHandle::S;
        if (std::fabs(x - cropRect.left) <= 5.0f && y >= cropRect.top && y <= cropRect.bottom) return CropHandle::W;
        if (std::fabs(x - cropRect.right) <= 5.0f && y >= cropRect.top && y <= cropRect.bottom) return CropHandle::E;
        return CropHandle::None;
    }

    bool IsCursorNearCropBorder(float x, float y) const {
        if (!hasSelection) return false;
        float pad = 34.0f * dpiScale;
        return PointInRectF(x, y, D2D1::RectF(cropRect.left - pad, cropRect.top - pad, cropRect.right + pad, cropRect.bottom + pad)) &&
               !PointInRectF(x, y, D2D1::RectF(cropRect.left + pad, cropRect.top + pad, cropRect.right - pad, cropRect.bottom - pad));
    }

    bool HitTestShape(const Shape& s, float x, float y) const {
        float tol = std::max(9.0f, s.strokeWidth + 6.0f);
        if (s.type == ToolType::StepBadge) {
            float r = std::clamp(s.fontSize * 0.78f, 11.0f, 34.0f) + 5.0f;
            if (Dist2D(x, y, s.x1, s.y1) <= r) return true;
            if (!s.text.empty()) return PointInRectF(x, y, s.GetBounds());
            return false;
        }
        if (s.type == ToolType::Blur) {
            D2D1_RECT_F r = s.NormalizedRect();
            return PointInRectF(x, y, D2D1::RectF(r.left - 4.0f, r.top - 4.0f, r.right + 4.0f, r.bottom + 4.0f));
        }
        if (s.type == ToolType::Rect || s.type == ToolType::Ellipse || s.type == ToolType::Diamond) {
            D2D1_RECT_F r = s.NormalizedRect();
            float cx = (r.left + r.right) * 0.5f, cy = (r.top + r.bottom) * 0.5f;
            Vec2 lp = RotatePoint(x, y, cx, cy, -s.rotationDeg);
            if (!PointInRectF(lp.x, lp.y, D2D1::RectF(r.left - tol, r.top - tol, r.right + tol, r.bottom + tol))) return false;
            float rx = std::max(4.0f, (r.right - r.left) * 0.5f + tol), ry = std::max(4.0f, (r.bottom - r.top) * 0.5f + tol);
            if (s.type == ToolType::Ellipse) {
                float nx = (lp.x - cx) / rx, ny = (lp.y - cy) / ry;
                return (nx * nx + ny * ny) <= 1.0f;
            }
            if (s.type == ToolType::Diamond) {
                return (std::fabs(lp.x - cx) / rx + std::fabs(lp.y - cy) / ry) <= 1.0f;
            }
            return true;
        }
        // Hit-test bound label pill on Arrow / Line (multi-line aware so clicking/dragging/double-clicking always works!)
        if ((s.type == ToolType::Arrow || s.type == ToolType::Line) && !s.text.empty()) {
            Vec2 lc = VectorRenderer::GetShapeLabelCenter(s);
            int lineCnt = 1;
            size_t maxLineChars = 0, curChars = 0;
            for (wchar_t ch : s.text) {
                if (ch == L'\n') { maxLineChars = std::max(maxLineChars, curChars); curChars = 0; ++lineCnt; }
                else ++curChars;
            }
            maxLineChars = std::max(maxLineChars, curChars);
            float hw = std::max(28.0f, static_cast<float>(maxLineChars) * s.fontSize * 0.38f + 14.0f);
            float hh = std::max(14.0f, static_cast<float>(lineCnt) * s.fontSize * 0.82f + 10.0f);
            if (PointInRectF(x, y, D2D1::RectF(lc.x - hw, lc.y - hh, lc.x + hw, lc.y + hh))) return true;
        }
        if (s.type == ToolType::Line) return PointToSegmentDist(x, y, s.x1, s.y1, s.x2, s.y2) <= tol;
        if (s.type == ToolType::Arrow) {
            if (s.arrowRouting == ArrowRouting::Elbow) {
                auto pts = VectorRenderer::ComputeElbowPoints(s);
                for (size_t i = 0; i + 1 < pts.size(); ++i)
                    if (PointToSegmentDist(x, y, pts[i].x, pts[i].y, pts[i + 1].x, pts[i + 1].y) <= tol) return true;
                return false;
            }
            if (s.arrowRouting == ArrowRouting::Curved || s.hasCustomCurve) {
                Vec2 ctrl = VectorRenderer::ComputeCurveControl(s), prev{ s.x1, s.y1 };
                for (int i = 1; i <= 14; ++i) {
                    float t = i / 14.0f, omt = 1.0f - t;
                    Vec2 cur{ omt * omt * s.x1 + 2 * omt * t * ctrl.x + t * t * s.x2, omt * omt * s.y1 + 2 * omt * t * ctrl.y + t * t * s.y2 };
                    if (PointToSegmentDist(x, y, prev.x, prev.y, cur.x, cur.y) <= tol) return true;
                    prev = cur;
                }
                return false;
            }
            return PointToSegmentDist(x, y, s.x1, s.y1, s.x2, s.y2) <= tol;
        }
        if (s.type == ToolType::Pen || s.type == ToolType::Highlighter) {
            float pTol = (s.type == ToolType::Highlighter) ? std::max(14.0f, s.strokeWidth * 2.5f) : tol;
            for (size_t i = 0; i + 1 < s.points.size(); ++i)
                if (PointToSegmentDist(x, y, s.points[i].x, s.points[i].y, s.points[i + 1].x, s.points[i + 1].y) <= pTol) return true;
            return false;
        }
        if (s.type == ToolType::Text) {
            D2D1_RECT_F b = s.GetBounds();
            float cx = (b.left + b.right) * 0.5f, cy = (b.top + b.bottom) * 0.5f;
            Vec2 lp = RotatePoint(x, y, cx, cy, -s.rotationDeg);
            return PointInRectF(lp.x, lp.y, D2D1::RectF(b.left - 6, b.top - 4, b.right + 6, b.bottom + 4));
        }
        return false;
    }

    uint32_t FindTopShapeAt(float x, float y) const {
        for (int i = static_cast<int>(shapes.size()) - 1; i >= 0; --i) {
            if (shapes[i].type == ToolType::Blur && shapes[i].locked) continue;
            if (HitTestShape(shapes[i], x, y)) return shapes[i].id;
        }
        return 0;
    }

    int HitTestSelectedHandle(const Shape& s, float x, float y) const {
        const float r = (kHandleRadius + 6.0f) * dpiScale;
        if (s.type == ToolType::Arrow) {
            if (Dist2D(x, y, s.x1, s.y1) <= r) return 0;
            if (Dist2D(x, y, s.x2, s.y2) <= r) return 1;
            Vec2 mid = (s.arrowRouting == ArrowRouting::Elbow)
                ? VectorRenderer::ComputeElbowMidpoint(s)
                : VectorRenderer::ComputeCurveMidpoint(s);
            if (!s.text.empty()) {
                int lineCnt = 1;
                for (wchar_t ch : s.text) if (ch == L'\n') ++lineCnt;
                mid.y -= (static_cast<float>(lineCnt) * s.fontSize * 0.78f + 16.0f * dpiScale);
            }
            if (Dist2D(x, y, mid.x, mid.y) <= r + 2.0f) return 2;
            return -1;
        }
        if (s.type == ToolType::Line) {
            if (Dist2D(x, y, s.x1, s.y1) <= r) return 0;
            if (Dist2D(x, y, s.x2, s.y2) <= r) return 1;
            return -1;
        }
        if (s.type == ToolType::Blur) {
            D2D1_RECT_F rc = s.NormalizedRect();
            if (Dist2D(x, y, rc.left, rc.top) <= r) return 0;
            if (Dist2D(x, y, rc.right, rc.bottom) <= r) return 1;
            if (Dist2D(x, y, rc.right, rc.top) <= r) return 3;
            if (Dist2D(x, y, rc.left, rc.bottom) <= r) return 4;
            return -1;
        }
        if (s.type == ToolType::Rect || s.type == ToolType::Ellipse || s.type == ToolType::Diamond) {
            D2D1_RECT_F rc = s.NormalizedRect();
            float cx = (rc.left + rc.right) * 0.5f, cy = (rc.top + rc.bottom) * 0.5f;
            Vec2 rotH = RotatePoint(cx, rc.top - 22.0f * dpiScale, cx, cy, s.rotationDeg);
            if (Dist2D(x, y, rotH.x, rotH.y) <= r + 2.0f) return 5;
            Vec2 lp = RotatePoint(x, y, cx, cy, -s.rotationDeg);
            if (Dist2D(lp.x, lp.y, rc.left, rc.top) <= r) return 0;
            if (Dist2D(lp.x, lp.y, rc.right, rc.bottom) <= r) return 1;
            if (Dist2D(lp.x, lp.y, rc.right, rc.top) <= r) return 3;
            if (Dist2D(lp.x, lp.y, rc.left, rc.bottom) <= r) return 4;
        }
        if (s.type == ToolType::Text || s.type == ToolType::Pen || s.type == ToolType::Highlighter) {
            D2D1_RECT_F rc = s.GetBounds();
            float cx = (rc.left + rc.right) * 0.5f, cy = (rc.top + rc.bottom) * 0.5f;
            if (s.type == ToolType::Text) {
                Vec2 rotH = RotatePoint(cx, rc.top - 22.0f * dpiScale, cx, cy, s.rotationDeg);
                if (Dist2D(x, y, rotH.x, rotH.y) <= r + 2.0f) return 5;
            }
            Vec2 lp = (s.type == ToolType::Text) ? RotatePoint(x, y, cx, cy, -s.rotationDeg) : Vec2{ x, y };
            if (Dist2D(lp.x, lp.y, rc.left, rc.top) <= r) return 0;
            if (Dist2D(lp.x, lp.y, rc.right, rc.bottom) <= r) return 1;
            if (Dist2D(lp.x, lp.y, rc.right, rc.top) <= r) return 3;
            if (Dist2D(lp.x, lp.y, rc.left, rc.bottom) <= r) return 4;
        }
        return -1;
    }

    D2D1_RECT_F GetGroupSelectionBounds() const {
        bool first = true;
        D2D1_RECT_F u{};
        for (uint32_t id : selectedIds) {
            for (const auto& s : shapes) {
                if (s.id == id) {
                    D2D1_RECT_F b = s.GetWorldBounds();
                    if (first) { u = b; first = false; }
                    else {
                        u.left = std::min(u.left, b.left); u.top = std::min(u.top, b.top);
                        u.right = std::max(u.right, b.right); u.bottom = std::max(u.bottom, b.bottom);
                    }
                    break;
                }
            }
        }
        return u;
    }

    bool ApplyEraserAt(float x, float y) {
        float eraseR = 14.0f * dpiScale;
        float eraseRSq = eraseR * eraseR;
        D2D1_RECT_F probe = D2D1::RectF(x - eraseR, y - eraseR, x + eraseR, y + eraseR);

        if (currentEraserMode == EraserMode::Object) {
            for (int i = static_cast<int>(shapes.size()) - 1; i >= 0; --i) {
                if (!RectsIntersect(shapes[i].GetWorldBounds(), probe)) continue;
                if (HitTestShape(shapes[i], x, y)) {
                    uint32_t hit = shapes[i].id;
                    bool wasSensitive = (shapes[i].type == ToolType::Blur && shapes[i].isAutoSensitiveBlur);
                    if (!eraserUndoPushed) { PushUndo(); eraserUndoPushed = true; }
                    shapes.erase(shapes.begin() + i);
                    if (wasSensitive) ShowToast(L"Sensitive info unblurred (Ctrl+Z to restore)", 2.0);
                    UpdateBoundArrows();
                    if (selectedShapeId == hit) selectedShapeId = 0;
                    selectedIds.erase(std::remove(selectedIds.begin(), selectedIds.end(), hit), selectedIds.end());
                    return true;
                }
            }
            return false;
        }

        // Fast zero-allocation pre-check: do nothing if no shape bounds/points intersect
        bool anyShapeHit = false;
        for (const auto& s : shapes) {
            if (!RectsIntersect(s.GetWorldBounds(), probe)) continue;
            if (s.type == ToolType::Pen || s.type == ToolType::Highlighter) {
                for (const auto& pt : s.points) {
                    float dx = pt.x - x, dy = pt.y - y;
                    if (dx * dx + dy * dy <= eraseRSq) { anyShapeHit = true; break; }
                }
            } else if (HitTestShape(s, x, y)) {
                anyShapeHit = true;
            }
            if (anyShapeHit) break;
        }
        if (!anyShapeHit) return false;

        if (!eraserUndoPushed) { PushUndo(); eraserUndoPushed = true; }
        std::vector<Shape> nextShapes;
        nextShapes.reserve(shapes.size() + 2);
        for (auto& s : shapes) {
            if (!RectsIntersect(s.GetWorldBounds(), probe)) { nextShapes.push_back(std::move(s)); continue; }
            if (s.type == ToolType::Pen || s.type == ToolType::Highlighter) {
                bool hitThis = false;
                for (const auto& pt : s.points) {
                    float dx = pt.x - x, dy = pt.y - y;
                    if (dx * dx + dy * dy <= eraseRSq) { hitThis = true; break; }
                }
                if (!hitThis) { nextShapes.push_back(std::move(s)); continue; }
                std::vector<Vec2> curSeg;
                for (const auto& pt : s.points) {
                    float dx = pt.x - x, dy = pt.y - y;
                    if (dx * dx + dy * dy <= eraseRSq) {
                        if (curSeg.size() >= 2) {
                            Shape piece = s;
                            piece.id = nextShapeId++;
                            piece.points = std::move(curSeg);
                            piece.TouchGeometry(true);
                            nextShapes.push_back(std::move(piece));
                        }
                        curSeg.clear();
                    } else curSeg.push_back(pt);
                }
                if (curSeg.size() >= 2) {
                    Shape piece = s;
                    piece.id = nextShapeId++;
                    piece.points = std::move(curSeg);
                    piece.TouchGeometry(true);
                    nextShapes.push_back(std::move(piece));
                }
            } else if (HitTestShape(s, x, y)) {
                if (s.type == ToolType::Blur && s.isAutoSensitiveBlur) ShowToast(L"Sensitive info unblurred (Ctrl+Z to restore)", 2.0);
                if (selectedShapeId == s.id) selectedShapeId = 0;
            } else nextShapes.push_back(std::move(s));
        }
        shapes = std::move(nextShapes);
        UpdateBoundArrows();
        return true;
    }

    // ------------------------------------------------------------------------
    // Layout: Icon-First Pre-Capture Bar, Smooth Toolbar & Icon/Slider Flyouts
    // ------------------------------------------------------------------------

    void RebuildLayout() {
        toolbarButtons.clear(); toolbarSeparators.clear();
        preCaptureButtons.clear(); flyoutItems.clear(); flyoutSeparators.clear();
        preCaptureRect = flyoutRect = toolbarRect = D2D1::RectF(0, 0, 0, 0);

        if (mode == OverlayMode::ColorPicker || recPhase == RecPhase::Recording || recPhase == RecPhase::Paused) return;

        // Icon-First Pre-Capture Bar (Minimal OCR-only bar on direct double-tap / Win+Shift+T!)
        if (mode == OverlayMode::FreezeCapture && !hasSelection && !selectingRegion) {
            float btnW = 34.0f * dpiScale, btnH = 32.0f * dpiScale, gap = 4.0f * dpiScale, sepW = 10.0f * dpiScale, pad = 6.0f * dpiScale;
            struct PDef { ButtonAction a; IconKind ic; const wchar_t* tip; bool act; bool sep; bool danger; };
            std::vector<PDef> p;
            if (openedDirectlyAsOcr) {
                p = {
                    { ButtonAction::PrePrimaryOcr, IconKind::VecTextExtractor, L"Text Extractor (OCR)", true, false, false },
                    { ButtonAction::PreOcrMenu,    IconKind::VecMoreDots,      L"OCR Options",          showOcrMiniMenu, true, false },
                    { ButtonAction::PreClose,      IconKind::VecCancel,        L"Close (Esc)",          false, false, true },
                };
            } else if (openedDirectlyAsRecording) {
                // Dedicated Screen Recording bar: Rectangle, Circle, Window | Settings | Close
                p = {
                    { ButtonAction::PreShapeRect,         IconKind::VecRect,       L"Record Rectangle (Shift = Square)", captureShape == CaptureShapeMode::Rectangle, false, false },
                    { ButtonAction::PreShapeCircle,       IconKind::VecEllipse,    L"Record Circle (Shift = Ellipse)",   captureShape == CaptureShapeMode::Circle,    false, false },
                    { ButtonAction::PreShapeWindow,       IconKind::VecWindowMode, L"Record Window",                     captureShape == CaptureShapeMode::Window,    true,  false },
                    { ButtonAction::ToggleSettingsFlyout, IconKind::VecSliders,    L"Recording Settings",                showSettingsFlyout,                        true,  false },
                    { ButtonAction::PreClose,             IconKind::VecCancel,     L"Close (Esc)",                       false, false, true },
                };
            } else {
                p = {
                    { ButtonAction::PrePrimaryScreenshot, IconKind::VecCamera,        L"Screenshot",       prePrimary == PreCapturePrimary::Screenshot,      false, false },
                    { ButtonAction::PrePrimaryRecording,  IconKind::VecRecorder,      L"Screen Recording", prePrimary == PreCapturePrimary::ScreenRecording, false, false },
                    { ButtonAction::PrePrimaryOcr,        IconKind::VecTextExtractor, L"Text Extractor",   prePrimary == PreCapturePrimary::Ocr,             true,  false },
                };
                if (prePrimary == PreCapturePrimary::ScreenRecording) {
                    p.push_back({ ButtonAction::PreShapeRect,         IconKind::VecRect,       L"Rectangle (Shift = Square)", captureShape == CaptureShapeMode::Rectangle, false, false });
                    p.push_back({ ButtonAction::PreShapeCircle,       IconKind::VecEllipse,    L"Circle (Shift = Ellipse)",   captureShape == CaptureShapeMode::Circle,    false, false });
                    p.push_back({ ButtonAction::PreShapeWindow,       IconKind::VecWindowMode, L"Window",                     captureShape == CaptureShapeMode::Window,    true,  false });
                    p.push_back({ ButtonAction::ToggleSettingsFlyout, IconKind::VecSliders,    L"Recording Settings",         showSettingsFlyout,                        true,  false });
                } else {
                    p.push_back({ ButtonAction::PreShapeRect,     IconKind::VecRect,         L"Rectangle (Shift = Square)", captureShape == CaptureShapeMode::Rectangle,  false, false });
                    p.push_back({ ButtonAction::PreShapeCircle,   IconKind::VecEllipse,      L"Circle (Shift = Ellipse)",   captureShape == CaptureShapeMode::Circle,     false, false });
                    p.push_back({ ButtonAction::PreShapeWindow,   IconKind::VecWindowMode,   L"Window",                     captureShape == CaptureShapeMode::Window,     false, false });
                    p.push_back({ ButtonAction::PreShapeFull,     IconKind::VecFullScreen,   L"Full Screen", captureShape == CaptureShapeMode::FullScreen, false, false });
                    p.push_back({ ButtonAction::PreShapeFreeform, IconKind::VecFreeformMode, L"Freeform",    captureShape == CaptureShapeMode::Freeform,   true,  false });
                    p.push_back({ ButtonAction::PreEyedropper,    IconKind::VecEyedropper,   L"Color Picker (C+PrtSc)", false, true, false });
                }
                p.push_back({ ButtonAction::PreClose, IconKind::VecCancel, L"Close (Esc)", false, false, true });
            }

            D2D1_RECT_F mon = GetMonitorRectAt(lastMouse.x, lastMouse.y, true);
            float totalW = pad * 2.0f;
            for (const auto& it : p) { totalW += btnW + gap; if (it.sep) totalW += sepW; }
            totalW -= gap;
            float totalH = btnH + pad * 2.0f;
            float x0 = std::clamp((mon.left + mon.right - totalW) * 0.5f, mon.left + 12.0f * dpiScale, std::max(mon.left + 12.0f * dpiScale, mon.right - totalW - 12.0f * dpiScale));
            float y0 = mon.top + 20.0f * dpiScale;
            preCaptureRect = D2D1::RectF(x0, y0, x0 + totalW, y0 + totalH);
            float cx = x0 + pad;
            for (const auto& it : p) {
                preCaptureButtons.push_back({ D2D1::RectF(cx, y0 + pad, cx + btnW, y0 + pad + btnH), it.a, it.ic, L"", it.tip, it.act, false, false, it.danger });
                cx += btnW + gap;
                if (it.sep) cx += sepW;
            }
            if (showWindowPicker) BuildWindowPickerFlyout();
            else if (showSettingsFlyout) BuildActiveFlyout();
            else if (showOcrMiniMenu) {
                auto ocrModeSub = [&]() -> const wchar_t* {
                    switch (g_settings.ocrOutputMode) {
                        case 1: return L"Code | Preserve indentation & exact symbols";
                        case 2: return L"Table | Align columns with tabs for spreadsheets";
                        case 3: return L"Raw | Unfiltered WinRT engine output";
                        default: return L"Clean | Smart junk filter & reading order";
                    }
                };
                float mw = 316.0f * dpiScale, mPad = 14.0f * dpiScale, rowH = 50.0f * dpiScale, rowGap = 6.0f * dpiScale;
                float mh = mPad * 2.0f + rowH * 3.0f + rowGap * 2.0f;
                float fx = std::clamp((preCaptureRect.left + preCaptureRect.right - mw) * 0.5f, mon.left + 12.0f, std::max(mon.left + 12.0f, mon.right - mw - 12.0f));
                float fy = preCaptureRect.bottom + 10.0f * dpiScale;
                flyoutRect = D2D1::RectF(fx, fy, fx + mw, fy + mh);
                FlyoutItem f1{}; f1.rect = D2D1::RectF(fx + mPad, fy + mPad, fx + mw - mPad, fy + mPad + rowH);
                f1.action = FlyoutAction::ToggleSettingOcrAutoCopy; f1.icon = IconKind::VecTextExtractor;
                f1.label = L"Auto-Copy Text"; f1.sublabel = L"Copy extracted text directly to clipboard"; f1.isActive = g_settings.ocrAutoCopy; f1.isToggleRow = true;
                flyoutItems.push_back(f1);
                FlyoutItem f2{}; f2.rect = D2D1::RectF(fx + mPad, fy + mPad + rowH + rowGap, fx + mw - mPad, fy + mPad + rowH * 2.0f + rowGap);
                f2.action = FlyoutAction::ToggleSettingOcrRemoveBreaks; f2.icon = IconKind::VecLine;
                f2.label = L"Single Line"; f2.sublabel = L"Join line breaks into clean spaces"; f2.isActive = g_settings.ocrRemoveLineBreaks; f2.isToggleRow = true;
                flyoutItems.push_back(f2);
                FlyoutItem f3{}; f3.rect = D2D1::RectF(fx + mPad, fy + mPad + (rowH + rowGap) * 2.0f, fx + mw - mPad, fy + mPad + rowH * 3.0f + rowGap * 2.0f);
                f3.action = FlyoutAction::CycleSettingOcrOutputMode; f3.icon = IconKind::VecText;
                f3.label = L"OCR Output Mode"; f3.sublabel = ocrModeSub(); f3.isActive = (g_settings.ocrOutputMode != 3); f3.isToggleRow = true;
                flyoutItems.push_back(f3);
            }
            return;
        }

        if (mode == OverlayMode::FreezeCapture && (!hasSelection || prePrimary == PreCapturePrimary::Ocr || recPhase == RecPhase::Countdown)) return;

        // Pre-Start Native Screen Recording Bar: [Start] | [Mic] [System Audio] | [Close]
        if (recPhase == RecPhase::Ready) {
            const float btnW = 36.0f * dpiScale, btnH = 32.0f * dpiScale, gap = 5.0f * dpiScale, sepW = 10.0f * dpiScale, padX = 10.0f * dpiScale, padY = 6.0f * dpiScale;
            struct RItem { ButtonAction a; IconKind ic; const wchar_t* tip; bool primary; bool active; bool sep; bool danger; };
            std::vector<RItem> ritems = {
                { ButtonAction::RecStart,             IconKind::VecRecStart, L"Start Recording (3s countdown)", true,  false, true,  false },
                { ButtonAction::RecTogglePrivacyBlur, currentBlurMode == BlurMode::Gaussian ? IconKind::VecBlurGaussian : IconKind::VecBlurMosaic, recPrivacyBlur ? L"Privacy Blur: On (Auto-Blur Sensitive)" : L"Privacy Blur: Off", false, recPrivacyBlur, false, false },
                { ButtonAction::RecToggleMic,         recMuteMic ? IconKind::VecMicOff : IconKind::VecMic, recMuteMic ? L"Unmute Microphone" : L"Mute Microphone", false, !recMuteMic, false, false },
                { ButtonAction::RecToggleSysAudio,    recMuteSys ? IconKind::VecSpeakerOff : IconKind::VecSpeaker, recMuteSys ? L"Unmute System Audio" : L"Mute System Audio", false, !recMuteSys, true, false },
                { ButtonAction::CloseOverlay,         IconKind::VecCancel, L"Cancel (Esc)", false, false, false, true },
            };
            float totalW = padX * 2.0f;
            for (const auto& it : ritems) { totalW += btnW + gap; if (it.sep) totalW += sepW; }
            totalW -= gap;
            D2D1_RECT_F mon = GetActiveMonitorRect(true);
            float totalH = btnH + padY * 2.0f;
            float ax = std::clamp((cropRect.left + cropRect.right - totalW) * 0.5f, mon.left + 12.0f, std::max(mon.left + 12.0f, mon.right - totalW - 12.0f));
            float ay = cropRect.top - totalH - 14.0f * dpiScale;
            if (ay < mon.top + 12.0f * dpiScale) ay = std::min(mon.bottom - totalH - 12.0f * dpiScale, cropRect.bottom + 14.0f * dpiScale);
            ay = std::clamp(ay, mon.top + 12.0f * dpiScale, std::max(mon.top + 12.0f * dpiScale, mon.bottom - totalH - 12.0f * dpiScale));
            toolbarRect = D2D1::RectF(ax, ay, ax + totalW, ay + totalH);
            toolbarVisualW = totalW;
            float cx = ax + padX;
            for (const auto& it : ritems) {
                toolbarButtons.push_back({ D2D1::RectF(cx, ay + padY, cx + btnW, ay + padY + btnH), it.a, it.ic, L"", it.tip, it.active, false, it.primary, it.danger });
                cx += btnW + gap;
                if (it.sep) { toolbarSeparators.push_back(cx + (sepW - gap) * 0.5f); cx += sepW; }
            }
            return;
        }
        // Hard guard: NEVER build screenshot annotation toolbar anywhere in Screen Recording mode!
        if (prePrimary == PreCapturePrimary::ScreenRecording || recPhase != RecPhase::None) return;

        const float btnW = 32.0f * dpiScale, btnH = 30.0f * dpiScale, gap = 3.0f * dpiScale, sepW = 11.0f * dpiScale, padX = 9.0f * dpiScale, padY = 6.0f * dpiScale;
        struct ItemDef {
            ButtonAction action; IconKind icon; const wchar_t* glyph; const wchar_t* tip;
            bool active; bool colorDot; bool sepAfter; bool primary; bool danger;
            float slotScale = 1.0f;
        };
        std::vector<ItemDef> items;

        // Tier 1: Reorderable Tools (drag any tool horizontally inside the toolbar to rearrange!)
        for (ToolType tt : toolOrder) {
            if (tt == ToolType::Select)
                // UI Convention: prefer ' | ' over '/' as a separator in UI labels, tooltips, and toasts (UI text only, never file paths/URLs/logic).
                items.push_back({ ButtonAction::ToolSelect, isLassoDragging ? IconKind::VecLasso : IconKind::VecHand, L"", L"Select | Lasso (V)", currentTool == ToolType::Select, false, false, false, false });
            else if (tt == ToolType::Laser && g_settings.showLaser)
                items.push_back({ ButtonAction::ToolLaser, IconKind::VecLaser, L"", L"Laser (Q)", currentTool == ToolType::Laser, false, false, false, false });
            else if (tt == ToolType::Rect && (g_settings.showRectangle || g_settings.showEllipse || g_settings.showDiamond)) {
                if ((activeShapeKind == ToolType::Rect && !g_settings.showRectangle) ||
                    (activeShapeKind == ToolType::Ellipse && !g_settings.showEllipse) ||
                    (activeShapeKind == ToolType::Diamond && !g_settings.showDiamond)) {
                    activeShapeKind = g_settings.showRectangle ? ToolType::Rect
                                    : (g_settings.showEllipse ? ToolType::Ellipse : ToolType::Diamond);
                }
                IconKind shapeIc = (activeShapeKind == ToolType::Ellipse) ? IconKind::VecEllipse
                                 : (activeShapeKind == ToolType::Diamond ? IconKind::VecDiamond : IconKind::VecRect);
                bool shapeAct = (currentTool == ToolType::Rect || currentTool == ToolType::Ellipse || currentTool == ToolType::Diamond);
                items.push_back({ ButtonAction::ToolRect, shapeIc, L"", L"Shape (R | O | D)", shapeAct, false, false, false, false });
            }
            else if (tt == ToolType::Arrow && g_settings.showArrow)
                items.push_back({ ButtonAction::ToolArrow, IconKind::VecArrow, L"", L"Arrow (A)", currentTool == ToolType::Arrow, false, false, false, false });
            else if (tt == ToolType::Line && g_settings.showLine)
                items.push_back({ ButtonAction::ToolLine, IconKind::VecLine, L"", L"Line (L)", currentTool == ToolType::Line, false, false, false, false });
            else if (tt == ToolType::Pen && g_settings.showPen)
                items.push_back({ ButtonAction::ToolPen, IconKind::VecPen, L"", L"Pen (P)", currentTool == ToolType::Pen, false, false, false, false });
            else if (tt == ToolType::Highlighter && g_settings.showHighlighter)
                items.push_back({ ButtonAction::ToolHighlighter, IconKind::VecHighlighter, L"", L"Highlighter (H)", currentTool == ToolType::Highlighter, false, false, false, false });
            else if (tt == ToolType::Text && mode == OverlayMode::FreezeCapture && g_settings.showText)
                items.push_back({ ButtonAction::ToolText, textStepCalloutMode ? IconKind::VecStepBadge : IconKind::VecText, L"", textStepCalloutMode ? L"Text + Step 1,2,3 (T | N)" : L"Text | Step Callout (T | N)", currentTool == ToolType::Text || currentTool == ToolType::StepBadge, false, false, false, false });
            else if (tt == ToolType::Blur && mode == OverlayMode::FreezeCapture && g_settings.showBlur)
                items.push_back({ ButtonAction::ToolBlur, currentBlurMode == BlurMode::Gaussian ? IconKind::VecBlurGaussian : IconKind::VecBlurMosaic, L"", L"Blur (B)", currentTool == ToolType::Blur, false, false, false, false });
            else if (tt == ToolType::Eraser && g_settings.showEraser)
                items.push_back({ ButtonAction::ToolEraser, currentEraserMode == EraserMode::StrokeSplit ? IconKind::VecEraserSplit : IconKind::VecEraserObject, L"", L"Eraser (E)", currentTool == ToolType::Eraser, false, false, false, false });
        }
        if (!items.empty()) items.back().sepAfter = true;

        // Tier 2: Outline/Primary Color Dot + optional Fill/Background Color Dot (active tool OR selected filled shape!)
        ToolType colorCtxTool = currentTool;
        FillPattern colorCtxFill = currentFillPattern;
        bool colorCtxBackdrop = currentTextBackdrop;
        if (currentTool == ToolType::Select && selectedShapeId != 0) {
            if (const Shape* sel = FindShapeById(selectedShapeId)) {
                colorCtxTool = sel->type;
                colorCtxFill = sel->fillPattern;
                colorCtxBackdrop = sel->textBackdrop;
            }
        }
        bool isTextCtx = (colorCtxTool == ToolType::Text || colorCtxTool == ToolType::StepBadge);
        bool hasSecondColor =
            ((colorCtxTool == ToolType::Rect || colorCtxTool == ToolType::Ellipse || colorCtxTool == ToolType::Diamond) &&
             (colorCtxFill == FillPattern::DimmedTint || colorCtxFill == FillPattern::Hachure)) ||
            (isTextCtx && colorCtxBackdrop);
        float nextFillTarget = hasSecondColor ? 1.0f : 0.0f;
        if (std::fabs(nextFillTarget - fillColorSlotTarget) > 0.01f) {
            fillColorSlotTarget = nextFillTarget;
            if (!hasSecondColor && showFillColorFlyout) showFillColorFlyout = false;
            StartAnimTimer();
        }
        bool showFillSlot = (fillColorSlotAlpha > 0.01f);
        items.push_back({ ButtonAction::ToggleColorFlyout, IconKind::None, L"", hasSecondColor ? L"Outline | Text Color" : L"Color", showColorFlyout, true, !showFillSlot, false, false, 1.0f });
        if (showFillSlot) {
            items.push_back({ ButtonAction::ToggleFillColorFlyout, IconKind::None, L"", isTextCtx ? L"Background Color" : L"Fill Color", showFillColorFlyout, true, true, false, false, fillColorSlotAlpha });
        }

        // Tier 3: Undo, Redo & Context Actions (Clear All marked destructive red!)
        items.push_back({ ButtonAction::Undo, IconKind::FluentGlyph, L"\xE7A7", L"Undo (Ctrl+Z)", false, false, false, false, false, 1.0f });
        items.push_back({ ButtonAction::Redo, IconKind::FluentGlyph, L"\xE7A6", L"Redo (Ctrl+Y)", false, false, false, false, false, 1.0f });
        bool showExpSlots = (expandSlotAlpha > 0.01f);
        if (mode == OverlayMode::LivePresent)
            items.push_back({ ButtonAction::RequestClearAll, IconKind::FluentGlyph, L"\xE74D", L"Clear All", showClearConfirm, false, true, false, true, 1.0f });
        else if (showExpSlots)
            items.push_back({ ButtonAction::RequestClearAll, IconKind::FluentGlyph, L"\xE74D", L"Clear All", showClearConfirm, false, true, false, true, expandSlotAlpha });

        if (mode == OverlayMode::LivePresent) {
            items.push_back({ ButtonAction::ToggleAutoFade, IconKind::FluentGlyph, L"\xE916", L"Auto-Fade (G)", liveAutoFade, false, false, false, false, 1.0f });
            items.push_back({ ButtonAction::TogglePointerMode, IconKind::VecHand, L"", L"Pointer Mode (Ctrl+Shift+L)", false, false, true, true, false, 1.0f });
        } else {
            if (showExpSlots) {
                size_t expStart = items.size();
                if (g_settings.showActionFullScreen)
                    items.push_back({ ButtonAction::ToggleFullScreenCrop, IconKind::VecFullScreen, L"", isFullScreenToggled ? L"Revert Selection" : L"Full Screen", isFullScreenToggled, false, false, false, false, expandSlotAlpha });
                if (g_settings.showActionExtractText)
                    items.push_back({ ButtonAction::RunInCropOcr, IconKind::VecTextExtractor, L"", L"Extract Text", false, false, false, false, false, expandSlotAlpha });
                if (g_settings.showActionColorPicker)
                    items.push_back({ ButtonAction::OpenEyedropper, IconKind::VecEyedropper, L"", L"Color Picker", false, false, false, false, false, expandSlotAlpha });
                if (g_settings.showActionNativeSnip)
                    items.push_back({ ButtonAction::NativeSnip, IconKind::FluentGlyph, L"\xE78B", L"Native Snip", false, false, false, false, false, expandSlotAlpha });
                if (items.size() > expStart) items.back().sepAfter = true;
            }
            size_t coreActStart = items.size();
            if (g_settings.showActionPin)
                items.push_back({ ButtonAction::PinToScreen, IconKind::FluentGlyph, L"\xE718", L"Pin to Screen (Ctrl+P)", false, false, false, false, false, 1.0f });
            if (g_settings.showActionSave)
                items.push_back({ ButtonAction::SaveFile, IconKind::FluentGlyph, L"\xE74E", L"Save (Ctrl+S)", false, false, false, false, false, 1.0f });
            if (g_settings.showActionCopy)
                items.push_back({ ButtonAction::CopyClipboard, IconKind::FluentGlyph, L"\xE8C8", L"Copy (Ctrl+C)", false, false, false, true, false, 1.0f });
            if (items.size() > coreActStart) items.back().sepAfter = true;
            items.push_back({ ButtonAction::ToggleExpand, IconKind::FluentGlyph, toolbarExpanded ? L"\xE76B" : L"\xE712", toolbarExpanded ? L"Compact" : L"More Tools", toolbarExpanded, false, false, false, false, 1.0f });
            if (showExpSlots)
                items.push_back({ ButtonAction::ToggleSettingsFlyout, IconKind::VecSliders, L"", L"Settings", showSettingsFlyout, false, false, false, false, expandSlotAlpha });
        }
        items.push_back({ ButtonAction::CloseOverlay, IconKind::VecCancel, L"", L"Close (Esc)", false, false, false, false, true, 1.0f });

        float totalW = padX * 2.0f;
        for (size_t idx = 0; idx < items.size(); ++idx) {
            const auto& it = items[idx];
            float sc = std::clamp(it.slotScale, 0.0f, 1.0f);
            totalW += btnW * sc;
            if (idx + 1 < items.size()) totalW += gap * sc;
            if (it.sepAfter) totalW += sepW * ((it.action == ButtonAction::ToggleFillColorFlyout) ? 1.0f : sc);
        }
        bool slotAnimating = (std::fabs(fillColorSlotT - fillColorSlotTarget) > 0.003f) ||
                             (std::fabs(expandSlotT - (toolbarExpanded ? 1.0f : 0.0f)) > 0.003f);
        if (toolbarVisualW < 1.0f || slotAnimating) toolbarVisualW = totalW;
        float totalH = btnH + padY * 2.0f;

        D2D1_RECT_F mon = GetActiveMonitorRect(true);
        float anchorX = (mon.left + mon.right) * 0.5f - totalW * 0.5f, anchorY = mon.top + 20.0f * dpiScale;
        if (hasSelection && mode == OverlayMode::FreezeCapture) {
            anchorX = (cropRect.left + cropRect.right) * 0.5f - totalW * 0.5f;
            anchorY = cropRect.bottom + 14.0f * dpiScale;
            if (anchorY + totalH > mon.bottom - 14.0f * dpiScale) anchorY = cropRect.top - totalH - 14.0f * dpiScale;
        }
        anchorX = std::clamp(anchorX, mon.left + 12.0f * dpiScale, std::max(mon.left + 12.0f * dpiScale, mon.right - totalW - 12.0f * dpiScale));
        anchorY = std::clamp(anchorY, mon.top + 12.0f * dpiScale, std::max(mon.top + 12.0f * dpiScale, mon.bottom - totalH - 12.0f * dpiScale));
        toolbarRect = D2D1::RectF(anchorX, anchorY, anchorX + totalW, anchorY + totalH);

        float curX = anchorX + padX;
        for (size_t idx = 0; idx < items.size(); ++idx) {
            const auto& it = items[idx];
            float sc = std::clamp(it.slotScale, 0.0f, 1.0f);
            float iw = btnW * sc;
            ToolbarButton b;
            b.action = it.action; b.icon = it.icon; b.glyph = it.glyph; b.tooltip = it.tip;
            b.isActive = it.active; b.isColorDot = it.colorDot; b.isPrimary = it.primary; b.isDanger = it.danger;
            b.alphaScale = sc;
            b.rect = D2D1::RectF(curX, anchorY + padY, curX + iw, anchorY + padY + btnH);
            curX += iw;
            if (idx + 1 < items.size()) curX += gap * sc;
            if (it.sepAfter) {
                float sEff = (it.action == ButtonAction::ToggleFillColorFlyout) ? 1.0f : sc;
                if (sEff > 0.15f) toolbarSeparators.push_back(curX + (sepW * sEff - gap * sc) * 0.5f);
                curX += sepW * sEff;
            }
            toolbarButtons.push_back(b);
        }

        if (!IsActivelyInteracting()) BuildActiveFlyout();
    }

    void BuildWindowPickerFlyout() {
        if (windowSnaps.empty()) return;
        D2D1_RECT_F mon = GetMonitorRectAt(lastMouse.x, lastMouse.y, true);
        float pad = 8.0f * dpiScale, rowH = 28.0f * dpiScale, w = 260.0f * dpiScale;
        size_t shownCount = std::min<size_t>(windowSnaps.size(), 12);
        float totalH = pad * 2.0f + shownCount * (rowH + 2 * dpiScale);
        float fx = std::clamp((preCaptureRect.left + preCaptureRect.right - w) * 0.5f, mon.left + 12.0f, std::max(mon.left + 12.0f, mon.right - w - 12.0f));
        float fy = preCaptureRect.bottom + 8.0f * dpiScale;
        flyoutRect = D2D1::RectF(fx, fy, fx + w, fy + totalH);
        float cy = fy + pad;
        for (size_t i = 0; i < shownCount; ++i) {
            flyoutItems.push_back({ D2D1::RectF(fx + pad, cy, fx + w - pad, cy + rowH), FlyoutAction::PickWindowItem, static_cast<int>(i), IconKind::VecWindowMode, windowSnaps[i].title.c_str(), windowSnaps[i].title.c_str(), false, false, false, false, false, false, 0.0f });
            cy += rowH + 2 * dpiScale;
        }
    }

    float GetFlyoutAnchorCenterX() const {
        ButtonAction targetAct = ButtonAction::ToolSelect;
        if (showClearConfirm) targetAct = ButtonAction::RequestClearAll;
        else if (showColorFlyout) targetAct = ButtonAction::ToggleColorFlyout;
        else if (showFillColorFlyout) targetAct = ButtonAction::ToggleFillColorFlyout;
        else if (showSettingsFlyout) targetAct = ButtonAction::ToggleSettingsFlyout;
        else {
            switch (currentTool) {
                case ToolType::Laser: targetAct = ButtonAction::ToolLaser; break;
                case ToolType::Rect:
                case ToolType::Ellipse:
                case ToolType::Diamond: targetAct = ButtonAction::ToolRect; break;
                case ToolType::Arrow: targetAct = ButtonAction::ToolArrow; break;
                case ToolType::Line: targetAct = ButtonAction::ToolLine; break;
                case ToolType::Pen: targetAct = ButtonAction::ToolPen; break;
                case ToolType::Highlighter: targetAct = ButtonAction::ToolHighlighter; break;
                case ToolType::Text: targetAct = ButtonAction::ToolText; break;
                case ToolType::Blur: targetAct = ButtonAction::ToolBlur; break;
                case ToolType::StepBadge: targetAct = ButtonAction::ToolText; break;
                case ToolType::Eraser: targetAct = ButtonAction::ToolEraser; break;
                default: break;
            }
        }
        for (const auto& b : toolbarButtons) {
            if (b.action == targetAct) return (b.rect.left + b.rect.right) * 0.5f;
        }
        return (toolbarRect.left + toolbarRect.right) * 0.5f;
    }

    void BuildActiveFlyout() {
        float pad = 6.0f * dpiScale, gap = 4.0f * dpiScale, cell = 28.0f * dpiScale, sepW = 9.0f * dpiScale, sliderW = 78.0f * dpiScale;

        D2D1_RECT_F mon = GetActiveMonitorRect(true);
        auto pickFlyoutY = [&](float totalH) {
            float spaceBelow = mon.bottom - toolbarRect.bottom - 12.0f * dpiScale;
            float spaceAbove = toolbarRect.top - mon.top - 12.0f * dpiScale;
            // Prefer opening right next to the toolbar in the direction with comfortable room inside active monitor
            if (toolbarRect.top > cropRect.bottom && spaceBelow >= totalH + 8.0f * dpiScale)
                return toolbarRect.bottom + 8.0f * dpiScale;
            if (spaceAbove >= totalH + 8.0f * dpiScale && toolbarRect.bottom <= cropRect.top)
                return toolbarRect.top - totalH - 8.0f * dpiScale;
            if (spaceBelow >= totalH + 8.0f * dpiScale) return toolbarRect.bottom + 8.0f * dpiScale;
            return std::max(mon.top + 10.0f * dpiScale, toolbarRect.top - totalH - 8.0f * dpiScale);
        };

        auto placeRow = [&](const std::vector<std::pair<FlyoutItem, bool>>& raw) {
            if (raw.empty()) return;
            float totalW = pad * 2.0f;
            for (const auto& p : raw) { totalW += (p.first.isSlider ? sliderW : cell) + gap; if (p.second) totalW += sepW; }
            totalW -= gap;
            float totalH = cell + pad * 2.0f;
            // Strict visual hierarchy: > 3 items ALWAYS center-align; <= 3 items anchor directly near clicked tool!
            float anchorCx = (raw.size() > 3) ? ((toolbarRect.left + toolbarRect.right) * 0.5f) : GetFlyoutAnchorCenterX();
            float fx = std::clamp(anchorCx - totalW * 0.5f, mon.left + 12.0f, std::max(mon.left + 12.0f, mon.right - totalW - 12.0f));
            float fy = pickFlyoutY(totalH);
            flyoutRect = D2D1::RectF(fx, fy, fx + totalW, fy + totalH);
            float cx = fx + pad;
            for (auto p : raw) {
                float iw = p.first.isSlider ? sliderW : cell;
                p.first.rect = D2D1::RectF(cx, fy + pad, cx + iw, fy + pad + cell);
                cx += iw + gap;
                if (p.second) { flyoutSeparators.push_back(cx + (sepW - gap) * 0.5f); cx += sepW; }
                flyoutItems.push_back(p.first);
            }
        };

        // 1. Icon-Only Clear Confirmation
        if (showClearConfirm) {
            placeRow({
                { { {}, FlyoutAction::ConfirmClearYes, 0, IconKind::VecCheck,  L"", L"Clear All", false, false, false, false, false, true,  0 }, false },
                { { {}, FlyoutAction::ConfirmClearNo,  0, IconKind::VecCancel, L"", L"Cancel",    false, false, false, false, false, false, 0 }, false },
            });
            return;
        }

        // 2. 3x3 Color Grid (8 Presets + 9th Custom Color + Polished Taller Muted Spectrum Strip)
        if (showColorFlyout || showFillColorFlyout) {
            float sc = 26.0f * dpiScale;
            float gridW = 3 * sc + 2 * gap, gridH = 3 * sc + 2 * gap;
            float specBarH = 28.0f * dpiScale;
            float specH = showCustomSpectrum ? (specBarH + gap * 1.5f) : 0.0f;
            float totalW = pad * 2.0f + std::max(gridW, showCustomSpectrum ? 196.0f * dpiScale : gridW);
            float totalH = pad * 2.0f + gridH + specH;
            float anchorCx = GetFlyoutAnchorCenterX();
            float fx = std::clamp(anchorCx - totalW * 0.5f, mon.left + 12.0f, std::max(mon.left + 12.0f, mon.right - totalW - 12.0f));
            float fy = pickFlyoutY(totalH);
            flyoutRect = D2D1::RectF(fx, fy, fx + totalW, fy + totalH);
            float gx0 = fx + (totalW - gridW) * 0.5f;
            for (int i = 0; i < 9; ++i) {
                int r = i / 3, c = i % 3;
                float sx = gx0 + c * (sc + gap), sy = fy + pad + r * (sc + gap);
                if (i < kPresetColorCount) {
                    flyoutItems.push_back({ D2D1::RectF(sx, sy, sx + sc, sy + sc), FlyoutAction::PickPresetColor, i, IconKind::None, L"", kPalette[i].name, false, true, false, false, false, false, 0 });
                } else {
                    flyoutItems.push_back({ D2D1::RectF(sx, sy, sx + sc, sy + sc), FlyoutAction::OpenCustomSpectrum, 0, IconKind::None, L"", L"Custom Tone", showCustomSpectrum, false, true, false, false, false, 0 });
                }
            }
            if (showCustomSpectrum) {
                float sy = fy + pad + gridH + gap * 1.5f;
                flyoutItems.push_back({ D2D1::RectF(fx + pad, sy, fx + totalW - pad, sy + specBarH), FlyoutAction::PickSpectrumColor, 0, IconKind::None, L"", L"Muted Color Strip", false, false, false, false, true, false, customHue });
            }
            return;
        }

        // 3. Settings Card (Recording-Only view in Recording mode; 2-Column Landscape in Screenshot mode)
        if (showSettingsFlyout) {
            float sPad = 16.0f * dpiScale;
            float hdrH = 22.0f * dpiScale;
            float hdrGap = 4.0f * dpiScale;
            float rowH = 46.0f * dpiScale;
            float rowGap = 4.0f * dpiScale;
            float secGap = 12.0f * dpiScale;
            float creditsH = 44.0f * dpiScale;

            auto addHeaderAt = [&](float cx0, float cx1, float& y, const wchar_t* title) {
                FlyoutItem h{}; h.rect = D2D1::RectF(cx0 + 2 * dpiScale, y, cx1, y + hdrH); h.label = title; h.isHeader = true;
                flyoutItems.push_back(h);
                y += hdrH + hdrGap;
            };
            auto addToggleAt = [&](float cx0, float cx1, float& y, FlyoutAction act, IconKind ic, const wchar_t* title, const wchar_t* desc, bool val) {
                FlyoutItem it{}; it.rect = D2D1::RectF(cx0, y, cx1, y + rowH);
                it.action = act; it.icon = ic; it.label = title; it.sublabel = desc; it.isActive = val; it.isToggleRow = true;
                flyoutItems.push_back(it);
                y += rowH + rowGap;
            };
            auto addCompactCredits = [&](float cx0, float cx1, float y) {
                FlyoutItem cred{};
                cred.rect = D2D1::RectF(cx0, y, cx1, y + creditsH);
                cred.label = L"Enhanced Snipping  •  by Ashix";
                cred.sublabel = L"Ctrl+Click or Double-Click icons";
                cred.isInfoCard = true;
                flyoutItems.push_back(cred);

                float icSz = 28.0f * dpiScale;
                float icGap = 6.0f * dpiScale;
                float icY = y + (creditsH - icSz) * 0.5f;
                float donateX = cx1 - 8.0f * dpiScale - icSz;
                float githubX = donateX - icGap - icSz;

                FlyoutItem gh{};
                gh.rect = D2D1::RectF(githubX, icY, githubX + icSz, icY + icSz);
                gh.action = FlyoutAction::OpenCreditGithub; gh.icon = IconKind::VecGithub;
                gh.tooltip = L"GitHub (Ctrl+Click | Double-Click)";
                flyoutItems.push_back(gh);

                FlyoutItem ko{};
                ko.rect = D2D1::RectF(donateX, icY, donateX + icSz, icY + icSz);
                ko.action = FlyoutAction::OpenCreditDonate; ko.icon = IconKind::VecHeart;
                ko.tooltip = L"Donate on Ko-fi (Ctrl+Click | Double-Click)";
                flyoutItems.push_back(ko);
            };

            auto preHintsSub = [&]() -> const wchar_t* {
                if (g_settings.preCaptureHints == PreCaptureHintsMode::Always) return L"Always | Click to cycle (Onboarding | Off)";
                if (g_settings.preCaptureHints == PreCaptureHintsMode::Onboarding) return L"Onboarding (5 captures) | Click to cycle";
                return L"Off | Click to enable Pre-Capture hints";
            };
            bool preHintsOn = (g_settings.preCaptureHints != PreCaptureHintsMode::Off);

            bool isRecSettings = (openedDirectlyAsRecording || prePrimary == PreCapturePrimary::ScreenRecording);
            if (isRecSettings) {
                float cardW = std::min(392.0f * dpiScale, std::max(320.0f * dpiScale, (mon.right - mon.left) - 24.0f * dpiScale));
                float totalH = sPad * 2.0f + (hdrH + hdrGap) + rowH * 8.0f + rowGap * 7.0f + secGap + creditsH;
                D2D1_RECT_F anchorBar = (preCaptureRect.right > preCaptureRect.left) ? preCaptureRect : toolbarRect;
                float fx = std::clamp((anchorBar.left + anchorBar.right - cardW) * 0.5f, mon.left + 12.0f, std::max(mon.left + 12.0f, mon.right - cardW - 12.0f));
                float fy = (preCaptureRect.right > preCaptureRect.left) ? (preCaptureRect.bottom + 10.0f * dpiScale) : pickFlyoutY(totalH);
                flyoutRect = D2D1::RectF(fx, fy, fx + cardW, fy + totalH);
                float x0 = fx + sPad, x1 = fx + cardW - sPad, y = fy + sPad;
                addHeaderAt(x0, x1, y, L"SCREEN RECORDING");
                addToggleAt(x0, x1, y, FlyoutAction::ToggleSettingPostRecAutoOpen, IconKind::VecRecorder, L"Auto-Open Recordings", L"Skip post-recording flyout & open directly", g_settings.postRecordingAutoOpen);
                addToggleAt(x0, x1, y, FlyoutAction::ToggleSettingPreferSnippingPlayer, IconKind::VecCamera, L"Use Default Video Player", L"Open finished MP4 in default video player", g_settings.preferSnippingToolPlayer);
                addToggleAt(x0, x1, y, FlyoutAction::ToggleSettingRecMuteMic, recMuteMic ? IconKind::VecMicOff : IconKind::VecMic, L"Mute Microphone", L"Start recording with microphone muted", recMuteMic);
                addToggleAt(x0, x1, y, FlyoutAction::ToggleSettingRecMuteSys, recMuteSys ? IconKind::VecSpeakerOff : IconKind::VecSpeaker, L"Mute System Audio", L"Start recording with desktop audio muted", recMuteSys);
                addToggleAt(x0, x1, y, FlyoutAction::ToggleSettingAutoLiveStandby, IconKind::VecLaser, L"Auto-Arm Live Overlay", L"Enable Ctrl+Move live laser during recording", g_settings.autoLiveStandbyOnRecord);
                addToggleAt(x0, x1, y, FlyoutAction::ToggleSettingPersistSleep, IconKind::VecLockPersist, L"Persist Across Sleep", L"Keep session open on display lock or sleep", g_settings.persistAcrossLockOrSleep);
                addToggleAt(x0, x1, y, FlyoutAction::CycleSettingPreCaptureHints, IconKind::VecStepBadge, L"Pre-Capture Hints", preHintsSub(), preHintsOn);
                addToggleAt(x0, x1, y, FlyoutAction::ToggleSettingEscClosesAll, IconKind::VecCancel, L"Esc Closes All", L"One-press Esc closes overlay & open panels", g_settings.escClosesAll);
                y += secGap - rowGap;
                addCompactCredits(x0, x1, y);
                return;
            }

            float colGap = 22.0f * dpiScale;
            float maxMonW = std::max(380.0f * dpiScale, (mon.right - mon.left) - 24.0f * dpiScale);
            float cardW = std::min(744.0f * dpiScale, maxMonW);
            float colW = (cardW - sPad * 2.0f - colGap) * 0.5f;
            float toolBtn = 40.0f * dpiScale;

            float leftColH = (hdrH + hdrGap) + rowH * 8.0f + rowGap * 7.0f;
            float rightColH = (hdrH + hdrGap) + rowH * 2.0f + rowGap
                + secGap + (hdrH + hdrGap) + toolBtn
                + secGap + (hdrH + hdrGap) + toolBtn
                + secGap + creditsH;
            float contentH = std::max(leftColH, rightColH);
            float totalH = sPad * 2.0f + contentH;

            float fx = std::clamp((toolbarRect.left + toolbarRect.right - cardW) * 0.5f, mon.left + 12.0f, std::max(mon.left + 12.0f, mon.right - cardW - 12.0f));
            float fy = pickFlyoutY(totalH);
            flyoutRect = D2D1::RectF(fx, fy, fx + cardW, fy + totalH);

            float lx0 = fx + sPad, lx1 = lx0 + colW;
            float rx0 = lx1 + colGap, rx1 = rx0 + colW;
            flyoutSeparators.push_back(lx1 + colGap * 0.5f);

            // Left Column: CAPTURE
            float ly = fy + sPad;
            addHeaderAt(lx0, lx1, ly, L"CAPTURE");
            addToggleAt(lx0, lx1, ly, FlyoutAction::ToggleSettingRoundedCorners, IconKind::VecRect, L"Rounded Corners", L"Apply soft rounded corners to exports", g_settings.roundedScreenshotCorners);
            addToggleAt(lx0, lx1, ly, FlyoutAction::ToggleSettingIncludeToolbar, IconKind::VecFullScreen, L"Capture Toolbar", L"Include the toolbar in saved images", g_settings.includeToolbarInScreenshot);
            addToggleAt(lx0, lx1, ly, FlyoutAction::ToggleSettingPersistSleep, IconKind::VecLockPersist, L"Persist Across Sleep", L"Keep active capture open on lock or sleep", g_settings.persistAcrossLockOrSleep);
            addToggleAt(lx0, lx1, ly, FlyoutAction::ToggleSettingResetHoverOut, IconKind::VecHand, L"Hover-Out Select Reset", L"Reset to Select | Lasso when leaving crop area", g_settings.resetToolOnHoverOut);
            addToggleAt(lx0, lx1, ly, FlyoutAction::ToggleSettingPostRecAutoOpen, IconKind::VecRecorder, L"Auto-Open Recordings", L"Skip post-recording flyout & open directly", g_settings.postRecordingAutoOpen);
            addToggleAt(lx0, lx1, ly, FlyoutAction::ToggleSettingBeautifyCard, IconKind::VecFillTint, L"Beautify Card (Shift+Ctrl+C)", L"Enable Shift+Ctrl+C studio card (Ctrl+C stays plain)", g_settings.enableBeautifyCard);
            addToggleAt(lx0, lx1, ly, FlyoutAction::CycleSettingPreCaptureHints, IconKind::VecStepBadge, L"Pre-Capture Hints", preHintsSub(), preHintsOn);
            addToggleAt(lx0, lx1, ly, FlyoutAction::ToggleSettingEscClosesAll, IconKind::VecCancel, L"Esc Closes All", L"One-press Esc closes overlay & open panels", g_settings.escClosesAll);

            // Right Column: OCR -> MANAGE TOOLS IN TOOLBAR -> COMPACT CREDITS
            float ry = fy + sPad;
            addHeaderAt(rx0, rx1, ry, L"OCR");
            addToggleAt(rx0, rx1, ry, FlyoutAction::ToggleSettingOcrAutoCopy, IconKind::VecTextExtractor, L"Auto-Copy Text", L"Copy extracted text to clipboard automatically", g_settings.ocrAutoCopy);
            addToggleAt(rx0, rx1, ry, FlyoutAction::ToggleSettingOcrRemoveBreaks, IconKind::VecLine, L"Single Line", L"Join line breaks into clean spaces", g_settings.ocrRemoveLineBreaks);
            {
                const wchar_t* omSub = (g_settings.ocrOutputMode == 1) ? L"Code | Preserve indentation & exact symbols"
                                     : (g_settings.ocrOutputMode == 2) ? L"Table | Tab-separated columns"
                                     : (g_settings.ocrOutputMode == 3) ? L"Raw | Unfiltered engine output"
                                                                       : L"Clean | Smart junk filter & reading order";
                addToggleAt(rx0, rx1, ry, FlyoutAction::CycleSettingOcrOutputMode, IconKind::VecText, L"OCR Output Mode", omSub, g_settings.ocrOutputMode != 3);
            }

            ry += secGap - rowGap;
            addHeaderAt(rx0, rx1, ry, L"MANAGE TOOLS IN TOOLBAR");
            struct ToolTog { FlyoutAction a; IconKind ic; const wchar_t* tip; bool on; };
            ToolTog tools[] = {
                { FlyoutAction::ToggleSettingShowLine,        IconKind::VecLine,        L"Line (L)",             g_settings.showLine },
                { FlyoutAction::ToggleSettingShowPen,         IconKind::VecPen,         L"Pen (P)",              g_settings.showPen },
                { FlyoutAction::ToggleSettingShowHighlighter, IconKind::VecHighlighter, L"Highlighter (H)",      g_settings.showHighlighter },
                { FlyoutAction::ToggleSettingShowText,        IconKind::VecText,        L"Text (T) | Steps (N)", g_settings.showText },
                { FlyoutAction::ToggleSettingShowBlur,        IconKind::VecBlurGaussian,L"Blur (B)",             g_settings.showBlur },
                { FlyoutAction::ToggleSettingShowEraser,      IconKind::VecEraserObject,L"Eraser (E)",           g_settings.showEraser },
            };
            constexpr int kToolTogCount = static_cast<int>(sizeof(tools) / sizeof(tools[0]));
            float tGap = std::clamp((colW - kToolTogCount * toolBtn) / std::max(1, kToolTogCount - 1), 6.0f * dpiScale, 12.0f * dpiScale);
            float rowTotalW = kToolTogCount * toolBtn + (kToolTogCount - 1) * tGap;
            float tx = rx0 + std::max(0.0f, (colW - rowTotalW) * 0.5f);
            for (const auto& t : tools) {
                FlyoutItem it{}; it.rect = D2D1::RectF(tx, ry, tx + toolBtn, ry + toolBtn);
                it.action = t.a; it.icon = t.ic; it.tooltip = t.tip; it.isActive = t.on;
                flyoutItems.push_back(it);
                tx += toolBtn + tGap;
            }
            ry += toolBtn + secGap;
            addHeaderAt(rx0, rx1, ry, L"TOOLBAR ACTIONS");
            struct ActTog { FlyoutAction a; IconKind ic; const wchar_t* glyph; const wchar_t* tip; bool on; };
            ActTog actions[] = {
                { FlyoutAction::ToggleSettingShowActionFullScreen,  IconKind::VecFullScreen,    L"",       L"Full Screen",            g_settings.showActionFullScreen },
                { FlyoutAction::ToggleSettingShowActionExtractText, IconKind::VecTextExtractor, L"",       L"Extract Text",           g_settings.showActionExtractText },
                { FlyoutAction::ToggleSettingShowActionColorPicker, IconKind::VecEyedropper,    L"",       L"Color Picker",           g_settings.showActionColorPicker },
                { FlyoutAction::ToggleSettingShowActionNativeSnip,  IconKind::FluentGlyph,      L"\xE78B", L"Native Snip",            g_settings.showActionNativeSnip },
                { FlyoutAction::ToggleSettingShowActionPin,         IconKind::FluentGlyph,      L"\xE718", L"Pin to Screen (Ctrl+P)", g_settings.showActionPin },
                { FlyoutAction::ToggleSettingShowActionSave,        IconKind::FluentGlyph,      L"\xE74E", L"Save (Ctrl+S)",          g_settings.showActionSave },
                { FlyoutAction::ToggleSettingShowActionCopy,        IconKind::FluentGlyph,      L"\xE8C8", L"Copy (Ctrl+C)",          g_settings.showActionCopy },
            };
            constexpr int kActTogCount = static_cast<int>(sizeof(actions) / sizeof(actions[0]));
            float actBtn = 38.0f * dpiScale;
            float aGap = std::clamp((colW - kActTogCount * actBtn) / std::max(1, kActTogCount - 1), 4.0f * dpiScale, 10.0f * dpiScale);
            float actRowW = kActTogCount * actBtn + (kActTogCount - 1) * aGap;
            float ax = rx0 + std::max(0.0f, (colW - actRowW) * 0.5f);
            for (const auto& ac : actions) {
                FlyoutItem it{}; it.rect = D2D1::RectF(ax, ry, ax + actBtn, ry + actBtn);
                it.action = ac.a; it.icon = ac.ic; it.glyph = ac.glyph; it.tooltip = ac.tip; it.isActive = ac.on;
                flyoutItems.push_back(it);
                ax += actBtn + aGap;
            }
            ry += actBtn + secGap;
            addCompactCredits(rx0, rx1, std::max(ry, fy + totalH - sPad - creditsH));
            return;
        }

        if (hideToolFlyoutOnMore) return;

        // 4. Contextual Tool Flyouts (Anchored near clicked tool, clean icons + tapered stroke slider)
        float swNorm = (currentStrokeWidth - 1.0f) / 11.0f;
        float opNorm = (currentFillPattern == FillPattern::None)
            ? ((currentStrokeOpacity - 0.15f) / 0.85f)
            : ((currentFillOpacity - 0.10f) / 0.75f);
        float fsNorm = (currentFontSize - 12.0f) / 36.0f;

        if (currentTool == ToolType::Arrow) {
            placeRow({
                { { {}, FlyoutAction::SetArrowStraight, 0, IconKind::VecArrowStraight, L"", L"Straight", currentArrowRouting == ArrowRouting::Straight, false, false, false, false, false, 0 }, false },
                { { {}, FlyoutAction::SetArrowCurved,   0, IconKind::VecArrowCurved,   L"", L"Curved",   currentArrowRouting == ArrowRouting::Curved,   false, false, false, false, false, 0 }, false },
                { { {}, FlyoutAction::SetArrowElbow,    0, IconKind::VecArrowElbow,    L"", L"Elbow",    currentArrowRouting == ArrowRouting::Elbow,    false, false, false, false, false, 0 }, true  },
                { { {}, FlyoutAction::SetStrokeSolid,   0, IconKind::VecStrokeSolid,   L"", L"Solid",    currentStrokePattern == StrokePattern::Solid,  false, false, false, false, false, 0 }, false },
                { { {}, FlyoutAction::SetStrokeDashed,  0, IconKind::VecStrokeDashed,  L"", L"Dashed",   currentStrokePattern == StrokePattern::Dashed, false, false, false, false, false, 0 }, true  },
                { { {}, FlyoutAction::SliderStrokeWidth,0, IconKind::None,             L"", L"Stroke",   false, false, false, true, false, false, swNorm }, true },
                { { {}, FlyoutAction::SetSketchyOn,     0, IconKind::VecSketchy,       L"", L"Sketchy",  currentSketchy,  false, false, false, false, false, 0 }, false },
                { { {}, FlyoutAction::SetSketchyOff,    0, IconKind::VecClean,         L"", L"Clean",    !currentSketchy, false, false, false, false, false, 0 }, selectedShapeId != 0 },
                { { {}, FlyoutAction::ToggleArrowDoubleEnded, 0, IconKind::VecArrowDouble, L"", L"Double-Ended Arrow", currentDoubleEndedArrow, false, false, false, false, false, 0 }, false },
                { { {}, FlyoutAction::EditSelectedLabel,0, IconKind::VecText,          L"", L"Add | Edit Label (Enter)", isEditingText, false, false, false, false, false, 0 }, false },
            });
        } else if (currentTool == ToolType::Rect || currentTool == ToolType::Ellipse || currentTool == ToolType::Diamond) {
            // Tint keeps outline by default; user can optionally toggle Hide Outline when Tint is active!
            bool borderlessTint = (currentFillPattern == FillPattern::DimmedTint && currentHideOutlineOnTint);
            std::vector<std::pair<FlyoutItem, bool>> row;
            if (g_settings.showRectangle)
                row.push_back({ { {}, FlyoutAction::SelectShapeRect,    0, IconKind::VecRect,    L"", L"Rectangle (R)", currentTool == ToolType::Rect,    false, false, false, false, false, 0 }, false });
            if (g_settings.showEllipse)
                row.push_back({ { {}, FlyoutAction::SelectShapeEllipse, 0, IconKind::VecEllipse, L"", L"Ellipse (O)",   currentTool == ToolType::Ellipse, false, false, false, false, false, 0 }, false });
            if (g_settings.showDiamond)
                row.push_back({ { {}, FlyoutAction::SelectShapeDiamond, 0, IconKind::VecDiamond, L"", L"Diamond (D)",   currentTool == ToolType::Diamond, false, false, false, false, false, 0 }, false });
            if (!row.empty()) row.back().second = true;
            if (!borderlessTint) {
                row.push_back({ { {}, FlyoutAction::SetStrokeSolid,   0, IconKind::VecStrokeSolid,  L"", L"Solid",   currentStrokePattern == StrokePattern::Solid,  false, false, false, false, false, 0 }, false });
                row.push_back({ { {}, FlyoutAction::SetStrokeDashed,  0, IconKind::VecStrokeDashed, L"", L"Dashed",  currentStrokePattern == StrokePattern::Dashed, false, false, false, false, false, 0 }, true  });
            }
            row.push_back({ { {}, FlyoutAction::SetFillNone,      0, IconKind::VecFillOutline,  L"", L"Outline", currentFillPattern == FillPattern::None,       false, false, false, false, false, 0 }, false });
            row.push_back({ { {}, FlyoutAction::SetFillDimmed,    0, IconKind::VecFillTint,     L"", L"Tint",    currentFillPattern == FillPattern::DimmedTint, false, false, false, false, false, 0 }, false });
            row.push_back({ { {}, FlyoutAction::SetFillHachure,   0, IconKind::VecFillHachure,  L"", L"Hachure", currentFillPattern == FillPattern::Hachure,    false, false, false, false, false, 0 }, currentFillPattern != FillPattern::DimmedTint });
            if (currentFillPattern == FillPattern::DimmedTint) {
                row.push_back({ { {}, FlyoutAction::ToggleHideOutlineOnTint, 0, IconKind::VecHideOutline, L"", L"Hide Outline", currentHideOutlineOnTint, false, false, false, false, false, 0 }, true });
            }
            row.push_back({ { {}, FlyoutAction::SliderFillOpacity,0, IconKind::None,            L"", L"Opacity", false, false, false, true, false, false, opNorm }, true });
            if (!borderlessTint) {
                row.push_back({ { {}, FlyoutAction::SliderStrokeWidth,0, IconKind::None,        L"", L"Stroke",  false, false, false, true, false, false, swNorm }, true });
            }
            row.push_back({ { {}, FlyoutAction::SetSketchyOn,     0, IconKind::VecSketchy,      L"", L"Sketchy", currentSketchy,  false, false, false, false, false, 0 }, false });
            row.push_back({ { {}, FlyoutAction::SetSketchyOff,    0, IconKind::VecClean,        L"", L"Clean",   !currentSketchy, false, false, false, false, false, 0 }, false });
            placeRow(row);
        } else if (currentTool == ToolType::Line || currentTool == ToolType::Pen || currentTool == ToolType::Highlighter || currentTool == ToolType::Laser) {
            placeRow({
                { { {}, FlyoutAction::SliderStrokeWidth, 0, IconKind::None, L"", currentTool == ToolType::Laser ? L"Laser Thickness" : L"Stroke", false, false, false, true, false, false, swNorm }, false },
            });
        } else if (currentTool == ToolType::Text || currentTool == ToolType::StepBadge) {
            std::vector<std::pair<FlyoutItem, bool>> row = {
                { { {}, FlyoutAction::SetTextPlain,       0, IconKind::VecTextPlain,  L"", L"Plain",  !currentTextBackdrop, false, false, false, false, false, 0 }, false },
                { { {}, FlyoutAction::SetTextFilled,      0, IconKind::VecTextFilled, L"", L"Filled", currentTextBackdrop,  false, false, false, false, false, 0 }, true  },
            };
            if (g_settings.showStepBadge) {
                row.push_back({ { {}, FlyoutAction::ToggleTextStepMode, 0, IconKind::VecStepBadge,  L"", textStepCalloutMode ? L"Step Callout 1,2,3 (On)" : L"Step Callout 1,2,3 (Off)", textStepCalloutMode, false, false, false, false, false, 0 }, !textStepCalloutMode });
                if (textStepCalloutMode) {
                    row.push_back({ { {}, FlyoutAction::ResetStepCounter, 0, IconKind::VecCancel, L"", L"Reset Step to 1 (Shift+Click)", nextStepNumber == 1, false, false, false, false, false, 0 }, true });
                }
            }
            row.push_back({ { {}, FlyoutAction::SliderFontSize, 0, IconKind::None, L"", L"Size", false, false, false, true, false, false, fsNorm }, false });
            placeRow(row);
        } else if (currentTool == ToolType::Blur) {
            float blurNorm = static_cast<float>(std::clamp(currentBlurIntensity, 1, 10) - 1) / 9.0f;
            bool lockActive = blurLockDefault;
            if (selectedShapeId != 0) {
                if (const Shape* sel = const_cast<SketchOverlay*>(this)->FindShapeById(selectedShapeId)) {
                    if (sel->type == ToolType::Blur) lockActive = sel->locked;
                }
            }
            placeRow({
                { { {}, FlyoutAction::SetBlurGaussian,     0, IconKind::VecBlurGaussian, L"", L"Gaussian",  currentBlurMode == BlurMode::Gaussian, false, false, false, false, false, 0 }, false },
                { { {}, FlyoutAction::SetBlurMosaic,       0, IconKind::VecBlurMosaic,   L"", L"Mosaic",    currentBlurMode == BlurMode::Mosaic,   false, false, false, false, false, 0 }, true  },
                { { {}, FlyoutAction::SliderBlurIntensity, 0, IconKind::None,            L"", L"Intensity (Scroll)", false, false, false, true, false, false, blurNorm }, true  },
                { { {}, FlyoutAction::ToggleBlurLock,      0, IconKind::VecLockPersist,  L"", lockActive ? L"Blurs Locked (Click to Unlock)" : L"Blurs Unlocked (Click to Lock)", lockActive, false, false, false, false, false, 0 }, false },
                { { {}, FlyoutAction::AutoBlurSensitive,   0, IconKind::VecTextExtractor,L"", L"Auto-Blur Sensitive Text (OCR)", showOcrOverlay, false, false, false, false, false, 0 }, false },
            });
        } else if (currentTool == ToolType::Eraser) {
            placeRow({
                { { {}, FlyoutAction::SetEraserObject, 0, IconKind::VecEraserObject, L"", L"Object Eraser", currentEraserMode == EraserMode::Object,      false, false, false, false, false, 0 }, false },
                { { {}, FlyoutAction::SetEraserSplit,  0, IconKind::VecEraserSplit,  L"", L"Stroke Eraser", currentEraserMode == EraserMode::StrokeSplit, false, false, false, false, false, 0 }, true  },
                { { {}, FlyoutAction::ToggleAutoErase, 0, IconKind::VecAutoErase,    L"", L"Auto-Erase",    autoEraseMode,                                  false, false, false, false, false, 0 }, false },
            });
        }
    }

    // ------------------------------------------------------------------------
    // Actions, Verified Clipboard Copy & Smart Storage Folders
    // ------------------------------------------------------------------------

    void PersistCurrentColor() const {
        int r = std::clamp(static_cast<int>(std::round(currentColor.r * 255.0f)), 0, 255);
        int g = std::clamp(static_cast<int>(std::round(currentColor.g * 255.0f)), 0, 255);
        int b = std::clamp(static_cast<int>(std::round(currentColor.b * 255.0f)), 0, 255);
        Wh_SetIntValue(L"rt_lastColorRgb", (r << 16) | (g << 8) | b);
    }

    void ApplyStyleToSelected() {
        auto applyOne = [&](Shape* s) {
            if (!s) return;
            s->color = currentColor;
            if (currentHasCustomFillColor) { s->fillColor = currentFillColor; s->hasCustomFillColor = true; }
            s->strokeWidth = currentStrokeWidth;
            s->strokeOpacity = currentStrokeOpacity;
            s->fillOpacity = currentFillOpacity;
            s->strokePattern = currentStrokePattern;
            s->fillPattern = currentFillPattern;
            s->hideOutlineOnTint = currentHideOutlineOnTint;
            s->sketchy = currentSketchy;
            if (s->type == ToolType::Arrow) { s->arrowRouting = currentArrowRouting; s->doubleEndedArrow = currentDoubleEndedArrow; }
            if (s->type == ToolType::Text) { s->textBackdrop = currentTextBackdrop; s->fontSize = currentFontSize; }
            if (s->type == ToolType::StepBadge) { s->textBackdrop = currentTextBackdrop; s->fontSize = currentFontSize; }
            if (s->type == ToolType::Blur) { s->blurMode = currentBlurMode; s->blurIntensity = currentBlurIntensity; }
        };
        if (selectedShapeId != 0) {
            if (Shape* s = FindShapeById(selectedShapeId)) { PushUndo(); applyOne(s); UpdateBoundArrows(); }
        } else if (!selectedIds.empty()) {
            PushUndo();
            for (uint32_t id : selectedIds) applyOne(FindShapeById(id));
            UpdateBoundArrows();
        } else if (currentTool == ToolType::Blur) {
            // Update ONLY the most recently created Blur shape (leaving earlier blurs untouched unless manually selected)
            for (int i = static_cast<int>(shapes.size()) - 1; i >= 0; --i) {
                if (shapes[i].type == ToolType::Blur) {
                    if (shapes[i].blurMode != currentBlurMode || shapes[i].blurIntensity != currentBlurIntensity) {
                        shapes[i].blurMode = currentBlurMode;
                        shapes[i].blurIntensity = currentBlurIntensity;
                        renderer.InvalidateBlurForShape(shapes[i].id);
                    }
                    break;
                }
            }
        }
    }

    void SelectTool(ToolType t) {
        SaveCurrentToolStyle();
        if (isEditingText && editingTextId != 0) AutoFitTextInsideCrop(editingTextId);
        if (t == ToolType::Rect || t == ToolType::Ellipse || t == ToolType::Diamond) activeShapeKind = t;
        currentTool = t;
        LoadToolStyle(t);
        isEditingText = false; editingTextId = 0; isTwoClickArrow = false;
        PruneEmptyTextShapes();
        CancelHoverOutTimer();
        showColorFlyout = showFillColorFlyout = showCustomSpectrum = showSettingsFlyout = showClearConfirm = hideToolFlyoutOnMore = false;
        if (ocrOverlayFromAutoBlur) {
            showOcrOverlay = (t == ToolType::Blur) && !ocrWords.empty();
        }
        if (t == ToolType::Blur && mode == OverlayMode::FreezeCapture && hasSelection && !ocrAutoScanTriggered && ocrWords.empty() && !ocrExtracting) {
            ocrAutoScanTriggered = true;
            TriggerInCropOcr(true);
        }
        SyncCursor();
        StartAnimTimer();
        RequestRepaint();
    }

    void ToggleFullScreenCrop() {
        if (isFullScreenToggled && hasPrevCrop) {
            cropRect = prevCropRect; isFullScreenToggled = false;
            InvalidateActiveOcrSession(true);
            ShowToast(L"Restored previous selection", 0.9); RequestRepaint(); return;
        }
        if (hasSelection) { prevCropRect = cropRect; hasPrevCrop = true; }
        POINT pt{ static_cast<LONG>(lastMouse.x) + vx, static_cast<LONG>(lastMouse.y) + vy };
        HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi{}; mi.cbSize = sizeof(mi);
        if (GetMonitorInfoW(mon, &mi)) {
            cropRect = D2D1::RectF(
                static_cast<float>(mi.rcMonitor.left - vx), static_cast<float>(mi.rcMonitor.top - vy),
                static_cast<float>(mi.rcMonitor.right - vx), static_cast<float>(mi.rcMonitor.bottom - vy));
            hasSelection = true; hasFreeformCrop = false; hasCircleCrop = false; isFullScreenToggled = true;
            InvalidateActiveOcrSession(true);
            UpdateToolbarVisibilityTarget();
            ShowToast(L"Full Screen (click again to revert)", 1.0);
            RequestRepaint();
        }
    }

    void ScheduleLazyOcr() {
        if (mode != OverlayMode::FreezeCapture || !frozenBits || !hwnd || ocrExtracting) return;
        ocrDelayPending = true;
        ocrAnimPhase = 0.0f;
        StartAnimTimer();
        ShowToast(L"Extracting text...", 2.5);
        SetTimer(hwnd, kTimerOcrDelay, 220, nullptr); // Brief smooth outline animation before launching OCR worker
        RequestRepaint();
    }

    void TriggerInCropOcr(bool autoBlurOnComplete = false) {
        if (mode != OverlayMode::FreezeCapture || !frozenBits || ocrExtracting) return;
        ocrDelayPending = false;
        if (hwnd) KillTimer(hwnd, kTimerOcrDelay);
        ocrExtracting = true;
        ocrPendingAutoBlur = autoBlurOnComplete;
        if (!autoBlurOnComplete) pendingExportAfterOcr = PendingExportAfterOcr::None;
        StartAnimTimer();
        D2D1_RECT_F srcRect = hasSelection ? cropRect : D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh));
        int cropX = std::clamp(static_cast<int>(std::round(srcRect.left)), 0, std::max(0, vw - 1));
        int cropY = std::clamp(static_cast<int>(std::round(srcRect.top)), 0, std::max(0, vh - 1));
        int cropW = std::clamp(static_cast<int>(std::round(srcRect.right - srcRect.left)), 1, vw - cropX);
        int cropH = std::clamp(static_cast<int>(std::round(srcRect.bottom - srcRect.top)), 1, vh - cropY);
        size_t ocrBytes = 0;
        if (!CheckedImageBytes(cropW, cropH, 4, ocrBytes)) { ocrExtracting = false; return; }
        auto* params = new OcrTaskParams{};
        params->cropW = cropW;
        params->cropH = cropH;
        params->needsAlphaFixup = true; // F22: Perform per-pixel alpha fixup on background worker thread
        params->bgraPixels.resize(static_cast<size_t>(cropW) * static_cast<size_t>(cropH));
        const uint32_t* srcBgra = static_cast<const uint32_t*>(frozenBits);
        const size_t rowBytes = static_cast<size_t>(cropW) * sizeof(uint32_t);
        for (int y = 0; y < cropH; ++y) {
            const uint32_t* row = srcBgra + static_cast<size_t>(cropY + y) * static_cast<size_t>(vw) + cropX;
            uint32_t* dst = params->bgraPixels.data() + static_cast<size_t>(y) * static_cast<size_t>(cropW);
            memcpy(dst, row, rowBytes);
        }
        params->autoCopy = g_settings.ocrAutoCopy;
        params->removeLineBreaks = g_settings.ocrRemoveLineBreaks;
        params->ocrOutputMode = g_settings.ocrOutputMode;
        params->ocrJunkFilter = g_settings.ocrJunkFilter;
        params->ocrLanguage = g_settings.ocrLanguage;
        params->mixedThemeDualPass = g_settings.ocrMixedThemeDualPass;
        params->originX = static_cast<float>(cropX);
        params->originY = static_cast<float>(cropY);
        params->autoBlurOnComplete = autoBlurOnComplete;
        params->ocrSessionGen = ++ocrSessionGen;
        HANDLE th = CreateThread(nullptr, 0, OcrWorkerProc, params, 0, nullptr);
        if (th) TrackAuxThread(th);
        else { delete params; ocrExtracting = false; }
    }

    void TriggerLivePrivacyBlurScan() {
        if (recPrivacyScanning) return;
        int cropX = std::clamp(static_cast<int>(std::round(cropRect.left)), 0, std::max(0, vw - 1));
        int cropY = std::clamp(static_cast<int>(std::round(cropRect.top)), 0, std::max(0, vh - 1));
        int cropW = std::clamp(static_cast<int>(std::round(cropRect.right - cropRect.left)), 1, vw - cropX);
        int cropH = std::clamp(static_cast<int>(std::round(cropRect.bottom - cropRect.top)), 1, vh - cropY);
        size_t capBytes = 0;
        if (!CheckedImageBytes(cropW, cropH, 4, capBytes)) {
            auto* failP = new OcrDonePayload{};
            failP->autoBlurOnComplete = true;
            failP->sessionGen = recSessionGen;
            if (!PostToHostWnd(WM_APP_OCR_DONE, 0, reinterpret_cast<LPARAM>(failP))) delete failP;
            return;
        }
        // F22: Offload synchronous screen BitBlt + full-image copy completely off the UI thread!
        recPrivacyScanning = true;
        recLastPrivacyScanSec = g_clock.NowSec();
        auto* params = new OcrTaskParams{};
        params->captureScreenInWorker = true;
        params->screenCapX = vx + cropX;
        params->screenCapY = vy + cropY;
        params->cropW = cropW;
        params->cropH = cropH;
        params->autoCopy = false;
        params->removeLineBreaks = false;
        params->ocrOutputMode = 0;
        params->ocrJunkFilter = g_settings.ocrJunkFilter;
        params->ocrLanguage = g_settings.ocrLanguage;
        params->mixedThemeDualPass = g_settings.ocrMixedThemeDualPass;
        params->originX = static_cast<float>(cropX);
        params->originY = static_cast<float>(cropY);
        params->autoBlurOnComplete = true;
        params->sessionGen = recSessionGen;
        HANDLE th = CreateThread(nullptr, 0, OcrWorkerProc, params, 0, nullptr);
        if (th) TrackAuxThread(th);
        else {
            delete params;
            recPrivacyScanning = false;
            auto* failP = new OcrDonePayload{};
            failP->autoBlurOnComplete = true;
            failP->sessionGen = recSessionGen;
            if (!PostToHostWnd(WM_APP_OCR_DONE, 0, reinterpret_cast<LPARAM>(failP))) delete failP;
        }
    }

    bool IsRectAlreadyBlurred(const D2D1_RECT_F& target) const {
        for (const auto& s : shapes) {
            if (s.type != ToolType::Blur) continue;
            if (RectCoverageRatio(target, s.NormalizedRect()) >= 0.50f) return true;
        }
        return false;
    }

    int AutoBlurSensitiveWords(bool includeSelected = true) {
        std::vector<D2D1_RECT_F> targets;
        for (const auto& w : ocrWords) {
            if (!(w.sensitive || (includeSelected && w.selected))) continue;
            if (IsRectAlreadyBlurred(w.rect)) continue;
            targets.push_back(w.rect);
        }
        if (targets.empty()) return 0;
        PushUndo();
        for (const auto& tr : targets) {
            Shape bs;
            bs.id = nextShapeId++; bs.seed = bs.id * 2654435761u;
            bs.type = ToolType::Blur;
            bs.x1 = std::max(cropRect.left, tr.left - 3.0f);
            bs.y1 = std::max(cropRect.top, tr.top - 2.0f);
            bs.x2 = std::min(cropRect.right, tr.right + 3.0f);
            bs.y2 = std::min(cropRect.bottom, tr.bottom + 2.0f);
            bs.blurMode = currentBlurMode;
            bs.blurIntensity = currentBlurIntensity;
            bs.locked = blurLockDefault;
            bs.isAutoSensitiveBlur = true;
            shapes.push_back(bs);
        }
        for (auto& w : ocrWords) w.selected = false;
        return static_cast<int>(targets.size());
    }

    void ExecuteToolbarAction(const ToolbarButton& b) {
        ++layoutEpoch;
        switch (b.action) {
            case ButtonAction::PrePrimaryScreenshot: prePrimary = PreCapturePrimary::Screenshot; showWindowPicker = false; ResetPreCaptureHintCycle(); break;
            case ButtonAction::PrePrimaryRecording:
                if (!g_settings.useEnhancedScreenRecorder) {
                    Close();
                    PostToHostWnd( WM_APP_TRIGGER_NATIVE, static_cast<WPARAM>(NativeAction::ScreenRecord), 0);
                    return;
                }
                prePrimary = PreCapturePrimary::ScreenRecording;
                captureShape = CaptureShapeMode::Rectangle;
                showWindowPicker = false;
                ResetPreCaptureHintCycle();
                break;
            case ButtonAction::PrePrimaryOcr:
                // Stay in our modern reimagined overlay for OCR extraction (never open old Windows UI!)
                prePrimary = PreCapturePrimary::Ocr; captureShape = CaptureShapeMode::Rectangle; showWindowPicker = false; ResetPreCaptureHintCycle();
                ShowToast(L"Drag a region to extract text", 1.2); break;
            case ButtonAction::PreShapeRect:
                captureShape = CaptureShapeMode::Rectangle;
                showWindowPicker = false;
                RefreshPreCaptureIdleTimer();
                ResetPreCaptureHintCycle();
                break;
            case ButtonAction::PreShapeCircle:
                captureShape = CaptureShapeMode::Circle;
                showWindowPicker = false;
                CancelPreCaptureIdleTimer();
                ResetPreCaptureHintCycle();
                break;
            case ButtonAction::PreShapeWindow:
                captureShape = CaptureShapeMode::Window;
                showSettingsFlyout = false;
                showWindowPicker = !showWindowPicker;
                CancelPreCaptureIdleTimer();
                StartAnimTimer();
                break;
            case ButtonAction::PreShapeFull:
                captureShape = CaptureShapeMode::FullScreen;
                showWindowPicker = false;
                DismissPreCaptureHint();
                ToggleFullScreenCrop();
                RecordPreCaptureHintCapture();
                if (prePrimary == PreCapturePrimary::Ocr) ScheduleLazyOcr();
                return;
            case ButtonAction::PreShapeFreeform: captureShape = CaptureShapeMode::Freeform; showWindowPicker = false; ResetPreCaptureHintCycle(); break;
            case ButtonAction::PreOcrMenu:
                showOcrMiniMenu = !showOcrMiniMenu; break;
            case ButtonAction::PreEyedropper:
                Open(OverlayMode::ColorPicker, false); return;
            case ButtonAction::OpenEyedropper:
                // Non-destructive inline Color Picker when opened from inside active capture/live session; standalone otherwise!
                SelectTool(ToolType::Select);
                if (mode == OverlayMode::FreezeCapture && hasSelection) {
                    inlineColorSampling = true;
                    showColorFlyout = showFillColorFlyout = showCustomSpectrum = showSettingsFlyout = showClearConfirm = false;
                    ShowToast(L"Click anywhere to pick color (Esc to cancel)", 1.3);
                    RequestRepaint();
                } else {
                    Open(OverlayMode::ColorPicker, false);
                }
                return;
            case ButtonAction::RecStart:          StartRecordingCountdown(); return;
            case ButtonAction::RecToggleLaser:
                recLaserEnabled = !recLaserEnabled;
                isLaserDown = recLaserEnabled;
                g_hookState.recLaserEnabled.store(recLaserEnabled);
                g_hookState.isLaserDown.store(isLaserDown);
                if (recLaserEnabled) {
                    POINT pt{}; GetCursorPos(&pt);
                    laserTrail.push_back({ static_cast<float>(pt.x - vx), static_cast<float>(pt.y - vy), g_clock.NowSec() });
                    StartAnimTimer();
                    RequestRepaint();
                }
                SyncRecorderOverlayComposite();
                RenderRecBar(); break;
            case ButtonAction::RecTogglePrivacyBlur:
                if (recPrivacyBlur && recPrivacyScanning) {
                    ShowToast(L"Privacy Blur | Scan already in progress", 1.4);
                    break;
                }
                recPrivacyBlur = !recPrivacyBlur;
                ResetPrivacyFrameDiff();
                if (recPrivacyBlur) {
                    recPrivacyBoxes.clear();
                    // Keep live recording visible while scanning (no black-screen flash); veil only before start or on OCR failure.
                    recPrivacyFailClosedVeil = (recPhase != RecPhase::Recording && recPhase != RecPhase::Paused);
                    if (recPhase == RecPhase::Recording || recPhase == RecPhase::Paused) {
                        ShowToast(L"Privacy Blur | Scanning sensitive text...", 1.5);
                        TriggerLivePrivacyBlurScan();
                    }
                } else {
                    recPrivacyScanning = false;
                    recPrivacyFailClosedVeil = false;
                    recPrivacyBoxes.clear();
                    recPrivacyBoxGrace.clear();
                    recPrivacyBgBits.clear(); recPrivacyBgW = recPrivacyBgH = 0;
                    SyncRecorderOverlayComposite();
                    // N02: If recorder was held waiting for Privacy OCR, start immediately now that user disabled Privacy Blur
                    if (recWaitingForPrivacyOcr && (recPhase == RecPhase::Recording || recPhase == RecPhase::Paused)) {
                        StartNativeRecorderSession();
                    }
                }
                RenderRecBar(); RequestRepaint(); break;
            case ButtonAction::RecUnblurLast:
                if (recPrivacyFailClosedVeil) {
                    recPrivacyFailClosedVeil = false;
                    ShowToast(L"Full-region Privacy Veil lifted | Sensitive info may be visible", 2.2);
                    RenderRecBar(); RequestRepaint();
                } else if (!recPrivacyBoxes.empty()) {
                    if (IsModifierDown(VK_SHIFT)) { recPrivacyBoxes.clear(); recPrivacyBoxGrace.clear(); }
                    else { recPrivacyBoxes.pop_back(); if (!recPrivacyBoxGrace.empty()) recPrivacyBoxGrace.pop_back(); }
                    SyncRecorderOverlayComposite();
                    renderer.ClearDeviceCaches();
                    ShowToast(L"Unblurred item | May contain sensitive info", 2.2);
                    RenderRecBar(); RequestRepaint();
                } else {
                    ShowToast(L"No active blur masks to remove", 1.2);
                }
                break;
            case ButtonAction::RecToggleMic:      recMuteMic = !recMuteMic; g_recorder.SetMuteMic(recMuteMic); RenderRecBar(); break;
            case ButtonAction::RecToggleSysAudio: recMuteSys = !recMuteSys; g_recorder.SetMuteSys(recMuteSys); RenderRecBar(); break;
            case ButtonAction::RecPauseResume:
                if (recPhase == RecPhase::Recording) { recPhase = RecPhase::Paused; g_recorder.SetPaused(true); }
                else if (recPhase == RecPhase::Paused) { recPhase = RecPhase::Recording; g_recorder.SetPaused(false); }
                g_hookState.recPhase.store(static_cast<int>(recPhase));
                RenderRecBar(); break;
            case ButtonAction::RecStop:           FinishNativeRecording(false); return;
            case ButtonAction::RecDiscard:        FinishNativeRecording(true); return;
            case ButtonAction::PreClose:
            case ButtonAction::CloseOverlay:      Close(); return;

            case ButtonAction::ToolSelect:      SelectTool(ToolType::Select); break;
            case ButtonAction::ToolLaser:       SelectTool(ToolType::Laser); break;
            case ButtonAction::ToolRect:        SelectTool(activeShapeKind); break;
            case ButtonAction::ToolEllipse:     SelectTool(ToolType::Ellipse); break;
            case ButtonAction::ToolDiamond:     SelectTool(ToolType::Diamond); break;
            case ButtonAction::ToolArrow:       SelectTool(ToolType::Arrow); break;
            case ButtonAction::ToolLine:        SelectTool(ToolType::Line); break;
            case ButtonAction::ToolPen:         SelectTool(ToolType::Pen); break;
            case ButtonAction::ToolHighlighter: SelectTool(ToolType::Highlighter); break;
            case ButtonAction::ToolText:        SelectTool(ToolType::Text); break;
            case ButtonAction::ToolBlur:        SelectTool(ToolType::Blur); break;
            case ButtonAction::ToolStepBadge:   SelectTool(ToolType::StepBadge); break;
            case ButtonAction::ToolEraser:      SelectTool(ToolType::Eraser); break;
            case ButtonAction::ToggleColorFlyout:
                showColorFlyout = !showColorFlyout;
                showFillColorFlyout = showCustomSpectrum = showSettingsFlyout = showClearConfirm = false;
                StartAnimTimer();
                break;
            case ButtonAction::ToggleFillColorFlyout:
                showFillColorFlyout = !showFillColorFlyout;
                showColorFlyout = showCustomSpectrum = showSettingsFlyout = showClearConfirm = false;
                StartAnimTimer();
                break;
            case ButtonAction::ToggleAutoFade:
                liveAutoFade = !liveAutoFade; ShowToast(liveAutoFade ? L"Auto-Fade: On" : L"Auto-Fade: Off", 0.9); break;
            case ButtonAction::TogglePointerMode: SetPointerMode(true); return;
            case ButtonAction::Undo: Undo(); break;
            case ButtonAction::Redo: Redo(); break;
            case ButtonAction::RequestClearAll:
                if (!shapes.empty()) {
                    showClearConfirm = !showClearConfirm;
                    showColorFlyout = showFillColorFlyout = showSettingsFlyout = false;
                    StartAnimTimer();
                }
                break;
            case ButtonAction::ToggleFullScreenCrop: SelectTool(ToolType::Select); ToggleFullScreenCrop(); return;
            case ButtonAction::RunInCropOcr: SelectTool(ToolType::Select); TriggerInCropOcr(); return;
            case ButtonAction::NativeSnip:
                SelectTool(ToolType::Select);
                Close(); PostToHostWnd( WM_APP_TRIGGER_NATIVE, static_cast<WPARAM>(NativeAction::Snip), 0); return;
            case ButtonAction::PinToScreen:   SelectTool(ToolType::Select); PinCropToScreen(); return;
            case ButtonAction::SaveFile:      SelectTool(ToolType::Select); ExportCapture(g_settings.copyOnSave, true, false); return;
            case ButtonAction::CopyClipboard: SelectTool(ToolType::Select); ExportCapture(true, false, false); return;
            case ButtonAction::ToggleExpand:
                SelectTool(ToolType::Select);
                toolbarExpanded = !toolbarExpanded;
                hideToolFlyoutOnMore = toolbarExpanded;
                showSettingsFlyout = showColorFlyout = showFillColorFlyout = showClearConfirm = false;
                StartAnimTimer();
                break;
            case ButtonAction::ToggleSettingsFlyout: {
                bool nextSettings = !showSettingsFlyout;
                if (hasSelection) SelectTool(ToolType::Select);
                showSettingsFlyout = nextSettings;
                showWindowPicker = showOcrMiniMenu = showColorFlyout = showFillColorFlyout = showClearConfirm = false;
                flyoutAnimT = 0.0f; flyoutAnimAlpha = 0.0f;
                RefreshPreCaptureIdleTimer();
                StartAnimTimer();
                break;
            }
        }
        RequestRepaint();
    }

    void ApplySliderAt(const FlyoutItem& it, float x) {
        float t = std::clamp((x - it.rect.left) / std::max(1.0f, it.rect.right - it.rect.left), 0.0f, 1.0f);
        if (it.action == FlyoutAction::SliderStrokeWidth) {
            currentStrokeWidth = std::round(1.0f + t * 11.0f);
            ApplyStyleToSelected();
        } else if (it.action == FlyoutAction::SliderFillOpacity) {
            if (currentFillPattern == FillPattern::None) {
                currentStrokeOpacity = 0.15f + t * 0.85f;
            } else {
                currentFillOpacity = 0.10f + t * 0.75f;
            }
            ApplyStyleToSelected();
        } else if (it.action == FlyoutAction::SliderFontSize) {
            currentFontSize = std::round(12.0f + t * 36.0f);
            ApplyStyleToSelected();
        } else if (it.action == FlyoutAction::SliderBlurIntensity) {
            currentBlurIntensity = std::clamp(static_cast<int>(std::round(1.0f + t * 9.0f)), 1, 10);
            ApplyStyleToSelected();
        } else if (it.action == FlyoutAction::PickSpectrumColor) {
            customHue = t;
            // Muted, tasteful studio tones instead of harsh neon saturation
            D2D1_COLOR_F picked = HsvToColorF(t * 360.0f, 0.56f, 0.86f);
            if (showFillColorFlyout) {
                currentFillColor = picked;
                currentHasCustomFillColor = true;
            } else {
                currentColor = picked;
                PersistCurrentColor();
            }
            ApplyStyleToSelected();
        }
        SaveCurrentToolStyle();
        RequestRepaint();
    }

    void ExecuteFlyoutAction(const FlyoutItem& it, float clickX) {
        ++layoutEpoch;
        if (it.isSlider || it.isSpectrum) { ApplySliderAt(it, clickX); return; }
        switch (it.action) {
            case FlyoutAction::EditSelectedLabel:
                if (selectedShapeId != 0) {
                    if (Shape* s = FindShapeById(selectedShapeId)) {
                        if (s->type == ToolType::Arrow || s->type == ToolType::Line || s->type == ToolType::Rect || s->type == ToolType::Ellipse || s->type == ToolType::Diamond || s->type == ToolType::Text || s->type == ToolType::StepBadge) {
                            BeginInlineTextEdit(s->id);
                        }
                    }
                } else {
                    ShowToast(L"Select an arrow or shape first (or double-click it)", 1.3);
                }
                break;
            case FlyoutAction::ToggleArrowDoubleEnded: currentDoubleEndedArrow = !currentDoubleEndedArrow; ApplyStyleToSelected(); break;
            case FlyoutAction::SetArrowStraight: currentArrowRouting = ArrowRouting::Straight; SaveCurrentToolStyle(); ApplyStyleToSelected(); break;
            case FlyoutAction::SetArrowCurved:   currentArrowRouting = ArrowRouting::Curved;   SaveCurrentToolStyle(); ApplyStyleToSelected(); break;
            case FlyoutAction::SetArrowElbow:    currentArrowRouting = ArrowRouting::Elbow;    SaveCurrentToolStyle(); ApplyStyleToSelected(); break;
            case FlyoutAction::SetStrokeSolid:
                currentStrokePattern = StrokePattern::Solid;
                SaveCurrentToolStyle(); ApplyStyleToSelected(); break;
            case FlyoutAction::SetStrokeDashed:
                currentStrokePattern = StrokePattern::Dashed;
                SaveCurrentToolStyle(); ApplyStyleToSelected(); break;
            case FlyoutAction::SetFillNone:      currentFillPattern = FillPattern::None;       SaveCurrentToolStyle(); ApplyStyleToSelected(); StartAnimTimer(); break;
            case FlyoutAction::SetFillDimmed:
                currentFillPattern = FillPattern::DimmedTint;
                SaveCurrentToolStyle();
                ApplyStyleToSelected();
                StartAnimTimer();
                break;
            case FlyoutAction::SetFillHachure:
                currentFillPattern = FillPattern::Hachure;
                SaveCurrentToolStyle();
                ApplyStyleToSelected();
                StartAnimTimer();
                break;
            case FlyoutAction::ToggleHideOutlineOnTint:
                currentHideOutlineOnTint = !currentHideOutlineOnTint;
                SaveCurrentToolStyle();
                ApplyStyleToSelected();
                StartAnimTimer();
                break;
            case FlyoutAction::SetSketchyOn:     currentSketchy = true;  SaveCurrentToolStyle(); ApplyStyleToSelected(); break;
            case FlyoutAction::SetSketchyOff:    currentSketchy = false; SaveCurrentToolStyle(); ApplyStyleToSelected(); break;
            case FlyoutAction::SetTextPlain:     currentTextBackdrop = false; SaveCurrentToolStyle(); ApplyStyleToSelected(); StartAnimTimer(); break;
            case FlyoutAction::SetTextFilled:    currentTextBackdrop = true;  SaveCurrentToolStyle(); ApplyStyleToSelected(); StartAnimTimer(); break;
            case FlyoutAction::SetBlurMosaic:    currentBlurMode = BlurMode::Mosaic;   SaveCurrentToolStyle(); ApplyStyleToSelected(); break;
            case FlyoutAction::SetBlurGaussian:  currentBlurMode = BlurMode::Gaussian; SaveCurrentToolStyle(); ApplyStyleToSelected(); break;
            case FlyoutAction::ToggleBlurLock: {
                if (selectedShapeId != 0) {
                    if (Shape* sel = FindShapeById(selectedShapeId); sel && sel->type == ToolType::Blur) {
                        sel->locked = !sel->locked;
                        if (sel->locked) selectedShapeId = 0;
                        ShowToast(sel->locked ? L"Blur locked" : L"Blur unlocked", 1.0);
                        break;
                    }
                }
                blurLockDefault = !blurLockDefault;
                for (auto& s : shapes) {
                    if (s.type == ToolType::Blur) s.locked = blurLockDefault;
                }
                if (blurLockDefault && selectedShapeId != 0) {
                    if (Shape* sel = FindShapeById(selectedShapeId); sel && sel->type == ToolType::Blur) selectedShapeId = 0;
                }
                ShowToast(blurLockDefault ? L"Blurs locked (immune to Select | Lasso)" : L"Blurs unlocked (editable)", 1.3);
                break;
            }
            case FlyoutAction::AutoBlurSensitive:
                if (ocrExtracting) {
                    ShowToast(L"Auto-Blur | Scan already in progress", 1.4);
                    break;
                }
                if (!ocrWords.empty()) {
                    int n = AutoBlurSensitiveWords(true);
                    if (n > 0) {
                        wchar_t msg[64]{}; swprintf_s(msg, L"Auto-blurred %d text item(s)", n);
                        ShowToast(msg, 1.5);
                    } else {
                        showOcrOverlay = true;
                        ShowToast(L"Click any highlighted word to blur it", 1.5);
                    }
                } else {
                    ShowToast(L"Scanning text for sensitive info...", 2.0);
                    TriggerInCropOcr(true);
                }
                break;
            case FlyoutAction::SetEraserObject:  currentEraserMode = EraserMode::Object;      break;
            case FlyoutAction::SetEraserSplit:   currentEraserMode = EraserMode::StrokeSplit; break;
            case FlyoutAction::ToggleAutoErase:  autoEraseMode = !autoEraseMode; StartAnimTimer(); break;
            case FlyoutAction::PickPresetColor:
                if (showFillColorFlyout) {
                    currentFillColor = kPalette[std::clamp(it.param, 0, kPresetColorCount - 1)].color;
                    currentHasCustomFillColor = true;
                } else {
                    currentColor = kPalette[std::clamp(it.param, 0, kPresetColorCount - 1)].color;
                    PersistCurrentColor();
                }
                SaveCurrentToolStyle();
                ApplyStyleToSelected();
                showColorFlyout = showFillColorFlyout = showCustomSpectrum = false;
                break;
            case FlyoutAction::OpenCustomSpectrum: showCustomSpectrum = !showCustomSpectrum; StartAnimTimer(); break;
            case FlyoutAction::ConfirmClearYes:
                PushUndo(); shapes.clear(); selectedShapeId = 0; selectedIds.clear(); showClearConfirm = false; nextStepNumber = 1;
                ShowToast(L"Cleared all annotations", 0.9); break;
            case FlyoutAction::ConfirmClearNo: showClearConfirm = false; break;
            case FlyoutAction::PickWindowItem:
                if (it.param >= 0 && it.param < static_cast<int>(windowSnaps.size())) {
                    cropRect = windowSnaps[it.param].rect;
                    HWND targetW = windowSnaps[it.param].hwnd;
                    recTargetHwnd = targetW;
                    showWindowPicker = false;
                    BringWindowToFrontAndRecapture(targetW, cropRect);
                    if (prePrimary == PreCapturePrimary::ScreenRecording) {
                        EnterRecordingReady(); return;
                    }
                    hasSelection = true;
                    UpdateToolbarVisibilityTarget();
                    if (prePrimary == PreCapturePrimary::Ocr) ScheduleLazyOcr();
                }
                break;
            case FlyoutAction::ToggleSettingRoundedCorners:
                g_settings.roundedScreenshotCorners = !g_settings.roundedScreenshotCorners; WriteSyncedBool(L"rt_roundedCorners", g_settings.roundedScreenshotCorners); break;
            case FlyoutAction::ToggleSettingIncludeToolbar:
                g_settings.includeToolbarInScreenshot = !g_settings.includeToolbarInScreenshot; WriteSyncedBool(L"rt_includeToolbar", g_settings.includeToolbarInScreenshot); break;
            case FlyoutAction::ToggleSettingPersistSleep:
                g_settings.persistAcrossLockOrSleep = !g_settings.persistAcrossLockOrSleep; WriteSyncedBool(L"rt_persistSleep", g_settings.persistAcrossLockOrSleep); break;
            case FlyoutAction::ToggleSettingResetHoverOut:
                g_settings.resetToolOnHoverOut = !g_settings.resetToolOnHoverOut; WriteSyncedBool(L"rt_resetHoverOut", g_settings.resetToolOnHoverOut); break;
            case FlyoutAction::ToggleSettingPostRecAutoOpen:
                g_settings.postRecordingAutoOpen = !g_settings.postRecordingAutoOpen; WriteSyncedBool(L"rt_postRecAutoOpen", g_settings.postRecordingAutoOpen); break;
            case FlyoutAction::ToggleSettingBeautifyCard:
                g_settings.enableBeautifyCard = !g_settings.enableBeautifyCard; WriteSyncedBool(L"rt_beautifyCard", g_settings.enableBeautifyCard); break;
            case FlyoutAction::ToggleSettingEscClosesAll:
                g_settings.escClosesAll = !g_settings.escClosesAll; WriteSyncedBool(L"rt_escClosesAll", g_settings.escClosesAll); break;
            case FlyoutAction::CycleSettingPreCaptureHints: {
                int next = (static_cast<int>(g_settings.preCaptureHints) + 1) % 3;
                g_settings.preCaptureHints = static_cast<PreCaptureHintsMode>(next);
                WriteSyncedEnum(L"rt_preCaptureHints", next);
                if (g_settings.preCaptureHints == PreCaptureHintsMode::Onboarding) {
                    preHintCapturesDone = 0;
                    Wh_SetIntValue(L"rt_preHintCaptures", 0);
                }
                ResetPreCaptureHintCycle();
                const wchar_t* msg = (next == 0) ? L"Pre-Capture Hints: Always" :
                                     (next == 1) ? L"Pre-Capture Hints: Onboarding (5 captures)" : L"Pre-Capture Hints: Off";
                ShowToast(msg, 1.2);
                StartAnimTimer();
                break;
            }
            case FlyoutAction::ToggleSettingOcrAutoCopy:
                ++layoutEpoch;
                g_settings.ocrAutoCopy = !g_settings.ocrAutoCopy; WriteSyncedBool(L"rt_ocrAutoCopy", g_settings.ocrAutoCopy); break;
            case FlyoutAction::ToggleSettingOcrRemoveBreaks:
                ++layoutEpoch;
                g_settings.ocrRemoveLineBreaks = !g_settings.ocrRemoveLineBreaks; WriteSyncedBool(L"rt_ocrRemoveBreaks", g_settings.ocrRemoveLineBreaks);
                if (showOcrOverlay && !ocrWords.empty() && g_settings.ocrAutoCopy) {
                    NativeWinRtOcr::OcrOptions reOpts{};
                    reOpts.removeLineBreaks = g_settings.ocrRemoveLineBreaks;
                    reOpts.outputMode = g_settings.ocrOutputMode;
                    reOpts.junkFilter = g_settings.ocrJunkFilter;
                    std::vector<OcrWordBox> copyWords = ocrWords;
                    D2D1_RECT_F sr = hasSelection ? cropRect : D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh));
                    std::wstring reformatted = NativeWinRtOcr::FormatOcrOutputWords(copyWords, reOpts, sr.left, sr.top,
                        std::max(1, static_cast<int>(std::round(sr.right - sr.left))),
                        std::max(1, static_cast<int>(std::round(sr.bottom - sr.top))));
                    if (!reformatted.empty()) CopyTextToClipboard(reformatted);
                }
                break;
            case FlyoutAction::CycleSettingOcrOutputMode: {
                ++layoutEpoch;
                int next = (g_settings.ocrOutputMode + 1) % 4;
                g_settings.ocrOutputMode = next;
                WriteSyncedEnum(L"rt_ocrOutputMode", next);
                const wchar_t* names[4] = { L"OCR Mode: Clean", L"OCR Mode: Code", L"OCR Mode: Table", L"OCR Mode: Raw" };
                bool recopied = false;
                if (showOcrOverlay && !ocrWords.empty() && g_settings.ocrAutoCopy) {
                    NativeWinRtOcr::OcrOptions reOpts{};
                    reOpts.removeLineBreaks = g_settings.ocrRemoveLineBreaks;
                    reOpts.outputMode = g_settings.ocrOutputMode;
                    reOpts.junkFilter = g_settings.ocrJunkFilter;
                    std::vector<OcrWordBox> copyWords = ocrWords;
                    D2D1_RECT_F sr = hasSelection ? cropRect : D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh));
                    std::wstring reformatted = NativeWinRtOcr::FormatOcrOutputWords(copyWords, reOpts, sr.left, sr.top,
                        std::max(1, static_cast<int>(std::round(sr.right - sr.left))),
                        std::max(1, static_cast<int>(std::round(sr.bottom - sr.top))));
                    if (!reformatted.empty()) { CopyTextToClipboard(reformatted); recopied = true; }
                }
                if (recopied) {
                    std::wstring msg = std::wstring(names[next]) + L" (copied)";
                    ShowToast(msg.c_str(), 1.1);
                } else {
                    ShowToast(names[next], 0.9);
                }
                break;
            }
            case FlyoutAction::ToggleSettingShowLine:
                g_settings.showLine = !g_settings.showLine; WriteSyncedBool(L"rt_showLine", g_settings.showLine); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowPen:
                g_settings.showPen = !g_settings.showPen; WriteSyncedBool(L"rt_showPen", g_settings.showPen); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowHighlighter:
                g_settings.showHighlighter = !g_settings.showHighlighter; WriteSyncedBool(L"rt_showHighlighter", g_settings.showHighlighter); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowText:
                g_settings.showText = !g_settings.showText; WriteSyncedBool(L"rt_showText", g_settings.showText); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowBlur:
                g_settings.showBlur = !g_settings.showBlur; WriteSyncedBool(L"rt_showBlur", g_settings.showBlur); StartAnimTimer(); break;
            case FlyoutAction::ResetStepCounter:
                nextStepNumber = 1; ShowToast(L"Step counter reset to 1", 0.9); break;
            case FlyoutAction::SelectShapeRect:    SelectTool(ToolType::Rect); return;
            case FlyoutAction::SelectShapeEllipse: SelectTool(ToolType::Ellipse); return;
            case FlyoutAction::SelectShapeDiamond: SelectTool(ToolType::Diamond); return;
            case FlyoutAction::ToggleTextStepMode:
                textStepCalloutMode = !textStepCalloutMode;
                ShowToast(textStepCalloutMode ? L"Step Callout 1,2,3: On (click to stamp & type)" : L"Plain Text Mode", 1.1);
                break;
            case FlyoutAction::ToggleSettingShowEraser:
                g_settings.showEraser = !g_settings.showEraser; WriteSyncedBool(L"rt_showEraser", g_settings.showEraser); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowActionFullScreen:
                g_settings.showActionFullScreen = !g_settings.showActionFullScreen; WriteSyncedBool(L"rt_showActionFullScreen", g_settings.showActionFullScreen); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowActionExtractText:
                g_settings.showActionExtractText = !g_settings.showActionExtractText; WriteSyncedBool(L"rt_showActionExtractText", g_settings.showActionExtractText); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowActionColorPicker:
                g_settings.showActionColorPicker = !g_settings.showActionColorPicker; WriteSyncedBool(L"rt_showActionColorPicker", g_settings.showActionColorPicker); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowActionNativeSnip:
                g_settings.showActionNativeSnip = !g_settings.showActionNativeSnip; WriteSyncedBool(L"rt_showActionNativeSnip", g_settings.showActionNativeSnip); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowActionPin:
                g_settings.showActionPin = !g_settings.showActionPin; WriteSyncedBool(L"rt_showActionPin", g_settings.showActionPin); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowActionSave:
                g_settings.showActionSave = !g_settings.showActionSave; WriteSyncedBool(L"rt_showActionSave", g_settings.showActionSave); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingShowActionCopy:
                g_settings.showActionCopy = !g_settings.showActionCopy; WriteSyncedBool(L"rt_showActionCopy", g_settings.showActionCopy); StartAnimTimer(); break;
            case FlyoutAction::ToggleSettingPreferSnippingPlayer:
                g_settings.preferSnippingToolPlayer = !g_settings.preferSnippingToolPlayer;
                WriteSyncedBool(L"rt_preferSnippingPlayer", g_settings.preferSnippingToolPlayer); break;
            case FlyoutAction::ToggleSettingAutoLiveStandby:
                g_settings.autoLiveStandbyOnRecord = !g_settings.autoLiveStandbyOnRecord;
                WriteSyncedBool(L"rt_autoLiveStandby", g_settings.autoLiveStandbyOnRecord); break;
            case FlyoutAction::ToggleSettingRecMuteMic:
                recMuteMic = !recMuteMic; g_recorder.SetMuteMic(recMuteMic); break;
            case FlyoutAction::ToggleSettingRecMuteSys:
                recMuteSys = !recMuteSys; g_recorder.SetMuteSys(recMuteSys); break;
            case FlyoutAction::OpenCreditGithub:
            case FlyoutAction::OpenCreditDonate: {
                ULONGLONG nowMs = GetTickCount64();
                bool isDbl = (lastCreditClickAct == it.action) && (nowMs - lastCreditClickMs <= GetDoubleClickTime());
                lastCreditClickAct = it.action;
                lastCreditClickMs = nowMs;
                if (IsModifierDown(VK_CONTROL) || isDbl) {
                    const wchar_t* url = (it.action == FlyoutAction::OpenCreditGithub)
                        ? L"https://github.com/k-ashix" : L"https://ko-fi.com/kashix";
                    ShellExecuteW(nullptr, L"open", url, nullptr, nullptr, SW_SHOWNORMAL);
                    lastCreditClickMs = 0;
                    if (mode == OverlayMode::FreezeCapture) {
                        ShowToast(L"Opened in your browser — check after closing capture", 2.4);
                    } else {
                        ShowToast(L"Opened link in your browser", 1.8);
                    }
                } else {
                    ShowToast(L"Ctrl+Click or Double-Click to open link", 1.4);
                }
                break;
            }
            default: break;
        }
        RequestRepaint();
    }

    // Base folder resolution: User Base -> Windows Downloads\Screenshots and Screen Recordings
    static std::wstring ResolveBaseMediaDir() {
        std::wstring base = g_settings.baseSaveFolder;
        if (base.empty()) {
            PWSTR dl = nullptr;
            if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_Downloads, 0, nullptr, &dl)) && dl) {
                base = std::wstring(dl) + L"\\Screenshots and Screen Recordings";
                CoTaskMemFree(dl);
            }
        }
        while (!base.empty() && (base.back() == L'\\' || base.back() == L'/')) base.pop_back();
        if (!base.empty()) SHCreateDirectoryExW(nullptr, base.c_str(), nullptr);
        return base;
    }

    static std::wstring ResolveScreenshotsDir() {
        std::wstring base = ResolveBaseMediaDir();
        if (base.empty()) return L"";
        std::wstring sub = base + L"\\Screenshots";
        CreateDirectoryW(sub.c_str(), nullptr);
        return sub;
    }

    static std::wstring ResolveRecordingsDir() {
        std::wstring base = ResolveBaseMediaDir();
        if (base.empty()) return L"";
        std::wstring sub = base + L"\\Screen Recordings";
        CreateDirectoryW(sub.c_str(), nullptr);
        return sub;
    }

    // Verify clipboard holds a valid CF_DIB matching expected dimensions & byte size (allows legitimate #000000 snips)
    static bool VerifyClipboardHasNonBlankImage(int expectedW, int expectedH) {
        if (expectedW <= 0 || expectedH <= 0) return false;
        if (!OpenClipboardWithRetry()) return false;
        bool valid = false;
        HANDLE hDib = GetClipboardData(CF_DIB);
        if (hDib) {
            SIZE_T allocBytes = GlobalSize(hDib);
            if (allocBytes >= sizeof(BITMAPINFOHEADER)) {
                if (const auto* bih = static_cast<const BITMAPINFOHEADER*>(GlobalLock(hDib))) {
                    if (bih->biSize >= sizeof(BITMAPINFOHEADER) &&
                        bih->biWidth == expectedW &&
                        std::abs(bih->biHeight) == expectedH &&
                        (bih->biBitCount == 32 || bih->biBitCount == 24)) {
                        size_t rowBytes = ((static_cast<size_t>(expectedW) * bih->biBitCount + 31) / 32) * 4;
                        size_t needed = static_cast<size_t>(bih->biSize) + rowBytes * static_cast<size_t>(expectedH);
                        valid = (allocBytes >= needed);
                    }
                    GlobalUnlock(hDib);
                }
            }
        }
        CloseClipboard();
        return valid;
    }

    bool ExportCaptureToPath(const std::wstring& filePath, SaveFormat fmt, bool cardStyle, bool copyClip, bool* outClipVerified = nullptr, HBITMAP* outDib = nullptr, int* outWPtr = nullptr, int* outHPtr = nullptr) {
        if (outClipVerified) *outClipVerified = false;
        if (mode != OverlayMode::FreezeCapture || !frozenBits) return false;
        PruneEmptyTextShapes();

        D2D1_RECT_F srcRect = hasSelection ? cropRect : D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh));
        int cropX = std::clamp(static_cast<int>(std::round(srcRect.left)), 0, vw - 1);
        int cropY = std::clamp(static_cast<int>(std::round(srcRect.top)), 0, vh - 1);
        int cropW = std::clamp(static_cast<int>(std::round(srcRect.right - srcRect.left)), 1, vw - cropX);
        int cropH = std::clamp(static_cast<int>(std::round(srcRect.bottom - srcRect.top)), 1, vh - cropY);
        int pad = 0;
        if (cardStyle && g_settings.cardCopyPadding > 0) {
            int adaptivePad = std::clamp(std::min(cropW, cropH) / 14, g_settings.cardCopyPadding, std::max(g_settings.cardCopyPadding, 44));
            pad = std::min(64, adaptivePad);
        }
        int outW = cropW + pad * 2, outH = cropH + pad * 2;
        size_t outBytes = 0; uint32_t outStride = 0;
        if (!CheckedImageBytes(outW, outH, 4, outBytes, &outStride)) return false;

        IWICImagingFactory* wic = nullptr;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic)))) return false;
        IWICBitmap* wicBmp = nullptr;
        if (FAILED(wic->CreateBitmap(static_cast<UINT>(outW), static_cast<UINT>(outH), GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnLoad, &wicBmp))) {
            wic->Release(); return false;
        }

        ID2D1RenderTarget* offRT = nullptr;
        D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f, 96.0f);

        bool ok = false;
        if (SUCCEEDED(renderer.factory->CreateWicBitmapRenderTarget(wicBmp, props, &offRT))) {
            offRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            offRT->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            ID2D1SolidColorBrush* offBrush = nullptr; ID2D1Bitmap* offFrozen = nullptr;
            D2D1_BITMAP_PROPERTIES bmpProps = D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE));
            if (SUCCEEDED(offRT->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &offBrush)) &&
                SUCCEEDED(offRT->CreateBitmap(D2D1::SizeU(static_cast<UINT32>(vw), static_cast<UINT32>(vh)), frozenBits, static_cast<UINT32>(vw * 4), bmpProps, &offFrozen))) {
                offRT->BeginDraw();
                D2D1_RECT_F destR = D2D1::RectF(static_cast<float>(pad), static_cast<float>(pad), static_cast<float>(pad + cropW), static_cast<float>(pad + cropH));
                D2D1_RECT_F srcR = D2D1::RectF(static_cast<float>(cropX), static_cast<float>(cropY), static_cast<float>(cropX + cropW), static_cast<float>(cropY + cropH));
                // Preserve 100% of corner pixels without PushLayer alpha clipping on tiny non-card crops (<48px)
                bool allowCornerRounding = g_settings.roundedScreenshotCorners && g_settings.screenshotCornerRadius > 0 &&
                                           (cardStyle || std::min(cropW, cropH) >= 48);
                float cardRad = allowCornerRounding
                    ? std::min(static_cast<float>(g_settings.screenshotCornerRadius), std::min(cropW, cropH) * 0.25f)
                    : 0.0f;

                if (cardStyle && pad > 0) {
                    if (g_settings.beautifyBackdrop == BeautifyBackdrop::TransparentShadow && fmt == SaveFormat::Png) {
                        offRT->Clear(D2D1::ColorF(0, 0, 0, 0.0f));
                    } else if (g_settings.beautifyBackdrop == BeautifyBackdrop::SoftGradient) {
                        // Terracotta Dusk -> Obsidian Slate 3-stop studio backdrop
                        offRT->Clear(D2D1::ColorF(0.06f, 0.06f, 0.08f, 1.0f));
                        D2D1_GRADIENT_STOP stops[3] = {
                            { 0.0f, D2D1::ColorF(0.20f, 0.11f, 0.095f, 1.0f) },
                            { 0.52f, D2D1::ColorF(0.09f, 0.085f, 0.11f, 1.0f) },
                            { 1.0f, D2D1::ColorF(0.055f, 0.065f, 0.095f, 1.0f) }
                        };
                        ID2D1GradientStopCollection* gsc = nullptr;
                        ID2D1LinearGradientBrush* lgb = nullptr;
                        if (SUCCEEDED(offRT->CreateGradientStopCollection(stops, 3, &gsc)) && gsc) {
                            if (SUCCEEDED(offRT->CreateLinearGradientBrush(
                                    D2D1::LinearGradientBrushProperties(D2D1::Point2F(0, 0), D2D1::Point2F(static_cast<float>(outW), static_cast<float>(outH))),
                                    gsc, &lgb)) && lgb) {
                                offRT->FillRectangle(D2D1::RectF(0, 0, static_cast<float>(outW), static_cast<float>(outH)), lgb);
                                lgb->Release();
                            }
                            gsc->Release();
                        }
                    } else {
                        // OLED Dark studio canvas with subtle warm-terracotta key light sheen
                        offRT->Clear(D2D1::ColorF(0.035f, 0.035f, 0.042f, 1.0f));
                        D2D1_GRADIENT_STOP stops[3] = {
                            { 0.0f, D2D1::ColorF(0.105f, 0.065f, 0.055f, 0.55f) },
                            { 0.45f, D2D1::ColorF(0.045f, 0.045f, 0.052f, 0.25f) },
                            { 1.0f, D2D1::ColorF(0.015f, 0.015f, 0.02f, 0.0f) }
                        };
                        ID2D1GradientStopCollection* gsc = nullptr;
                        ID2D1RadialGradientBrush* rgb = nullptr;
                        if (SUCCEEDED(offRT->CreateGradientStopCollection(stops, 3, &gsc)) && gsc) {
                            D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES rp = D2D1::RadialGradientBrushProperties(
                                D2D1::Point2F(outW * 0.22f, outH * 0.14f), D2D1::Point2F(0, 0),
                                std::max(static_cast<float>(outW), static_cast<float>(outH)) * 0.85f,
                                std::max(static_cast<float>(outW), static_cast<float>(outH)) * 0.85f);
                            if (SUCCEEDED(offRT->CreateRadialGradientBrush(rp, gsc, &rgb)) && rgb) {
                                offRT->FillRectangle(D2D1::RectF(0, 0, static_cast<float>(outW), static_cast<float>(outH)), rgb);
                                rgb->Release();
                            }
                            gsc->Release();
                        }
                    }

                    // 3-stage Fluent Depth drop shadow (ambient + mid + crisp contact), shape-aware
                    auto drawShadowLayer = [&](float spread, float yOff, float alpha) {
                        offBrush->SetColor(D2D1::ColorF(0, 0, 0, alpha));
                        if (hasCircleCrop) {
                            D2D1_ELLIPSE se = D2D1::Ellipse(
                                D2D1::Point2F((destR.left + destR.right) * 0.5f, (destR.top + destR.bottom) * 0.5f + yOff),
                                (destR.right - destR.left) * 0.5f + spread,
                                (destR.bottom - destR.top) * 0.5f + spread);
                            offRT->FillEllipse(se, offBrush);
                        } else if (hasFreeformCrop && freeformPoly.size() >= 3) {
                            ID2D1PathGeometry* spg = nullptr;
                            if (SUCCEEDED(renderer.factory->CreatePathGeometry(&spg)) && spg) {
                                ID2D1GeometrySink* sk = nullptr;
                                if (SUCCEEDED(spg->Open(&sk))) {
                                    sk->BeginFigure(D2D1::Point2F(freeformPoly[0].x - cropX + pad, freeformPoly[0].y - cropY + pad + yOff), D2D1_FIGURE_BEGIN_FILLED);
                                    for (size_t i = 1; i < freeformPoly.size(); ++i)
                                        sk->AddLine(D2D1::Point2F(freeformPoly[i].x - cropX + pad, freeformPoly[i].y - cropY + pad + yOff));
                                    sk->EndFigure(D2D1_FIGURE_END_CLOSED); sk->Close(); sk->Release();
                                }
                                offRT->FillGeometry(spg, offBrush);
                                spg->Release();
                            }
                        } else {
                            float sr = std::max(6.0f, cardRad) + spread * 0.6f;
                            D2D1_RECT_F sRect = D2D1::RectF(destR.left - spread, destR.top + yOff - spread * 0.35f, destR.right + spread, destR.bottom + yOff + spread);
                            offRT->FillRoundedRectangle(D2D1::RoundedRect(sRect, sr, sr), offBrush);
                        }
                    };
                    drawShadowLayer(6.0f, 10.0f, 0.14f);
                    drawShadowLayer(2.5f, 5.5f, 0.24f);
                    drawShadowLayer(0.5f, 2.0f, 0.42f);
                } else offRT->Clear(D2D1::ColorF(0, 0, 0, fmt == SaveFormat::Jpg ? 1.0f : 0.0f));

                ID2D1Geometry* clipGeom = nullptr; ID2D1Layer* clipLayer = nullptr; bool useClip = false;
                if (hasCircleCrop) {
                    ID2D1EllipseGeometry* eg = nullptr;
                    D2D1_ELLIPSE ell = D2D1::Ellipse(D2D1::Point2F((destR.left + destR.right) * 0.5f, (destR.top + destR.bottom) * 0.5f),
                                                     (destR.right - destR.left) * 0.5f, (destR.bottom - destR.top) * 0.5f);
                    if (SUCCEEDED(renderer.factory->CreateEllipseGeometry(ell, &eg))) clipGeom = eg;
                } else if (hasFreeformCrop && freeformPoly.size() >= 3) {
                    ID2D1PathGeometry* pg = nullptr;
                    if (SUCCEEDED(renderer.factory->CreatePathGeometry(&pg))) {
                        ID2D1GeometrySink* sk = nullptr;
                        if (SUCCEEDED(pg->Open(&sk))) {
                            sk->BeginFigure(D2D1::Point2F(freeformPoly[0].x - cropX + pad, freeformPoly[0].y - cropY + pad), D2D1_FIGURE_BEGIN_FILLED);
                            for (size_t i = 1; i < freeformPoly.size(); ++i) sk->AddLine(D2D1::Point2F(freeformPoly[i].x - cropX + pad, freeformPoly[i].y - cropY + pad));
                            sk->EndFigure(D2D1_FIGURE_END_CLOSED); sk->Close(); sk->Release();
                        }
                        clipGeom = pg;
                    }
                } else if (cardRad > 0.0f) {
                    ID2D1RoundedRectangleGeometry* rg = nullptr;
                    if (SUCCEEDED(renderer.factory->CreateRoundedRectangleGeometry(D2D1::RoundedRect(destR, cardRad, cardRad), &rg))) clipGeom = rg;
                }
                if (clipGeom && SUCCEEDED(offRT->CreateLayer(&clipLayer))) {
                    offRT->PushLayer(D2D1::LayerParameters(destR, clipGeom), clipLayer);
                    useClip = true;
                }

                // B2: Exact 1:1 pixel copy with NEAREST_NEIGHBOR prevents bilinear softening of 1px ClearType text
                offRT->DrawBitmap(offFrozen, destR, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR, srcR);
                offRT->SetTransform(D2D1::Matrix3x2F::Translation(static_cast<float>(pad - cropX), static_cast<float>(pad - cropY)));
                for (const auto& s : shapes) renderer.DrawShape(offRT, offBrush, s, 1.0f, false, frozenBits, vw, vh, &srcRect);
                if (g_settings.includeToolbarInScreenshot) RenderToolbar(offRT, offBrush, 1.0f);
                offRT->SetTransform(D2D1::Matrix3x2F::Identity());

                if (useClip) offRT->PopLayer();
                // Crisp 1px Fluent Depth glass rim + subtle warm top-edge specular hairline around Beautify Card
                if (cardStyle && pad > 0 && !hasFreeformCrop) {
                    if (hasCircleCrop) {
                        D2D1_ELLIPSE rim = D2D1::Ellipse(D2D1::Point2F((destR.left + destR.right) * 0.5f, (destR.top + destR.bottom) * 0.5f),
                                                         (destR.right - destR.left) * 0.5f - 0.5f, (destR.bottom - destR.top) * 0.5f - 0.5f);
                        offBrush->SetColor(D2D1::ColorF(1.0f, 0.96f, 0.93f, 0.18f));
                        offRT->DrawEllipse(rim, offBrush, 1.0f);
                    } else {
                        D2D1_RECT_F rimR = D2D1::RectF(destR.left + 0.5f, destR.top + 0.5f, destR.right - 0.5f, destR.bottom - 0.5f);
                        offBrush->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.14f));
                        offRT->DrawRoundedRectangle(D2D1::RoundedRect(rimR, cardRad, cardRad), offBrush, 1.0f);
                        if (destR.right - destR.left > cardRad * 2.0f + 8.0f) {
                            offBrush->SetColor(D2D1::ColorF(1.0f, 0.94f, 0.89f, 0.24f));
                            offRT->DrawLine(D2D1::Point2F(destR.left + cardRad + 2.0f, destR.top + 0.5f),
                                            D2D1::Point2F(destR.right - cardRad - 2.0f, destR.top + 0.5f), offBrush, 1.0f);
                        }
                    }
                }
                SafeRelease(&clipLayer); SafeRelease(&clipGeom);
                ok = SUCCEEDED(offRT->EndDraw());
            }
            renderer.ClearDeviceCaches();
            SafeRelease(&offFrozen); SafeRelease(&offBrush); offRT->Release();
        }

        // B2: Query true physical Windows monitor DPI at crop center (e.g. 96/120/144/168/192 DPI)
        double exportDpi = std::round(static_cast<double>(GetMonitorDpiScaleAt((srcRect.left + srcRect.right) * 0.5f, (srcRect.top + srcRect.bottom) * 0.5f)) * 96.0);
        if (exportDpi < 96.0 || exportDpi > 480.0) exportDpi = 96.0;
        wicBmp->SetResolution(exportDpi, exportDpi);

        if (ok && copyClip) {
            bool verified = false;
            bool copied = CopyWicBitmapToClipboard(wicBmp, outW, outH, exportDpi, &verified);
            if (outClipVerified) *outClipVerified = (copied && verified);
        }
        if (ok && !filePath.empty()) {
            IWICStream* stream = nullptr; IWICBitmapEncoder* enc = nullptr; IWICBitmapFrameEncode* fr = nullptr;
            IPropertyBag2* propBag = nullptr;
            const GUID& container = (fmt == SaveFormat::Jpg) ? GUID_ContainerFormatJpeg : GUID_ContainerFormatPng;
            if (SUCCEEDED(wic->CreateStream(&stream)) && SUCCEEDED(stream->InitializeFromFilename(filePath.c_str(), GENERIC_WRITE)) &&
                SUCCEEDED(wic->CreateEncoder(container, nullptr, &enc)) && SUCCEEDED(enc->Initialize(stream, WICBitmapEncoderNoCache)) &&
                SUCCEEDED(enc->CreateNewFrame(&fr, &propBag))) {
                if (fmt == SaveFormat::Jpg && propBag) {
                    // B2: Max JPEG quality (1.0) + 4:4:4 chroma subsampling (zero chroma smear on 2K ClearType text & red strokes)
                    PROPBAG2 opts[2]{};
                    opts[0].pstrName = const_cast<LPOLESTR>(L"ImageQuality");
                    opts[1].pstrName = const_cast<LPOLESTR>(L"JpegYCrCbSubsampling");
                    VARIANT vals[2]{};
                    vals[0].vt = VT_R4; vals[0].fltVal = 1.0f;
                    vals[1].vt = VT_UI1; vals[1].bVal = 3; // WICJpegYCrCbSubsampling444
                    propBag->Write(2, opts, vals);
                } else if (fmt == SaveFormat::Png && propBag) {
                    // Lossless PNG with adaptive row filtering (WICPngFilterAdaptive = 6) & non-interlaced fast decode
                    PROPBAG2 opts[2]{};
                    opts[0].pstrName = const_cast<LPOLESTR>(L"FilterOption");
                    opts[1].pstrName = const_cast<LPOLESTR>(L"InterlaceOption");
                    VARIANT vals[2]{};
                    vals[0].vt = VT_UI1; vals[0].bVal = 6; // WICPngFilterAdaptive
                    vals[1].vt = VT_BOOL; vals[1].boolVal = VARIANT_FALSE;
                    propBag->Write(2, opts, vals);
                }
                if (SUCCEEDED(fr->Initialize(propBag)) &&
                    SUCCEEDED(fr->SetResolution(exportDpi, exportDpi)) &&
                    SUCCEEDED(fr->WriteSource(wicBmp, nullptr)) &&
                    SUCCEEDED(fr->Commit()) && SUCCEEDED(enc->Commit())) {
                    ok = true;
                } else ok = false;
            } else ok = false;
            SafeRelease(&propBag); SafeRelease(&fr); SafeRelease(&enc); SafeRelease(&stream);
        }
        if (ok && outDib) {
            BITMAPINFO bmi{};
            bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
            bmi.bmiHeader.biWidth = outW;
            bmi.bmiHeader.biHeight = -outH; // top-down DIB matches WIC CopyPixels
            bmi.bmiHeader.biPlanes = 1;
            bmi.bmiHeader.biBitCount = 32;
            bmi.bmiHeader.biCompression = BI_RGB;
            void* dibBits = nullptr;
            HDC sdc = GetDC(nullptr);
            HBITMAP hDib = CreateDIBSection(sdc, &bmi, DIB_RGB_COLORS, &dibBits, nullptr, 0);
            if (sdc) ReleaseDC(nullptr, sdc);
            if (hDib && dibBits) {
                WICRect rc{ 0, 0, outW, outH };
                if (SUCCEEDED(wicBmp->CopyPixels(&rc, outStride, static_cast<UINT>(outBytes), static_cast<BYTE*>(dibBits)))) {
                    *outDib = hDib;
                    if (outWPtr) *outWPtr = outW;
                    if (outHPtr) *outHPtr = outH;
                } else {
                    DeleteObject(hDib);
                    ok = false;
                }
            } else {
                ok = false;
            }
        }
        wicBmp->Release(); wic->Release();
        return ok;
    }

    // ------------------------------------------------------------------------
    // Pin to Screen (Floating Always-On-Top Reference Screenshot)
    // ------------------------------------------------------------------------
    struct PinnedSnapData {
        HBITMAP dib = nullptr;
        int origW = 1, origH = 1;
        float scale = 1.0f;
        float dpiScale = 1.0f;
        BYTE alpha = 255;
        bool hovered = false;
        bool hasFocus = false;
        bool posLocked = false; // Locks drag/zoom without ever passing clicks through!
        bool dragging = false;
        int hoveredBtn = -1; // 0=Copy, 1=Save, 2=Lock Position, 3=Reset 100%, 4=Close
        int focusedBtn = -1;
        RECT barRect{};
        RECT btns[5]{};
        std::wstring statusText;
        POINT dragStartScreen{};
        POINT winStartOrigin{};
        HFONT hfIcon = nullptr;
        HFONT hfTip = nullptr;
        HFONT hfSt = nullptr;
        float cachedFontDpi = 0.0f;
        HDC backDC = nullptr;
        HBITMAP backBmp = nullptr;
        HGDIOBJ oldBackBmp = nullptr;
        int backW = 0, backH = 0;

        HDC EnsureBackbuffer(HDC refDc, int w, int h) {
            if (backDC && backBmp && backW == w && backH == h) return backDC;
            ReleaseBackbuffer();
            backDC = CreateCompatibleDC(refDc);
            if (!backDC) return nullptr;
            backBmp = CreateCompatibleBitmap(refDc, w, h);
            if (!backBmp) { DeleteDC(backDC); backDC = nullptr; return nullptr; }
            oldBackBmp = SelectObject(backDC, backBmp);
            backW = w; backH = h;
            return backDC;
        }
        void ReleaseBackbuffer() {
            if (backDC && oldBackBmp) { SelectObject(backDC, oldBackBmp); oldBackBmp = nullptr; }
            if (backBmp) { DeleteObject(backBmp); backBmp = nullptr; }
            if (backDC)  { DeleteDC(backDC); backDC = nullptr; }
            backW = backH = 0;
        }
        static constexpr UINT_PTR kTimerStatus = 201;

        void EnsureCachedFonts() {
            if (std::fabs(cachedFontDpi - dpiScale) > 0.01f || !hfIcon || !hfTip || !hfSt) {
                ReleaseCachedFonts();
                hfIcon = CreateFontW(-static_cast<int>(13 * dpiScale), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe Fluent Icons");
                hfTip  = CreateFontW(-static_cast<int>(11 * dpiScale), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
                hfSt   = CreateFontW(-static_cast<int>(11.5f * dpiScale), 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
                cachedFontDpi = dpiScale;
            }
        }
        void ReleaseCachedFonts() {
            if (hfIcon) { DeleteObject(hfIcon); hfIcon = nullptr; }
            if (hfTip)  { DeleteObject(hfTip);  hfTip = nullptr; }
            if (hfSt)   { DeleteObject(hfSt);   hfSt = nullptr; }
        }

        int FramePx() const { return std::max<int>(4, static_cast<int>(std::round(4.0f * dpiScale))); }
    };

    inline static std::vector<HWND> s_pinnedWindows;

    static void DestroyAllPinnedWindows() {
        auto copy = s_pinnedWindows;
        for (HWND h : copy) {
            if (h && IsWindow(h)) DestroyWindow(h);
        }
        s_pinnedWindows.clear();
    }

    static bool CopyPinnedDibToClipboard(HBITMAP dib, int w, int h, double exportDpi = 96.0) {
        size_t pinBytes = 0; uint32_t pinStride = 0;
        if (!dib || !CheckedImageBytes(w, h, 4, pinBytes, &pinStride)) return false;
        DIBSECTION ds{};
        if (!GetObjectW(dib, sizeof(ds), &ds) || !ds.dsBm.bmBits) return false;
        IWICImagingFactory* wic = nullptr;
        if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))) && wic) {
            IWICBitmap* bmp = nullptr;
            bool ok = false;
            if (SUCCEEDED(wic->CreateBitmapFromMemory(static_cast<UINT>(w), static_cast<UINT>(h), GUID_WICPixelFormat32bppPBGRA,
                    pinStride, static_cast<UINT>(pinBytes), static_cast<BYTE*>(ds.dsBm.bmBits), &bmp)) && bmp) {
                bmp->SetResolution(exportDpi, exportDpi);
                ok = CopyWicBitmapToClipboard(bmp, w, h, exportDpi);
                bmp->Release();
            }
            wic->Release();
            if (ok) return true;
        }
        return false;
    }

    static bool SavePinnedDibToFile(HBITMAP dib, int w, int h) {
        size_t pinBytes = 0; uint32_t pinStride = 0;
        if (!dib || !CheckedImageBytes(w, h, 4, pinBytes, &pinStride)) return false;
        DIBSECTION ds{};
        if (!GetObjectW(dib, sizeof(ds), &ds) || !ds.dsBm.bmBits) return false;
        std::wstring dir = ResolveScreenshotsDir();
        if (dir.empty()) return false;
        std::wstring path = dir + L"\\Pinned_" + FormatTimestampForFilename() + L".png";
        IWICImagingFactory* wic = nullptr;
        if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))) || !wic) return false;
        IWICBitmap* bmp = nullptr;
        bool ok = false;
        if (SUCCEEDED(wic->CreateBitmapFromMemory(static_cast<UINT>(w), static_cast<UINT>(h), GUID_WICPixelFormat32bppPBGRA,
                pinStride, static_cast<UINT>(pinBytes), static_cast<BYTE*>(ds.dsBm.bmBits), &bmp)) && bmp) {
            IWICStream* stream = nullptr; IWICBitmapEncoder* enc = nullptr; IWICBitmapFrameEncode* fr = nullptr;
            if (SUCCEEDED(wic->CreateStream(&stream)) && SUCCEEDED(stream->InitializeFromFilename(path.c_str(), GENERIC_WRITE)) &&
                SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc)) && SUCCEEDED(enc->Initialize(stream, WICBitmapEncoderNoCache)) &&
                SUCCEEDED(enc->CreateNewFrame(&fr, nullptr)) && SUCCEEDED(fr->Initialize(nullptr)) &&
                SUCCEEDED(fr->WriteSource(bmp, nullptr)) && SUCCEEDED(fr->Commit()) && SUCCEEDED(enc->Commit())) {
                ok = true;
            }
            SafeRelease(&fr); SafeRelease(&enc); SafeRelease(&stream);
            bmp->Release();
        }
        wic->Release();
        return ok;
    }

    static void ExecutePinnedAction(HWND h, PinnedSnapData* d, int actionIdx) {
        if (!d) return;
        if (actionIdx == 0) {
            if (CopyPinnedDibToClipboard(d->dib, d->origW, d->origH, std::round(static_cast<double>(d->dpiScale) * 96.0))) {
                d->statusText = L"Copied";
                SetTimer(h, PinnedSnapData::kTimerStatus, 1300, nullptr);
                InvalidateRect(h, nullptr, FALSE);
            }
        } else if (actionIdx == 1) {
            if (SavePinnedDibToFile(d->dib, d->origW, d->origH)) {
                d->statusText = L"Saved PNG";
                SetTimer(h, PinnedSnapData::kTimerStatus, 1500, nullptr);
                InvalidateRect(h, nullptr, FALSE);
            }
        } else if (actionIdx == 2) {
            d->posLocked = !d->posLocked;
            d->statusText = d->posLocked ? L"Position Locked" : L"Position Unlocked";
            SetTimer(h, PinnedSnapData::kTimerStatus, 1400, nullptr);
            InvalidateRect(h, nullptr, FALSE);
        } else if (actionIdx == 3) {
            d->scale = 1.0f;
            d->alpha = 255;
            SetLayeredWindowAttributes(h, 0, 255, LWA_ALPHA);
            int fp = d->FramePx();
            int nw = d->origW + fp * 2, nh = d->origH + fp * 2;
            RECT wr{}; GetWindowRect(h, &wr);
            int cx = (wr.left + wr.right) / 2, cy = (wr.top + wr.bottom) / 2;
            SetWindowPos(h, nullptr, cx - nw / 2, cy - nh / 2, nw, nh, SWP_NOZORDER | SWP_NOACTIVATE);
            d->statusText = L"100%";
            SetTimer(h, PinnedSnapData::kTimerStatus, 1000, nullptr);
            InvalidateRect(h, nullptr, FALSE);
        } else if (actionIdx == 4) {
            DestroyWindow(h);
        }
    }

    static LRESULT CALLBACK PinnedSnapWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
        auto* d = reinterpret_cast<PinnedSnapData*>(GetWindowLongPtrW(h, GWLP_USERDATA));
        switch (msg) {
            case WM_CREATE: {
                auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
                auto* created = reinterpret_cast<PinnedSnapData*>(cs->lpCreateParams);
                SetWindowLongPtrW(h, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(created));
                if (created) created->dpiScale = std::max(1.0f, static_cast<float>(GetDpiForWindow(h)) / 96.0f);
                DWM_WINDOW_CORNER_PREFERENCE pref = DWMWCP_ROUND;
                DwmSetWindowAttribute(h, DWMWA_WINDOW_CORNER_PREFERENCE, &pref, sizeof(pref));
                SetLayeredWindowAttributes(h, 0, created ? created->alpha : 255, LWA_ALPHA);
                return 0;
            }
            case WM_DPICHANGED:
                if (d) d->dpiScale = std::max(1.0f, static_cast<float>(HIWORD(wp)) / 96.0f);
                if (const RECT* suggested = reinterpret_cast<const RECT*>(lp)) {
                    SetWindowPos(h, nullptr, suggested->left, suggested->top,
                        suggested->right - suggested->left, suggested->bottom - suggested->top,
                        SWP_NOZORDER | SWP_NOACTIVATE);
                }
                InvalidateRect(h, nullptr, FALSE);
                return 0;
            case WM_TIMER:
                if (d && wp == PinnedSnapData::kTimerStatus) {
                    KillTimer(h, PinnedSnapData::kTimerStatus);
                    d->statusText.clear();
                    InvalidateRect(h, nullptr, FALSE);
                }
                return 0;
            case WM_SETFOCUS:
                if (d) { d->hasFocus = true; if (d->focusedBtn < 0) d->focusedBtn = 0; InvalidateRect(h, nullptr, FALSE); }
                return 0;
            case WM_KILLFOCUS:
                if (d) { d->hasFocus = false; d->focusedBtn = -1; InvalidateRect(h, nullptr, FALSE); }
                return 0;
            case WM_ERASEBKGND:
                return 1;
            case WM_PAINT: {
                PAINTSTRUCT ps{}; HDC hdc = BeginPaint(h, &ps);
                RECT rc{}; GetClientRect(h, &rc);
                int cw = std::max<int>(1, rc.right), ch = std::max<int>(1, rc.bottom);
                HDC dc = d ? d->EnsureBackbuffer(hdc, cw, ch) : nullptr;
                if (!dc) { EndPaint(h, &ps); return 0; }

                int fp = d ? d->FramePx() : 4;
                // Thick 4px outer frame holding the pinned image (never covers or alters the actual image pixels!)
                COLORREF frameCol = (d && (d->hovered || d->hasFocus))
                    ? (d->posLocked ? RGB(214, 162, 74) : RGB(212, 118, 88))
                    : RGB(48, 50, 58);
                SetDCBrushColor(dc, frameCol);
                FillRect(dc, &rc, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));

                int imgW = std::max<int>(1, cw - fp * 2);
                int imgH = std::max<int>(1, ch - fp * 2);
                if (d && d->dib) {
                    int innerRad = std::max<int>(6, static_cast<int>(std::round(8.0f * d->dpiScale)));
                    HRGN innerRgn = CreateRoundRectRgn(fp, fp, fp + imgW + 1, fp + imgH + 1, innerRad * 2, innerRad * 2);
                    if (innerRgn) SelectClipRgn(dc, innerRgn);
                    HDC memDC = CreateCompatibleDC(dc);
                    HGDIOBJ old = SelectObject(memDC, d->dib);
                    if (imgW == d->origW && imgH == d->origH) {
                        BitBlt(dc, fp, fp, imgW, imgH, memDC, 0, 0, SRCCOPY);
                    } else {
                        SetStretchBltMode(dc, HALFTONE);
                        SetBrushOrgEx(dc, 0, 0, nullptr);
                        StretchBlt(dc, fp, fp, imgW, imgH, memDC, 0, 0, d->origW, d->origH, SRCCOPY);
                    }
                    SelectObject(memDC, old);
                    DeleteDC(memDC);
                    if (innerRgn) { SelectClipRgn(dc, nullptr); DeleteObject(innerRgn); }
                }
                if (d && (d->hovered || d->hasFocus || !d->statusText.empty())) {
                    float sc = d->dpiScale;
                    auto fillPill = [&](const RECT& r, COLORREF col, int rad) {
                        SetDCBrushColor(dc, col);
                        SetDCPenColor(dc, col);
                        HGDIOBJ ob = SelectObject(dc, GetStockObject(DC_BRUSH)), op = SelectObject(dc, GetStockObject(DC_PEN));
                        RoundRect(dc, r.left, r.top, r.right, r.bottom, rad, rad);
                        SelectObject(dc, op); SelectObject(dc, ob);
                    };
                    SetBkMode(dc, TRANSPARENT);
                    // 5-Icon OLED Black Power Control Strip (Copy, Save, Lock Position, Reset 100%, Close)
                    if ((d->hovered || d->hasFocus) && cw >= static_cast<int>(144 * sc) && ch >= static_cast<int>(64 * sc)) {
                        int btnSz = static_cast<int>(26 * sc), gap = static_cast<int>(4 * sc), pad = static_cast<int>(5 * sc);
                        int barW = 5 * btnSz + 4 * gap + pad * 2;
                        int barH = btnSz + pad * 2;
                        int bx0 = std::max(fp + 4, (cw - barW) / 2);
                        int by0 = fp + static_cast<int>(8 * sc);
                        d->barRect = { bx0, by0, bx0 + barW, by0 + barH };
                        fillPill(d->barRect, RGB(0, 0, 0), static_cast<int>(10 * sc));

                        d->EnsureCachedFonts();
                        HGDIOBJ oldF = SelectObject(dc, d->hfIcon);
                        const wchar_t* glyphs[5] = { L"\xE8C8", L"\xE74E", d->posLocked ? L"\xE72E" : L"\xE785", L"\xE72C", L"\xE711" };
                        int cx = bx0 + pad;
                        for (int i = 0; i < 5; ++i) {
                            d->btns[i] = { cx, by0 + pad, cx + btnSz, by0 + pad + btnSz };
                            cx += btnSz + gap;
                            bool active = (i == d->hoveredBtn) || (d->hasFocus && i == d->focusedBtn) || (i == 2 && d->posLocked);
                            if (active) {
                                fillPill(d->btns[i], (i == 4) ? RGB(175, 48, 52) : ((i == 2 && d->posLocked) ? RGB(176, 128, 52) : RGB(196, 108, 82)), static_cast<int>(6 * sc));
                            }
                            SetTextColor(dc, (i == 4 && !active) ? RGB(232, 108, 112) : RGB(246, 244, 242));
                            DrawTextW(dc, glyphs[i], -1, &d->btns[i], DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                        }
                        SelectObject(dc, oldF);

                        int tipIdx = (d->hoveredBtn >= 0) ? d->hoveredBtn : (d->hasFocus ? d->focusedBtn : -1);
                        if (tipIdx >= 0 && tipIdx < 5 && d->statusText.empty()) {
                            const wchar_t* tips[5] = {
                                L"Copy (Ctrl+C)",
                                L"Save PNG (Ctrl+S)",
                                d->posLocked ? L"Unlock Position (L)" : L"Lock Position (L)",
                                L"Reset 100% (0)",
                                L"Close (Esc | Shift+Esc All)"
                            };
                            HGDIOBJ of2 = SelectObject(dc, d->hfTip);
                            int tw = std::min(cw - fp * 2 - 8, std::max(static_cast<int>(90 * sc), static_cast<int>((wcslen(tips[tipIdx]) * 6.4f + 18) * sc)));
                            int th = static_cast<int>(20 * sc);
                            RECT tr{ (cw - tw) / 2, d->barRect.bottom + static_cast<int>(4 * sc), (cw + tw) / 2, d->barRect.bottom + static_cast<int>(4 * sc) + th };
                            fillPill(tr, RGB(0, 0, 0), static_cast<int>(6 * sc));
                            SetTextColor(dc, RGB(246, 244, 242));
                            DrawTextW(dc, tips[tipIdx], -1, &tr, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                            SelectObject(dc, of2);
                        }
                    } else {
                        d->barRect = { 0, 0, 0, 0 };
                    }
                    if (!d->statusText.empty()) {
                        d->EnsureCachedFonts();
                        HGDIOBJ of3 = SelectObject(dc, d->hfSt);
                        int tw = std::min(cw - fp * 2 - 8, std::max(static_cast<int>(84 * sc), static_cast<int>((d->statusText.size() * 6.8f + 22) * sc)));
                        int th = static_cast<int>(22 * sc);
                        RECT sr{ (cw - tw) / 2, ch - fp - th - static_cast<int>(8 * sc), (cw + tw) / 2, ch - fp - static_cast<int>(8 * sc) };
                        fillPill(sr, RGB(0, 0, 0), static_cast<int>(8 * sc));
                        SetTextColor(dc, RGB(236, 152, 114));
                        DrawTextW(dc, d->statusText.c_str(), -1, &sr, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
                        SelectObject(dc, of3);
                    }
                }
                BitBlt(hdc, 0, 0, cw, ch, dc, 0, 0, SRCCOPY);
                EndPaint(h, &ps);
                return 0;
            }
            case WM_LBUTTONDOWN:
                if (d) {
                    SetForegroundWindow(h);
                    SetFocus(h);
                    POINT pt{ GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
                    for (int i = 0; i < 5; ++i) {
                        if (PtInRect(&d->btns[i], pt)) {
                            ExecutePinnedAction(h, d, i);
                            return 0;
                        }
                    }
                    if (d->posLocked) return 0;
                    d->dragging = true;
                    GetCursorPos(&d->dragStartScreen);
                    RECT wr{}; GetWindowRect(h, &wr);
                    d->winStartOrigin = { wr.left, wr.top };
                    SetCapture(h);
                }
                return 0;
            case WM_MOUSEMOVE:
                if (d) {
                    if (d->dragging) {
                        POINT cur{}; GetCursorPos(&cur);
                        int dx = cur.x - d->dragStartScreen.x, dy = cur.y - d->dragStartScreen.y;
                        SetWindowPos(h, nullptr, d->winStartOrigin.x + dx, d->winStartOrigin.y + dy, 0, 0,
                            SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
                        return 0;
                    }
                    bool needPaint = false;
                    if (!d->hovered) {
                        d->hovered = true;
                        TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, h, 0 }; TrackMouseEvent(&tme);
                        needPaint = true;
                    }
                    POINT pt{ GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
                    int hov = -1;
                    for (int i = 0; i < 5; ++i) if (PtInRect(&d->btns[i], pt)) { hov = i; break; }
                    if (hov != d->hoveredBtn) { d->hoveredBtn = hov; needPaint = true; }
                    if (needPaint) InvalidateRect(h, nullptr, FALSE);
                    SetCursor(LoadCursorW(nullptr, hov >= 0 ? IDC_HAND : (d->posLocked ? IDC_ARROW : IDC_SIZEALL)));
                }
                return 0;
            case WM_MOUSELEAVE:
                if (d && (d->hovered || d->hoveredBtn != -1)) { d->hovered = false; d->hoveredBtn = -1; InvalidateRect(h, nullptr, FALSE); }
                return 0;
            case WM_LBUTTONUP:
                if (d && d->dragging) {
                    d->dragging = false;
                    if (GetCapture() == h) ReleaseCapture();
                }
                return 0;
            case WM_CAPTURECHANGED:
                if (d) d->dragging = false;
                return 0;
            case WM_LBUTTONDBLCLK:
                if (d) {
                    POINT pt{ GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
                    if (PtInRect(&d->barRect, pt)) return 0;
                }
                DestroyWindow(h);
                return 0;
            case WM_MBUTTONDOWN:
                DestroyWindow(h);
                return 0;
            case WM_RBUTTONUP:
                SetForegroundWindow(h);
                SetFocus(h);
                return 0;
            case WM_MOUSEWHEEL:
                if (d) {
                    short delta = GET_WHEEL_DELTA_WPARAM(wp);
                    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
                    if (ctrl) {
                        int nextA = std::clamp<int>(static_cast<int>(d->alpha) + (delta > 0 ? 20 : -20), 51, 255);
                        d->alpha = static_cast<BYTE>(nextA);
                        SetLayeredWindowAttributes(h, 0, d->alpha, LWA_ALPHA);
                    } else if (!d->posLocked) {
                        float step = (delta > 0) ? 1.08f : (1.0f / 1.08f);
                        float maxSafeScale = std::min(3.00f, 4096.0f / static_cast<float>(std::max({ 1, d->origW, d->origH })));
                        d->scale = std::clamp(d->scale * step, 0.30f, std::max(0.30f, maxSafeScale));
                        int fp = d->FramePx();
                        int nw = std::max(48, static_cast<int>(std::round(d->origW * d->scale))) + fp * 2;
                        int nh = std::max(48, static_cast<int>(std::round(d->origH * d->scale))) + fp * 2;
                        RECT wr{}; GetWindowRect(h, &wr);
                        int cx = (wr.left + wr.right) / 2, cy = (wr.top + wr.bottom) / 2;
                        SetWindowPos(h, nullptr, cx - nw / 2, cy - nh / 2, nw, nh, SWP_NOZORDER | SWP_NOACTIVATE);
                        InvalidateRect(h, nullptr, FALSE);
                    }
                }
                return 0;
            case WM_KEYDOWN:
                if (d) {
                    bool ctrl = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
                    bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
                    if (wp == VK_ESCAPE) {
                        if (shift) DestroyAllPinnedWindows();
                        else DestroyWindow(h);
                    } else if (ctrl && wp == 'C') ExecutePinnedAction(h, d, 0);
                    else if (ctrl && wp == 'S') ExecutePinnedAction(h, d, 1);
                    else if (!ctrl && wp == 'L') ExecutePinnedAction(h, d, 2);
                    else if (!ctrl && wp == '0') ExecutePinnedAction(h, d, 3);
                    else if (wp == VK_TAB || wp == VK_RIGHT || wp == VK_LEFT) {
                        int dir = (wp == VK_LEFT || (wp == VK_TAB && shift)) ? -1 : 1;
                        d->focusedBtn = (d->focusedBtn < 0) ? 0 : ((d->focusedBtn + dir + 5) % 5);
                        d->hasFocus = true;
                        InvalidateRect(h, nullptr, FALSE);
                    } else if ((wp == VK_RETURN || wp == VK_SPACE) && d->focusedBtn >= 0) {
                        ExecutePinnedAction(h, d, d->focusedBtn);
                    }
                }
                return 0;
            case WM_NCDESTROY:
                KillTimer(h, PinnedSnapData::kTimerStatus);
                s_pinnedWindows.erase(std::remove(s_pinnedWindows.begin(), s_pinnedWindows.end(), h), s_pinnedWindows.end());
                if (d) {
                    d->ReleaseBackbuffer();
                    d->ReleaseCachedFonts();
                    if (d->dib) DeleteObject(d->dib);
                    delete d;
                }
                return 0;
        }
        return DefWindowProcW(h, msg, wp, lp);
    }

    bool PinCropToScreen() {
        if (ocrExtracting || ocrDelayPending) {
            if (ocrPendingAutoBlur) {
                pendingExportAfterOcr = PendingExportAfterOcr::PinToScreen;
                ShowToast(L"Waiting for Auto-Blur scan before pinning...", 2.2);
                return true;
            }
            InvalidateActiveOcrSession(false);
        }
        HBITMAP dib = nullptr;
        int pw = 0, ph = 0;
        if (!ExportCaptureToPath(L"", SaveFormat::Png, false, false, nullptr, &dib, &pw, &ph) || !dib || pw <= 0 || ph <= 0) {
            ShowToast(L"Could not pin screenshot", 1.5);
            return false;
        }
        float pinDpi = GetActiveMonitorDpiScale();
        int fp = std::max<int>(4, static_cast<int>(std::round(4.0f * pinDpi)));
        int sx = (hasSelection ? (static_cast<int>(std::round(cropRect.left)) + vx) : vx) - fp;
        int sy = (hasSelection ? (static_cast<int>(std::round(cropRect.top)) + vy) : vy) - fp;
        Close();

        {
            WNDCLASSEXW wc{}; wc.cbSize = sizeof(wc); wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
            wc.lpfnWndProc = PinnedSnapWndProc;
            wc.hInstance = g_modInstance; wc.hCursor = LoadCursorW(nullptr, IDC_SIZEALL);
            wc.lpszClassName = L"WhEnhancedSnipPinnedSnap";
            RegisterClassExW(&wc);
        }
        auto* data = new PinnedSnapData{};
        data->dib = dib;
        data->origW = pw;
        data->origH = ph;
        data->dpiScale = pinDpi;
        HWND phWnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED,
            L"WhEnhancedSnipPinnedSnap", L"Pinned Screenshot (Tab for controls, Esc to close)", WS_POPUP,
            sx, sy, pw + fp * 2, ph + fp * 2, nullptr, nullptr, g_modInstance, data);
        if (phWnd) {
            s_pinnedWindows.push_back(phWnd);
            ShowWindow(phWnd, SW_SHOWNOACTIVATE);
            return true;
        }
        DeleteObject(dib);
        delete data;
        return false;
    }

    bool ExportCapture(bool toClipboard, bool toFile, bool cardStyle) {
        if (ocrExtracting || ocrDelayPending) {
            if (ocrPendingAutoBlur) {
                pendingExportAfterOcr = toFile ? PendingExportAfterOcr::SaveFile
                    : (cardStyle ? PendingExportAfterOcr::CopyCard : PendingExportAfterOcr::CopyImage);
                ShowToast(L"Waiting for Auto-Blur scan before exporting...", 2.2);
                return true;
            }
            if (toClipboard && !toFile && !cardStyle) {
                pendingCopyAfterOcr = true;
                ShowToast(L"OCR in progress — will copy text automatically...", 2.2);
                return true;
            }
            // Explicit SaveFile / Beautify Card overrides in-flight text OCR cleanly without race
            InvalidateActiveOcrSession(false);
        }
        std::wstring filePath;
        if (toFile) {
            std::wstring dir = ResolveScreenshotsDir();
            if (dir.empty()) {
                ShowToast(L"Could not access save folder — overlay kept open", 2.2);
                return false;
            }
            std::wstring ts = FormatTimestampForFilename();
            const wchar_t* ext = (g_settings.saveFormat == SaveFormat::Jpg) ? L"jpg" : L"png";
            filePath = dir + L"\\" + ts + L"." + ext;
        }
        bool clipVerified = false;
        // Normal Ctrl+C / Save always copy plain; Beautify Card is strictly scoped to Shift+Ctrl+C.
        bool useCard = cardStyle && g_settings.enableBeautifyCard;
        SaveFormat effectiveFmt = toFile ? g_settings.saveFormat : SaveFormat::Png;
        bool ok = ExportCaptureToPath(filePath, effectiveFmt, useCard, toClipboard, &clipVerified);
        if (toClipboard && !clipVerified) {
            // Keep overlay open so user never loses their screenshot or annotations!
            ShowToast(L"Clipboard verify failed — retry Ctrl+C", 2.2);
            return false;
        }
        if (ok) Close();
        else ShowToast(L"Save failed — overlay kept open", 2.0);
        return ok;
    }

    static bool CopyWicBitmapToClipboard(IWICBitmap* bmp, int w, int h, double exportDpi = 96.0, bool* outVerified = nullptr) {
        if (outVerified) *outVerified = false;
        size_t pixelBytes = 0; uint32_t stride32 = 0;
        if (!bmp || !CheckedImageBytes(w, h, 4, pixelBytes, &stride32)) return false;
        size_t stride = static_cast<size_t>(stride32);
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, sizeof(BITMAPINFOHEADER) + pixelBytes);
        if (!hMem) return false;
        void* ptr = GlobalLock(hMem);
        if (!ptr) { GlobalFree(hMem); return false; }
        BITMAPINFOHEADER* bih = static_cast<BITMAPINFOHEADER*>(ptr);
        ZeroMemory(bih, sizeof(BITMAPINFOHEADER));
        bih->biSize = sizeof(BITMAPINFOHEADER); bih->biWidth = w; bih->biHeight = h;
        bih->biPlanes = 1; bih->biBitCount = 32; bih->biCompression = BI_RGB; bih->biSizeImage = static_cast<DWORD>(pixelBytes);
        LONG pelsPerMeter = static_cast<LONG>(std::round(exportDpi / 0.0254));
        bih->biXPelsPerMeter = pelsPerMeter;
        bih->biYPelsPerMeter = pelsPerMeter;
        std::vector<BYTE> topDown(pixelBytes);
        WICRect rc{ 0, 0, w, h };
        if (FAILED(bmp->CopyPixels(&rc, static_cast<UINT>(stride), static_cast<UINT>(pixelBytes), topDown.data()))) {
            GlobalUnlock(hMem); GlobalFree(hMem); return false;
        }
        // Un-premultiply partial-alpha pixels for legacy CF_DIB consumers so rounded corners never show dark fringes
        BYTE* dst = reinterpret_cast<BYTE*>(bih + 1);
        for (int y = 0; y < h; ++y) {
            const BYTE* sRow = topDown.data() + static_cast<size_t>(y) * stride;
            BYTE* dRow = dst + static_cast<size_t>(h - 1 - y) * stride;
            for (int x = 0; x < w; ++x) {
                BYTE b = sRow[x * 4 + 0], g = sRow[x * 4 + 1], r = sRow[x * 4 + 2], a = sRow[x * 4 + 3];
                if (a > 0 && a < 255) {
                    b = static_cast<BYTE>(std::min<int>(255, (b * 255 + (a / 2)) / a));
                    g = static_cast<BYTE>(std::min<int>(255, (g * 255 + (a / 2)) / a));
                    r = static_cast<BYTE>(std::min<int>(255, (r * 255 + (a / 2)) / a));
                }
                dRow[x * 4 + 0] = b; dRow[x * 4 + 1] = g; dRow[x * 4 + 2] = r; dRow[x * 4 + 3] = a;
            }
        }
        GlobalUnlock(hMem);

        // Also encode lossless PNG stream ("PNG" clipboard format) so modern apps paste true transparent rounded corners!
        HGLOBAL hPng = nullptr;
        IWICImagingFactory* wic = nullptr;
        if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic))) && wic) {
            IStream* memStream = nullptr;
            if (SUCCEEDED(CreateStreamOnHGlobal(nullptr, FALSE, &memStream)) && memStream) {
                IWICBitmapEncoder* enc = nullptr; IWICBitmapFrameEncode* fr = nullptr;
                bool pngOk = SUCCEEDED(wic->CreateEncoder(GUID_ContainerFormatPng, nullptr, &enc)) &&
                             SUCCEEDED(enc->Initialize(memStream, WICBitmapEncoderNoCache)) &&
                             SUCCEEDED(enc->CreateNewFrame(&fr, nullptr)) && SUCCEEDED(fr->Initialize(nullptr)) &&
                             SUCCEEDED(fr->SetResolution(exportDpi, exportDpi)) &&
                             SUCCEEDED(fr->WriteSource(bmp, nullptr)) && SUCCEEDED(fr->Commit()) && SUCCEEDED(enc->Commit());
                HGLOBAL hStreamMem = nullptr;
                GetHGlobalFromStream(memStream, &hStreamMem);
                SafeRelease(&fr); SafeRelease(&enc);
                memStream->Release();
                if (pngOk) hPng = hStreamMem;
                else if (hStreamMem) GlobalFree(hStreamMem);
            }
            wic->Release();
        }

        DWORD seqBefore = GetClipboardSequenceNumber();
        if (!OpenClipboardWithRetry()) {
            Wh_Log(L"[Clipboard] OpenClipboardWithRetry failed after 12 attempts (err=%lu)", GetLastError());
            GlobalFree(hMem);
            if (hPng) GlobalFree(hPng);
            return false;
        }
        EmptyClipboard();
        bool dibOk = (SetClipboardData(CF_DIB, hMem) != nullptr);
        if (!dibOk) GlobalFree(hMem);
        bool pngSetOk = false;
        if (hPng) {
            UINT cfPng = RegisterClipboardFormatW(L"PNG");
            if (cfPng && SetClipboardData(cfPng, hPng) != nullptr) {
                pngSetOk = true;
            } else {
                GlobalFree(hPng);
            }
        }
        // Verify ATOMICALLY inside the SAME clipboard lock BEFORE CloseClipboard() wakes Win+V (cbdhsvc) / clipboard viewers!
        bool verifiedInLock = false;
        if (dibOk) {
            HANDLE hCheck = GetClipboardData(CF_DIB);
            if (hCheck) {
                SIZE_T allocBytes = GlobalSize(hCheck);
                if (allocBytes >= sizeof(BITMAPINFOHEADER)) {
                    if (const auto* chkBih = static_cast<const BITMAPINFOHEADER*>(GlobalLock(hCheck))) {
                        if (chkBih->biSize >= sizeof(BITMAPINFOHEADER) &&
                            chkBih->biWidth == w &&
                            std::abs(chkBih->biHeight) == h &&
                            (chkBih->biBitCount == 32 || chkBih->biBitCount == 24)) {
                            size_t rowBytes = ((static_cast<size_t>(w) * chkBih->biBitCount + 31) / 32) * 4;
                            size_t needed = static_cast<size_t>(chkBih->biSize) + rowBytes * static_cast<size_t>(h);
                            verifiedInLock = (allocBytes >= needed);
                        }
                        GlobalUnlock(hCheck);
                    }
                }
            }
        }
        DWORD seqAfter = GetClipboardSequenceNumber();
        CloseClipboard();
        // Lock-free sequence confirmation: never re-open clipboard and fight Win+V History lock!
        bool committed = dibOk && (verifiedInLock || pngSetOk) && (seqAfter != seqBefore);
        if (outVerified) *outVerified = committed;
        return dibOk;
    }

    // ------------------------------------------------------------------------
    // Color Picker, Laser, Soft Colorful Crosshair & Main Render
    // ------------------------------------------------------------------------

    bool SampleFrozenPixel(int px, int py, int& r, int& g, int& b) const {
        if (!frozenBits || px < 0 || py < 0 || px >= vw || py >= vh) return false;
        uint32_t bgra = static_cast<const uint32_t*>(frozenBits)[static_cast<size_t>(py) * vw + px];
        b = bgra & 0xFF; g = (bgra >> 8) & 0xFF; r = (bgra >> 16) & 0xFF;
        return true;
    }

    std::wstring FormatColorString(int r, int g, int b, ColorFormat fmt) const {
        wchar_t buf[64]{};
        if (fmt == ColorFormat::Rgb) swprintf_s(buf, L"rgb(%d, %d, %d)", r, g, b);
        else if (fmt == ColorFormat::Hsl) { int h = 0, s = 0, l = 0; RgbToHsl(r, g, b, h, s, l); swprintf_s(buf, L"hsl(%d, %d%%, %d%%)", h, s, l); }
        else swprintf_s(buf, L"#%02X%02X%02X", r, g, b);
        return buf;
    }

    // Minimalist Reimagined Color Picker Loupe: Rounded pixel grid, single configured format, zero clutter
    void RenderColorPickerLoupe(ID2D1RenderTarget* target, ID2D1SolidColorBrush* br) const {
        int cx = std::clamp(static_cast<int>(lastMouse.x), 0, vw - 1), cy = std::clamp(static_cast<int>(lastMouse.y), 0, vh - 1);
        int r = 0, g = 0, b = 0; SampleFrozenPixel(cx, cy, r, g, b);
        float cellSz = 12.0f * dpiScale; const int halfGrid = 4;
        float gridSz = (halfGrid * 2 + 1) * cellSz;
        float pad = 8.0f * dpiScale;
        float cardW = gridSz + pad * 2.0f;
        float cardH = gridSz + pad * 2.0f + 28.0f * dpiScale;
        D2D1_RECT_F mon = GetMonitorRectAt(lastMouse.x, lastMouse.y, false);
        float lx = lastMouse.x + 22 * dpiScale, ly = lastMouse.y + 22 * dpiScale;
        if (lx + cardW + 12 > mon.right) lx = lastMouse.x - cardW - 22 * dpiScale;
        if (ly + cardH + 12 > mon.bottom) ly = lastMouse.y - cardH - 22 * dpiScale;
        lx = std::clamp(lx, mon.left + 8.0f, std::max(mon.left + 8.0f, mon.right - cardW - 8.0f));
        ly = std::clamp(ly, mon.top + 8.0f, std::max(mon.top + 8.0f, mon.bottom - cardH - 8.0f));

        D2D1_RECT_F card = D2D1::RectF(lx, ly, lx + cardW, ly + cardH);
        br->SetColor(D2D1::ColorF(0, 0, 0, 0.96f));
        target->FillRoundedRectangle(D2D1::RoundedRect(card, 12 * dpiScale, 12 * dpiScale), br);
        br->SetColor(D2D1::ColorF(1, 1, 1, 0.14f));
        target->DrawRoundedRectangle(D2D1::RoundedRect(card, 12 * dpiScale, 12 * dpiScale), br, 1.0f);

        float gx0 = lx + pad, gy0 = ly + pad;
        D2D1_RECT_F gridRect = D2D1::RectF(gx0, gy0, gx0 + gridSz, gy0 + gridSz);
        float gridRad = 8.0f * dpiScale;
        // Zero-allocation axis-aligned clip + card-matched rounded corner frame (eliminates per-mouse-move CreateLayer & geometry COM churn)
        target->PushAxisAlignedClip(gridRect, D2D1_ANTIALIAS_MODE_ALIASED);
        for (int dy = -halfGrid; dy <= halfGrid; ++dy) {
            for (int dx = -halfGrid; dx <= halfGrid; ++dx) {
                int pr = 0, pg = 0, pb = 0;
                SampleFrozenPixel(std::clamp(cx + dx, 0, vw - 1), std::clamp(cy + dy, 0, vh - 1), pr, pg, pb);
                br->SetColor(D2D1::ColorF(pr / 255.0f, pg / 255.0f, pb / 255.0f, 1.0f));
                target->FillRectangle(D2D1::RectF(gx0 + (dx + halfGrid) * cellSz, gy0 + (dy + halfGrid) * cellSz, gx0 + (dx + halfGrid + 1) * cellSz + 0.5f, gy0 + (dy + halfGrid + 1) * cellSz + 0.5f), br);
            }
        }
        target->PopAxisAlignedClip();
        br->SetColor(D2D1::ColorF(1, 1, 1, 0.16f));
        target->DrawRoundedRectangle(D2D1::RoundedRect(gridRect, gridRad, gridRad), br, 1.0f);
        br->SetColor(D2D1::ColorF(1, 1, 1, 0.96f));
        target->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(gx0 + halfGrid * cellSz, gy0 + halfGrid * cellSz, gx0 + (halfGrid + 1) * cellSz, gy0 + (halfGrid + 1) * cellSz), 2.5f * dpiScale, 2.5f * dpiScale), br, 1.8f);

        if (uiFont) {
            std::wstring valS = FormatColorString(r, g, b, pickerFormat);
            br->SetColor(D2D1::ColorF(0.97f, 0.96f, 0.95f, 1.0f));
            target->DrawTextW(valS.c_str(), static_cast<UINT32>(valS.size()), uiFont, D2D1::RectF(card.left + 6 * dpiScale, gy0 + gridSz + 4 * dpiScale, card.right - 6 * dpiScale, card.bottom - 4 * dpiScale), br);
        }
        if (IsPreCaptureHintAllowed() && (subFont || uiFont)) {
            constexpr const wchar_t* kPickerHint = L"Scroll: HEX | RGB | HSL | Click to Copy";
            float ph = 22.0f * dpiScale;
            float pw = 236.0f * dpiScale;
            float px = std::clamp((card.left + card.right - pw) * 0.5f, mon.left + 8.0f, std::max(mon.left + 8.0f, mon.right - pw - 8.0f));
            float py = (card.bottom + 6.0f * dpiScale + ph <= mon.bottom - 8.0f) ? (card.bottom + 6.0f * dpiScale) : (card.top - ph - 6.0f * dpiScale);
            D2D1_RECT_F pill = D2D1::RectF(px, py, px + pw, py + ph);
            br->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.88f));
            target->FillRoundedRectangle(D2D1::RoundedRect(pill, 7.0f * dpiScale, 7.0f * dpiScale), br);
            br->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.14f));
            target->DrawRoundedRectangle(D2D1::RoundedRect(pill, 7.0f * dpiScale, 7.0f * dpiScale), br, 1.0f);
            IDWriteTextFormat* hf = subFont ? subFont : uiFont;
            hf->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            br->SetColor(D2D1::ColorF(0.92f, 0.85f, 0.76f, 0.94f));
            target->DrawTextW(kPickerHint, static_cast<UINT32>(wcslen(kPickerHint)), hf, pill, br);
        }
    }

    // Zero-alloc Pre-Capture Zone intro animation (dynamic rounded corners, curved arcs, persistent bottom-reveal pill + [Shift] keycap, OCR light bloom, Freeform subject lasso)
    void RenderPreCaptureIntroAnim(ID2D1RenderTarget* target, ID2D1SolidColorBrush* br, double nowSec) const {
        if (preHintFadeAlpha <= 0.005f) return;
        D2D1_RECT_F mon = GetMonitorRectAt(lastMouse.x, lastMouse.y, true);
        float monW = mon.right - mon.left;
        float monH = mon.bottom - mon.top;
        if (monW < 220.0f * dpiScale || monH < 180.0f * dpiScale) return;

        constexpr double kPassSec = 3.2;
        double elapsed = std::max(0.0, nowSec - preHintStartSec);
        int passIdx = static_cast<int>(elapsed / kPassSec);
        float u = static_cast<float>(std::fmod(elapsed, kPassSec) / kPassSec);

        bool isRec = (prePrimary == PreCapturePrimary::ScreenRecording);
        bool isOcr = (prePrimary == PreCapturePrimary::Ocr);
        bool isCircle = (!isOcr && captureShape == CaptureShapeMode::Circle);
        bool isFreeform = (!isOcr && !isRec && captureShape == CaptureShapeMode::Freeform);
        bool hasShiftVariant = (!isOcr && !isFreeform);
        bool shiftPass = hasShiftVariant && ((passIdx & 1) == 1);

        // Sub-phase envelopes (calm EaseInOutCubic)
        float enterA = (u < 0.12f) ? MotionClock::EaseInOutCubic(u / 0.12f) : 1.0f;
        float exitA = (u > 0.84f) ? (1.0f - MotionClock::EaseInOutCubic((u - 0.84f) / 0.16f)) : 1.0f;
        float dragP = (u <= 0.12f) ? 0.0f : (u >= 0.56f ? 1.0f : MotionClock::EaseInOutCubic((u - 0.12f) / 0.44f));
        float holdP = (u <= 0.56f) ? 0.0f : (u >= 0.84f ? 1.0f : (u - 0.56f) / 0.28f);
        float baseA = MotionClock::EaseInOutCubic(std::clamp(preHintFadeAlpha, 0.0f, 1.0f));
        float a = baseA * enterA * exitA;

        // Centered demo stage safely below Pre-Capture toolbar
        float cx = (mon.left + mon.right) * 0.5f;
        float topFloor = (preCaptureRect.bottom > mon.top) ? (preCaptureRect.bottom + 42.0f * dpiScale) : (mon.top + 86.0f * dpiScale);
        float cy = std::max(topFloor + 100.0f * dpiScale, mon.top + monH * 0.50f);
        cy = std::min(cy, mon.bottom - 132.0f * dpiScale);

        float boxW = 248.0f * dpiScale, boxH = 148.0f * dpiScale;
        if (isOcr) { boxW = 264.0f * dpiScale; boxH = 124.0f * dpiScale; }
        else if (isCircle) { boxW = shiftPass ? (248.0f * dpiScale) : (172.0f * dpiScale); boxH = shiftPass ? (146.0f * dpiScale) : (172.0f * dpiScale); }
        else if (isFreeform) { boxW = 236.0f * dpiScale; boxH = 164.0f * dpiScale; }
        else if (shiftPass) { boxW = 172.0f * dpiScale; boxH = 172.0f * dpiScale; }

        float x0 = cx - boxW * 0.5f, y0 = cy - boxH * 0.5f;
        float curX = x0 + boxW * dragP, curY = y0 + boxH * dragP;

        D2D1_COLOR_F accent = isRec ? D2D1::ColorF(0.92f, 0.28f, 0.26f, 0.94f * a)
                                    : (shiftPass ? D2D1::ColorF(0.878f, 0.424f, 0.329f, 0.95f * a)
                                                 : D2D1::ColorF(0.92f, 0.85f, 0.76f, 0.92f * a));
        D2D1_COLOR_F veil = isRec ? D2D1::ColorF(0.92f, 0.28f, 0.26f, 0.08f * a)
                                  : D2D1::ColorF(0.96f, 0.92f, 0.88f, 0.10f * a);

        // Helper: draw smooth curved corner arc hugging a rounded rectangle corner (zero allocations)
        auto drawCornerArc = [&](float arcCx, float arcCy, float r, float startAng, float endAng, float ext, float strokeW) {
            constexpr int kArcSteps = 5;
            D2D1_POINT_2F prev{};
            for (int si = 0; si <= kArcSteps; ++si) {
                float frac = static_cast<float>(si) / static_cast<float>(kArcSteps);
                float ang = startAng + (endAng - startAng) * frac;
                D2D1_POINT_2F pt = D2D1::Point2F(arcCx + std::cos(ang) * r, arcCy + std::sin(ang) * r);
                if (si > 0) target->DrawLine(prev, pt, br, strokeW, renderer.solidStyle);
                prev = pt;
            }
            if (ext > 1.0f) {
                // Tangent extensions at both ends of the arc
                D2D1_POINT_2F pStart = D2D1::Point2F(arcCx + std::cos(startAng) * r, arcCy + std::sin(startAng) * r);
                D2D1_POINT_2F tStart = D2D1::Point2F(std::sin(startAng) * ext, -std::cos(startAng) * ext);
                target->DrawLine(pStart, D2D1::Point2F(pStart.x + tStart.x, pStart.y + tStart.y), br, strokeW, renderer.solidStyle);

                D2D1_POINT_2F pEnd = D2D1::Point2F(arcCx + std::cos(endAng) * r, arcCy + std::sin(endAng) * r);
                D2D1_POINT_2F tEnd = D2D1::Point2F(-std::sin(endAng) * ext, std::cos(endAng) * ext);
                target->DrawLine(pEnd, D2D1::Point2F(pEnd.x + tEnd.x, pEnd.y + tEnd.y), br, strokeW, renderer.solidStyle);
            }
        };

        D2D1_POINT_2F ptrPt = D2D1::Point2F(curX, curY);
        if (a > 0.005f) {
            if (isFreeform) {
                // Faint mock subject card in the center so the freeform lasso context is immediately obvious
                float subjW = 92.0f * dpiScale, subjH = 66.0f * dpiScale;
                D2D1_RECT_F subjRc = D2D1::RectF(cx - subjW * 0.5f, cy - subjH * 0.5f, cx + subjW * 0.5f, cy + subjH * 0.5f);
                float subjRad = 12.0f * dpiScale;
                float subjReveal = 0.07f + 0.08f * dragP;
                br->SetColor(D2D1::ColorF(0.92f, 0.85f, 0.76f, subjReveal * a));
                target->FillRoundedRectangle(D2D1::RoundedRect(subjRc, subjRad, subjRad), br);
                br->SetColor(D2D1::ColorF(0.92f, 0.85f, 0.76f, (0.16f + 0.14f * dragP) * a));
                target->DrawRoundedRectangle(D2D1::RoundedRect(subjRc, subjRad, subjRad), br, 1.1f * dpiScale);
                // Tiny inner mock-image glyph (sun dot + gentle horizon lines)
                br->SetColor(D2D1::ColorF(0.878f, 0.424f, 0.329f, (0.28f + 0.24f * dragP) * a));
                target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(subjRc.left + 24.0f * dpiScale, subjRc.top + 22.0f * dpiScale), 6.0f * dpiScale, 6.0f * dpiScale), br);
                br->SetColor(D2D1::ColorF(0.92f, 0.85f, 0.76f, (0.20f + 0.16f * dragP) * a));
                target->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(subjRc.left + 16.0f * dpiScale, subjRc.bottom - 22.0f * dpiScale, subjRc.right - 16.0f * dpiScale, subjRc.bottom - 14.0f * dpiScale), 4.0f * dpiScale, 4.0f * dpiScale), br);

                // Organic 24-segment hand-drawn asymmetric lasso contour (zero heap allocations)
                static constexpr float kFx[25] = {
                    -0.36f, -0.44f, -0.46f, -0.38f, -0.22f, -0.04f,  0.16f,  0.34f,
                     0.46f,  0.48f,  0.41f,  0.34f,  0.38f,  0.32f,  0.18f,  0.02f,
                    -0.12f, -0.26f, -0.38f, -0.45f, -0.42f, -0.34f, -0.31f, -0.34f, -0.36f
                };
                static constexpr float kFy[25] = {
                    -0.18f, -0.30f, -0.42f, -0.48f, -0.44f, -0.48f, -0.45f, -0.36f,
                    -0.22f, -0.04f,  0.12f,  0.24f,  0.36f,  0.46f,  0.48f,  0.42f,
                     0.46f,  0.42f,  0.32f,  0.18f,  0.04f, -0.04f, -0.10f, -0.15f, -0.18f
                };
                constexpr int kSegs = 24;
                float fPos = dragP * static_cast<float>(kSegs);
                int whole = std::min(kSegs, static_cast<int>(fPos));
                float frac = fPos - static_cast<float>(whole);
                auto ptAt = [&](int idx) -> D2D1_POINT_2F {
                    return D2D1::Point2F(cx + kFx[idx] * boxW, cy + kFy[idx] * boxH);
                };
                br->SetColor(accent);
                for (int i = 0; i < whole; ++i) {
                    target->DrawLine(ptAt(i), ptAt(i + 1), br, 2.0f * dpiScale, renderer.cropDashStyle);
                }
                if (whole < kSegs && frac > 0.001f) {
                    D2D1_POINT_2F pA = ptAt(whole), pB = ptAt(whole + 1);
                    ptrPt = D2D1::Point2F(pA.x + (pB.x - pA.x) * frac, pA.y + (pB.y - pA.y) * frac);
                    target->DrawLine(pA, ptrPt, br, 2.0f * dpiScale, renderer.cropDashStyle);
                } else {
                    ptrPt = ptAt(whole);
                }
            } else if (isCircle) {
                if (dragP > 0.01f) {
                    float ecx = (x0 + curX) * 0.5f, ecy = (y0 + curY) * 0.5f;
                    float erx = std::max(2.0f, (curX - x0) * 0.5f), ery = std::max(2.0f, (curY - y0) * 0.5f);
                    D2D1_ELLIPSE ell = D2D1::Ellipse(D2D1::Point2F(ecx, ecy), erx, ery);
                    br->SetColor(veil);
                    target->FillEllipse(ell, br);
                    br->SetColor(accent);
                    target->DrawEllipse(ell, br, 1.8f * dpiScale, isRec ? renderer.cropDashStyle : renderer.solidStyle);
                }
            } else {
                // Rectangle | Square | Recording Rect | OCR box with dynamic screenshotCornerRadius + curved corner arcs
                if (dragP > 0.01f) {
                    D2D1_RECT_F rBox = D2D1::RectF(x0, y0, std::max(x0 + 4.0f, curX), std::max(y0 + 4.0f, curY));
                    float bw = rBox.right - rBox.left, bh = rBox.bottom - rBox.top;
                    float baseCorner = g_settings.roundedScreenshotCorners
                        ? std::clamp(static_cast<float>(g_settings.screenshotCornerRadius), 8.0f, 22.0f)
                        : 10.0f;
                    float rad = std::min(baseCorner * dpiScale, std::min(bw, bh) * 0.30f);

                    br->SetColor(veil);
                    target->FillRoundedRectangle(D2D1::RoundedRect(rBox, rad, rad), br);
                    br->SetColor(D2D1::ColorF(accent.r, accent.g, accent.b, accent.a * 0.78f));
                    target->DrawRoundedRectangle(D2D1::RoundedRect(rBox, rad, rad), br, 1.5f * dpiScale, isRec ? renderer.cropDashStyle : renderer.solidStyle);

                    // Curved corner arcs hugging the dynamic rounded corners (zero sharp 90-degree corners)
                    if (rad >= 4.0f * dpiScale && bw > rad * 2.4f && bh > rad * 2.4f) {
                        constexpr float kPi = 3.14159265f;
                        constexpr float kHalfPi = 1.57079633f;
                        float ext = std::min(7.5f * dpiScale, std::min(bw, bh) * 0.12f);
                        float bk = 2.4f * dpiScale;
                        br->SetColor(D2D1::ColorF(accent.r, accent.g, accent.b, std::min(1.0f, accent.a * 1.05f)));
                        drawCornerArc(rBox.left + rad,  rBox.top + rad,    rad, kPi,          kPi + kHalfPi, ext, bk); // Top-Left
                        drawCornerArc(rBox.right - rad, rBox.top + rad,    rad, -kHalfPi,     0.0f,          ext, bk); // Top-Right
                        drawCornerArc(rBox.right - rad, rBox.bottom - rad, rad, 0.0f,         kHalfPi,       ext, bk); // Bottom-Right
                        drawCornerArc(rBox.left + rad,  rBox.bottom - rad, rad, kHalfPi,      kPi,           ext, bk); // Bottom-Left
                    }

                    // OCR placeholder text bars + directional trailing terracotta light bloom
                    if (isOcr && bw > 60.0f * dpiScale && bh > 46.0f * dpiScale) {
                        float padX = 18.0f * dpiScale, barH = 7.0f * dpiScale, gapY = 14.0f * dpiScale;
                        float barW[3] = { bw * 0.72f, bw * 0.58f, bw * 0.42f };
                        float by0 = rBox.top + 22.0f * dpiScale;
                        float sweepP = (holdP > 0.0f && holdP < 1.0f) ? MotionClock::EaseInOutCubic(holdP) : -1.0f;
                        float sweepX = (sweepP >= 0.0f) ? (rBox.left + 8.0f * dpiScale + (bw - 16.0f * dpiScale) * sweepP) : (rBox.left - 10.0f);

                        for (int li = 0; li < 3; ++li) {
                            float ly = by0 + li * (barH + gapY);
                            if (ly + barH < rBox.bottom - 12.0f * dpiScale) {
                                float wClamped = std::min(barW[li], std::max(8.0f, bw - padX * 2.0f));
                                float bx0 = rBox.left + padX, bx1 = bx0 + wClamped;
                                br->SetColor(D2D1::ColorF(0.92f, 0.85f, 0.76f, 0.22f * a));
                                target->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(bx0, ly, bx1, ly + barH), 3.5f * dpiScale, 3.5f * dpiScale), br);
                                if (sweepX > bx0 + 2.0f) {
                                    float litX1 = std::min(bx1, sweepX);
                                    br->SetColor(D2D1::ColorF(0.95f, 0.76f, 0.62f, 0.48f * a));
                                    target->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(bx0, ly, litX1, ly + barH), 3.5f * dpiScale, 3.5f * dpiScale), br);
                                }
                            }
                        }

                        if (sweepP >= 0.0f) {
                            float topY = rBox.top + 6.0f * dpiScale;
                            float botY = rBox.bottom - 6.0f * dpiScale;
                            float edgeFade = std::sin(sweepP * 3.14159265f);
                            float bloomA = a * std::clamp(edgeFade * 1.35f, 0.0f, 1.0f);

                            // Directional trailing light bloom (7 feathered falloff bands behind sweepX)
                            constexpr int kTrailBands = 7;
                            float maxTrail = 56.0f * dpiScale;
                            for (int bi = 0; bi < kTrailBands; ++bi) {
                                float f0 = static_cast<float>(bi) / static_cast<float>(kTrailBands);
                                float f1 = static_cast<float>(bi + 1) / static_cast<float>(kTrailBands);
                                float falloff = 1.0f - f0;
                                float bandAlpha = 0.24f * falloff * falloff * bloomA;
                                float lx0 = std::max(rBox.left + 3.0f * dpiScale, sweepX - maxTrail * f1);
                                float lx1 = std::max(rBox.left + 3.0f * dpiScale, sweepX - maxTrail * f0);
                                if (lx1 > lx0 + 0.5f) {
                                    br->SetColor(D2D1::ColorF(0.878f, 0.424f, 0.329f, bandAlpha));
                                    target->FillRectangle(D2D1::RectF(lx0, topY, lx1, botY), br);
                                }
                            }
                            // Subtle leading glow ahead of sweepX
                            float leadW = 10.0f * dpiScale;
                            float rx1 = std::min(rBox.right - 3.0f * dpiScale, sweepX + leadW);
                            if (rx1 > sweepX + 0.5f) {
                                br->SetColor(D2D1::ColorF(0.95f, 0.68f, 0.52f, 0.10f * bloomA));
                                target->FillRectangle(D2D1::RectF(sweepX, topY, rx1, botY), br);
                            }
                            // Soft outer halo + crisp luminous core scan beam
                            br->SetColor(D2D1::ColorF(0.878f, 0.424f, 0.329f, 0.34f * bloomA));
                            target->DrawLine(D2D1::Point2F(sweepX, topY), D2D1::Point2F(sweepX, botY), br, 4.4f * dpiScale, renderer.solidStyle);
                            br->SetColor(D2D1::ColorF(0.98f, 0.80f, 0.66f, 0.92f * bloomA));
                            target->DrawLine(D2D1::Point2F(sweepX, topY + 2.0f * dpiScale), D2D1::Point2F(sweepX, botY - 2.0f * dpiScale), br, 1.8f * dpiScale, renderer.solidStyle);
                        }
                    }
                }
            }

            // Translucent circular pointer dot with soft outer halo
            float haloR = 14.5f * dpiScale;
            float dotR = 6.0f * dpiScale;
            br->SetColor(D2D1::ColorF(accent.r, accent.g, accent.b, 0.24f * a));
            target->FillEllipse(D2D1::Ellipse(ptrPt, haloR, haloR), br);
            br->SetColor(D2D1::ColorF(0.98f, 0.96f, 0.94f, 0.92f * a));
            target->FillEllipse(D2D1::Ellipse(ptrPt, dotR, dotR), br);
        }

        // Persistent bottom-up reveal OLED pill (zero flashing across passes!) + animated [Shift] keycap
        if (uiFont && baseA > 0.005f) {
            float pillSlideY = (1.0f - baseA) * 12.0f * dpiScale;
            float pillH = 32.0f * dpiScale;
            float py = std::min(mon.bottom - pillH - 16.0f * dpiScale, cy + 100.0f * dpiScale) + pillSlideY;

            if (hasShiftVariant) {
                // Smoothly ease Shift keycap lighting & press-depth in place without flashing the pill
                float shiftT = 0.0f;
                if (shiftPass) {
                    if (u < 0.14f) shiftT = MotionClock::EaseInOutCubic(u / 0.14f);
                    else if (u > 0.86f) shiftT = 1.0f - MotionClock::EaseInOutCubic((u - 0.86f) / 0.14f);
                    else shiftT = 1.0f;
                }

                const wchar_t* baseLbl = isRec ? (isCircle ? L"Record Circle" : L"Record Area")
                                               : (isCircle ? L"Drag Circle"   : L"Drag Rectangle");
                const wchar_t* shiftLbl = isRec ? (isCircle ? L"Record Ellipse" : L"Record Square")
                                                : (isCircle ? L"Square"         : L"Square");
                if (!isRec && isCircle) shiftLbl = L"Ellipse";

                float keyW = 46.0f * dpiScale;
                float keyH = 20.0f * dpiScale;
                float pillW = (isRec ? 214.0f : 196.0f) * dpiScale;
                D2D1_RECT_F pill = D2D1::RectF(cx - pillW * 0.5f, py, cx + pillW * 0.5f, py + pillH);

                // Persistent OLED Black pill container
                br->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.90f * baseA));
                target->FillRoundedRectangle(D2D1::RoundedRect(pill, 9.0f * dpiScale, 9.0f * dpiScale), br);
                float borderR = 1.0f + (0.878f - 1.0f) * shiftT;
                float borderG = 1.0f + (0.424f - 1.0f) * shiftT;
                float borderB = 1.0f + (0.329f - 1.0f) * shiftT;
                br->SetColor(D2D1::ColorF(borderR, borderG, borderB, (0.16f + 0.44f * shiftT) * baseA));
                target->DrawRoundedRectangle(D2D1::RoundedRect(pill, 9.0f * dpiScale, 9.0f * dpiScale), br, 1.0f);

                // Animated [Shift] keycap on the left: softly lights up & depresses 1.5px during Shift passes
                float kx = pill.left + 8.0f * dpiScale;
                float ky = pill.top + (pillH - keyH) * 0.5f + shiftT * 1.5f * dpiScale;
                D2D1_RECT_F keyRc = D2D1::RectF(kx, ky, kx + keyW, ky + keyH);
                // Keycap bottom shadow lip (shrinks as key depresses)
                if (shiftT < 0.95f) {
                    float lip = (1.0f - shiftT) * 2.0f * dpiScale;
                    br->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.10f * (1.0f - shiftT) * baseA));
                    target->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(keyRc.left, keyRc.top + lip, keyRc.right, keyRc.bottom + lip), 5.0f * dpiScale, 5.0f * dpiScale), br);
                }
                br->SetColor(D2D1::ColorF(
                    0.16f + (0.878f - 0.16f) * shiftT,
                    0.16f + (0.424f - 0.16f) * shiftT,
                    0.18f + (0.329f - 0.18f) * shiftT,
                    (0.75f + 0.22f * shiftT) * baseA));
                target->FillRoundedRectangle(D2D1::RoundedRect(keyRc, 5.0f * dpiScale, 5.0f * dpiScale), br);
                br->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, (0.14f + 0.28f * shiftT) * baseA));
                target->DrawRoundedRectangle(D2D1::RoundedRect(keyRc, 5.0f * dpiScale, 5.0f * dpiScale), br, 1.0f);

                IDWriteTextFormat* kf = subFont ? subFont : uiFont;
                kf->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                br->SetColor(D2D1::ColorF(0.98f, 0.96f, 0.94f, (0.62f + 0.38f * shiftT) * baseA));
                target->DrawTextW(L"Shift", 5, kf, keyRc, br);

                // Smooth in-place text crossfade on the right side of the pill (no container flash)
                D2D1_RECT_F txtRc = D2D1::RectF(keyRc.right + 6.0f * dpiScale, pill.top, pill.right - 8.0f * dpiScale, pill.bottom);
                uiFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                if (1.0f - shiftT > 0.02f) {
                    D2D1_RECT_F bRc = D2D1::RectF(txtRc.left, txtRc.top - shiftT * 4.0f * dpiScale, txtRc.right, txtRc.bottom - shiftT * 4.0f * dpiScale);
                    br->SetColor(D2D1::ColorF(0.95f, 0.94f, 0.92f, (1.0f - shiftT) * 0.95f * baseA));
                    target->DrawTextW(baseLbl, static_cast<UINT32>(wcslen(baseLbl)), uiFont, bRc, br);
                }
                if (shiftT > 0.02f) {
                    D2D1_RECT_F sRc = D2D1::RectF(txtRc.left, txtRc.top + (1.0f - shiftT) * 4.0f * dpiScale, txtRc.right, txtRc.bottom + (1.0f - shiftT) * 4.0f * dpiScale);
                    br->SetColor(D2D1::ColorF(0.97f, 0.82f, 0.70f, shiftT * 0.98f * baseA));
                    target->DrawTextW(shiftLbl, static_cast<UINT32>(wcslen(shiftLbl)), uiFont, sRc, br);
                }
            } else {
                // Single-pass modes (OCR | Freeform): smooth bottom-up reveal once, then completely steady
                const wchar_t* caption = isOcr ? L"Drag to Extract Text" : L"Trace Subject | Freeform";
                float pillW = isOcr ? (176.0f * dpiScale) : (192.0f * dpiScale);
                D2D1_RECT_F pill = D2D1::RectF(cx - pillW * 0.5f, py, cx + pillW * 0.5f, py + pillH);
                br->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.90f * baseA));
                target->FillRoundedRectangle(D2D1::RoundedRect(pill, 9.0f * dpiScale, 9.0f * dpiScale), br);
                br->SetColor(D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.16f * baseA));
                target->DrawRoundedRectangle(D2D1::RoundedRect(pill, 9.0f * dpiScale, 9.0f * dpiScale), br, 1.0f);
                uiFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                br->SetColor(D2D1::ColorF(0.95f, 0.94f, 0.92f, 0.95f * baseA));
                target->DrawTextW(caption, static_cast<UINT32>(wcslen(caption)), uiFont, pill, br);
            }
        }
    }

    // Theme-aware precision crosshair: 4 pill-rounded arms + centered dot with subtle contrast outline
    void RenderSoftColorfulCrosshair(ID2D1RenderTarget* target, ID2D1SolidColorBrush* br, float x, float y) const {
        float arm = 12.5f * dpiScale, gap = 4.6f * dpiScale;
        float coreW = 2.0f * dpiScale, haloW = 3.8f * dpiScale;
        float dotR = 1.35f * dpiScale;
        D2D1_COLOR_F haloCol = isDarkTheme ? D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.52f) : D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.62f);
        D2D1_COLOR_F coreCol = isDarkTheme ? D2D1::ColorF(0.97f, 0.97f, 0.98f, 0.98f) : D2D1::ColorF(0.06f, 0.06f, 0.08f, 0.98f);

        br->SetColor(haloCol);
        target->DrawLine(D2D1::Point2F(x - arm, y), D2D1::Point2F(x - gap, y), br, haloW, renderer.solidStyle);
        target->DrawLine(D2D1::Point2F(x + gap, y), D2D1::Point2F(x + arm, y), br, haloW, renderer.solidStyle);
        target->DrawLine(D2D1::Point2F(x, y - arm), D2D1::Point2F(x, y - gap), br, haloW, renderer.solidStyle);
        target->DrawLine(D2D1::Point2F(x, y + gap), D2D1::Point2F(x, y + arm), br, haloW, renderer.solidStyle);
        target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), dotR + 0.9f * dpiScale, dotR + 0.9f * dpiScale), br);

        br->SetColor(coreCol);
        target->DrawLine(D2D1::Point2F(x - arm, y), D2D1::Point2F(x - gap, y), br, coreW, renderer.solidStyle);
        target->DrawLine(D2D1::Point2F(x + gap, y), D2D1::Point2F(x + arm, y), br, coreW, renderer.solidStyle);
        target->DrawLine(D2D1::Point2F(x, y - arm), D2D1::Point2F(x, y - gap), br, coreW, renderer.solidStyle);
        target->DrawLine(D2D1::Point2F(x, y + gap), D2D1::Point2F(x, y + arm), br, coreW, renderer.solidStyle);
        target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), dotR, dotR), br);
    }

    // Velocity-adaptive Laser ribbon: crimson red core + soft halo, smooth on both fast flicks & slow glides
    void RenderLaserRibbon(ID2D1RenderTarget* target, ID2D1SolidColorBrush* br, double nowSec) const {
        if (laserTrail.empty()) return;
        double fadeSec = static_cast<double>(g_settings.laserFadeMs) / 1000.0;
        float laserThick = (currentTool == ToolType::Laser) ? currentStrokeWidth : toolStyles[static_cast<int>(ToolType::Laser)].strokeWidth;
        float maxR = std::max(3.0f, laserThick * 1.65f) * dpiScale;
        D2D1_COLOR_F laserRed{ 0.937f, 0.267f, 0.267f, 1.0f };
        if (laserTrail.size() == 1) {
            if (isLaserDown) {
                const auto& pt = laserTrail.back();
                if (!lowTier) {
                    D2D1_COLOR_F g = laserRed; g.a = 0.28f; br->SetColor(g);
                    target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(pt.x, pt.y), maxR * 2.4f, maxR * 2.4f), br);
                }
                br->SetColor(D2D1::ColorF(laserRed.r, laserRed.g, laserRed.b, 0.95f));
                target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(pt.x, pt.y), maxR, maxR), br);
                br->SetColor(D2D1::ColorF(1.0f, 0.96f, 0.94f, 0.96f));
                target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(pt.x, pt.y), maxR * 0.58f, maxR * 0.58f), br);
            }
            return;
        }

        std::vector<Vec2> pts; std::vector<float> glowR, coreR;
        pts.reserve(laserTrail.size() * 2); glowR.reserve(laserTrail.size() * 2); coreR.reserve(laserTrail.size() * 2);
        float peakLife = 0.0f;
        for (const auto& lp : laserTrail) {
            float life = 1.0f - static_cast<float>((nowSec - lp.timeSec) / fadeSec);
            if (life <= 0.01f) continue;
            peakLife = std::max(peakLife, life);
            float smooth = std::pow(MotionClock::EaseInOutCubic(life), 1.35f);
            float gr = maxR * 2.5f * smooth, cr = maxR * smooth;
            // Subdivide fast-flick gaps so rapid motion stays silky smooth instead of angular
            if (!pts.empty()) {
                float d = Dist2D(pts.back().x, pts.back().y, lp.x, lp.y);
                if (d > 14.0f) {
                    int steps = std::min(4, static_cast<int>(d / 10.0f));
                    Vec2 prev = pts.back(); float pgr = glowR.back(), pcr = coreR.back();
                    for (int s = 1; s < steps; ++s) {
                        float u = static_cast<float>(s) / steps;
                        pts.push_back({ prev.x + (lp.x - prev.x) * u, prev.y + (lp.y - prev.y) * u });
                        glowR.push_back(pgr + (gr - pgr) * u);
                        coreR.push_back(pcr + (cr - pcr) * u);
                    }
                }
            }
            pts.push_back({ lp.x, lp.y });
            glowR.push_back(gr);
            coreR.push_back(cr);
        }
        if (pts.size() < 2) return;
        if (!lowTier) {
            D2D1_COLOR_F glow = laserRed; glow.a = 0.26f * peakLife; br->SetColor(glow);
            renderer.DrawTaperedRibbon(target, br, pts, glowR);
        }
        D2D1_COLOR_F core = laserRed; core.a = 0.95f * peakLife; br->SetColor(core);
        renderer.DrawTaperedRibbon(target, br, pts, coreR);
        if (isLaserDown) {
            br->SetColor(D2D1::ColorF(1.0f, 0.96f, 0.94f, 0.96f * peakLife));
            target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(pts.back().x, pts.back().y), maxR * 0.58f, maxR * 0.58f), br);
        }
    }

    void RenderToolbar(ID2D1RenderTarget* target, ID2D1SolidColorBrush* br, float a) const {
        if (a <= 0.01f || toolbarButtons.empty()) return;
        float slideY = (1.0f - a) * 8.0f * dpiScale;
        float cx = (toolbarRect.left + toolbarRect.right) * 0.5f;
        float halfW = (toolbarVisualW > 1.0f ? toolbarVisualW : (toolbarRect.right - toolbarRect.left)) * 0.5f;
        D2D1_RECT_F tr = D2D1::RectF(cx - halfW, toolbarRect.top + slideY, cx + halfW, toolbarRect.bottom + slideY);

        br->SetColor(D2D1::ColorF(0, 0, 0, 0.95f * a));
        target->FillRoundedRectangle(D2D1::RoundedRect(tr, 10 * dpiScale, 10 * dpiScale), br);
        br->SetColor(D2D1::ColorF(1, 1, 1, 0.13f * a));
        target->DrawRoundedRectangle(D2D1::RoundedRect(tr, 10 * dpiScale, 10 * dpiScale), br, 1.0f);
        // Clean OLED Black border without top-edge highlight bar

        target->PushAxisAlignedClip(tr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        br->SetColor(D2D1::ColorF(1, 1, 1, 0.12f * a));
        for (float sx : toolbarSeparators) target->DrawLine(D2D1::Point2F(sx, tr.top + 8 * dpiScale), D2D1::Point2F(sx, tr.bottom - 8 * dpiScale), br, 1.0f);

        auto isTier1Tool = [](ButtonAction act) {
            return act >= ButtonAction::ToolSelect && act <= ButtonAction::ToolEraser;
        };

        if (hoverPillAlpha > 0.015f && hoverPillW > 1.0f) {
            float topY = toolbarButtons[0].rect.top + slideY;
            float botY = toolbarButtons[0].rect.bottom + slideY;
            float hx = toolbarRect.left + hoverPillX;
            D2D1_RECT_F hr = D2D1::RectF(hx, topY, hx + hoverPillW, botY);
            br->SetColor(hoverPillDanger
                ? D2D1::ColorF(0.898f, 0.282f, 0.302f, 0.26f * hoverPillAlpha * a)
                : D2D1::ColorF(0.788f, 0.663f, 0.510f, 0.22f * hoverPillAlpha * a));
            target->FillRoundedRectangle(D2D1::RoundedRect(hr, 6 * dpiScale, 6 * dpiScale), br);
        }

        // Smoothly gliding active pill for Tier-1 tools (anchored relative to toolbarRect.left!)
        if (activePillInitialized && activePillW > 1.0f) {
            float topY = toolbarButtons[0].rect.top + slideY;
            float botY = toolbarButtons[0].rect.bottom + slideY;
            float ax = toolbarRect.left + activePillX;
            br->SetColor(D2D1::ColorF(0.784f, 0.427f, 0.318f, 0.38f * a));
            target->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(ax, topY, ax + activePillW, botY), 6 * dpiScale, 6 * dpiScale), br);
        }

        for (size_t i = 0; i < toolbarButtons.size(); ++i) {
            const auto& b = toolbarButtons[i];
            float ba = a * std::clamp(b.alphaScale, 0.0f, 1.0f);
            if (ba <= 0.015f) continue;
            float pressOff = (static_cast<int>(i) == pressedButton) ? 1.5f * dpiScale : 0.0f;
            D2D1_RECT_F btnR = D2D1::RectF(b.rect.left, b.rect.top + slideY + pressOff, b.rect.right, b.rect.bottom + slideY + pressOff);
            if (b.isPrimary) {
                br->SetColor(D2D1::ColorF(0.784f, 0.427f, 0.318f, (static_cast<int>(i) == hoveredButton ? 0.98f : 0.86f) * ba));
                target->FillRoundedRectangle(D2D1::RoundedRect(btnR, 6 * dpiScale, 6 * dpiScale), br);
            } else if (b.isActive && (!isTier1Tool(b.action) || !activePillInitialized)) {
                br->SetColor(b.isDanger
                    ? D2D1::ColorF(0.898f, 0.282f, 0.302f, 0.36f * ba)
                    : D2D1::ColorF(0.784f, 0.427f, 0.318f, 0.38f * ba));
                target->FillRoundedRectangle(D2D1::RoundedRect(btnR, 6 * dpiScale, 6 * dpiScale), br);
            } else if (static_cast<int>(i) == focusedToolbarBtn) {
                br->SetColor(b.isDanger
                    ? D2D1::ColorF(0.898f, 0.282f, 0.302f, 0.32f * ba)
                    : D2D1::ColorF(0.788f, 0.663f, 0.510f, 0.30f * ba));
                target->FillRoundedRectangle(D2D1::RoundedRect(btnR, 6 * dpiScale, 6 * dpiScale), br);
            }

            if (b.isColorDot) {
                float dcx = (btnR.left + btnR.right) * 0.5f, dcy = (btnR.top + btnR.bottom) * 0.5f;
                bool isFillBtn = (b.action == ButtonAction::ToggleFillColorFlyout);
                float dotR = (8.0f * (0.60f + 0.40f * std::clamp(b.alphaScale, 0.0f, 1.0f))) * dpiScale;
                ToolType dotTool = currentTool;
                if (dotTool == ToolType::Select && selectedShapeId != 0) {
                    if (const Shape* sel = FindShapeById(selectedShapeId)) dotTool = sel->type;
                }
                D2D1_COLOR_F defaultFillDot = (dotTool == ToolType::Text || dotTool == ToolType::StepBadge)
                    ? D2D1::ColorF(0.08f, 0.08f, 0.10f, 1.0f) : currentColor;
                D2D1_COLOR_F sc = isFillBtn ? (currentHasCustomFillColor ? currentFillColor : defaultFillDot) : currentColor;
                sc.a *= ba;
                br->SetColor(sc);
                target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(dcx, dcy), dotR, dotR), br);
                if (isFillBtn) {
                    br->SetColor(D2D1::ColorF(1, 1, 1, 0.55f * ba));
                    target->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(dcx, dcy), dotR, dotR), br, 1.2f * dpiScale);
                }
            } else {
                br->SetColor(b.isPrimary ? D2D1::ColorF(1, 1, 1, ba) : (b.isDanger ? D2D1::ColorF(0.91f, 0.32f, 0.34f, ba) : (b.isActive ? D2D1::ColorF(0.98f, 0.90f, 0.84f, ba) : D2D1::ColorF(0.89f, 0.89f, 0.91f, ba))));
                if (b.icon == IconKind::FluentGlyph && iconFont && b.glyph)
                    target->DrawTextW(b.glyph, static_cast<UINT32>(wcslen(b.glyph)), iconFont, btnR, br);
                else
                    renderer.DrawVectorIcon(target, br, b.icon, btnR, dpiScale * (0.78f + 0.22f * std::clamp(b.alphaScale, 0.0f, 1.0f)));
            }
        }
        target->PopAxisAlignedClip();
    }

    void DrawControlDot(ID2D1RenderTarget* target, float cx, float cy, const D2D1_COLOR_F& shapeCol, bool isMidpoint = false) const {
        float r = (isMidpoint ? 5.2f : kHandleRadius) * dpiScale;
        brush->SetColor(DistinctControlDotColor(shapeCol, isMidpoint));
        target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), r, r), brush);
    }

    void Render() {
        ID2D1RenderTarget* target = (mode == OverlayMode::LivePresent)
            ? (usingDComp ? static_cast<ID2D1RenderTarget*>(d2dCtx) : static_cast<ID2D1RenderTarget*>(dcRT))
            : static_cast<ID2D1RenderTarget*>(rt);
        if (!target || !brush) return;
        if (mode != OverlayMode::LivePresent && !frozenBitmap) return;

        double t0 = g_clock.NowSec();
        SyncActiveMonitorDpi();
        {
            uint64_t lk = VectorRenderer::MixHash64(0x4C41594FULL, static_cast<uint64_t>(mode));
            lk = VectorRenderer::MixHash64(lk, static_cast<uint64_t>(prePrimary));
            lk = VectorRenderer::MixHash64(lk, static_cast<uint64_t>(currentTool));
            lk = VectorRenderer::MixHash64(lk, static_cast<uint64_t>(activeShapeKind));
            lk = VectorRenderer::MixHash64(lk, static_cast<uint64_t>(vw) | (static_cast<uint64_t>(vh) << 32));
            lk = VectorRenderer::MixHash64(lk, VectorRenderer::FloatKey(dpiScale));
            lk = VectorRenderer::MixHash64(lk, VectorRenderer::FloatKey(cropRect.left));
            lk = VectorRenderer::MixHash64(lk, VectorRenderer::FloatKey(cropRect.top));
            lk = VectorRenderer::MixHash64(lk, VectorRenderer::FloatKey(cropRect.right));
            lk = VectorRenderer::MixHash64(lk, VectorRenderer::FloatKey(cropRect.bottom));
            uint64_t flags = (hasSelection ? 1ULL : 0ULL) | (showWindowPicker ? 2ULL : 0ULL) |
                             (showOcrOverlay ? 4ULL : 0ULL) | (ocrExtracting ? 8ULL : 0ULL) |
                             (toolbarAnimAlpha > 0.01f ? 16ULL : 0ULL) | (showOcrMiniMenu ? 32ULL : 0ULL) |
                             (showSettingsFlyout ? 64ULL : 0ULL) | (isEditingText ? 128ULL : 0ULL) |
                             (showColorFlyout ? 256ULL : 0ULL) | (showFillColorFlyout ? 512ULL : 0ULL) |
                             (showCustomSpectrum ? 1024ULL : 0ULL) | (showClearConfirm ? 2048ULL : 0ULL) |
                             (hideToolFlyoutOnMore ? 4096ULL : 0ULL) | (toolbarExpanded ? 8192ULL : 0ULL) |
                             (static_cast<uint64_t>(recPhase) << 16);
            lk = VectorRenderer::MixHash64(lk, flags);
            lk = VectorRenderer::MixHash64(lk, layoutEpoch);
            lk = VectorRenderer::MixHash64(lk, static_cast<uint64_t>(selectedShapeId));
            lk = VectorRenderer::MixHash64(lk, static_cast<uint64_t>(selectedIds.size()));
            lk = VectorRenderer::MixHash64(lk, static_cast<uint64_t>(g_settings.ocrOutputMode));
            if (!layoutFreshThisFrame && lk != lastLayoutStateKey) {
                RebuildLayout();
                lastLayoutStateKey = lk;
            }
            layoutFreshThisFrame = false;
        }
        if (mode == OverlayMode::LivePresent && !usingDComp) { RECT bindRc{ 0, 0, vw, vh }; dcRT->BindDC(layeredDC, &bindRc); }

        target->BeginDraw();

        if (mode == OverlayMode::ColorPicker) {
            target->DrawBitmap(frozenBitmap, D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh)), 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
            RenderSoftColorfulCrosshair(target, brush, lastMouse.x, lastMouse.y);
            RenderColorPickerLoupe(target, brush);
            HRESULT cpHr = target->EndDraw();
            if (cpHr == D2DERR_RECREATE_TARGET) {
                ReleaseDeviceResources();
                CreateDeviceResources();
            }
            g_diag.RecordRenderUs(static_cast<uint64_t>(std::max(0.0, (g_clock.NowSec() - t0) * 1000000.0)));
            return;
        }

        if (mode == OverlayMode::LivePresent) {
            target->Clear(D2D1::ColorF(0, 0, 0, 0));
            // Locked Red Dashed Outline around the active screen-recording region!
            if (recPhase == RecPhase::Recording || recPhase == RecPhase::Paused) {
                // Only paint full-region veil when fail-closed veil is explicitly armed (never flash black during normal live scan!)
                if (recPrivacyBlur && recPrivacyFailClosedVeil) {
                    // F11: Fail-closed full-region privacy veil while scanning or if OCR failed
                    brush->SetColor(D2D1::ColorF(0.06f, 0.06f, 0.08f, 0.96f));
                    target->FillRectangle(cropRect, brush);
                    if (uiFont) {
                        const wchar_t* veilMsg = recPrivacyScanning
                            ? L"Privacy Blur active | Scanning for sensitive text..."
                            : L"Privacy Blur active | Full-region veil (OCR unavailable)";
                        brush->SetColor(D2D1::ColorF(0.95f, 0.94f, 0.92f, 0.92f));
                        target->DrawTextW(veilMsg, static_cast<UINT32>(wcslen(veilMsg)), uiFont, cropRect, brush);
                    }
                } else if (recPrivacyBlur && !recPrivacyBoxes.empty()) {
                    float ox = std::round(cropRect.left), oy = std::round(cropRect.top);
                    bool hasRealBg = !recPrivacyBgBits.empty() && recPrivacyBgW > 0 && recPrivacyBgH > 0;
                    if (hasRealBg) {
                        D2D1_MATRIX_3X2_F savedTf{};
                        target->GetTransform(&savedTf);
                        target->SetTransform(D2D1::Matrix3x2F::Translation(ox, oy) * savedTf);
                        for (const auto& mb : recPrivacyBoxes) {
                            Shape bs{};
                            bs.type = ToolType::Blur;
                            bs.blurMode = currentBlurMode;
                            bs.blurIntensity = std::clamp(std::max(4, currentBlurIntensity), 1, 10);
                            bs.x1 = std::max(0.0f, mb.left - ox - 4.0f);
                            bs.y1 = std::max(0.0f, mb.top - oy - 3.0f);
                            bs.x2 = std::min(static_cast<float>(recPrivacyBgW), mb.right - ox + 4.0f);
                            bs.y2 = std::min(static_cast<float>(recPrivacyBgH), mb.bottom - oy + 3.0f);
                            renderer.DrawBlurRedact(target, brush, bs, recPrivacyBgBits.data(), recPrivacyBgW, recPrivacyBgH);
                        }
                        target->SetTransform(savedTf);
                    } else {
                        for (const auto& mb : recPrivacyBoxes) {
                            D2D1_RECT_F mr = D2D1::RectF(std::max(cropRect.left, mb.left - 4.0f), std::max(cropRect.top, mb.top - 3.0f),
                                                         std::min(cropRect.right, mb.right + 4.0f), std::min(cropRect.bottom, mb.bottom + 3.0f));
                            float mRad = std::min(7.0f * dpiScale, std::min(mr.right - mr.left, mr.bottom - mr.top) * 0.35f);
                            brush->SetColor(D2D1::ColorF(0.07f, 0.07f, 0.09f, 0.96f));
                            target->FillRoundedRectangle(D2D1::RoundedRect(mr, mRad, mRad), brush);
                        }
                    }
                }
                brush->SetColor(recPhase == RecPhase::Paused ? D2D1::ColorF(0.95f, 0.72f, 0.30f, 0.92f) : D2D1::ColorF(0.92f, 0.24f, 0.24f, 0.95f));
                D2D1_RECT_F rr = D2D1::RectF(cropRect.left - 2.0f, cropRect.top - 2.0f, cropRect.right + 2.0f, cropRect.bottom + 2.0f);
                target->DrawRectangle(rr, brush, 2.2f * dpiScale, renderer.cropDashStyle);
            }
        } else {
            target->DrawBitmap(frozenBitmap, D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh)), 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
            if (hasSelection && hasCircleCrop) {
                float ecx = (cropRect.left + cropRect.right) * 0.5f, ecy = (cropRect.top + cropRect.bottom) * 0.5f;
                float erx = std::max(1.0f, (cropRect.right - cropRect.left) * 0.5f), ery = std::max(1.0f, (cropRect.bottom - cropRect.top) * 0.5f);
                D2D1_ELLIPSE ell = D2D1::Ellipse(D2D1::Point2F(ecx, ecy), erx, ery);
                uint64_t mk = VectorRenderer::MixHash64(0x43495243ULL, static_cast<uint64_t>(vw) * 65537ULL + static_cast<uint64_t>(vh));
                mk = VectorRenderer::MixHash64(mk, VectorRenderer::FloatKey(cropRect.left));
                mk = VectorRenderer::MixHash64(mk, VectorRenderer::FloatKey(cropRect.top));
                mk = VectorRenderer::MixHash64(mk, VectorRenderer::FloatKey(cropRect.right));
                mk = VectorRenderer::MixHash64(mk, VectorRenderer::FloatKey(cropRect.bottom));
                if (!cachedCropMaskGeom || cachedCropMaskKey != mk) {
                    SafeRelease(&cachedCropMaskGeom); SafeRelease(&cachedCropOutlineGeom);
                    ID2D1RectangleGeometry* fullG = nullptr; ID2D1EllipseGeometry* ellG = nullptr;
                    if (SUCCEEDED(renderer.factory->CreateRectangleGeometry(D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh)), &fullG)) &&
                        SUCCEEDED(renderer.factory->CreateEllipseGeometry(ell, &ellG)) &&
                        SUCCEEDED(renderer.factory->CreatePathGeometry(&cachedCropMaskGeom))) {
                        ID2D1GeometrySink* msk = nullptr;
                        if (SUCCEEDED(cachedCropMaskGeom->Open(&msk))) {
                            fullG->CombineWithGeometry(ellG, D2D1_COMBINE_MODE_EXCLUDE, nullptr, msk);
                            msk->Close(); msk->Release();
                        }
                        cachedCropMaskKey = mk;
                    }
                    SafeRelease(&ellG); SafeRelease(&fullG);
                }
                if (cachedCropMaskGeom) {
                    brush->SetColor(D2D1::ColorF(0, 0, 0, 0.52f));
                    target->FillGeometry(cachedCropMaskGeom, brush);
                    brush->SetColor(D2D1::ColorF(0.84f, 0.86f, 0.90f, 0.92f));
                    target->DrawEllipse(ell, brush, 1.6f, renderer.cropDashStyle);
                }
            } else if (hasSelection && hasFreeformCrop && freeformPoly.size() >= 3) {
                uint64_t mk = VectorRenderer::MixHash64(0x46524545ULL, static_cast<uint64_t>(freeformPoly.size()));
                mk = VectorRenderer::MixHash64(mk, VectorRenderer::FloatKey(freeformPoly.front().x));
                mk = VectorRenderer::MixHash64(mk, VectorRenderer::FloatKey(freeformPoly.front().y));
                mk = VectorRenderer::MixHash64(mk, VectorRenderer::FloatKey(freeformPoly.back().x));
                mk = VectorRenderer::MixHash64(mk, VectorRenderer::FloatKey(freeformPoly.back().y));
                if (!cachedCropMaskGeom || !cachedCropOutlineGeom || cachedCropMaskKey != mk) {
                    SafeRelease(&cachedCropMaskGeom); SafeRelease(&cachedCropOutlineGeom);
                    ID2D1RectangleGeometry* fullG = nullptr;
                    if (SUCCEEDED(renderer.factory->CreateRectangleGeometry(D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh)), &fullG)) &&
                        SUCCEEDED(renderer.factory->CreatePathGeometry(&cachedCropOutlineGeom)) &&
                        SUCCEEDED(renderer.factory->CreatePathGeometry(&cachedCropMaskGeom))) {
                        ID2D1GeometrySink* sk = nullptr;
                        if (SUCCEEDED(cachedCropOutlineGeom->Open(&sk))) {
                            sk->BeginFigure(D2D1::Point2F(freeformPoly[0].x, freeformPoly[0].y), D2D1_FIGURE_BEGIN_FILLED);
                            for (size_t i = 1; i < freeformPoly.size(); ++i) sk->AddLine(D2D1::Point2F(freeformPoly[i].x, freeformPoly[i].y));
                            sk->EndFigure(D2D1_FIGURE_END_CLOSED); sk->Close(); sk->Release();
                        }
                        ID2D1GeometrySink* msk = nullptr;
                        if (SUCCEEDED(cachedCropMaskGeom->Open(&msk))) {
                            fullG->CombineWithGeometry(cachedCropOutlineGeom, D2D1_COMBINE_MODE_EXCLUDE, nullptr, msk);
                            msk->Close(); msk->Release();
                        }
                        cachedCropMaskKey = mk;
                    }
                    SafeRelease(&fullG);
                }
                if (cachedCropMaskGeom && cachedCropOutlineGeom) {
                    brush->SetColor(D2D1::ColorF(0, 0, 0, 0.52f));
                    target->FillGeometry(cachedCropMaskGeom, brush);
                    brush->SetColor(D2D1::ColorF(0.84f, 0.86f, 0.90f, 0.92f));
                    target->DrawGeometry(cachedCropOutlineGeom, brush, 1.6f, renderer.cropDashStyle);
                }
            } else if (hasSelection) {
                brush->SetColor(D2D1::ColorF(0, 0, 0, 0.50f));
                target->FillRectangle(D2D1::RectF(0, 0, static_cast<float>(vw), cropRect.top), brush);
                target->FillRectangle(D2D1::RectF(0, cropRect.bottom, static_cast<float>(vw), static_cast<float>(vh)), brush);
                target->FillRectangle(D2D1::RectF(0, cropRect.top, cropRect.left, cropRect.bottom), brush);
                target->FillRectangle(D2D1::RectF(cropRect.right, cropRect.top, static_cast<float>(vw), cropRect.bottom), brush);
            } else {
                brush->SetColor(D2D1::ColorF(0, 0, 0, 0.30f));
                target->FillRectangle(D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh)), brush);
                if (captureShape == CaptureShapeMode::Window && hasHoveredWindow) {
                    brush->SetColor(D2D1::ColorF(0.878f, 0.424f, 0.329f, 0.16f));
                    target->FillRectangle(hoveredWindowRect, brush);
                    brush->SetColor(D2D1::ColorF(0.92f, 0.85f, 0.76f, 0.95f));
                    target->DrawRectangle(hoveredWindowRect, brush, 2.0f, renderer.cropDashStyle);
                } else if (preHintFadeAlpha > 0.005f) {
                    RenderPreCaptureIntroAnim(target, brush, t0);
                }
            }
        }

        // Freeform live drawing preview
        if (selectingRegion && captureShape == CaptureShapeMode::Freeform && freeformPoly.size() >= 2) {
            brush->SetColor(D2D1::ColorF(0.92f, 0.85f, 0.76f, 0.95f));
            for (size_t i = 0; i + 1 < freeformPoly.size(); ++i)
                target->DrawLine(D2D1::Point2F(freeformPoly[i].x, freeformPoly[i].y), D2D1::Point2F(freeformPoly[i + 1].x, freeformPoly[i + 1].y), brush, 2.0f, renderer.cropDashStyle);
        }

        // HARD CLIP: Never render shapes outside the allocated screenshot area!
        bool clippedToCrop = (mode == OverlayMode::FreezeCapture && hasSelection);
        if (clippedToCrop) target->PushAxisAlignedClip(cropRect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        // F18: Cache committed static shapes in an offscreen D2D compatible target in FreezeCapture mode
        // so hover, cursor moves, tooltips, and active draft drawing blit 1 GPU bitmap instead of re-drawing all shapes!
        int cropCacheW = hasSelection ? std::clamp(static_cast<int>(std::ceil(cropRect.right)) - static_cast<int>(std::floor(cropRect.left)), 1, vw) : 0;
        int cropCacheH = hasSelection ? std::clamp(static_cast<int>(std::ceil(cropRect.bottom)) - static_cast<int>(std::floor(cropRect.top)), 1, vh) : 0;
        int maxCacheW = lowTier ? 2560 : 4096;
        int maxCacheH = lowTier ? 1440 : 2160;
        // P01 + Quantized staticShapesRT: stays active even when autoFade shapes exist (autoFade shapes render in dynamic overlay pass)
        auto isDynamicActiveShape = [&](const Shape& sh) -> bool {
            if (sh.autoFade) return true;
            if (isDraggingShape && sh.id == selectedShapeId) return true;
            if (isEditingText && sh.id == editingTextId) return true;
            if (isDraggingGroup && std::find(selectedIds.begin(), selectedIds.end(), sh.id) != selectedIds.end()) return true;
            return false;
        };
        bool useStaticLayer = (mode == OverlayMode::FreezeCapture && hasSelection && rt != nullptr && !shapes.empty() &&
                               cropCacheW > 0 && cropCacheH > 0 && cropCacheW <= maxCacheW && cropCacheH <= maxCacheH);
        if (useStaticLayer) {
            uint64_t sk = VectorRenderer::MixHash64(0x534C4159ULL, static_cast<uint64_t>(shapes.size()));
            sk = VectorRenderer::MixHash64(sk, static_cast<uint64_t>(lowTier ? 1 : 0));
            sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(cropRect.left));
            sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(cropRect.top));
            sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(cropRect.right));
            sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(cropRect.bottom));
            for (const auto& s : shapes) {
                if (isDynamicActiveShape(s)) continue;
                sk = VectorRenderer::MixHash64(sk, static_cast<uint64_t>(s.id));
                sk = VectorRenderer::MixHash64(sk, s.geomRevision);
                sk = VectorRenderer::MixHash64(sk, s.transformRevision);
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.x1));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.y1));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.x2));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.y2));
                // N05: Hash every visual property independently (zero lossy linear combinations)
                sk = VectorRenderer::MixHash64(sk, static_cast<uint64_t>(s.seed));
                sk = VectorRenderer::MixHash64(sk, static_cast<uint64_t>(s.points.size()));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.rotationDeg));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.curveOffsetX));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.curveOffsetY));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.strokeWidth));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.strokeOpacity));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.fillOpacity));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.fontSize));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.color.r));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.color.g));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.color.b));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.color.a));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.fillColor.r));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.fillColor.g));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.fillColor.b));
                sk = VectorRenderer::MixHash64(sk, VectorRenderer::FloatKey(s.fillColor.a));
                uint64_t styleBits = (static_cast<uint64_t>(s.type) << 0) | (static_cast<uint64_t>(s.fillPattern) << 6) |
                                     (static_cast<uint64_t>(s.strokePattern) << 10) | (static_cast<uint64_t>(s.blurMode) << 14) |
                                     (static_cast<uint64_t>(s.blurIntensity) << 18) | (static_cast<uint64_t>(s.sketchy ? 1 : 0) << 24) |
                                     (static_cast<uint64_t>(s.arrowRouting) << 25) | (static_cast<uint64_t>(s.doubleEndedArrow ? 1 : 0) << 28) |
                                     (static_cast<uint64_t>(s.hideOutlineOnTint ? 1 : 0) << 29) | (static_cast<uint64_t>(s.textBackdrop ? 1 : 0) << 30) |
                                     (static_cast<uint64_t>(s.hasCustomFillColor ? 1 : 0) << 31) |
                                     (static_cast<uint64_t>(s.hasCustomCurve ? 1 : 0) << 32) |
                                     (static_cast<uint64_t>(s.locked ? 1 : 0) << 33) |
                                     (static_cast<uint64_t>(s.isAutoSensitiveBlur ? 1 : 0) << 34) |
                                     (static_cast<uint64_t>(s.stepNumber) << 36);
                sk = VectorRenderer::MixHash64(sk, styleBits);
                uint64_t txtHash = 14695981039346656037ULL;
                for (wchar_t ch : s.text) { txtHash ^= static_cast<uint64_t>(ch); txtHash *= 1099511628211ULL; }
                sk = VectorRenderer::MixHash64(sk, txtHash);
            }
            float cropOffX = std::floor(cropRect.left);
            float cropOffY = std::floor(cropRect.top);
            int bucketW = std::min(maxCacheW, std::max(256, ((cropCacheW + 255) / 256) * 256));
            int bucketH = std::min(maxCacheH, std::max(256, ((cropCacheH + 255) / 256) * 256));
            bool needAllocStaticRT = !staticShapesRT || cropCacheW > staticShapesW || cropCacheH > staticShapesH ||
                                     (staticShapesW - cropCacheW > 512) || (staticShapesH - cropCacheH > 512);
            if (needAllocStaticRT) {
                SafeRelease(&staticShapesBrush); SafeRelease(&staticShapesRT);
                staticShapesKey = 0; staticShapesW = staticShapesH = 0;
                if (SUCCEEDED(rt->CreateCompatibleRenderTarget(D2D1::SizeF(static_cast<float>(bucketW), static_cast<float>(bucketH)), &staticShapesRT)) && staticShapesRT) {
                    staticShapesRT->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
                    if (SUCCEEDED(staticShapesRT->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &staticShapesBrush))) {
                        staticShapesW = bucketW;
                        staticShapesH = bucketH;
                    } else {
                        SafeRelease(&staticShapesRT);
                    }
                }
            }
            if (staticShapesRT && staticShapesBrush) {
                if (staticShapesKey != sk) {
                    staticShapesRT->BeginDraw();
                    staticShapesRT->SetTransform(D2D1::Matrix3x2F::Identity());
                    staticShapesRT->Clear(D2D1::ColorF(0, 0, 0, 0));
                    staticShapesRT->SetTransform(D2D1::Matrix3x2F::Translation(-cropOffX, -cropOffY));
                    const D2D1_RECT_F* cb = clippedToCrop ? &cropRect : nullptr;
                    for (const auto& s : shapes) {
                        if (isDynamicActiveShape(s)) continue;
                        renderer.DrawShape(staticShapesRT, staticShapesBrush, s, 1.0f, lowTier, frozenBits, vw, vh, cb);
                    }
                    staticShapesRT->SetTransform(D2D1::Matrix3x2F::Identity());
                    if (SUCCEEDED(staticShapesRT->EndDraw())) {
                        staticShapesKey = sk;
                    } else {
                        SafeRelease(&staticShapesBrush); SafeRelease(&staticShapesRT); staticShapesKey = 0; staticShapesW = staticShapesH = 0;
                    }
                }
                ID2D1Bitmap* layerBmp = nullptr;
                if (staticShapesRT && SUCCEEDED(staticShapesRT->GetBitmap(&layerBmp)) && layerBmp) {
                    D2D1_RECT_F srcSub = D2D1::RectF(0.0f, 0.0f, static_cast<float>(cropCacheW), static_cast<float>(cropCacheH));
                    target->DrawBitmap(layerBmp, D2D1::RectF(cropOffX, cropOffY, cropOffX + static_cast<float>(cropCacheW), cropOffY + static_cast<float>(cropCacheH)), 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR, srcSub);
                    layerBmp->Release();
                    const D2D1_RECT_F* cb = clippedToCrop ? &cropRect : nullptr;
                    double holdSec = static_cast<double>(g_settings.liveFadeDurationMs) / 1000.0;
                    for (const auto& s : shapes) {
                        if (!isDynamicActiveShape(s)) continue;
                        float op = 1.0f;
                        if (s.autoFade && s.createdSec > 0.0) {
                            double age = t0 - s.createdSec;
                            if (age > holdSec) op = 1.0f - MotionClock::EaseInOutCubic(static_cast<float>((age - holdSec) / 0.45));
                        }
                        if (op > 0.01f) renderer.DrawShape(target, brush, s, op, lowTier, frozenBits, vw, vh, cb);
                    }
                } else {
                    useStaticLayer = false;
                }
            } else {
                useStaticLayer = false;
            }
        }
        if (!useStaticLayer) {
            double holdSec = static_cast<double>(g_settings.liveFadeDurationMs) / 1000.0;
            for (const auto& s : shapes) {
                float op = 1.0f;
                if (s.autoFade && s.createdSec > 0.0) {
                    double age = t0 - s.createdSec;
                    if (age > holdSec) op = 1.0f - MotionClock::EaseInOutCubic(static_cast<float>((age - holdSec) / 0.45));
                }
                const D2D1_RECT_F* cb = clippedToCrop ? &cropRect : nullptr;
                if (op > 0.01f) renderer.DrawShape(target, brush, s, op, lowTier, frozenBits, vw, vh, cb);
            }
        }
        if (isDrawing || isTwoClickArrow) renderer.DrawShape(target, brush, draftShape, 0.92f, lowTier, frozenBits, vw, vh, clippedToCrop ? &cropRect : nullptr);
        // Exact DirectWrite blinking caret across Text, StepBadge, and Arrow/Line/Shape bound labels
        if (isEditingText && editingTextId != 0) {
            if (const Shape* ts = FindShapeById(editingTextId)) {
                size_t caretIdx = std::min(textCaretPos, ts->text.size());
                float originX = ts->x1, originY = ts->y1;
                float caretX = 0.0f, caretY = 0.0f, caretH = ts->fontSize * 1.25f;
                float selW = 0.0f, selH = caretH;
                bool isBoundLabel = (ts->type != ToolType::Text && ts->type != ToolType::StepBadge);

                if (renderer.dwrite) {
                    if (IDWriteTextFormat* tf = renderer.GetCachedHandwritingFormat(ts->fontSize, isBoundLabel)) {
                        float layoutW = 1200.0f;
                        bool placeLeft = false;
                        float br = std::clamp(ts->fontSize * 0.78f, 11.0f, 34.0f);
                        if (isBoundLabel) {
                            layoutW = (ts->type == ToolType::Rect || ts->type == ToolType::Ellipse || ts->type == ToolType::Diamond)
                                ? std::max(60.0f, std::fabs(ts->x2 - ts->x1) - 20.0f) : 420.0f;
                        } else if (ts->type == ToolType::StepBadge && clippedToCrop) {
                            float rightAvail = std::max(40.0f, cropRect.right - (ts->x1 + br + 14.0f));
                            float leftAvail  = std::max(40.0f, (ts->x1 - br - 14.0f) - cropRect.left);
                            layoutW = rightAvail;
                            if (!ts->text.empty()) {
                                IDWriteTextLayout* probe = nullptr;
                                if (SUCCEEDED(renderer.dwrite->CreateTextLayout(ts->text.c_str(), static_cast<UINT32>(ts->text.size()), tf, 1600.0f, 800.0f, &probe)) && probe) {
                                    DWRITE_TEXT_METRICS pm{}; probe->GetMetrics(&pm);
                                    if (pm.widthIncludingTrailingWhitespace > rightAvail && leftAvail > rightAvail + 24.0f) {
                                        placeLeft = true; layoutW = leftAvail;
                                    }
                                    probe->Release();
                                }
                            }
                        }
                        IDWriteTextLayout* tl = nullptr;
                        if (SUCCEEDED(renderer.dwrite->CreateTextLayout(ts->text.c_str(), static_cast<UINT32>(ts->text.size()), tf, layoutW, 800.0f, &tl)) && tl) {
                            if (isBoundLabel) tl->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
                            if (ts->type == ToolType::StepBadge) tl->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
                            DWRITE_TEXT_METRICS m{}; tl->GetMetrics(&m);
                            selW = m.widthIncludingTrailingWhitespace;
                            selH = std::max(caretH, m.height);
                            if (ts->type == ToolType::Text || ts->type == ToolType::StepBadge) {
                                ts->measuredW = std::max(12.0f, std::min(layoutW, m.widthIncludingTrailingWhitespace));
                                ts->measuredH = std::max(ts->fontSize * 1.25f, m.height);
                                ts->measuredFontSize = ts->fontSize;
                                ts->measuredText = ts->text;
                            }

                            if (ts->type == ToolType::Text) {
                                originX = ts->x1; originY = ts->y1;
                            } else if (ts->type == ToolType::StepBadge) {
                                float textW = std::min(layoutW, m.widthIncludingTrailingWhitespace);
                                originX = placeLeft ? (ts->x1 - br - 8.0f - textW) : (ts->x1 + br + 8.0f);
                                originY = ts->y1 - m.height * 0.5f;
                                if (clippedToCrop) {
                                    originX = std::clamp(originX, cropRect.left + 6.0f, std::max(cropRect.left + 6.0f, cropRect.right - textW - 6.0f));
                                    originY = std::clamp(originY, cropRect.top + 4.0f, std::max(cropRect.top + 4.0f, cropRect.bottom - m.height - 4.0f));
                                }
                            } else {
                                Vec2 ctr = VectorRenderer::GetShapeLabelCenter(*ts);
                                originX = ctr.x - layoutW * 0.5f;
                                originY = ctr.y - (m.top + m.height * 0.5f);
                            }

                            DWRITE_HIT_TEST_METRICS hm{};
                            float hx = 0.0f, hy = 0.0f;
                            if (!ts->text.empty() && SUCCEEDED(tl->HitTestTextPosition(static_cast<UINT32>(caretIdx), FALSE, &hx, &hy, &hm))) {
                                caretX = originX + hx;
                                caretY = originY + hy;
                                caretH = std::max(ts->fontSize * 1.10f, hm.height);
                            } else {
                                caretX = isBoundLabel ? VectorRenderer::GetShapeLabelCenter(*ts).x : (originX + 1.0f);
                                caretY = originY;
                            }
                            if (textSelectAll && !ts->text.empty()) {
                                float sx0 = isBoundLabel ? (VectorRenderer::GetShapeLabelCenter(*ts).x - selW * 0.5f) : originX;
                                brush->SetColor(D2D1::ColorF(0.878f, 0.424f, 0.329f, 0.28f));
                                target->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(sx0 - 2.0f, originY - 1.0f, sx0 + selW + 2.0f, originY + selH + 1.0f), 4.0f, 4.0f), brush);
                            }
                            tl->Release();
                        }
                    }
                }
                float blinkAlpha = 0.5f + 0.5f * std::sin(static_cast<float>(t0 * 3.6));
                D2D1_COLOR_F cc = ts->color; cc.a = blinkAlpha;
                brush->SetColor(cc);
                target->DrawLine(D2D1::Point2F(caretX, caretY), D2D1::Point2F(caretX, caretY + caretH), brush, 2.0f * dpiScale, renderer.solidStyle);
            }
        }
        RenderLaserRibbon(target, brush, t0);

        // Smart alignment hairline guides while dragging shapes
        if (isDraggingShape && activeShapeHandle == -1 && (hasSnapGuideX || hasSnapGuideY)) {
            brush->SetColor(D2D1::ColorF(0.92f, 0.48f, 0.36f, 0.72f));
            D2D1_RECT_F gBounds = (mode == OverlayMode::FreezeCapture && hasSelection)
                ? cropRect : D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh));
            if (hasSnapGuideX) target->DrawLine(D2D1::Point2F(snapGuideX, gBounds.top), D2D1::Point2F(snapGuideX, gBounds.bottom), brush, 1.0f, renderer.dashedStyle);
            if (hasSnapGuideY) target->DrawLine(D2D1::Point2F(gBounds.left, snapGuideY), D2D1::Point2F(gBounds.right, snapGuideY), brush, 1.0f, renderer.dashedStyle);
        }

        // Interactive OCR word highlights (click to copy, or click in Blur tool to auto-redact word!)
        if (showOcrOverlay && !ocrWords.empty() && mode == OverlayMode::FreezeCapture &&
            (!ocrOverlayFromAutoBlur || currentTool == ToolType::Blur)) {
            for (const auto& wb : ocrWords) {
                if (wb.selected) {
                    brush->SetColor(D2D1::ColorF(0.878f, 0.424f, 0.329f, 0.34f));
                    target->FillRoundedRectangle(D2D1::RoundedRect(wb.rect, 3.0f, 3.0f), brush);
                    brush->SetColor(D2D1::ColorF(0.96f, 0.56f, 0.42f, 0.90f));
                    target->DrawRoundedRectangle(D2D1::RoundedRect(wb.rect, 3.0f, 3.0f), brush, 1.2f);
                } else if (wb.sensitive) {
                    brush->SetColor(D2D1::ColorF(0.961f, 0.647f, 0.141f, 0.24f));
                    target->FillRoundedRectangle(D2D1::RoundedRect(wb.rect, 3.0f, 3.0f), brush);
                    brush->SetColor(D2D1::ColorF(0.961f, 0.647f, 0.141f, 0.85f));
                    target->DrawRoundedRectangle(D2D1::RoundedRect(wb.rect, 3.0f, 3.0f), brush, 1.1f, renderer.dashedStyle);
                } else {
                    brush->SetColor(D2D1::ColorF(0.231f, 0.510f, 0.965f, 0.14f));
                    target->FillRoundedRectangle(D2D1::RoundedRect(wb.rect, 3.0f, 3.0f), brush);
                }
            }
        }

        // Lasso multi-select marquee
        if (isLassoDragging) {
            brush->SetColor(D2D1::ColorF(0.0f, 0.78f, 1.0f, 0.12f));
            target->FillRectangle(lassoRect, brush);
            brush->SetColor(D2D1::ColorF(0.0f, 0.78f, 1.0f, 0.85f));
            target->DrawRectangle(lassoRect, brush, 1.4f, renderer.dashedStyle);
        }

        if (clippedToCrop) target->PopAxisAlignedClip();

        // Multi-selection group bounding box (Excalidraw / DrawPen lasso group)
        if (selectedIds.size() > 1 && !IsActivelyInteracting()) {
            D2D1_RECT_F gb = GetGroupSelectionBounds();
            D2D1_RECT_F padGb = D2D1::RectF(gb.left - 6, gb.top - 6, gb.right + 6, gb.bottom + 6);
            brush->SetColor(D2D1::ColorF(0.0f, 0.78f, 1.0f, 0.08f));
            target->FillRectangle(padGb, brush);
            brush->SetColor(D2D1::ColorF(0.68f, 0.76f, 0.86f, 0.90f));
            target->DrawRectangle(padGb, brush, 1.35f, renderer.dashedStyle);
            D2D1_COLOR_F grpCol{ 0.3f, 0.6f, 0.9f, 1.0f };
            DrawControlDot(target, padGb.left, padGb.top, grpCol);
            DrawControlDot(target, padGb.right, padGb.top, grpCol);
            DrawControlDot(target, padGb.right, padGb.bottom, grpCol);
            DrawControlDot(target, padGb.left, padGb.bottom, grpCol);
        }

        // Selected shape controls: muted gray dashed box + contrasting solid rounded dots (never matches shape color!)
        if (selectedShapeId != 0 && !IsActivelyInteracting()) {
            if (const Shape* sel = FindShapeById(selectedShapeId)) {
                brush->SetColor(D2D1::ColorF(0.62f, 0.64f, 0.68f, 0.88f));
                if (sel->type == ToolType::StepBadge) {
                    float br = std::clamp(sel->fontSize * 0.78f, 11.0f, 34.0f) + 4.5f;
                    target->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(sel->x1, sel->y1), br, br), brush, 1.3f, renderer.dashedStyle);
                } else if (sel->type == ToolType::Blur) {
                    D2D1_RECT_F r = sel->NormalizedRect();
                    float bRad = std::min(10.0f, std::min(r.right - r.left, r.bottom - r.top) * 0.25f) + 2.0f;
                    target->DrawRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(r.left - 3, r.top - 3, r.right + 3, r.bottom + 3), bRad, bRad), brush, 1.2f, renderer.dashedStyle);
                    DrawControlDot(target, r.left, r.top, sel->color);
                    DrawControlDot(target, r.right, r.top, sel->color);
                    DrawControlDot(target, r.right, r.bottom, sel->color);
                    DrawControlDot(target, r.left, r.bottom, sel->color);
                } else if (sel->type == ToolType::Rect || sel->type == ToolType::Ellipse || sel->type == ToolType::Diamond) {
                    D2D1_RECT_F r = sel->NormalizedRect();
                    float cx = (r.left + r.right) * 0.5f, cy = (r.top + r.bottom) * 0.5f;
                    D2D1_MATRIX_3X2_F oldTf{};
                    if (std::fabs(sel->rotationDeg) > 0.05f) {
                        target->GetTransform(&oldTf);
                        target->SetTransform(D2D1::Matrix3x2F::Rotation(sel->rotationDeg, D2D1::Point2F(cx, cy)) * oldTf);
                    }
                    target->DrawRectangle(D2D1::RectF(r.left - 5, r.top - 5, r.right + 5, r.bottom + 5), brush, 1.25f, renderer.dashedStyle);
                    // Excalidraw-style top rotation stem & handle
                    target->DrawLine(D2D1::Point2F(cx, r.top - 5.0f), D2D1::Point2F(cx, r.top - 22.0f * dpiScale), brush, 1.25f, renderer.solidStyle);
                    DrawControlDot(target, cx, r.top - 22.0f * dpiScale, sel->color, true);
                    DrawControlDot(target, r.left, r.top, sel->color);
                    DrawControlDot(target, r.right, r.top, sel->color);
                    DrawControlDot(target, r.right, r.bottom, sel->color);
                    DrawControlDot(target, r.left, r.bottom, sel->color);
                    if (std::fabs(sel->rotationDeg) > 0.05f) target->SetTransform(oldTf);
                } else if (sel->type == ToolType::Arrow) {
                    DrawControlDot(target, sel->x1, sel->y1, sel->color);
                    DrawControlDot(target, sel->x2, sel->y2, sel->color);
                    Vec2 mid = (sel->arrowRouting == ArrowRouting::Elbow)
                        ? VectorRenderer::ComputeElbowMidpoint(*sel)
                        : VectorRenderer::ComputeCurveMidpoint(*sel);
                    if (!sel->text.empty()) {
                        int lineCnt = 1;
                        for (wchar_t ch : sel->text) if (ch == L'\n') ++lineCnt;
                        mid.y -= (static_cast<float>(lineCnt) * sel->fontSize * 0.78f + 16.0f * dpiScale);
                    }
                    DrawControlDot(target, mid.x, mid.y, sel->color, true);
                } else if (sel->type == ToolType::Line) {
                    DrawControlDot(target, sel->x1, sel->y1, sel->color);
                    DrawControlDot(target, sel->x2, sel->y2, sel->color);
                } else if (sel->type == ToolType::Text && !(isEditingText && editingTextId == sel->id)) {
                    // Show clean 4-corner resize handles + top rotation handle ONLY when selected (never while typing!)
                    D2D1_RECT_F tr = sel->GetBounds();
                    float cx = (tr.left + tr.right) * 0.5f, cy = (tr.top + tr.bottom) * 0.5f;
                    D2D1_MATRIX_3X2_F oldTf{};
                    if (std::fabs(sel->rotationDeg) > 0.05f) {
                        target->GetTransform(&oldTf);
                        target->SetTransform(D2D1::Matrix3x2F::Rotation(sel->rotationDeg, D2D1::Point2F(cx, cy)) * oldTf);
                    }
                    target->DrawRectangle(D2D1::RectF(tr.left - 4, tr.top - 4, tr.right + 4, tr.bottom + 4), brush, 1.2f, renderer.dashedStyle);
                    target->DrawLine(D2D1::Point2F(cx, tr.top - 4.0f), D2D1::Point2F(cx, tr.top - 22.0f * dpiScale), brush, 1.2f, renderer.solidStyle);
                    DrawControlDot(target, cx, tr.top - 22.0f * dpiScale, sel->color, true);
                    DrawControlDot(target, tr.left, tr.top, sel->color);
                    DrawControlDot(target, tr.right, tr.top, sel->color);
                    DrawControlDot(target, tr.right, tr.bottom, sel->color);
                    DrawControlDot(target, tr.left, tr.bottom, sel->color);
                    if (std::fabs(sel->rotationDeg) > 0.05f) target->SetTransform(oldTf);
                } else if (sel->type == ToolType::Pen || sel->type == ToolType::Highlighter) {
                    D2D1_RECT_F pr = sel->GetBounds();
                    target->DrawRectangle(D2D1::RectF(pr.left - 4, pr.top - 4, pr.right + 4, pr.bottom + 4), brush, 1.2f, renderer.dashedStyle);
                    DrawControlDot(target, pr.left, pr.top, sel->color);
                    DrawControlDot(target, pr.right, pr.top, sel->color);
                    DrawControlDot(target, pr.right, pr.bottom, sel->color);
                    DrawControlDot(target, pr.left, pr.bottom, sel->color);
                }
            }
        }

        // Crop dashed border + 8 rounded dots (OCR mode shows fixed animated outline with ZERO resize dots!)
        if (hasSelection && mode == OverlayMode::FreezeCapture && !hasFreeformCrop) {
            if (prePrimary == PreCapturePrimary::Ocr) {
                // Sequential marching glowing dashes orbiting the entire OCR perimeter
                float w = cropRect.right - cropRect.left, h = cropRect.bottom - cropRect.top;
                float perim = std::max(4.0f, 2.0f * (w + h));
                float step = 16.0f * dpiScale, dashLen = 9.0f * dpiScale;
                float wavePos = std::fmod(ocrAnimPhase * 0.48f, 1.0f);
                auto ptOnPerim = [&](float d) -> D2D1_POINT_2F {
                    d = std::fmod(std::max(0.0f, d), perim);
                    if (d <= w) return D2D1::Point2F(cropRect.left + d, cropRect.top);
                    d -= w;
                    if (d <= h) return D2D1::Point2F(cropRect.right, cropRect.top + d);
                    d -= h;
                    if (d <= w) return D2D1::Point2F(cropRect.right - d, cropRect.bottom);
                    d -= w;
                    return D2D1::Point2F(cropRect.left, cropRect.bottom - d);
                };
                for (float d = 0.0f; d < perim; d += step) {
                    float u = d / perim;
                    float dist = std::fabs(u - wavePos);
                    dist = std::min(dist, 1.0f - dist);
                    float glow = std::clamp(1.0f - dist * 3.4f, 0.0f, 1.0f);
                    glow = glow * glow * (3.0f - 2.0f * glow); // Smoothstep calm pulse
                    brush->SetColor(D2D1::ColorF(
                        0.72f + 0.28f * glow,
                        0.66f + 0.16f * glow,
                        0.62f - 0.16f * glow,
                        0.28f + 0.72f * glow));
                    target->DrawLine(ptOnPerim(d), ptOnPerim(std::min(perim, d + dashLen)), brush, (1.5f + 1.2f * glow) * dpiScale, renderer.solidStyle);
                }
            } else {
                brush->SetColor(D2D1::ColorF(0.76f, 0.78f, 0.82f, 0.90f));
                target->DrawRectangle(cropRect, brush, 1.5f, renderer.cropDashStyle);
                float mx = (cropRect.left + cropRect.right) * 0.5f, my = (cropRect.top + cropRect.bottom) * 0.5f;
                D2D1_COLOR_F neutral{ 0.5f, 0.5f, 0.5f, 1.0f };
                DrawControlDot(target, cropRect.left, cropRect.top, neutral);
                DrawControlDot(target, mx, cropRect.top, neutral);
                DrawControlDot(target, cropRect.right, cropRect.top, neutral);
                DrawControlDot(target, cropRect.right, my, neutral);
                DrawControlDot(target, cropRect.right, cropRect.bottom, neutral);
                DrawControlDot(target, mx, cropRect.bottom, neutral);
                DrawControlDot(target, cropRect.left, cropRect.bottom, neutral);
                DrawControlDot(target, cropRect.left, my, neutral);
            }

            if (dimBadgeAlpha > 0.02f && uiFont) {
                wchar_t dimBuf[64]{};
                swprintf_s(dimBuf, L"%d × %d", static_cast<int>(std::round(cropRect.right - cropRect.left)), static_cast<int>(std::round(cropRect.bottom - cropRect.top)));
                D2D1_RECT_F badge = D2D1::RectF(cropRect.left, std::max(6.0f, cropRect.top - 28 * dpiScale), cropRect.left + 88 * dpiScale, std::max(30 * dpiScale, cropRect.top - 4 * dpiScale));
                brush->SetColor(D2D1::ColorF(0, 0, 0, 0.88f * dimBadgeAlpha));
                target->FillRoundedRectangle(D2D1::RoundedRect(badge, 6 * dpiScale, 6 * dpiScale), brush);
                brush->SetColor(D2D1::ColorF(0.95f, 0.94f, 0.92f, dimBadgeAlpha));
                target->DrawTextW(dimBuf, static_cast<UINT32>(wcslen(dimBuf)), uiFont, badge, brush);
            }
        }

        // Icon-First Pre-Capture Strip (zero 1-frame flash, smooth entrance + width morph + gliding hover)
        if (!preCaptureButtons.empty() && preAnimAlpha > 0.01f) {
            float pa = preAnimAlpha;
            float pSlideY = (1.0f - pa) * -6.0f * dpiScale;
            float pcx = (preCaptureRect.left + preCaptureRect.right) * 0.5f;
            float pHalfW = ((preVisualW > 1.0f) ? preVisualW : (preCaptureRect.right - preCaptureRect.left)) * 0.5f;
            D2D1_RECT_F pr = D2D1::RectF(pcx - pHalfW, preCaptureRect.top + pSlideY, pcx + pHalfW, preCaptureRect.bottom + pSlideY);
            brush->SetColor(D2D1::ColorF(0, 0, 0, 0.95f * pa));
            target->FillRoundedRectangle(D2D1::RoundedRect(pr, 10 * dpiScale, 10 * dpiScale), brush);
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.14f * pa));
            target->DrawRoundedRectangle(D2D1::RoundedRect(pr, 10 * dpiScale, 10 * dpiScale), brush, 1.0f);
            target->PushAxisAlignedClip(pr, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            if (preHoverAlpha > 0.015f && preHoverW > 1.0f) {
                D2D1_RECT_F phr = D2D1::RectF(preHoverX, preCaptureButtons[0].rect.top + pSlideY, preHoverX + preHoverW, preCaptureButtons[0].rect.bottom + pSlideY);
                brush->SetColor(preHoverDanger
                    ? D2D1::ColorF(0.898f, 0.282f, 0.302f, 0.28f * preHoverAlpha * pa)
                    : D2D1::ColorF(0.788f, 0.663f, 0.510f, 0.22f * preHoverAlpha * pa));
                target->FillRoundedRectangle(D2D1::RoundedRect(phr, 7 * dpiScale, 7 * dpiScale), brush);
            }
            for (size_t i = 0; i < preCaptureButtons.size(); ++i) {
                const auto& pb = preCaptureButtons[i];
                D2D1_RECT_F pbr = D2D1::RectF(pb.rect.left, pb.rect.top + pSlideY, pb.rect.right, pb.rect.bottom + pSlideY);
                if (pb.isActive) {
                    brush->SetColor(D2D1::ColorF(0.784f, 0.427f, 0.318f, 0.44f * pa));
                    target->FillRoundedRectangle(D2D1::RoundedRect(pbr, 7 * dpiScale, 7 * dpiScale), brush);
                }
                brush->SetColor(D2D1::ColorF(0.96f, 0.95f, 0.94f, pa));
                renderer.DrawVectorIcon(target, brush, pb.icon, pbr, dpiScale);
            }
            target->PopAxisAlignedClip();
        }

        if (recPhase == RecPhase::None || recPhase == RecPhase::Ready) RenderToolbar(target, brush, toolbarAnimAlpha);

        // Smoothly eased modal focus scrim when Settings flyout is open
        if (settingsScrimAlpha > 0.01f) {
            float scrimBase = (!preCaptureButtons.empty()) ? 1.0f : toolbarAnimAlpha;
            if (scrimBase > 0.01f) {
                brush->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.42f * settingsScrimAlpha * scrimBase));
                target->FillRectangle(D2D1::RectF(0, 0, static_cast<float>(vw), static_cast<float>(vh)), brush);
            }
        }

        // Flyouts (zero 1-frame flash: strictly driven by eased flyoutAnimAlpha!)
        if (!flyoutItems.empty() && !inlineColorSampling) {
            float baseA = (showWindowPicker || showOcrMiniMenu || (showSettingsFlyout && !preCaptureButtons.empty())) ? 1.0f : toolbarAnimAlpha;
            float a = (showWindowPicker || showOcrMiniMenu) ? 1.0f : (baseA * flyoutAnimAlpha);
            if (a > 0.01f) {
            float fSlideY = (1.0f - a) * 6.0f * dpiScale;
            bool morphable = flyoutVisualInitialized && !showWindowPicker && !showSettingsFlyout && !showOcrMiniMenu;
            float fDx = morphable ? (flyoutVisualX - flyoutRect.left) : 0.0f;
            float fDy = morphable ? (flyoutVisualY - flyoutRect.top) : 0.0f;
            float fW = (morphable && flyoutVisualW > 1.0f) ? flyoutVisualW : (flyoutRect.right - flyoutRect.left);
            float fH = (morphable && flyoutVisualH > 1.0f) ? flyoutVisualH : (flyoutRect.bottom - flyoutRect.top);
            D2D1_RECT_F fBox = D2D1::RectF(flyoutRect.left + fDx, flyoutRect.top + fDy + fSlideY, flyoutRect.left + fDx + fW, flyoutRect.top + fDy + fSlideY + fH);

            brush->SetColor(D2D1::ColorF(0, 0, 0, 0.96f * a));
            target->FillRoundedRectangle(D2D1::RoundedRect(fBox, 10 * dpiScale, 10 * dpiScale), brush);
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.14f * a));
            target->DrawRoundedRectangle(D2D1::RoundedRect(fBox, 10 * dpiScale, 10 * dpiScale), brush, 1.0f);

            target->PushAxisAlignedClip(fBox, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.12f * a));
            for (float sx : flyoutSeparators) target->DrawLine(D2D1::Point2F(sx + fDx, fBox.top + 7 * dpiScale), D2D1::Point2F(sx + fDx, fBox.bottom - 7 * dpiScale), brush, 1.0f);

            if (flyoutHoverAlpha > 0.015f && flyoutHoverW > 1.0f && !showSettingsFlyout && !showWindowPicker) {
                D2D1_RECT_F fhr = D2D1::RectF(fBox.left + flyoutHoverX, fBox.top + flyoutHoverY, fBox.left + flyoutHoverX + flyoutHoverW, fBox.top + flyoutHoverY + flyoutHoverH);
                brush->SetColor(D2D1::ColorF(0.788f, 0.663f, 0.510f, 0.22f * flyoutHoverAlpha * a));
                target->FillRoundedRectangle(D2D1::RoundedRect(fhr, 6 * dpiScale, 6 * dpiScale), brush);
            }

            for (size_t i = 0; i < flyoutItems.size(); ++i) {
                const auto& fi = flyoutItems[i];
                D2D1_RECT_F ir = D2D1::RectF(fi.rect.left + fDx, fi.rect.top + fDy + fSlideY, fi.rect.right + fDx, fi.rect.bottom + fDy + fSlideY);
                if (fi.isHeader) {
                    IDWriteTextFormat* hf = headingFont ? headingFont : uiFont;
                    if (hf && fi.label && fi.label[0]) {
                        brush->SetColor(D2D1::ColorF(0.84f, 0.71f, 0.56f, 0.92f * a));
                        target->DrawTextW(fi.label, static_cast<UINT32>(wcslen(fi.label)), hf, ir, brush);
                    }
                } else if (fi.isToggleRow) {
                    brush->SetColor(static_cast<int>(i) == hoveredFlyout ? D2D1::ColorF(1, 1, 1, 0.09f * a) : D2D1::ColorF(1, 1, 1, 0.035f * a));
                    target->FillRoundedRectangle(D2D1::RoundedRect(ir, 8 * dpiScale, 8 * dpiScale), brush);
                    D2D1_RECT_F icR = D2D1::RectF(ir.left + 8 * dpiScale, ir.top + 8 * dpiScale, ir.left + 32 * dpiScale, ir.bottom - 8 * dpiScale);
                    brush->SetColor(fi.isActive ? D2D1::ColorF(0.95f, 0.72f, 0.58f, a) : D2D1::ColorF(0.74f, 0.75f, 0.78f, a));
                    renderer.DrawVectorIcon(target, brush, fi.icon, icR, dpiScale * 0.88f);
                    if (uiFont) {
                        uiFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                        brush->SetColor(D2D1::ColorF(0.97f, 0.96f, 0.95f, a));
                        target->DrawTextW(fi.label, static_cast<UINT32>(wcslen(fi.label)), uiFont, D2D1::RectF(ir.left + 40 * dpiScale, ir.top + 5 * dpiScale, ir.right - 52 * dpiScale, ir.top + 23 * dpiScale), brush);
                        uiFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    }
                    if (fi.sublabel && fi.sublabel[0] && (subFont || uiFont)) {
                        brush->SetColor(D2D1::ColorF(0.64f, 0.65f, 0.69f, a));
                        target->DrawTextW(fi.sublabel, static_cast<UINT32>(wcslen(fi.sublabel)), subFont ? subFont : uiFont, D2D1::RectF(ir.left + 40 * dpiScale, ir.top + 23 * dpiScale, ir.right - 52 * dpiScale, ir.bottom - 5 * dpiScale), brush);
                    }
                    // Modern toggle pill switch on the right
                    float pw = 32 * dpiScale, ph = 18 * dpiScale;
                    float px = ir.right - pw - 6 * dpiScale, py = (ir.top + ir.bottom - ph) * 0.5f;
                    brush->SetColor(fi.isActive ? D2D1::ColorF(0.878f, 0.424f, 0.329f, 0.92f * a) : D2D1::ColorF(1, 1, 1, 0.16f * a));
                    target->FillRoundedRectangle(D2D1::RoundedRect(D2D1::RectF(px, py, px + pw, py + ph), ph * 0.5f, ph * 0.5f), brush);
                    float knobX = fi.isActive ? (px + pw - ph * 0.5f) : (px + ph * 0.5f);
                    brush->SetColor(D2D1::ColorF(0.98f, 0.97f, 0.96f, a));
                    target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(knobX, py + ph * 0.5f), ph * 0.36f, ph * 0.36f), brush);
                } else if (fi.isInfoCard) {
                    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.035f * a));
                    target->FillRoundedRectangle(D2D1::RoundedRect(ir, 8 * dpiScale, 8 * dpiScale), brush);
                    brush->SetColor(D2D1::ColorF(0.878f, 0.424f, 0.329f, 0.22f * a));
                    target->DrawRoundedRectangle(D2D1::RoundedRect(ir, 8 * dpiScale, 8 * dpiScale), brush, 1.0f);
                    float textRight = ir.right - 76 * dpiScale;
                    if (uiFont && fi.label && fi.label[0]) {
                        uiFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                        brush->SetColor(D2D1::ColorF(0.96f, 0.93f, 0.90f, 0.96f * a));
                        target->DrawTextW(fi.label, static_cast<UINT32>(wcslen(fi.label)), uiFont,
                            D2D1::RectF(ir.left + 10 * dpiScale, ir.top + 5 * dpiScale, textRight, ir.top + 23 * dpiScale), brush);
                        uiFont->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                    }
                    if (fi.sublabel && fi.sublabel[0] && (subFont || uiFont)) {
                        IDWriteTextFormat* sf = subFont ? subFont : uiFont;
                        sf->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                        brush->SetColor(D2D1::ColorF(0.64f, 0.63f, 0.67f, 0.88f * a));
                        target->DrawTextW(fi.sublabel, static_cast<UINT32>(wcslen(fi.sublabel)), sf,
                            D2D1::RectF(ir.left + 10 * dpiScale, ir.top + 22 * dpiScale, textRight, ir.bottom - 4 * dpiScale), brush);
                    }
                } else if (fi.isSwatch) {
                    float fcx = (ir.left + ir.right) * 0.5f, fcy = (ir.top + ir.bottom) * 0.5f;
                    if (static_cast<int>(i) == hoveredFlyout) {
                        brush->SetColor(D2D1::ColorF(0.788f, 0.663f, 0.510f, 0.34f * a));
                        target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(fcx, fcy), 11 * dpiScale, 11 * dpiScale), brush);
                    }
                    D2D1_COLOR_F sc = kPalette[fi.param].color; sc.a *= a;
                    brush->SetColor(sc);
                    target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(fcx, fcy), 8.5f * dpiScale, 8.5f * dpiScale), brush);
                } else if (fi.isCustomSwatch) {
                    // Clean solid rounded custom-tone button (no dashed ring!)
                    float fcx = (ir.left + ir.right) * 0.5f, fcy = (ir.top + ir.bottom) * 0.5f;
                    brush->SetColor(D2D1::ColorF(1, 1, 1, (fi.isActive ? 0.24f : 0.12f) * a));
                    target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(fcx, fcy), 9.5f * dpiScale, 9.5f * dpiScale), brush);
                    brush->SetColor(D2D1::ColorF(0.92f, 0.85f, 0.76f, 0.88f * a));
                    target->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(fcx, fcy), 8.5f * dpiScale, 8.5f * dpiScale), brush, 1.3f);
                    D2D1_COLOR_F cur = showFillColorFlyout ? (currentHasCustomFillColor ? currentFillColor : currentColor) : currentColor; cur.a *= a;
                    brush->SetColor(cur);
                    target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(fcx, fcy), 4.6f * dpiScale, 4.6f * dpiScale), brush);
                } else if (fi.isSpectrum) {
                    // Continuous GPU linear gradient muted-tone color strip (zero banding, zero CreateLayer)
                    float rad = 8.0f * dpiScale;
                    D2D1_GRADIENT_STOP stops[7];
                    for (int k = 0; k < 7; ++k) {
                        D2D1_COLOR_F mc = HsvToColorF(k * 60.0f, 0.56f, 0.86f);
                        mc.a *= a;
                        stops[k] = { static_cast<float>(k) / 6.0f, mc };
                    }
                    ID2D1GradientStopCollection* gsc = nullptr;
                    ID2D1LinearGradientBrush* lgb = nullptr;
                    if (SUCCEEDED(target->CreateGradientStopCollection(stops, 7, &gsc)) && gsc) {
                        if (SUCCEEDED(target->CreateLinearGradientBrush(
                                D2D1::LinearGradientBrushProperties(D2D1::Point2F(ir.left, ir.top), D2D1::Point2F(ir.right, ir.top)),
                                gsc, &lgb)) && lgb) {
                            target->FillRoundedRectangle(D2D1::RoundedRect(ir, rad, rad), lgb);
                            lgb->Release();
                        }
                        gsc->Release();
                    }
                    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.18f * a));
                    target->DrawRoundedRectangle(D2D1::RoundedRect(ir, rad, rad), brush, 1.0f);
                    float tx = ir.left + std::clamp(fi.sliderVal, 0.0f, 1.0f) * (ir.right - ir.left);
                    float ty = (ir.top + ir.bottom) * 0.5f;
                    brush->SetColor(D2D1::ColorF(1, 1, 1, 0.96f * a));
                    target->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(tx, ty), 6.2f * dpiScale, 6.2f * dpiScale), brush, 2.0f * dpiScale);
                } else if (fi.isSlider) {
                    float cy = (ir.top + ir.bottom) * 0.5f;
                    float x0 = ir.left + 7 * dpiScale, x1 = ir.right - 7 * dpiScale;
                    float tVal = std::clamp(fi.sliderVal, 0.0f, 1.0f);
                    float kx = x0 + tVal * (x1 - x0);
                    if (fi.action == FlyoutAction::SliderStrokeWidth ||
                        fi.action == FlyoutAction::SliderFontSize ||
                        fi.action == FlyoutAction::SliderBlurIntensity) {
                        // Crisp anti-aliased single-path tapered thin-to-thick ramp (shared by Stroke, Size & Blur Intensity)
                        float rL = 1.6f * dpiScale, rR = 5.6f * dpiScale;
                        auto drawSmoothRamp = [&](float endX, float endR, D2D1_COLOR_F col) {
                            if (endX <= x0 + 0.5f) return;
                            ID2D1PathGeometry* pg = nullptr;
                            if (SUCCEEDED(renderer.factory->CreatePathGeometry(&pg))) {
                                ID2D1GeometrySink* sk = nullptr;
                                if (SUCCEEDED(pg->Open(&sk))) {
                                    sk->BeginFigure(D2D1::Point2F(x0, cy - rL), D2D1_FIGURE_BEGIN_FILLED);
                                    sk->AddLine(D2D1::Point2F(endX, cy - endR));
                                    sk->AddArc(D2D1::ArcSegment(D2D1::Point2F(endX, cy + endR), D2D1::SizeF(endR, endR), 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
                                    sk->AddLine(D2D1::Point2F(x0, cy + rL));
                                    sk->AddArc(D2D1::ArcSegment(D2D1::Point2F(x0, cy - rL), D2D1::SizeF(rL, rL), 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL));
                                    sk->EndFigure(D2D1_FIGURE_END_CLOSED); sk->Close(); sk->Release();
                                }
                                brush->SetColor(col);
                                target->FillGeometry(pg, brush);
                                pg->Release();
                            }
                        };
                        drawSmoothRamp(x1, rR, D2D1::ColorF(1, 1, 1, 0.19f * a));
                        float rK = rL + tVal * (rR - rL);
                        drawSmoothRamp(kx, rK, D2D1::ColorF(0.878f, 0.424f, 0.329f, 0.94f * a));
                        float thumbR = std::max(5.0f * dpiScale, rK + 1.4f * dpiScale);
                        brush->SetColor(D2D1::ColorF(0.98f, 0.96f, 0.94f, a));
                        target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(kx, cy), thumbR, thumbR), brush);
                        brush->SetColor(D2D1::ColorF(0.878f, 0.424f, 0.329f, a));
                        target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(kx, cy), thumbR - 1.8f * dpiScale, thumbR - 1.8f * dpiScale), brush);
                    } else if (fi.action == FlyoutAction::SliderFillOpacity) {
                        // Visual Opacity ramp: smooth translucent-to-solid rounded capsule!
                        float barH = 7.6f * dpiScale;
                        D2D1_RECT_F barR = D2D1::RectF(x0, cy - barH * 0.5f, x1, cy + barH * 0.5f);
                        float rad = barH * 0.5f;
                        D2D1_COLOR_F oc0 = currentColor; oc0.a = 0.12f * a;
                        D2D1_COLOR_F oc1 = currentColor; oc1.a = 0.98f * a;
                        D2D1_GRADIENT_STOP oStops[2] = { { 0.0f, oc0 }, { 1.0f, oc1 } };
                        ID2D1GradientStopCollection* ogsc = nullptr;
                        ID2D1LinearGradientBrush* olgb = nullptr;
                        if (SUCCEEDED(target->CreateGradientStopCollection(oStops, 2, &ogsc)) && ogsc) {
                            if (SUCCEEDED(target->CreateLinearGradientBrush(
                                    D2D1::LinearGradientBrushProperties(D2D1::Point2F(x0, cy), D2D1::Point2F(x1, cy)),
                                    ogsc, &olgb)) && olgb) {
                                target->FillRoundedRectangle(D2D1::RoundedRect(barR, rad, rad), olgb);
                                olgb->Release();
                            }
                            ogsc->Release();
                        }
                        brush->SetColor(D2D1::ColorF(1, 1, 1, 0.20f * a));
                        target->DrawRoundedRectangle(D2D1::RoundedRect(barR, rad, rad), brush, 1.0f);
                        brush->SetColor(D2D1::ColorF(0.98f, 0.96f, 0.94f, a));
                        target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(kx, cy), 5.4f * dpiScale, 5.4f * dpiScale), brush);
                        brush->SetColor(D2D1::ColorF(0.878f, 0.424f, 0.329f, a));
                        target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(kx, cy), 3.2f * dpiScale, 3.2f * dpiScale), brush);
                    } else {
                        brush->SetColor(D2D1::ColorF(1, 1, 1, 0.20f * a));
                        target->DrawLine(D2D1::Point2F(x0, cy), D2D1::Point2F(x1, cy), brush, 3.2f * dpiScale, renderer.solidStyle);
                        brush->SetColor(D2D1::ColorF(0.878f, 0.424f, 0.329f, 0.95f * a));
                        target->DrawLine(D2D1::Point2F(x0, cy), D2D1::Point2F(kx, cy), brush, 3.2f * dpiScale, renderer.solidStyle);
                        brush->SetColor(D2D1::ColorF(0.98f, 0.96f, 0.94f, a));
                        target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(kx, cy), 5.2f * dpiScale, 5.2f * dpiScale), brush);
                    }
                } else {
                    if (fi.isDanger) {
                        brush->SetColor(D2D1::ColorF(0.898f, 0.282f, 0.302f, (static_cast<int>(i) == hoveredFlyout ? 0.56f : 0.36f) * a));
                        target->FillRoundedRectangle(D2D1::RoundedRect(ir, 6 * dpiScale, 6 * dpiScale), brush);
                    } else if (fi.isActive) {
                        brush->SetColor(D2D1::ColorF(0.784f, 0.427f, 0.318f, 0.42f * a));
                        target->FillRoundedRectangle(D2D1::RoundedRect(ir, 6 * dpiScale, 6 * dpiScale), brush);
                    } else if (static_cast<int>(i) == hoveredFlyout && (showSettingsFlyout || showWindowPicker)) {
                        brush->SetColor(D2D1::ColorF(0.788f, 0.663f, 0.510f, 0.22f * a));
                        target->FillRoundedRectangle(D2D1::RoundedRect(ir, 6 * dpiScale, 6 * dpiScale), brush);
                    }
                    brush->SetColor(D2D1::ColorF(0.95f, 0.94f, 0.93f, a));
                    if (fi.label && fi.label[0] && uiFont) {
                        D2D1_RECT_F icR = D2D1::RectF(ir.left + 4 * dpiScale, ir.top, ir.left + 26 * dpiScale, ir.bottom);
                        D2D1_RECT_F txR = D2D1::RectF(ir.left + 28 * dpiScale, ir.top, ir.right - 4 * dpiScale, ir.bottom);
                        renderer.DrawVectorIcon(target, brush, fi.icon, icR, dpiScale * 0.85f);
                        target->DrawTextW(fi.label, static_cast<UINT32>(wcslen(fi.label)), uiFont, txR, brush);
                    } else if (fi.icon == IconKind::FluentGlyph && fi.glyph && fi.glyph[0] && iconFont) {
                        target->DrawTextW(fi.glyph, static_cast<UINT32>(wcslen(fi.glyph)), iconFont, ir, brush);
                    } else {
                        renderer.DrawVectorIcon(target, brush, fi.icon, ir, dpiScale * (showSettingsFlyout ? 0.96f : 0.92f));
                    }
                }
            }
            target->PopAxisAlignedClip();
            }
        }

        // Smoothly Gliding & Fading Hover Tooltip Pill (zero flashing between labels!)
        if (tipVisualAlpha > 0.015f && !tipVisualText.empty() && uiFont && !IsActivelyInteracting()) {
            float tipH = 24.0f * dpiScale;
            float tipSlideY = (1.0f - tipVisualAlpha) * 4.0f * dpiScale;
            D2D1_RECT_F tipR = D2D1::RectF(tipVisualX, tipVisualY + tipSlideY, tipVisualX + tipVisualW, tipVisualY + tipSlideY + tipH);
            brush->SetColor(D2D1::ColorF(0, 0, 0, 0.94f * tipVisualAlpha));
            target->FillRoundedRectangle(D2D1::RoundedRect(tipR, 6 * dpiScale, 6 * dpiScale), brush);
            brush->SetColor(D2D1::ColorF(1, 1, 1, 0.12f * tipVisualAlpha));
            target->DrawRoundedRectangle(D2D1::RoundedRect(tipR, 6 * dpiScale, 6 * dpiScale), brush, 1.0f);
            brush->SetColor(D2D1::ColorF(0.96f, 0.95f, 0.94f, tipVisualAlpha));
            target->DrawTextW(tipVisualText.c_str(), static_cast<UINT32>(tipVisualText.size()), uiFont, tipR, brush);
        }

        // Inline non-destructive Color Picker loupe across entire screen (preserves active screenshot!)
        if (inlineColorSampling) {
            RenderSoftColorfulCrosshair(target, brush, lastMouse.x, lastMouse.y);
            RenderColorPickerLoupe(target, brush);
        }

        // Custom Cursor Visuals
        bool overUi = PointInRectF(lastMouse.x, lastMouse.y, toolbarRect) || PointInRectF(lastMouse.x, lastMouse.y, flyoutRect) || PointInRectF(lastMouse.x, lastMouse.y, preCaptureRect);
        if (!inlineColorSampling && !overUi && !pointerPassThrough) {
            if ((mode == OverlayMode::FreezeCapture && !hasSelection && captureShape != CaptureShapeMode::Window) ||
                (hasSelection && (currentTool == ToolType::Rect || currentTool == ToolType::Ellipse || currentTool == ToolType::Diamond ||
                 currentTool == ToolType::Arrow || currentTool == ToolType::Line || currentTool == ToolType::Pen || currentTool == ToolType::Blur))) {
                RenderSoftColorfulCrosshair(target, brush, lastMouse.x, lastMouse.y);
            } else if (currentTool == ToolType::Highlighter) {
                D2D1_COLOR_F hc = currentColor; hc.a = 0.58f; brush->SetColor(hc);
                float r = std::max(7.5f, currentStrokeWidth * 2.2f);
                target->DrawLine(D2D1::Point2F(lastMouse.x - r * 0.5f, lastMouse.y + r * 0.6f), D2D1::Point2F(lastMouse.x + r * 0.5f, lastMouse.y - r * 0.6f), brush, 4 * dpiScale, renderer.solidStyle);
            } else if (currentTool == ToolType::Eraser) {
                // Refined smooth Auto-Erase ring: subtle dark halo + crisp rotating segmented arcs + center dot
                float er = 11.5f * dpiScale;
                brush->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.48f));
                target->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(lastMouse.x, lastMouse.y), er, er), brush, 2.8f * dpiScale);
                D2D1_MATRIX_3X2_F oldTf{}; target->GetTransform(&oldTf);
                if (autoEraseMode) target->SetTransform(D2D1::Matrix3x2F::Rotation(eraserSpinAngle, D2D1::Point2F(lastMouse.x, lastMouse.y)) * oldTf);
                brush->SetColor(autoEraseMode ? D2D1::ColorF(0.96f, 0.48f, 0.36f, 0.96f) : D2D1::ColorF(0.92f, 0.74f, 0.56f, 0.92f));
                target->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(lastMouse.x, lastMouse.y), er, er), brush, 1.6f * dpiScale, renderer.dashedStyle);
                if (autoEraseMode) {
                    target->SetTransform(oldTf);
                    target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(lastMouse.x, lastMouse.y), 1.8f * dpiScale, 1.8f * dpiScale), brush);
                }
            }
        }

        // Zero-alloc 3-Second Recording Countdown Badge (segmented arc + calm scale-pop + subtle tick pulse)
        if (recPhase == RecPhase::Countdown && uiFont) {
            float cx = (cropRect.left + cropRect.right) * 0.5f, cy = (cropRect.top + cropRect.bottom) * 0.5f;
            float zoneMinHalf = std::max(28.0f * dpiScale, std::min(cropRect.right - cropRect.left, cropRect.bottom - cropRect.top) * 0.5f);
            float rad = std::min(44.0f * dpiScale, zoneMinHalf * 0.72f);
            double el = std::max(0.0, t0 - recCountdownStartSec);

            if (el < 3.0) {
                float secFrac = static_cast<float>(el - std::floor(el));
                float sweepFrac = std::clamp(1.0f - secFrac, 0.0f, 1.0f);
                float popE = MotionClock::EaseInOutCubic(std::clamp(secFrac / 0.24f, 0.0f, 1.0f));
                float numScale = 1.12f - 0.12f * popE;
                float numAlpha = (secFrac < 0.14f) ? (0.45f + 0.55f * (secFrac / 0.14f))
                                                   : ((secFrac > 0.86f) ? (1.0f - 0.35f * ((secFrac - 0.86f) / 0.14f)) : 1.0f);

                // Subtle calm tick pulse ring on each second (3, 2, 1)
                if (!lowTier && secFrac < 0.45f) {
                    float tp = MotionClock::EaseInOutCubic(secFrac / 0.45f);
                    float pr = rad + 16.0f * dpiScale * tp;
                    brush->SetColor(D2D1::ColorF(0.92f, 0.28f, 0.26f, 0.34f * (1.0f - tp)));
                    target->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), pr, pr), brush, 1.8f * dpiScale, renderer.solidStyle);
                }

                brush->SetColor(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.90f));
                target->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), rad, rad), brush);
                brush->SetColor(D2D1::ColorF(0.92f, 0.26f, 0.26f, 0.22f));
                target->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), rad, rad), brush, 2.8f * dpiScale);

                // Zero-alloc segmented radial progress arc (36 smooth segments on stack)
                if (sweepFrac > 0.01f) {
                    constexpr int kArcSegs = 36;
                    int drawn = std::max(1, static_cast<int>(std::ceil(sweepFrac * static_cast<float>(kArcSegs))));
                    float startAng = -kPi * 0.5f;
                    float totalSpan = sweepFrac * 2.0f * kPi;
                    brush->SetColor(D2D1::ColorF(0.92f, 0.26f, 0.26f, 0.96f));
                    D2D1_POINT_2F prev = D2D1::Point2F(cx + rad * std::cos(startAng), cy + rad * std::sin(startAng));
                    for (int si = 1; si <= drawn; ++si) {
                        float ang = startAng + totalSpan * (static_cast<float>(si) / static_cast<float>(drawn));
                        D2D1_POINT_2F cur = D2D1::Point2F(cx + rad * std::cos(ang), cy + rad * std::sin(ang));
                        target->DrawLine(prev, cur, brush, 3.2f * dpiScale, renderer.solidStyle);
                        prev = cur;
                    }
                }

                wchar_t cbuf[8]{}; swprintf_s(cbuf, L"%d", recCountdownVal);
                if (IDWriteTextFormat* bigF = renderer.GetCachedCountdownFormat(38.0f * dpiScale)) {
                    D2D1_MATRIX_3X2_F prevTf{};
                    target->GetTransform(&prevTf);
                    target->SetTransform(D2D1::Matrix3x2F::Scale(numScale, numScale, D2D1::Point2F(cx, cy)) * prevTf);
                    brush->SetColor(D2D1::ColorF(0.98f, 0.97f, 0.96f, numAlpha));
                    target->DrawTextW(cbuf, static_cast<UINT32>(wcslen(cbuf)), bigF, D2D1::RectF(cx - rad, cy - rad, cx + rad, cy + rad), brush);
                    target->SetTransform(prevTf);
                }
            }
        }

        // Bottom-Center Toast (eased fade-in & fade-out with subtle vertical settle)
        if (!toastText.empty() && t0 < toastEndSec && uiFont) {
            float ta = 1.0f;
            if (t0 < toastStartSec + 0.16) {
                ta = MotionClock::EaseInOutCubic(static_cast<float>((t0 - toastStartSec) / 0.16));
            } else if (t0 > toastFadeOutStartSec) {
                ta = 1.0f - MotionClock::EaseInOutCubic(static_cast<float>((t0 - toastFadeOutStartSec) / 0.22));
            }
            if (ta > 0.015f) {
                D2D1_RECT_F tR = ToastBounds();
                float dy = (1.0f - ta) * 5.0f * dpiScale;
                tR.top += dy; tR.bottom += dy;
                brush->SetColor(D2D1::ColorF(0, 0, 0, 0.92f * ta));
                target->FillRoundedRectangle(D2D1::RoundedRect(tR, 8 * dpiScale, 8 * dpiScale), brush);
                brush->SetColor(D2D1::ColorF(1, 1, 1, 0.12f * ta));
                target->DrawRoundedRectangle(D2D1::RoundedRect(tR, 8 * dpiScale, 8 * dpiScale), brush, 1.0f);
                brush->SetColor(D2D1::ColorF(0.96f, 0.95f, 0.94f, ta));
                target->DrawTextW(toastText.c_str(), static_cast<UINT32>(toastText.size()), uiFont, tR, brush);
            }
        }

        HRESULT hr = target->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) { hasLastLayeredDirty = false; ReleaseDeviceResources(); CreateDeviceResources(); }
        else if (SUCCEEDED(hr) && mode == OverlayMode::LivePresent && hwnd) {
            if (usingDComp && dcompSwapChain) {
                HRESULT phr = dcompSwapChain->Present(0, 0);
                if (phr == DXGI_ERROR_DEVICE_REMOVED || phr == DXGI_ERROR_DEVICE_RESET) {
                    ReleaseDeviceResources();
                    CreateDeviceResources();
                }
            } else if (layeredDC) {
                POINT ptDst{ vx, vy }, ptSrc{ 0, 0 }; SIZE sz{ vw, vh };
                BLENDFUNCTION bf{ AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
                UPDATELAYEREDWINDOWINFO ulwi{};
                ulwi.cbSize = sizeof(ulwi);
                ulwi.hdcDst = nullptr;
                ulwi.pptDst = &ptDst;
                ulwi.psize = &sz;
                ulwi.hdcSrc = layeredDC;
                ulwi.pptSrc = &ptSrc;
                ulwi.crKey = 0;
                ulwi.pblend = &bf;
                ulwi.dwFlags = ULW_ALPHA;
                ulwi.prcDirty = hasLastLayeredDirty ? &lastLayeredDirtyRect : nullptr;
                if (!UpdateLayeredWindowIndirect(hwnd, &ulwi)) {
                    UpdateLayeredWindow(hwnd, nullptr, &ptDst, &sz, layeredDC, &ptSrc, 0, &bf, ULW_ALPHA);
                }
                hasLastLayeredDirty = false;
            }
        }
        double renderMs = (g_clock.NowSec() - t0) * 1000.0;
        g_diag.RecordRenderUs(static_cast<uint64_t>(std::max(0.0, renderMs * 1000.0)));
        if (g_settings.performanceTier == PerformanceTier::Low) lowTier = true;
        else if (g_settings.performanceTier == PerformanceTier::High) lowTier = false;
        else if (renderMs > 18.0) { if (++lowTierSpikeCount >= 3) lowTier = true; } else if (lowTierSpikeCount > 0) { --lowTierSpikeCount; }
    }

    // ------------------------------------------------------------------------
    // Mouse & Keyboard Input
    // ------------------------------------------------------------------------

    int HitTestList(const std::vector<ToolbarButton>& list, float x, float y) const {
        for (size_t i = 0; i < list.size(); ++i) {
            if (list[i].alphaScale < 0.35f) continue;
            if (PointInRectF(x, y, list[i].rect)) return static_cast<int>(i);
        }
        return -1;
    }

    int HitTestFlyout(float x, float y) const {
        if (!PointInRectF(x, y, flyoutRect)) return -1;
        for (size_t i = 0; i < flyoutItems.size(); ++i) {
            if (flyoutItems[i].isHeader || flyoutItems[i].isInfoCard) continue;
            if (PointInRectF(x, y, flyoutItems[i].rect)) return static_cast<int>(i);
        }
        return -1;
    }

    void SafeReleaseCapture() {
        if (GetCapture() == hwnd) { releasingCapture = true; ReleaseCapture(); releasingCapture = false; }
    }

    void OnLButtonDblClk(float x, float y) {
        if (mode == OverlayMode::ColorPicker || inlineColorSampling) return;
        if (PointInRectF(x, y, toolbarRect) || PointInRectF(x, y, flyoutRect) || PointInRectF(x, y, preCaptureRect)) return;

        // Double-clicking ANY existing element selects it and opens its controlling section (and edits Text)!
        uint32_t hit = FindTopShapeAt(x, y);
        if (hit != 0) {
            if (Shape* s = FindShapeById(hit)) {
                SaveCurrentToolStyle();
                selectedShapeId = hit; selectedIds.clear();
                currentTool = s->type;
                LoadToolStyle(s->type);
                currentColor = s->color;
                currentFillColor = s->fillColor;
                currentHasCustomFillColor = s->hasCustomFillColor;
                currentStrokeWidth = s->strokeWidth;
                currentStrokeOpacity = s->strokeOpacity;
                currentFillOpacity = s->fillOpacity;
                currentStrokePattern = s->strokePattern;
                currentFillPattern = s->fillPattern;
                currentHideOutlineOnTint = s->hideOutlineOnTint;
                currentSketchy = s->sketchy;
                if (s->type == ToolType::Arrow) {
                    currentArrowRouting = s->arrowRouting;
                } else if (s->type == ToolType::Blur) {
                    currentBlurMode = s->blurMode;
                    currentBlurIntensity = s->blurIntensity;
                }
                if (s->type == ToolType::Text || s->type == ToolType::StepBadge || s->type == ToolType::Rect || s->type == ToolType::Ellipse || s->type == ToolType::Diamond || s->type == ToolType::Arrow || s->type == ToolType::Line) {
                    if (s->type == ToolType::Text || s->type == ToolType::StepBadge) currentTextBackdrop = s->textBackdrop;
                    currentFontSize = s->fontSize;
                    BeginInlineTextEdit(s->id);
                } else {
                    isEditingText = false;
                    editingTextId = 0;
                }
                showColorFlyout = showFillColorFlyout = showCustomSpectrum = showSettingsFlyout = showClearConfirm = hideToolFlyoutOnMore = false;
                StartAnimTimer();
                RequestRepaint();
                return;
            }
        }

        // Double-click empty canvas with Arrow starts 2-point click-move-click Arrow creation!
        if (currentTool == ToolType::Arrow && (!hasSelection || PointInRectF(x, y, cropRect))) {
            Vec2 c = ClampToScreenshotArea(x, y);
            selectedShapeId = 0; isDrawing = false; isTwoClickArrow = true;
            draftShape = Shape{};
            draftShape.id = nextShapeId++; draftShape.seed = draftShape.id * 2654435761u;
            draftShape.type = ToolType::Arrow; draftShape.x1 = draftShape.x2 = c.x; draftShape.y1 = draftShape.y2 = c.y;
            draftShape.color = currentColor;
            draftShape.fillColor = currentFillColor;
            draftShape.hasCustomFillColor = currentHasCustomFillColor;
            draftShape.strokeWidth = currentStrokeWidth;
            draftShape.strokeOpacity = currentStrokeOpacity;
            draftShape.fillOpacity = currentFillOpacity;
            draftShape.strokePattern = currentStrokePattern; draftShape.sketchy = currentSketchy;
            draftShape.arrowRouting = currentArrowRouting;
            uint32_t bId = 0; AnchorSide side = AnchorSide::None; Vec2 sn{};
            if (FindSnapAnchor(c.x, c.y, draftShape.id, bId, side, sn, &draftShape.startRelX, &draftShape.startRelY)) {
                draftShape.startBindId = bId; draftShape.startAnchor = side; draftShape.x1 = sn.x; draftShape.y1 = sn.y;
            }
            RequestRepaint();
        }
    }

    void OnLButtonDown(float x, float y) {
        RefreshPreCaptureIdleTimer();
        lastMouse = { x, y };
        focusedToolbarBtn = -1;

        if (mode == OverlayMode::ColorPicker) {
            int r = 0, g = 0, b = 0;
            if (SampleFrozenPixel(static_cast<int>(x), static_cast<int>(y), r, g, b))
                CopyTextToClipboard(FormatColorString(r, g, b, pickerFormat));
            RecordPreCaptureHintCapture();
            Close();
            return;
        }

        if (inlineColorSampling) {
            int r = 0, g = 0, b = 0;
            if (SampleFrozenPixel(static_cast<int>(x), static_cast<int>(y), r, g, b)) {
                std::wstring txt = FormatColorString(r, g, b, pickerFormat);
                CopyTextToClipboard(txt);
                currentColor = D2D1::ColorF(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
                PersistCurrentColor();
                ApplyStyleToSelected();
                std::wstring msg = L"Picked " + txt + L" (copied)";
                ShowToast(msg.c_str(), 1.4);
            }
            inlineColorSampling = false;
            RequestRepaint();
            return;
        }

        // Commit 2-click Arrow on second click (preserving snapped anchor & DrawPen minimum arrow length)
        if (isTwoClickArrow) {
            Vec2 c = ClampToScreenshotArea(x, y);
            uint32_t bId = 0; AnchorSide side = AnchorSide::None; Vec2 sn{};
            if (FindSnapAnchor(c.x, c.y, draftShape.id, bId, side, sn, &draftShape.endRelX, &draftShape.endRelY)) {
                draftShape.endBindId = bId; draftShape.endAnchor = side; draftShape.x2 = sn.x; draftShape.y2 = sn.y;
            } else {
                draftShape.endBindId = 0; draftShape.endAnchor = AnchorSide::None; draftShape.x2 = c.x; draftShape.y2 = c.y;
            }
            isTwoClickArrow = false;
            if (Dist2D(draftShape.x1, draftShape.y1, draftShape.x2, draftShape.y2) >= 10.0f) {
                PushUndo();
                draftShape.createdSec = g_clock.NowSec();
                draftShape.autoFade = (mode == OverlayMode::LivePresent) && liveAutoFade;
                shapes.push_back(std::move(draftShape));
                selectedShapeId = shapes.back().id;
            }
            RequestRepaint();
            return;
        }

        SetCapture(hwnd);

        int preIdx = HitTestList(preCaptureButtons, x, y);
        if (preIdx >= 0) { pressedPreBtn = preIdx; RequestRepaint(); return; }

        int flyIdx = HitTestFlyout(x, y);
        if (flyIdx >= 0) {
            if (flyoutItems[flyIdx].isSlider || flyoutItems[flyIdx].isSpectrum) {
                draggingSliderIdx = flyIdx;
                ApplySliderAt(flyoutItems[flyIdx], x);
                return;
            }
            pressedFlyout = flyIdx; RequestRepaint(); return;
        }

        // Modal Settings lock: clicking outside Settings only closes Settings without touching canvas/tools!
        if (showSettingsFlyout) {
            showSettingsFlyout = false;
            RefreshPreCaptureIdleTimer();
            StartAnimTimer();
            RequestRepaint();
            return;
        }

        int btnIdx = HitTestList(toolbarButtons, x, y);
        if (btnIdx >= 0) {
            pressedButton = btnIdx;
            draggingToolStartX = x;
            isReorderingToolbar = false;
            draggingToolIdx = (toolbarButtons[btnIdx].action >= ButtonAction::ToolSelect && toolbarButtons[btnIdx].action <= ButtonAction::ToolEraser) ? btnIdx : -1;
            RequestRepaint(); return;
        }

        if (showColorFlyout || showFillColorFlyout || showCustomSpectrum || showSettingsFlyout || showClearConfirm || showWindowPicker) {
            showColorFlyout = showFillColorFlyout = showCustomSpectrum = showSettingsFlyout = showClearConfirm = showWindowPicker = false;
        }
        if (isEditingText) { AutoFitTextInsideCrop(editingTextId); isEditingText = false; editingTextId = 0; PruneEmptyTextShapes(); }

        // Window mode click
        if (mode == OverlayMode::FreezeCapture && !hasSelection && captureShape == CaptureShapeMode::Window && hasHoveredWindow) {
            DismissPreCaptureHint();
            RecordPreCaptureHintCapture();
            cropRect = hoveredWindowRect;
            recTargetHwnd = hoveredWindowHwnd;
            if (hoveredWindowHwnd) BringWindowToFrontAndRecapture(hoveredWindowHwnd, cropRect);
            if (prePrimary == PreCapturePrimary::ScreenRecording) {
                SafeReleaseCapture(); EnterRecordingReady(); return;
            }
            hasSelection = true; UpdateToolbarVisibilityTarget();
            if (prePrimary == PreCapturePrimary::Ocr) ScheduleLazyOcr();
            RequestRepaint(); return;
        }

        // Crop 8-handle scaling (strictly via the 8 crop control dots!)
        if (hasSelection && mode == OverlayMode::FreezeCapture && !hasFreeformCrop) {
            CropHandle ch = HitTestCropHandle(x, y);
            if (ch != CropHandle::None) {
                activeCropHandle = ch; dragStart = { x, y }; dragStartCrop = cropRect;
                dimBadgeTarget = 1.0f; UpdateToolbarVisibilityTarget(); return;
            }
        }

        // Clicking outside screenshot area falls back cleanly to Select tool (NEVER draws outside!)
        if (mode == OverlayMode::FreezeCapture && hasSelection && !PointInRectF(x, y, cropRect)) {
            selectedShapeId = 0; selectedIds.clear();
            currentTool = ToolType::Select;
            RequestRepaint();
            return;
        }

        // Interactive OCR word click: Blur tool blurs the exact word; Select tool toggles & copies selected words
        if (showOcrOverlay && !ocrWords.empty() && mode == OverlayMode::FreezeCapture &&
            (!ocrOverlayFromAutoBlur || currentTool == ToolType::Blur) &&
            (currentTool == ToolType::Select || currentTool == ToolType::Blur)) {
            for (auto& wb : ocrWords) {
                if (PointInRectF(x, y, wb.rect)) {
                    if (currentTool == ToolType::Blur || IsModifierDown(VK_SHIFT)) {
                        if (IsRectAlreadyBlurred(wb.rect)) {
                            ShowToast(L"Already blurred", 0.9);
                            SafeReleaseCapture(); RequestRepaint(); return;
                        }
                        PushUndo();
                        Shape bs;
                        bs.id = nextShapeId++; bs.seed = bs.id * 2654435761u;
                        bs.type = ToolType::Blur;
                        bs.x1 = std::max(cropRect.left, wb.rect.left - 3.0f);
                        bs.y1 = std::max(cropRect.top, wb.rect.top - 2.0f);
                        bs.x2 = std::min(cropRect.right, wb.rect.right + 3.0f);
                        bs.y2 = std::min(cropRect.bottom, wb.rect.bottom + 2.0f);
                        bs.blurMode = currentBlurMode;
                        bs.blurIntensity = currentBlurIntensity;
                        bs.locked = blurLockDefault;
                        shapes.push_back(bs);
                        if (!bs.locked) selectedShapeId = bs.id;
                        ShowToast(L"Blurred text box (Ctrl+Z to undo)", 1.0);
                        SafeReleaseCapture(); RequestRepaint(); return;
                    } else {
                        wb.selected = !wb.selected;
                        std::wstring joined;
                        for (const auto& w2 : ocrWords) {
                            if (w2.selected) { if (!joined.empty()) joined.push_back(L' '); joined += w2.text; }
                        }
                        if (!joined.empty()) {
                            CopyTextToClipboard(joined);
                            ShowToast(L"Copied selected OCR text", 1.1);
                        }
                        SafeReleaseCapture(); RequestRepaint(); return;
                    }
                }
            }
        }

        // Direct control-dot grabbing works from ANY tool
        if (selectedShapeId != 0) {
            if (Shape* sel = FindShapeById(selectedShapeId)) {
                int h = HitTestSelectedHandle(*sel, x, y);
                if (h >= 0) {
                    PushUndo();
                    activeShapeHandle = h; isDraggingShape = true; isCloningDrag = false;
                    dragStart = { x, y }; dragOrigShape = *sel;
                    UpdateToolbarVisibilityTarget();
                    return;
                }
            }
        }

        if (currentTool == ToolType::Laser) {
            Vec2 c = ClampToScreenshotArea(x, y);
            isLaserDown = true; laserTrail.push_back({ c.x, c.y, g_clock.NowSec() });
            SetCursor(LoadCursorW(nullptr, IDC_CROSS));
            StartAnimTimer();
            UpdateToolbarVisibilityTarget(); RequestRepaint(); return;
        }

        if (currentTool == ToolType::Eraser) {
            isErasing = true; eraserUndoPushed = false;
            // Toolbar intentionally stays visible while erasing!
            ApplyEraserAt(x, y);
            return;
        }

        if (currentTool == ToolType::StepBadge) {
            Vec2 c = ClampToScreenshotArea(x, y);
            if ((GetKeyState(VK_SHIFT) & 0x8000) != 0) {
                nextStepNumber = 1;
                ShowToast(L"Step counter reset to 1", 0.85);
            }
            PushUndo();
            Shape b; b.id = nextShapeId++; b.seed = b.id * 2654435761u;
            b.type = ToolType::StepBadge; b.x1 = c.x; b.y1 = c.y; b.x2 = c.x; b.y2 = c.y;
            b.color = currentColor; b.fillColor = currentFillColor; b.hasCustomFillColor = currentHasCustomFillColor;
            b.strokeOpacity = currentStrokeOpacity; b.fillOpacity = currentFillOpacity; b.textBackdrop = currentTextBackdrop;
            b.fontSize = currentFontSize;
            b.stepNumber = nextStepNumber++;
            shapes.push_back(b);
            selectedShapeId = b.id; selectedIds.clear();
            RequestRepaint(); return;
        }

        if (currentTool == ToolType::Text) {
            Vec2 c = ClampToScreenshotArea(x, y);
            if (textStepCalloutMode) {
                if ((GetKeyState(VK_SHIFT) & 0x8000) != 0) {
                    nextStepNumber = 1;
                    ShowToast(L"Step counter reset to 1", 0.85);
                }
                PushUndo();
                Shape b; b.id = nextShapeId++; b.seed = b.id * 2654435761u;
                b.type = ToolType::StepBadge; b.x1 = c.x; b.y1 = c.y; b.x2 = c.x; b.y2 = c.y;
                b.color = currentColor; b.fillColor = currentFillColor; b.hasCustomFillColor = currentHasCustomFillColor;
                b.strokeOpacity = currentStrokeOpacity; b.fillOpacity = currentFillOpacity; b.fontSize = currentFontSize;
                b.textBackdrop = currentTextBackdrop;
                b.stepNumber = nextStepNumber++;
                shapes.push_back(b);
                selectedShapeId = b.id; selectedIds.clear();
                BeginInlineTextEdit(b.id);
                RequestRepaint(); return;
            }
            PushUndo();
            Shape t; t.id = nextShapeId++; t.seed = t.id * 2654435761u;
            t.type = ToolType::Text; t.x1 = c.x; t.y1 = c.y;
            t.color = currentColor; t.fillColor = currentFillColor; t.hasCustomFillColor = currentHasCustomFillColor; t.strokeWidth = currentStrokeWidth;
            t.strokeOpacity = currentStrokeOpacity; t.fillOpacity = currentFillOpacity;
            t.sketchy = currentSketchy; t.textBackdrop = currentTextBackdrop;
            t.fontSize = currentFontSize;
            shapes.push_back(t);
            selectedShapeId = t.id;
            BeginInlineTextEdit(t.id);
            RequestRepaint(); return;
        }

        if (currentTool == ToolType::Select) {
            if (mode == OverlayMode::FreezeCapture && !hasSelection) {
                DismissPreCaptureHint();
                selectingRegion = true; dragStart = { x, y };
                hasFreeformCrop = false; hasCircleCrop = (captureShape == CaptureShapeMode::Circle); freeformPoly.clear();
                if (captureShape == CaptureShapeMode::Freeform) freeformPoly.push_back({ x, y });
                cropRect = D2D1::RectF(x, y, x, y);
                hasSelection = (captureShape != CaptureShapeMode::Freeform);
                dimBadgeTarget = 1.0f; UpdateToolbarVisibilityTarget(); RequestRepaint(); return;
            }

            // Check 4 corner resize dots of active Lasso Group FIRST, then interior group drag!
            if (selectedIds.size() > 1) {
                D2D1_RECT_F gb = GetGroupSelectionBounds();
                D2D1_RECT_F padGb = D2D1::RectF(gb.left - 6, gb.top - 6, gb.right + 6, gb.bottom + 6);
                float hr = (kHandleRadius + 7.0f) * dpiScale;
                int gh = -1;
                if (Dist2D(x, y, padGb.left, padGb.top) <= hr) gh = 0;
                else if (Dist2D(x, y, padGb.right, padGb.bottom) <= hr) gh = 1;
                else if (Dist2D(x, y, padGb.right, padGb.top) <= hr) gh = 3;
                else if (Dist2D(x, y, padGb.left, padGb.bottom) <= hr) gh = 4;
                if (gh >= 0 || PointInRectF(x, y, D2D1::RectF(padGb.left - 6, padGb.top - 6, padGb.right + 6, padGb.bottom + 6))) {
                    PushUndo();
                    activeGroupHandle = gh;
                    dragOrigGroupBounds = gb;
                    isDraggingGroup = true; dragStart = { x, y };
                    dragOrigGroup.clear();
                    for (uint32_t id : selectedIds) {
                        if (Shape* ms = FindShapeById(id)) dragOrigGroup.push_back(*ms);
                    }
                    UpdateToolbarVisibilityTarget(); RequestRepaint(); return;
                }
            }

            uint32_t hit = FindTopShapeAt(x, y);
            if (hit != 0) {
                selectedShapeId = hit; selectedIds.clear(); activeShapeHandle = -1;
                isDraggingShape = true; isCloningDrag = IsModifierDown(VK_MENU); dragStart = { x, y };
                if (Shape* sel = FindShapeById(hit)) {
                    // Sync active style controls from selected shape so second color dot & opacity work immediately!
                    currentColor = sel->color;
                    currentFillColor = sel->fillColor;
                    currentHasCustomFillColor = sel->hasCustomFillColor;
                    currentStrokeWidth = sel->strokeWidth;
                    currentStrokeOpacity = sel->strokeOpacity;
                    currentFillOpacity = sel->fillOpacity;
                    currentStrokePattern = sel->strokePattern;
                    currentFillPattern = sel->fillPattern;
                    currentHideOutlineOnTint = sel->hideOutlineOnTint;
                    currentSketchy = sel->sketchy;
                    currentTextBackdrop = sel->textBackdrop;
                    currentFontSize = sel->fontSize;
                    if (sel->type == ToolType::Blur) { currentBlurMode = sel->blurMode; currentBlurIntensity = sel->blurIntensity; }
                    PushUndo();
                    if (isCloningDrag) {
                        Shape copy = *sel; copy.id = nextShapeId++; copy.seed = copy.id * 2654435761u;
                        copy.startBindId = copy.endBindId = 0;
                        shapes.push_back(copy); selectedShapeId = copy.id; dragOrigShape = copy;
                    } else dragOrigShape = *sel;
                }
                UpdateToolbarVisibilityTarget(); RequestRepaint(); return;
            }

            // Dragging empty canvas inside screenshot auto-converts Hand -> Lasso marquee (NEVER moves screenshot zone!)
            selectedShapeId = 0; selectedIds.clear();
            isLassoDragging = true; dragStart = { x, y };
            lassoRect = D2D1::RectF(x, y, x, y);
            UpdateToolbarVisibilityTarget(); RequestRepaint(); return;
        }

        // Start drawing a new vector shape (strictly clamped to screenshot area!)
        Vec2 c = ClampToScreenshotArea(x, y);
        selectedShapeId = 0; selectedIds.clear(); isDrawing = true;
        draftShape = Shape{};
        draftShape.id = nextShapeId++; draftShape.seed = draftShape.id * 2654435761u;
        draftShape.type = currentTool; draftShape.x1 = draftShape.x2 = c.x; draftShape.y1 = draftShape.y2 = c.y;
        draftShape.color = currentColor;
        draftShape.fillColor = currentFillColor;
        draftShape.hasCustomFillColor = currentHasCustomFillColor;
        draftShape.strokeWidth = currentStrokeWidth;
        draftShape.strokeOpacity = currentStrokeOpacity;
        draftShape.fillOpacity = currentFillOpacity; draftShape.strokePattern = currentStrokePattern;
        draftShape.fillPattern = currentFillPattern; draftShape.hideOutlineOnTint = currentHideOutlineOnTint; draftShape.sketchy = currentSketchy;
        interactionIntentActive = false; dragStart = { x, y };
        draftShape.arrowRouting = currentArrowRouting;
        draftShape.doubleEndedArrow = currentDoubleEndedArrow;
        draftShape.blurMode = currentBlurMode;
        draftShape.blurIntensity = currentBlurIntensity;
        draftShape.locked = (currentTool == ToolType::Blur) && blurLockDefault;

        if (currentTool == ToolType::Pen || currentTool == ToolType::Highlighter) { draftShape.points.push_back(c); ++draftShape.geomRevision; }
        else if (currentTool == ToolType::Arrow) {
            uint32_t bId = 0; AnchorSide side = AnchorSide::None; Vec2 sn{};
            if (FindSnapAnchor(c.x, c.y, draftShape.id, bId, side, sn, &draftShape.startRelX, &draftShape.startRelY)) {
                draftShape.startBindId = bId;
                draftShape.startAnchor = side;
                draftShape.x1 = sn.x;
                draftShape.y1 = sn.y;
            }
        }
        UpdateToolbarVisibilityTarget(); RequestRepaint();
    }

    void OnMouseMove(float x, float y) {
        lastMouse = { x, y };
        if (IsPreCaptureIdleEligible()) {
            if (Dist2D(x, y, preCaptureIdleLastPos.x, preCaptureIdleLastPos.y) >= 3.0f) {
                preCaptureIdleLastPos = { x, y };
                RefreshPreCaptureIdleTimer();
            }
        } else if (preCaptureIdleTimerArmed) {
            CancelPreCaptureIdleTimer();
        }
        if (mode == OverlayMode::ColorPicker || inlineColorSampling) { RequestRepaint(); return; }

        if (draggingSliderIdx >= 0 && draggingSliderIdx < static_cast<int>(flyoutItems.size())) {
            ApplySliderAt(flyoutItems[draggingSliderIdx], x);
            return;
        }
        // Horizontal drag-reordering of tools inside toolbar
        if (pressedButton >= 0 && draggingToolIdx >= 0) {
            if (!isReorderingToolbar && std::fabs(x - draggingToolStartX) >= 7.0f * dpiScale) isReorderingToolbar = true;
            if (isReorderingToolbar) {
                int hov = HitTestList(toolbarButtons, x, (toolbarRect.top + toolbarRect.bottom) * 0.5f);
                if (hov >= 0 && hov != draggingToolIdx &&
                    toolbarButtons[hov].action >= ButtonAction::ToolSelect && toolbarButtons[hov].action <= ButtonAction::ToolEraser) {
                    auto actToTool = [](ButtonAction a) {
                        switch (a) {
                            case ButtonAction::ToolLaser: return ToolType::Laser;
                            case ButtonAction::ToolRect: return ToolType::Rect;
                            case ButtonAction::ToolEllipse: return ToolType::Ellipse;
                            case ButtonAction::ToolDiamond: return ToolType::Diamond;
                            case ButtonAction::ToolArrow: return ToolType::Arrow;
                            case ButtonAction::ToolLine: return ToolType::Line;
                            case ButtonAction::ToolPen: return ToolType::Pen;
                            case ButtonAction::ToolHighlighter: return ToolType::Highlighter;
                            case ButtonAction::ToolText: return ToolType::Text;
                            case ButtonAction::ToolBlur: return ToolType::Blur;
                            case ButtonAction::ToolStepBadge: return ToolType::StepBadge;
                            case ButtonAction::ToolEraser: return ToolType::Eraser;
                            default: return ToolType::Select;
                        }
                    };
                    ToolType tA = actToTool(toolbarButtons[draggingToolIdx].action);
                    ToolType tB = actToTool(toolbarButtons[hov].action);
                    auto itA = std::find(toolOrder.begin(), toolOrder.end(), tA);
                    auto itB = std::find(toolOrder.begin(), toolOrder.end(), tB);
                    if (itA != toolOrder.end() && itB != toolOrder.end()) {
                        std::iter_swap(itA, itB);
                        draggingToolIdx = hov;
                        pressedButton = hov;
                        RequestRepaint();
                    }
                }
            }
            return;
        }
        if (pressedButton >= 0 || pressedPreBtn >= 0 || pressedFlyout >= 0) return;

        if (isTwoClickArrow) {
            Vec2 c = ClampToScreenshotArea(x, y);
            draftShape.x2 = c.x; draftShape.y2 = c.y;
            uint32_t bId = 0; AnchorSide side = AnchorSide::None; Vec2 sn{};
            if (FindSnapAnchor(c.x, c.y, draftShape.id, bId, side, sn, &draftShape.endRelX, &draftShape.endRelY)) {
                draftShape.endBindId = bId;
                draftShape.endAnchor = side;
                draftShape.x2 = sn.x;
                draftShape.y2 = sn.y;
            }
            else { draftShape.endBindId = 0; draftShape.endAnchor = AnchorSide::None; }
            RequestRepaint(); return;
        }

        if (isLaserDown) {
            Vec2 c = ClampToScreenshotArea(x, y);
            double now = g_clock.NowSec();
            if (laserTrail.empty() || Dist2D(laserTrail.back().x, laserTrail.back().y, c.x, c.y) >= 1.8f)
                laserTrail.push_back({ c.x, c.y, now });
            StartAnimTimer(); RequestRepaint(); return;
        }

        if (activeCropHandle != CropHandle::None) {
            float dx = x - dragStart.x, dy = y - dragStart.y;
            D2D1_RECT_F r = dragStartCrop;
            switch (activeCropHandle) {
                case CropHandle::NW: r.left += dx; r.top += dy; break;
                case CropHandle::N:  r.top += dy; break;
                case CropHandle::NE: r.right += dx; r.top += dy; break;
                case CropHandle::E:  r.right += dx; break;
                case CropHandle::SE: r.right += dx; r.bottom += dy; break;
                case CropHandle::S:  r.bottom += dy; break;
                case CropHandle::SW: r.left += dx; r.bottom += dy; break;
                case CropHandle::W:  r.left += dx; break;
                default: break;
            }
            cropRect = D2D1::RectF(
                std::clamp(std::min(r.left, r.right), 0.0f, static_cast<float>(vw)),
                std::clamp(std::min(r.top, r.bottom), 0.0f, static_cast<float>(vh)),
                std::clamp(std::max(r.left, r.right), 0.0f, static_cast<float>(vw)),
                std::clamp(std::max(r.top, r.bottom), 0.0f, static_cast<float>(vh)));
            isFullScreenToggled = false;
            RequestRepaint(); return;
        }

        if (selectingRegion) {
            float cx = std::clamp(x, 0.0f, static_cast<float>(vw)), cy = std::clamp(y, 0.0f, static_cast<float>(vh));
            if (captureShape == CaptureShapeMode::Freeform) {
                if (freeformPoly.empty() || Dist2D(freeformPoly.back().x, freeformPoly.back().y, cx, cy) >= 4.0f) freeformPoly.push_back({ cx, cy });
            } else {
                bool shift = IsModifierDown(VK_SHIFT);
                bool lockEqual = (captureShape == CaptureShapeMode::Circle) ? !shift : shift;
                if (lockEqual) {
                    float dx = cx - dragStart.x, dy = cy - dragStart.y;
                    float side = std::max(std::fabs(dx), std::fabs(dy));
                    float ex = std::clamp(dragStart.x + (dx >= 0.0f ? side : -side), 0.0f, static_cast<float>(vw));
                    float ey = std::clamp(dragStart.y + (dy >= 0.0f ? side : -side), 0.0f, static_cast<float>(vh));
                    float finalSide = std::min(std::fabs(ex - dragStart.x), std::fabs(ey - dragStart.y));
                    ex = dragStart.x + (dx >= 0.0f ? finalSide : -finalSide);
                    ey = dragStart.y + (dy >= 0.0f ? finalSide : -finalSide);
                    cropRect = D2D1::RectF(std::min(dragStart.x, ex), std::min(dragStart.y, ey), std::max(dragStart.x, ex), std::max(dragStart.y, ey));
                } else {
                    cropRect = D2D1::RectF(std::min(dragStart.x, cx), std::min(dragStart.y, cy), std::max(dragStart.x, cx), std::max(dragStart.y, cy));
                }
            }
            RequestRepaint(); return;
        }

        if (isLassoDragging) {
            Vec2 c = ClampToScreenshotArea(x, y);
            lassoRect = D2D1::RectF(std::min(dragStart.x, c.x), std::min(dragStart.y, c.y), std::max(dragStart.x, c.x), std::max(dragStart.y, c.y));
            RequestRepaint(); return;
        }

        if (showSettingsFlyout) {
            int hovFly = HitTestFlyout(x, y);
            if (hovFly != hoveredFlyout) { hoveredFlyout = hovFly; StartAnimTimer(); RequestRepaint(); }
            return;
        }
        // Auto-Erase glides directly without holding left-click (pauses safely over UI)
        bool overToolbarOrFlyout = PointInRectF(x, y, toolbarRect) || PointInRectF(x, y, flyoutRect) || PointInRectF(x, y, preCaptureRect);
        if (isErasing || (currentTool == ToolType::Eraser && autoEraseMode && hasSelection && !overToolbarOrFlyout && PointInRectF(x, y, cropRect))) {
            double now = g_clock.NowSec();
            // For Auto-Erase without click, start a fresh Undo snapshot whenever >= 0.35s elapsed since last hit!
            if (!isErasing && (now - lastAutoEraseHitSec) >= 0.35) eraserUndoPushed = false;
            bool erased = ApplyEraserAt(x, y);
            if (erased) lastAutoEraseHitSec = now;
            if (erased || (now - lastErasePaintSec) >= 0.016) {
                lastErasePaintSec = now;
                RequestRepaint();
            }
            if (isErasing) return;
        }

        if (isDraggingGroup && !dragOrigGroup.empty()) {
            Vec2 c = ClampToScreenshotArea(x, y);
            float dx = c.x - dragStart.x, dy = c.y - dragStart.y;
            if (!interactionIntentActive && (dx * dx + dy * dy) >= 25.0f) { interactionIntentActive = true; UpdateToolbarVisibilityTarget(); }
            if (activeGroupHandle >= 0) {
                // Excalidraw-style proportional group scaling around opposite anchor corner!
                float ow = std::max(12.0f, dragOrigGroupBounds.right - dragOrigGroupBounds.left);
                float oh = std::max(12.0f, dragOrigGroupBounds.bottom - dragOrigGroupBounds.top);
                float ax = (activeGroupHandle == 0 || activeGroupHandle == 4) ? dragOrigGroupBounds.right : dragOrigGroupBounds.left;
                float ay = (activeGroupHandle == 0 || activeGroupHandle == 3) ? dragOrigGroupBounds.bottom : dragOrigGroupBounds.top;
                float nw = (activeGroupHandle == 0 || activeGroupHandle == 4) ? (ax - c.x) : (c.x - ax);
                float nh = (activeGroupHandle == 0 || activeGroupHandle == 3) ? (ay - c.y) : (c.y - ay);
                float sx = std::clamp(nw / ow, 0.18f, 6.0f), sy = std::clamp(nh / oh, 0.18f, 6.0f);
                float uni = (sx + sy) * 0.5f;
                if (IsModifierDown(VK_SHIFT)) { sx = sy = uni; }
                for (const auto& orig : dragOrigGroup) {
                    if (Shape* s = FindShapeById(orig.id)) {
                        s->x1 = ax + (orig.x1 - ax) * sx; s->y1 = ay + (orig.y1 - ay) * sy;
                        s->x2 = ax + (orig.x2 - ax) * sx; s->y2 = ay + (orig.y2 - ay) * sy;
                        s->curveOffsetX = orig.curveOffsetX * sx; s->curveOffsetY = orig.curveOffsetY * sy;
                        if (s->type == ToolType::Text) s->fontSize = std::clamp(orig.fontSize * uni, 10.0f, 84.0f);
                        for (size_t i = 0; i < s->points.size() && i < orig.points.size(); ++i) {
                            s->points[i].x = ax + (orig.points[i].x - ax) * sx;
                            s->points[i].y = ay + (orig.points[i].y - ay) * sy;
                        }
                        if (!s->points.empty()) s->TouchGeometry(true);
                    }
                }
            } else {
                if (IsModifierDown(VK_SHIFT)) {
                    if (std::fabs(dx) >= std::fabs(dy)) dy = 0.0f; else dx = 0.0f;
                }
                for (const auto& orig : dragOrigGroup) {
                    if (Shape* s = FindShapeById(orig.id)) {
                        s->x1 = orig.x1 + dx; s->y1 = orig.y1 + dy;
                        s->x2 = orig.x2 + dx; s->y2 = orig.y2 + dy;
                        for (size_t i = 0; i < s->points.size() && i < orig.points.size(); ++i) {
                            s->points[i].x = orig.points[i].x + dx;
                            s->points[i].y = orig.points[i].y + dy;
                        }
                        if (!s->points.empty()) s->TouchGeometry(true);
                    }
                }
            }
            UpdateBoundArrows(); RequestRepaint(); return;
        }

        if (isDraggingShape && selectedShapeId != 0) {
            if (Shape* sel = FindShapeById(selectedShapeId)) {
                Vec2 c = ClampToScreenshotArea(x, y);
                float dx = c.x - dragStart.x, dy = c.y - dragStart.y;
                if (!interactionIntentActive && (dx * dx + dy * dy) >= 25.0f) { interactionIntentActive = true; UpdateToolbarVisibilityTarget(); }
                if (activeShapeHandle == -1 && IsModifierDown(VK_SHIFT)) {
                    if (std::fabs(dx) >= std::fabs(dy)) dy = 0.0f; else dx = 0.0f;
                }
                if (activeShapeHandle >= 0 && activeShapeHandle != 5 && (sel->type == ToolType::Text || sel->type == ToolType::Pen || sel->type == ToolType::Highlighter)) {
                    // Excalidraw-style smooth 4-corner proportional resize for Text (Plain & Filled), Pen, and Highlighter!
                    D2D1_RECT_F ob = dragOrigShape.GetBounds();
                    float ocx = (ob.left + ob.right) * 0.5f, ocy = (ob.top + ob.bottom) * 0.5f;
                    Vec2 lc = (sel->type == ToolType::Text && std::fabs(dragOrigShape.rotationDeg) > 0.05f)
                        ? RotatePoint(c.x, c.y, ocx, ocy, -dragOrigShape.rotationDeg) : c;
                    float ow = std::max(16.0f, ob.right - ob.left), oh = std::max(16.0f, ob.bottom - ob.top);
                    float ax = (activeShapeHandle == 0 || activeShapeHandle == 4) ? ob.right : ob.left;
                    float ay = (activeShapeHandle == 0 || activeShapeHandle == 3) ? ob.bottom : ob.top;
                    float nw = (activeShapeHandle == 0 || activeShapeHandle == 4) ? (ax - lc.x) : (lc.x - ax);
                    float nh = (activeShapeHandle == 0 || activeShapeHandle == 3) ? (ay - lc.y) : (lc.y - ay);
                    float sx = std::clamp(nw / ow, 0.25f, 5.0f), sy = std::clamp(nh / oh, 0.25f, 5.0f);
                    if (sel->type == ToolType::Text) {
                        float ratio = std::clamp(std::sqrt(std::max(0.06f, sx * sy)), 0.35f, 4.5f);
                        sel->fontSize = std::clamp(dragOrigShape.fontSize * ratio, 10.0f, 84.0f);
                        sel->x1 = ax + (dragOrigShape.x1 - ax) * ratio;
                        sel->y1 = ay + (dragOrigShape.y1 - ay) * ratio;
                        currentFontSize = sel->fontSize;
                        SaveCurrentToolStyle();
                    } else {
                        for (size_t i = 0; i < sel->points.size() && i < dragOrigShape.points.size(); ++i) {
                            sel->points[i].x = ax + (dragOrigShape.points[i].x - ax) * sx;
                            sel->points[i].y = ay + (dragOrigShape.points[i].y - ay) * sy;
                        }
                        if (!sel->points.empty()) sel->TouchGeometry(true);
                    }
                } else if (activeShapeHandle == 0) {
                    sel->x1 = dragOrigShape.x1 + dx; sel->y1 = dragOrigShape.y1 + dy;
                    if (sel->type == ToolType::Arrow) {
                        uint32_t bId = 0; AnchorSide side = AnchorSide::None; Vec2 sn{};
                        if (FindSnapAnchor(sel->x1, sel->y1, sel->id, bId, side, sn, &sel->startRelX, &sel->startRelY)) {
                            sel->startBindId = bId;
                            sel->startAnchor = side;
                            sel->x1 = sn.x;
                            sel->y1 = sn.y;
                        }
                        else { sel->startBindId = 0; sel->startAnchor = AnchorSide::None; }
                    }
                } else if (activeShapeHandle == 1) {
                    sel->x2 = dragOrigShape.x2 + dx; sel->y2 = dragOrigShape.y2 + dy;
                    if (sel->type == ToolType::Arrow) {
                        uint32_t bId = 0; AnchorSide side = AnchorSide::None; Vec2 sn{};
                        if (FindSnapAnchor(sel->x2, sel->y2, sel->id, bId, side, sn, &sel->endRelX, &sel->endRelY)) {
                            sel->endBindId = bId;
                            sel->endAnchor = side;
                            sel->x2 = sn.x;
                            sel->y2 = sn.y;
                        }
                        else { sel->endBindId = 0; sel->endAnchor = AnchorSide::None; }
                    }
                } else if (activeShapeHandle == 2) {
                    if (sel->arrowRouting == ArrowRouting::Elbow) {
                        // Constrain elbow midpoint drag to the middle segment's orthogonal axis so dot never detaches
                        if (VectorRenderer::IsElbowMidSegmentVertical(*sel)) {
                            sel->curveOffsetX = c.x - (sel->x1 + sel->x2) * 0.5f;
                            sel->curveOffsetY = 0.0f;
                        } else {
                            sel->curveOffsetX = 0.0f;
                            sel->curveOffsetY = c.y - (sel->y1 + sel->y2) * 0.5f;
                        }
                        sel->hasCustomCurve = true;
                    } else {
                        // Solve quadratic Bezier control point C = 2*M - 0.5*(P0 + P1) so curve passes directly under cursor!
                        float mx = (sel->x1 + sel->x2) * 0.5f, my = (sel->y1 + sel->y2) * 0.5f;
                        sel->curveOffsetX = 2.0f * (c.x - mx);
                        sel->curveOffsetY = 2.0f * (c.y - my);
                        sel->hasCustomCurve = true;
                        if (sel->arrowRouting == ArrowRouting::Straight) sel->arrowRouting = ArrowRouting::Curved;
                    }
                } else if (activeShapeHandle == 5) {
                    // Excalidraw-style smooth rotation around center (Shift snaps to 15-degree increments!)
                    D2D1_RECT_F rb = (sel->type == ToolType::Text) ? dragOrigShape.GetBounds() : dragOrigShape.NormalizedRect();
                    float cx = (rb.left + rb.right) * 0.5f, cy = (rb.top + rb.bottom) * 0.5f;
                    float deg = std::atan2(c.y - cy, c.x - cx) * (180.0f / kPi) + 90.0f;
                    while (deg > 180.0f) deg -= 360.0f;
                    while (deg <= -180.0f) deg += 360.0f;
                    if (IsModifierDown(VK_SHIFT)) deg = std::round(deg / 15.0f) * 15.0f;
                    sel->rotationDeg = deg;
                    wchar_t rbuf[32]{}; swprintf_s(rbuf, L"Rotate: %d°", static_cast<int>(std::round(deg)));
                    ShowToast(rbuf, 0.55);
                } else if (activeShapeHandle == 3) { sel->x2 = dragOrigShape.x2 + dx; sel->y1 = dragOrigShape.y1 + dy; }
                else if (activeShapeHandle == 4) { sel->x1 = dragOrigShape.x1 + dx; sel->y2 = dragOrigShape.y2 + dy; }
                else {
                    // Dragging an arrow's body detaches bindings cleanly so it never rubber-bands back
                    if (sel->type == ToolType::Arrow && (std::fabs(dx) > 1.0f || std::fabs(dy) > 1.0f)) {
                        sel->startBindId = 0; sel->startAnchor = AnchorSide::None;
                        sel->endBindId = 0; sel->endAnchor = AnchorSide::None;
                    }
                    hasSnapGuideX = hasSnapGuideY = false;
                    if (!IsModifierDown(VK_MENU)) {
                        D2D1_RECT_F ob = dragOrigShape.GetWorldBounds();
                        float sCx = (ob.left + ob.right) * 0.5f + dx, sCy = (ob.top + ob.bottom) * 0.5f + dy;
                        float sL = ob.left + dx, sR = ob.right + dx, sT = ob.top + dy, sB = ob.bottom + dy;
                        float bestDx = 5.5f, bestDy = 5.5f, snapDx = 0.0f, snapDy = 0.0f;
                        for (const auto& other : shapes) {
                            if (other.id == sel->id) continue;
                            D2D1_RECT_F b = other.GetWorldBounds();
                            float oCx = (b.left + b.right) * 0.5f, oCy = (b.top + b.bottom) * 0.5f;
                            float xs[] = { oCx - sCx, b.left - sL, b.right - sR };
                            float gx[] = { oCx, b.left, b.right };
                            for (int k = 0; k < 3; ++k) if (std::fabs(xs[k]) < bestDx) { bestDx = std::fabs(xs[k]); snapDx = xs[k]; snapGuideX = gx[k]; hasSnapGuideX = true; }
                            float ys[] = { oCy - sCy, b.top - sT, b.bottom - sB };
                            float gy[] = { oCy, b.top, b.bottom };
                            for (int k = 0; k < 3; ++k) if (std::fabs(ys[k]) < bestDy) { bestDy = std::fabs(ys[k]); snapDy = ys[k]; snapGuideY = gy[k]; hasSnapGuideY = true; }
                        }
                        if (hasSnapGuideX) dx += snapDx;
                        if (hasSnapGuideY) dy += snapDy;
                    }
                    sel->x1 = dragOrigShape.x1 + dx; sel->y1 = dragOrigShape.y1 + dy;
                    sel->x2 = dragOrigShape.x2 + dx; sel->y2 = dragOrigShape.y2 + dy;
                    for (size_t i = 0; i < sel->points.size(); ++i) {
                        sel->points[i].x = dragOrigShape.points[i].x + dx;
                        sel->points[i].y = dragOrigShape.points[i].y + dy;
                    }
                    if (!sel->points.empty()) sel->TouchGeometry(true);
                }
                UpdateBoundArrows(); RequestRepaint();
            }
            return;
        }

        if (isDrawing) {
            Vec2 c = ClampToScreenshotArea(x, y);
            if (!interactionIntentActive && Dist2D(dragStart.x, dragStart.y, c.x, c.y) >= 5.0f) {
                interactionIntentActive = true;
                UpdateToolbarVisibilityTarget();
            }
            D2D1_RECT_F prevDraftBounds = draftShape.GetBounds();
            D2D1_RECT_F dirtyRect = prevDraftBounds;
            if (draftShape.type == ToolType::Pen || draftShape.type == ToolType::Highlighter) {
                Vec2 lastPt = draftShape.points.back();
                if (Dist2D(lastPt.x, lastPt.y, c.x, c.y) >= 2.2f) {
                    draftShape.points.push_back(c);
                    ++draftShape.geomRevision;
                    dirtyRect = D2D1::RectF(std::min(lastPt.x, c.x), std::min(lastPt.y, c.y),
                                            std::max(lastPt.x, c.x), std::max(lastPt.y, c.y));
                } else {
                    return;
                }
            } else {
                float ex = c.x, ey = c.y;
                if (IsModifierDown(VK_SHIFT)) {
                    float dx = ex - draftShape.x1, dy = ey - draftShape.y1;
                    if (draftShape.type == ToolType::Rect || draftShape.type == ToolType::Ellipse || draftShape.type == ToolType::Diamond) {
                        float side = std::max(std::fabs(dx), std::fabs(dy));
                        ex = draftShape.x1 + (dx >= 0 ? side : -side);
                        ey = draftShape.y1 + (dy >= 0 ? side : -side);
                    } else if (draftShape.type == ToolType::Line || draftShape.type == ToolType::Arrow) {
                        float sn = std::round(std::atan2(dy, dx) / (kPi / 4.0f)) * (kPi / 4.0f);
                        float len = std::sqrt(dx * dx + dy * dy);
                        ex = draftShape.x1 + len * std::cos(sn); ey = draftShape.y1 + len * std::sin(sn);
                    }
                }
                if (draftShape.type == ToolType::Arrow) {
                    uint32_t bId = 0; AnchorSide side = AnchorSide::None; Vec2 sn{};
                    if (FindSnapAnchor(ex, ey, draftShape.id, bId, side, sn, &draftShape.endRelX, &draftShape.endRelY)) {
                        draftShape.endBindId = bId;
                        draftShape.endAnchor = side;
                        ex = sn.x;
                        ey = sn.y;
                    }
                    else { draftShape.endBindId = 0; draftShape.endAnchor = AnchorSide::None; }
                }
                draftShape.x2 = ex; draftShape.y2 = ey;
                D2D1_RECT_F curBounds = draftShape.GetBounds();
                dirtyRect = D2D1::RectF(std::min(prevDraftBounds.left, curBounds.left), std::min(prevDraftBounds.top, curBounds.top),
                                        std::max(prevDraftBounds.right, curBounds.right), std::max(prevDraftBounds.bottom, curBounds.bottom));
            }
            if (mode == OverlayMode::FreezeCapture && toolbarAnimAlpha <= 0.01f && !showColorFlyout && !showFillColorFlyout && !showSettingsFlyout) {
                float pad = (draftShape.type == ToolType::Highlighter) ? (std::max(14.0f, draftShape.strokeWidth * 4.2f) + 28.0f) : (draftShape.strokeWidth + 40.0f);
                RequestRepaintRect(dirtyRect, pad);
            } else {
                RequestRepaint();
            }
            return;
        }

        // Window mode hover highlight (both canvas hover and Window Picker list hover!)
        if (mode == OverlayMode::FreezeCapture && !hasSelection && captureShape == CaptureShapeMode::Window) {
            hasHoveredWindow = false; hoveredWindowHwnd = nullptr;
            int flyHov = HitTestFlyout(x, y);
            if (showWindowPicker && flyHov >= 0 && flyHov < static_cast<int>(windowSnaps.size())) {
                hoveredWindowRect = windowSnaps[flyHov].rect; hoveredWindowHwnd = windowSnaps[flyHov].hwnd; hasHoveredWindow = true;
            } else {
                for (const auto& ws : windowSnaps) {
                    if (PointInRectF(x, y, ws.rect)) { hoveredWindowRect = ws.rect; hoveredWindowHwnd = ws.hwnd; hasHoveredWindow = true; break; }
                }
            }
        }

        int hovBtn = HitTestList(toolbarButtons, x, y);
        int hovPre = HitTestList(preCaptureButtons, x, y);
        int hovFly = HitTestFlyout(x, y);

        // Lazy idle hover-out reset (2.5s idle outside cropRect, toolbarRect & flyoutRect — NEVER interrupts toolbar -> crop travel!)
        bool outsideIdleZone = g_settings.resetToolOnHoverOut && mode == OverlayMode::FreezeCapture && hasSelection &&
            recPhase == RecPhase::None && prePrimary == PreCapturePrimary::Screenshot &&
            currentTool != ToolType::Select && !IsActivelyInteracting() && !isEditingText &&
            !showColorFlyout && !showFillColorFlyout && !showSettingsFlyout && !showClearConfirm &&
            !PointInRectF(x, y, cropRect) && !PointInRectF(x, y, toolbarRect) && !PointInRectF(x, y, flyoutRect);
        if (outsideIdleZone && hwnd) {
            // Reset the 2.5s idle countdown on mouse movement so moving across the gap never misfires!
            SetTimer(hwnd, kTimerHoverOutReset, 2500, nullptr);
            hoverOutTimerArmed = true;
        } else {
            CancelHoverOutTimer();
        }
        float nextDim = IsCursorNearCropBorder(x, y) ? 1.0f : 0.0f;
        bool changed = (hovBtn != hoveredButton || hovPre != hoveredPreBtn || hovFly != hoveredFlyout || nextDim != dimBadgeTarget);
        hoveredButton = hovBtn; hoveredPreBtn = hovPre; hoveredFlyout = hovFly;
        if (hovBtn >= 0 && hovBtn < static_cast<int>(toolbarButtons.size())) {
            const auto& hb = toolbarButtons[hovBtn];
            if (!hb.isActive && !hb.isPrimary && hoverPillAlpha < 0.08f) {
                hoverPillX = hb.rect.left - toolbarRect.left;
                hoverPillW = hb.rect.right - hb.rect.left;
                hoverPillDanger = hb.isDanger;
            }
            StartAnimTimer();
        }
        if (hovPre >= 0 && hovPre < static_cast<int>(preCaptureButtons.size())) {
            const auto& pb = preCaptureButtons[hovPre];
            if (!pb.isActive && preHoverAlpha < 0.08f) {
                preHoverX = pb.rect.left;
                preHoverW = pb.rect.right - pb.rect.left;
                preHoverDanger = pb.isDanger;
            }
            StartAnimTimer();
        }
        if (nextDim != dimBadgeTarget) { dimBadgeTarget = nextDim; StartAnimTimer(); }
        if (changed) StartAnimTimer();
        // Gate idle full-screen repaints: only repaint on move when custom cursor/crosshair/window-hover/UI state actually needs it
        bool needCursorRepaint = (mode == OverlayMode::FreezeCapture && !hasSelection) ||
                                 currentTool != ToolType::Select;
        if (changed || needCursorRepaint) RequestRepaint();
    }

    void OnLButtonUp(float x, float y) {
        if (draggingSliderIdx >= 0) { draggingSliderIdx = -1; SafeReleaseCapture(); return; }
        if (pressedPreBtn >= 0) {
            int idx = pressedPreBtn; pressedPreBtn = -1; SafeReleaseCapture();
            if (HitTestList(preCaptureButtons, x, y) == idx && idx < static_cast<int>(preCaptureButtons.size())) ExecuteToolbarAction(preCaptureButtons[idx]);
            RequestRepaint(); return;
        }
        if (pressedFlyout >= 0) {
            int idx = pressedFlyout; pressedFlyout = -1; SafeReleaseCapture();
            if (HitTestFlyout(x, y) == idx && idx < static_cast<int>(flyoutItems.size())) ExecuteFlyoutAction(flyoutItems[idx], x);
            RequestRepaint(); return;
        }
        if (pressedButton >= 0) {
            int idx = pressedButton; bool wasReorder = isReorderingToolbar;
            pressedButton = -1; draggingToolIdx = -1; isReorderingToolbar = false; SafeReleaseCapture();
            if (!wasReorder && HitTestList(toolbarButtons, x, y) == idx && idx < static_cast<int>(toolbarButtons.size())) ExecuteToolbarAction(toolbarButtons[idx]);
            RequestRepaint(); return;
        }
        if (activeCropHandle != CropHandle::None) {
            activeCropHandle = CropHandle::None;
            if (ocrExtracting || ocrDelayPending || showOcrOverlay) InvalidateActiveOcrSession(true);
            dimBadgeTarget = IsCursorNearCropBorder(x, y) ? 1.0f : 0.0f;
            UpdateToolbarVisibilityTarget(); SafeReleaseCapture(); RequestRepaint(); return;
        }
        if (selectingRegion) {
            selectingRegion = false;
            if (prePrimary == PreCapturePrimary::ScreenRecording) {
                if ((cropRect.right - cropRect.left) < 10.0f || (cropRect.bottom - cropRect.top) < 10.0f) {
                    hasSelection = false;
                    SafeReleaseCapture();
                    ShowToast(L"Prefer a slightly bigger area to record", 1.6);
                    RequestRepaint();
                    return;
                }
                RecordPreCaptureHintCapture();
                SafeReleaseCapture(); EnterRecordingReady(); return;
            }
            if (captureShape == CaptureShapeMode::Freeform && freeformPoly.size() >= 3) {
                float minX = freeformPoly[0].x, maxX = minX, minY = freeformPoly[0].y, maxY = minY;
                for (const auto& p : freeformPoly) {
                    minX = std::min(minX, p.x);
                    maxX = std::max(maxX, p.x);
                    minY = std::min(minY, p.y);
                    maxY = std::max(maxY, p.y);
                }
                cropRect = D2D1::RectF(minX, minY, maxX, maxY);
                hasFreeformCrop = true; hasSelection = true;
            } else {
                if ((cropRect.right - cropRect.left) < 10.0f || (cropRect.bottom - cropRect.top) < 10.0f) {
                    hasSelection = false;
                    hasFreeformCrop = false;
                    hasCircleCrop = false;
                    freeformPoly.clear();
                    SafeReleaseCapture();
                    UpdateToolbarVisibilityTarget();
                    RefreshPreCaptureIdleTimer();
                    if (prePrimary == PreCapturePrimary::Ocr) {
                        ShowToast(L"Drag across text to extract (Esc to close)", 1.4);
                    } else {
                        ShowToast(L"Prefer a slightly bigger canvas", 1.5);
                    }
                    RequestRepaint();
                    return;
                }
                hasSelection = true;
            }
            RecordPreCaptureHintCapture();
            dimBadgeTarget = IsCursorNearCropBorder(x, y) ? 1.0f : 0.0f;
            UpdateToolbarVisibilityTarget(); SafeReleaseCapture();
            if (prePrimary == PreCapturePrimary::Ocr) ScheduleLazyOcr();
            RequestRepaint(); return;
        }
        if (isLassoDragging) {
            isLassoDragging = false;
            selectedIds.clear(); selectedShapeId = 0;
            for (const auto& s : shapes) {
                if (s.type == ToolType::Blur && s.locked) continue;
                bool covered = false;
                if (s.type == ToolType::Pen || s.type == ToolType::Highlighter) {
                    if (!s.points.empty()) {
                        size_t inside = 0;
                        for (const auto& pt : s.points) if (PointInRectF(pt.x, pt.y, lassoRect)) ++inside;
                        covered = (static_cast<float>(inside) / s.points.size()) >= 0.85f;
                    }
                } else if (s.type == ToolType::Line || s.type == ToolType::Arrow) {
                    int inside = 0, total = 0;
                    if (s.type == ToolType::Arrow && s.arrowRouting == ArrowRouting::Elbow) {
                        auto pts = VectorRenderer::ComputeElbowPoints(s);
                        for (size_t seg = 0; seg + 1 < pts.size(); ++seg) {
                            for (int k = 0; k <= 6; ++k) {
                                float u = k / 6.0f;
                                if (PointInRectF(pts[seg].x + (pts[seg + 1].x - pts[seg].x) * u, pts[seg].y + (pts[seg + 1].y - pts[seg].y) * u, lassoRect)) ++inside;
                                ++total;
                            }
                        }
                    } else if (s.type == ToolType::Arrow && (s.arrowRouting == ArrowRouting::Curved || s.hasCustomCurve)) {
                        Vec2 ctrl = VectorRenderer::ComputeCurveControl(s);
                        for (int k = 0; k <= 16; ++k) {
                            float t = k / 16.0f, omt = 1.0f - t;
                            float px = omt * omt * s.x1 + 2.0f * omt * t * ctrl.x + t * t * s.x2;
                            float py = omt * omt * s.y1 + 2.0f * omt * t * ctrl.y + t * t * s.y2;
                            if (PointInRectF(px, py, lassoRect)) ++inside;
                            ++total;
                        }
                    } else {
                        for (int k = 0; k <= 16; ++k) {
                            float u = k / 16.0f;
                            if (PointInRectF(s.x1 + (s.x2 - s.x1) * u, s.y1 + (s.y2 - s.y1) * u, lassoRect)) ++inside;
                            ++total;
                        }
                    }
                    covered = total > 0 && (static_cast<float>(inside) / total) >= 0.85f;
                } else {
                    covered = RectCoverageRatio(s.GetWorldBounds(), lassoRect) >= 0.65f;
                }
                if (covered) selectedIds.push_back(s.id);
            }
            if (selectedIds.size() == 1) selectedShapeId = selectedIds[0];
            UpdateToolbarVisibilityTarget(); SafeReleaseCapture(); RequestRepaint(); return;
        }
        if (isLaserDown) {
            isLaserDown = false;
            {
                LPCWSTR cid = ComputeCursorId();
                SetCursor(cid ? LoadCursorW(nullptr, cid) : nullptr);
            }
            UpdateToolbarVisibilityTarget();
            SafeReleaseCapture();
            return;
        }
        if (isErasing)   { isErasing = false; eraserUndoPushed = false; SafeReleaseCapture(); RequestRepaint(); return; }
        if (isDraggingGroup) {
            isDraggingGroup = false; activeGroupHandle = -1; interactionIntentActive = false; dragOrigGroup.clear();
            UpdateToolbarVisibilityTarget(); SafeReleaseCapture(); RequestRepaint(); return;
        }
        if (isDraggingShape) {
            isDraggingShape = false; interactionIntentActive = false; isCloningDrag = false; activeShapeHandle = -1;
            hasSnapGuideX = hasSnapGuideY = false;
            UpdateToolbarVisibilityTarget(); SafeReleaseCapture(); RequestRepaint(); return;
        }
        if (isDrawing) {
            isDrawing = false; interactionIntentActive = false;
            float minLen = (draftShape.type == ToolType::Arrow) ? 10.0f : 4.0f;
            bool valid = (draftShape.type == ToolType::Pen || draftShape.type == ToolType::Highlighter)
                ? draftShape.points.size() >= 2
                : Dist2D(draftShape.x1, draftShape.y1, draftShape.x2, draftShape.y2) >= minLen;
            if (valid) {
                PushUndo();
                draftShape.createdSec = g_clock.NowSec();
                draftShape.autoFade = (mode == OverlayMode::LivePresent) && liveAutoFade;
                bool keepSel = !(draftShape.type == ToolType::Blur && draftShape.locked);
                shapes.push_back(std::move(draftShape));
                selectedShapeId = keepSel ? shapes.back().id : 0;
                if (shapes.back().autoFade) StartAnimTimer();
            }
            UpdateToolbarVisibilityTarget(); SafeReleaseCapture(); RequestRepaint(); return;
        }
        SafeReleaseCapture();
    }

    void OnKeyDown(WPARAM vk) {
        if (mode == OverlayMode::ColorPicker || inlineColorSampling) {
            if (vk == '1') { pickerFormat = ColorFormat::Hex; RequestRepaint(); return; }
            if (vk == '2') { pickerFormat = ColorFormat::Rgb; RequestRepaint(); return; }
            if (vk == '3') { pickerFormat = ColorFormat::Hsl; RequestRepaint(); return; }
            if (inlineColorSampling) { inlineColorSampling = false; RequestRepaint(); return; }
            // Any other keystroke closes standalone Color Picker cleanly!
            Close(); return;
        }

        bool ctrl = IsModifierDown(VK_CONTROL), shift = IsModifierDown(VK_SHIFT), alt = IsModifierDown(VK_MENU);
        if (isEditingText) {
            if (vk == VK_ESCAPE && g_settings.escClosesAll) {
                isEditingText = false; editingTextId = 0; textSelectAll = false;
                SafeReleaseCapture(); Close(); return;
            }
            if (vk == VK_ESCAPE || (vk == VK_RETURN && !shift)) {
                AutoFitTextInsideCrop(editingTextId);
                isEditingText = false; editingTextId = 0; textSelectAll = false;
                PruneEmptyTextShapes(); RequestRepaint(); return;
            }
            Shape* t = FindShapeById(editingTextId);
            if (!t) { isEditingText = false; editingTextId = 0; return; }
            textCaretPos = std::min(textCaretPos, t->text.size());

            auto isWordChar = [](wchar_t c) {
                return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') || c == L'_';
            };
            auto prevWordPos = [&](size_t pos) {
                while (pos > 0 && !isWordChar(t->text[pos - 1])) --pos;
                while (pos > 0 && isWordChar(t->text[pos - 1])) --pos;
                return pos;
            };
            auto nextWordPos = [&](size_t pos) {
                size_t n = t->text.size();
                while (pos < n && isWordChar(t->text[pos])) ++pos;
                while (pos < n && !isWordChar(t->text[pos])) ++pos;
                return pos;
            };

            if (ctrl && vk == 'A') {
                textSelectAll = !t->text.empty();
                textCaretPos = t->text.size();
                RequestRepaint(); return;
            }
            if (ctrl && vk == 'C') {
                if (!t->text.empty()) {
                    CopyTextToClipboard(t->text);
                    ShowToast(L"Copied text", 0.9);
                }
                return;
            }
            if (ctrl && vk == 'X') {
                if (!t->text.empty()) {
                    PushTextUndo(t);
                    textLastActionWasTyping = false;
                    CopyTextToClipboard(t->text);
                    t->text.clear();
                    textCaretPos = 0;
                    textSelectAll = false;
                    ShowToast(L"Cut text", 0.9);
                    RequestRepaint();
                }
                return;
            }
            if (ctrl && (vk == 'Z' || vk == 'Y')) {
                bool isRedo = (vk == 'Y') || (vk == 'Z' && shift);
                textSelectAll = false;
                textLastActionWasTyping = false;
                if (isRedo) {
                    if (!textRedoStack.empty()) {
                        textUndoStack.push_back({ t->text, std::min(textCaretPos, t->text.size()) });
                        auto snap = std::move(textRedoStack.back());
                        textRedoStack.pop_back();
                        t->text = std::move(snap.text);
                        textCaretPos = std::min(snap.caret, t->text.size());
                        RequestRepaint();
                    }
                } else if (!textUndoStack.empty()) {
                    textRedoStack.push_back({ t->text, std::min(textCaretPos, t->text.size()) });
                    auto snap = std::move(textUndoStack.back());
                    textUndoStack.pop_back();
                    t->text = std::move(snap.text);
                    textCaretPos = std::min(snap.caret, t->text.size());
                    RequestRepaint();
                }
                return;
            }
            if (ctrl && vk == 'V') {
                if (OpenClipboardWithRetry()) {
                    if (HANDLE hData = GetClipboardData(CF_UNICODETEXT)) {
                        if (const wchar_t* clip = static_cast<const wchar_t*>(GlobalLock(hData))) {
                            std::wstring paste;
                            for (size_t i = 0; clip[i] && paste.size() < 512; ++i) {
                                if (clip[i] == L'\r') continue;
                                if (clip[i] >= 32 || clip[i] == L'\n') paste.push_back(clip[i]);
                            }
                            GlobalUnlock(hData);
                            if (!paste.empty()) {
                                PushTextUndo(t);
                                textLastActionWasTyping = false;
                                if (textSelectAll) { t->text.clear(); textCaretPos = 0; textSelectAll = false; }
                                t->text.insert(textCaretPos, paste);
                                textCaretPos += paste.size();
                                RequestRepaint();
                            }
                        }
                    }
                    CloseClipboard();
                }
                return;
            }
            if (vk == VK_RETURN && shift) {
                PushTextUndo(t);
                textLastActionWasTyping = false;
                if (textSelectAll) { t->text.clear(); textCaretPos = 0; textSelectAll = false; }
                t->text.insert(textCaretPos, 1, L'\n');
                ++textCaretPos;
                RequestRepaint(); return;
            }
            if (vk == VK_LEFT) {
                if (textSelectAll) { textCaretPos = 0; textSelectAll = false; }
                else if (textCaretPos > 0) textCaretPos = ctrl ? prevWordPos(textCaretPos) : (textCaretPos - 1);
                RequestRepaint(); return;
            }
            if (vk == VK_RIGHT) {
                if (textSelectAll) { textCaretPos = t->text.size(); textSelectAll = false; }
                else if (textCaretPos < t->text.size()) textCaretPos = ctrl ? nextWordPos(textCaretPos) : (textCaretPos + 1);
                RequestRepaint(); return;
            }
            if (vk == VK_HOME) {
                textSelectAll = false;
                if (ctrl) textCaretPos = 0;
                else {
                    size_t nl = (textCaretPos > 0) ? t->text.rfind(L'\n', textCaretPos - 1) : std::wstring::npos;
                    textCaretPos = (nl == std::wstring::npos) ? 0 : (nl + 1);
                }
                RequestRepaint(); return;
            }
            if (vk == VK_END) {
                textSelectAll = false;
                if (ctrl) textCaretPos = t->text.size();
                else {
                    size_t nl = t->text.find(L'\n', textCaretPos);
                    textCaretPos = (nl == std::wstring::npos) ? t->text.size() : nl;
                }
                RequestRepaint(); return;
            }
            if (vk == VK_UP || vk == VK_DOWN) {
                textSelectAll = false;
                size_t lineStart = (textCaretPos > 0) ? t->text.rfind(L'\n', textCaretPos - 1) : std::wstring::npos;
                lineStart = (lineStart == std::wstring::npos) ? 0 : (lineStart + 1);
                size_t col = textCaretPos - lineStart;
                if (vk == VK_UP) {
                    if (lineStart > 0) {
                        size_t prevEnd = lineStart - 1;
                        size_t prevStart = (prevEnd > 0) ? t->text.rfind(L'\n', prevEnd - 1) : std::wstring::npos;
                        prevStart = (prevStart == std::wstring::npos) ? 0 : (prevStart + 1);
                        textCaretPos = std::min(prevEnd, prevStart + col);
                    } else textCaretPos = 0;
                } else {
                    size_t nextNl = t->text.find(L'\n', textCaretPos);
                    if (nextNl != std::wstring::npos) {
                        size_t nextStart = nextNl + 1;
                        size_t nextEnd = t->text.find(L'\n', nextStart);
                        if (nextEnd == std::wstring::npos) nextEnd = t->text.size();
                        textCaretPos = std::min(nextEnd, nextStart + col);
                    } else textCaretPos = t->text.size();
                }
                RequestRepaint(); return;
            }
            if (vk == VK_BACK) {
                if (textSelectAll || textCaretPos > 0) {
                    PushTextUndo(t);
                    textLastActionWasTyping = false;
                }
                if (textSelectAll) { t->text.clear(); textCaretPos = 0; textSelectAll = false; RequestRepaint(); return; }
                if (textCaretPos > 0) {
                    size_t delFrom = ctrl ? prevWordPos(textCaretPos) : (textCaretPos - 1);
                    t->text.erase(delFrom, textCaretPos - delFrom);
                    textCaretPos = delFrom;
                    RequestRepaint();
                }
                return;
            }
            if (vk == VK_DELETE) {
                if (textSelectAll || textCaretPos < t->text.size()) {
                    PushTextUndo(t);
                    textLastActionWasTyping = false;
                }
                if (textSelectAll) { t->text.clear(); textCaretPos = 0; textSelectAll = false; RequestRepaint(); return; }
                if (textCaretPos < t->text.size()) {
                    size_t delTo = ctrl ? nextWordPos(textCaretPos) : (textCaretPos + 1);
                    t->text.erase(textCaretPos, delTo - textCaretPos);
                    RequestRepaint();
                }
                return;
            }
            return;
        }

        RefreshPreCaptureIdleTimer();
        if (vk == VK_ESCAPE) {
            if (g_settings.escClosesAll) {
                SafeReleaseCapture(); Close(); return;
            }
            if (isDrawing) {
                isDrawing = false; interactionIntentActive = false;
                SafeReleaseCapture(); UpdateToolbarVisibilityTarget(); RequestRepaint();
                return;
            }
            if (isDraggingShape) {
                if (isCloningDrag && !shapes.empty() && shapes.back().id == selectedShapeId) {
                    shapes.pop_back(); selectedShapeId = 0;
                } else if (Shape* sel = FindShapeById(selectedShapeId)) {
                    *sel = dragOrigShape;
                }
                if (!undoStack.empty()) {
                    size_t popped = undoStack.back().approxBytes;
                    undoTotalBytes = (undoTotalBytes > popped) ? (undoTotalBytes - popped) : 0;
                    undoStack.pop_back();
                }
                isDraggingShape = false; isCloningDrag = false; activeShapeHandle = -1;
                interactionIntentActive = false; hasSnapGuideX = hasSnapGuideY = false;
                UpdateBoundArrows(); SafeReleaseCapture(); UpdateToolbarVisibilityTarget(); RequestRepaint();
                return;
            }
            if (isDraggingGroup) {
                for (const auto& orig : dragOrigGroup) {
                    if (Shape* s = FindShapeById(orig.id)) *s = orig;
                }
                if (!undoStack.empty()) {
                    size_t popped = undoStack.back().approxBytes;
                    undoTotalBytes = (undoTotalBytes > popped) ? (undoTotalBytes - popped) : 0;
                    undoStack.pop_back();
                }
                isDraggingGroup = false; activeGroupHandle = -1; interactionIntentActive = false; dragOrigGroup.clear();
                UpdateBoundArrows(); SafeReleaseCapture(); UpdateToolbarVisibilityTarget(); RequestRepaint();
                return;
            }
            if (activeCropHandle != CropHandle::None) {
                cropRect = dragStartCrop; activeCropHandle = CropHandle::None;
                SafeReleaseCapture(); UpdateToolbarVisibilityTarget(); RequestRepaint();
                return;
            }
            if (isLassoDragging) {
                isLassoDragging = false; SafeReleaseCapture(); UpdateToolbarVisibilityTarget(); RequestRepaint();
                return;
            }
            if (isTwoClickArrow) { isTwoClickArrow = false; RequestRepaint(); }
            else if (showColorFlyout || showFillColorFlyout || showCustomSpectrum || showSettingsFlyout || showClearConfirm || showWindowPicker) {
                showColorFlyout = showFillColorFlyout = showCustomSpectrum = showSettingsFlyout = showClearConfirm = showWindowPicker = false;
                RefreshPreCaptureIdleTimer();
                RequestRepaint();
            } else if (focusedToolbarBtn >= 0) {
                focusedToolbarBtn = -1;
                StartAnimTimer();
                RequestRepaint();
            } else if (showOcrOverlay) {
                showOcrOverlay = false;
                RequestRepaint();
            } else if (selectedShapeId != 0 || !selectedIds.empty()) {
                selectedShapeId = 0;
                selectedIds.clear();
                RequestRepaint();
            }
            else Close();
            return;
        }
        // State-aware gate: modal Settings lock, Pre-Capture (no selection yet), and active Recording block annotation/export shortcuts
        if (showSettingsFlyout) return;
        if ((mode == OverlayMode::FreezeCapture && !hasSelection) || recPhase != RecPhase::None) return;

        // Keyboard a11y traversal for toolbar buttons (F6 enters/cycles, Left|Right navigate, Enter|Space activate)
        if (vk == VK_F6 && !ctrl && !alt && !toolbarButtons.empty()) {
            if (toolbarManualHide) { toolbarManualHide = false; UpdateToolbarVisibilityTarget(); }
            int n = static_cast<int>(toolbarButtons.size());
            int step = shift ? -1 : 1;
            int idx = (focusedToolbarBtn < 0) ? (shift ? n - 1 : 0) : ((focusedToolbarBtn + step + n) % n);
            for (int tries = 0; tries < n; ++tries) {
                if (toolbarButtons[idx].alphaScale >= 0.35f) break;
                idx = (idx + step + n) % n;
            }
            focusedToolbarBtn = idx;
            StartAnimTimer();
            RequestRepaint();
            return;
        }
        if (focusedToolbarBtn >= 0 && !ctrl && !alt && !toolbarButtons.empty()) {
            if (vk == VK_LEFT || vk == VK_RIGHT) {
                int n = static_cast<int>(toolbarButtons.size());
                int step = (vk == VK_LEFT) ? -1 : 1;
                int idx = (focusedToolbarBtn + step + n) % n;
                for (int tries = 0; tries < n; ++tries) {
                    if (toolbarButtons[idx].alphaScale >= 0.35f) break;
                    idx = (idx + step + n) % n;
                }
                focusedToolbarBtn = idx;
                StartAnimTimer();
                RequestRepaint();
                return;
            }
            if (vk == VK_RETURN || vk == VK_SPACE) {
                int idx = focusedToolbarBtn;
                focusedToolbarBtn = -1;
                if (idx >= 0 && idx < static_cast<int>(toolbarButtons.size()))
                    ExecuteToolbarAction(toolbarButtons[idx]);
                return;
            }
        }

        // Toolbar toggle shortcut (Tab) active ONLY while an active screenshot selection or live overlay is open
        if (vk == VK_TAB && !ctrl && !alt) {
            focusedToolbarBtn = -1;
            toolbarManualHide = !toolbarManualHide;
            UpdateToolbarVisibilityTarget();
            return;
        }
        if (ctrl && vk == 'C') { ExportCapture(true, false, shift); return; }
        if (ctrl && vk == 'S') { ExportCapture(g_settings.copyOnSave, true, false); return; }
        if (ctrl && vk == 'P' && mode == OverlayMode::FreezeCapture) { PinCropToScreen(); return; }
        if (ctrl && vk == 'Z') { if (shift) Redo(); else Undo(); return; }
        if (ctrl && vk == 'Y') { Redo(); return; }
        // Z-Order Layering: Ctrl+[ sends backward, Ctrl+] brings forward
        if (ctrl && (vk == VK_OEM_4 || vk == VK_OEM_6) && selectedShapeId != 0) {
            for (size_t i = 0; i < shapes.size(); ++i) {
                if (shapes[i].id == selectedShapeId) {
                    if (vk == VK_OEM_4 && i > 0) {
                        PushUndo(); std::swap(shapes[i], shapes[i - 1]); ShowToast(L"Sent Backward", 0.7); RequestRepaint();
                    } else if (vk == VK_OEM_6 && i + 1 < shapes.size()) {
                        PushUndo(); std::swap(shapes[i], shapes[i + 1]); ShowToast(L"Brought Forward", 0.7); RequestRepaint();
                    }
                    break;
                }
            }
            return;
        }
        if (ctrl && vk == 'D' && (selectedShapeId != 0 || !selectedIds.empty())) {
            if (selectedIds.size() > 1) {
                PushUndo();
                std::vector<uint32_t> newGroup;
                newGroup.reserve(selectedIds.size());
                for (uint32_t id : selectedIds) {
                    if (Shape* sel = FindShapeById(id)) {
                        Shape copy = *sel; copy.id = nextShapeId++; copy.seed = copy.id * 2654435761u;
                        copy.x1 += 18; copy.y1 += 18; copy.x2 += 18; copy.y2 += 18;
                        for (auto& p : copy.points) { p.x += 18; p.y += 18; } if (!copy.points.empty()) copy.TouchGeometry(true);
                        copy.startBindId = copy.endBindId = 0; copy.startAnchor = copy.endAnchor = AnchorSide::None;
                        shapes.push_back(copy);
                        newGroup.push_back(copy.id);
                    }
                }
                selectedIds = std::move(newGroup);
                selectedShapeId = (selectedIds.size() == 1) ? selectedIds[0] : 0;
                RequestRepaint();
            } else if (Shape* sel = FindShapeById(selectedShapeId)) {
                PushUndo(); Shape copy = *sel; copy.id = nextShapeId++; copy.seed = copy.id * 2654435761u;
                copy.x1 += 18; copy.y1 += 18; copy.x2 += 18; copy.y2 += 18;
                for (auto& p : copy.points) { p.x += 18; p.y += 18; } if (!copy.points.empty()) copy.TouchGeometry(true);
                copy.startBindId = copy.endBindId = 0; copy.startAnchor = copy.endAnchor = AnchorSide::None;
                shapes.push_back(copy); selectedShapeId = copy.id; RequestRepaint();
            }
            return;
        }
        if (alt && vk >= '1' && vk <= '8') {
            currentColor = kPalette[vk - '1'].color; ApplyStyleToSelected();
            ShowToast(kPalette[vk - '1'].name, 0.8); RequestRepaint(); return;
        }
        if (ctrl || alt) return;

        // Press Enter on any selected Rect/Ellipse/Arrow/Line/Text to add or edit its label (Excalidraw style!)
        if (vk == VK_RETURN && selectedShapeId != 0) {
            if (Shape* s = FindShapeById(selectedShapeId)) {
                if (s->type == ToolType::Text || s->type == ToolType::StepBadge || s->type == ToolType::Rect || s->type == ToolType::Ellipse || s->type == ToolType::Diamond || s->type == ToolType::Arrow || s->type == ToolType::Line) {
                    BeginInlineTextEdit(s->id); RequestRepaint(); return;
                }
            }
        }

        // Arrow-key micro-nudging: 1px precision (Shift = 10px) for selected shape or Lasso group
        if ((vk == VK_LEFT || vk == VK_RIGHT || vk == VK_UP || vk == VK_DOWN) && (selectedShapeId != 0 || !selectedIds.empty())) {
            float step = shift ? 10.0f : 1.0f;
            float ndx = (vk == VK_LEFT) ? -step : ((vk == VK_RIGHT) ? step : 0.0f);
            float ndy = (vk == VK_UP)   ? -step : ((vk == VK_DOWN)  ? step : 0.0f);
            PushUndo();
            auto nudgeOne = [&](Shape* s) {
                if (!s) return;
                s->x1 += ndx; s->y1 += ndy; s->x2 += ndx; s->y2 += ndy;
                for (auto& pt : s->points) { pt.x += ndx; pt.y += ndy; }
            };
            if (selectedIds.size() > 1) { for (uint32_t id : selectedIds) nudgeOne(FindShapeById(id)); }
            else nudgeOne(FindShapeById(selectedShapeId));
            UpdateBoundArrows(); RequestRepaint(); return;
        }
        if ((vk == VK_DELETE || vk == VK_BACK) && (selectedShapeId != 0 || !selectedIds.empty())) {
            PushUndo();
            shapes.erase(std::remove_if(shapes.begin(), shapes.end(), [&](const Shape& s) {
                if (s.id == selectedShapeId) return true;
                return std::find(selectedIds.begin(), selectedIds.end(), s.id) != selectedIds.end();
            }), shapes.end());
            selectedShapeId = 0; selectedIds.clear(); UpdateBoundArrows(); RequestRepaint(); return;
        }

        switch (vk) {
            case '1': case 'V': SelectTool(ToolType::Select); break;
            case '0': case 'Q': SelectTool(ToolType::Laser); break;
            case '2': case 'R': SelectTool(ToolType::Rect); break;
            case '3': case 'O': SelectTool(ToolType::Ellipse); break;
            case 'D': SelectTool(ToolType::Diamond); break;
            case '4': case 'A': SelectTool(ToolType::Arrow); break;
            case '5': case 'L': SelectTool(ToolType::Line); break;
            case '6': case 'P': SelectTool(ToolType::Pen); break;
            case '7': case 'H': SelectTool(ToolType::Highlighter); break;
            case '8': case 'T': if (mode == OverlayMode::FreezeCapture) SelectTool(ToolType::Text); break;
            case 'B': if (mode == OverlayMode::FreezeCapture) SelectTool(ToolType::Blur); break;
            case 'N': textStepCalloutMode = true; if (mode == OverlayMode::FreezeCapture) SelectTool(ToolType::Text); else SelectTool(ToolType::StepBadge); break;
            case '9': case 'E': SelectTool(ToolType::Eraser); break;
            case 'G':
                if (mode == OverlayMode::LivePresent) {
                    liveAutoFade = !liveAutoFade; ShowToast(liveAutoFade ? L"Auto-Fade: On" : L"Auto-Fade: Off", 0.9); RequestRepaint();
                }
                break;
            case VK_OEM_4:
                currentStrokeWidth = std::max(1.0f, currentStrokeWidth - 1.0f);
                SaveCurrentToolStyle();
                ApplyStyleToSelected();
                RequestRepaint();
                break;
            case VK_OEM_6:
                currentStrokeWidth = std::min(12.0f, currentStrokeWidth + 1.0f);
                SaveCurrentToolStyle();
                ApplyStyleToSelected();
                RequestRepaint();
                break;
        }
    }

    void OnChar(wchar_t ch) {
        if (!isEditingText || ch < 32 || ch == 0x7F) return;
        if (Shape* t = FindShapeById(editingTextId)) {
            if (!textLastActionWasTyping || ch == L' ' || textSelectAll) {
                PushTextUndo(t);
            }
            textLastActionWasTyping = (ch != L' ');
            if (textSelectAll) { t->text.clear(); textCaretPos = 0; textSelectAll = false; }
            textCaretPos = std::min(textCaretPos, t->text.size());
            t->text.insert(textCaretPos, 1, ch);
            ++textCaretPos;
            RequestRepaint();
        }
    }

    void OnMouseWheel(short delta) {
        if (mode == OverlayMode::ColorPicker || inlineColorSampling) {
            pickerFormat = static_cast<ColorFormat>((static_cast<int>(pickerFormat) + (delta > 0 ? 1 : 2)) % 3);
            RequestRepaint(); return;
        }
        // Dedicated scroll-wheel intensity control when Blur tool or Blur shape is active (zero leaking!)
        bool blurActive = (currentTool == ToolType::Blur);
        if (!blurActive && selectedShapeId != 0) {
            if (Shape* sel = FindShapeById(selectedShapeId)) blurActive = (sel->type == ToolType::Blur);
        }
        if (blurActive) {
            if (delta > 0) currentBlurIntensity = std::min(10, currentBlurIntensity + 1);
            else if (delta < 0) currentBlurIntensity = std::max(1, currentBlurIntensity - 1);
            SaveCurrentToolStyle();
            ApplyStyleToSelected();
            wchar_t buf[40]{}; swprintf_s(buf, L"%s Intensity: %d", currentBlurMode == BlurMode::Gaussian ? L"Gaussian" : L"Mosaic", currentBlurIntensity);
            ShowToast(buf, 0.75); RequestRepaint();
            return;
        }
        if (IsModifierDown(VK_CONTROL)) {
            ToolType opTool = currentTool;
            FillPattern opFill = currentFillPattern;
            bool opBackdrop = currentTextBackdrop;
            if (opTool == ToolType::Select && selectedShapeId != 0) {
                if (const Shape* sel = FindShapeById(selectedShapeId)) {
                    opTool = sel->type; opFill = sel->fillPattern; opBackdrop = sel->textBackdrop;
                }
            }
            bool applicable = (opTool == ToolType::Rect || opTool == ToolType::Ellipse || opTool == ToolType::Diamond ||
                               opTool == ToolType::Arrow || opTool == ToolType::Line || opTool == ToolType::Pen ||
                               opTool == ToolType::Highlighter || opTool == ToolType::Text || opTool == ToolType::StepBadge);
            if (!applicable) return;
            bool adjustFill = ((opTool == ToolType::Rect || opTool == ToolType::Ellipse || opTool == ToolType::Diamond) && opFill != FillPattern::None) ||
                              ((opTool == ToolType::Text || opTool == ToolType::StepBadge) && opBackdrop);
            float step = (delta > 0) ? 0.05f : -0.05f;
            wchar_t buf[40]{};
            if (adjustFill) {
                currentFillOpacity = std::clamp(currentFillOpacity + step, 0.10f, 0.95f);
                swprintf_s(buf, L"Fill Opacity: %d%%", static_cast<int>(std::round(currentFillOpacity * 100.0f)));
            } else {
                currentStrokeOpacity = std::clamp(currentStrokeOpacity + step, 0.15f, 1.00f);
                swprintf_s(buf, L"Opacity: %d%%", static_cast<int>(std::round(currentStrokeOpacity * 100.0f)));
            }
            SaveCurrentToolStyle();
            ApplyStyleToSelected();
            ShowToast(buf, 0.75); RequestRepaint();
            return;
        }
        if (delta > 0) currentStrokeWidth = std::min(12.0f, currentStrokeWidth + 1.0f);
        else if (delta < 0) currentStrokeWidth = std::max(1.0f, currentStrokeWidth - 1.0f);
        SaveCurrentToolStyle();
        ApplyStyleToSelected();
        wchar_t buf[32]{}; swprintf_s(buf, L"Stroke: %d px", static_cast<int>(currentStrokeWidth));
        ShowToast(buf, 0.7); RequestRepaint();
    }

    void OnTimer(UINT_PTR id) {
        if (id == kTimerAnim) {
            double now = g_clock.NowSec();
            float dt = std::clamp(static_cast<float>(now - lastAnimSec), 0.001f, 0.05f);
            lastAnimSec = now;

            float slotStep = dt / (lowTier ? 0.14f : 0.20f);
            if (fillColorSlotT < fillColorSlotTarget) fillColorSlotT = std::min(fillColorSlotTarget, fillColorSlotT + slotStep);
            else if (fillColorSlotT > fillColorSlotTarget) fillColorSlotT = std::max(fillColorSlotTarget, fillColorSlotT - slotStep);
            fillColorSlotAlpha = MotionClock::EaseInOutCubic(fillColorSlotT);

            float expTarget = toolbarExpanded ? 1.0f : 0.0f;
            float expStep = dt / (lowTier ? 0.16f : 0.22f);
            if (expandSlotT < expTarget) expandSlotT = std::min(expTarget, expandSlotT + expStep);
            else if (expandSlotT > expTarget) expandSlotT = std::max(expTarget, expandSlotT - expStep);
            expandSlotAlpha = MotionClock::EaseInOutCubic(expandSlotT);

            // Keep target rects current after advancing slot widths so pills & flyouts track exact positions
            RebuildLayout();
            layoutFreshThisFrame = true;

            float step = dt / (lowTier ? 0.14f : 0.18f);
            if (toolbarAnimT < toolbarTargetAlpha) toolbarAnimT = std::min(toolbarTargetAlpha, toolbarAnimT + step);
            else if (toolbarAnimT > toolbarTargetAlpha) toolbarAnimT = std::max(toolbarTargetAlpha, toolbarAnimT - step);
            toolbarAnimAlpha = MotionClock::EaseInOutCubic(toolbarAnimT);

            float targetW = toolbarRect.right - toolbarRect.left;
            if (targetW > 1.0f) {
                float kw = 1.0f - std::exp(-dt * 16.0f);
                toolbarVisualW += (targetW - toolbarVisualW) * kw;
                if (std::fabs(targetW - toolbarVisualW) <= 0.35f) toolbarVisualW = targetW;
            }

            float dimStep = dt / (lowTier ? 0.12f : 0.16f);
            if (dimBadgeT < dimBadgeTarget) dimBadgeT = std::min(dimBadgeTarget, dimBadgeT + dimStep);
            else if (dimBadgeT > dimBadgeTarget) dimBadgeT = std::max(dimBadgeTarget, dimBadgeT - dimStep);
            dimBadgeAlpha = MotionClock::EaseInOutCubic(dimBadgeT);

            float kHover = 1.0f - std::exp(-dt * 24.0f);
            if (currentTool == ToolType::Eraser && autoEraseMode) {
                eraserSpinAngle = std::fmod(eraserSpinAngle + dt * 95.0f, 360.0f);
            }
            if (ocrExtracting || ocrDelayPending) ocrAnimPhase += dt;
            float hintTarget = IsPreCaptureHintAnimActive() ? 1.0f : 0.0f;
            float hintStep = dt / (hintTarget > preHintFadeAlpha ? 0.18f : 0.14f);
            if (preHintFadeAlpha < hintTarget) preHintFadeAlpha = std::min(hintTarget, preHintFadeAlpha + hintStep);
            else if (preHintFadeAlpha > hintTarget) preHintFadeAlpha = std::max(hintTarget, preHintFadeAlpha - hintStep);
            if (recPhase == RecPhase::Countdown) {
                double el = now - recCountdownStartSec;
                if (el >= 3.0) { BeginActiveNativeRecording(); return; }
                recCountdownVal = std::max(1, 3 - static_cast<int>(el));
            }
            bool wantHover = false;
            if (hoveredButton >= 0 && hoveredButton < static_cast<int>(toolbarButtons.size())) {
                const auto& hb = toolbarButtons[hoveredButton];
                if (!hb.isActive && !hb.isPrimary && hb.alphaScale >= 0.35f) {
                    wantHover = true;
                    float targetRelX = hb.rect.left - toolbarRect.left;
                    float targetW = hb.rect.right - hb.rect.left;
                    if (hoverPillW < 1.0f) { hoverPillX = targetRelX; hoverPillW = targetW; }
                    else {
                        hoverPillX += (targetRelX - hoverPillX) * kHover;
                        hoverPillW += (targetW - hoverPillW) * kHover;
                    }
                    if (std::fabs(targetRelX - hoverPillX) <= 0.35f) hoverPillX = targetRelX;
                    if (std::fabs(targetW - hoverPillW) <= 0.35f) hoverPillW = targetW;
                    hoverPillDanger = hb.isDanger;
                    hoverPillAlpha += (1.0f - hoverPillAlpha) * kHover;
                    if (1.0f - hoverPillAlpha <= 0.008f) hoverPillAlpha = 1.0f;
                }
            }
            if (!wantHover) {
                hoverPillAlpha += (0.0f - hoverPillAlpha) * kHover;
                if (hoverPillAlpha <= 0.008f) hoverPillAlpha = 0.0f;
            }

            // Smooth glide for Tier-1 active tool highlight pill (relative to toolbarRect.left!)
            float kGlide = 1.0f - std::exp(-dt * 18.0f);
            bool foundTier1Active = false;
            for (const auto& b : toolbarButtons) {
                if (b.isActive && b.action >= ButtonAction::ToolSelect && b.action <= ButtonAction::ToolEraser) {
                    float targetRelX = b.rect.left - toolbarRect.left;
                    float bw = b.rect.right - b.rect.left;
                    if (!activePillInitialized) { activePillX = targetRelX; activePillW = bw; activePillInitialized = true; }
                    else {
                        activePillX += (targetRelX - activePillX) * kGlide;
                        activePillW += (bw - activePillW) * kGlide;
                        if (std::fabs(targetRelX - activePillX) <= 0.35f) activePillX = targetRelX;
                        if (std::fabs(bw - activePillW) <= 0.35f) activePillW = bw;
                    }
                    foundTier1Active = true;
                    break;
                }
            }
            if (!foundTier1Active) activePillInitialized = false;

            // Smooth Pre-Capture strip entrance & gliding hover pill
            float preTarget = (!preCaptureButtons.empty()) ? 1.0f : 0.0f;
            float preStep = dt / (lowTier ? 0.14f : 0.18f);
            if (preAnimT < preTarget) preAnimT = std::min(preTarget, preAnimT + preStep);
            else if (preAnimT > preTarget) preAnimT = std::max(preTarget, preAnimT - preStep);
            preAnimAlpha = MotionClock::EaseInOutCubic(preAnimT);
            if (!preCaptureButtons.empty()) {
                float pTargetW = preCaptureRect.right - preCaptureRect.left;
                if (preVisualW < 1.0f || preAnimAlpha < 0.05f) preVisualW = pTargetW;
                else {
                    preVisualW += (pTargetW - preVisualW) * kGlide;
                    if (std::fabs(pTargetW - preVisualW) <= 0.35f) preVisualW = pTargetW;
                }
            }
            bool wantPreHover = false;
            if (hoveredPreBtn >= 0 && hoveredPreBtn < static_cast<int>(preCaptureButtons.size())) {
                const auto& pb = preCaptureButtons[hoveredPreBtn];
                if (!pb.isActive) {
                    wantPreHover = true;
                    float pw = pb.rect.right - pb.rect.left;
                    if (preHoverW < 1.0f) { preHoverX = pb.rect.left; preHoverW = pw; }
                    else {
                        preHoverX += (pb.rect.left - preHoverX) * kHover;
                        preHoverW += (pw - preHoverW) * kHover;
                    }
                    if (std::fabs(pb.rect.left - preHoverX) <= 0.35f) preHoverX = pb.rect.left;
                    if (std::fabs(pw - preHoverW) <= 0.35f) preHoverW = pw;
                    preHoverDanger = pb.isDanger;
                    preHoverAlpha += (1.0f - preHoverAlpha) * kHover;
                    if (1.0f - preHoverAlpha <= 0.008f) preHoverAlpha = 1.0f;
                }
            }
            if (!wantPreHover) {
                preHoverAlpha += (0.0f - preHoverAlpha) * kHover;
                if (preHoverAlpha <= 0.008f) preHoverAlpha = 0.0f;
            }
            bool flyoutVisible = !flyoutItems.empty() && !inlineColorSampling;
            float flyStep = dt / (lowTier ? 0.12f : 0.16f);
            if (flyoutVisible) flyoutAnimT = std::min(1.0f, flyoutAnimT + flyStep);
            else flyoutAnimT = std::max(0.0f, flyoutAnimT - flyStep);
            flyoutAnimAlpha = MotionClock::EaseInOutCubic(flyoutAnimT);

            if (flyoutVisible && !showWindowPicker && !showSettingsFlyout && !showOcrMiniMenu) {
                float fw = flyoutRect.right - flyoutRect.left;
                float fh = flyoutRect.bottom - flyoutRect.top;
                if (!flyoutVisualInitialized || flyoutAnimAlpha < 0.05f) {
                    flyoutVisualX = flyoutRect.left; flyoutVisualY = flyoutRect.top;
                    flyoutVisualW = fw; flyoutVisualH = fh;
                    flyoutVisualInitialized = true;
                } else {
                    flyoutVisualX += (flyoutRect.left - flyoutVisualX) * kGlide;
                    flyoutVisualY += (flyoutRect.top - flyoutVisualY) * kGlide;
                    flyoutVisualW += (fw - flyoutVisualW) * kGlide;
                    flyoutVisualH += (fh - flyoutVisualH) * kGlide;
                    if (std::fabs(flyoutRect.left - flyoutVisualX) <= 0.35f) flyoutVisualX = flyoutRect.left;
                    if (std::fabs(flyoutRect.top - flyoutVisualY) <= 0.35f) flyoutVisualY = flyoutRect.top;
                    if (std::fabs(fw - flyoutVisualW) <= 0.35f) flyoutVisualW = fw;
                    if (std::fabs(fh - flyoutVisualH) <= 0.35f) flyoutVisualH = fh;
                }
            } else {
                flyoutVisualInitialized = false;
            }

            float scrimTarget = showSettingsFlyout ? 1.0f : 0.0f;
            float scrimStep = dt / (lowTier ? 0.14f : 0.18f);
            if (settingsScrimT < scrimTarget) settingsScrimT = std::min(scrimTarget, settingsScrimT + scrimStep);
            else if (settingsScrimT > scrimTarget) settingsScrimT = std::max(scrimTarget, settingsScrimT - scrimStep);
            settingsScrimAlpha = MotionClock::EaseInOutCubic(settingsScrimT);

            bool wantFlyHover = (hoveredFlyout >= 0 && hoveredFlyout < static_cast<int>(flyoutItems.size()) &&
                                 !showSettingsFlyout && !showWindowPicker &&
                                 !flyoutItems[hoveredFlyout].isSlider && !flyoutItems[hoveredFlyout].isSpectrum &&
                                 !flyoutItems[hoveredFlyout].isSwatch && !flyoutItems[hoveredFlyout].isCustomSwatch &&
                                 !flyoutItems[hoveredFlyout].isActive && !flyoutItems[hoveredFlyout].isDanger);
            if (wantFlyHover) {
                const auto& hf = flyoutItems[hoveredFlyout];
                float rx = hf.rect.left - flyoutRect.left, ry = hf.rect.top - flyoutRect.top;
                float rw = hf.rect.right - hf.rect.left, rh = hf.rect.bottom - hf.rect.top;
                if (flyoutHoverAlpha < 0.08f || flyoutHoverW < 1.0f) {
                    flyoutHoverX = rx; flyoutHoverY = ry; flyoutHoverW = rw; flyoutHoverH = rh;
                } else {
                    flyoutHoverX += (rx - flyoutHoverX) * kHover;
                    flyoutHoverY += (ry - flyoutHoverY) * kHover;
                    flyoutHoverW += (rw - flyoutHoverW) * kHover;
                    flyoutHoverH += (rh - flyoutHoverH) * kHover;
                    if (std::fabs(rx - flyoutHoverX) <= 0.35f) flyoutHoverX = rx;
                    if (std::fabs(ry - flyoutHoverY) <= 0.35f) flyoutHoverY = ry;
                    if (std::fabs(rw - flyoutHoverW) <= 0.35f) flyoutHoverW = rw;
                    if (std::fabs(rh - flyoutHoverH) <= 0.35f) flyoutHoverH = rh;
                }
                flyoutHoverAlpha += (1.0f - flyoutHoverAlpha) * kHover;
                if (1.0f - flyoutHoverAlpha <= 0.008f) flyoutHoverAlpha = 1.0f;
            } else {
                flyoutHoverAlpha += (0.0f - flyoutHoverAlpha) * kHover;
                if (flyoutHoverAlpha <= 0.008f) flyoutHoverAlpha = 0.0f;
            }

            // Smoothly glide & fade hover tooltip label
            const wchar_t* nextTip = nullptr; float tx = 0, ty = 0, tw = 0;
            bool hasTip = ComputeTargetTooltip(nextTip, tx, ty, tw);
            float tipStep = dt / (lowTier ? 0.09f : 0.12f);
            if (hasTip && nextTip) {
                tipVisualText = nextTip;
                if (!tipVisualInit || tipVisualAlpha < 0.05f) {
                    tipVisualX = tx; tipVisualY = ty; tipVisualW = tw; tipVisualInit = true;
                } else {
                    float kTip = 1.0f - std::exp(-dt * 20.0f);
                    tipVisualX += (tx - tipVisualX) * kTip;
                    tipVisualY += (ty - tipVisualY) * kTip;
                    tipVisualW += (tw - tipVisualW) * kTip;
                    if (std::fabs(tx - tipVisualX) <= 0.35f) tipVisualX = tx;
                    if (std::fabs(ty - tipVisualY) <= 0.35f) tipVisualY = ty;
                    if (std::fabs(tw - tipVisualW) <= 0.35f) tipVisualW = tw;
                }
                tipVisualT = std::min(1.0f, tipVisualT + tipStep);
            } else {
                tipVisualT = std::max(0.0f, tipVisualT - tipStep);
                if (tipVisualT <= 0.003f) { tipVisualT = 0.0f; tipVisualInit = false; tipVisualText.clear(); }
            }
            tipVisualAlpha = MotionClock::EaseInOutCubic(tipVisualT);

            if (!toastText.empty() && now >= toastEndSec) toastText.clear();

            double fadeSec = static_cast<double>(g_settings.laserFadeMs) / 1000.0;
            laserTrail.erase(std::remove_if(laserTrail.begin(), laserTrail.end(),
                [now, fadeSec](const LaserPoint& p) { return (now - p.timeSec) > fadeSec; }), laserTrail.end());

            double totalLife = (static_cast<double>(g_settings.liveFadeDurationMs) / 1000.0) + 0.45;
            shapes.erase(std::remove_if(shapes.begin(), shapes.end(),
                [now, totalLife](const Shape& s) { return s.autoFade && s.createdSec > 0.0 && (now - s.createdSec) > totalLife; }), shapes.end());

            if ((recPhase == RecPhase::Recording || recPhase == RecPhase::Paused) &&
                (!laserTrail.empty() || isLaserDown || recLastPushedLaserActive)) {
                SyncRecorderOverlayComposite();
            }
            if (!NeedsAnimationFrame()) StopAnimTimer();
            RequestRepaint();
        } else if (id == kTimerRecTick) {
            if (recPhase == RecPhase::Recording || recPhase == RecPhase::Paused) {
                RenderRecBar();
                // Continuous periodic Privacy Blur re-scan on clean WDA_EXCLUDEFROMCAPTURE desktop (zero self-occlusion!)
                double scanCadence = lowTier ? 2.2 : 1.4;
                if (recPhase == RecPhase::Recording && recPrivacyBlur && !recPrivacyScanning && !recWaitingForPrivacyOcr &&
                    (g_clock.NowSec() - recLastPrivacyScanSec) >= scanCadence) {
                    TriggerLivePrivacyBlurScan();
                }
            } else {
                KillTimer(hwnd, kTimerRecTick);
            }
        } else if (id == kTimerHoverOutReset) {
            CancelHoverOutTimer();
            if (g_settings.resetToolOnHoverOut && mode == OverlayMode::FreezeCapture && hasSelection &&
                recPhase == RecPhase::None && currentTool != ToolType::Select && !IsActivelyInteracting() && !isEditingText &&
                !showColorFlyout && !showFillColorFlyout && !showSettingsFlyout && !showClearConfirm &&
                !PointInRectF(lastMouse.x, lastMouse.y, cropRect) &&
                !PointInRectF(lastMouse.x, lastMouse.y, toolbarRect) &&
                !PointInRectF(lastMouse.x, lastMouse.y, flyoutRect)) {
                SelectTool(ToolType::Select);
            }
        } else if (id == kTimerOcrDelay) {
            KillTimer(hwnd, kTimerOcrDelay);
            ocrDelayPending = false;
            TriggerInCropOcr();
        } else if (id == kTimerToast) {
            KillTimer(hwnd, kTimerToast);
            if (!toastText.empty()) { StartAnimTimer(); RequestRepaint(); }
        } else if (id == kTimerPreCaptureIdle) {
            CancelPreCaptureIdleTimer();
            if (IsPreCaptureIdleEligible()) {
                DismissPreCaptureHint();
                ShowToast(L"Idle timeout — closing snipping...", 1.0);
                SetTimer(hwnd, kTimerPreCaptureIdleClose, 1100, nullptr);
            }
        } else if (id == kTimerPreCaptureIdleClose) {
            KillTimer(hwnd, kTimerPreCaptureIdleClose);
            if (IsPreCaptureIdleEligible()) Close();
        }
    }

    LPCWSTR ComputeCursorId() const {
        if (mode == OverlayMode::ColorPicker || inlineColorSampling) return IDC_ARROW;
        if (hoveredButton >= 0 || hoveredPreBtn >= 0 || hoveredFlyout >= 0) return IDC_HAND;
        if (selectedShapeId != 0) {
            for (const auto& s : shapes) {
                if (s.id == selectedShapeId) {
                    int h = HitTestSelectedHandle(s, lastMouse.x, lastMouse.y);
                    if (h == 0 || h == 1) return (s.type == ToolType::Arrow || s.type == ToolType::Line) ? IDC_HAND : IDC_SIZENWSE;
                    if (h == 3 || h == 4) return IDC_SIZENESW;
                    if (h >= 0) return IDC_HAND;
                }
            }
        }
        if (selectedIds.size() > 1) {
            D2D1_RECT_F gb = GetGroupSelectionBounds();
            D2D1_RECT_F padGb = D2D1::RectF(gb.left - 6, gb.top - 6, gb.right + 6, gb.bottom + 6);
            float hr = (kHandleRadius + 7.0f) * dpiScale;
            if (Dist2D(lastMouse.x, lastMouse.y, padGb.left, padGb.top) <= hr || Dist2D(lastMouse.x, lastMouse.y, padGb.right, padGb.bottom) <= hr) return IDC_SIZENWSE;
            if (Dist2D(lastMouse.x, lastMouse.y, padGb.right, padGb.top) <= hr || Dist2D(lastMouse.x, lastMouse.y, padGb.left, padGb.bottom) <= hr) return IDC_SIZENESW;
        }
        CropHandle ch = (activeCropHandle != CropHandle::None) ? activeCropHandle : HitTestCropHandle(lastMouse.x, lastMouse.y);
        switch (ch) {
            case CropHandle::NW: case CropHandle::SE: return IDC_SIZENWSE;
            case CropHandle::NE: case CropHandle::SW: return IDC_SIZENESW;
            case CropHandle::N:  case CropHandle::S:  return IDC_SIZENS;
            case CropHandle::E:  case CropHandle::W:  return IDC_SIZEWE;
            default: break;
        }
        // F21 + N15: Guarantee a visible OS cursor in every interaction state (never return nullptr)
        bool overUi = PointInRectF(lastMouse.x, lastMouse.y, toolbarRect) ||
                      PointInRectF(lastMouse.x, lastMouse.y, flyoutRect) ||
                      PointInRectF(lastMouse.x, lastMouse.y, preCaptureRect);
        if (overUi) return IDC_ARROW;
        if (mode == OverlayMode::FreezeCapture && !hasSelection) {
            return (captureShape == CaptureShapeMode::Window) ? IDC_HAND : IDC_CROSS;
        }
        if (currentTool == ToolType::Laser) return isLaserDown ? IDC_CROSS : IDC_ARROW;
        if (currentTool == ToolType::Highlighter || currentTool == ToolType::Eraser) return IDC_ARROW;
        if (currentTool == ToolType::Select) return isLassoDragging ? IDC_CROSS : IDC_HAND;
        if (currentTool == ToolType::Text) return IDC_IBEAM;
        return IDC_CROSS;
    }

    void SyncCursor() {
        if (!hwnd || !active) return;
        if (mode == OverlayMode::LivePresent && pointerPassThrough) return;
        POINT pt{};
        if (GetCursorPos(&pt) && ScreenToClient(hwnd, &pt)) {
            lastMouse.x = static_cast<float>(pt.x);
            lastMouse.y = static_cast<float>(pt.y);
        }
        LPCWSTR cid = ComputeCursorId();
        HCURSOR hc = LoadCursorW(nullptr, cid ? cid : IDC_ARROW);
        SetCursor(hc ? hc : LoadCursorW(nullptr, IDC_ARROW));
    }
};

SketchOverlay g_overlay;


LRESULT CALLBACK SketchOverlay::RecBarWndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp) {
    static bool s_dragging = false;
    static POINT s_dragStart{};
    static POINT s_winStart{};
    switch (msg) {
        case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: { PAINTSTRUCT ps{}; BeginPaint(h, &ps); g_overlay.RenderRecBar(); EndPaint(h, &ps); return 0; }
        case WM_SETCURSOR:
            if (LOWORD(lp) == HTCLIENT) {
                POINT pt{}; GetCursorPos(&pt); ScreenToClient(h, &pt);
                int hov = g_overlay.HitTestList(g_overlay.recBarButtons, static_cast<float>(pt.x), static_cast<float>(pt.y));
                SetCursor(LoadCursorW(nullptr, hov >= 0 ? IDC_HAND : IDC_SIZEALL));
                return TRUE;
            }
            break;
        case WM_LBUTTONDOWN: {
            float x = static_cast<float>(GET_X_LPARAM(lp)), y = static_cast<float>(GET_Y_LPARAM(lp));
            if (g_overlay.HitTestList(g_overlay.recBarButtons, x, y) < 0) {
                s_dragging = true;
                GetCursorPos(&s_dragStart);
                RECT wr{}; GetWindowRect(h, &wr);
                s_winStart = { wr.left, wr.top };
                g_overlay.UpdateRecTip(-1);
                SetCapture(h);
            }
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (s_dragging) {
                POINT cur{}; GetCursorPos(&cur);
                SetWindowPos(h, nullptr, s_winStart.x + (cur.x - s_dragStart.x), s_winStart.y + (cur.y - s_dragStart.y),
                    0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
                return 0;
            }
            TRACKMOUSEEVENT tme{ sizeof(tme), TME_LEAVE, h, 0 }; TrackMouseEvent(&tme);
            float x = static_cast<float>(GET_X_LPARAM(lp)), y = static_cast<float>(GET_Y_LPARAM(lp));
            int hov = g_overlay.HitTestList(g_overlay.recBarButtons, x, y);
            if (hov != g_overlay.hoveredRecBarBtn) {
                g_overlay.hoveredRecBarBtn = hov;
                g_overlay.RenderRecBar();
                g_overlay.UpdateRecTip(hov);
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            if (!s_dragging && g_overlay.hoveredRecBarBtn != -1) {
                g_overlay.hoveredRecBarBtn = -1;
                g_overlay.RenderRecBar();
                g_overlay.UpdateRecTip(-1);
            }
            return 0;
        case WM_KEYDOWN: {
            int n = static_cast<int>(g_overlay.recBarButtons.size());
            if (n > 0) {
                bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
                if (wp == VK_TAB || wp == VK_LEFT || wp == VK_RIGHT) {
                    int step = (wp == VK_LEFT || (wp == VK_TAB && shift)) ? -1 : 1;
                    g_overlay.focusedRecBarBtn = (g_overlay.focusedRecBarBtn < 0)
                        ? 0 : ((g_overlay.focusedRecBarBtn + step + n) % n);
                    g_overlay.RenderRecBar();
                    g_overlay.UpdateRecTip(g_overlay.focusedRecBarBtn);
                    return 0;
                }
                if ((wp == VK_RETURN || wp == VK_SPACE) && g_overlay.focusedRecBarBtn >= 0 && g_overlay.focusedRecBarBtn < n) {
                    g_overlay.ExecuteToolbarAction(g_overlay.recBarButtons[g_overlay.focusedRecBarBtn]);
                    return 0;
                }
                if (wp == VK_ESCAPE && g_overlay.focusedRecBarBtn >= 0) {
                    g_overlay.focusedRecBarBtn = -1;
                    g_overlay.RenderRecBar();
                    g_overlay.UpdateRecTip(-1);
                    return 0;
                }
            }
            break;
        }
        case WM_KILLFOCUS:
            if (g_overlay.focusedRecBarBtn != -1) {
                g_overlay.focusedRecBarBtn = -1;
                g_overlay.RenderRecBar();
                g_overlay.UpdateRecTip(-1);
            }
            return 0;
        case WM_CAPTURECHANGED:
        case WM_NCDESTROY:
            s_dragging = false;
            return 0;
        case WM_LBUTTONUP: {
            if (s_dragging) {
                s_dragging = false;
                if (GetCapture() == h) ReleaseCapture();
                RECT wr{}; GetWindowRect(h, &wr);
                int rw = wr.right - wr.left, rh = wr.bottom - wr.top;
                POINT ctr{ (wr.left + wr.right) / 2, (wr.top + wr.bottom) / 2 };
                HMONITOR mon = MonitorFromPoint(ctr, MONITOR_DEFAULTTONEAREST);
                MONITORINFO mi{}; mi.cbSize = sizeof(mi);
                if (mon && GetMonitorInfoW(mon, &mi)) {
                    int nx = std::clamp<int>(wr.left, mi.rcWork.left, std::max<int>(mi.rcWork.left, mi.rcWork.right - rw));
                    int ny = std::clamp<int>(wr.top,  mi.rcWork.top,  std::max<int>(mi.rcWork.top,  mi.rcWork.bottom - rh));
                    if (nx != wr.left || ny != wr.top)
                        SetWindowPos(h, nullptr, nx, ny, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
                }
                return 0;
            }
            float x = static_cast<float>(GET_X_LPARAM(lp)), y = static_cast<float>(GET_Y_LPARAM(lp));
            int idx = g_overlay.HitTestList(g_overlay.recBarButtons, x, y);
            if (idx >= 0 && idx < static_cast<int>(g_overlay.recBarButtons.size())) {
                g_overlay.ExecuteToolbarAction(g_overlay.recBarButtons[idx]);
            }
            return 0;
        }
    }
    return DefWindowProcW(h, msg, wp, lp);
}

LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST:
            if (g_overlay.mode == OverlayMode::LivePresent && g_overlay.pointerPassThrough) return HTTRANSPARENT;
            break;
        case WM_MOUSEACTIVATE:
            if (g_overlay.mode == OverlayMode::LivePresent && g_overlay.pointerPassThrough) return MA_NOACTIVATE;
            break;
        case WM_ERASEBKGND: return 1;
        case WM_PAINT: { PAINTSTRUCT ps{}; BeginPaint(hwnd, &ps); g_overlay.Render(); EndPaint(hwnd, &ps); return 0; }
        case WM_LBUTTONDBLCLK:
            g_overlay.OnLButtonDblClk(static_cast<float>(GET_X_LPARAM(lParam)), static_cast<float>(GET_Y_LPARAM(lParam)));
            g_overlay.SyncCursor();
            return 0;
        case WM_LBUTTONDOWN:
            g_overlay.OnLButtonDown(static_cast<float>(GET_X_LPARAM(lParam)), static_cast<float>(GET_Y_LPARAM(lParam)));
            g_overlay.SyncCursor();
            return 0;
        case WM_MOUSEMOVE:
            g_overlay.OnMouseMove(static_cast<float>(GET_X_LPARAM(lParam)), static_cast<float>(GET_Y_LPARAM(lParam)));
            g_overlay.SyncCursor();
            return 0;
        case WM_LBUTTONUP:
            g_overlay.OnLButtonUp(static_cast<float>(GET_X_LPARAM(lParam)), static_cast<float>(GET_Y_LPARAM(lParam)));
            g_overlay.SyncCursor();
            return 0;
        case WM_RBUTTONUP:
            if (g_overlay.selectedShapeId != 0 || !g_overlay.selectedIds.empty()) {
                g_overlay.selectedShapeId = 0; g_overlay.selectedIds.clear(); g_overlay.RequestRepaint();
            } else g_overlay.Close();
            return 0;
        case WM_MOUSEWHEEL: g_overlay.OnMouseWheel(GET_WHEEL_DELTA_WPARAM(wParam)); return 0;
        case WM_KEYDOWN:    g_overlay.OnKeyDown(wParam); g_overlay.SyncCursor(); return 0;
        case WM_CHAR:       g_overlay.OnChar(static_cast<wchar_t>(wParam)); return 0;
        case WM_TIMER:      g_overlay.OnTimer(wParam); return 0;
        case WM_DPICHANGED: g_overlay.RebuildFontsForDpi(); g_overlay.RequestRepaint(); return 0;
        case WM_DISPLAYCHANGE:
            if (g_overlay.active) {
                if (g_overlay.mode != OverlayMode::LivePresent) {
                    g_overlay.Close();
                } else {
                    // N06: If recording is actively running across a display topology change, save cleanly instead of capturing misaligned frames
                    if (g_recorder.running.load() && (g_overlay.recPhase == RecPhase::Recording || g_overlay.recPhase == RecPhase::Paused)) {
                        g_overlay.ShowToast(L"Display changed | Recording saved", 2.4);
                        g_overlay.FinishNativeRecording(false);
                        return 0;
                    }
                    // F27: Rebuild LivePresent layered surface & virtual-screen bounds on display topology change
                    int nvx = GetSystemMetrics(SM_XVIRTUALSCREEN);
                    int nvy = GetSystemMetrics(SM_YVIRTUALSCREEN);
                    int nvw = GetSystemMetrics(SM_CXVIRTUALSCREEN);
                    int nvh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
                    if (nvw > 0 && nvh > 0 && (nvx != g_overlay.vx || nvy != g_overlay.vy || nvw != g_overlay.vw || nvh != g_overlay.vh)) {
                        g_overlay.vx = nvx; g_overlay.vy = nvy; g_overlay.vw = nvw; g_overlay.vh = nvh;
                        g_overlay.cropRect.left   = std::clamp(g_overlay.cropRect.left,   0.0f, static_cast<float>(nvw));
                        g_overlay.cropRect.top    = std::clamp(g_overlay.cropRect.top,    0.0f, static_cast<float>(nvh));
                        g_overlay.cropRect.right  = std::clamp(g_overlay.cropRect.right,  g_overlay.cropRect.left + 16.0f, static_cast<float>(nvw));
                        g_overlay.cropRect.bottom = std::clamp(g_overlay.cropRect.bottom, g_overlay.cropRect.top + 16.0f, static_cast<float>(nvh));
                        g_overlay.hasLastLayeredDirty = false;
                        if (g_overlay.hwnd) {
                            SetWindowPos(g_overlay.hwnd, HWND_TOPMOST, nvx, nvy, nvw, nvh, SWP_NOACTIVATE);
                        }
                        g_overlay.ReleaseDeviceResources();
                        if (!g_overlay.CreateDeviceResources()) {
                            g_overlay.Close();
                        } else {
                            g_overlay.RequestRepaint();
                        }
                    }
                }
            }
            return 0;
        case WM_ACTIVATEAPP:
            // Respect persistAcrossLockOrSleep so sleep/lock never wipes active screenshot work!
            if (wParam == FALSE && g_overlay.active && g_overlay.mode != OverlayMode::LivePresent && !g_settings.persistAcrossLockOrSleep) {
                g_overlay.Close();
            }
            return 0;
        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT) { g_overlay.SyncCursor(); return TRUE; }
            break;
        case WM_CAPTURECHANGED:
            if (!g_overlay.releasingCapture) {
                g_overlay.selectingRegion = false; g_overlay.activeCropHandle = CropHandle::None;
                g_overlay.isDrawing = g_overlay.isDraggingShape = g_overlay.isDraggingGroup = g_overlay.isLassoDragging = g_overlay.isErasing = g_overlay.isLaserDown = false;
                g_overlay.eraserUndoPushed = false;
                g_overlay.pressedButton = g_overlay.pressedPreBtn = g_overlay.pressedFlyout = g_overlay.draggingSliderIdx = -1;
                g_overlay.UpdateToolbarVisibilityTarget();
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// ============================================================================
// Gesture Guard & Simultaneous Chord (Color Picker Key + PrintScreen)
// ============================================================================

static std::atomic<bool> g_laserMsgInFlight{ false };
static std::atomic<int> g_laserPendingWant{ 0 };
static std::atomic<int> g_laserPendingX{ 0 };
static std::atomic<int> g_laserPendingY{ 0 };
static std::atomic<bool> g_swallowedLWinDown{ false };
static std::atomic<bool> g_swallowedRWinDown{ false };

static void SendWinMenuMaskKey() {
    INPUT in[2]{};
    in[0].type = INPUT_KEYBOARD; in[0].ki.wVk = 0xE8; in[0].ki.dwExtraInfo = kModExtraInfo;
    in[1].type = INPUT_KEYBOARD; in[1].ki.wVk = 0xE8; in[1].ki.dwFlags = KEYEVENTF_KEYUP; in[1].ki.dwExtraInfo = kModExtraInfo;
    SendInput(2, in, sizeof(INPUT));
}

void ResetDoubleTapGuard() {
    if (g_gesture.waitingSecondTap.exchange(false)) {
        PostToHostWnd( WM_APP_GESTURE_TIMER, kTimerDoubleTap, 0);
    }
}

LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        if (g_gesture.waitingSecondTap.load() && !g_hookState.ignoreMouseClicksDuringDoubleTap.load(std::memory_order_relaxed)) {
            if (wParam == WM_LBUTTONDOWN || wParam == WM_RBUTTONDOWN || wParam == WM_MBUTTONDOWN) ResetDoubleTapGuard();
        }
        // Live Laser during active Screen Recording: Hold Ctrl+Move or toggle via Ctrl+Shift+L | Recording Bar (zero scroll interception!)
        if (g_hookState.overlayActive.load(std::memory_order_relaxed) &&
            g_hookState.recPhase.load(std::memory_order_relaxed) == static_cast<int>(RecPhase::Recording) &&
            lParam && g_hostWnd.load(std::memory_order_acquire)) {
            const MSLLHOOKSTRUCT* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lParam);
            if (wParam == WM_MOUSEMOVE) {
                bool toggleOn = g_hookState.recLaserEnabled.load(std::memory_order_relaxed);
                bool ctrlHold = !toggleOn && IsModifierDown(VK_CONTROL) && !IsModifierDown(VK_SHIFT) && !IsModifierDown(VK_MENU) && !IsModifierDown(VK_LWIN);
                bool wantLaser = toggleOn || ctrlHold;
                if (wantLaser || g_hookState.isLaserDown.load(std::memory_order_relaxed)) {
                    g_laserPendingWant.store(wantLaser ? 1 : 0, std::memory_order_relaxed);
                    g_laserPendingX.store(ms->pt.x, std::memory_order_relaxed);
                    g_laserPendingY.store(ms->pt.y, std::memory_order_relaxed);
                    if (!g_laserMsgInFlight.exchange(true, std::memory_order_acq_rel)) {
                        if (!PostToHostWnd( WM_APP_REC_LASER_MOVE, 0, 0)) {
                            g_laserMsgInFlight.store(false, std::memory_order_release);
                        }
                    }
                }
            }
        }
    }
    return CallNextHookEx(g_mouseHook, nCode, wParam, lParam);
}

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode != HC_ACTION || !lParam) return CallNextHookEx(g_kbdHook, nCode, wParam, lParam);
    const KBDLLHOOKSTRUCT* kb = reinterpret_cast<const KBDLLHOOKSTRUCT*>(lParam);
    if (kb->dwExtraInfo == kModExtraInfo) return CallNextHookEx(g_kbdHook, nCode, wParam, lParam);

    bool isDown = (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN);
    bool isUp = (wParam == WM_KEYUP || wParam == WM_SYSKEYUP);
    DWORD vk = kb->vkCode;

    bool ovActive = g_hookState.overlayActive.load(std::memory_order_relaxed);
    int ovMode = g_hookState.overlayMode.load(std::memory_order_relaxed);
    int ovRecPhase = g_hookState.recPhase.load(std::memory_order_relaxed);

    // Freeze native Windows shell shortcuts (Win, Win+D, Win+N, Alt+Tab) while screenshot/OCR overlay is active,
    // without ever swallowing a KEYUP for a modifier that was pressed before the overlay opened (prevents stuck Win key)!
    if (ovActive && ovMode == static_cast<int>(OverlayMode::FreezeCapture) && ovRecPhase == static_cast<int>(RecPhase::None)) {
        if (vk == VK_LWIN) {
            if (isDown) { g_swallowedLWinDown.store(true, std::memory_order_relaxed); return 1; }
            if (isUp && g_swallowedLWinDown.exchange(false, std::memory_order_relaxed)) return 1;
        } else if (vk == VK_RWIN) {
            if (isDown) { g_swallowedRWinDown.store(true, std::memory_order_relaxed); return 1; }
            if (isUp && g_swallowedRWinDown.exchange(false, std::memory_order_relaxed)) return 1;
        } else {
            bool winDown = IsModifierDown(VK_LWIN) || IsModifierDown(VK_RWIN) ||
                           g_swallowedLWinDown.load(std::memory_order_relaxed) ||
                           g_swallowedRWinDown.load(std::memory_order_relaxed);
            bool altDown = IsModifierDown(VK_MENU);
            if (winDown && isDown) return 1;
            if (altDown && isDown && (vk == VK_TAB || vk == VK_ESCAPE || vk == VK_F4)) return 1;
        }
    } else if (isUp) {
        if (vk == VK_LWIN) g_swallowedLWinDown.store(false, std::memory_order_relaxed);
        else if (vk == VK_RWIN) g_swallowedRWinDown.store(false, std::memory_order_relaxed);
    }

    auto colorChordModsMatch = []() {
        if (g_hookState.colorPickerNeedShift.load(std::memory_order_relaxed) && !IsModifierDown(VK_SHIFT)) return false;
        if (g_hookState.colorPickerNeedCtrl.load(std::memory_order_relaxed) && !IsModifierDown(VK_CONTROL)) return false;
        if (g_hookState.colorPickerNeedAlt.load(std::memory_order_relaxed) && !IsModifierDown(VK_MENU)) return false;
        return true;
    };
    if (g_hookState.enableColorPickerChord.load(std::memory_order_relaxed) && vk == g_hookState.colorPickerVk.load(std::memory_order_relaxed)) {
        if (isDown) {
            g_gesture.colorKeyDown.store(true);
            if (g_gesture.prtScDown.load() && colorChordModsMatch() && g_hostWnd.load(std::memory_order_acquire)) {
                g_gesture.longPressFired.store(true);
                PostToHostWnd( WM_APP_GESTURE_TIMER, kTimerLongPress, 0);
                ResetDoubleTapGuard();
                PostToHostWnd( WM_APP_OPEN_COLOR_PICKER, 0, 0);
                return 1;
            }
        } else if (isUp) g_gesture.colorKeyDown.store(false);
    }

    if (isUp && (vk == VK_LCONTROL || vk == VK_RCONTROL || vk == VK_CONTROL) &&
        ovActive && ovRecPhase == static_cast<int>(RecPhase::Recording) &&
        !g_hookState.recLaserEnabled.load(std::memory_order_relaxed) &&
        g_hookState.isLaserDown.load(std::memory_order_relaxed) &&
        g_hostWnd.load(std::memory_order_acquire)) {
        g_laserPendingWant.store(0, std::memory_order_relaxed);
        if (!g_laserMsgInFlight.exchange(true, std::memory_order_acq_rel)) {
            if (!PostToHostWnd(WM_APP_REC_LASER_MOVE, 0, 0)) {
                g_laserMsgInFlight.store(false, std::memory_order_release);
            }
        }
    }

    if (isDown && vk == 'L' && g_hookState.enableLiveRecordingMode.load(std::memory_order_relaxed) &&
        IsModifierDown(VK_CONTROL) && IsModifierDown(VK_SHIFT) && !IsModifierDown(VK_MENU) && !IsModifierDown(VK_LWIN)) {
        PostToHostWnd( WM_APP_TOGGLE_LIVE, 0, 0);
        return 1;
    }

    bool annotEnabled = g_hookState.enableAnnotationOverlay.load(std::memory_order_relaxed);
    bool enhancedRec = g_hookState.useEnhancedScreenRecorder.load(std::memory_order_relaxed);
    if ((IsModifierDown(VK_LWIN) || IsModifierDown(VK_RWIN)) && IsModifierDown(VK_SHIFT)) {
        if (vk == 'S') {
            if (g_hookState.disableWinShiftS.load(std::memory_order_relaxed)) { if (isDown) PostToHostWnd(WM_APP_WIN_MASK_KEY, 0, 0); return 1; }
            if (g_hookState.replaceWinShiftS.load(std::memory_order_relaxed) && annotEnabled && g_hostWnd.load(std::memory_order_acquire)) {
                if (isDown) { PostToHostWnd(WM_APP_WIN_MASK_KEY, 0, 0); PostToHostWnd(WM_APP_OPEN_OVERLAY, 0, 0); }
                return 1;
            }
        }
        if (vk == 'T') {
            if (g_hookState.disableWinShiftT.load(std::memory_order_relaxed)) { if (isDown) PostToHostWnd(WM_APP_WIN_MASK_KEY, 0, 0); return 1; }
            if (annotEnabled && g_hostWnd.load(std::memory_order_acquire)) {
                if (isDown) { PostToHostWnd(WM_APP_WIN_MASK_KEY, 0, 0); PostToHostWnd(WM_APP_OPEN_OCR_OVERLAY, 0, 0); }
                return 1;
            }
        }
        if (vk == 'R') {
            if (g_hookState.disableWinShiftR.load(std::memory_order_relaxed)) { if (isDown) PostToHostWnd(WM_APP_WIN_MASK_KEY, 0, 0); return 1; }
            // Highest gate: only intercept Win+Shift+R when Enhanced Screen Recorder is ON!
            if (enhancedRec && annotEnabled && g_hostWnd.load(std::memory_order_acquire)) {
                if (isDown) { PostToHostWnd(WM_APP_WIN_MASK_KEY, 0, 0); PostToHostWnd(WM_APP_OPEN_RECORD_OVERLAY, 0, 0); }
                return 1;
            }
        }
    }

    if (vk != VK_SNAPSHOT) {
        if (isDown && g_gesture.waitingSecondTap.load()) ResetDoubleTapGuard();
        return CallNextHookEx(g_kbdHook, nCode, wParam, lParam);
    }

    // Always swallow unmatched VK_SNAPSHOT key-up if we consumed its key-down (prevents stray Windows Snipping Tool trigger!)
    if (isUp && g_gesture.prtScDown.load() && (IsModifierDown(VK_LWIN) || IsModifierDown(VK_RWIN) || IsModifierDown(VK_MENU))) {
        PostToHostWnd( WM_APP_GESTURE_TIMER, kTimerLongPress, 0);
        g_gesture.prtScDown.store(false); g_gesture.longPressFired.store(false);
        return 1;
    }
    if (IsModifierDown(VK_LWIN) || IsModifierDown(VK_RWIN) || IsModifierDown(VK_MENU)) return CallNextHookEx(g_kbdHook, nCode, wParam, lParam);

    bool ctrl = IsModifierDown(VK_CONTROL), shift = IsModifierDown(VK_SHIFT);
    // Cross-check physical key state so colorKeyDown can never stay stuck across UAC/lock-screen
    if (g_gesture.colorKeyDown.load() && !IsModifierDown(g_hookState.colorPickerVk.load(std::memory_order_relaxed))) {
        g_gesture.colorKeyDown.store(false);
    }
    // Allow Color Picker chords that use Shift/Ctrl (e.g. Shift+=+PrintScreen) before recordShortcut!
    if (g_hookState.enableColorPickerChord.load(std::memory_order_relaxed) && g_gesture.colorKeyDown.load() && colorChordModsMatch()) {
        if (isDown && g_hostWnd.load(std::memory_order_acquire)) {
            g_gesture.prtScDown.store(true); g_gesture.longPressFired.store(true); ResetDoubleTapGuard();
            PostToHostWnd( WM_APP_OPEN_COLOR_PICKER, 0, 0);
        } else if (isUp) {
            g_gesture.prtScDown.store(false); g_gesture.longPressFired.store(false);
        }
        return 1;
    }
    bool singlePrtSc = g_hookState.enableSinglePrintScreen.load(std::memory_order_relaxed);
    if (ctrl || shift) {
        RecordShortcutMode recMode = static_cast<RecordShortcutMode>(g_hookState.recordShortcut.load(std::memory_order_relaxed));
        bool matchRecord =
            (recMode == RecordShortcutMode::Both) ||
            (recMode == RecordShortcutMode::Ctrl && ctrl && !shift) ||
            (recMode == RecordShortcutMode::Shift && shift && !ctrl);
        if (matchRecord) {
            if (isDown) {
                g_gesture.prtScDown.store(true); g_gesture.longPressFired.store(true); ResetDoubleTapGuard();
                UINT msg = (enhancedRec && annotEnabled) ? WM_APP_OPEN_RECORD_OVERLAY : WM_APP_TRIGGER_NATIVE;
                PostToHostWnd( msg, static_cast<WPARAM>(NativeAction::ScreenRecord), 0);
            } else if (isUp) {
                g_gesture.prtScDown.store(false); g_gesture.longPressFired.store(false);
            }
            return 1;
        }
        // Prevent stray Shift/Ctrl+PrintScreen from leaking to Windows' old Snipping Tool when our overlay owns PrintScreen!
        if (annotEnabled && singlePrtSc) {
            if (isUp) { g_gesture.prtScDown.store(false); g_gesture.longPressFired.store(false); }
            return 1;
        }
        return CallNextHookEx(g_kbdHook, nCode, wParam, lParam);
    }

    bool dblText = g_hookState.enableDoublePrintScreenText.load(std::memory_order_relaxed);
    bool longRec = g_hookState.enableLongPressRecord.load(std::memory_order_relaxed);
    if (!singlePrtSc && !dblText && !longRec)
        return CallNextHookEx(g_kbdHook, nCode, wParam, lParam);

    // If our overlay is already open (except standalone Color Picker), swallow repeat PrintScreen cleanly so it never misfires!
    if (ovActive && ovMode != static_cast<int>(OverlayMode::ColorPicker)) {
        if (isUp) {
            g_gesture.prtScDown.store(false);
            g_gesture.longPressFired.store(false);
            ResetDoubleTapGuard();
            PostToHostWnd( WM_APP_GESTURE_TIMER, kTimerLongPress, 0);
        }
        return 1;
    }

    if (isDown) {
        if (!g_gesture.prtScDown.load()) {
            g_gesture.prtScDown.store(true); g_gesture.longPressFired.store(false); g_gesture.downStartMs.store(GetTickCount64());
            if (g_hookState.enableColorPickerChord.load(std::memory_order_relaxed) && g_gesture.colorKeyDown.load() && colorChordModsMatch() && g_hostWnd.load(std::memory_order_acquire)) {
                g_gesture.longPressFired.store(true); ResetDoubleTapGuard();
                PostToHostWnd( WM_APP_OPEN_COLOR_PICKER, 0, 0); return 1;
            }
            if (g_gesture.waitingSecondTap.load() && dblText) {
                ULONGLONG dt = g_gesture.downStartMs.load() - g_gesture.firstTapUpMs.load();
                ResetDoubleTapGuard();
                if (dt <= static_cast<ULONGLONG>(g_hookState.doubleTapTimeoutMs.load(std::memory_order_relaxed))) {
                    g_gesture.longPressFired.store(true);
                    PostToHostWnd( annotEnabled ? WM_APP_OPEN_OCR_OVERLAY : WM_APP_TRIGGER_NATIVE, static_cast<WPARAM>(NativeAction::TextExtractor), 0);
                    return 1;
                }
            }
            if (longRec && g_hostWnd.load(std::memory_order_acquire))
                PostToHostWnd( WM_APP_GESTURE_TIMER, kTimerLongPress, static_cast<LPARAM>(g_hookState.longPressMs.load(std::memory_order_relaxed)));
        }
        return 1;
    }

    if (isUp) {
        PostToHostWnd( WM_APP_GESTURE_TIMER, kTimerLongPress, 0);
        bool wasLong = g_gesture.longPressFired.load();
        g_gesture.prtScDown.store(false); g_gesture.longPressFired.store(false);
        if (wasLong) return 1;
        if (dblText && g_hostWnd.load(std::memory_order_acquire)) {
            g_gesture.waitingSecondTap.store(true); g_gesture.firstTapUpMs.store(GetTickCount64());
            PostToHostWnd( WM_APP_GESTURE_TIMER, kTimerDoubleTap, static_cast<LPARAM>(g_hookState.doubleTapTimeoutMs.load(std::memory_order_relaxed)));
        } else if (singlePrtSc && g_hostWnd.load(std::memory_order_acquire)) {
            PostToHostWnd( WM_APP_OPEN_OVERLAY, 0, 0);
        }
        return 1;
    }
    return CallNextHookEx(g_kbdHook, nCode, wParam, lParam);
}

// ============================================================================
// Hidden Host Window & Dedicated Worker Thread
// ============================================================================

LRESULT CALLBACK HostWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_TIMER:
            if (wParam == kTimerDoubleTap) {
                ResetDoubleTapGuard();
                if (g_settings.enableSinglePrintScreen) PostMessageW(hwnd, WM_APP_OPEN_OVERLAY, 0, 0);
                return 0;
            }
            if (wParam == kTimerLongPress) {
                KillTimer(hwnd, kTimerLongPress);
                if (g_gesture.prtScDown && !g_gesture.longPressFired) {
                    g_gesture.longPressFired = true; ResetDoubleTapGuard();
                    UINT msg = (g_settings.useEnhancedScreenRecorder && g_settings.enableAnnotationOverlay) ? WM_APP_OPEN_RECORD_OVERLAY : WM_APP_TRIGGER_NATIVE;
                    PostMessageW(hwnd, msg, static_cast<WPARAM>(NativeAction::ScreenRecord), 0);
                }
                return 0;
            }
            break;
        case WM_APP_GESTURE_TIMER:
            if (lParam > 0) SetTimer(hwnd, static_cast<UINT_PTR>(wParam), static_cast<UINT>(lParam), nullptr);
            else            KillTimer(hwnd, static_cast<UINT_PTR>(wParam));
            return 0;
        case WM_APP_OPEN_OVERLAY:
            if (g_settings.enableAnnotationOverlay) g_overlay.Open(OverlayMode::FreezeCapture, false, PreCapturePrimary::Screenshot);
            else SendWinShiftKey('S');
            return 0;
        case WM_APP_OPEN_OCR_OVERLAY:
            if (g_settings.enableAnnotationOverlay) {
                g_overlay.Open(OverlayMode::FreezeCapture, false, PreCapturePrimary::Ocr);
                g_overlay.ShowToast(L"Drag a region to extract text", 1.2);
            } else SendWinShiftKey('T');
            return 0;
        case WM_APP_OPEN_RECORD_OVERLAY:
            if (g_settings.useEnhancedScreenRecorder && g_settings.enableAnnotationOverlay) {
                g_overlay.Open(OverlayMode::FreezeCapture, false, PreCapturePrimary::ScreenRecording);
                g_overlay.ShowToast(L"Select a region or window to record", 1.2);
            } else {
                SendWinShiftKey('R');
            }
            return 0;
        case WM_APP_OPEN_COLOR_PICKER:
            g_overlay.Open(OverlayMode::ColorPicker, false);
            return 0;
        case WM_APP_TOGGLE_LIVE:
            if (g_overlay.active && (g_overlay.recPhase == RecPhase::Recording || g_overlay.recPhase == RecPhase::Paused)) {
                g_overlay.recLaserEnabled = !g_overlay.recLaserEnabled;
                g_overlay.isLaserDown = g_overlay.recLaserEnabled;
                g_hookState.recLaserEnabled.store(g_overlay.recLaserEnabled);
                g_hookState.isLaserDown.store(g_overlay.isLaserDown);
                if (g_overlay.recLaserEnabled) {
                    POINT pt{}; GetCursorPos(&pt);
                    g_overlay.laserTrail.push_back({ static_cast<float>(pt.x - g_overlay.vx), static_cast<float>(pt.y - g_overlay.vy), g_clock.NowSec() });
                    g_overlay.StartAnimTimer();
                }
                g_overlay.SyncRecorderOverlayComposite();
                g_overlay.RenderRecBar();
            } else if (g_settings.enableLiveRecordingMode) {
                g_overlay.ToggleLiveMode();
            }
            return 0;
        case WM_APP_REC_INIT_DONE: {
            uint64_t gen = static_cast<uint64_t>(lParam);
            if (g_overlay.active && gen == g_overlay.recSessionGen) {
                g_overlay.recStartingAsync = false;
                if (wParam != 0) {
                    if (g_overlay.hwnd) SetTimer(g_overlay.hwnd, kTimerRecTick, 250, nullptr);
                    g_overlay.RenderRecBar();
                    g_overlay.RequestRepaint();
                } else {
                    g_recorder.Stop(true);
                    g_overlay.recPhase = RecPhase::Ready;
                    g_hookState.recPhase.store(static_cast<int>(RecPhase::Ready));
                    g_overlay.DestroyRecBar();
                    g_overlay.ShowToast(L"Recording failed to start | Encoder unavailable", 2.8);
                    g_overlay.RequestRepaint();
                }
            }
            return 0;
        }
        case WM_APP_REC_ABORTED: {
            uint64_t gen = static_cast<uint64_t>(lParam);
            if (g_overlay.active && gen == g_overlay.recSessionGen && (g_overlay.recPhase == RecPhase::Recording || g_overlay.recPhase == RecPhase::Paused)) {
                Wh_Log(L"[F06] Finishing recording after encoder write-error abort");
                g_overlay.FinishNativeRecording(false);
            }
            return 0;
        }
        case WM_APP_WIN_MASK_KEY:
            SendWinMenuMaskKey();
            return 0;
        case WM_APP_OCR_DONE: {
            std::unique_ptr<OcrDonePayload> payload(reinterpret_cast<OcrDonePayload*>(lParam));
            if (g_overlay.active && payload) {
                if (payload->sessionGen != 0) {
                    // Live recording privacy scan: must match active recording phase & generation
                    if ((g_overlay.recPhase != RecPhase::Recording && g_overlay.recPhase != RecPhase::Paused) ||
                        payload->sessionGen != g_overlay.recSessionGen) return 0;
                } else {
                    // FreezeCapture OCR scan: must match active FreezeCapture mode & ocrSessionGen
                    if (g_overlay.mode != OverlayMode::FreezeCapture ||
                        payload->ocrSessionGen != g_overlay.ocrSessionGen) return 0;
                }
                g_overlay.ocrExtracting = false;
                g_overlay.ocrDelayPending = false;
                if (payload->sessionGen != 0 && (g_overlay.recPhase == RecPhase::Recording || g_overlay.recPhase == RecPhase::Paused)) {
                    g_overlay.recPrivacyScanning = false;
                    bool ocrSucceeded = (wParam != 0) && (payload != nullptr);
                    if (ocrSucceeded && g_overlay.recPrivacyBlur) {
                        g_overlay.recPrivacyConsecFails = 0;
                        if (payload->skippedUnchanged) {
                            g_overlay.recPrivacyFailClosedVeil = false;
                            return 0;
                        }
                        size_t prevMaskCount = g_overlay.recPrivacyBoxes.size();
                        g_overlay.recPrivacyFailClosedVeil = false;
                        bool hasNewBg = !payload->capturedBgBits.empty() && payload->capturedBgW > 0 && payload->capturedBgH > 0;
                        // Overlay has WDA_EXCLUDEFROMCAPTURE, so BitBlt ALWAYS captures clean unblurred underlying text!
                        // Replace directly with freshly detected sensitive boxes + 1-scan per-box static-pixel grace to prevent OCR jitter.
                        std::vector<D2D1_RECT_F> nextBoxes;
                        std::vector<int> nextGrace;
                        for (const auto& w : payload->words) {
                            if (w.sensitive) {
                                nextBoxes.push_back(w.rect);
                                nextGrace.push_back(1);
                            }
                        }
                        bool canComparePx = hasNewBg && !g_overlay.recPrivacyBgBits.empty() &&
                                            payload->capturedBgW == g_overlay.recPrivacyBgW &&
                                            payload->capturedBgH == g_overlay.recPrivacyBgH;
                        if (canComparePx && !g_overlay.recPrivacyBoxes.empty()) {
                            float ox = std::round(g_overlay.cropRect.left);
                            float oy = std::round(g_overlay.cropRect.top);
                            int bw = payload->capturedBgW, bh = payload->capturedBgH;
                            for (size_t bi = 0; bi < g_overlay.recPrivacyBoxes.size(); ++bi) {
                                int gLeft = (bi < g_overlay.recPrivacyBoxGrace.size()) ? g_overlay.recPrivacyBoxGrace[bi] : 0;
                                if (gLeft <= 0) continue;
                                const D2D1_RECT_F& oldBox = g_overlay.recPrivacyBoxes[bi];
                                bool matched = false;
                                for (const auto& nb : nextBoxes) {
                                    if (RectCoverageRatio(oldBox, nb) >= 0.40f || RectCoverageRatio(nb, oldBox) >= 0.40f) {
                                        matched = true; break;
                                    }
                                }
                                if (matched) continue;
                                // Only keep for 1 grace scan if underlying pixels inside this exact box did NOT change (not scrolled away)
                                int x0 = std::clamp(static_cast<int>(std::floor(oldBox.left - ox)), 0, bw - 1);
                                int y0 = std::clamp(static_cast<int>(std::floor(oldBox.top - oy)), 0, bh - 1);
                                int x1 = std::clamp(static_cast<int>(std::ceil(oldBox.right - ox)), x0 + 1, bw);
                                int y1 = std::clamp(static_cast<int>(std::ceil(oldBox.bottom - oy)), y0 + 1, bh);
                                int samples = 0, diffSum = 0;
                                int stepX = std::max(1, (x1 - x0) / 8);
                                int stepY = std::max(1, (y1 - y0) / 4);
                                for (int sy = y0; sy < y1; sy += stepY) {
                                    for (int sx = x0; sx < x1; sx += stepX) {
                                        size_t idx = static_cast<size_t>(sy) * static_cast<size_t>(bw) + static_cast<size_t>(sx);
                                        uint32_t pOld = g_overlay.recPrivacyBgBits[idx];
                                        uint32_t pNew = payload->capturedBgBits[idx];
                                        int dB = std::abs(static_cast<int>(pNew & 0xFF) - static_cast<int>(pOld & 0xFF));
                                        int dG = std::abs(static_cast<int>((pNew >> 8) & 0xFF) - static_cast<int>((pOld >> 8) & 0xFF));
                                        int dR = std::abs(static_cast<int>((pNew >> 16) & 0xFF) - static_cast<int>((pOld >> 16) & 0xFF));
                                        diffSum += (dR + dG + dB);
                                        ++samples;
                                    }
                                }
                                if (samples > 0 && (diffSum / samples) < 18) {
                                    nextBoxes.push_back(oldBox);
                                    nextGrace.push_back(gLeft - 1);
                                }
                            }
                        }
                        g_overlay.recPrivacyBoxes = std::move(nextBoxes);
                        g_overlay.recPrivacyBoxGrace = std::move(nextGrace);
                        if (hasNewBg) {
                            g_overlay.recPrivacyBgBits = std::move(payload->capturedBgBits);
                            g_overlay.recPrivacyBgW = payload->capturedBgW;
                            g_overlay.recPrivacyBgH = payload->capturedBgH;
                            g_overlay.renderer.ClearDeviceCaches();
                        }
                        g_overlay.SyncRecorderOverlayComposite();
                        bool shouldToast = g_overlay.recWaitingForPrivacyOcr || (g_overlay.recPrivacyBoxes.size() != prevMaskCount);
                        if (shouldToast) {
                            if (!g_overlay.recPrivacyBoxes.empty()) {
                                wchar_t msg[96]{}; swprintf_s(msg, L"Privacy Blur: %zu sensitive item(s) masked", g_overlay.recPrivacyBoxes.size());
                                g_overlay.ShowToast(msg, 1.8);
                            } else if (g_overlay.recWaitingForPrivacyOcr) {
                                g_overlay.ShowToast(L"Privacy Blur: No sensitive text detected in frame", 1.8);
                            }
                        }
                        if (g_overlay.recWaitingForPrivacyOcr) {
                            g_overlay.StartNativeRecorderSession();
                        }
                    } else if (g_overlay.recPrivacyBlur) {
                        // F11 + R03: Initial pre-recording gate fails closed immediately; periodic mid-recording scans tolerate 2 transient hiccups before veiling!
                        ++g_overlay.recPrivacyConsecFails;
                        bool enforceVeilNow = g_overlay.recWaitingForPrivacyOcr || (g_overlay.recPrivacyConsecFails >= 3);
                        if (enforceVeilNow) {
                            if (g_overlay.recPrivacyBoxes.empty()) {
                                g_overlay.recPrivacyFailClosedVeil = true;
                            }
                            g_overlay.ShowToast(L"Privacy Blur: OCR scan failed | Veil kept active", 2.8);
                        }
                        g_overlay.RenderRecBar();
                        g_overlay.RequestRepaint();
                        if (g_overlay.recWaitingForPrivacyOcr) {
                            int choice = MessageBoxW(
                                g_overlay.hwnd,
                                L"Privacy Blur OCR could not complete.\n\n"
                                L"Yes = Wait & retry OCR scan\n"
                                L"No = Start recording immediately (full-region Privacy Veil kept on)\n"
                                L"Cancel = Abort recording",
                                L"Enhanced Snipping | Privacy Blur",
                                MB_YESNOCANCEL | MB_ICONWARNING | MB_TOPMOST);
                            // N02: Guard against mod unload or overlay close during modal MessageBoxW loop
                            if (g_stopping.load() || !g_overlay.active || g_overlay.recPhase == RecPhase::None) {
                                return 0;
                            }
                            if (choice == IDYES) {
                                g_overlay.ShowToast(L"Privacy Blur: Retrying OCR scan...", 2.5);
                                g_overlay.TriggerLivePrivacyBlurScan();
                            } else if (choice == IDNO) {
                                g_overlay.recPrivacyFailClosedVeil = true;
                                g_overlay.StartNativeRecorderSession();
                            } else {
                                g_overlay.Close(true);
                            }
                            return 0;
                        }
                    }
                    g_overlay.SyncRecorderOverlayComposite();
                    g_overlay.RenderRecBar();
                    g_overlay.RequestRepaint();
                    return 0;
                }
                bool wantCopyAfterOcr = g_overlay.pendingCopyAfterOcr;
                auto deferredExport = g_overlay.pendingExportAfterOcr;
                g_overlay.pendingCopyAfterOcr = false;
                g_overlay.pendingExportAfterOcr = SketchOverlay::PendingExportAfterOcr::None;
                g_overlay.ocrPendingAutoBlur = false;
                auto runDeferredExport = [&]() {
                    using PE = SketchOverlay::PendingExportAfterOcr;
                    if (deferredExport == PE::CopyImage)      g_overlay.ExportCapture(true, false, false);
                    else if (deferredExport == PE::CopyCard)  g_overlay.ExportCapture(true, false, true);
                    else if (deferredExport == PE::SaveFile)  g_overlay.ExportCapture(g_settings.copyOnSave, true, false);
                    else if (deferredExport == PE::PinToScreen) g_overlay.PinCropToScreen();
                };
                if (wParam && payload) {
                    bool didAutoCopy = false;
                    if ((g_settings.ocrAutoCopy || wantCopyAfterOcr) && !payload->autoBlurOnComplete && !payload->fullText.empty()) {
                        CopyTextToClipboard(payload->fullText);
                        didAutoCopy = true;
                    }
                    g_overlay.ocrWords = std::move(payload->words);
                    if (payload->autoBlurOnComplete) {
                        g_overlay.ocrOverlayFromAutoBlur = true;
                        g_overlay.showOcrOverlay = (g_overlay.currentTool == ToolType::Blur) && !g_overlay.ocrWords.empty();
                        int n = g_overlay.AutoBlurSensitiveWords(false);
                        if (deferredExport != SketchOverlay::PendingExportAfterOcr::None) {
                            runDeferredExport();
                            return 0;
                        }
                        if (n > 0) {
                            wchar_t msg[64]{}; swprintf_s(msg, L"Auto-blurred %d sensitive item(s)", n);
                            g_overlay.ShowToast(msg, 1.8);
                        } else {
                            g_overlay.ShowToast(L"No emails | phones | keys found — click any word to blur", 2.0);
                        }
                    } else if (g_overlay.prePrimary == PreCapturePrimary::Ocr) {
                        g_overlay.Close();
                    } else {
                        g_overlay.ocrOverlayFromAutoBlur = false;
                        g_overlay.showOcrOverlay = !g_overlay.ocrWords.empty();
                        g_overlay.ShowToast(didAutoCopy ? L"Text copied — click words to select or Shift+Click to blur" : L"Text extracted — click words to copy or Shift+Click to blur", 2.2);
                    }
                } else {
                    if (deferredExport != SketchOverlay::PendingExportAfterOcr::None) {
                        runDeferredExport();
                        return 0;
                    }
                    if (g_overlay.prePrimary == PreCapturePrimary::Ocr) {
                        // Revert cleanly back to OCR region selection so user can re-mark immediately!
                        g_overlay.hasSelection = false;
                        g_overlay.selectingRegion = false;
                        g_overlay.ShowToast(L"No text detected — drag again", 1.6);
                    } else {
                        g_overlay.ShowToast(L"No text detected", 1.8);
                    }
                }
                g_overlay.RequestRepaint();
            }
            return 0;
        }
        case WM_APP_TRIGGER_NATIVE: {
            NativeAction act = static_cast<NativeAction>(wParam);
            if (act == NativeAction::Snip) SendWinShiftKey('S');
            else if (act == NativeAction::TextExtractor) SendWinShiftKey('T');
            else if (act == NativeAction::ScreenRecord) {
                SendWinShiftKey('R');
                if (g_settings.enableLiveRecordingMode && g_settings.autoLiveStandbyOnRecord)
                    g_overlay.Open(OverlayMode::LivePresent, true, PreCapturePrimary::Screenshot, true);
            }
            return 0;
        }
        case WM_APP_REC_LASER_TOGGLE:
            if (g_overlay.active && g_overlay.recPhase == RecPhase::Recording) {
                g_overlay.recLaserEnabled = !g_overlay.recLaserEnabled;
                g_overlay.isLaserDown = g_overlay.recLaserEnabled;
                g_hookState.recLaserEnabled.store(g_overlay.recLaserEnabled);
                g_hookState.isLaserDown.store(g_overlay.isLaserDown);
                if (g_overlay.recLaserEnabled) {
                    float lx = static_cast<float>(static_cast<int>(wParam) - g_overlay.vx);
                    float ly = static_cast<float>(static_cast<int>(lParam) - g_overlay.vy);
                    g_overlay.laserTrail.push_back({ lx, ly, g_clock.NowSec() });
                    g_overlay.StartAnimTimer();
                }
                g_overlay.SyncRecorderOverlayComposite();
                g_overlay.RenderRecBar();
            }
            return 0;
        case WM_APP_REC_LASER_MOVE:
            g_laserMsgInFlight.store(false, std::memory_order_release);
            if (g_overlay.active && g_overlay.recPhase == RecPhase::Recording) {
                bool wantLaser = (g_laserPendingWant.load(std::memory_order_relaxed) != 0);
                g_overlay.isLaserDown = wantLaser;
                g_hookState.isLaserDown.store(wantLaser);
                if (wantLaser) {
                    float lx = static_cast<float>(g_laserPendingX.load(std::memory_order_relaxed) - g_overlay.vx);
                    float ly = static_cast<float>(g_laserPendingY.load(std::memory_order_relaxed) - g_overlay.vy);
                    if (g_overlay.laserTrail.empty() || Dist2D(g_overlay.laserTrail.back().x, g_overlay.laserTrail.back().y, lx, ly) >= 2.0f) {
                        g_overlay.laserTrail.push_back({ lx, ly, g_clock.NowSec() });
                        g_overlay.StartAnimTimer();
                    }
                }
                g_overlay.SyncRecorderOverlayComposite();
            }
            return 0;
        case WM_POWERBROADCAST:
            if (wParam == PBT_APMRESUMEAUTOMATIC || wParam == PBT_APMPOWERSTATUSCHANGE) {
                // Re-arm LL hooks on the dedicated hook thread after sleep/battery-saver throttle
                g_gesture.Reset();
                g_swallowedLWinDown.store(false, std::memory_order_relaxed);
                g_swallowedRWinDown.store(false, std::memory_order_relaxed);
                g_laserMsgInFlight.store(false, std::memory_order_release);
                KillTimer(hwnd, kTimerDoubleTap);
                KillTimer(hwnd, kTimerLongPress);
                if (g_hookThreadId) PostThreadMessageW(g_hookThreadId, WM_APP_REARM_HOOKS, 0, 0);
            }
            return TRUE;
        case WM_APP_RELOAD_SETTINGS:
            LoadSettings(true);
            g_overlay.toolStylesInit = false;
            ++g_overlay.layoutEpoch;
            g_overlay.lastLayoutStateKey = 0;
            g_gesture.Reset();
            g_swallowedLWinDown.store(false, std::memory_order_relaxed);
            g_swallowedRWinDown.store(false, std::memory_order_relaxed);
            g_laserMsgInFlight.store(false, std::memory_order_release);
            KillTimer(hwnd, kTimerDoubleTap);
            KillTimer(hwnd, kTimerLongPress);
            // DO NOT re-arm WH_KEYBOARD_LL/WH_MOUSE_LL on settings reload!
            // Unhooking and re-installing LL hooks while Windhawk UI is pumping input creates a race
            // that can drop the hook silently until restart. LowLevelKeyboardProc/MouseProc read
            // lock-free g_hookState atomics directly and pick up settings changes immediately.
            return 0;
        case WM_APP_TRACK_TEMP_CLIP_REC: {
            std::unique_ptr<PendingClipTempRec> entry(reinterpret_cast<PendingClipTempRec*>(lParam));
            if (entry && !entry->path.empty()) {
                g_pendingClipTempRecs.push_back(std::move(*entry));
                SweepPendingClipTempRecs(true);
            }
            return 0;
        }
        case WM_CLIPBOARDUPDATE:
            if (!g_pendingClipTempRecs.empty()) SweepPendingClipTempRecs(true);
            return 0;
        case WM_DESTROY:
            RemoveClipboardFormatListener(hwnd);
            SweepPendingClipTempRecs(true);
            return 0;
        case WM_APP_STOP_THREAD: g_overlay.Close(); DestroyWindow(hwnd); PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI HookThreadProc(LPVOID) {
    MSG dummy{}; PeekMessageW(&dummy, nullptr, 0, 0, PM_NOREMOVE);
    g_kbdHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, g_modInstance, 0);
    g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, g_modInstance, 0);
    g_hookInitOk.store(g_kbdHook != nullptr);
    if (g_hookInitEvent) SetEvent(g_hookInitEvent);
    if (!g_kbdHook) {
        if (g_mouseHook) { UnhookWindowsHookEx(g_mouseHook); g_mouseHook = nullptr; }
        return 1;
    }
    MSG hmsg{};
    while (GetMessageW(&hmsg, nullptr, 0, 0) > 0) {
        if (hmsg.message == WM_APP_REARM_HOOKS) {
            if (g_kbdHook) { UnhookWindowsHookEx(g_kbdHook); g_kbdHook = nullptr; }
            if (g_mouseHook) { UnhookWindowsHookEx(g_mouseHook); g_mouseHook = nullptr; }
            g_kbdHook = SetWindowsHookExW(WH_KEYBOARD_LL, LowLevelKeyboardProc, g_modInstance, 0);
            g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, LowLevelMouseProc, g_modInstance, 0);
            continue;
        }
        TranslateMessage(&hmsg);
        DispatchMessageW(&hmsg);
    }
    if (g_mouseHook) { UnhookWindowsHookEx(g_mouseHook); g_mouseHook = nullptr; }
    if (g_kbdHook)   { UnhookWindowsHookEx(g_kbdHook); g_kbdHook = nullptr; }
    return 0;
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HRESULT workerCoHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    bool workerCoInited = SUCCEEDED(workerCoHr);
    g_clock.Init();
    LoadSettings();

    WNDCLASSEXW hostWc{}; hostWc.cbSize = sizeof(hostWc); hostWc.lpfnWndProc = HostWndProc;
    hostWc.hInstance = g_modInstance; hostWc.lpszClassName = kHostClassName;
    if (!RegisterClassExW(&hostWc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        SetEvent(g_initDoneEvent); if (workerCoInited) CoUninitialize(); return 1;
    }

    // CS_DBLCLKS enabled so double-click 2-point Arrow mode works cleanly!
    WNDCLASSEXW ovWc{}; ovWc.cbSize = sizeof(ovWc); ovWc.style = CS_DBLCLKS; ovWc.lpfnWndProc = OverlayWndProc;
    ovWc.hInstance = g_modInstance; ovWc.hCursor = nullptr; ovWc.lpszClassName = kOverlayClassName;
    if (!RegisterClassExW(&ovWc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
        UnregisterClassW(kHostClassName, g_modInstance); SetEvent(g_initDoneEvent); if (workerCoInited) CoUninitialize(); return 1;
    }

    HWND hostHwnd = CreateWindowExW(0, kHostClassName, L"", 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, g_modInstance, nullptr);
    if (!hostHwnd) {
        UnregisterClassW(kOverlayClassName, g_modInstance); UnregisterClassW(kHostClassName, g_modInstance);
        SetEvent(g_initDoneEvent); if (workerCoInited) CoUninitialize(); return 1;
    }
    g_hostWnd.store(hostHwnd, std::memory_order_release);
    AddClipboardFormatListener(hostHwnd);
    SweepStaleTempRecordings24h();
    SweepOcrTempDir();

    // Dedicated Low-Level Hook Thread (Microsoft Learn: isolates WH_KEYBOARD_LL/WH_MOUSE_LL from UI/BitBlt/PNG stalls)
    g_hookInitOk.store(false);
    g_hookInitEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hookThread = CreateThread(nullptr, 0, HookThreadProc, nullptr, 0, &g_hookThreadId);
    if (g_hookThread && g_hookInitEvent) WaitForSingleObject(g_hookInitEvent, 3000);
    if (g_hookInitEvent) { CloseHandle(g_hookInitEvent); g_hookInitEvent = nullptr; }
    if (!g_hookInitOk.load()) {
        if (g_hookThread) {
            if (g_hookThreadId) PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
            if (WaitForSingleObject(g_hookThread, 2000) == WAIT_TIMEOUT) {
                if (g_hookThreadId) PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
                WaitForSingleObject(g_hookThread, INFINITE);
            }
            CloseHandle(g_hookThread); g_hookThread = nullptr; g_hookThreadId = 0;
        }
        HWND hFail = g_hostWnd.exchange(nullptr, std::memory_order_acq_rel);
        if (hFail) DestroyWindow(hFail);
        UnregisterClassW(kOverlayClassName, g_modInstance); UnregisterClassW(kHostClassName, g_modInstance);
        SetEvent(g_initDoneEvent); if (workerCoInited) CoUninitialize(); return 1;
    }

    g_initSuccess.store(true);
    SetEvent(g_initDoneEvent);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageW(&msg); }

    // F03 + F29 + N16: Invalidate g_hostWnd under g_hostWndMtx so no worker can post during/after teardown.
    { std::lock_guard<std::mutex> lk(g_hostWndMtx); g_hostWnd.store(nullptr, std::memory_order_release); }
    // Drain any queued heap-allocated LPARAM payloads posted before WM_QUIT so zero memory leaks on unload
    {
        MSG qm{};
        while (PeekMessageW(&qm, nullptr, WM_APP_OCR_DONE, WM_APP_OCR_DONE, PM_REMOVE)) {
            delete reinterpret_cast<OcrDonePayload*>(qm.lParam);
        }
        while (PeekMessageW(&qm, nullptr, WM_APP_TRACK_TEMP_CLIP_REC, WM_APP_TRACK_TEMP_CLIP_REC, PM_REMOVE)) {
            auto* entry = reinterpret_cast<PendingClipTempRec*>(qm.lParam);
            if (entry) {
                if (!entry->path.empty()) DeleteFileW(entry->path.c_str());
                delete entry;
            }
        }
    }
    if (g_hookThread) {
        if (g_hookThreadId) PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
        if (WaitForSingleObject(g_hookThread, 2500) == WAIT_TIMEOUT) {
            Wh_Log(L"[F03] Waiting deterministically for HookThreadProc exit...");
            if (g_hookThreadId) PostThreadMessageW(g_hookThreadId, WM_QUIT, 0, 0);
            WaitForSingleObject(g_hookThread, INFINITE);
        }
        CloseHandle(g_hookThread); g_hookThread = nullptr; g_hookThreadId = 0;
    }
    SketchOverlay::DestroyAllPinnedWindows();
    g_overlay.Close();
    JoinAllAuxThreads(4500);
    SweepPendingClipTempRecs(false);
    SweepOcrTempDir();
    g_diag.LogSummary(L"ModUninit");
    UnregisterClassW(L"WhPrtScnRecBarClass", g_modInstance);
    UnregisterClassW(L"WhPrtScnRecTipClass", g_modInstance);
    UnregisterClassW(L"WhPrtScnPostRecReview", g_modInstance);
    UnregisterClassW(L"WhEnhancedSnipPinnedSnap", g_modInstance);
    if (IsWindow(hostHwnd)) DestroyWindow(hostHwnd);
    UnregisterClassW(kOverlayClassName, g_modInstance);
    UnregisterClassW(kHostClassName, g_modInstance);
    if (workerCoInited) CoUninitialize();
    return 0;
}

} // namespace

// ============================================================================
// Windhawk Tool Mod Callbacks
// ============================================================================

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&WhTool_ModInit),
        &g_modInstance);

    g_stopping.store(false); g_initSuccess.store(false);
    g_initDoneEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_initDoneEvent) return FALSE;

    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, &g_workerThreadId);
    if (!g_workerThread) { CloseHandle(g_initDoneEvent); g_initDoneEvent = nullptr; return FALSE; }

    WaitForSingleObject(g_initDoneEvent, 5000);
    CloseHandle(g_initDoneEvent); g_initDoneEvent = nullptr;

    if (!g_initSuccess.load()) {
        g_stopping.store(true);
        if (!PostToHostWnd(WM_APP_STOP_THREAD, 0, 0) && g_workerThreadId) {
            PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
        }
        if (WaitForSingleObject(g_workerThread, 3000) == WAIT_TIMEOUT) {
            if (g_workerThreadId) PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
            WaitForSingleObject(g_workerThread, INFINITE);
        }
        CloseHandle(g_workerThread); g_workerThread = nullptr; g_workerThreadId = 0;
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
    PostToHostWnd(WM_APP_RELOAD_SETTINGS, 0, 0);
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    g_stopping.store(true);
    if (!PostToHostWnd(WM_APP_STOP_THREAD, 0, 0) && g_workerThreadId) {
        PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
    }
    if (g_workerThread) {
        // F03: Never close worker handle or return to DLL unload while WorkerThreadProc is still running.
        if (WaitForSingleObject(g_workerThread, 6500) == WAIT_TIMEOUT) {
            Wh_Log(L"[F03] WorkerThreadProc still shutting down after 6.5s; waiting deterministically...");
            if (g_workerThreadId) PostThreadMessageW(g_workerThreadId, WM_QUIT, 0, 0);
            WaitForSingleObject(g_workerThread, INFINITE);
        }
        CloseHandle(g_workerThread); g_workerThread = nullptr; g_workerThreadId = 0;
    }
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
        LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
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

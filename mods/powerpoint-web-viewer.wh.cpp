// ==WindhawkMod==
// @id              powerpoint-web-viewer
// @name            PowerPoint Web Viewer
// @description     Embeds live web pages (localhost or HTTPS) inside PowerPoint (Office 2016–2024 & Microsoft 365) using WebView2 with automatic Chromium --app fallback
// @version         2.0.1.0
// @author          caotu2005
// @github          https://github.com/caotu2005
// @include         POWERPNT.EXE
// @compilerOptions -lole32 -loleaut32 -loleacc -luuid -ldwmapi -lgdi32 -ladvapi32
// ==/WindhawkMod==
// Build: 12

// ==WindhawkModReadme==
/*
# PowerPoint Web Viewer
**Version 2.0.1.0 (Build 12)** | **Languages:** English & Tiếng Việt

![PowerPoint Web Viewer Demo](https://raw.githubusercontent.com/caotu2k5/windhawk-mods-resources/main/powerpointwebviewer/demopp.png)

PowerPoint Web Viewer Demo

------------------------------

## English

Embeds live, interactive web pages (`http://localhost:...` or `https://...`) directly inside
Microsoft PowerPoint slide shapes using **Microsoft Edge WebView2**, with automatic fallback
to an installed Chromium browser (**Chrome, Brave, Vivaldi, Cốc Cốc, Opera, Chromium**) in
borderless `--app` mode when WebView2 Runtime or `WebView2Loader.dll` is unavailable.

Works in **Slide Show**, **Edit Mode (main canvas)**, and the **left navigation thumbnail strip**
with 0ms DWM cloak on close/minimize, Backstage View auto-hide, event-driven COM sync, and
Windows 10/11 restore-animation sync.

### Network Access & Security Disclosure
- **Which hosts are contacted:** Whatever `http://` or `https://` URL is placed inside a slide shape whose name or text starts with `WEBVIEW:` (there is no fixed host). By default (**`urlAccessPolicy = all`**), all `http://` and `https://` hosts are allowed — including in presentations received from others. You can restrict this in Mod Settings to **Localhost only (`localOnly`)**, **Localhost + Allowed hosts (`allowlist`)**, or **Disabled (`disabled`)**.
- **What is sent and received:** Standard browser HTTP/HTTPS requests (IP address, User-Agent, and cookies stored in the mod's per-user browser profile inside Windhawk's mod storage folder). Pages are rendered over the slide with JavaScript enabled.
- **When requests happen:** Automatically without an additional prompt as soon as a slide containing an allowed `WEBVIEW:` shape becomes the active slide in Normal View or Slide Show while PowerPoint is in the foreground (applies to any opened presentation whose URL matches your configured policy).
- **How to turn it off:** Set **URL access policy** to **Disabled** in Mod Settings, or press **`Ctrl + Alt + W`** (registered only while PowerPoint is in the foreground; can be disabled in Settings) to temporarily pause overlays.

### Compatibility & `WebView2Loader.dll`
- **Microsoft PowerPoint:** Office 2016, 2019, 2021, 2024, and Microsoft 365 (32-bit x86 & 64-bit x64, MSI & Click-to-Run) on Windows 10 and Windows 11.
- **Where to get `WebView2Loader.dll`:** Microsoft 365 typically ships `WebView2Loader.dll` in Office's Program Files folder. Note that the **WebView2 Runtime installer does not install `WebView2Loader.dll` globally**; if your PowerPoint installation does not include it, **Auto** mode automatically switches to the Chromium `--app` fallback. To use WebView2 on Office 2016/2019, you can extract the architecture-matched `WebView2Loader.dll` (`build\native\x64\` or `build\native\x86\`) from the official `Microsoft.Web.WebView2` NuGet package into a protected folder and set its full path in **Custom WebView2Loader.dll path**.

### Usage
1. In PowerPoint Edit Mode, insert a **Rectangle** shape and resize it to the desired area on your slide.
2. Set the target URL using either method (`http://` is auto-added for `localhost` / local IPs, `https://` for domains):
   - **Direct text:** Type `WEBVIEW:localhost:7860` or `WEBVIEW:https://example.com` inside the rectangle.
   - **Selection Pane (`Alt + F10`):** Rename the shape to `WEBVIEW:localhost:7860`.
3. If you want to restrict which hosts can be loaded (for example when opening presentations from untrusted sources), change **URL access policy** to **Localhost only**, **Localhost + Allowed hosts**, or **Disabled** in Mod Settings.
4. Press **`Ctrl + Alt + W`** while PowerPoint is focused to temporarily pause/hide overlays when editing the URL or resizing the shape.

---

## Tiếng Việt

Nhúng trực tiếp trang web tương tác (`http://localhost:...` hoặc `https://...`) vào khung hình
trên slide Microsoft PowerPoint bằng **Microsoft Edge WebView2**, tự động chuyển sang trình duyệt
nhân Chromium sẵn có (**Chrome, Brave, Vivaldi, Cốc Cốc, Opera, Chromium**) ở chế độ `--app`
không viền nếu thiếu WebView2 Runtime hoặc `WebView2Loader.dll`.

### Quyền truy cập mạng & Bảo mật
- **Máy chủ được kết nối:** Bất kỳ địa chỉ `http://` hoặc `https://` nào ghi trong shape có tên hoặc nội dung bắt đầu bằng `WEBVIEW:` (không cố định máy chủ). **Mặc định (`all`) cho phép tất cả địa chỉ `http://`/`https://`**, kể cả khi mở file `.pptx` của người khác. Bạn có thể giới hạn trong Cài đặt sang chỉ localhost (`localOnly`), danh sách tên miền cho phép (`allowlist`), hoặc tắt hẳn (`disabled`).
- **Dữ liệu gửi/nhận:** Yêu cầu trình duyệt thông thường (địa chỉ IP, User-Agent và cookie lưu trong thư mục hồ sơ riêng theo từng người dùng Windows trong vùng lưu trữ của Windhawk). Trang web được hiển thị kèm JavaScript đè lên khung slide.
- **Thời điểm kích hoạt:** Tự động tải không hỏi lại ngay khi slide có shape `WEBVIEW:` hợp lệ trở thành slide hiện tại (ở chế độ Chỉnh sửa hoặc Trình chiếu) khi PowerPoint đang ở cửa sổ nền trước.
- **Cách tắt:** Chọn **URL access policy = Disabled** trong Cài đặt mod, hoặc nhấn **`Ctrl + Alt + W`** (chỉ đăng ký khi PowerPoint đang focus, có thể tắt phím tắt trong Cài đặt) để tạm ẩn khung.

### Tương thích & `WebView2Loader.dll`
- **Microsoft PowerPoint:** Hỗ trợ Office 2016, 2019, 2021, 2024 và Microsoft 365 (32-bit x86 & 64-bit x64, MSI & Click-to-Run) trên Windows 10 và Windows 11.
- **Nguồn lấy `WebView2Loader.dll`:** Bộ cài WebView2 Runtime không tự cài `WebView2Loader.dll` cho toàn hệ thống; nếu bản Office (như Office 2016/2019) không kèm sẵn file này, chế độ **Auto** sẽ tự chuyển sang trình duyệt Chromium `--app`. Nếu muốn dùng WebView2, có thể lấy `WebView2Loader.dll` đúng kiến trúc (`x64`/`x86`) từ gói NuGet chính thức `Microsoft.Web.WebView2` và điền đường dẫn đầy đủ vào mục **Custom WebView2Loader.dll path**.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- urlAccessPolicy: all
  $name: URL access policy / Chính sách truy cập URL
  $description: >-
    Controls which hosts WEBVIEW: shapes are allowed to load. Defaults to all
    HTTP/HTTPS hosts; switch to Localhost only or Allowlist if you open
    untrusted presentations. / Kiểm soát tên miền được phép tải từ shape
    WEBVIEW:. Mặc định cho phép tất cả HTTP/HTTPS; có thể giới hạn chỉ localhost
    hoặc danh sách cho phép.
  $options:
  - all: All HTTP/HTTPS hosts / Tất cả HTTP/HTTPS
  - localOnly: Localhost only / Chỉ localhost
  - allowlist: Localhost + Allowed hosts / Localhost + Danh sách cho phép
  - disabled: Disabled (never load pages) / Tắt hẳn
- allowedHosts: ""
  $name: Allowed hosts (comma-separated) / Tên miền cho phép (ngăn cách dấu phẩy)
  $description: >-
    Hostnames allowed when URL access policy is set to "Localhost + Allowed
    hosts" (e.g. example.com, docs.google.com). Subdomains match automatically.
    / Danh sách tên miền cho phép khi dùng chế độ danh sách (ví dụ: example.com).
- engineMode: auto
  $name: Rendering engine / Công cụ hiển thị
  $description: >-
    Auto uses WebView2 when available and falls back to an installed Chromium
    browser (--app borderless) if WebView2 Runtime or WebView2Loader.dll is
    missing. / Tự động ưu tiên WebView2 và chuyển sang trình duyệt Chromium nếu
    thiếu WebView2.
  $options:
  - auto: Auto (WebView2 -> Chromium fallback) / Tự động
  - webview2: WebView2 only / Chỉ dùng WebView2
  - chromiumFallback: Force Chromium browser (--app) / Ép dùng trình duyệt Chromium
- customWebView2LoaderPath: ""
  $name: Custom WebView2Loader.dll path / Đường dẫn WebView2Loader.dll (tùy chọn)
  $description: >-
    Optional full path to an architecture-matched WebView2Loader.dll (for
    Office 2016/2019 installs without one). / Đường dẫn đầy đủ tới file
    WebView2Loader.dll đúng kiến trúc x64/x86 (tùy chọn).
- customBrowserPath: ""
  $name: Custom Chromium browser path / Đường dẫn trình duyệt Chromium (tùy chọn)
  $description: >-
    Optional full path to a Chromium browser executable (e.g.
    C:\Program Files\Google\Chrome\Application\chrome.exe) for fallback mode.
    Leave empty to auto-detect. / Đường dẫn file .exe của trình duyệt Chromium
    khi dùng chế độ fallback; để trống để tự dò.
- enableToggleHotkey: true
  $name: Enable Ctrl+Alt+W pause hotkey / Bật phím tắt Ctrl+Alt+W tạm ẩn
  $description: >-
    Registers Ctrl+Alt+W only while PowerPoint is in the foreground. Disable
    this if your keyboard layout uses AltGr+W to type a character. / Chỉ đăng
    ký phím tắt khi PowerPoint đang mở ở nền trước; tắt nếu bàn phím dùng AltGr+W.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <dwmapi.h>
#include <oleacc.h>
#include <ocidl.h>
#include <sddl.h>
#include <uiautomation.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cwctype>
#include <string>
#include <vector>

#ifndef PW_RENDERFULLCONTENT
#define PW_RENDERFULLCONTENT 0x00000002
#endif

#ifndef DWMWA_CLOAK
#define DWMWA_CLOAK 13
#endif

#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif

#ifndef DWMWCP_DONOTROUND
#define DWMWCP_DONOTROUND 1
#endif

#ifndef LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR
#define LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR 0x00000100
#endif

#ifndef LOAD_LIBRARY_SEARCH_SYSTEM32
#define LOAD_LIBRARY_SEARCH_SYSTEM32 0x00000800
#endif

// ============================================================================
// Minimal inline WebView2 COM interfaces (no external WebView2.h required)
// ============================================================================
struct WV2EventRegistrationToken {
    __int64 value;
};

struct ICoreWebView2;
struct ICoreWebView2Controller;
struct ICoreWebView2Environment;
struct ICoreWebView2EnvironmentOptions;

static const IID kIID_EnvHandler = {
    0x4e8a3389, 0xc9d8, 0x4bd2, {0xb6, 0xb5, 0x12, 0x4f, 0xee, 0x6c, 0xc1, 0x4d}
};
static const IID kIID_CtrlHandler = {
    0x6c4819f3, 0xc9b7, 0x4260, {0x81, 0x27, 0xc9, 0xf5, 0xbd, 0xe7, 0xf6, 0x8c}
};

struct ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Invoke(
        HRESULT errorCode,
        ICoreWebView2Environment* createdEnvironment) = 0;
};

struct ICoreWebView2CreateCoreWebView2ControllerCompletedHandler : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE Invoke(
        HRESULT errorCode,
        ICoreWebView2Controller* createdController) = 0;
};

struct ICoreWebView2Environment : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE CreateCoreWebView2Controller(
        HWND parentWindow,
        ICoreWebView2CreateCoreWebView2ControllerCompletedHandler* handler) = 0;
};

struct ICoreWebView2 : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE get_Settings(void** settings) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Source(LPWSTR* uri) = 0;
    virtual HRESULT STDMETHODCALLTYPE Navigate(LPCWSTR uri) = 0;
};

struct ICoreWebView2Controller : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE get_IsVisible(BOOL* isVisible) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_IsVisible(BOOL isVisible) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Bounds(RECT* bounds) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_Bounds(RECT bounds) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ZoomFactor(double* zoomFactor) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_ZoomFactor(double zoomFactor) = 0;
    virtual HRESULT STDMETHODCALLTYPE add_ZoomFactorChanged(void* eventHandler, WV2EventRegistrationToken* token) = 0;
    virtual HRESULT STDMETHODCALLTYPE remove_ZoomFactorChanged(WV2EventRegistrationToken token) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetBoundsAndZoomFactor(RECT bounds, double zoomFactor) = 0;
    virtual HRESULT STDMETHODCALLTYPE MoveFocus(int reason) = 0;
    virtual HRESULT STDMETHODCALLTYPE add_MoveFocusRequested(void* eventHandler, WV2EventRegistrationToken* token) = 0;
    virtual HRESULT STDMETHODCALLTYPE remove_MoveFocusRequested(WV2EventRegistrationToken token) = 0;
    virtual HRESULT STDMETHODCALLTYPE add_GotFocus(void* eventHandler, WV2EventRegistrationToken* token) = 0;
    virtual HRESULT STDMETHODCALLTYPE remove_GotFocus(WV2EventRegistrationToken token) = 0;
    virtual HRESULT STDMETHODCALLTYPE add_LostFocus(void* eventHandler, WV2EventRegistrationToken* token) = 0;
    virtual HRESULT STDMETHODCALLTYPE remove_LostFocus(WV2EventRegistrationToken token) = 0;
    virtual HRESULT STDMETHODCALLTYPE add_AcceleratorKeyPressed(void* eventHandler, WV2EventRegistrationToken* token) = 0;
    virtual HRESULT STDMETHODCALLTYPE remove_AcceleratorKeyPressed(WV2EventRegistrationToken token) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_ParentWindow(HWND* parentWindow) = 0;
    virtual HRESULT STDMETHODCALLTYPE put_ParentWindow(HWND parentWindow) = 0;
    virtual HRESULT STDMETHODCALLTYPE NotifyParentWindowPositionChanged() = 0;
    virtual HRESULT STDMETHODCALLTYPE Close() = 0;
    virtual HRESULT STDMETHODCALLTYPE get_CoreWebView2(ICoreWebView2** coreWebView2) = 0;
};

// ============================================================================
// Global state (UI/COM members accessed only on the dedicated STA worker thread)
// ============================================================================
constexpr UINT_PTR kTimerId = 1;
constexpr int kHotkeyToggleId = 1;
constexpr UINT kMsgReloadSettings = WM_APP + 1;
constexpr UINT kMsgComEvent = WM_APP + 2;
constexpr ULONGLONG kFallbackLaunchTimeoutMs = 12000;

enum class EngineMode {
    Auto = 0,
    WebView2Only = 1,
    ChromiumFallback = 2,
};

enum class UrlAccessPolicy {
    LocalOnly = 0,
    Allowlist = 1,
    All = 2,
    Disabled = 3,
};

struct ModSettings {
    UrlAccessPolicy urlAccessPolicy = UrlAccessPolicy::All;
    std::vector<std::wstring> allowedHosts;
    EngineMode engineMode = EngineMode::Auto;
    std::wstring customWebView2LoaderPath;
    std::wstring customBrowserPath;
    bool enableToggleHotkey = true;
};

ModSettings g_settings{};
constexpr UINT kPollIntervalMs = 33;                // ~30Hz cheap Win32 window-geometry sync
constexpr ULONGLONG kComPollActiveMs = 150;         // Throttled COM sync when overlay is visible
constexpr ULONGLONG kComPollIdleMs = 400;           // Low-overhead COM sync when idle (event-driven)
constexpr ULONGLONG kSnapshotIntervalMs = 1500;
constexpr ULONGLONG kWin11RestoreAnimMs = 240;  // Wait for Windows 11 DWM restore zoom animation
constexpr wchar_t kOverlayClass[] = L"PowerPointWebViewerOverlayClass";
constexpr wchar_t kThumbClass[] = L"PowerPointWebViewerThumbClass";

struct WebShapeInfo {
    bool found = false;
    std::wstring url;
    float left = 0.0f;
    float top = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
};

std::atomic<bool> g_unloading{false};
std::atomic<HWND> g_atomicOverlayWnd{nullptr};
std::atomic<HWND> g_atomicThumbWnd{nullptr};
std::atomic<HWND> g_atomicFallbackWnd{nullptr};
HANDLE g_hWorkerThread = nullptr;
DWORD g_workerThreadId = 0;

HWND g_hOverlayWnd = nullptr;
HWND g_hThumbOverlayWnd = nullptr;
HTHUMBNAIL g_hDwmThumb = nullptr;
HWINEVENTHOOK g_hWinEventHook = nullptr;
HWINEVENTHOOK g_hMinEventHook = nullptr;
HWINEVENTHOOK g_hMoveSizeEventHook = nullptr;
HWINEVENTHOOK g_hCaptureEventHook = nullptr;
HWINEVENTHOOK g_hFgEventHook = nullptr;
HWND g_hAudienceScreenWnd = nullptr;
IUIAutomation* g_pUia = nullptr;

ICoreWebView2Controller* g_webController = nullptr;
ICoreWebView2* g_webView = nullptr;
std::wstring g_currentUrl;
std::wstring g_navigatedUrl;
RECT g_lastTarget = {0, 0, 0, 0};
RECT g_lastThumbTarget = {0, 0, 0, 0};
double g_targetZoomFactor = 1.0;
double g_appliedZoomFactor = -1.0;
ULONGLONG g_restoreAnimUntilTick = 0;
bool g_inMoveSizeLoop = false;
bool g_isDraggingSplitter = false;
ULONGLONG g_dragSettleUntilTick = 0;
constexpr ULONGLONG kDragSettleMs = 120;

// Cached exact slide canvas bounds in Edit Mode (captured on ANY slide whenever Slide Pane is active)
bool g_hasCachedEditSlideBox = false;
RECT g_cachedEditSlideBox = {0, 0, 0, 0};
RECT g_cachedEditFrameRect = {0, 0, 0, 0};
RECT g_cachedEditWorkspaceRect = {0, 0, 0, 0};
LONG g_cachedSplitH = -1;
LONG g_cachedSplitV = -1;
LONG g_cachedEditZoom = -1;
RECT g_lastPolledFrameRect = {0, 0, 0, 0};

HBITMAP g_hCachedSnapBmp = nullptr;
int g_cachedSnapW = 0;
int g_cachedSnapH = 0;
ULONGLONG g_lastSnapTick = 0;

int g_cachedWebSlideIndex = 0;
WebShapeInfo g_cachedWebShape{};

bool g_isInitializing = false;
bool g_isVisible = false;
bool g_isThumbVisible = false;
bool g_useLiveDwmThumb = false;
bool g_isPaused = false;
bool g_hotkeyRegistered = false;
bool g_loggedMissingDll = false;
bool g_loggedThumbDebug = false;

// Cached PowerPoint COM Application + EApplication event sink + shape/UIA caches
IDispatch* g_pCachedApp = nullptr;
IConnectionPoint* g_pAppConnPoint = nullptr;
DWORD g_appEventCookie = 0;
bool g_comDirty = true;
bool g_shapesDirty = true;
bool g_thumbDirty = true;
bool g_inPaneProbe = false;

// Cached shape scan for the current slide (avoids rescanning Shapes on every poll)
bool g_hasScannedSlide = false;
int g_scannedSlideId = -1;
int g_scannedSlideIndex = -1;
LONG g_scannedShapeCount = -1;
WebShapeInfo g_scannedSlideShape{};

// Cached UIA thumbnail rect (only re-runs FindAll when strip/frame geometry or slide changes)
bool g_hasCachedUiaThumb = false;
int g_cachedUiaSlideIndex = -1;
RECT g_cachedUiaStrip = {0, 0, 0, 0};
RECT g_cachedUiaFrame = {0, 0, 0, 0};
RECT g_cachedUiaThumbRect = {0, 0, 0, 0};

// Automatic Chromium --app fallback state (STA worker thread only, except g_atomicFallbackWnd)
bool g_wv2Unavailable = false;
bool g_usingFallbackBrowser = false;
bool g_fallbackLaunching = false;
bool g_loggedNoFallbackBrowser = false;
HANDLE g_hFallbackJob = nullptr;
HANDLE g_hFallbackProc = nullptr;
DWORD g_fallbackPid = 0;
HWND g_hFallbackWnd = nullptr;
HWND g_dwmThumbSourceWnd = nullptr;
std::wstring g_fallbackUrl;
std::wstring g_fallbackBrowserPath;
ULONGLONG g_fallbackLaunchTick = 0;

void PollPowerPoint();
void ActivateChromiumFallback(const std::wstring& reason);
void StopFallbackBrowser();
HWND GetActiveMainOverlayWnd();
void UpdateHotkeyRegistration(bool shouldRegister);
void ReleaseCachedPowerPointApp();

// ============================================================================
// 0ms DWM Cloak Helper (bypasses worker thread queue even if COM is busy)
// ============================================================================
void SetWindowDwmCloak(HWND hwnd, bool cloak) {
    if (!hwnd) return;
    BOOL val = cloak ? TRUE : FALSE;
    DwmSetWindowAttribute(hwnd, DWMWA_CLOAK, &val, sizeof(val));
}

void InstantCloakOverlaysCrossThread() {
    HWND hOv = g_atomicOverlayWnd.load();
    HWND hTh = g_atomicThumbWnd.load();
    HWND hFb = g_atomicFallbackWnd.load();
    if (hOv) {
        SetWindowDwmCloak(hOv, true);
        ShowWindowAsync(hOv, SW_HIDE);
    }
    if (hFb) {
        SetWindowDwmCloak(hFb, true);
        ShowWindowAsync(hFb, SW_HIDE);
    }
    if (hTh) {
        SetWindowDwmCloak(hTh, true);
        ShowWindowAsync(hTh, SW_HIDE);
    }
}

// ============================================================================
// Synchronous UI-Thread Hooks on PowerPoint's ShowWindow & DestroyWindow
// ============================================================================
using ShowWindow_t = decltype(&ShowWindow);
using DestroyWindow_t = decltype(&DestroyWindow);
ShowWindow_t pOriginalShowWindow = nullptr;
DestroyWindow_t pOriginalDestroyWindow = nullptr;

bool IsPowerPointHostWindow(HWND hWnd) {
    if (!hWnd) return false;
    if (hWnd == g_atomicOverlayWnd.load() ||
        hWnd == g_atomicThumbWnd.load() ||
        hWnd == g_atomicFallbackWnd.load()) return false;
    wchar_t cls[64]{};
    if (!GetClassNameW(hWnd, cls, 64)) return false;
    return wcscmp(cls, L"PPTFrameClass") == 0 || wcscmp(cls, L"screenClass") == 0;
}

BOOL WINAPI ShowWindow_Hook(HWND hWnd, int nCmdShow) {
    if ((nCmdShow == SW_HIDE || nCmdShow == SW_MINIMIZE ||
         nCmdShow == SW_SHOWMINIMIZED || nCmdShow == SW_FORCEMINIMIZE) &&
        IsPowerPointHostWindow(hWnd)) {
        InstantCloakOverlaysCrossThread();
    }
    return pOriginalShowWindow(hWnd, nCmdShow);
}

BOOL WINAPI DestroyWindow_Hook(HWND hWnd) {
    if (IsPowerPointHostWindow(hWnd)) {
        InstantCloakOverlaysCrossThread();
    }
    return pOriginalDestroyWindow(hWnd);
}

// ============================================================================
// WebView2 COM Callbacks
// ============================================================================
class ControllerCompletedHandler : public ICoreWebView2CreateCoreWebView2ControllerCompletedHandler {
    LONG m_refCount = 1;

public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, kIID_CtrlHandler)) {
            *ppv = static_cast<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_refCount); }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG c = InterlockedDecrement(&m_refCount);
        if (c == 0) delete this;
        return c;
    }

    HRESULT STDMETHODCALLTYPE Invoke(HRESULT result, ICoreWebView2Controller* controller) override {
        g_isInitializing = false;
        if (FAILED(result) || !controller) {
            Wh_Log(L"[PPTWebViewer] CreateCoreWebView2Controller failed: 0x%08X", static_cast<unsigned>(result));
            ActivateChromiumFallback(L"CreateCoreWebView2Controller failed");
            return S_OK;
        }

        g_webController = controller;
        g_webController->AddRef();
        g_webController->get_CoreWebView2(&g_webView);

        RECT bounds = {
            0, 0,
            g_lastTarget.right - g_lastTarget.left,
            g_lastTarget.bottom - g_lastTarget.top
        };
        g_webController->SetBoundsAndZoomFactor(bounds, g_targetZoomFactor);
        g_appliedZoomFactor = g_targetZoomFactor;
        g_webController->put_IsVisible(g_isVisible ? TRUE : FALSE);

        if (g_webView && !g_currentUrl.empty()) {
            g_navigatedUrl = g_currentUrl;
            Wh_Log(L"[PPTWebViewer] Navigating to: %s (zoom=%.2f)", g_currentUrl.c_str(), g_targetZoomFactor);
            g_webView->Navigate(g_currentUrl.c_str());
        }
        return S_OK;
    }
};

class EnvCompletedHandler : public ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler {
    LONG m_refCount = 1;

public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, kIID_EnvHandler)) {
            *ppv = static_cast<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_refCount); }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG c = InterlockedDecrement(&m_refCount);
        if (c == 0) delete this;
        return c;
    }

    HRESULT STDMETHODCALLTYPE Invoke(HRESULT result, ICoreWebView2Environment* env) override {
        if (FAILED(result) || !env || !g_hOverlayWnd) {
            Wh_Log(L"[PPTWebViewer] CreateEnvironment failed: 0x%08X", static_cast<unsigned>(result));
            g_isInitializing = false;
            ActivateChromiumFallback(L"CreateCoreWebView2Environment failed");
            return S_OK;
        }
        auto* ctrlHandler = new ControllerCompletedHandler();
        HRESULT hr = env->CreateCoreWebView2Controller(g_hOverlayWnd, ctrlHandler);
        ctrlHandler->Release();
        if (FAILED(hr)) {
            Wh_Log(L"[PPTWebViewer] CreateController call failed: 0x%08X", static_cast<unsigned>(hr));
            g_isInitializing = false;
            ActivateChromiumFallback(L"CreateCoreWebView2Controller call failed");
        }
        return S_OK;
    }
};

// ============================================================================
// COM & Win32 Helpers
// ============================================================================
enum class DispidSlot : int {
    App_ActivePresentation = 0,
    App_SlideShowWindows,
    App_ActiveWindow,
    Pres_PageSetup,
    PageSetup_SlideWidth,
    PageSetup_SlideHeight,
    SSWins_Count,
    SSWins_Item,
    SSWin_HWND,
    SSWin_View,
    SSView_Slide,
    DocWin_ViewType,
    DocWin_ActivePane,
    DocWin_Panes,
    Panes_Count,
    Panes_Item,
    Pane_Activate,
    DocWin_SplitHorizontal,
    DocWin_SplitVertical,
    DocWin_View,
    DocWin_Selection,
    DocWin_PointsToScreenPixelsX,
    DocWin_PointsToScreenPixelsY,
    Pane_ViewType,
    View_Slide,
    View_Zoom,
    Sel_Type,
    Sel_SlideRange,
    SlideRange_Count,
    SlideRange_Item,
    Slide_SlideIndex,
    Slide_SlideID,
    Slide_Shapes,
    Shapes_Count,
    Shapes_Item,
    Shape_Name,
    Shape_HasTextFrame,
    Shape_TextFrame,
    Shape_Left,
    Shape_Top,
    Shape_Width,
    Shape_Height,
    TextFrame_TextRange,
    TextRange_Text,
    Count
};

DISPID g_dispidCache[static_cast<int>(DispidSlot::Count)];
bool g_dispidValid[static_cast<int>(DispidSlot::Count)]{};

void ResetDispidCache() {
    for (int i = 0; i < static_cast<int>(DispidSlot::Count); i++) {
        g_dispidValid[i] = false;
    }
}

HRESULT AutoWrapCached(DispidSlot slot, int autoType, VARIANT* pvResult, IDispatch* pDisp, LPCOLESTR ptName, int cArgs...) {
    if (!pDisp) return E_INVALIDARG;
    int idx = static_cast<int>(slot);
    DISPID dispID = DISPID_UNKNOWN;
    if (idx >= 0 && idx < static_cast<int>(DispidSlot::Count) && g_dispidValid[idx]) {
        dispID = g_dispidCache[idx];
    } else {
        LPOLESTR name = const_cast<LPOLESTR>(ptName);
        HRESULT hrName = pDisp->GetIDsOfNames(IID_NULL, &name, 1, LOCALE_USER_DEFAULT, &dispID);
        if (FAILED(hrName)) return hrName;
        if (idx >= 0 && idx < static_cast<int>(DispidSlot::Count)) {
            g_dispidCache[idx] = dispID;
            g_dispidValid[idx] = true;
        }
    }

    VARIANT argsBuf[4]{};
    va_list marker;
    va_start(marker, cArgs);
    for (int i = 0; i < cArgs && i < 4; i++) {
        argsBuf[i] = va_arg(marker, VARIANT);
    }
    va_end(marker);

    DISPPARAMS dp = {argsBuf, nullptr, static_cast<UINT>(cArgs), 0};
    DISPID dispidNamed = DISPID_PROPERTYPUT;
    if (autoType & DISPATCH_PROPERTYPUT) {
        dp.cNamedArgs = 1;
        dp.rgdispidNamedArgs = &dispidNamed;
    }

    HRESULT hr = pDisp->Invoke(dispID, IID_NULL, LOCALE_SYSTEM_DEFAULT, autoType, &dp, pvResult, nullptr, nullptr);
    if (hr == DISP_E_MEMBERNOTFOUND && idx >= 0 && idx < static_cast<int>(DispidSlot::Count)) {
        g_dispidValid[idx] = false;
    }
    return hr;
}

// PowerPoint EApplication outgoing event interface ({914934C2-5A91-11CF-8700-00AA0060263B})
static const IID kIID_PowerPointEApplication = {
    0x914934C2, 0x5A91, 0x11CF, {0x87, 0x00, 0x00, 0xAA, 0x00, 0x60, 0x26, 0x3B}
};

class PptEventSink : public IDispatch {
    LONG m_refCount = 1;

public:
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IDispatch) ||
            IsEqualIID(riid, kIID_PowerPointEApplication)) {
            *ppv = static_cast<IDispatch*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&m_refCount); }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG c = InterlockedDecrement(&m_refCount);
        if (c == 0) delete this;
        return c;
    }

    HRESULT STDMETHODCALLTYPE GetTypeInfoCount(UINT* pctinfo) override {
        if (pctinfo) *pctinfo = 0;
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE GetTypeInfo(UINT, LCID, ITypeInfo**) override { return E_NOTIMPL; }

    HRESULT STDMETHODCALLTYPE GetIDsOfNames(REFIID, LPOLESTR*, UINT, LCID, DISPID*) override {
        return E_NOTIMPL;
    }

    HRESULT STDMETHODCALLTYPE Invoke(
        DISPID dispIdMember, REFIID, LCID, WORD,
        DISPPARAMS*, VARIANT*, EXCEPINFO*, UINT*) override {
        // WindowSelectionChange(2001), PresentationClose(2004), PresentationOpen(2006),
        // NewPresentation(2007), PresentationNewSlide(2008), WindowActivate(2009),
        // WindowDeactivate(2010), SlideShowBegin(2011), SlideShowNextSlide(2013),
        // SlideShowEnd(2014), SlideSelectionChanged(2016)
        if (g_inPaneProbe) return S_OK;
        switch (dispIdMember) {
            case 2001:
            case 2004:
            case 2006:
            case 2007:
            case 2008:
            case 2009:
            case 2010:
            case 2011:
            case 2013:
            case 2014:
            case 2016:
                g_comDirty = true;
                g_shapesDirty = true;
                g_thumbDirty = true;
                if (HWND hOv = g_atomicOverlayWnd.load()) {
                    PostMessageW(hOv, kMsgComEvent, 0, 0);
                }
                break;
            default:
                break;
        }
        return S_OK;
    }
};

void ReleaseCachedPowerPointApp() {
    if (g_pAppConnPoint) {
        if (g_appEventCookie) {
            g_pAppConnPoint->Unadvise(g_appEventCookie);
            g_appEventCookie = 0;
        }
        g_pAppConnPoint->Release();
        g_pAppConnPoint = nullptr;
    }
    if (g_pCachedApp) {
        g_pCachedApp->Release();
        g_pCachedApp = nullptr;
    }
    g_hasScannedSlide = false;
    ResetDispidCache();
}

double VariantToDouble(const VARIANT& v, double fallback = 0.0) {
    switch (v.vt) {
        case VT_R4:   return static_cast<double>(v.fltVal);
        case VT_R8:   return v.dblVal;
        case VT_I4:   return static_cast<double>(v.lVal);
        case VT_I2:   return static_cast<double>(v.iVal);
        case VT_UI4:  return static_cast<double>(v.ulVal);
        case VT_INT:  return static_cast<double>(v.intVal);
        case VT_I8:   return static_cast<double>(v.llVal);
        default:      return fallback;
    }
}

LONG VariantToLong(const VARIANT& v, LONG fallback = 0) {
    switch (v.vt) {
        case VT_I4:   return v.lVal;
        case VT_I2:   return static_cast<LONG>(v.iVal);
        case VT_UI4:  return static_cast<LONG>(v.ulVal);
        case VT_INT:  return static_cast<LONG>(v.intVal);
        case VT_BOOL: return v.boolVal != VARIANT_FALSE ? 1 : 0;
        case VT_I8:   return static_cast<LONG>(v.llVal);
        case VT_R4:   return static_cast<LONG>(std::round(v.fltVal));
        case VT_R8:   return static_cast<LONG>(std::round(v.dblVal));
        default:      return fallback;
    }
}

bool VariantToHwnd(const VARIANT& v, HWND* outHwnd) {
    if (!outHwnd) return false;
    LONG_PTR raw = 0;
    switch (v.vt) {
        case VT_I4:   raw = static_cast<LONG_PTR>(v.lVal); break;
        case VT_UI4:  raw = static_cast<LONG_PTR>(v.ulVal); break;
        case VT_INT:  raw = static_cast<LONG_PTR>(v.intVal); break;
        case VT_I8:   raw = static_cast<LONG_PTR>(v.llVal); break;
        case VT_UI8:  raw = static_cast<LONG_PTR>(v.ullVal); break;
        default:      return false;
    }
    HWND h = reinterpret_cast<HWND>(raw);
    if (!h || !IsWindow(h)) return false;
    *outHwnd = h;
    return true;
}

double GetWindowDpi(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static GetDpiForWindow_t pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi >= 72 && dpi <= 480) {
            return static_cast<double>(dpi);
        }
    }
    HDC hdc = GetDC(hwnd);
    double dpi = 96.0;
    if (hdc) {
        int px = GetDeviceCaps(hdc, LOGPIXELSX);
        if (px >= 72 && px <= 480) dpi = static_cast<double>(px);
        ReleaseDC(hwnd, hdc);
    }
    return dpi;
}

double ComputeFullscreenRefScale(HWND hRefWnd, double slideW, double slideH) {
    if (slideW <= 0 || slideH <= 0) return 1.0;
    HMONITOR hMon = MonitorFromWindow(hRefWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{sizeof(mi)};
    if (hMon && GetMonitorInfoW(hMon, &mi)) {
        double monW = static_cast<double>(mi.rcMonitor.right - mi.rcMonitor.left);
        double monH = static_cast<double>(mi.rcMonitor.bottom - mi.rcMonitor.top);
        if (monW > 0 && monH > 0) {
            double sx = monW / slideW;
            double sy = monH / slideH;
            return (sx < sy) ? sx : sy;
        }
    }
    return 1.0;
}

bool RectsEqual(const RECT& a, const RECT& b) {
    return a.left == b.left && a.top == b.top && a.right == b.right && a.bottom == b.bottom;
}

bool IsWindowCloaked(HWND hwnd) {
    if (!hwnd) return false;
    DWORD cloaked = 0;
    if (SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked)))) {
        return cloaked != 0;
    }
    return false;
}

struct EnumTarget {
    DWORD pid;
    const wchar_t* className;
    HWND result;
};

BOOL CALLBACK EnumVisibleWndProc(HWND hwnd, LPARAM lParam) {
    auto* t = reinterpret_cast<EnumTarget*>(lParam);
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != t->pid || !IsWindowVisible(hwnd)) return TRUE;

    wchar_t cls[64]{};
    GetClassNameW(hwnd, cls, 64);
    if (wcscmp(cls, t->className) == 0) {
        t->result = hwnd;
        return FALSE;
    }
    return TRUE;
}

struct ChildPaneInfo {
    HWND hwnd;
    int kind;  // 1=paneClassDC, 2=mdiClass, 3=MDIClient, 4=NetUIHWND
    RECT rc;
};

struct PaneList {
    std::vector<ChildPaneInfo> panes;
};

BOOL CALLBACK EnumPaneProc(HWND hwnd, LPARAM lParam) {
    if (!IsWindowVisible(hwnd)) return TRUE;
    wchar_t cls[64]{};
    GetClassNameW(hwnd, cls, 64);
    int kind = 0;
    if (wcscmp(cls, L"paneClassDC") == 0) kind = 1;
    else if (wcscmp(cls, L"mdiClass") == 0) kind = 2;
    else if (wcscmp(cls, L"MDIClient") == 0) kind = 3;
    else if (wcscmp(cls, L"NetUIHWND") == 0) kind = 4;

    if (kind != 0) {
        RECT rc{};
        if (GetWindowRect(hwnd, &rc)) {
            auto* list = reinterpret_cast<PaneList*>(lParam);
            list->panes.push_back({hwnd, kind, rc});
        }
    }
    return TRUE;
}

HWND FindVisibleProcessWindow(const wchar_t* className) {
    EnumTarget t{GetCurrentProcessId(), className, nullptr};
    EnumWindows(EnumVisibleWndProc, reinterpret_cast<LPARAM>(&t));
    return t.result;
}

HWND FindVisibleSlideShowWindow() {
    if (g_hAudienceScreenWnd && IsWindow(g_hAudienceScreenWnd) && IsWindowVisible(g_hAudienceScreenWnd)) {
        return g_hAudienceScreenWnd;
    }
    return FindVisibleProcessWindow(L"screenClass");
}

bool IsSlideShowFlyoutClass(HWND hwnd) {
    if (!hwnd) return false;
    wchar_t cls[128]{};
    if (!GetClassNameW(hwnd, cls, 128)) return false;

    static const wchar_t* kFlyoutClasses[] = {
        L"Windows.UI.Core.CoreWindow",
        L"XamlExplorerHostIslandWindow",
        L"TopLevelWindowForOverflowXamlIsland",
        L"Shell_TrayWnd",
        L"Shell_SecondaryTrayWnd",
        L"NotifyIconOverflowWindow",
        L"ControlCenterWindow",
        L"PopupHost"
    };
    for (const wchar_t* name : kFlyoutClasses) {
        if (wcscmp(cls, name) == 0) return true;
    }
    return false;
}

bool IsOurOverlay(HWND hwnd) {
    if (!hwnd) return false;
    HWND root = GetAncestor(hwnd, GA_ROOT);
    HWND rootOwner = GetAncestor(hwnd, GA_ROOTOWNER);
    if (g_hOverlayWnd && (hwnd == g_hOverlayWnd || root == g_hOverlayWnd || rootOwner == g_hOverlayWnd)) {
        return true;
    }
    if (g_hFallbackWnd && IsWindow(g_hFallbackWnd) &&
        (hwnd == g_hFallbackWnd || root == g_hFallbackWnd || rootOwner == g_hFallbackWnd)) {
        return true;
    }
    if (g_hThumbOverlayWnd && (hwnd == g_hThumbOverlayWnd || root == g_hThumbOverlayWnd)) {
        return true;
    }
    return false;
}

bool ShouldKeepVisibleForSlideShow(HWND hScreen, HWND* outPopupAbove) {
    if (outPopupAbove) *outPopupAbove = nullptr;
    if (!hScreen || !IsWindowVisible(hScreen) || IsIconic(hScreen) || IsWindowCloaked(hScreen)) return false;

    HWND hFg = GetForegroundWindow();
    if (!hFg) return true;

    HWND hFgRoot = GetAncestor(hFg, GA_ROOT);
    HWND hFgRootOwner = GetAncestor(hFg, GA_ROOTOWNER);

    if (hFg == hScreen || hFgRoot == hScreen || hFgRootOwner == hScreen) return true;
    if (IsOurOverlay(hFg)) return true;

    DWORD fgPid = 0;
    GetWindowThreadProcessId(hFgRoot ? hFgRoot : hFg, &fgPid);
    if (fgPid == GetCurrentProcessId()) {
        wchar_t cls[64]{};
        GetClassNameW(hFgRoot ? hFgRoot : hFg, cls, 64);
        if (wcscmp(cls, L"PPTFrameClass") != 0) {
            if (outPopupAbove) *outPopupAbove = hFgRoot ? hFgRoot : hFg;
            return true;
        }
    }

    if (IsSlideShowFlyoutClass(hFg) || IsSlideShowFlyoutClass(hFgRoot)) {
        if (outPopupAbove) *outPopupAbove = hFgRoot ? hFgRoot : hFg;
        return true;
    }

    HMONITOR hMonScreen = MonitorFromWindow(hScreen, MONITOR_DEFAULTTONEAREST);
    HMONITOR hMonFg = MonitorFromWindow(hFgRoot ? hFgRoot : hFg, MONITOR_DEFAULTTONEAREST);
    if (hMonScreen && hMonFg && hMonScreen != hMonFg) return true;

    return false;
}

bool IsBackstageViewOpen(HWND hFrame) {
    if (!hFrame) return false;
    HWND hBackstage = FindWindowExW(hFrame, nullptr, L"FullpageUIHost", nullptr);
    if (hBackstage && IsWindowVisible(hBackstage)) {
        RECT rc{};
        if (GetWindowRect(hBackstage, &rc) && (rc.right - rc.left) > 200 && (rc.bottom - rc.top) > 200) {
            return true;
        }
    }
    return false;
}

bool ShouldKeepVisibleForEditMode(HWND hFrame, HWND* outPopupAbove) {
    if (outPopupAbove) *outPopupAbove = nullptr;
    if (!hFrame || !IsWindowVisible(hFrame) || IsIconic(hFrame) || IsWindowCloaked(hFrame)) return false;
    if (IsBackstageViewOpen(hFrame)) return false;

    HWND hFg = GetForegroundWindow();
    if (!hFg) return false;

    HWND hFgRoot = GetAncestor(hFg, GA_ROOT);
    HWND hFgRootOwner = GetAncestor(hFg, GA_ROOTOWNER);

    if (hFg == hFrame || hFgRoot == hFrame || hFgRootOwner == hFrame) return true;
    if (IsOurOverlay(hFg)) return true;

    DWORD fgPid = 0;
    GetWindowThreadProcessId(hFgRoot ? hFgRoot : hFg, &fgPid);
    if (fgPid == GetCurrentProcessId()) {
        if (outPopupAbove) *outPopupAbove = hFgRoot ? hFgRoot : hFg;
        return true;
    }

    return false;
}

IDispatch* GetPowerPointApp() {
    if (g_pCachedApp) {
        return g_pCachedApp;
    }

    static bool s_clsidResolved = false;
    static CLSID s_candidates[3]{};
    static int s_candidateCount = 0;

    if (!s_clsidResolved) {
        s_clsidResolved = true;
        static const CLSID kClsidPowerPointApp = {
            0x91493441, 0x5A91, 0x11CF, {0x87, 0x00, 0x00, 0xAA, 0x00, 0x60, 0x26, 0x3B}
        };
        if (SUCCEEDED(CLSIDFromProgID(L"PowerPoint.Application", &s_candidates[s_candidateCount]))) {
            s_candidateCount++;
        }
        if (SUCCEEDED(CLSIDFromProgID(L"PowerPoint.Application.16", &s_candidates[s_candidateCount]))) {
            if (s_candidateCount == 0 || !IsEqualCLSID(s_candidates[s_candidateCount], s_candidates[0])) {
                s_candidateCount++;
            }
        }
        bool hasCanonical = false;
        for (int i = 0; i < s_candidateCount; i++) {
            if (IsEqualCLSID(s_candidates[i], kClsidPowerPointApp)) hasCanonical = true;
        }
        if (!hasCanonical && s_candidateCount < 3) {
            s_candidates[s_candidateCount++] = kClsidPowerPointApp;
        }
    }

    for (int i = 0; i < s_candidateCount; i++) {
        IUnknown* pUnk = nullptr;
        if (SUCCEEDED(GetActiveObject(s_candidates[i], nullptr, &pUnk)) && pUnk) {
            IDispatch* pApp = nullptr;
            pUnk->QueryInterface(IID_IDispatch, reinterpret_cast<void**>(&pApp));
            pUnk->Release();
            if (pApp) {
                g_pCachedApp = pApp;
                // Attach EApplication event sink via IConnectionPointContainer
                IConnectionPointContainer* pCpc = nullptr;
                if (SUCCEEDED(pApp->QueryInterface(IID_IConnectionPointContainer, reinterpret_cast<void**>(&pCpc))) && pCpc) {
                    IConnectionPoint* pCp = nullptr;
                    if (SUCCEEDED(pCpc->FindConnectionPoint(kIID_PowerPointEApplication, &pCp)) && pCp) {
                        auto* sink = new PptEventSink();
                        DWORD cookie = 0;
                        if (SUCCEEDED(pCp->Advise(sink, &cookie))) {
                            g_pAppConnPoint = pCp;
                            g_appEventCookie = cookie;
                        } else {
                            pCp->Release();
                        }
                        sink->Release();
                    }
                    pCpc->Release();
                }
                return g_pCachedApp;
            }
        }
    }
    return nullptr;
}

std::wstring TrimWhitespace(const std::wstring& s) {
    size_t start = s.find_first_not_of(L" \t\r\n");
    if (start == std::wstring::npos) return L"";
    size_t end = s.find_last_not_of(L" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::wstring ToLowerCopy(const std::wstring& s) {
    std::wstring out = s;
    for (wchar_t& ch : out) ch = static_cast<wchar_t>(towlower(ch));
    return out;
}

// Only plain http(s) URLs; rejects characters that could break out of the
// quoted --app="..." argument.
bool IsSafeWebUrl(const std::wstring& url) {
    std::wstring lower = ToLowerCopy(url);
    if (lower.rfind(L"http://", 0) != 0 && lower.rfind(L"https://", 0) != 0) {
        return false;
    }
    for (wchar_t c : url) {
        if (c <= L' ' || c == L'"' || c == L'\\') {
            return false;
        }
    }
    // Reject incomplete single-label hosts while typing (allow localhost, [::1], or dotted domains/IPs)
    size_t schemeEnd = url.find(L"://");
    if (schemeEnd == std::wstring::npos) return false;
    size_t hostStart = schemeEnd + 3;
    size_t authorityEnd = url.find_first_of(L"/?#", hostStart);
    std::wstring authority = (authorityEnd == std::wstring::npos)
                                 ? url.substr(hostStart)
                                 : url.substr(hostStart, authorityEnd - hostStart);
    size_t atPos = authority.rfind(L'@');
    if (atPos != std::wstring::npos) authority = authority.substr(atPos + 1);
    if (authority.empty()) return false;
    std::wstring host = authority;
    if (host.front() == L'[') {
        size_t rb = host.find(L']');
        if (rb == std::wstring::npos) return false;
        host = host.substr(0, rb + 1);
    } else {
        size_t colon = host.find(L':');
        if (colon != std::wstring::npos) host = host.substr(0, colon);
    }
    std::wstring hostLower = ToLowerCopy(host);
    if (hostLower != L"localhost" && hostLower != L"[::1]" && hostLower.find(L'.') == std::wstring::npos) {
        return false;
    }
    return true;
}

std::wstring ExtractHostLower(const std::wstring& url) {
    size_t schemeEnd = url.find(L"://");
    if (schemeEnd == std::wstring::npos) return L"";
    size_t hostStart = schemeEnd + 3;
    if (hostStart >= url.size()) return L"";

    size_t authorityEnd = url.find_first_of(L"/?#", hostStart);
    std::wstring authority = (authorityEnd == std::wstring::npos)
                                 ? url.substr(hostStart)
                                 : url.substr(hostStart, authorityEnd - hostStart);

    // Strip userinfo if present (user:pass@host)
    size_t atPos = authority.rfind(L'@');
    if (atPos != std::wstring::npos) {
        authority = authority.substr(atPos + 1);
    }
    if (authority.empty()) return L"";

    std::wstring host;
    if (authority.front() == L'[') {
        size_t closeBracket = authority.find(L']');
        if (closeBracket == std::wstring::npos) return L"";
        host = authority.substr(0, closeBracket + 1);
    } else {
        size_t colonPos = authority.find(L':');
        host = (colonPos == std::wstring::npos) ? authority : authority.substr(0, colonPos);
    }
    return ToLowerCopy(host);
}

bool IsLoopbackHost(const std::wstring& hostLower) {
    if (hostLower == L"localhost" || hostLower == L"[::1]") return true;
    if (hostLower.rfind(L"127.", 0) == 0) return true;
    return false;
}

bool IsUrlAllowedByPolicy(const std::wstring& url) {
    if (g_settings.urlAccessPolicy == UrlAccessPolicy::Disabled) return false;
    if (g_settings.urlAccessPolicy == UrlAccessPolicy::All) return true;

    std::wstring host = ExtractHostLower(url);
    if (host.empty()) return false;
    if (IsLoopbackHost(host)) return true;

    if (g_settings.urlAccessPolicy == UrlAccessPolicy::Allowlist) {
        for (const auto& allowed : g_settings.allowedHosts) {
            if (allowed.empty()) continue;
            if (host == allowed) return true;
            if (host.size() > allowed.size() + 1 &&
                host[host.size() - allowed.size() - 1] == L'.' &&
                host.compare(host.size() - allowed.size(), allowed.size(), allowed) == 0) {
                return true;
            }
        }
    }
    return false;
}

bool TryExtractWebViewUrl(const std::wstring& raw, std::wstring& outUrl) {
    std::wstring trimmed = TrimWhitespace(raw);
    const std::wstring prefix = L"WEBVIEW:";
    if (trimmed.size() < prefix.size()) return false;

    std::wstring head = ToLowerCopy(trimmed.substr(0, prefix.size()));
    if (head != L"webview:") return false;

    std::wstring url = TrimWhitespace(trimmed.substr(prefix.size()));
    if (url.empty()) return false;

    if (url.find(L"://") == std::wstring::npos) {
        std::wstring lowerUrl = ToLowerCopy(url);
        if (lowerUrl.rfind(L"localhost", 0) == 0 ||
            lowerUrl.rfind(L"127.", 0) == 0 ||
            lowerUrl.rfind(L"0.0.0.0", 0) == 0 ||
            lowerUrl.rfind(L"[::1]", 0) == 0 ||
            lowerUrl.rfind(L"192.168.", 0) == 0) {
            url = L"http://" + url;
        } else {
            url = L"https://" + url;
        }
    }

    if (!IsSafeWebUrl(url) || !IsUrlAllowedByPolicy(url)) {
        return false;
    }

    outUrl = url;
    return true;
}

HMODULE LoadWebView2Loader() {
    // Reuse if Office/PowerPoint already loaded WebView2Loader.dll in-process
    HMODULE hMod = GetModuleHandleW(L"WebView2Loader.dll");
    if (hMod) return hMod;

    std::vector<std::wstring> searchPaths;

    // Optional explicit full path configured by the user in Mod Settings
    if (!g_settings.customWebView2LoaderPath.empty()) {
        searchPaths.push_back(g_settings.customWebView2LoaderPath);
    }

    auto readEnv = [](const wchar_t* name) -> std::wstring {
        DWORD n = GetEnvironmentVariableW(name, nullptr, 0);
        if (n == 0) return L"";
        std::wstring s(n, L'\0');
        DWORD w = GetEnvironmentVariableW(name, &s[0], n);
        s.resize(w);
        return s;
    };

    const std::wstring pf = readEnv(L"ProgramFiles");
    const std::wstring pf86 = readEnv(L"ProgramFiles(x86)");

    // Only load from admin-protected Program Files locations by absolute path
    wchar_t exePath[MAX_PATH]{};
    if (GetModuleFileNameW(nullptr, exePath, MAX_PATH)) {
        std::wstring dir(exePath);
        size_t pos = dir.find_last_of(L"\\/");
        if (pos != std::wstring::npos) {
            std::wstring exeDir = dir.substr(0, pos + 1);
            std::wstring lowerDir = ToLowerCopy(exeDir);
            bool inProtectedDir =
                (!pf.empty() && lowerDir.rfind(ToLowerCopy(pf) + L"\\", 0) == 0) ||
                (!pf86.empty() && lowerDir.rfind(ToLowerCopy(pf86) + L"\\", 0) == 0);
            if (inProtectedDir) {
                searchPaths.push_back(exeDir + L"WebView2Loader.dll");
                searchPaths.push_back(exeDir + L"ADDINS\\WebView2Loader.dll");
            }
        }
    }

#ifdef _WIN64
    if (!pf.empty()) {
        searchPaths.push_back(pf + L"\\Microsoft Office\\root\\Office16\\WebView2Loader.dll");
        searchPaths.push_back(pf + L"\\Microsoft Office\\Office16\\WebView2Loader.dll");
        searchPaths.push_back(pf + L"\\Microsoft OneDrive\\WebView2Loader.dll");
    }
#else
    if (!pf86.empty()) {
        searchPaths.push_back(pf86 + L"\\Microsoft Office\\root\\Office16\\WebView2Loader.dll");
        searchPaths.push_back(pf86 + L"\\Microsoft Office\\Office16\\WebView2Loader.dll");
        searchPaths.push_back(pf86 + L"\\Microsoft OneDrive\\WebView2Loader.dll");
    }
    if (!pf.empty()) {
        searchPaths.push_back(pf + L"\\Microsoft Office\\root\\Office16\\WebView2Loader.dll");
        searchPaths.push_back(pf + L"\\Microsoft Office\\Office16\\WebView2Loader.dll");
    }
#endif

    for (const auto& candidate : searchPaths) {
        hMod = LoadLibraryExW(
            candidate.c_str(),
            nullptr,
            LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32
        );
        if (hMod) {
            Wh_Log(L"[PPTWebViewer] Loaded WebView2Loader.dll from: %s", candidate.c_str());
            return hMod;
        }
    }
    return nullptr;
}

// ============================================================================
// Settings Loader & Automatic Chromium --app Fallback (Zero-WebView2 Support)
// ============================================================================
std::wstring StripOuterQuotes(const std::wstring& raw) {
    std::wstring s = TrimWhitespace(raw);
    if (s.size() >= 2 && s.front() == L'"' && s.back() == L'"') {
        s = s.substr(1, s.size() - 2);
    }
    return s;
}

void LoadSettings() {
    ModSettings s{};

    PCWSTR policyStr = Wh_GetStringSetting(L"urlAccessPolicy");
    if (policyStr) {
        if (wcscmp(policyStr, L"localOnly") == 0) {
            s.urlAccessPolicy = UrlAccessPolicy::LocalOnly;
        } else if (wcscmp(policyStr, L"allowlist") == 0) {
            s.urlAccessPolicy = UrlAccessPolicy::Allowlist;
        } else if (wcscmp(policyStr, L"disabled") == 0) {
            s.urlAccessPolicy = UrlAccessPolicy::Disabled;
        } else {
            s.urlAccessPolicy = UrlAccessPolicy::All;
        }
        Wh_FreeStringSetting(policyStr);
    }

    PCWSTR hostsStr = Wh_GetStringSetting(L"allowedHosts");
    if (hostsStr) {
        std::wstring raw(hostsStr);
        Wh_FreeStringSetting(hostsStr);
        size_t pos = 0;
        while (pos < raw.size()) {
            size_t next = raw.find_first_of(L",;\r\n", pos);
            std::wstring token = (next == std::wstring::npos) ? raw.substr(pos) : raw.substr(pos, next - pos);
            token = ToLowerCopy(TrimWhitespace(token));
            if (!token.empty()) {
                // Allow users to paste either "example.com" or "https://example.com/..."
                if (token.find(L"://") != std::wstring::npos) {
                    token = ExtractHostLower(token);
                }
                if (!token.empty()) {
                    s.allowedHosts.push_back(token);
                }
            }
            if (next == std::wstring::npos) break;
            pos = next + 1;
        }
    }

    PCWSTR modeStr = Wh_GetStringSetting(L"engineMode");
    if (modeStr) {
        if (wcscmp(modeStr, L"webview2") == 0) {
            s.engineMode = EngineMode::WebView2Only;
        } else if (wcscmp(modeStr, L"chromiumFallback") == 0) {
            s.engineMode = EngineMode::ChromiumFallback;
        } else {
            s.engineMode = EngineMode::Auto;
        }
        Wh_FreeStringSetting(modeStr);
    }

    PCWSTR customLoader = Wh_GetStringSetting(L"customWebView2LoaderPath");
    if (customLoader) {
        s.customWebView2LoaderPath = StripOuterQuotes(customLoader);
        Wh_FreeStringSetting(customLoader);
    }

    PCWSTR customPath = Wh_GetStringSetting(L"customBrowserPath");
    if (customPath) {
        s.customBrowserPath = StripOuterQuotes(customPath);
        Wh_FreeStringSetting(customPath);
    }

    s.enableToggleHotkey = Wh_GetIntSetting(L"enableToggleHotkey") != 0;
    g_settings = s;
}

std::wstring GetCurrentUserSidString() {
    HANDLE hToken = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
        return L"default";
    }
    DWORD len = 0;
    GetTokenInformation(hToken, TokenUser, nullptr, 0, &len);
    std::wstring sidStr = L"default";
    if (len > 0) {
        std::vector<BYTE> buf(len);
        if (GetTokenInformation(hToken, TokenUser, buf.data(), len, &len)) {
            auto* tu = reinterpret_cast<TOKEN_USER*>(buf.data());
            LPWSTR rawSid = nullptr;
            if (ConvertSidToStringSidW(tu->User.Sid, &rawSid) && rawSid) {
                sidStr = rawSid;
                LocalFree(rawSid);
            }
        }
    }
    CloseHandle(hToken);
    return sidStr;
}

void EnsureDirectoryTree(const std::wstring& path) {
    if (path.empty()) return;
    for (size_t pos = path.find(L'\\', 3); pos != std::wstring::npos; pos = path.find(L'\\', pos + 1)) {
        CreateDirectoryW(path.substr(0, pos).c_str(), nullptr);
    }
    CreateDirectoryW(path.c_str(), nullptr);
}

std::wstring GetPerUserProfileDir(const wchar_t* subName) {
    wchar_t storagePath[MAX_PATH * 2]{};
    std::wstring base;
    if (Wh_GetModStoragePath(storagePath, ARRAYSIZE(storagePath)) && storagePath[0] != L'\0') {
        base = storagePath;
    } else {
        wchar_t localApp[MAX_PATH]{};
        if (GetEnvironmentVariableW(L"LOCALAPPDATA", localApp, MAX_PATH) > 0) {
            base = std::wstring(localApp) + L"\\PowerPointWebViewer";
        }
    }
    if (!base.empty() && base.back() == L'\\') {
        base.pop_back();
    }
    std::wstring dir = base + L"\\Profiles\\" + GetCurrentUserSidString() + L"\\" + subName;
    EnsureDirectoryTree(dir);
    return dir;
}

void UpdateHotkeyRegistration(bool shouldRegister) {
    if (!g_hOverlayWnd) return;
    bool want = shouldRegister && g_settings.enableToggleHotkey && !g_unloading.load();
    if (want && !g_hotkeyRegistered) {
        if (RegisterHotKey(g_hOverlayWnd, kHotkeyToggleId, MOD_CONTROL | MOD_ALT, 'W')) {
            g_hotkeyRegistered = true;
        }
    } else if (!want && g_hotkeyRegistered) {
        UnregisterHotKey(g_hOverlayWnd, kHotkeyToggleId);
        g_hotkeyRegistered = false;
    }
}

bool FileExistsW(const std::wstring& path) {
    if (path.empty()) return false;
    DWORD attr = GetFileAttributesW(path.c_str());
    return attr != INVALID_FILE_ATTRIBUTES && (attr & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

std::wstring GetEnvVarW(const wchar_t* name) {
    DWORD needed = GetEnvironmentVariableW(name, nullptr, 0);
    if (needed == 0) return L"";
    std::wstring val(needed, L'\0');
    DWORD written = GetEnvironmentVariableW(name, &val[0], needed);
    val.resize(written);
    return val;
}

std::wstring QueryAppPathFromReg(HKEY hRoot, const wchar_t* exeName) {
    std::wstring subKey = L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\App Paths\\";
    subKey += exeName;
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(hRoot, subKey.c_str(), 0, KEY_READ, &hKey) != ERROR_SUCCESS) {
        return L"";
    }
    wchar_t buf[MAX_PATH * 2]{};
    DWORD bufSize = sizeof(buf);
    DWORD type = 0;
    std::wstring out;
    if (RegQueryValueExW(hKey, nullptr, nullptr, &type, reinterpret_cast<LPBYTE>(buf), &bufSize) == ERROR_SUCCESS &&
        (type == REG_SZ || type == REG_EXPAND_SZ)) {
        wchar_t expanded[MAX_PATH * 2]{};
        if (ExpandEnvironmentStringsW(buf, expanded, MAX_PATH * 2) > 0) {
            out = expanded;
        } else {
            out = buf;
        }
        out = TrimWhitespace(out);
        if (out.size() >= 2 && out.front() == L'"' && out.back() == L'"') {
            out = out.substr(1, out.size() - 2);
        }
    }
    RegCloseKey(hKey);
    return FileExistsW(out) ? out : L"";
}

std::wstring FindInstalledChromiumBrowser() {
    if (!g_settings.customBrowserPath.empty() && FileExistsW(g_settings.customBrowserPath)) {
        return g_settings.customBrowserPath;
    }

    const std::wstring pf = GetEnvVarW(L"ProgramFiles");
    const std::wstring pf86 = GetEnvVarW(L"ProgramFiles(x86)");
    const std::wstring localApp = GetEnvVarW(L"LOCALAPPDATA");

    const std::vector<std::wstring> relPaths = {
        L"\\Google\\Chrome\\Application\\chrome.exe",
        L"\\BraveSoftware\\Brave-Browser\\Application\\brave.exe",
        L"\\Vivaldi\\Application\\vivaldi.exe",
        L"\\CocCoc\\Browser\\Application\\browser.exe",
        L"\\Programs\\Opera\\opera.exe",
        L"\\Programs\\Opera GX\\opera.exe",
        L"\\Opera\\opera.exe",
        L"\\Thorium\\Application\\thorium.exe",
        L"\\Chromium\\Application\\chrome.exe",
        L"\\Microsoft\\Edge\\Application\\msedge.exe",
    };

    const std::vector<std::wstring> roots = {pf, pf86, localApp};
    for (const auto& rel : relPaths) {
        for (const auto& root : roots) {
            if (root.empty()) continue;
            std::wstring candidate = root + rel;
            if (FileExistsW(candidate)) {
                return candidate;
            }
        }
    }

    static const wchar_t* kRegExes[] = {
        L"chrome.exe", L"brave.exe", L"vivaldi.exe", L"browser.exe", L"opera.exe", L"msedge.exe"
    };
    for (const wchar_t* exe : kRegExes) {
        std::wstring p = QueryAppPathFromReg(HKEY_CURRENT_USER, exe);
        if (!p.empty()) return p;
        p = QueryAppPathFromReg(HKEY_LOCAL_MACHINE, exe);
        if (!p.empty()) return p;
    }
    return L"";
}

HWND GetActiveMainOverlayWnd() {
    if (g_usingFallbackBrowser && g_hFallbackWnd && IsWindow(g_hFallbackWnd)) {
        return g_hFallbackWnd;
    }
    return g_hOverlayWnd;
}

void StyleFallbackBrowserWindow(HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return;

    LONG_PTR style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    style &= ~(WS_CAPTION | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU | WS_BORDER | WS_DLGFRAME);
    style |= (WS_POPUP | WS_CLIPCHILDREN);
    SetWindowLongPtrW(hwnd, GWL_STYLE, style);

    LONG_PTR exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    exStyle &= ~WS_EX_APPWINDOW;
    exStyle |= (WS_EX_TOOLWINDOW | WS_EX_TOPMOST);
    SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle);

    DWORD cornerPref = DWMWCP_DONOTROUND;
    DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &cornerPref, sizeof(cornerPref));

    SetWindowPos(
        hwnd, nullptr, 0, 0, 0, 0,
        SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED | SWP_ASYNCWINDOWPOS
    );
}

struct FallbackWndSearch {
    DWORD pid = 0;
    HWND found = nullptr;
};

BOOL CALLBACK EnumFallbackBrowserWndProc(HWND hwnd, LPARAM lParam) {
    auto* ctx = reinterpret_cast<FallbackWndSearch*>(lParam);
    if (!IsWindowVisible(hwnd)) return TRUE;
    if (GetWindow(hwnd, GW_OWNER) != nullptr) return TRUE;

    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid != ctx->pid) return TRUE;

    wchar_t cls[64]{};
    if (!GetClassNameW(hwnd, cls, 64)) return TRUE;
    if (wcsncmp(cls, L"Chrome_WidgetWin_", 17) != 0) return TRUE;

    RECT rc{};
    if (!GetWindowRect(hwnd, &rc)) return TRUE;
    if ((rc.right - rc.left) < 40 || (rc.bottom - rc.top) < 40) return TRUE;

    ctx->found = hwnd;
    return FALSE;
}

void StopFallbackBrowser() {
    g_fallbackLaunching = false;
    g_fallbackUrl.clear();

    if (g_hFallbackWnd) {
        if (IsWindow(g_hFallbackWnd)) {
            SetWindowDwmCloak(g_hFallbackWnd, true);
            ShowWindowAsync(g_hFallbackWnd, SW_HIDE);
            PostMessageW(g_hFallbackWnd, WM_CLOSE, 0, 0);
        }
        g_hFallbackWnd = nullptr;
    }
    g_atomicFallbackWnd.store(nullptr);

    if (g_hFallbackProc) {
        WaitForSingleObject(g_hFallbackProc, 250);
        CloseHandle(g_hFallbackProc);
        g_hFallbackProc = nullptr;
    }
    if (g_hFallbackJob) {
        CloseHandle(g_hFallbackJob);  // JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE terminates any remaining child processes
        g_hFallbackJob = nullptr;
    }
    g_fallbackPid = 0;
}

bool LaunchFallbackBrowser(const std::wstring& url, const RECT& rcTarget) {
    StopFallbackBrowser();

    if (g_fallbackBrowserPath.empty() || !FileExistsW(g_fallbackBrowserPath)) {
        g_fallbackBrowserPath = FindInstalledChromiumBrowser();
    }
    if (g_fallbackBrowserPath.empty()) {
        if (!g_loggedNoFallbackBrowser) {
            g_loggedNoFallbackBrowser = true;
            Wh_Log(L"[PPTWebViewer] No Chromium-based browser found for --app fallback. Set customBrowserPath in Mod Settings or install WebView2 Runtime.");
        }
        return false;
    }

    std::wstring profileDir = GetPerUserProfileDir(L"ChromiumFallback");

    LONG w = (rcTarget.right - rcTarget.left > 40) ? (rcTarget.right - rcTarget.left) : 800;
    LONG h = (rcTarget.bottom - rcTarget.top > 40) ? (rcTarget.bottom - rcTarget.top) : 600;

    std::wstring cmdLine =
        L"\"" + g_fallbackBrowserPath + L"\" "
        L"--app=\"" + url + L"\" "
        L"--user-data-dir=\"" + profileDir + L"\" "
        L"--no-first-run --no-default-browser-check --disable-features=Translate "
        L"--window-position=" + std::to_wstring(rcTarget.left) + L"," + std::to_wstring(rcTarget.top) + L" "
        L"--window-size=" + std::to_wstring(w) + L"," + std::to_wstring(h);

    g_hFallbackJob = CreateJobObjectW(nullptr, nullptr);
    if (g_hFallbackJob) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION jeli{};
        jeli.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        SetInformationJobObject(g_hFallbackJob, JobObjectExtendedLimitInformation, &jeli, sizeof(jeli));
    }

    STARTUPINFOW si{sizeof(si)};
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_SHOWNOACTIVATE;
    PROCESS_INFORMATION pi{};

    std::vector<wchar_t> cmdBuf(cmdLine.begin(), cmdLine.end());
    cmdBuf.push_back(L'\0');

    if (!CreateProcessW(
            g_fallbackBrowserPath.c_str(),
            cmdBuf.data(),
            nullptr, nullptr, FALSE,
            CREATE_BREAKAWAY_FROM_JOB | CREATE_NEW_PROCESS_GROUP,
            nullptr, nullptr, &si, &pi)) {
        // Retry without CREATE_BREAKAWAY_FROM_JOB if PowerPoint is inside a restricted job
        if (!CreateProcessW(
                g_fallbackBrowserPath.c_str(),
                cmdBuf.data(),
                nullptr, nullptr, FALSE,
                CREATE_NEW_PROCESS_GROUP,
                nullptr, nullptr, &si, &pi)) {
            Wh_Log(L"[PPTWebViewer] Failed to launch Chromium fallback (%s), err=%lu",
                   g_fallbackBrowserPath.c_str(), GetLastError());
            if (g_hFallbackJob) {
                CloseHandle(g_hFallbackJob);
                g_hFallbackJob = nullptr;
            }
            return false;
        }
    }

    if (g_hFallbackJob) {
        AssignProcessToJobObject(g_hFallbackJob, pi.hProcess);
    }
    CloseHandle(pi.hThread);

    g_hFallbackProc = pi.hProcess;
    g_fallbackPid = pi.dwProcessId;
    g_fallbackUrl = url;
    g_fallbackLaunching = true;
    g_fallbackLaunchTick = GetTickCount64();

    Wh_Log(L"[PPTWebViewer] Launched Chromium --app fallback (%s, pid=%lu) -> %s",
           g_fallbackBrowserPath.c_str(), g_fallbackPid, url.c_str());
    return true;
}

void PollFallbackBrowserWindow(const RECT& rcTarget, HWND hPopupAbove) {
    if (!g_usingFallbackBrowser) return;

    if (g_hFallbackWnd && !IsWindow(g_hFallbackWnd)) {
        g_hFallbackWnd = nullptr;
        g_atomicFallbackWnd.store(nullptr);
    }

    if (g_fallbackLaunching && !g_hFallbackWnd) {
        if (g_hFallbackProc && WaitForSingleObject(g_hFallbackProc, 0) == WAIT_OBJECT_0) {
            Wh_Log(L"[PPTWebViewer] Chromium fallback process exited before window appeared.");
            g_fallbackLaunching = false;
            return;
        }

        FallbackWndSearch ctx{g_fallbackPid, nullptr};
        EnumWindows(EnumFallbackBrowserWndProc, reinterpret_cast<LPARAM>(&ctx));
        if (ctx.found) {
            g_hFallbackWnd = ctx.found;
            g_atomicFallbackWnd.store(g_hFallbackWnd);
            g_fallbackLaunching = false;
            StyleFallbackBrowserWindow(g_hFallbackWnd);

            LONG w = rcTarget.right - rcTarget.left;
            LONG h = rcTarget.bottom - rcTarget.top;
            if (g_isVisible && w >= 20 && h >= 20) {
                SetWindowDwmCloak(g_hFallbackWnd, false);
                HWND hInsertAfter = (hPopupAbove && IsWindow(hPopupAbove)) ? hPopupAbove : HWND_TOPMOST;
                SetWindowPos(
                    g_hFallbackWnd, hInsertAfter,
                    rcTarget.left, rcTarget.top, w, h,
                    SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_FRAMECHANGED | SWP_ASYNCWINDOWPOS
                );
            } else {
                SetWindowDwmCloak(g_hFallbackWnd, true);
                ShowWindowAsync(g_hFallbackWnd, SW_HIDE);
            }
            Wh_Log(L"[PPTWebViewer] Attached Chromium --app fallback window (HWND=%p)", g_hFallbackWnd);
        } else if (GetTickCount64() - g_fallbackLaunchTick > kFallbackLaunchTimeoutMs) {
            Wh_Log(L"[PPTWebViewer] Timed out waiting for Chromium fallback window.");
            g_fallbackLaunching = false;
        }
    }
}

void ActivateChromiumFallback(const std::wstring& reason) {
    g_wv2Unavailable = true;
    if (g_settings.engineMode == EngineMode::WebView2Only) {
        Wh_Log(L"[PPTWebViewer] WebView2 unavailable (%s); fallback disabled by settings.", reason.c_str());
        return;
    }
    if (g_usingFallbackBrowser) return;

    g_usingFallbackBrowser = true;
    if (g_hOverlayWnd) {
        SetWindowDwmCloak(g_hOverlayWnd, true);
        ShowWindow(g_hOverlayWnd, SW_HIDE);
    }
    Wh_Log(L"[PPTWebViewer] Switching to automatic Chromium --app fallback (%s)", reason.c_str());

    if (g_isVisible && !g_currentUrl.empty()) {
        LaunchFallbackBrowser(g_currentUrl, g_lastTarget);
    }
}

// ============================================================================
// WebView Snapshot Capture (keeps thumbnail populated even when viewing other slides)
// ============================================================================
void CaptureWebViewSnapshot() {
    // Avoid synchronous cross-process PrintWindow on external Chromium fallback HWND
    if (g_usingFallbackBrowser) return;
    HWND hSrc = g_hOverlayWnd;
    if (!hSrc || !g_isVisible) return;
    RECT rc{};
    if (!GetClientRect(hSrc, &rc)) return;
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;
    if (w < 40 || h < 40) return;

    HDC hdcScreen = GetDC(nullptr);
    if (!hdcScreen) return;
    HDC hdcMem = CreateCompatibleDC(hdcScreen);
    HBITMAP hBmp = CreateCompatibleBitmap(hdcScreen, w, h);
    if (hdcMem && hBmp) {
        HGDIOBJ hOld = SelectObject(hdcMem, hBmp);
        BOOL ok = PrintWindow(hSrc, hdcMem, PW_RENDERFULLCONTENT);
        SelectObject(hdcMem, hOld);

        if (ok) {
            if (g_hCachedSnapBmp) DeleteObject(g_hCachedSnapBmp);
            g_hCachedSnapBmp = hBmp;
            g_cachedSnapW = w;
            g_cachedSnapH = h;
            g_lastSnapTick = GetTickCount64();
            hBmp = nullptr;
        }
    }
    if (hBmp) DeleteObject(hBmp);
    if (hdcMem) DeleteDC(hdcMem);
    ReleaseDC(nullptr, hdcScreen);
}

// ============================================================================
// Left Navigation Thumbnail Locator via UI Automation (IUIAutomation)
// ============================================================================
bool ContainsWholeNumberToken(const std::wstring& text, int targetNum) {
    if (targetNum <= 0 || text.empty()) return false;
    std::wstring numStr = std::to_wstring(targetNum);
    size_t pos = text.find(numStr);
    while (pos != std::wstring::npos) {
        bool leftOk = (pos == 0) || !iswdigit(text[pos - 1]);
        size_t endPos = pos + numStr.size();
        bool rightOk = (endPos >= text.size()) || !iswdigit(text[endPos]);
        if (leftOk && rightOk) return true;
        pos = text.find(numStr, pos + 1);
    }
    return false;
}

bool IsValidThumbRectInStrip(const RECT& rc, const RECT& rcStrip) {
    LONG w = rc.right - rc.left;
    LONG h = rc.bottom - rc.top;
    LONG stripW = rcStrip.right - rcStrip.left;
    LONG stripH = rcStrip.bottom - rcStrip.top;
    if (w < 45 || h < 25) return false;
    if (h > 280 || h > stripH * 2 / 3) return false;
    if (w > stripW + 20) return false;
    RECT inter{};
    if (!IntersectRect(&inter, &rc, &rcStrip)) return false;
    return (inter.right - inter.left) >= 40 && (inter.bottom - inter.top) >= 20;
}

bool FindThumbnailViaUIA(
    HWND hSearchRoot,
    const RECT& rcStrip,
    int targetSlideIndex,
    bool targetIsCurrentlySelected,
    RECT& outRect) {
    if (!g_pUia || !hSearchRoot || targetSlideIndex <= 0) return false;

    IUIAutomationElement* pRoot = nullptr;
    if (FAILED(g_pUia->ElementFromHandle(hSearchRoot, &pRoot)) || !pRoot) {
        return false;
    }

    VARIANT vListItem, vDataItem, vTabItem, vCustom;
    VariantInit(&vListItem); vListItem.vt = VT_I4; vListItem.lVal = UIA_ListItemControlTypeId;
    VariantInit(&vDataItem); vDataItem.vt = VT_I4; vDataItem.lVal = UIA_DataItemControlTypeId;
    VariantInit(&vTabItem);  vTabItem.vt  = VT_I4; vTabItem.lVal  = UIA_TabItemControlTypeId;
    VariantInit(&vCustom);   vCustom.vt   = VT_I4; vCustom.lVal   = UIA_CustomControlTypeId;

    IUIAutomationCondition *c1 = nullptr, *c2 = nullptr, *c3 = nullptr, *c4 = nullptr;
    IUIAutomationCondition *or1 = nullptr, *or2 = nullptr, *cond = nullptr;
    g_pUia->CreatePropertyCondition(UIA_ControlTypePropertyId, vListItem, &c1);
    g_pUia->CreatePropertyCondition(UIA_ControlTypePropertyId, vDataItem, &c2);
    g_pUia->CreatePropertyCondition(UIA_ControlTypePropertyId, vTabItem, &c3);
    g_pUia->CreatePropertyCondition(UIA_ControlTypePropertyId, vCustom, &c4);

    if (c1 && c2) g_pUia->CreateOrCondition(c1, c2, &or1);
    if (c3 && c4) g_pUia->CreateOrCondition(c3, c4, &or2);
    if (or1 && or2) g_pUia->CreateOrCondition(or1, or2, &cond);

    IUIAutomationElementArray* pArr = nullptr;
    if (cond) {
        pRoot->FindAll(TreeScope_Subtree, cond, &pArr);
    }

    bool found = false;
    RECT fallbackSelectedRect{};
    bool hasFallbackSelected = false;

    if (pArr) {
        int count = 0;
        pArr->get_Length(&count);
        for (int i = 0; i < count && !found; i++) {
            IUIAutomationElement* pEl = nullptr;
            if (FAILED(pArr->GetElement(i, &pEl)) || !pEl) continue;

            RECT rc{};
            if (SUCCEEDED(pEl->get_CurrentBoundingRectangle(&rc)) && IsValidThumbRectInStrip(rc, rcStrip)) {
                BSTR bName = nullptr;
                std::wstring name;
                if (SUCCEEDED(pEl->get_CurrentName(&bName)) && bName) {
                    name = bName;
                    SysFreeString(bName);
                }

                if (ContainsWholeNumberToken(name, targetSlideIndex)) {
                    outRect = rc;
                    found = true;
                } else if (targetIsCurrentlySelected && !hasFallbackSelected) {
                    VARIANT vSel;
                    VariantInit(&vSel);
                    if (SUCCEEDED(pEl->GetCurrentPropertyValue(UIA_SelectionItemIsSelectedPropertyId, &vSel)) &&
                        vSel.vt == VT_BOOL && vSel.boolVal == VARIANT_TRUE) {
                        fallbackSelectedRect = rc;
                        hasFallbackSelected = true;
                    }
                    VariantClear(&vSel);
                }
            }
            pEl->Release();
        }
        pArr->Release();
    }

    if (!found && hasFallbackSelected) {
        outRect = fallbackSelectedRect;
        found = true;
    }

    if (cond) cond->Release();
    if (or2) or2->Release();
    if (or1) or1->Release();
    if (c4) c4->Release();
    if (c3) c3->Release();
    if (c2) c2->Release();
    if (c1) c1->Release();
    pRoot->Release();
    return found;
}

void HideThumbMirror() {
    if (!g_isThumbVisible) return;
    g_isThumbVisible = false;
    if (g_hThumbOverlayWnd) {
        SetWindowDwmCloak(g_hThumbOverlayWnd, true);
        ShowWindow(g_hThumbOverlayWnd, SW_HIDE);
    }
}

void ShowOrUpdateThumbOverlay(RECT rcThumbTarget, bool useLiveDwm, HWND hPopupAbove) {
    if (!g_hThumbOverlayWnd) return;
    if (!useLiveDwm && !g_hCachedSnapBmp) {
        HideThumbMirror();
        return;
    }

    LONG width = rcThumbTarget.right - rcThumbTarget.left;
    LONG height = rcThumbTarget.bottom - rcThumbTarget.top;
    if (width < 12 || height < 8) {
        HideThumbMirror();
        return;
    }

    bool boundsChanged = !RectsEqual(rcThumbTarget, g_lastThumbTarget);
    bool modeChanged = (useLiveDwm != g_useLiveDwmThumb);
    g_useLiveDwmThumb = useLiveDwm;

    if (useLiveDwm) {
        HWND hSrc = GetActiveMainOverlayWnd();
        if (g_hDwmThumb && g_dwmThumbSourceWnd != hSrc) {
            DwmUnregisterThumbnail(g_hDwmThumb);
            g_hDwmThumb = nullptr;
            g_dwmThumbSourceWnd = nullptr;
        }
        if (!g_hDwmThumb && hSrc) {
            if (SUCCEEDED(DwmRegisterThumbnail(g_hThumbOverlayWnd, hSrc, &g_hDwmThumb))) {
                g_dwmThumbSourceWnd = hSrc;
            }
        }
    } else {
        if (g_hDwmThumb) {
            DwmUnregisterThumbnail(g_hDwmThumb);
            g_hDwmThumb = nullptr;
            g_dwmThumbSourceWnd = nullptr;
        }
    }

    HWND hInsertAfter = (hPopupAbove && IsWindow(hPopupAbove)) ? hPopupAbove : HWND_TOPMOST;
    if (!g_isThumbVisible || boundsChanged || modeChanged) {
        g_lastThumbTarget = rcThumbTarget;
        g_isThumbVisible = true;
        SetWindowDwmCloak(g_hThumbOverlayWnd, false);
        SetWindowPos(
            g_hThumbOverlayWnd, hInsertAfter,
            rcThumbTarget.left, rcThumbTarget.top, width, height,
            SWP_NOACTIVATE | SWP_SHOWWINDOW
        );

        if (useLiveDwm && g_hDwmThumb) {
            DWM_THUMBNAIL_PROPERTIES props{};
            props.dwFlags = DWM_TNP_RECTDESTINATION | DWM_TNP_VISIBLE | DWM_TNP_OPACITY | DWM_TNP_SOURCECLIENTAREAONLY;
            props.rcDestination = {0, 0, width, height};
            props.opacity = 255;
            props.fVisible = TRUE;
            props.fSourceClientAreaOnly = TRUE;
            DwmUpdateThumbnailProperties(g_hDwmThumb, &props);
        } else {
            InvalidateRect(g_hThumbOverlayWnd, nullptr, TRUE);
        }
    } else if (hPopupAbove && IsWindow(hPopupAbove)) {
        SetWindowPos(
            g_hThumbOverlayWnd, hPopupAbove,
            0, 0, 0, 0,
            SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE
        );
    }
}

void UpdateLeftThumbnailPreview(
    HWND hFrame,
    const std::vector<ChildPaneInfo>& leftPanes,
    const RECT& rcStrip,
    int targetSlideIndex,
    bool targetIsActiveSlide,
    const WebShapeInfo& shape,
    double slideW, double slideH,
    HWND hPopupAbove) {
    if (!shape.found || targetSlideIndex <= 0 || slideW <= 0 || slideH <= 0) {
        HideThumbMirror();
        return;
    }

    bool useLiveDwm = targetIsActiveSlide && g_isVisible;
    if (!useLiveDwm && !g_hCachedSnapBmp) {
        HideThumbMirror();
        return;
    }

    RECT rcFrameNow{};
    GetWindowRect(hFrame, &rcFrameNow);
    RECT rcThumbItem{};
    bool ok = false;

    bool canReuseUia =
        !g_thumbDirty &&
        g_hasCachedUiaThumb &&
        g_cachedUiaSlideIndex == targetSlideIndex &&
        RectsEqual(g_cachedUiaStrip, rcStrip) &&
        RectsEqual(g_cachedUiaFrame, rcFrameNow);

    if (canReuseUia) {
        rcThumbItem = g_cachedUiaThumbRect;
        ok = true;
    } else {
        for (const auto& p : leftPanes) {
            if (FindThumbnailViaUIA(p.hwnd, rcStrip, targetSlideIndex, targetIsActiveSlide, rcThumbItem)) {
                ok = true;
                break;
            }
        }
        if (!ok) {
            ok = FindThumbnailViaUIA(hFrame, rcStrip, targetSlideIndex, targetIsActiveSlide, rcThumbItem);
        }
        g_thumbDirty = false;
        g_cachedUiaSlideIndex = targetSlideIndex;
        g_cachedUiaStrip = rcStrip;
        g_cachedUiaFrame = rcFrameNow;
        g_hasCachedUiaThumb = ok;
        if (ok) {
            g_cachedUiaThumbRect = rcThumbItem;
        }
    }

    if (!ok) {
        if (!g_loggedThumbDebug) {
            g_loggedThumbDebug = true;
            Wh_Log(L"[PPTWebViewer] UIA did not find thumbnail for slide %d in left strip (%ld,%ld,%ld,%ld)",
                   targetSlideIndex, rcStrip.left, rcStrip.top, rcStrip.right, rcStrip.bottom);
        }
        HideThumbMirror();
        return;
    }

    const LONG borderInset = 3;
    RECT rcInner = {
        rcThumbItem.left + borderInset,
        rcThumbItem.top + borderInset,
        rcThumbItem.right - borderInset,
        rcThumbItem.bottom - borderInset
    };
    if (rcInner.right <= rcInner.left || rcInner.bottom <= rcInner.top) {
        rcInner = rcThumbItem;
    }

    double itemW = static_cast<double>(rcInner.right - rcInner.left);
    double itemH = static_cast<double>(rcInner.bottom - rcInner.top);
    double scaleX = itemW / slideW;
    double scaleY = itemH / slideH;
    double scale = (scaleX < scaleY) ? scaleX : scaleY;

    double slidePxW = slideW * scale;
    double slidePxH = slideH * scale;
    double originX = rcInner.right - slidePxW;
    double originY = rcInner.top + (itemH - slidePxH) / 2.0;

    RECT rcRaw = {
        static_cast<LONG>(std::round(originX + shape.left * scale)),
        static_cast<LONG>(std::round(originY + shape.top * scale)),
        static_cast<LONG>(std::round(originX + (shape.left + shape.width) * scale)),
        static_cast<LONG>(std::round(originY + (shape.top + shape.height) * scale))
    };

    RECT rcClipped{};
    if (!IntersectRect(&rcClipped, &rcRaw, &rcStrip)) {
        HideThumbMirror();
        return;
    }

    ShowOrUpdateThumbOverlay(rcClipped, useLiveDwm, hPopupAbove);
}

// ============================================================================
// Main Overlay Show / Hide (Unowned + DWM Cloak + HWND_TOPMOST while active)
// ============================================================================
void KeepOverlayBehindPopup(HWND hPopupAbove) {
    if (!hPopupAbove || !IsWindow(hPopupAbove)) return;
    HWND hMain = GetActiveMainOverlayWnd();
    if (hMain && g_isVisible && hPopupAbove != hMain) {
        UINT flags = SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE |
                     (g_usingFallbackBrowser ? SWP_ASYNCWINDOWPOS : 0);
        SetWindowPos(hMain, hPopupAbove, 0, 0, 0, 0, flags);
    }
    if (g_hThumbOverlayWnd && g_isThumbVisible && hPopupAbove != g_hThumbOverlayWnd) {
        SetWindowPos(g_hThumbOverlayWnd, hPopupAbove, 0, 0, 0, 0, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);
    }
}

void HideMainWebViewOnly(bool captureSnapshot) {
    if (!g_isVisible) return;
    if (captureSnapshot) {
        CaptureWebViewSnapshot();
    }
    g_isVisible = false;
    if (g_webController) g_webController->put_IsVisible(FALSE);
    if (g_hOverlayWnd) {
        SetWindowDwmCloak(g_hOverlayWnd, true);
        ShowWindow(g_hOverlayWnd, SW_HIDE);
    }
    if (g_hFallbackWnd && IsWindow(g_hFallbackWnd)) {
        SetWindowDwmCloak(g_hFallbackWnd, true);
        ShowWindowAsync(g_hFallbackWnd, SW_HIDE);
    }
}

void HideAllOverlays() {
    HideThumbMirror();
    HideMainWebViewOnly(false);
}

void ShowOrUpdateWebView(
    RECT rcScreenTarget,
    const std::wstring& url,
    double zoomFactor,
    HWND hPopupAbove) {
    LONG width = rcScreenTarget.right - rcScreenTarget.left;
    LONG height = rcScreenTarget.bottom - rcScreenTarget.top;
    if (width < 20 || height < 20) {
        HideMainWebViewOnly(false);
        return;
    }

    if (zoomFactor < 0.25) zoomFactor = 0.25;
    if (zoomFactor > 2.0) zoomFactor = 2.0;

    if (g_settings.engineMode == EngineMode::ChromiumFallback && !g_usingFallbackBrowser) {
        ActivateChromiumFallback(L"forced by Mod Settings");
    }

    bool boundsChanged = !RectsEqual(rcScreenTarget, g_lastTarget);
    bool urlChanged = (url != g_currentUrl);
    bool zoomChanged = (std::fabs(zoomFactor - g_appliedZoomFactor) > 0.01);

    g_targetZoomFactor = zoomFactor;

    // Chromium --app fallback path
    if (g_usingFallbackBrowser) {
        g_lastTarget = rcScreenTarget;
        g_currentUrl = url;
        g_isVisible = true;

        if (g_hOverlayWnd && IsWindowVisible(g_hOverlayWnd)) {
            SetWindowDwmCloak(g_hOverlayWnd, true);
            ShowWindow(g_hOverlayWnd, SW_HIDE);
        }

        if (g_fallbackUrl != url || (!g_hFallbackWnd && !g_fallbackLaunching)) {
            LaunchFallbackBrowser(url, rcScreenTarget);
        }

        PollFallbackBrowserWindow(rcScreenTarget, hPopupAbove);

        if (g_hFallbackWnd && IsWindow(g_hFallbackWnd)) {
            if (boundsChanged || IsWindowCloaked(g_hFallbackWnd) || !IsWindowVisible(g_hFallbackWnd)) {
                SetWindowDwmCloak(g_hFallbackWnd, false);
                HWND hInsertAfter = (hPopupAbove && IsWindow(hPopupAbove)) ? hPopupAbove : HWND_TOPMOST;
                SetWindowPos(
                    g_hFallbackWnd, hInsertAfter,
                    rcScreenTarget.left, rcScreenTarget.top, width, height,
                    SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_ASYNCWINDOWPOS
                );
            } else if (hPopupAbove) {
                KeepOverlayBehindPopup(hPopupAbove);
            }
            if (GetTickCount64() - g_lastSnapTick >= kSnapshotIntervalMs) {
                CaptureWebViewSnapshot();
            }
        }
        return;
    }

    if (g_isVisible && !boundsChanged && !urlChanged && !zoomChanged && !IsWindowCloaked(g_hOverlayWnd)) {
        if (hPopupAbove) {
            KeepOverlayBehindPopup(hPopupAbove);
        }
        if (GetTickCount64() - g_lastSnapTick >= kSnapshotIntervalMs) {
            CaptureWebViewSnapshot();
        }
        return;
    }

    g_lastTarget = rcScreenTarget;
    g_currentUrl = url;
    g_isVisible = true;

    SetWindowDwmCloak(g_hOverlayWnd, false);
    HWND hInsertAfter = (hPopupAbove && IsWindow(hPopupAbove)) ? hPopupAbove : HWND_TOPMOST;
    SetWindowPos(
        g_hOverlayWnd, hInsertAfter,
        rcScreenTarget.left, rcScreenTarget.top, width, height,
        SWP_NOACTIVATE | SWP_SHOWWINDOW
    );

    if (!g_webController && !g_isInitializing && !g_wv2Unavailable) {
        HMODULE hLoader = LoadWebView2Loader();
        if (!hLoader) {
            if (!g_loggedMissingDll) {
                g_loggedMissingDll = true;
                Wh_Log(L"[PPTWebViewer] WebView2Loader.dll not found.");
            }
            ActivateChromiumFallback(L"WebView2Loader.dll not found");
            return;
        }

        using CreateEnvFn = HRESULT(STDAPICALLTYPE*)(
            PCWSTR, PCWSTR, ICoreWebView2EnvironmentOptions*,
            ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler*);
        auto createEnv = reinterpret_cast<CreateEnvFn>(
            GetProcAddress(hLoader, "CreateCoreWebView2EnvironmentWithOptions"));
        if (!createEnv) {
            ActivateChromiumFallback(L"CreateCoreWebView2EnvironmentWithOptions export missing");
            return;
        }

        std::wstring userDataDir = GetPerUserProfileDir(L"WebView2");

        g_isInitializing = true;
        Wh_Log(L"[PPTWebViewer] Initializing WebView2 -> %s (zoom=%.2f)", url.c_str(), zoomFactor);
        auto* envHandler = new EnvCompletedHandler();
        HRESULT hr = createEnv(nullptr, userDataDir.c_str(), nullptr, envHandler);
        envHandler->Release();
        if (FAILED(hr)) {
            Wh_Log(L"[PPTWebViewer] createEnv failed: 0x%08X", static_cast<unsigned>(hr));
            g_isInitializing = false;
            ActivateChromiumFallback(L"CreateCoreWebView2EnvironmentWithOptions returned error");
        }
        return;
    }

    if (g_webController) {
        RECT bounds = {0, 0, width, height};
        g_webController->SetBoundsAndZoomFactor(bounds, zoomFactor);
        g_appliedZoomFactor = zoomFactor;
        g_webController->put_IsVisible(TRUE);
    }
    if (g_webView && g_navigatedUrl != url) {
        g_navigatedUrl = url;
        Wh_Log(L"[PPTWebViewer] Navigating to: %s", url.c_str());
        g_webView->Navigate(url.c_str());
    }
}

// ============================================================================
// <1ms Event-Driven Hooks (Close/Hide + Minimize/Restore Animation + Foreground)
// ============================================================================
void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || !hwnd) return;
    wchar_t cls[64]{};
    if (!GetClassNameW(hwnd, cls, 64)) return;
    if (wcscmp(cls, L"PPTFrameClass") == 0 || wcscmp(cls, L"screenClass") == 0) {
        if (event == EVENT_OBJECT_HIDE || event == EVENT_OBJECT_DESTROY) {
            HideAllOverlays();
            if (wcscmp(cls, L"screenClass") == 0) {
                g_hAudienceScreenWnd = nullptr;
            }
        }
    }
}

void CALLBACK MinimizeEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || !hwnd) return;
    wchar_t cls[64]{};
    if (!GetClassNameW(hwnd, cls, 64)) return;
    if (wcscmp(cls, L"PPTFrameClass") == 0 || wcscmp(cls, L"screenClass") == 0) {
        if (event == EVENT_SYSTEM_MINIMIZESTART) {
            HideAllOverlays();
            UpdateHotkeyRegistration(false);
            g_restoreAnimUntilTick = 0;
        } else if (event == EVENT_SYSTEM_MINIMIZEEND) {
            HideAllOverlays();
            g_restoreAnimUntilTick = GetTickCount64() + kWin11RestoreAnimMs;
            g_comDirty = true;
            g_thumbDirty = true;
        }
    }
}

void CALLBACK MoveSizeEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG idObject, LONG, DWORD, DWORD) {
    if (idObject != OBJID_WINDOW || !hwnd) return;
    wchar_t cls[64]{};
    if (!GetClassNameW(hwnd, cls, 64)) return;
    if (wcscmp(cls, L"PPTFrameClass") == 0 || wcscmp(cls, L"screenClass") == 0) {
        if (event == EVENT_SYSTEM_MOVESIZESTART) {
            g_inMoveSizeLoop = true;
            g_hasCachedEditSlideBox = false;
            HideAllOverlays();
        } else if (event == EVENT_SYSTEM_MOVESIZEEND) {
            g_inMoveSizeLoop = false;
            g_dragSettleUntilTick = GetTickCount64() + kDragSettleMs;
            g_hasCachedEditSlideBox = false;
            g_comDirty = true;
            g_thumbDirty = true;
        }
    }
}

bool IsResizeCursorActive() {
    CURSORINFO ci{sizeof(ci)};
    if (!GetCursorInfo(&ci) || !(ci.flags & CURSOR_SHOWING) || !ci.hCursor) return false;
    static HCURSOR hWE = LoadCursorW(nullptr, IDC_SIZEWE);
    static HCURSOR hNS = LoadCursorW(nullptr, IDC_SIZENS);
    static HCURSOR hNWSE = LoadCursorW(nullptr, IDC_SIZENWSE);
    static HCURSOR hNESW = LoadCursorW(nullptr, IDC_SIZENESW);
    return ci.hCursor == hWE || ci.hCursor == hNS || ci.hCursor == hNWSE || ci.hCursor == hNESW;
}

void CALLBACK CaptureEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG, LONG, DWORD, DWORD) {
    if (g_unloading.load() || g_isPaused || !hwnd) return;
    if (event == EVENT_SYSTEM_CAPTURESTART) {
        if (IsResizeCursorActive()) {
            g_isDraggingSplitter = true;
            g_hasCachedEditSlideBox = false;
            InstantCloakOverlaysCrossThread();
            HideAllOverlays();
        }
    } else if (event == EVENT_SYSTEM_CAPTUREEND) {
        if (g_isDraggingSplitter) {
            g_isDraggingSplitter = false;
            g_dragSettleUntilTick = GetTickCount64() + kDragSettleMs;
            g_hasCachedEditSlideBox = false;
            g_comDirty = true;
            g_thumbDirty = true;
        } else if (g_isVisible) {
            // Immediate COM sync after clicking UI controls (e.g. collapse thumbnail button or zoom slider)
            g_comDirty = true;
            g_thumbDirty = true;
        }
    }
}

void CALLBACK ForegroundEventProc(HWINEVENTHOOK, DWORD event, HWND hwnd, LONG, LONG, DWORD, DWORD) {
    if (event != EVENT_SYSTEM_FOREGROUND || g_unloading.load()) return;
    if (!hwnd) return;

    DWORD fgPid = 0;
    GetWindowThreadProcessId(hwnd, &fgPid);
    bool pptForeground = (fgPid == GetCurrentProcessId()) || IsOurOverlay(hwnd);
    UpdateHotkeyRegistration(pptForeground);

    if (g_isPaused) return;

    HWND hScreen = FindVisibleSlideShowWindow();
    HWND hPopup = nullptr;
    if (hScreen) {
        if (!ShouldKeepVisibleForSlideShow(hScreen, &hPopup)) {
            HideAllOverlays();
        } else if (hPopup) {
            KeepOverlayBehindPopup(hPopup);
        }
        return;
    }

    HWND hFrame = FindVisibleProcessWindow(L"PPTFrameClass");
    if (!hFrame || !ShouldKeepVisibleForEditMode(hFrame, &hPopup)) {
        HideAllOverlays();
    } else if (hPopup) {
        KeepOverlayBehindPopup(hPopup);
    } else if (!g_isVisible && GetTickCount64() >= g_restoreAnimUntilTick) {
        g_comDirty = true;
        PollPowerPoint();
    }
}

// ============================================================================
// Shape Finder
// ============================================================================
WebShapeInfo FindWebShapeOnSlide(IDispatch* pSlide, int slideIndexHint) {
    WebShapeInfo info;
    if (!pSlide || g_settings.urlAccessPolicy == UrlAccessPolicy::Disabled) return info;

    VARIANT vSlideId, vShapes, vCount;
    VariantInit(&vSlideId); VariantInit(&vShapes); VariantInit(&vCount);

    int slideId = -1;
    if (SUCCEEDED(AutoWrapCached(DispidSlot::Slide_SlideID, DISPATCH_PROPERTYGET, &vSlideId, pSlide, L"SlideID", 0))) {
        slideId = static_cast<int>(VariantToLong(vSlideId, -1));
    }

    AutoWrapCached(DispidSlot::Slide_Shapes, DISPATCH_PROPERTYGET, &vShapes, pSlide, L"Shapes", 0);
    if (vShapes.vt == VT_DISPATCH && vShapes.pdispVal) {
        AutoWrapCached(DispidSlot::Shapes_Count, DISPATCH_PROPERTYGET, &vCount, vShapes.pdispVal, L"Count", 0);
        LONG shapeCount = VariantToLong(vCount);

        // Reuse cached scan when the same slide with the same shape count is still active
        // and no EApplication selection/slide event marked shapes dirty.
        if (!g_shapesDirty && g_hasScannedSlide &&
            slideId >= 0 && slideId == g_scannedSlideId &&
            slideIndexHint == g_scannedSlideIndex &&
            shapeCount == g_scannedShapeCount) {
            VariantClear(&vCount);
            VariantClear(&vShapes);
            VariantClear(&vSlideId);
            return g_scannedSlideShape;
        }

        for (int i = 1; i <= shapeCount; i++) {
            VARIANT vIdx, vShape, vName;
            VariantInit(&vIdx); VariantInit(&vShape); VariantInit(&vName);
            vIdx.vt = VT_I4;
            vIdx.lVal = i;

            AutoWrapCached(DispidSlot::Shapes_Item, DISPATCH_METHOD, &vShape, vShapes.pdispVal, L"Item", 1, vIdx);
            if (vShape.vt == VT_DISPATCH && vShape.pdispVal) {
                std::wstring url;

                AutoWrapCached(DispidSlot::Shape_Name, DISPATCH_PROPERTYGET, &vName, vShape.pdispVal, L"Name", 0);
                if (vName.vt == VT_BSTR && vName.bstrVal) {
                    TryExtractWebViewUrl(vName.bstrVal, url);
                }

                if (url.empty()) {
                    VARIANT vHasTf;
                    VariantInit(&vHasTf);
                    if (SUCCEEDED(AutoWrapCached(DispidSlot::Shape_HasTextFrame, DISPATCH_PROPERTYGET, &vHasTf, vShape.pdispVal, L"HasTextFrame", 0)) &&
                        VariantToLong(vHasTf) != 0) {
                        VARIANT vTf, vTr, vText;
                        VariantInit(&vTf); VariantInit(&vTr); VariantInit(&vText);
                        AutoWrapCached(DispidSlot::Shape_TextFrame, DISPATCH_PROPERTYGET, &vTf, vShape.pdispVal, L"TextFrame", 0);
                        if (vTf.vt == VT_DISPATCH && vTf.pdispVal) {
                            AutoWrapCached(DispidSlot::TextFrame_TextRange, DISPATCH_PROPERTYGET, &vTr, vTf.pdispVal, L"TextRange", 0);
                            if (vTr.vt == VT_DISPATCH && vTr.pdispVal) {
                                AutoWrapCached(DispidSlot::TextRange_Text, DISPATCH_PROPERTYGET, &vText, vTr.pdispVal, L"Text", 0);
                                if (vText.vt == VT_BSTR && vText.bstrVal) {
                                    TryExtractWebViewUrl(vText.bstrVal, url);
                                }
                            }
                        }
                        VariantClear(&vText); VariantClear(&vTr); VariantClear(&vTf);
                    }
                    VariantClear(&vHasTf);
                }

                if (!url.empty()) {
                    VARIANT vL, vT, vW, vH;
                    VariantInit(&vL); VariantInit(&vT); VariantInit(&vW); VariantInit(&vH);
                    AutoWrapCached(DispidSlot::Shape_Left, DISPATCH_PROPERTYGET, &vL, vShape.pdispVal, L"Left", 0);
                    AutoWrapCached(DispidSlot::Shape_Top, DISPATCH_PROPERTYGET, &vT, vShape.pdispVal, L"Top", 0);
                    AutoWrapCached(DispidSlot::Shape_Width, DISPATCH_PROPERTYGET, &vW, vShape.pdispVal, L"Width", 0);
                    AutoWrapCached(DispidSlot::Shape_Height, DISPATCH_PROPERTYGET, &vH, vShape.pdispVal, L"Height", 0);

                    info.found = true;
                    info.url = url;
                    info.left = static_cast<float>(VariantToDouble(vL));
                    info.top = static_cast<float>(VariantToDouble(vT));
                    info.width = static_cast<float>(VariantToDouble(vW));
                    info.height = static_cast<float>(VariantToDouble(vH));
                }
            }
            VariantClear(&vName);
            VariantClear(&vShape);
            if (info.found) break;
        }

        g_hasScannedSlide = true;
        g_scannedSlideId = slideId;
        g_scannedSlideIndex = slideIndexHint;
        g_scannedShapeCount = shapeCount;
        g_scannedSlideShape = info;
        g_shapesDirty = false;
    }

    VariantClear(&vCount);
    VariantClear(&vShapes);
    VariantClear(&vSlideId);
    return info;
}

// ============================================================================
// Unified Poller: Slide Show Mode + Edit Mode (Main Canvas + Left Thumbnail)
// ============================================================================
void PollPowerPoint() {
    if (g_isPaused || g_unloading.load() || g_settings.urlAccessPolicy == UrlAccessPolicy::Disabled) {
        HideAllOverlays();
        return;
    }

    ULONGLONG now = GetTickCount64();
    if (now < g_restoreAnimUntilTick) {
        HideAllOverlays();
        return;
    }

    if (g_inMoveSizeLoop) {
        HideAllOverlays();
        return;
    }

    if (g_isDraggingSplitter) {
        if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0) {
            HideAllOverlays();
            return;
        }
        g_isDraggingSplitter = false;
        g_dragSettleUntilTick = now + kDragSettleMs;
        g_hasCachedEditSlideBox = false;
        g_comDirty = true;
        g_thumbDirty = true;
        HideAllOverlays();
        return;
    }

    if (now < g_dragSettleUntilTick) {
        HideAllOverlays();
        return;
    }

    if (g_isVisible && ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0) && IsResizeCursorActive()) {
        g_isDraggingSplitter = true;
        g_hasCachedEditSlideBox = false;
        InstantCloakOverlaysCrossThread();
        HideAllOverlays();
        return;
    }

    HWND hScreen = FindVisibleSlideShowWindow();
    bool inSlideShow = (hScreen != nullptr);

    static bool s_wasInSlideShow = false;
    static ULONGLONG s_lastComPoll = 0;
    if (inSlideShow != s_wasInSlideShow) {
        s_wasInSlideShow = inSlideShow;
        s_lastComPoll = 0;
        g_comDirty = true;
        g_shapesDirty = true;
        g_thumbDirty = true;
        g_lastTarget = {0, 0, 0, 0};
        HideAllOverlays();
        if (!inSlideShow) {
            g_hAudienceScreenWnd = nullptr;
            return;
        }
    }

    HWND hFrame = inSlideShow ? nullptr : FindVisibleProcessWindow(L"PPTFrameClass");
    HWND hPopupAbove = nullptr;

    if (inSlideShow) {
        if (!ShouldKeepVisibleForSlideShow(hScreen, &hPopupAbove)) {
            HideAllOverlays();
            return;
        }
    } else {
        g_hAudienceScreenWnd = nullptr;
        if (!hFrame || !ShouldKeepVisibleForEditMode(hFrame, &hPopupAbove)) {
            HideAllOverlays();
            return;
        }
    }

    if (hPopupAbove && (g_isVisible || g_isThumbVisible)) {
        KeepOverlayBehindPopup(hPopupAbove);
    }

    bool frameMovedOrResized = false;
    if (!inSlideShow && hFrame) {
        RECT rcNowFrame{};
        if (GetWindowRect(hFrame, &rcNowFrame) && !RectsEqual(rcNowFrame, g_lastPolledFrameRect)) {
            g_lastPolledFrameRect = rcNowFrame;
            frameMovedOrResized = true;
        }
    }

    // Throttle COM work in EVERY state (400ms idle, 150ms active); bypass on window resize or COM event
    ULONGLONG minInterval = (g_isVisible || g_isThumbVisible) ? kComPollActiveMs : kComPollIdleMs;
    if (!frameMovedOrResized && !g_comDirty && (now - s_lastComPoll < minInterval)) {
        return;
    }
    s_lastComPoll = now;
    g_comDirty = false;

    IDispatch* pApp = GetPowerPointApp();
    if (!pApp) {
        HideAllOverlays();
        return;
    }

    VARIANT vPres, vPageSetup, vSlideW, vSlideH;
    VariantInit(&vPres); VariantInit(&vPageSetup); VariantInit(&vSlideW); VariantInit(&vSlideH);

    HRESULT hrPres = AutoWrapCached(DispidSlot::App_ActivePresentation, DISPATCH_PROPERTYGET, &vPres, pApp, L"ActivePresentation", 0);
    if (hrPres == RPC_E_DISCONNECTED || hrPres == CO_E_OBJNOTCONNECTED || hrPres == RPC_S_SERVER_UNAVAILABLE) {
        ReleaseCachedPowerPointApp();
        HideAllOverlays();
        return;
    }
    if (vPres.vt == VT_DISPATCH && vPres.pdispVal) {
        AutoWrapCached(DispidSlot::Pres_PageSetup, DISPATCH_PROPERTYGET, &vPageSetup, vPres.pdispVal, L"PageSetup", 0);
        if (vPageSetup.vt == VT_DISPATCH && vPageSetup.pdispVal) {
            AutoWrapCached(DispidSlot::PageSetup_SlideWidth, DISPATCH_PROPERTYGET, &vSlideW, vPageSetup.pdispVal, L"SlideWidth", 0);
            AutoWrapCached(DispidSlot::PageSetup_SlideHeight, DISPATCH_PROPERTYGET, &vSlideH, vPageSetup.pdispVal, L"SlideHeight", 0);
        }
    }

    double slideW = VariantToDouble(vSlideW);
    double slideH = VariantToDouble(vSlideH);

    if (inSlideShow) {
        HideThumbMirror();

        VARIANT vSSWins, vSSCount, vSSWin, vSSHwnd, vView, vSlide;
        VariantInit(&vSSWins); VariantInit(&vSSCount); VariantInit(&vSSWin);
        VariantInit(&vSSHwnd); VariantInit(&vView); VariantInit(&vSlide);

        AutoWrapCached(DispidSlot::App_SlideShowWindows, DISPATCH_PROPERTYGET, &vSSWins, pApp, L"SlideShowWindows", 0);
        if (vSSWins.vt == VT_DISPATCH && vSSWins.pdispVal) {
            AutoWrapCached(DispidSlot::SSWins_Count, DISPATCH_PROPERTYGET, &vSSCount, vSSWins.pdispVal, L"Count", 0);
            if (VariantToLong(vSSCount) >= 1) {
                VARIANT vOne;
                VariantInit(&vOne);
                vOne.vt = VT_I4;
                vOne.lVal = 1;
                AutoWrapCached(DispidSlot::SSWins_Item, DISPATCH_METHOD, &vSSWin, vSSWins.pdispVal, L"Item", 1, vOne);
            }
        }

        if (vSSWin.vt == VT_DISPATCH && vSSWin.pdispVal) {
            HWND hAudience = nullptr;
            if (SUCCEEDED(AutoWrapCached(DispidSlot::SSWin_HWND, DISPATCH_PROPERTYGET, &vSSHwnd, vSSWin.pdispVal, L"HWND", 0)) &&
                VariantToHwnd(vSSHwnd, &hAudience)) {
                g_hAudienceScreenWnd = hAudience;
                hScreen = hAudience;
            }
            AutoWrapCached(DispidSlot::SSWin_View, DISPATCH_PROPERTYGET, &vView, vSSWin.pdispVal, L"View", 0);
        }

        if (!ShouldKeepVisibleForSlideShow(hScreen, &hPopupAbove)) {
            HideAllOverlays();
        } else {
            if (vView.vt == VT_DISPATCH && vView.pdispVal) {
                AutoWrapCached(DispidSlot::SSView_Slide, DISPATCH_PROPERTYGET, &vSlide, vView.pdispVal, L"Slide", 0);
            }

            WebShapeInfo shape = (vSlide.vt == VT_DISPATCH && vSlide.pdispVal)
                                     ? FindWebShapeOnSlide(vSlide.pdispVal, -1)
                                     : WebShapeInfo{};

            if (shape.found && slideW > 0 && slideH > 0 && IsWindowVisible(hScreen)) {
                RECT rcScreen{};
                GetWindowRect(hScreen, &rcScreen);
                double winW = static_cast<double>(rcScreen.right - rcScreen.left);
                double winH = static_cast<double>(rcScreen.bottom - rcScreen.top);

                if (winW > 0 && winH > 0) {
                    double scaleX = winW / slideW;
                    double scaleY = winH / slideH;
                    double scale = (scaleX < scaleY) ? scaleX : scaleY;
                    double offsetX = rcScreen.left + (winW - slideW * scale) / 2.0;
                    double offsetY = rcScreen.top + (winH - slideH * scale) / 2.0;

                    RECT rcTarget = {
                        static_cast<LONG>(std::round(offsetX + shape.left * scale)),
                        static_cast<LONG>(std::round(offsetY + shape.top * scale)),
                        static_cast<LONG>(std::round(offsetX + (shape.left + shape.width) * scale)),
                        static_cast<LONG>(std::round(offsetY + (shape.top + shape.height) * scale))
                    };
                    ShowOrUpdateWebView(rcTarget, shape.url, 1.0, hPopupAbove);
                }
            } else {
                HideAllOverlays();
            }
        }

        VariantClear(&vSlide); VariantClear(&vView); VariantClear(&vSSHwnd);
        VariantClear(&vSSWin); VariantClear(&vSSCount); VariantClear(&vSSWins);
    } else if (hFrame) {
        VARIANT vActiveWin, vViewType, vView, vSlide, vSlideIdx, vActivePane, vPaneViewType;
        VariantInit(&vActiveWin); VariantInit(&vViewType); VariantInit(&vView);
        VariantInit(&vSlide); VariantInit(&vSlideIdx);
        VariantInit(&vActivePane); VariantInit(&vPaneViewType);

        AutoWrapCached(DispidSlot::App_ActiveWindow, DISPATCH_PROPERTYGET, &vActiveWin, pApp, L"ActiveWindow", 0);
        bool validEditView = false;
        int activePaneViewType = 0;
        if (vActiveWin.vt == VT_DISPATCH && vActiveWin.pdispVal) {
            if (SUCCEEDED(AutoWrapCached(DispidSlot::DocWin_ViewType, DISPATCH_PROPERTYGET, &vViewType, vActiveWin.pdispVal, L"ViewType", 0))) {
                LONG vt = VariantToLong(vViewType);
                if (vt == 1 || vt == 9 || vt == 11) {
                    validEditView = true;
                }
            }
            AutoWrapCached(DispidSlot::DocWin_ActivePane, DISPATCH_PROPERTYGET, &vActivePane, vActiveWin.pdispVal, L"ActivePane", 0);
            if (vActivePane.vt == VT_DISPATCH && vActivePane.pdispVal) {
                if (SUCCEEDED(AutoWrapCached(DispidSlot::Pane_ViewType, DISPATCH_PROPERTYGET, &vPaneViewType, vActivePane.pdispVal, L"ViewType", 0))) {
                    activePaneViewType = static_cast<int>(VariantToLong(vPaneViewType));
                }
            }
        }

        bool isEditingText = false;
        if (validEditView && vActiveWin.vt == VT_DISPATCH && vActiveWin.pdispVal) {
            VARIANT vSelCheck, vSelType;
            VariantInit(&vSelCheck); VariantInit(&vSelType);
            AutoWrapCached(DispidSlot::DocWin_Selection, DISPATCH_PROPERTYGET, &vSelCheck, vActiveWin.pdispVal, L"Selection", 0);
            if (vSelCheck.vt == VT_DISPATCH && vSelCheck.pdispVal) {
                if (SUCCEEDED(AutoWrapCached(DispidSlot::Sel_Type, DISPATCH_PROPERTYGET, &vSelType, vSelCheck.pdispVal, L"Type", 0)) &&
                    VariantToLong(vSelType) == 3) {  // ppSelectionText = 3
                    isEditingText = true;
                }
            }
            VariantClear(&vSelType);
            VariantClear(&vSelCheck);
        }

        if (!validEditView || isEditingText || !IsWindowVisible(hFrame) || !ShouldKeepVisibleForEditMode(hFrame, &hPopupAbove)) {
            if (isEditingText) {
                g_shapesDirty = true;
            }
            HideAllOverlays();
        } else {
            RECT rcFrame{};
            GetWindowRect(hFrame, &rcFrame);
            LONG frameW = rcFrame.right - rcFrame.left;
            LONG frameH = rcFrame.bottom - rcFrame.top;

            // Read live Normal View splitter ratios (SplitHorizontal = left thumbnails %, SplitVertical = slide pane %)
            LONG splitH = -1;
            LONG splitV = -1;
            {
                VARIANT vSplitH, vSplitV;
                VariantInit(&vSplitH); VariantInit(&vSplitV);
                if (SUCCEEDED(AutoWrapCached(DispidSlot::DocWin_SplitHorizontal, DISPATCH_PROPERTYGET, &vSplitH, vActiveWin.pdispVal, L"SplitHorizontal", 0))) {
                    splitH = VariantToLong(vSplitH, -1);
                }
                if (SUCCEEDED(AutoWrapCached(DispidSlot::DocWin_SplitVertical, DISPATCH_PROPERTYGET, &vSplitV, vActiveWin.pdispVal, L"SplitVertical", 0))) {
                    splitV = VariantToLong(vSplitV, -1);
                }
                VariantClear(&vSplitV); VariantClear(&vSplitH);
            }

            PaneList paneList;
            EnumChildWindows(hFrame, EnumPaneProc, reinterpret_cast<LPARAM>(&paneList));

            HWND hBestPane = nullptr;
            int bestKind = 99;
            LONG bestWidth = 0;
            RECT rcWorkspace = {
                rcFrame.left,
                rcFrame.top + static_cast<LONG>(std::round(frameH * 0.20)),
                rcFrame.right,
                rcFrame.bottom - 28
            };

            for (const auto& p : paneList.panes) {
                if (p.kind != 1 && p.kind != 2 && p.kind != 3) continue;
                LONG w = p.rc.right - p.rc.left;
                LONG h = p.rc.bottom - p.rc.top;
                if (w > frameW / 3 && h > frameH / 3) {
                    if (p.kind < bestKind || (p.kind == bestKind && w > bestWidth)) {
                        bestKind = p.kind;
                        bestWidth = w;
                        hBestPane = p.hwnd;
                        rcWorkspace = p.rc;
                    }
                }
            }

            LONG wsW = rcWorkspace.right - rcWorkspace.left;
            LONG wsH = rcWorkspace.bottom - rcWorkspace.top;

            // Compute exact left thumbnail strip width from SplitHorizontal (handles widening & collapsing!)
            LONG leftStripRight = rcWorkspace.left;
            if (bestKind == 1 && rcWorkspace.left > rcFrame.left + 60) {
                leftStripRight = rcWorkspace.left;
            } else if (splitH >= 0 && splitH <= 70 && wsW > 100) {
                if (splitH <= 2) {
                    leftStripRight = rcWorkspace.left + 28;  // Collapsed "Thumbnails" vertical tab
                } else {
                    leftStripRight = rcWorkspace.left + static_cast<LONG>(std::round(wsW * (static_cast<double>(splitH) / 100.0)));
                }
            } else {
                leftStripRight = rcFrame.left + (std::min)(static_cast<LONG>(225), frameW / 8);
            }
            RECT rcLeftStrip = {rcFrame.left, rcWorkspace.top, leftStripRight, rcWorkspace.bottom};

            AutoWrapCached(DispidSlot::DocWin_View, DISPATCH_PROPERTYGET, &vView, vActiveWin.pdispVal, L"View", 0);
            LONG curViewZoom = -1;
            if (vView.vt == VT_DISPATCH && vView.pdispVal) {
                AutoWrapCached(DispidSlot::View_Slide, DISPATCH_PROPERTYGET, &vSlide, vView.pdispVal, L"Slide", 0);
                // Only read View.Zoom when Slide Pane is active (when Thumbnails pane is active, View.Zoom is ~30% thumbnail zoom!)
                if (activePaneViewType == 1) {
                    VARIANT vZoom;
                    VariantInit(&vZoom);
                    if (SUCCEEDED(AutoWrapCached(DispidSlot::View_Zoom, DISPATCH_PROPERTYGET, &vZoom, vView.pdispVal, L"Zoom", 0))) {
                        curViewZoom = VariantToLong(vZoom, -1);
                    }
                    VariantClear(&vZoom);
                }
            }

            // Detect layout/splitter changes and pause overlays while user is actively dragging
            bool layoutChanged =
                !RectsEqual(rcFrame, g_cachedEditFrameRect) ||
                !RectsEqual(rcWorkspace, g_cachedEditWorkspaceRect) ||
                (splitH >= 0 && splitH != g_cachedSplitH) ||
                (splitV >= 0 && splitV != g_cachedSplitV) ||
                (activePaneViewType == 1 && curViewZoom > 0 && curViewZoom != g_cachedEditZoom);
            if (layoutChanged) {
                g_hasCachedEditSlideBox = false;
                if ((GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0) {
                    g_isDraggingSplitter = true;
                    g_cachedEditFrameRect = rcFrame;
                    g_cachedEditWorkspaceRect = rcWorkspace;
                    g_cachedSplitH = splitH;
                    g_cachedSplitV = splitV;
                    HideAllOverlays();
                    VariantClear(&vPaneViewType); VariantClear(&vActivePane);
                    VariantClear(&vSlideIdx); VariantClear(&vSlide); VariantClear(&vView);
                    VariantClear(&vViewType); VariantClear(&vActiveWin);
                    VariantClear(&vSlideH); VariantClear(&vSlideW);
                    VariantClear(&vPageSetup); VariantClear(&vPres);
                    return;
                }
            }

            // Capture 0px-exact Slide Pane bounds via PointsToScreenPixelsX/Y.
            // If another pane (e.g. Thumbnails) is active and the layout just changed,
            // briefly probe the Slide Pane (ViewType == 1) and restore the previous pane in <1ms.
            if (slideW > 0 && slideH > 0 && (activePaneViewType == 1 || !g_hasCachedEditSlideBox)) {
                IDispatch* pPrevPaneToRestore = nullptr;
                bool canQuerySlidePixels = (activePaneViewType == 1);

                if (!canQuerySlidePixels) {
                    VARIANT vPanes, vPanesCount;
                    VariantInit(&vPanes); VariantInit(&vPanesCount);
                    AutoWrapCached(DispidSlot::DocWin_Panes, DISPATCH_PROPERTYGET, &vPanes, vActiveWin.pdispVal, L"Panes", 0);
                    if (vPanes.vt == VT_DISPATCH && vPanes.pdispVal) {
                        AutoWrapCached(DispidSlot::Panes_Count, DISPATCH_PROPERTYGET, &vPanesCount, vPanes.pdispVal, L"Count", 0);
                        LONG paneCount = VariantToLong(vPanesCount);
                        for (LONG pi = 1; pi <= paneCount; pi++) {
                            VARIANT vIdx, vPane, vPvt;
                            VariantInit(&vIdx); VariantInit(&vPane); VariantInit(&vPvt);
                            vIdx.vt = VT_I4;
                            vIdx.lVal = pi;
                            AutoWrapCached(DispidSlot::Panes_Item, DISPATCH_METHOD, &vPane, vPanes.pdispVal, L"Item", 1, vIdx);
                            if (vPane.vt == VT_DISPATCH && vPane.pdispVal) {
                                if (SUCCEEDED(AutoWrapCached(DispidSlot::Pane_ViewType, DISPATCH_PROPERTYGET, &vPvt, vPane.pdispVal, L"ViewType", 0)) &&
                                    VariantToLong(vPvt) == 1) {
                                    g_inPaneProbe = true;
                                    if (SUCCEEDED(AutoWrapCached(DispidSlot::Pane_Activate, DISPATCH_METHOD, nullptr, vPane.pdispVal, L"Activate", 0))) {
                                        canQuerySlidePixels = true;
                                        pPrevPaneToRestore = (vActivePane.vt == VT_DISPATCH) ? vActivePane.pdispVal : nullptr;
                                    } else {
                                        g_inPaneProbe = false;
                                    }
                                    VariantClear(&vPvt);
                                    VariantClear(&vPane);
                                    break;
                                }
                            }
                            VariantClear(&vPvt);
                            VariantClear(&vPane);
                        }
                    }
                    VariantClear(&vPanesCount);
                    VariantClear(&vPanes);
                }

                if (canQuerySlidePixels) {
                    VARIANT vArg0, vArgSW, vArgSH;
                    VARIANT vSL, vST, vSR, vSB;
                    VariantInit(&vArg0); VariantInit(&vArgSW); VariantInit(&vArgSH);
                    VariantInit(&vSL); VariantInit(&vST); VariantInit(&vSR); VariantInit(&vSB);

                    vArg0.vt = VT_R4;  vArg0.fltVal = 0.0f;
                    vArgSW.vt = VT_R4; vArgSW.fltVal = static_cast<float>(slideW);
                    vArgSH.vt = VT_R4; vArgSH.fltVal = static_cast<float>(slideH);

                    HRESULT hr0 = AutoWrapCached(DispidSlot::DocWin_PointsToScreenPixelsX, DISPATCH_METHOD, &vSL, vActiveWin.pdispVal, L"PointsToScreenPixelsX", 1, vArg0);
                    HRESULT hr1 = AutoWrapCached(DispidSlot::DocWin_PointsToScreenPixelsY, DISPATCH_METHOD, &vST, vActiveWin.pdispVal, L"PointsToScreenPixelsY", 1, vArg0);
                    HRESULT hr2 = AutoWrapCached(DispidSlot::DocWin_PointsToScreenPixelsX, DISPATCH_METHOD, &vSR, vActiveWin.pdispVal, L"PointsToScreenPixelsX", 1, vArgSW);
                    HRESULT hr3 = AutoWrapCached(DispidSlot::DocWin_PointsToScreenPixelsY, DISPATCH_METHOD, &vSB, vActiveWin.pdispVal, L"PointsToScreenPixelsY", 1, vArgSH);

                    if (curViewZoom <= 0 && vView.vt == VT_DISPATCH && vView.pdispVal) {
                        VARIANT vZoomNow;
                        VariantInit(&vZoomNow);
                        if (SUCCEEDED(AutoWrapCached(DispidSlot::View_Zoom, DISPATCH_PROPERTYGET, &vZoomNow, vView.pdispVal, L"Zoom", 0))) {
                            curViewZoom = VariantToLong(vZoomNow, -1);
                        }
                        VariantClear(&vZoomNow);
                    }

                    LONG sl = VariantToLong(vSL), st = VariantToLong(vST);
                    LONG sr = VariantToLong(vSR), sb = VariantToLong(vSB);
                    if (SUCCEEDED(hr0) && SUCCEEDED(hr1) && SUCCEEDED(hr2) && SUCCEEDED(hr3) &&
                        (sr - sl) > frameW / 6 && (sb - st) > frameH / 6) {
                        g_cachedEditSlideBox = {sl, st, sr, sb};
                        g_cachedEditFrameRect = rcFrame;
                        g_cachedEditWorkspaceRect = rcWorkspace;
                        g_cachedSplitH = splitH;
                        g_cachedSplitV = splitV;
                        g_cachedEditZoom = curViewZoom;
                        g_hasCachedEditSlideBox = true;
                        layoutChanged = false;
                    }
                }

                if (pPrevPaneToRestore) {
                    AutoWrapCached(DispidSlot::Pane_Activate, DISPATCH_METHOD, nullptr, pPrevPaneToRestore, L"Activate", 0);
                }
                g_inPaneProbe = false;
            }

            if (vSlide.vt != VT_DISPATCH || !vSlide.pdispVal) {
                VARIANT vSel, vSlideRange, vSrCount;
                VariantInit(&vSel); VariantInit(&vSlideRange); VariantInit(&vSrCount);
                AutoWrapCached(DispidSlot::DocWin_Selection, DISPATCH_PROPERTYGET, &vSel, vActiveWin.pdispVal, L"Selection", 0);
                if (vSel.vt == VT_DISPATCH && vSel.pdispVal) {
                    AutoWrapCached(DispidSlot::Sel_SlideRange, DISPATCH_PROPERTYGET, &vSlideRange, vSel.pdispVal, L"SlideRange", 0);
                    if (vSlideRange.vt == VT_DISPATCH && vSlideRange.pdispVal) {
                        AutoWrapCached(DispidSlot::SlideRange_Count, DISPATCH_PROPERTYGET, &vSrCount, vSlideRange.pdispVal, L"Count", 0);
                        if (VariantToLong(vSrCount) >= 1) {
                            VARIANT vOne;
                            VariantInit(&vOne);
                            vOne.vt = VT_I4;
                            vOne.lVal = 1;
                            AutoWrapCached(DispidSlot::SlideRange_Item, DISPATCH_METHOD, &vSlide, vSlideRange.pdispVal, L"Item", 1, vOne);
                        }
                    }
                }
                VariantClear(&vSrCount); VariantClear(&vSlideRange); VariantClear(&vSel);
            }

            int activeSlideIndex = 0;
            if (vSlide.vt == VT_DISPATCH && vSlide.pdispVal) {
                if (SUCCEEDED(AutoWrapCached(DispidSlot::Slide_SlideIndex, DISPATCH_PROPERTYGET, &vSlideIdx, vSlide.pdispVal, L"SlideIndex", 0))) {
                    activeSlideIndex = static_cast<int>(VariantToLong(vSlideIdx));
                }
            }

            std::vector<ChildPaneInfo> leftPanes;
            for (const auto& p : paneList.panes) {
                if (p.hwnd == hBestPane) continue;
                LONG w = p.rc.right - p.rc.left;
                LONG h = p.rc.bottom - p.rc.top;
                if (p.rc.left < leftStripRight + 40 && w >= 50 && w <= (std::max)(static_cast<LONG>(360), leftStripRight - rcFrame.left + 40) && h > 150) {
                    leftPanes.push_back(p);
                }
            }

            WebShapeInfo shape = (vSlide.vt == VT_DISPATCH && vSlide.pdispVal)
                                     ? FindWebShapeOnSlide(vSlide.pdispVal, activeSlideIndex)
                                     : WebShapeInfo{};

            if (shape.found && slideW > 0 && slideH > 0) {
                g_cachedWebSlideIndex = activeSlideIndex;
                g_cachedWebShape = shape;

                RECT rcRaw{};
                bool haveRect = false;

                // Use exact cached Slide Pane bounds when layout signature matches (0px error)
                if (g_hasCachedEditSlideBox && !layoutChanged) {
                    double scaleX = static_cast<double>(g_cachedEditSlideBox.right - g_cachedEditSlideBox.left) / slideW;
                    double scaleY = static_cast<double>(g_cachedEditSlideBox.bottom - g_cachedEditSlideBox.top) / slideH;
                    rcRaw = {
                        static_cast<LONG>(std::round(g_cachedEditSlideBox.left + shape.left * scaleX)),
                        static_cast<LONG>(std::round(g_cachedEditSlideBox.top + shape.top * scaleY)),
                        static_cast<LONG>(std::round(g_cachedEditSlideBox.left + (shape.left + shape.width) * scaleX)),
                        static_cast<LONG>(std::round(g_cachedEditSlideBox.top + (shape.top + shape.height) * scaleY))
                    };
                    haveRect = true;
                }

                // Live splitter-aware fallback when user drags/collapses left thumbnail pane, notes pane, or resizes window
                if (!haveRect) {
                    RECT rcCanvas = rcWorkspace;
                    if (bestKind != 1) {
                        rcCanvas.left = leftStripRight;
                        rcCanvas.right = (std::max)(rcCanvas.left + 100, rcWorkspace.right - 18);
                        if (splitV >= 20 && splitV < 100 && wsH > 120) {
                            rcCanvas.bottom = rcWorkspace.top + static_cast<LONG>(std::round(wsH * (static_cast<double>(splitV) / 100.0)));
                        } else if (rcCanvas.bottom - rcCanvas.top > 300) {
                            rcCanvas.bottom -= 72;
                        }
                    }
                    double paneW = static_cast<double>(rcCanvas.right - rcCanvas.left);
                    double paneH = static_cast<double>(rcCanvas.bottom - rcCanvas.top);
                    if (paneW > 80 && paneH > 80) {
                        // Prefer exact PowerPoint scale from DPI * View.Zoom (matches status bar zoom to ~1px)
                        double pxPerPt = 0.0;
                        if (curViewZoom >= 25 && curViewZoom <= 400) {
                            double dpi = GetWindowDpi(hFrame);
                            double exactScale = (dpi / 72.0) * (static_cast<double>(curViewZoom) / 100.0);
                            if (slideW * exactScale <= paneW + 6.0 && slideH * exactScale <= paneH + 6.0) {
                                pxPerPt = exactScale;
                            }
                        }
                        if (pxPerPt <= 0.0) {
                            double availW = (std::max)(40.0, paneW - 56.0);
                            double availH = (std::max)(40.0, paneH - 56.0);
                            double sx = availW / slideW;
                            double sy = availH / slideH;
                            pxPerPt = (sx < sy) ? sx : sy;
                        }

                        double slidePxW = slideW * pxPerPt;
                        double slidePxH = slideH * pxPerPt;
                        double originX = rcCanvas.left + (paneW - slidePxW) / 2.0;
                        double originY = rcCanvas.top + (paneH - slidePxH) / 2.0;

                        rcRaw = {
                            static_cast<LONG>(std::round(originX + shape.left * pxPerPt)),
                            static_cast<LONG>(std::round(originY + shape.top * pxPerPt)),
                            static_cast<LONG>(std::round(originX + (shape.left + shape.width) * pxPerPt)),
                            static_cast<LONG>(std::round(originY + (shape.top + shape.height) * pxPerPt))
                        };
                        haveRect = true;
                    }
                }

                if (haveRect && ShouldKeepVisibleForEditMode(hFrame, &hPopupAbove)) {
                    double refScale = ComputeFullscreenRefScale(hFrame, slideW, slideH);
                    double editScale = (shape.width > 0.0f)
                                           ? (static_cast<double>(rcRaw.right - rcRaw.left) / static_cast<double>(shape.width))
                                           : refScale;
                    double proportionalZoom = (refScale > 0.0) ? (editScale / refScale) : 1.0;

                    RECT rcClipBox = rcWorkspace;
                    if (bestKind != 1) {
                        rcClipBox.left = leftStripRight;
                        if (splitV >= 20 && splitV < 100 && wsH > 120) {
                            rcClipBox.bottom = rcWorkspace.top + static_cast<LONG>(std::round(wsH * (static_cast<double>(splitV) / 100.0)));
                        }
                    }
                    RECT rcFinal{};
                    if (!IntersectRect(&rcFinal, &rcRaw, &rcClipBox)) {
                        HideAllOverlays();
                    } else {
                        ShowOrUpdateWebView(rcFinal, shape.url, proportionalZoom, hPopupAbove);
                        if ((rcLeftStrip.right - rcLeftStrip.left) >= 50) {
                            UpdateLeftThumbnailPreview(
                                hFrame, leftPanes, rcLeftStrip,
                                activeSlideIndex, true, shape,
                                slideW, slideH, hPopupAbove
                            );
                        } else {
                            HideThumbMirror();
                        }
                    }
                } else {
                    HideAllOverlays();
                }
            } else {
                HideMainWebViewOnly(true);
                if (g_cachedWebSlideIndex > 0 && g_cachedWebShape.found && g_hCachedSnapBmp &&
                    (rcLeftStrip.right - rcLeftStrip.left) >= 50) {
                    UpdateLeftThumbnailPreview(
                        hFrame, leftPanes, rcLeftStrip,
                        g_cachedWebSlideIndex, false, g_cachedWebShape,
                        slideW, slideH, hPopupAbove
                    );
                } else {
                    HideThumbMirror();
                }
            }
        }

        VariantClear(&vPaneViewType); VariantClear(&vActivePane);
        VariantClear(&vSlideIdx); VariantClear(&vSlide); VariantClear(&vView);
        VariantClear(&vViewType); VariantClear(&vActiveWin);
    }

    VariantClear(&vSlideH); VariantClear(&vSlideW);
    VariantClear(&vPageSetup); VariantClear(&vPres);
}

// ============================================================================
// Overlay Windows & Dedicated STA Worker Thread
// ============================================================================
LRESULT CALLBACK OverlayWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_HOTKEY:
            if (wParam == kHotkeyToggleId) {
                g_isPaused = !g_isPaused;
                Wh_Log(L"[PPTWebViewer] Hotkey Ctrl+Alt+W -> %s", g_isPaused ? L"PAUSED (edit link mode)" : L"ACTIVE");
                if (g_isPaused) {
                    HideAllOverlays();
                } else {
                    PollPowerPoint();
                }
            }
            return 0;
        case kMsgComEvent:
            if (!g_unloading.load()) {
                PollPowerPoint();
            }
            return 0;
        case kMsgReloadSettings: {
            LoadSettings();
            g_loggedNoFallbackBrowser = false;
            g_fallbackBrowserPath.clear();
            g_comDirty = true;
            g_shapesDirty = true;
            g_thumbDirty = true;
            g_hasScannedSlide = false;
            g_hasCachedUiaThumb = false;

            HWND hFg = GetForegroundWindow();
            DWORD fgPid = 0;
            if (hFg) GetWindowThreadProcessId(hFg, &fgPid);
            UpdateHotkeyRegistration(hFg && (fgPid == GetCurrentProcessId() || IsOurOverlay(hFg)));

            if (g_settings.urlAccessPolicy == UrlAccessPolicy::Disabled) {
                HideAllOverlays();
                StopFallbackBrowser();
            } else if (g_settings.engineMode == EngineMode::ChromiumFallback) {
                if (g_webController) {
                    g_webController->put_IsVisible(FALSE);
                }
                g_usingFallbackBrowser = true;
                StopFallbackBrowser();
                if (g_hOverlayWnd) {
                    SetWindowDwmCloak(g_hOverlayWnd, true);
                    ShowWindow(g_hOverlayWnd, SW_HIDE);
                }
            } else {
                StopFallbackBrowser();
                g_usingFallbackBrowser = false;
                g_wv2Unavailable = false;
            }
            Wh_Log(L"[PPTWebViewer] Settings reloaded (policy=%d, engineMode=%d)",
                   static_cast<int>(g_settings.urlAccessPolicy), static_cast<int>(g_settings.engineMode));
            PollPowerPoint();
            return 0;
        }
        case WM_TIMER:
            if (wParam == kTimerId && !g_unloading.load()) {
                PollPowerPoint();
            }
            return 0;
        case WM_CLOSE:
            StopFallbackBrowser();
            ReleaseCachedPowerPointApp();
            KillTimer(hwnd, kTimerId);
            UpdateHotkeyRegistration(false);
            if (g_hFgEventHook) {
                UnhookWinEvent(g_hFgEventHook);
                g_hFgEventHook = nullptr;
            }
            if (g_hCaptureEventHook) {
                UnhookWinEvent(g_hCaptureEventHook);
                g_hCaptureEventHook = nullptr;
            }
            if (g_hMoveSizeEventHook) {
                UnhookWinEvent(g_hMoveSizeEventHook);
                g_hMoveSizeEventHook = nullptr;
            }
            if (g_hMinEventHook) {
                UnhookWinEvent(g_hMinEventHook);
                g_hMinEventHook = nullptr;
            }
            if (g_hWinEventHook) {
                UnhookWinEvent(g_hWinEventHook);
                g_hWinEventHook = nullptr;
            }
            if (g_hDwmThumb) {
                DwmUnregisterThumbnail(g_hDwmThumb);
                g_hDwmThumb = nullptr;
            }
            if (g_hThumbOverlayWnd) {
                g_atomicThumbWnd.store(nullptr);
                DestroyWindow(g_hThumbOverlayWnd);
                g_hThumbOverlayWnd = nullptr;
            }
            if (g_hCachedSnapBmp) {
                DeleteObject(g_hCachedSnapBmp);
                g_hCachedSnapBmp = nullptr;
            }
            if (g_webView) {
                g_webView->Release();
                g_webView = nullptr;
            }
            if (g_webController) {
                g_webController->Close();
                g_webController->Release();
                g_webController = nullptr;
            }
            g_atomicOverlayWnd.store(nullptr);
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            g_atomicOverlayWnd.store(nullptr);
            g_hOverlayWnd = nullptr;
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK ThumbWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            if (!g_useLiveDwmThumb && g_hCachedSnapBmp && g_cachedSnapW > 0 && g_cachedSnapH > 0) {
                RECT rc{};
                GetClientRect(hwnd, &rc);
                HDC hdcMem = CreateCompatibleDC(hdc);
                if (hdcMem) {
                    HGDIOBJ hOld = SelectObject(hdcMem, g_hCachedSnapBmp);
                    SetStretchBltMode(hdc, HALFTONE);
                    SetBrushOrgEx(hdc, 0, 0, nullptr);
                    StretchBlt(
                        hdc, 0, 0, rc.right - rc.left, rc.bottom - rc.top,
                        hdcMem, 0, 0, g_cachedSnapW, g_cachedSnapH,
                        SRCCOPY
                    );
                    SelectObject(hdcMem, hOld);
                    DeleteDC(hdcMem);
                }
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

DWORD WINAPI WorkerThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    CoCreateInstance(CLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER, IID_IUIAutomation, reinterpret_cast<void**>(&g_pUia));

    HINSTANCE hInst = GetModuleHandleW(nullptr);

    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = OverlayWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = kOverlayClass;
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

    WNDCLASSEXW wcThumb{sizeof(wcThumb)};
    wcThumb.lpfnWndProc = ThumbWndProc;
    wcThumb.hInstance = hInst;
    wcThumb.lpszClassName = kThumbClass;
    wcThumb.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);

    bool regMain = RegisterClassExW(&wc) != 0;
    bool regThumb = RegisterClassExW(&wcThumb) != 0;

    if (regMain) {
        g_hOverlayWnd = CreateWindowExW(
            WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
            kOverlayClass, L"",
            WS_POPUP | WS_CLIPCHILDREN,
            0, 0, 100, 100,
            nullptr, nullptr, hInst, nullptr
        );
        g_atomicOverlayWnd.store(g_hOverlayWnd);

        if (regThumb) {
            g_hThumbOverlayWnd = CreateWindowExW(
                WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
                kThumbClass, L"",
                WS_POPUP,
                0, 0, 60, 40,
                nullptr, nullptr, hInst, nullptr
            );
            g_atomicThumbWnd.store(g_hThumbOverlayWnd);
        }

        if (g_hOverlayWnd) {
            if (g_unloading.load()) {
                if (g_hThumbOverlayWnd) {
                    g_atomicThumbWnd.store(nullptr);
                    DestroyWindow(g_hThumbOverlayWnd);
                    g_hThumbOverlayWnd = nullptr;
                }
                g_atomicOverlayWnd.store(nullptr);
                DestroyWindow(g_hOverlayWnd);
                g_hOverlayWnd = nullptr;
            } else {
                BOOL disableTransitions = FALSE;
                DwmSetWindowAttribute(g_hOverlayWnd, DWMWA_TRANSITIONS_FORCEDISABLED, &disableTransitions, sizeof(disableTransitions));

                g_hWinEventHook = SetWinEventHook(
                    EVENT_OBJECT_DESTROY, EVENT_OBJECT_HIDE,
                    nullptr, WinEventProc, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT
                );
                g_hMinEventHook = SetWinEventHook(
                    EVENT_SYSTEM_MINIMIZESTART, EVENT_SYSTEM_MINIMIZEEND,
                    nullptr, MinimizeEventProc, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT
                );
                g_hMoveSizeEventHook = SetWinEventHook(
                    EVENT_SYSTEM_MOVESIZESTART, EVENT_SYSTEM_MOVESIZEEND,
                    nullptr, MoveSizeEventProc, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT
                );
                g_hCaptureEventHook = SetWinEventHook(
                    EVENT_SYSTEM_CAPTURESTART, EVENT_SYSTEM_CAPTUREEND,
                    nullptr, CaptureEventProc, GetCurrentProcessId(), 0, WINEVENT_OUTOFCONTEXT
                );
                g_hFgEventHook = SetWinEventHook(
                    EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                    nullptr, ForegroundEventProc, 0, 0, WINEVENT_OUTOFCONTEXT
                );

                // Register Ctrl+Alt+W only if PowerPoint is currently in the foreground
                HWND hFg = GetForegroundWindow();
                DWORD fgPid = 0;
                if (hFg) GetWindowThreadProcessId(hFg, &fgPid);
                UpdateHotkeyRegistration(hFg && (fgPid == GetCurrentProcessId() || IsOurOverlay(hFg)));

                SetTimer(g_hOverlayWnd, kTimerId, kPollIntervalMs, nullptr);
                Wh_Log(L"[PPTWebViewer] v2.0.1.0 (Build 12) STA thread started (Office 2016-365 + WebView2/Chromium fallback)");

                MSG msg{};
                while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
            }
        }
    }

    g_atomicThumbWnd.store(nullptr);
    g_atomicOverlayWnd.store(nullptr);

    if (g_hFgEventHook) {
        UnhookWinEvent(g_hFgEventHook);
        g_hFgEventHook = nullptr;
    }
    if (g_hCaptureEventHook) {
        UnhookWinEvent(g_hCaptureEventHook);
        g_hCaptureEventHook = nullptr;
    }
    if (g_hMoveSizeEventHook) {
        UnhookWinEvent(g_hMoveSizeEventHook);
        g_hMoveSizeEventHook = nullptr;
    }
    if (g_hMinEventHook) {
        UnhookWinEvent(g_hMinEventHook);
        g_hMinEventHook = nullptr;
    }
    if (g_hWinEventHook) {
        UnhookWinEvent(g_hWinEventHook);
        g_hWinEventHook = nullptr;
    }
    if (regThumb) UnregisterClassW(kThumbClass, hInst);
    if (regMain) UnregisterClassW(kOverlayClass, hInst);

    if (g_pUia) {
        g_pUia->Release();
        g_pUia = nullptr;
    }

    CoUninitialize();
    return 0;
}

BOOL Wh_ModInit() {
    g_unloading.store(false);
    LoadSettings();
    Wh_SetFunctionHook(
        reinterpret_cast<void*>(ShowWindow),
        reinterpret_cast<void*>(ShowWindow_Hook),
        reinterpret_cast<void**>(&pOriginalShowWindow)
    );
    Wh_SetFunctionHook(
        reinterpret_cast<void*>(DestroyWindow),
        reinterpret_cast<void*>(DestroyWindow_Hook),
        reinterpret_cast<void**>(&pOriginalDestroyWindow)
    );
    g_hWorkerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, &g_workerThreadId);
    return TRUE;
}

void Wh_ModUninit() {
    g_unloading.store(true);
    InstantCloakOverlaysCrossThread();
    if (HWND hOv = g_atomicOverlayWnd.load()) {
        PostMessageW(hOv, WM_CLOSE, 0, 0);  // WM_DESTROY calls PostQuitMessage.
    }
    if (g_hWorkerThread) {
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = nullptr;
    }
    g_workerThreadId = 0;
}

void Wh_ModSettingsChanged() {
    HWND hOv = g_atomicOverlayWnd.load();
    if (hOv) {
        PostMessageW(hOv, kMsgReloadSettings, 0, 0);
    }
}

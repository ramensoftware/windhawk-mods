// ==WindhawkMod==
// @id              radio-taskbar
// @name            Radio Taskbar
// @description     Transparent radio widget integrated into the Windows 11 taskbar.
// @version         1.0.2
// @author          Inotox
// @github          https://github.com/Inotox
// @license         GPL-3.0-or-later
// @include         explorer.exe
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -luser32 -lshell32 -ldwmapi -lcomctl32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Radio Taskbar

A lightweight, transparent internet radio player embedded directly into the Windows 11 taskbar.

## Preview
![Screenshot](https://i.imgur.com/fhqyE35.png)

## Features
* **Native Taskbar Integration:** The widget is part of the taskbar's own layout. It is transparent and follows your Windows theme automatically.
* **Modern Windows 11 Flyout:** Click the station name (or right-click the widget) to open a flyout with a scrollable station list, a play/pause button and an interactive volume slider.
* **Quick Controls:**
  * **Left-click Play/Pause icon:** Start or stop playback.
  * **Left-click station name / Right-click widget:** Open or close the station & volume flyout.
  * **Media keys (optional):** Enable *Control the radio with media keys* in the settings to use Play/Pause, Next and Previous. They are only captured while the radio is playing, so other players keep working the rest of the time.
  * **Mouse wheel:** Scroll over the widget to adjust volume.

![GIF](https://i.imgur.com/HujrWgz.gif)

## Settings
* **Maximum widget width (px):** Maximum width before long station names are truncated with an ellipsis.
* **Widget text color:** Custom hex color (e.g. `#FFFFFF` (white), `#00D4FF` (blue)) or `auto` to follow the active Windows theme.
* **Station name font size (px):** Custom font size in pixels for the station name (`0` = default size).
* **Initial volume (0-100):** Default audio volume when the mod loads.
* **Autoplay on startup:** Automatically starts playing the selected station when the mod starts.
* **Control the radio with media keys:** Off by default. While the radio plays, Play/Pause, Next and Previous keys control it instead of other players.
* **Radio Stations:** Add your favorite stations using a **Station name** and a **Stream URL**. If the name is left empty, the URL is shown instead.

### How to find compatible radio stream URLs
This mod plays direct **MP3** or **AAC** audio streams (HTTP/HTTPS). HLS playlists (`.m3u8`) are not supported.
1. Go to [radio-browser.info](https://www.radio-browser.info/).
2. Search for your desired radio station.
3. Copy the direct stream URL and paste it into the **Stream URL** field in the mod settings.

### Notes
* Requires the Windows 11 taskbar. The first time the mod is enabled, Windhawk may show a "Loading symbols" window for `taskbar.dll`; this is normal and happens only once per Windows version.
* The widget is shown on the primary taskbar only.
* If a stream cannot be reached or the connection drops, playback stops and the widget switches back to the paused state.
* **Network access:** The mod connects only to the stream URLs you enter, and only while a station is playing (or at sign-in with *Autoplay on startup* enabled). Nothing is contacted while playback is stopped.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- width: 220
  $name: Maximum widget width (px)
- textColor: "auto"
  $name: Widget text color
  $description: 'Enter a hex color (e.g. #FFFFFF, #00D4FF) or "auto" to match the Windows theme.'
- fontSize: 0
  $name: Station name font size (px)
  $description: 'Font size in pixels for the station name (0 = default size).'
- volume: 50
  $name: Initial volume (0-100)
- autoplay: false
  $name: Autoplay on startup
- mediaKeys: false
  $name: Control the radio with media keys
  $description: 'Play/Pause, Next and Previous keys control the radio, but only while it is playing. During playback, other players do not receive these keys.'
- stations:
  - - name: ""
      $name: Station name
    - url: ""
      $name: Stream URL
  $name: Radio Stations
  $description: 'Enter a name and a stream URL (find it on https://www.radio-browser.info/).'
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <windows.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <mfplay.h>
#include <commctrl.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdio>
#include <cwctype>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.UI.Input.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Interop.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

////////////////////////////////////////////////////////////////////////////////
// IPC between the audio process (windhawk.exe) and the widget (explorer.exe).
// The audio process sends its state with WM_COPYDATA to a message-only window
// owned by Explorer. Explorer sends commands back with PostMessage.
////////////////////////////////////////////////////////////////////////////////
namespace RadioIpc {
constexpr const wchar_t* kToolWindowClass = L"RadioTaskbarToolWnd";
constexpr const wchar_t* kReceiverClass = L"RadioTaskbarXamlReceiver";
constexpr ULONG_PTR kCopyDataId = 0x52444F31;

constexpr UINT kCmdPlayPause = WM_APP + 3;
constexpr UINT kCmdSelect = WM_APP + 4;  // wParam = station index
constexpr UINT kCmdVolume = WM_APP + 5;  // wParam = 0..100
constexpr UINT kResend = WM_APP + 6;

constexpr int kMaxStations = 64;
constexpr int kNameLen = 96;

struct Payload {
    UINT32 playing;
    INT32 volume;
    INT32 current;
    INT32 fontSize;  // 0 = default
    INT32 maxWidth;
    UINT32 useColor;
    UINT32 color;  // RGB(r, g, b)
    UINT32 count;
    wchar_t names[kMaxStations][kNameLen];
};
}  // namespace RadioIpc

namespace ModHost {
HANDLE uiThread = nullptr;
std::atomic<bool> stopRequested{false};
std::atomic<HWND> window{nullptr};
HMODULE module = nullptr;
}  // namespace ModHost

////////////////////////////////////////////////////////////////////////////////
// Audio process: player, media keys, state.
////////////////////////////////////////////////////////////////////////////////
namespace radio_tool {
namespace {

using namespace RadioIpc;

struct Station {
    std::wstring name;
    std::wstring url;
};

constexpr UINT kReloadMsg = WM_APP + 1;
constexpr UINT kPlayerStoppedMsg = WM_APP + 2;  // lParam = IMFPMediaPlayer*
constexpr UINT_PTR kTimerReceiver = 1;

using MFPCreateMediaPlayerFn = HRESULT(WINAPI*)(LPCWSTR, BOOL,
                                                MFP_CREATION_OPTIONS,
                                                IMFPMediaPlayerCallback*, HWND,
                                                IMFPMediaPlayer**);

std::vector<Station> g_st;
int g_cur = 0;
int g_vol = 50;
int g_fontSize = 0;
int g_maxW = 220;
bool g_playing = false;
bool g_autoplay = false;
bool g_mediaKeys = false;
bool g_hotkeysRegistered = false;
bool g_useColor = false;
COLORREF g_color = RGB(245, 245, 245);

// mfplay.dll is only loaded in the audio process, never in Explorer.
HMODULE g_mfplay = nullptr;
MFPCreateMediaPlayerFn g_createPlayer = nullptr;

IMFPMediaPlayer* g_player = nullptr;
HWND g_hwnd = nullptr;
HWND g_lastReceiver = nullptr;

// Called by Media Foundation on its own threads: only posts a message.
class PlayerCallback : public IMFPMediaPlayerCallback {
   public:
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, __uuidof(IUnknown)) ||
            IsEqualIID(riid, __uuidof(IMFPMediaPlayerCallback))) {
            *ppv = static_cast<IMFPMediaPlayerCallback*>(this);
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }
    STDMETHODIMP_(ULONG) AddRef() override { return 2; }
    STDMETHODIMP_(ULONG) Release() override { return 1; }

    void STDMETHODCALLTYPE OnMediaPlayerEvent(
        MFP_EVENT_HEADER* header) override {
        if (!header) return;
        bool stopped = header->eEventType == MFP_EVENT_TYPE_ERROR ||
                       header->eEventType == MFP_EVENT_TYPE_PLAYBACK_ENDED ||
                       FAILED(header->hrEvent);
        if (!stopped) return;
        if (HWND window = ModHost::window.load()) {
            PostMessageW(window, kPlayerStoppedMsg, 0,
                         (LPARAM)header->pMediaPlayer);
        }
    }
};
PlayerCallback g_callback;

// ---------------------------------------------------------------- settings

bool ParseHexColor(const std::wstring& str, COLORREF& outColor) {
    std::wstring s;
    for (wchar_t c : str) {
        if (!iswspace(c)) s += c;
    }
    if (s.empty() || _wcsicmp(s.c_str(), L"auto") == 0) {
        return false;
    }
    if (s[0] == L'#') {
        s.erase(0, 1);
    } else if (s.size() > 2 && s[0] == L'0' && (s[1] == L'x' || s[1] == L'X')) {
        s.erase(0, 2);
    }
    if (s.size() == 3) {
        std::wstring expanded;
        for (wchar_t c : s) {
            expanded += c;
            expanded += c;
        }
        s = expanded;
    }
    if (s.size() != 6) return false;

    wchar_t* endPtr = nullptr;
    unsigned long val = wcstoul(s.c_str(), &endPtr, 16);
    if (endPtr != s.c_str() + 6) return false;

    outColor = RGB((val >> 16) & 0xFF, (val >> 8) & 0xFF, val & 0xFF);
    return true;
}

void LoadSettings(bool initial) {
    g_maxW = std::clamp(Wh_GetIntSetting(L"width"), 80, 600);
    g_fontSize = std::clamp(Wh_GetIntSetting(L"fontSize"), 0, 48);
    g_autoplay = Wh_GetIntSetting(L"autoplay") != 0;
    g_mediaKeys = Wh_GetIntSetting(L"mediaKeys") != 0;

    WindhawkUtils::StringSetting colorStr =
        WindhawkUtils::StringSetting::make(L"textColor");
    COLORREF parsed = 0;
    g_useColor = ParseHexColor(colorStr.get(), parsed);
    if (g_useColor) g_color = parsed;

    if (initial) {
        g_vol = std::clamp(Wh_GetIntSetting(L"volume"), 0, 100);
    }

    std::wstring oldUrl;
    if (g_cur >= 0 && g_cur < (int)g_st.size()) oldUrl = g_st[g_cur].url;

    g_st.clear();
    for (int i = 0; i < kMaxStations; i++) {
        WindhawkUtils::StringSetting nameStr =
            WindhawkUtils::StringSetting::make(L"stations[%d].name", i);
        WindhawkUtils::StringSetting urlStr =
            WindhawkUtils::StringSetting::make(L"stations[%d].url", i);

        bool hasName = *nameStr.get() != L'\0';
        bool hasUrl = *urlStr.get() != L'\0';

        if (!hasName && !hasUrl) break;
        if (hasUrl) {
            // Without a name, the URL is shown instead.
            g_st.push_back({ hasName ? nameStr.get() : urlStr.get(),
                             urlStr.get() });
        }
    }

    if (initial) {
        g_cur = Wh_GetIntValue(L"LastStation", 0);
    } else {
        for (int i = 0; i < (int)g_st.size(); i++) {
            if (g_st[i].url == oldUrl) {
                g_cur = i;
                break;
            }
        }
    }
    if (g_cur < 0 || g_cur >= (int)g_st.size()) g_cur = 0;
    if (!initial) Wh_SetIntValue(L"LastStation", g_cur);
}

// ------------------------------------------------------------------- audio

// Media-key hotkeys are system-wide, so they are only registered while the
// radio plays and the user opted in. Other players keep their keys otherwise.
void UpdateHotkeys() {
    bool want = g_mediaKeys && g_playing && g_hwnd;
    if (want == g_hotkeysRegistered) return;

    const UINT keys[] = { VK_MEDIA_PLAY_PAUSE, VK_MEDIA_NEXT_TRACK,
                          VK_MEDIA_PREV_TRACK };
    for (int i = 0; i < 3; i++) {
        if (want) {
            if (!RegisterHotKey(g_hwnd, i + 1, MOD_NOREPEAT, keys[i])) {
                Wh_Log(L"RegisterHotKey(0x%02X) failed: %lu", keys[i],
                       GetLastError());
            }
        } else {
            UnregisterHotKey(g_hwnd, i + 1);
        }
    }
    g_hotkeysRegistered = want;
}

void StopAudio() {
    if (g_player) {
        g_player->Shutdown();
        g_player->Release();
        g_player = nullptr;
    }
    g_playing = false;
    UpdateHotkeys();
}

void StartAudio() {
    StopAudio();
    if (g_st.empty() || !g_createPlayer) return;

    HRESULT hr = g_createPlayer(g_st[g_cur].url.c_str(), TRUE, 0, &g_callback,
                                nullptr, &g_player);
    if (FAILED(hr) || !g_player) {
        Wh_Log(L"MFPCreateMediaPlayer failed: 0x%08X", (unsigned)hr);
        g_player = nullptr;
        return;
    }
    g_player->SetVolume(g_vol / 100.0f);
    g_playing = true;
    UpdateHotkeys();
}

void TogglePlay() {
    if (g_playing) {
        StopAudio();
    } else {
        StartAudio();
    }
}

void SelectStation(int index) {
    if (index < 0 || index >= (int)g_st.size()) return;
    g_cur = index;
    Wh_SetIntValue(L"LastStation", g_cur);
    StartAudio();
}

void Step(int dir) {
    if (g_st.empty()) return;
    int n = (int)g_st.size();
    g_cur = ((g_cur + dir) % n + n) % n;
    Wh_SetIntValue(L"LastStation", g_cur);
    if (g_playing) StartAudio();
}

void SetVolume(int v) {
    g_vol = std::clamp(v, 0, 100);
    if (g_player) g_player->SetVolume(g_vol / 100.0f);
}

// ------------------------------------------------------------- state -> UI

void Push() {
    HWND receiver = FindWindowExW(HWND_MESSAGE, nullptr, kReceiverClass, nullptr);
    g_lastReceiver = receiver;
    if (!receiver) return;

    auto p = std::make_unique<Payload>();
    p->playing = g_playing ? 1 : 0;
    p->volume = g_vol;
    p->current = g_cur;
    p->fontSize = g_fontSize;
    p->maxWidth = g_maxW;
    p->useColor = g_useColor ? 1 : 0;
    p->color = (UINT32)g_color;
    p->count = (UINT32)std::min<size_t>(g_st.size(), kMaxStations);
    for (UINT32 i = 0; i < p->count; i++) {
        wcsncpy_s(p->names[i], kNameLen, g_st[i].name.c_str(), _TRUNCATE);
    }

    COPYDATASTRUCT cds{
        kCopyDataId,
        (DWORD)(offsetof(Payload, names) + p->count * sizeof(p->names[0])),
        p.get()
    };
    SendMessageTimeoutW(receiver, WM_COPYDATA, (WPARAM)g_hwnd, (LPARAM)&cds,
                        SMTO_ABORTIFHUNG, 1000, nullptr);
}

// ------------------------------------------------------------------ window

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case kCmdPlayPause:
            TogglePlay();
            Push();
            return 0;
        case kCmdSelect:
            SelectStation((int)wp);
            Push();
            return 0;
        case kCmdVolume:
            SetVolume((int)wp);
            Push();
            return 0;
        case kResend:
            Push();
            return 0;
        case kPlayerStoppedMsg:
            // Ignore events of a player that has already been replaced.
            if (g_player && (IMFPMediaPlayer*)lp == g_player) {
                Wh_Log(L"Playback stopped (stream error or end of stream)");
                StopAudio();
                Push();
            }
            return 0;
        case kReloadMsg: {
            bool wasPlaying = g_playing;
            std::wstring oldUrl = g_st.empty() ? L"" : g_st[g_cur].url;
            LoadSettings(false);
            UpdateHotkeys();
            if (wasPlaying && (g_st.empty() || g_st[g_cur].url != oldUrl)) {
                StartAudio();
            }
            Push();
            return 0;
        }
        case WM_HOTKEY:
            if (wp == 1) TogglePlay();
            else if (wp == 2) Step(1);
            else if (wp == 3) Step(-1);
            Push();
            return 0;
        case WM_TIMER:
            if (wp == kTimerReceiver) {
                HWND receiver = FindWindowExW(HWND_MESSAGE, nullptr,
                                              kReceiverClass, nullptr);
                if (receiver != g_lastReceiver) Push();
            }
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

}  // namespace

int Run(HINSTANCE inst) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    LoadSettings(true);

    WNDCLASSEXW wc{ sizeof(wc) };
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.lpszClassName = kToolWindowClass;
    RegisterClassExW(&wc);

    g_hwnd = CreateWindowExW(WS_EX_TOOLWINDOW, wc.lpszClassName,
                             L"Radio Taskbar", WS_POPUP, 0, 0, 0, 0, nullptr,
                             nullptr, inst, nullptr);
    if (!g_hwnd) {
        Wh_Log(L"CreateWindowEx failed: %lu", GetLastError());
        CoUninitialize();
        return 1;
    }

    // Explorer posts these messages, also when Windhawk runs elevated.
    for (UINT m : { kCmdPlayPause, kCmdSelect, kCmdVolume, kResend }) {
        ChangeWindowMessageFilterEx(g_hwnd, m, MSGFLT_ALLOW, nullptr);
    }

    g_mfplay = LoadLibraryExW(L"mfplay.dll", nullptr,
                              LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (g_mfplay) {
        g_createPlayer = (MFPCreateMediaPlayerFn)(void*)GetProcAddress(
            g_mfplay, "MFPCreateMediaPlayer");
    }
    if (!g_createPlayer) {
        Wh_Log(L"mfplay.dll is not available, playback is disabled");
    }

    ModHost::window = g_hwnd;
    if (ModHost::stopRequested) PostMessageW(g_hwnd, WM_CLOSE, 0, 0);

    SetTimer(g_hwnd, kTimerReceiver, 1000, nullptr);

    if (g_autoplay) StartAudio();
    Push();

    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }

    StopAudio();
    g_createPlayer = nullptr;
    if (g_mfplay) {
        FreeLibrary(g_mfplay);
        g_mfplay = nullptr;
    }
    g_hwnd = nullptr;
    UnregisterClassW(kToolWindowClass, inst);
    CoUninitialize();
    return 0;
}

void ReloadSettings() {
    if (HWND window = ModHost::window.load()) {
        PostMessageW(window, kReloadMsg, 0, 0);
    }
}

}  // namespace radio_tool

namespace ModHost {
DWORD WINAPI Run(LPVOID) {
    MSG msg;
    PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE);
    int result = radio_tool::Run(module);
    window = nullptr;
    Wh_Log(L"Radio UI thread exited, result=%d", result);
    return 0;
}
}  // namespace ModHost

BOOL WhTool_ModInit() {
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&ModHost::Run),
                            &ModHost::module)) {
        return FALSE;
    }
    ModHost::stopRequested = false;
    ModHost::uiThread =
        CreateThread(nullptr, 0, ModHost::Run, nullptr, 0, nullptr);
    if (!ModHost::uiThread) return FALSE;
    Wh_Log(L"Radio Taskbar audio process started, PID=%lu",
           GetCurrentProcessId());
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    radio_tool::ReloadSettings();
}

void WhTool_ModUninit() {
    if (ModHost::uiThread) {
        ModHost::stopRequested = true;
        if (HWND window = ModHost::window.load()) {
            PostMessageW(window, WM_CLOSE, 0, 0);
        }
        WaitForSingleObject(ModHost::uiThread, 10000);
        CloseHandle(ModHost::uiThread);
        ModHost::uiThread = nullptr;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Explorer: the taskbar widget (XAML).
//
// The widget is added at the start of the notification area
// (SystemTrayFrameGrid). The XAML is only accessed on the taskbar's thread.
//
// Credits:
// - The taskbar XAML root lookup is based on "Multirow taskbar for Windows 11"
//   by m417z (GPL-3.0).
// - The Explorer widget code (IPC receiver, attach/detach, taskbar watcher) is
//   based on "Taskbar Wireless Battery Widget" by m417z (GPL-3.0-or-later).
////////////////////////////////////////////////////////////////////////////////
namespace radio_xaml {
namespace {

using namespace winrt::Windows::UI::Xaml;
using namespace winrt::Windows::UI::Xaml::Controls;
using winrt::Windows::Foundation::Point;
using winrt::Windows::Foundation::Rect;
using winrt::Windows::UI::Color;
using winrt::Windows::UI::Xaml::Media::SolidColorBrush;
using winrt::Windows::UI::Xaml::Media::VisualTreeHelper;

void* CTaskBand_ITaskListWndSite_vftable;
using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;
void* TaskbarHost_FrameHeight_Original;
using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;
size_t g_taskbarElementOffset;

HMODULE g_module, g_taskbarDll;
UINT g_taskbarMsg;
enum TaskbarCommand : WPARAM { kAttach, kDetach };
std::atomic<HWND> g_taskbar;
std::atomic<bool> g_unloading;
HANDLE g_stopEvent, g_lostEvent, g_watcher;

// ---- widget objects (taskbar thread only) ----------------------------------

[[clang::no_destroy]] Panel g_tray{ nullptr };
[[clang::no_destroy]] ColumnDefinition g_column{ nullptr };
[[clang::no_destroy]] StackPanel g_root{ nullptr };
[[clang::no_destroy]] Button g_playBtn{ nullptr };
[[clang::no_destroy]] Button g_nameBtn{ nullptr };
[[clang::no_destroy]] FontIcon g_playIcon{ nullptr };
[[clang::no_destroy]] TextBlock g_nameText{ nullptr };

winrt::event_token g_playToken, g_nameToken, g_wheelToken, g_rightTappedToken,
    g_unloadedToken, g_themeToken;

struct PanelView {
    Flyout flyout{ nullptr };
    Button playBtn{ nullptr };
    FontIcon playIcon{ nullptr };
    TextBlock empty{ nullptr };
    ListView list{ nullptr };
    FontIcon volIcon{ nullptr };
    Slider slider{ nullptr };
    TextBlock volText{ nullptr };
    winrt::event_token playToken, itemToken, sliderToken;
    bool light = false;  // theme the acrylic was built for
};
[[clang::no_destroy]] std::optional<PanelView> g_panel;
std::wstring g_panelSig;
bool g_syncing;  // true during programmatic changes of the flyout's controls

HWND g_receiver;
HWND g_tool;
std::unique_ptr<RadioIpc::Payload> g_payload;
ULONGLONG g_overlayUntil;
int g_wheelAccumulator;
UINT g_retryMs = 1000;
UINT_PTR RetryTimerId() { return (UINT_PTR)&g_retryMs; }
constexpr UINT_PTR kToolCheckTimer = 1;
constexpr UINT_PTR kOverlayTimer = 2;
constexpr UINT kToolCheckMs = 30000;

const wchar_t* const kIconFont = L"Segoe Fluent Icons, Segoe MDL2 Assets";
const wchar_t* const kGlyphPlay = L"\uE768";
const wchar_t* const kGlyphPause = L"\uE769";
const wchar_t* const kGlyphVolume = L"\uE767";
const wchar_t* const kGlyphMute = L"\uE74F";
const wchar_t* const kGlyphCheck = L"\uE73E";

// ---- taskbar XAML root lookup ----------------------------------------------

bool FindTaskbarElementOffset(size_t* offset) {
#if defined(_M_X64)
    // sub rsp,28 ; add rcx,<offset>
    const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
        b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        *offset = b[7];
        return true;
    }
#elif defined(_M_ARM64)
    const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
        p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
        *offset = (p[3] >> 12) & 0xFF;
        return true;
    }
#endif
    return false;
}

XamlRoot GetTaskbarXamlRoot(HWND taskbar) {
    HWND taskSw = (HWND)GetPropW(taskbar, L"TaskbandHWND");
    void* taskBand = taskSw ? (void*)GetWindowLongPtrW(taskSw, 0) : nullptr;
    if (!taskBand) return nullptr;

    void* site = taskBand;
    for (int i = 0; *(void**)site != CTaskBand_ITaskListWndSite_vftable; i++) {
        if (i == 20) return nullptr;
        site = (void**)site + 1;
    }

    void* host[2]{};  // std::shared_ptr<TaskbarHost>
    CTaskBand_GetTaskbarHost_Original(site, host);
    if (!host[1]) return nullptr;

    struct Release {
        void* control;
        ~Release() { std__Ref_count_base__Decref_Original(control); }
    } release{ host[1] };

    auto* unknown = host[0] ? *(::IUnknown**)((BYTE*)host[0] +
                                              g_taskbarElementOffset)
                            : nullptr;
    FrameworkElement element{ nullptr };
    if (unknown) {
        unknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                winrt::put_abi(element));
    }
    return element ? element.XamlRoot() : nullptr;
}

FrameworkElement FindChildByName(DependencyObject parent, const wchar_t* name,
                int depth = 24) {
    int count = VisualTreeHelper::GetChildrenCount(parent);
    for (int i = 0; i < count; i++) {
        auto child = VisualTreeHelper::GetChild(parent, i);
        auto element = child.try_as<FrameworkElement>();
        if (element && element.Name() == name) return element;
        if (depth > 1) {
            if (auto found = FindChildByName(child, name, depth - 1)) {
                return found;
            }
        }
    }
    return nullptr;
}

// ---- helpers ---------------------------------------------------------------

SolidColorBrush MakeBrush(BYTE a, BYTE r, BYTE g, BYTE b) {
    return SolidColorBrush(Color{ a, r, g, b });
}

void ApplyButtonBrushes(const Button& button, bool light) {
    auto resources = button.Resources();
    auto put = [&](const wchar_t* key, BYTE alpha) {
        resources.Insert(winrt::box_value(winrt::hstring(key)),
                         light ? MakeBrush(alpha, 0, 0, 0)
                               : MakeBrush(alpha, 255, 255, 255));
    };
    put(L"ButtonBackground", 0);
    put(L"ButtonBackgroundPointerOver", light ? 20 : 26);
    put(L"ButtonBackgroundPressed", light ? 12 : 18);
    put(L"ButtonBorderBrush", 0);
    put(L"ButtonBorderBrushPointerOver", 0);
    put(L"ButtonBorderBrushPressed", 0);
    button.Background(MakeBrush(0, 0, 0, 0));
}

void PostCmd(UINT msg, WPARAM wp = 0) {
    HWND tool = g_tool ? g_tool
                       : FindWindowW(RadioIpc::kToolWindowClass, nullptr);
    if (!tool || !IsWindow(tool)) return;
    PostMessageW(tool, msg, wp, 0);
}

std::wstring CurrentLabel(const RadioIpc::Payload* p) {
    if (GetTickCount64() < g_overlayUntil) {
        return L"Volume: " + std::to_wstring(p->volume) + L"%";
    }
    if (p->count && p->current >= 0 && p->current < (INT32)p->count) {
        return p->names[p->current];
    }
    return L"No stations";
}

TextBlock MakeText(const std::wstring& text, double size, bool bold) {
    TextBlock t;
    t.Text(text);
    t.FontSize(size);
    t.VerticalAlignment(VerticalAlignment::Center);
    if (bold) t.FontWeight(winrt::Windows::UI::Text::FontWeights::SemiBold());
    return t;
}

// ---- flyout ----------------------------------------------------------------

// Opens away from the screen edge that the taskbar is docked to.
Primitives::FlyoutPlacementMode PanelPlacement() {
    using Primitives::FlyoutPlacementMode;
    HWND taskbar = g_taskbar;
    RECT rc;
    MONITORINFO mi{ sizeof(mi) };
    if (!taskbar || !GetWindowRect(taskbar, &rc) ||
        !GetMonitorInfoW(MonitorFromWindow(taskbar, MONITOR_DEFAULTTONEAREST),
                         &mi)) {
        return FlyoutPlacementMode::Top;
    }
    const RECT& m = mi.rcMonitor;
    if (rc.right - rc.left < rc.bottom - rc.top) {
        return rc.left - m.left < m.right - rc.right
                   ? FlyoutPlacementMode::Right
                   : FlyoutPlacementMode::Left;
    }
    return rc.top - m.top < m.bottom - rc.bottom ? FlyoutPlacementMode::Bottom
                                                 : FlyoutPlacementMode::Top;
}

constexpr float kPanelGap = 12;

Primitives::FlyoutShowOptions PanelShowOptions() {
    using Primitives::FlyoutPlacementMode;
    FlyoutPlacementMode placement = PanelPlacement();
    Rect r = g_root.TransformToVisual(nullptr).TransformBounds(
        { 0, 0, (float)g_root.ActualWidth(), (float)g_root.ActualHeight() });
    auto root = g_root.XamlRoot().Size();
    Point position;  // relative to the widget
    switch (placement) {
        case FlyoutPlacementMode::Top:
            position = { r.Width / 2, -r.Y - kPanelGap };
            break;
        case FlyoutPlacementMode::Bottom:
            position = { r.Width / 2, root.Height - r.Y + kPanelGap };
            break;
        case FlyoutPlacementMode::Left:
            position = { -r.X - kPanelGap, r.Height / 2 };
            break;
        default:
            position = { root.Width - r.X + kPanelGap, r.Height / 2 };
            break;
    }
    Primitives::FlyoutShowOptions options;
    options.Placement(placement);
    options.Position(position);
    return options;
}

Media::AcrylicBrush MakeAcrylic(bool light) {
    Media::AcrylicBrush brush;
    brush.BackgroundSource(Media::AcrylicBackgroundSource::HostBackdrop);
    brush.TintColor(light ? Color{ 255, 243, 243, 243 }
                          : Color{ 255, 32, 32, 32 });
    brush.TintOpacity(light ? 0.85 : 0.6);
    brush.FallbackColor(light ? Color{ 255, 243, 243, 243 }
                              : Color{ 255, 44, 44, 44 });
    return brush;
}

PanelView CreatePanel(bool light) {
    PanelView v;
    v.light = light;

    Grid header;
    header.ColumnDefinitions().Append(ColumnDefinition());
    ColumnDefinition autoColumn;
    autoColumn.Width({ 1, GridUnitType::Auto });
    header.ColumnDefinitions().Append(autoColumn);

    auto title = MakeText(L"Radio Stations", 14, true);
    title.Margin({ 4, 0, 0, 0 });
    Grid::SetColumn(title, 0);

    v.playIcon = FontIcon();
    v.playIcon.FontFamily(Media::FontFamily(kIconFont));
    v.playIcon.FontSize(15);
    v.playIcon.Glyph(kGlyphPlay);
    v.playBtn = Button();
    v.playBtn.Content(v.playIcon);
    v.playBtn.Padding({ 10, 6, 10, 6 });
    v.playBtn.MinWidth(0);
    v.playBtn.MinHeight(0);
    v.playBtn.BorderThickness({ 0, 0, 0, 0 });
    v.playBtn.CornerRadius({ 6, 6, 6, 6 });
    v.playBtn.Margin({ 0, 0, 4, 0 });
    Grid::SetColumn(v.playBtn, 1);
    v.playToken = v.playBtn.Click([](auto&&, auto&&) {
        PostCmd(RadioIpc::kCmdPlayPause);
    });
    UIElement headerChildren[] = { title, v.playBtn };
    header.Children().ReplaceAll(headerChildren);

    v.empty = MakeText(L"No stations configured", 13, false);
    v.empty.Opacity(0.7);
    v.empty.Margin({ 4, 8, 4, 8 });
    v.empty.Visibility(Visibility::Collapsed);

    v.list = ListView();
    v.list.SelectionMode(ListViewSelectionMode::Single);
    v.list.IsItemClickEnabled(true);
    v.list.MaxHeight(240);
    v.list.Margin({ 0, 8, -12, 0 });
    v.list.Padding({ 0, 0, 12, 0 });
    v.itemToken = v.list.ItemClick([](auto&&, auto&& args) {
        if (g_syncing || !g_panel) return;
        uint32_t index = 0;
        if (g_panel->list.Items().IndexOf(args.ClickedItem(), index)) {
            PostCmd(RadioIpc::kCmdSelect, index);
        }
    });

    // Body (title + list): semi-transparent overlay on top of the acrylic.
    StackPanel bodyContent;
    UIElement bodyChildren[] = { header, v.empty, v.list };
    bodyContent.Children().ReplaceAll(bodyChildren);

    Border body;
    body.Background(light ? MakeBrush(140, 255, 255, 255)
                          : MakeBrush(13, 255, 255, 255));
    // Bottom edge only: #19000000 = ARGB (25, 0, 0, 0).
    body.BorderBrush(MakeBrush(0x19, 0, 0, 0));
    body.BorderThickness({ 0, 0, 0, 1 });
    body.Padding({ 12, 12, 12, 12 });
    body.Child(bodyContent);

    // Footer (volume): directly on the acrylic, no overlay.
    Grid volume;
    volume.Margin({ 8, 8, 8, 8 });
    ColumnDefinition c0, c2;
    c0.Width({ 1, GridUnitType::Auto });
    c2.Width({ 1, GridUnitType::Auto });
    volume.ColumnDefinitions().Append(c0);
    volume.ColumnDefinitions().Append(ColumnDefinition());
    volume.ColumnDefinitions().Append(c2);

    v.volIcon = FontIcon();
    v.volIcon.FontFamily(Media::FontFamily(kIconFont));
    v.volIcon.FontSize(15);
    v.volIcon.Glyph(kGlyphVolume);
    v.volIcon.VerticalAlignment(VerticalAlignment::Center);
    v.volIcon.Margin({ 6, 0, 10, 0 });
    Grid::SetColumn(v.volIcon, 0);

    v.slider = Slider();
    v.slider.Minimum(0);
    v.slider.Maximum(100);
    v.slider.StepFrequency(1);
    v.slider.IsThumbToolTipEnabled(false);
    v.slider.VerticalAlignment(VerticalAlignment::Center);
    Grid::SetColumn(v.slider, 1);
    v.sliderToken = v.slider.ValueChanged([](auto&&, auto&& args) {
        if (g_syncing || !g_panel) return;
        int value = (int)(args.NewValue() + 0.5);
        if (g_payload) g_payload->volume = value;
        g_panel->volText.Text(std::to_wstring(value) + L"%");
        g_panel->volIcon.Glyph(value == 0 ? kGlyphMute : kGlyphVolume);
        PostCmd(RadioIpc::kCmdVolume, value);
    });

    v.volText = MakeText(L"0%", 13, false);
    v.volText.Opacity(0.7);
    v.volText.MinWidth(40);
    v.volText.TextAlignment(TextAlignment::Right);
    v.volText.Margin({ 10, 0, 6, 0 });
    Grid::SetColumn(v.volText, 2);

    UIElement volumeChildren[] = { v.volIcon, v.slider, v.volText };
    volume.Children().ReplaceAll(volumeChildren);

    StackPanel root;
    root.Width(240);
    UIElement children[] = { body, volume };
    root.Children().ReplaceAll(children);

    winrt::Windows::UI::Xaml::Interop::TypeName presenterType{
        L"Windows.UI.Xaml.Controls.FlyoutPresenter",
        winrt::Windows::UI::Xaml::Interop::TypeKind::Metadata
    };
    Style presenterStyle(presenterType);
    presenterStyle.Setters().Append(
        Setter(Control::PaddingProperty(),
               winrt::box_value(Thickness{ 0, 0, 0, 0 })));
    presenterStyle.Setters().Append(
        Setter(FrameworkElement::MinWidthProperty(), winrt::box_value(240.0)));
    presenterStyle.Setters().Append(
        Setter(Control::CornerRadiusProperty(),
               winrt::box_value(CornerRadius{ 8, 8, 8, 8 })));
    presenterStyle.Setters().Append(
        Setter(Control::BackgroundProperty(),
               winrt::box_value(MakeAcrylic(light))));
    presenterStyle.Setters().Append(
        Setter(Control::BorderBrushProperty(),
               winrt::box_value(MakeBrush(60, 128, 128, 128))));
    presenterStyle.Setters().Append(
        Setter(Control::BorderThicknessProperty(),
               winrt::box_value(Thickness{ 1, 1, 1, 1 })));

    v.flyout = Flyout();
    v.flyout.Content(root);
    v.flyout.FlyoutPresenterStyle(presenterStyle);
    // The taskbar's XAML is only as large as the taskbar itself.
    v.flyout.ShouldConstrainToRootBounds(false);
    return v;
}

void UpdatePanel() {
    if (!g_panel) return;
    using namespace RadioIpc;
    PanelView& v = *g_panel;
    const Payload* p = g_payload.get();
    if (!p) return;

    v.playIcon.Glyph(p->playing ? kGlyphPause : kGlyphPlay);

    std::wstring signature = std::to_wstring(p->current) +
                             (p->playing ? L"p" : L"s");
    for (UINT32 i = 0; i < p->count; i++) {
        signature += L"|";
        signature += p->names[i];
    }

    g_syncing = true;
    if (signature != g_panelSig) {
        g_panelSig = signature;
        v.list.Items().Clear();
        v.empty.Visibility(p->count ? Visibility::Collapsed
                                    : Visibility::Visible);
        v.list.Visibility(p->count ? Visibility::Visible
                                   : Visibility::Collapsed);
        for (UINT32 i = 0; i < p->count; i++) {
            bool current = (INT32)i == p->current;
            Grid row;
            row.ColumnDefinitions().Append(ColumnDefinition());
            ColumnDefinition iconColumn;
            iconColumn.Width({ 1, GridUnitType::Auto });
            row.ColumnDefinitions().Append(iconColumn);

            auto text = MakeText(p->names[i], 14, current);
            text.TextTrimming(TextTrimming::CharacterEllipsis);
            Grid::SetColumn(text, 0);

            // Monochrome icon: it inherits the theme's text color.
            FontIcon mark;
            mark.FontFamily(Media::FontFamily(kIconFont));
            mark.FontSize(15);
            mark.VerticalAlignment(VerticalAlignment::Center);
            mark.Margin({ 0, 0, 12, 0 });  // room for the scrollbar
            mark.Glyph(current ? (p->playing ? kGlyphVolume : kGlyphCheck)
                               : L"");
            Grid::SetColumn(mark, 1);

            UIElement cells[] = { text, mark };
            row.Children().ReplaceAll(cells);
            v.list.Items().Append(row);
        }
        if (p->current >= 0 && p->current < (INT32)p->count) {
            v.list.SelectedIndex(p->current);
            v.list.ScrollIntoView(v.list.Items().GetAt(p->current));
        }
    }

    int sliderValue = (int)(v.slider.Value() + 0.5);
    if (sliderValue != p->volume) v.slider.Value(p->volume);
    g_syncing = false;

    v.volText.Text(std::to_wstring(p->volume) + L"%");
    v.volIcon.Glyph(p->volume == 0 ? kGlyphMute : kGlyphVolume);
}

void TogglePanel() {
    try {
        if (g_panel && g_panel->flyout.IsOpen()) {
            g_panel->flyout.Hide();
            return;
        }
        bool light = g_root.ActualTheme() == ElementTheme::Light;
        // The acrylic is built for one theme: rebuild when the theme changed.
        if (g_panel && g_panel->light != light) {
            g_panel->playBtn.Click(g_panel->playToken);
            g_panel->list.ItemClick(g_panel->itemToken);
            g_panel->slider.ValueChanged(g_panel->sliderToken);
            g_panel.reset();
        }
        if (!g_panel) g_panel = CreatePanel(light);
        g_panelSig.clear();
        UpdatePanel();
        g_panel->flyout.ShowAt(g_root, PanelShowOptions());
    } catch (...) {
        Wh_Log(L"Showing the radio flyout failed: %08X",
               (unsigned)winrt::to_hresult());
    }
}

// ---- widget ----------------------------------------------------------------

void Render() {
    if (!g_root) return;
    try {
        using namespace RadioIpc;
        const Payload* p = g_payload.get();
        if (!p) {
            if (g_panel) g_panel->flyout.Hide();
            g_root.Visibility(Visibility::Collapsed);
            return;
        }

        bool light = g_root.ActualTheme() == ElementTheme::Light;
        ApplyButtonBrushes(g_playBtn, light);
        ApplyButtonBrushes(g_nameBtn, light);

        g_playIcon.Glyph(p->playing ? kGlyphPause : kGlyphPlay);

        if (p->useColor) {
            auto brush = MakeBrush(255, GetRValue(p->color),
                                   GetGValue(p->color), GetBValue(p->color));
            g_nameText.Foreground(brush);
            g_playIcon.Foreground(brush);
        } else {
            g_nameText.ClearValue(TextBlock::ForegroundProperty());
            g_playIcon.ClearValue(IconElement::ForegroundProperty());
        }

        std::wstring label = CurrentLabel(p);
        g_nameText.Text(label);
        g_nameText.FontSize(p->fontSize > 0 ? p->fontSize : 14);
        g_nameText.MaxWidth(std::max(40, p->maxWidth - 44));

        std::wstring tip = label + (p->playing ? L" (playing)" : L" (paused)");
        ToolTipService::SetToolTip(g_nameBtn,
                                   winrt::box_value(winrt::hstring(tip)));
        Automation::AutomationProperties::SetName(g_nameBtn, tip);
        Automation::AutomationProperties::SetName(
            g_playBtn, p->playing ? L"Pause" : L"Play");

        g_root.Visibility(Visibility::Visible);
        if (g_panel && g_panel->flyout.IsOpen()) UpdatePanel();
    } catch (...) {
        Wh_Log(L"Updating the radio widget failed: %08X",
               (unsigned)winrt::to_hresult());
    }
}

void CreateWidget() {
    Media::FontFamily icons(kIconFont);

    g_root = StackPanel();
    g_root.Name(L"RadioTaskbarWidget");
    g_root.Orientation(Orientation::Horizontal);
    g_root.HorizontalAlignment(HorizontalAlignment::Left);
    g_root.VerticalAlignment(VerticalAlignment::Stretch);
    g_root.Margin({ 0, 4, 0, 4 });

    auto setup = [](const Button& b, Thickness padding) {
        b.MinWidth(0);
        b.MinHeight(0);
        b.Padding(padding);
        b.BorderThickness({ 0, 0, 0, 0 });
        b.CornerRadius({ 4, 4, 4, 4 });
        b.VerticalAlignment(VerticalAlignment::Stretch);
        b.VerticalContentAlignment(VerticalAlignment::Center);
    };

    g_playIcon = FontIcon();
    g_playIcon.FontFamily(icons);
    g_playIcon.FontSize(16);
    g_playIcon.Glyph(kGlyphPlay);
    g_playBtn = Button();
    g_playBtn.Name(L"PlayButton");
    setup(g_playBtn, Thickness{ 10, 0, 6, 0 });
    g_playBtn.Content(g_playIcon);

    g_nameText = TextBlock();
    g_nameText.Name(L"StationText");
    g_nameText.VerticalAlignment(VerticalAlignment::Center);
    g_nameText.TextTrimming(TextTrimming::CharacterEllipsis);
    g_nameText.TextWrapping(TextWrapping::NoWrap);
    g_nameBtn = Button();
    g_nameBtn.Name(L"StationButton");
    setup(g_nameBtn, Thickness{ 6, 0, 10, 0 });
    g_nameBtn.Content(g_nameText);

    UIElement children[] = { g_playBtn, g_nameBtn };
    g_root.Children().ReplaceAll(children);

    g_playToken = g_playBtn.Click([](auto&&, auto&&) {
        PostCmd(RadioIpc::kCmdPlayPause);
    });
    g_nameToken = g_nameBtn.Click([](auto&&, auto&&) { TogglePanel(); });
    g_rightTappedToken = g_root.RightTapped([](auto&&, auto&& args) {
        args.Handled(true);  // replaces the taskbar's context menu
        TogglePanel();
    });
    g_wheelToken = g_root.PointerWheelChanged([](auto&&, auto&& args) {
        if (!g_payload) return;
        args.Handled(true);
        // 5% per notch; precision touchpads send smaller deltas that add up.
        g_wheelAccumulator +=
            args.GetCurrentPoint(g_root).Properties().MouseWheelDelta();
        int steps = g_wheelAccumulator / WHEEL_DELTA;
        if (steps == 0) return;
        g_wheelAccumulator -= steps * WHEEL_DELTA;

        int volume = std::clamp(g_payload->volume + steps * 5, 0, 100);
        g_payload->volume = volume;
        g_overlayUntil = GetTickCount64() + 1400;
        if (g_receiver) SetTimer(g_receiver, kOverlayTimer, 1400, nullptr);
        PostCmd(RadioIpc::kCmdVolume, volume);
        Render();
    });
    // Explorer can recreate the taskbar's XAML: attach again when that happens.
    g_unloadedToken = g_root.Unloaded([](auto&&, auto&&) {
        HWND taskbar = g_taskbar.load();
        if (taskbar && !g_unloading) {
            PostMessageW(taskbar, g_taskbarMsg, kAttach, 0);
        }
    });
    g_themeToken = g_root.ActualThemeChanged([](auto&&, auto&&) {
        if (g_panel) g_panel->flyout.Hide();
        Render();
    });
}

bool StorePayload(const COPYDATASTRUCT* cds) {
    using RadioIpc::Payload;
    constexpr size_t header = offsetof(Payload, names);
    constexpr size_t rowSize = sizeof(Payload::names[0]);
    if (cds->dwData != RadioIpc::kCopyDataId || cds->cbData < header ||
        cds->cbData > sizeof(Payload)) {
        return false;
    }
    auto p = std::make_unique<Payload>();
    memcpy(p.get(), cds->lpData, cds->cbData);
    if (p->count > (UINT32)RadioIpc::kMaxStations ||
        header + p->count * rowSize > cds->cbData) {
        return false;
    }
    for (UINT32 i = 0; i < p->count; i++) {
        p->names[i][RadioIpc::kNameLen - 1] = 0;
    }
    g_payload = std::move(p);
    return true;
}

LRESULT CALLBACK ReceiverProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_COPYDATA:
            if (!StorePayload((const COPYDATASTRUCT*)lp)) return FALSE;
            g_tool = (HWND)wp;
            SetTimer(hwnd, kToolCheckTimer, kToolCheckMs, nullptr);
            Render();
            return TRUE;
        case WM_TIMER:
            if (wp == kOverlayTimer) {
                KillTimer(hwnd, kOverlayTimer);
                g_overlayUntil = 0;
                Render();
            } else if (wp == kToolCheckTimer) {
                if (!IsWindow(g_tool)) {
                    KillTimer(hwnd, kToolCheckTimer);
                    g_tool = nullptr;
                    g_payload.reset();
                    Render();
                }
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

void Detach() {
    if (g_receiver) {
        DestroyWindow(g_receiver);
        g_receiver = nullptr;
    }
    if (g_root) {
        try {
            if (g_panel) {
                g_panel->playBtn.Click(g_panel->playToken);
                g_panel->list.ItemClick(g_panel->itemToken);
                g_panel->slider.ValueChanged(g_panel->sliderToken);
                g_panel->flyout.Hide();
            }
            g_playBtn.Click(g_playToken);
            g_nameBtn.Click(g_nameToken);
            g_root.RightTapped(g_rightTappedToken);
            g_root.PointerWheelChanged(g_wheelToken);
            g_root.Unloaded(g_unloadedToken);
            g_root.ActualThemeChanged(g_themeToken);

            uint32_t index = 0;
            if (g_tray.Children().IndexOf(g_root, index)) {
                g_tray.Children().RemoveAt(index);
            }
            auto grid = g_tray.try_as<Grid>();
            if (grid && g_column &&
                grid.ColumnDefinitions().IndexOf(g_column, index)) {
                grid.ColumnDefinitions().RemoveAt(index);
                for (auto child : grid.Children()) {
                    auto element = child.try_as<FrameworkElement>();
                    if (element && Grid::GetColumn(element) > (int)index) {
                        Grid::SetColumn(element, Grid::GetColumn(element) - 1);
                    }
                }
            }
        } catch (...) {
            Wh_Log(L"Removing the radio widget failed: %08X",
                   (unsigned)winrt::to_hresult());
        }
    }
    g_panel.reset();
    g_panelSig.clear();
    g_wheelAccumulator = 0;
    g_nameText = nullptr;
    g_playIcon = nullptr;
    g_nameBtn = nullptr;
    g_playBtn = nullptr;
    g_root = nullptr;
    g_column = nullptr;
    g_tray = nullptr;
}

bool Attach(HWND taskbar) {
    auto root = GetTaskbarXamlRoot(taskbar);
    auto content = root ? root.Content().try_as<FrameworkElement>() : nullptr;
    auto tray = content ? FindChildByName(content, L"SystemTrayFrameGrid")
                              .try_as<Panel>()
                        : nullptr;

    uint32_t index = 0;
    if (g_root && tray && tray == g_tray &&
        tray.Children().IndexOf(g_root, index)) {
        return true;
    }

    Detach();
    if (!tray) return false;

    auto grid = tray.try_as<Grid>();
    if (grid) {
        if (!grid.ColumnDefinitions().Size()) return false;
        for (auto child : grid.Children()) {
            auto element = child.try_as<FrameworkElement>();
            if (element) {
                Grid::SetColumn(element, Grid::GetColumn(element) + 1);
            }
        }
        g_column = ColumnDefinition();
        g_column.Width({ 1, GridUnitType::Auto });
        grid.ColumnDefinitions().InsertAt(0, g_column);
    } else if (!tray.try_as<StackPanel>()) {
        return false;
    }

    g_tray = tray;
    CreateWidget();
    if (grid) {
        Grid::SetColumn(g_root, 0);
        tray.Children().Append(g_root);
    } else {
        tray.Children().InsertAt(0, g_root);
    }

    g_receiver = CreateWindowExW(0, RadioIpc::kReceiverClass, nullptr, 0, 0, 0,
                                 0, 0, HWND_MESSAGE, nullptr, g_module,
                                 nullptr);
    if (HWND tool = g_receiver ? FindWindowW(RadioIpc::kToolWindowClass, nullptr)
                               : nullptr) {
        PostMessageW(tool, RadioIpc::kResend, 0, 0);
    }
    Render();
    Wh_Log(L"Radio widget attached");
    return true;
}

void TryAttach(HWND taskbar) {
    bool attached = false;
    try {
        attached = Attach(taskbar);
    } catch (...) {
        Wh_Log(L"Attaching the radio widget failed: %08X",
               (unsigned)winrt::to_hresult());
        Detach();
    }
    if (attached) {
        g_retryMs = 1000;
        return;
    }
    // The taskbar's XAML is not ready yet: retry with a growing delay.
    SetTimer(taskbar, RetryTimerId(), g_retryMs, nullptr);
    g_retryMs = std::min(g_retryMs * 2, 30000u);
}

LRESULT CALLBACK TaskbarSubclassProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                     DWORD_PTR) {
    if (msg == g_taskbarMsg) {
        if (wp == kDetach) {
            KillTimer(hwnd, RetryTimerId());
            Detach();
        } else if (!g_unloading) {
            TryAttach(hwnd);
        }
        return 0;
    }
    if (msg == WM_TIMER && wp == RetryTimerId()) {
        KillTimer(hwnd, RetryTimerId());
        if (!g_unloading) TryAttach(hwnd);
        return 0;
    }
    if (msg == WM_NCDESTROY) {
        KillTimer(hwnd, RetryTimerId());
        Detach();
        g_taskbar = nullptr;
        SetEvent(g_lostEvent);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}

bool IsExplorerPath(const wchar_t* path) {
    const wchar_t* name = wcsrchr(path, L'\\');
    return !_wcsicmp(name ? name + 1 : path, L"explorer.exe");
}

bool IsExplorerProcess(DWORD pid) {
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return false;
    wchar_t path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    bool result =
        QueryFullProcessImageNameW(process, 0, path, &size) && IsExplorerPath(path);
    CloseHandle(process);
    return result;
}

// Finds a Shell_TrayWnd window of this process, or with `otherExplorer`, of
// another explorer.exe process. Other apps can create windows of this class.
HWND FindTaskbarWnd(bool otherExplorer) {
    struct Search {
        bool otherExplorer;
        HWND found;
    } search{ otherExplorer, nullptr };
    EnumWindows(
        [](HWND hwnd, LPARAM lp) WINAPI -> BOOL {
            auto& search = *reinterpret_cast<Search*>(lp);
            wchar_t cls[32];
            DWORD pid = 0;
            if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls)) ||
                _wcsicmp(cls, L"Shell_TrayWnd") ||
                !GetWindowThreadProcessId(hwnd, &pid)) {
                return TRUE;
            }
            bool current = pid == GetCurrentProcessId();
            if (search.otherExplorer ? current || !IsExplorerProcess(pid)
                                     : !current) {
                return TRUE;
            }
            search.found = hwnd;
            return FALSE;
        },
        (LPARAM)&search);
    return search.found;
}

// The mod can load before Explorer creates the taskbar window, and Explorer
// can recreate it later.
DWORD WINAPI WatchTaskbar(LPVOID) {
    for (;;) {
        if (!g_taskbar) {
            HWND taskbar = FindTaskbarWnd(false);
            if (!taskbar && FindTaskbarWnd(true)) return 0;
            if (taskbar && WindhawkUtils::SetWindowSubclassFromAnyThread(
                               taskbar, TaskbarSubclassProc, 0)) {
                g_taskbar = taskbar;
                PostMessageW(taskbar, g_taskbarMsg, kAttach, 0);
            }
        }
        HANDLE events[] = { g_stopEvent, g_lostEvent };
        DWORD wait = WaitForMultipleObjects(2, events, FALSE,
                                            g_taskbar ? INFINITE : 1000);
        if (wait == WAIT_OBJECT_0 || wait == WAIT_FAILED) return 0;
    }
}

}  // namespace

bool IsExplorer() {
    wchar_t path[MAX_PATH];
    DWORD n = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (!n || n == ARRAYSIZE(path)) return false;
    return IsExplorerPath(path);
}

BOOL Init() {
    // Other Explorer processes (e.g. folder windows) have no taskbar.
    if (!FindTaskbarWnd(false) && FindTaskbarWnd(true)) return FALSE;

    g_taskbarDll = LoadLibraryExW(L"taskbar.dll", nullptr,
                                  LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!g_taskbarDll) return FALSE;

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            { LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})" },
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            { LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )" },
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            { LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )" },
            &TaskbarHost_FrameHeight_Original,
        },
        {
            { LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))" },
            &std__Ref_count_base__Decref_Original,
        },
    };

    if (!WindhawkUtils::HookSymbols(g_taskbarDll, taskbarDllHooks,
                                    ARRAYSIZE(taskbarDllHooks)) ||
        !FindTaskbarElementOffset(&g_taskbarElementOffset)) {
        Wh_Log(L"Unsupported taskbar, the radio widget can't be shown");
        FreeLibrary(g_taskbarDll);
        g_taskbarDll = nullptr;
        return FALSE;
    }
    return TRUE;
}

void AfterInit() {
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                           GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&ReceiverProc), &g_module);
    g_taskbarMsg = RegisterWindowMessageW(L"RadioTaskbarXaml_" WH_MOD_ID);

    WNDCLASSW wc{};
    wc.lpfnWndProc = ReceiverProc;
    wc.hInstance = g_module;
    wc.lpszClassName = RadioIpc::kReceiverClass;
    RegisterClassW(&wc);

    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_lostEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_stopEvent && g_lostEvent) {
        g_watcher = CreateThread(nullptr, 0, WatchTaskbar, nullptr, 0, nullptr);
    }
}

void Uninit() {
    g_unloading = true;
    if (g_watcher) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_watcher, INFINITE);
        CloseHandle(g_watcher);
    }
    if (HWND taskbar = g_taskbar.exchange(nullptr)) {
        SendMessageW(taskbar, g_taskbarMsg, kDetach, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(taskbar,
                                                         TaskbarSubclassProc);
    }
    if (g_stopEvent) CloseHandle(g_stopEvent);
    if (g_lostEvent) CloseHandle(g_lostEvent);
    UnregisterClassW(RadioIpc::kReceiverClass, g_module);
    if (g_taskbarDll) FreeLibrary(g_taskbarDll);
}

}  // namespace radio_xaml

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The audio runs in a dedicated windhawk.exe process (WhTool_*). In Explorer,
// the mod only shows the taskbar widget.
////////////////////////////////////////////////////////////////////////////////

bool g_isExplorer;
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

    if (radio_xaml::IsExplorer()) {
        g_isExplorer = true;
        return radio_xaml::Init();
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
    if (g_isExplorer) {
        radio_xaml::AfterInit();
        return;
    }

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
    // Explorer receives everything configurable from the audio process.
    if (g_isExplorer || g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isExplorer) {
        radio_xaml::Uninit();
        return;
    }

    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}

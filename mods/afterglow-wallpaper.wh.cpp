// ==WindhawkMod==
// @id              afterglow-wallpaper
// @name            Afterglow Wallpaper
// @description     Ambient desktop light that matches album artwork and pulses with playback.
// @version         0.13.3
// @author          dishitavaswani
// @github          https://github.com/dishitavaswani
// @license         MIT
// @include         explorer.exe
// @compilerOptions -lgdi32 -lole32 -luuid -lruntimeobject -lwindowscodecs -lshcore -lcomdlg32 -lshell32 -lgdiplus -ldwmapi -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Afterglow Wallpaper

Afterglow lights the screen edges with album colours and turns cover art
into a textured wallpaper. A compact player sits above the taskbar.
Music sync follows the playback mix while a Windows media session plays.

![Afterglow with sample cover art and playback
controls](https://raw.githubusercontent.com/dishitavaswani/windhawk-mods/afterglow-screenshots/player.png)

## Getting started

Disable other live wallpapers, start music, then press Win+D. Use the player
to skip tracks, play or pause, jump 15 seconds or drag the timeline. Controls
depend on the current Windows media session. Desktop icons take priority.

Click the palette to style the wallpaper or poster. Choose a thumbnail or turn
on Compare, select Left or Right and drag the divider. Keep either side to
apply it. Playback controls remain available during comparisons.
Close the panel to leave both styles active. Drag the divider on the desktop
or reopen the palette to cancel the comparison or keep one side.

Open the notification icon for lighting and player layout. Save startup
defaults in Windhawk. Display 0 spans the desktop with the player on the
primary monitor. Select a display number to restrict both to one monitor.

## Privacy and performance

The mod makes no network requests and uses no account credentials. Artwork
and titles come from Windows media sessions, including browser tabs. Missing
credits can be inferred from titles or matched to another local Spotify
session. Turn off Now Playing to hide track details when sharing your screen.

Beat detection processes the default output mix, including notifications, in
memory using WASAPI loopback. No microphone or recording is used. Set Response
to zero to disable audio analysis. Keep display awake is off by default and
only applies during active playback. Windhawk manages updates.

Afterglow keeps full-size artwork only for active styles and transitions.
When another window covers the desktop for ten seconds with the settings
panel closed, Afterglow releases the frame buffer and cached artwork.

The player draws at the selected monitor's resolution. Large desktops use
a lower animation frame rate to reduce CPU use. Display 0 lights the outer
edges of the combined desktop, including gaps between monitors.

Developed by dishitavaswani with assistance from OpenAI Codex.
*/

// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- CoverBackdrop: false
  $name: Use album artwork as wallpaper
- WallpaperStyle: option-0
  $name: Wallpaper style
  $options:
  - option-0: Original
  - option-1: Microdots
  - option-2: Codestyle
  - option-3: Headliner
  - option-4: Stitch
- PosterStyle: option-0
  $name: Cover poster style
  $options:
  - option-0: Original
  - option-1: Microdots
  - option-2: Codestyle
  - option-3: Headliner
  - option-4: Stitch
- Gradient: option-4
  $name: Gradient
  $options:
  - option-1: One color
  - option-2: Two colors
  - option-4: Four colors
- Animation: option-0
  $name: Animation
  $options:
  - option-0: Music sync
  - option-1: Drift
  - option-2: Idle breathing
  - option-3: Still
- Thickness: 100
  $name: Edge thickness (10-300)
- Notch: false
  $name: Leave space around a top camera notch
- Custom: false
  $name: Override album and preset colors
- Primary: "#833BFF"
  $name: Primary color (#RRGGBB)
- Secondary: "#FF587C"
  $name: Secondary color (#RRGGBB)
- Balance: 60
  $name: Primary share (0-100 percent)
- PrimaryLevel: 100
  $name: Primary brightness (0-100)
- SecondaryLevel: 100
  $name: Secondary brightness (0-100)
- Display: 0
  $name: Display (0 spans desktop, 1 is primary, 2 and up select other screens)
- KeepAwake: false
  $name: Keep display awake while media plays
- Tray: true
  $name: Show Afterglow in the notification area

- AlbumColors: true
  $name: Match current album art

- PlayerControls: true
  $name: Show clickable playback buttons on the desktop
- NowPlaying: true
  $name: Show cover, song and artist on desktop
- Palette: option-0
  $name: Fallback colors
  $options:
  - option-0: Iris (violet, coral and ice)
  - option-1: Lagoon (jade and blue)
  - option-2: Ember (ruby and gold)
- Beat: 85
  $name: Beat intensity (0-100)
- Response: 70
  $name: Audio response (0-100)
- Brightness: 85
  $name: Brightness (0-100)
- Speed: 100
  $name: Drift speed (0-200)
- Spread: 100
  $name: Glow width (30-200)
*/
// ==/WindhawkModSettings==

#define NOMINMAX
#include <audioclient.h>
#include <commdlg.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <mmdeviceapi.h>
#include <shellapi.h>
#include <windows.h>

#include <shellscalingapi.h>
#include <windhawk_utils.h>
#include <atomic>
#include <cstdio>
#include <deque>
extern "C" IMAGE_DOS_HEADER __ImageBase;
#include <roapi.h>
#include <winstring.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>
#if defined(__SSE2__)
#include <emmintrin.h>
#endif

#include <asyncinfo.h>
#include <shcore.h>
#include <wincodec.h>
#include <wrl/client.h>

namespace {
struct Options {
    int beat = 85;
    int gradient = 4, animation = 0, thickness = 100, balance = 60, display = 0;
    int levels[2] = {100, 100};
    COLORREF customColors[2] = {RGB(131, 59, 255), RGB(255, 88, 124)};
    bool custom = false, notch = false, awake = false, tray = true;
    int palette = 0, response = 70, brightness = 85, speed = 100, spread = 100;
} opt;

struct RGBLight {
    float r, g, b;
};
constexpr RGBLight colors[][4] = {
    {{105, 45, 255}, {255, 72, 115}, {42, 186, 255}, {240, 92, 255}},
    {{12, 204, 179}, {24, 95, 255}, {86, 255, 210}, {39, 135, 255}},
    {{255, 50, 60}, {255, 149, 36}, {202, 25, 78}, {255, 200, 97}}};

HANDLE stopEvent = nullptr;
using Microsoft::WRL::ComPtr;
using Palette = std::array<RGBLight, 4>;
constexpr int side = 320;
namespace transport {
constexpr INT64 second = 10000000;
bool enabled = true;
struct State {
    bool available = false, active = false, toggle = false;
    BYTE allowed[5]{};
    INT64 low = 0, high = 0, position = 0, stamp = 0;
    double rate = 1;
    std::wstring app;
    INT64 at(INT64 now) const {
        double elapsed =
            active && stamp > 0 && now > stamp ? double(now - stamp) * rate : 0;
        return std::clamp<INT64>(
            position + INT64(std::clamp(elapsed, 0., 1.e16)), low, high);
    }
    INT64 seek(int key, INT64 now) const {
        return std::clamp(at(now) + (key == 0 ? -15 : 15) * second, low, high);
    }
};
INT64 ticks() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    return (INT64(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
}
}  // namespace transport
struct Song {
    transport::State player;
    bool active = false;
    std::wstring title, artist, credit;
    std::vector<DWORD> cover;
    Palette palette{};
};
Song playing, pending;
SRWLOCK songLock = SRWLOCK_INIT;
bool changed = false;
Palette current;
bool automatic = true, showSong = true;
namespace card {
bool page = false;
enum Field {
    Cover,
    Title,
    Artist,
    Paused,
    Compact,
    Size,
    Radius,
    TitleSize,
    ArtistSize,
    Gap,
    Tint,
    Count
};
struct Preference {
    PCWSTR key;
    int initial, lo, hi;
};
constexpr Preference fields[] = {
    {L"Cover", 1, 0, 1},         {L"Title", 1, 0, 1},
    {L"Artist", 1, 0, 1},        {L"Paused", 1, 0, 1},
    {L"Compact", 0, 0, 1},       {L"Size", 164, 56, 320},
    {L"Radius", 12, 0, 50},      {L"TitleSize", 24, 12, 46},
    {L"ArtistSize", 16, 10, 34}, {L"Gap", 18, 4, 100},
    {L"Tint", 0, 0, 2}};
struct Settings {
    int values[Count];
    Settings() {
        for (int i = 0; i < Count; i++)
            values[i] = fields[i].initial;
    }
    int& operator[](int index) { return values[index]; }
} prefs;
void load() {
    for (int i = 0; i < Count; i++) {
        const auto& f = fields[i];
        prefs[i] = std::clamp(Wh_GetIntValue(f.key, f.initial), f.lo, f.hi);
    }
}
bool save() {
    bool ok = true;
    for (int i = 0; i < Count; i++)
        ok = Wh_SetIntValue(fields[i].key, prefs[i]) && ok;
    return ok;
}
}  // namespace card

namespace card {
struct Track {
    std::wstring app, title, artist;
    bool operator==(const Track&) const = default;
};
Track track() {
    return {playing.player.app, playing.title, playing.artist};
}
Track edited;
bool overridden = false;
std::wstring caption[2];
void clearText() {
    overridden = false;
    edited = {};
    caption[0].clear();
    caption[1].clear();
}
const std::wstring& labelFor(int i) {
    if (overridden && !(edited == track()))
        clearText();
    if (overridden && !caption[i].empty())
        return caption[i];
    return i ? (playing.artist.empty() ? playing.credit : playing.artist)
             : playing.title;
}
}  // namespace card

// WinRT ABI prefixes, in Windows.Media.winmd order. MinGW lacks Media.Control.
template <class T>
struct Operation : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE put_Completed(IUnknown*) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults(T**) = 0;
};
struct Thumbnail : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE
    OpenReadAsync(Operation<IInspectable>**) = 0;
};
struct Properties : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Title(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Subtitle(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE AlbumArtist(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Artist(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE AlbumTitle(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE TrackNumber(int*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Genres(IInspectable**) = 0;
    virtual HRESULT STDMETHODCALLTYPE AlbumTrackCount(int*) = 0;
    virtual HRESULT STDMETHODCALLTYPE PlaybackType(IInspectable**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Artwork(Thumbnail**) = 0;
};
struct Controls : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Play(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Pause(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Stop(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Record(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE FastForward(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Rewind(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Next(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Previous(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE ChannelUp(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE ChannelDown(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Toggle(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Shuffle(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Repeat(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Rate(BYTE*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Position(BYTE*) = 0;
};
struct TimelineInfo : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Start(INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE End(INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Minimum(INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Maximum(INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Position(INT64*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Updated(INT64*) = 0;
};
struct RateValue : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Value(double*) = 0;
};
struct Playback : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Buttons(Controls**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Status(int*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Type(IInspectable**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Rate(RateValue**) = 0;
};
struct Request : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE put_Completed(IUnknown*) = 0;
    virtual HRESULT STDMETHODCALLTYPE get_Completed(IUnknown**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetResults(BYTE*) = 0;
};
struct Session : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE AppId(HSTRING*) = 0;
    virtual HRESULT STDMETHODCALLTYPE Media(Operation<Properties>**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Timeline(TimelineInfo**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Info(Playback**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Play(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Pause(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Stop(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Record(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE FastForward(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Rewind(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Next(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Previous(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ChannelUp(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ChannelDown(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Toggle(Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Repeat(int, Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Rate(double, Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Shuffle(BYTE, Request**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Seek(INT64, Request**) = 0;
};
struct Sessions : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE At(UINT32, Session**) = 0;
    virtual HRESULT STDMETHODCALLTYPE Size(UINT32*) = 0;
};
struct Manager : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE Current(Session**) = 0;
    virtual HRESULT STDMETHODCALLTYPE All(Sessions**) = 0;
};
struct ManagerFactory : IInspectable {
    virtual HRESULT STDMETHODCALLTYPE RequestAsync(Operation<Manager>**) = 0;
};

template <class T>
bool finish(ComPtr<Operation<T>>& op, ComPtr<T>& result) {
    ComPtr<IAsyncInfo> info;
    if (!op || FAILED(op.As(&info)))
        return false;
    for (int i = 0; i < 100; i++) {
        AsyncStatus state{};
        if (FAILED(info->get_Status(&state)))
            return false;
        if (int(state) == 1)
            return SUCCEEDED(op->GetResults(&result)) && result;
        if (int(state) != 0)
            return false;
        if (WaitForSingleObject(stopEvent, 15) != WAIT_TIMEOUT)
            break;
    }
    info->Cancel();
    return false;
}

bool connect(ComPtr<Manager>& manager) {
    constexpr wchar_t name[] =
        L"Windows.Media.Control."
        L"GlobalSystemMediaTransportControlsSessionManager";
    constexpr GUID id = {0x2050c4ee,
                         0x11a0,
                         0x57de,
                         {0xae, 0xd7, 0xc9, 0x7c, 0x70, 0x33, 0x82, 0x45}};
    HSTRING_HEADER header{};
    HSTRING key{};
    ComPtr<ManagerFactory> factory;
    ComPtr<Operation<Manager>> op;
    return SUCCEEDED(WindowsCreateStringReference(name, ARRAYSIZE(name) - 1,
                                                  &header, &key)) &&
           SUCCEEDED(RoGetActivationFactory(key, id,
                                            (void**)factory.GetAddressOf())) &&
           SUCCEEDED(factory->RequestAsync(&op)) && finish(op, manager);
}

// Score occupied color bins by area, saturation and distance from prior picks.
Palette extract(const std::vector<DWORD>& pixels) {
    struct Bin {
        int n = 0;
        float r = 0, g = 0, b = 0;
    };
    std::array<Bin, 512> bins{};
    for (auto value : pixels) {
        int r = (value >> 16) & 255, g = (value >> 8) & 255, b = value & 255;
        auto& bin = bins[(r >> 5) * 64 + (g >> 5) * 8 + (b >> 5)];
        bin.n++;
        bin.r += r;
        bin.g += g;
        bin.b += b;
    }
    Palette result{};
    for (int k = 0; k < 4; k++) {
        float best = -1;
        for (auto& bin : bins) {
            if (!bin.n)
                continue;
            float r = bin.r / bin.n, g = bin.g / bin.n, b = bin.b / bin.n;
            float hi = std::max({r, g, b}), lo = std::min({r, g, b});
            float separation = 1;
            for (int j = 0; j < k; j++) {
                float x = r - result[j].r, y = g - result[j].g,
                      z = b - result[j].b;
                separation =
                    std::min(separation, (x * x + y * y + z * z) / 20000);
            }
            float score = std::sqrt(float(bin.n)) * (12 + hi - lo) *
                          (.15f + hi / 255) * (1 + 2 * (hi - lo) / (hi + 1)) *
                          separation;
            if (score > best) {
                best = score;
                result[k] = {r, g, b};
            }
        }
    }
    for (auto& c : result) {
        float peak = std::max({c.r, c.g, c.b});
        if (peak < 8)
            c = {72, 72, 72};
        else {
            float gain = std::clamp(215.f / peak, 1.f, 3.f);
            c = {c.r * gain, c.g * gain, c.b * gain};
        }
    }
    return result;
}

bool decode(IStream* stream, Song& song) {
    ComPtr<IWICImagingFactory> factory;
    ComPtr<IWICBitmapDecoder> decoder;
    ComPtr<IWICBitmapFrameDecode> frame;
    ComPtr<IWICBitmapClipper> crop;
    ComPtr<IWICBitmapScaler> scaler;
    ComPtr<IWICFormatConverter> converter;
    UINT w = 0, h = 0;
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&factory))) ||
        FAILED(factory->CreateDecoderFromStream(
            stream, nullptr, WICDecodeMetadataCacheOnDemand, &decoder)) ||
        FAILED(decoder->GetFrame(0, &frame)) ||
        FAILED(frame->GetSize(&w, &h)) || !w || !h || w > 8192 || h > 8192 ||
        FAILED(factory->CreateBitmapClipper(&crop)))
        return false;
    int edge = int(std::min(w, h));
    WICRect square{(int(w) - edge) / 2, (int(h) - edge) / 2, edge, edge};
    if (FAILED(crop->Initialize(frame.Get(), &square)) ||
        FAILED(factory->CreateBitmapScaler(&scaler)) ||
        FAILED(scaler->Initialize(crop.Get(), side, side,
                                  WICBitmapInterpolationModeFant)) ||
        FAILED(factory->CreateFormatConverter(&converter)) ||
        FAILED(converter->Initialize(scaler.Get(), GUID_WICPixelFormat32bppBGR,
                                     WICBitmapDitherTypeNone, nullptr, 0,
                                     WICBitmapPaletteTypeCustom)))
        return false;
    std::vector<DWORD> data(side * side);
    if (FAILED(converter->CopyPixels(nullptr, side * 4, side * side * 4,
                                     (BYTE*)data.data())))
        return false;
    song.palette = extract(data);
    song.cover = std::move(data);
    return true;
}

std::wstring takeText(HSTRING s) {
    std::wstring value = WindowsGetStringRawBuffer(s, nullptr);
    WindowsDeleteString(s);
    return value;
}

namespace transport {
State inspect(Session* s) {
    State state;
    ComPtr<Playback> info;
    int status = 0;
    if (FAILED(s->Info(&info)) || !info || FAILED(info->Status(&status)) ||
        !status)
        return state;
    state.available = true;
    state.active = status == 4;
    HSTRING app = nullptr;
    s->AppId(&app);
    state.app = takeText(app);
    ComPtr<Controls> controls;
    BYTE seek = 0, toggle = 0;
    if (SUCCEEDED(info->Buttons(&controls)) && controls) {
        controls->Previous(&state.allowed[1]);
        controls->Next(&state.allowed[3]);
        controls->Position(&seek);
        controls->Toggle(&toggle);
        if (state.active)
            controls->Pause(&state.allowed[2]);
        else
            controls->Play(&state.allowed[2]);
        state.toggle = !state.allowed[2] && toggle;
        if (toggle)
            state.allowed[2] = 1;
    }
    ComPtr<TimelineInfo> timeline;
    if (SUCCEEDED(s->Timeline(&timeline)) && timeline) {
        INT64 lo = 0, hi = 0, start = 0, end = 0;
        timeline->Minimum(&lo);
        timeline->Maximum(&hi);
        timeline->Start(&start);
        timeline->End(&end);
        if (hi <= lo) {
            lo = start;
            hi = end;
        }
        if (hi > lo && hi < INT64_MAX / 2 && lo >= 0 &&
            SUCCEEDED(timeline->Position(&state.position))) {
            state.low = lo;
            state.high = hi;
            timeline->Updated(&state.stamp);
            state.allowed[0] = state.allowed[4] = seek;
            ComPtr<RateValue> rate;
            double speed = 1;
            if (SUCCEEDED(info->Rate(&rate)) && rate &&
                SUCCEEDED(rate->Value(&speed)) && speed > 0 && speed <= 16)
                state.rate = speed;
        }
    }
    return state;
}
struct Action {
    int key;
    std::wstring app;
    int fraction = -1;
    INT64 duration = 0;
};
std::deque<Action> queue;
HANDLE wake = nullptr;
std::atomic<ULONGLONG> failureUntil{0};
bool send(Manager* manager, const Action& action) {
    ComPtr<Session> s;
    if (!manager || FAILED(manager->Current(&s)) || !s)
        return false;
    State state = inspect(s.Get());
    if (action.app != state.app || !state.allowed[action.key])
        return false;
    ComPtr<Request> op;
    HRESULT hr = E_FAIL;
    switch (action.key) {
        case 0:
        case 4:
            if (action.fraction >= 0 &&
                action.duration != state.high - state.low)
                return false;
            hr = s->Seek(action.fraction < 0
                             ? state.seek(action.key, ticks())
                             : state.low + INT64(action.duration *
                                                 (action.fraction / 10000.)),
                         &op);
            break;
        case 1:
            hr = s->Previous(&op);
            break;
        case 2:
            hr = state.toggle   ? s->Toggle(&op)
                 : state.active ? s->Pause(&op)
                                : s->Play(&op);
            break;
        case 3:
            hr = s->Next(&op);
            break;
    }
    ComPtr<IAsyncInfo> async;
    if (FAILED(hr) || !op || FAILED(op.As(&async)))
        return false;
    for (int i = 0; i < 100; i++) {
        AsyncStatus status{};
        if (FAILED(async->get_Status(&status)))
            return false;
        BYTE ok = 0;
        if (int(status) == 1)
            return SUCCEEDED(op->GetResults(&ok)) && ok;
        if (int(status) != 0)
            return false;
        if (WaitForSingleObject(stopEvent, 15) != WAIT_TIMEOUT)
            break;
    }
    async->Cancel();
    return false;
}
}  // namespace transport

struct ArtworkCache {
    std::wstring app, title, artist;
    Palette palette{};
    std::vector<DWORD> pixels;
    // Players can publish a new title before replacing the previous thumbnail.
    ULONGLONG refreshAt = GetTickCount64() + 12000;
    bool reuse(Song& song) const {
        if (pixels.empty() || app != song.player.app || title != song.title ||
            artist != song.artist)
            return false;
        song.cover = pixels;
        song.palette = palette;
        return true;
    }
};
bool readSong(Manager* manager, Song& song, ArtworkCache& artwork) {
    ComPtr<Session> session;
    if (FAILED(manager->Current(&session)))
        return false;
    if (!session)
        return true;
    song.player = transport::inspect(session.Get());
    song.active = song.player.active;
    if (!song.player.available)
        return true;
    ComPtr<Operation<Properties>> request;
    ComPtr<Properties> props;
    if (FAILED(session->Media(&request)) || !finish(request, props))
        return false;
    HSTRING title = nullptr, artist = nullptr;
    props->Title(&title);
    props->Artist(&artist);
    song.title = takeText(title);
    song.artist = takeText(artist);
    if (song.artist.find_first_not_of(L" \t\r\n") == std::wstring::npos)
        song.artist.clear();
    if (song.artist.empty()) {
        HSTRING albumArtist = nullptr;
        props->AlbumArtist(&albumArtist);
        song.artist = takeText(albumArtist);
    }
    if (song.artist.empty()) {
        HSTRING subtitle = nullptr;
        props->Subtitle(&subtitle);
        song.artist = takeText(subtitle);
    }
    bool cached = artwork.reuse(song);
    if (cached && GetTickCount64() < artwork.refreshAt)
        return true;
    ComPtr<Thumbnail> thumb;
    ComPtr<Operation<IInspectable>> open;
    ComPtr<IInspectable> random;
    ComPtr<IStream> stream;
    if (SUCCEEDED(props->Artwork(&thumb)) && thumb &&
        SUCCEEDED(thumb->OpenReadAsync(&open)) && finish(open, random) &&
        SUCCEEDED(CreateStreamOverRandomAccessStream(random.Get(),
                                                     IID_PPV_ARGS(&stream)))) {
        // decode only replaces the cached pixels after a successful read.
        decode(stream.Get(), song);
    }
    artwork = {song.player.app, song.title, song.artist, song.palette,
               song.cover};
    return true;
}

// Automatic credits stay separate from the player's metadata. They never
// replace an explicit edit or cause an edit to expire.
namespace credits {

struct Key {
    std::wstring title;
    int seconds = 0, fractionMs = 0;
    bool operator==(const Key&) const = default;
};
struct Entry {
    Key key;
    std::wstring artist;
    ULONGLONG expires;
};
std::deque<Entry> cache;

std::wstring clean(std::wstring s) {
    auto first = s.find_first_not_of(L" \t\r\n");
    if (first == s.npos)
        return {};
    return s.substr(first, s.find_last_not_of(L" \t\r\n") - first + 1);
}
std::wstring folded(std::wstring s) {
    if (!s.empty())
        CharLowerBuffW(s.data(), DWORD(s.size()));
    return clean(s);
}
std::wstring baseTitle(std::wstring s) {
    s = clean(s);
    for (int i = 0; i < 3; i++) {
        auto key = folded(s);
        for (auto suffix :
             {L" (official video)", L" (official music video)",
              L" (official audio)", L" (lyrics)", L" [lyrics]",
              L" [official video]", L" (lyric video)", L" (audio)"}) {
            if (key.ends_with(suffix)) {
                s = clean(s.substr(0, s.size() - wcslen(suffix)));
                break;
            }
        }
    }
    return s;
}
Key keyFor(const Song& song) {
    INT64 duration = (song.player.high - song.player.low) / transport::second;
    auto title = baseTitle(song.title);
    if (title.empty() || title.size() > 150 || duration < 15 ||
        duration > 2400 || title.find_first_of(L"@/\\\r\n") != title.npos ||
        title.find(L"://") != title.npos)
        return {};
    return {title, int(duration),
            int(((song.player.high - song.player.low) / 10000) % 1000)};
}

void remember(const Key& k, const std::wstring& artist, ULONGLONG ttl) {
    std::erase_if(cache, [&](const Entry& e) {
        return e.key == k || e.expires < GetTickCount64();
    });
    cache.push_front({k, artist, GetTickCount64() + ttl});
    if (cache.size() > 96)
        cache.pop_back();
}

std::wstring spotifyCredit(Manager* manager, const Key& key) {
    if (!manager || key.title.empty())
        return {};
    ComPtr<Sessions> sessions;
    UINT32 size = 0;
    if (FAILED(manager->All(&sessions)) || !sessions ||
        FAILED(sessions->Size(&size)))
        return {};
    for (UINT32 i = 0; i < std::min<UINT32>(size, 16); i++) {
        ComPtr<Session> other;
        if (FAILED(sessions->At(i, &other)) || !other)
            continue;
        HSTRING id = nullptr;
        other->AppId(&id);
        if (folded(takeText(id)).find(L"spotify") == std::wstring::npos)
            continue;
        auto p = transport::inspect(other.Get());
        if (!p.available ||
            std::abs((p.high - p.low) / transport::second - key.seconds) > 2)
            continue;
        ComPtr<Operation<Properties>> request;
        ComPtr<Properties> props;
        if (FAILED(other->Media(&request)) || !finish(request, props))
            continue;
        HSTRING title = nullptr, artist = nullptr;
        props->Title(&title);
        if (folded(baseTitle(takeText(title))) != folded(key.title))
            continue;
        props->Artist(&artist);
        return clean(takeText(artist));
    }
    return {};
}

void splitVideoTitle(Song& song) {
    auto plain = baseTitle(song.title);
    // Require a recognizable music-video suffix so ordinary hyphenated
    // track names, such as "Title - Live", are left intact.
    if (plain.empty())
        return;
    bool tagged = plain != clean(song.title);
    if (!tagged && song.artist.empty())
        return;
    song.title = plain;
    for (auto separator : {L" - ", L" \u2013 ", L" \u2014 "}) {
        auto pos = plain.find(separator);
        if (pos == plain.npos || pos > 90 || !pos || pos + 3 >= plain.size())
            continue;
        auto prefix = clean(plain.substr(0, pos));
        if (!song.artist.empty() && folded(song.artist) != folded(prefix))
            continue;
        if (song.artist.empty())
            song.artist = prefix;
        song.title = clean(plain.substr(pos + 3));
        return;
    }
}

void resolve(Song& song, Manager* manager = nullptr) {
    splitVideoTitle(song);
    Key key = keyFor(song);
    if (!song.artist.empty() && !key.title.empty())
        remember(key, song.artist, 21600000);
    static Key last;
    static ULONGLONG checkAt = 0;
    if (song.artist.empty() && !key.title.empty() &&
        (last != key || GetTickCount64() >= checkAt)) {
        last = key;
        checkAt = GetTickCount64() + 30000;
        auto local = spotifyCredit(manager, key);
        if (!local.empty())
            remember(key, local, 21600000);
    }
    if (!song.artist.empty())
        key = {};

    if (!key.title.empty())
        for (auto& e : cache)
            if (e.key == key && e.expires > GetTickCount64()) {
                song.credit = e.artist;

                break;
            }
}
}  // namespace credits

std::atomic<bool> wantMedia{true};
DWORD WINAPI monitorMedia(void*) {
    if (FAILED(RoInitialize(RO_INIT_MULTITHREADED)))
        return 1;
    {
        ComPtr<Manager> manager;
        ArtworkCache artwork;
        HANDLE events[] = {stopEvent, transport::wake};
        DWORD wait = WAIT_TIMEOUT;
        do {
            if (WaitForSingleObject(stopEvent, 0) != WAIT_TIMEOUT)
                break;
            transport::Action action{-1, {}};
            AcquireSRWLockExclusive(&songLock);
            if (!transport::queue.empty()) {
                action = std::move(transport::queue.front());
                transport::queue.pop_front();
                if (!transport::queue.empty())
                    SetEvent(transport::wake);
            }
            ReleaseSRWLockExclusive(&songLock);
            if (action.key >= 0) {
                bool success = transport::send(manager.Get(), action);
                transport::failureUntil = success ? 0 : GetTickCount64() + 1800;
                if (WaitForSingleObject(stopEvent, 90) != WAIT_TIMEOUT)
                    break;
            }
            Song update;
            if (!wantMedia)
                manager.Reset();
            else if ((!manager && !connect(manager)) ||
                     !readSong(manager.Get(), update, artwork))
                manager.Reset();
            if (!update.player.available)
                artwork = {};
            credits::resolve(update, manager.Get());
            AcquireSRWLockExclusive(&songLock);
            pending = std::move(update);
            changed = true;
            ReleaseSRWLockExclusive(&songLock);
            wait = WaitForMultipleObjects(2, events, FALSE,
                                          action.key >= 0 ? 350 : 1200);
        } while (wait == WAIT_TIMEOUT || wait == WAIT_OBJECT_0 + 1);
    }
    RoUninitialize();
    return 0;
}

int countColors() {
    return opt.custom && opt.gradient == 4 ? 2 : opt.gradient;
}
bool dirty = true;
ULONGLONG crossfadeUntil = 0;
void fade() {
    AcquireSRWLockExclusive(&songLock);
    if (changed) {
        if (playing.cover != pending.cover)
            crossfadeUntil = GetTickCount64() + 850;
        if (playing.title != pending.title ||
            playing.artist != pending.artist ||
            playing.credit != pending.credit ||
            playing.player.app != pending.player.app ||
            playing.active != pending.active ||
            playing.player.available != pending.player.available ||
            playing.player.high != pending.player.high ||
            playing.player.low != pending.player.low ||
            playing.player.position != pending.player.position ||
            !std::equal(std::begin(playing.player.allowed),
                        std::end(playing.player.allowed),
                        std::begin(pending.player.allowed)))
            dirty = true;
        playing = std::move(pending);
        changed = false;
    }
    ReleaseSRWLockExclusive(&songLock);
    if (card::overridden && !(card::edited == card::track()))
        card::clearText();
    for (int i = 0; i < 4; i++) {
        auto target = automatic && !playing.cover.empty()
                          ? playing.palette[i]
                          : colors[opt.palette][i];
        int index = i % 2;
        if (opt.custom) {
            auto rgb = opt.customColors[index];
            target = {float(GetRValue(rgb)), float(GetGValue(rgb)),
                      float(GetBValue(rgb))};
        }
        if (countColors() <= 2) {
            float scale = opt.levels[index] * .01f;
            target = {target.r * scale, target.g * scale, target.b * scale};
        }
        auto& c = current[i];
        if (std::max({std::abs(target.r - c.r), std::abs(target.g - c.g),
                      std::abs(target.b - c.b)}) < .25f) {
            c = target;
            continue;
        }
        dirty = true;
        c.r += (target.r - c.r) * .075f;
        c.g += (target.g - c.g) * .075f;
        c.b += (target.b - c.b) * .075f;
    }
}
namespace looks {
constexpr PCWSTR names[] = {L"Original", L"Microdots", L"Codestyle",
                            L"Headliner", L"Stitch"};
int style[2] = {0, 0};
int strength[2] = {78, 82}, density[2] = {75, 65};
bool editRight = false;
// Keep drag precision independent of display size.
constexpr int units = 10000;
int percentage(RECT r, int x) {
    return std::clamp(MulDiv(x - r.left, units, std::max(1L, r.right - r.left)),
                      0, units);
}
bool backdrop = false, page = false, compare = false;
int target = 0, left = 1, right = 2, split = units / 2;

RECT bounds{};
bool active(int which) {
    return compare && target == which;
}
bool useArt() {
    return backdrop || active(0);
}
void begin() {
    left = style[target];
    right = left == 1 ? 2 : 1;
    split = units / 2;
    compare = true;
    editRight = false;
}
void finish(int result) {
    if (result >= 0) {
        style[target] = result;
        if (target) {
            showSong = true;
            card::prefs[card::Cover] = 1;
        } else
            backdrop = true;
    }
    compare = false;
}
void select(int which) {
    if (compare && target != which)
        finish(-1);
    target = which;
}

DWORD light(DWORD c, int factor) {
    auto ch = [&](int shift) {
        return DWORD(std::min(255, int((c >> shift) & 255) * factor / 256));
    };
    return (ch(16) << 16) | (ch(8) << 8) | ch(0);
}
std::vector<DWORD> lettering(int w, int h, bool poster) {
    std::vector<DWORD> mask(w * h);
    BITMAPINFO info{};
    info.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
    void* bits = nullptr;
    HDC dc = CreateCompatibleDC(nullptr);
    auto bmp = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dc && bmp) {
        auto previous = SelectObject(dc, bmp);
        memset(bits, 0, mask.size() * 4);
        int size = std::clamp(
            (poster ? 22 : w / 30) * (150 - density[poster]) / 100, 9, 64);
        auto font = CreateFontW(-size, 0, 0, 0, 900, 0, 0, 0, DEFAULT_CHARSET,
                                0, 0, ANTIALIASED_QUALITY, 0, L"Arial Black");
        auto old = SelectObject(dc, font);
        SetTextColor(dc, RGB(255, 255, 255));
        SetBkMode(dc, TRANSPARENT);
        std::wstring title =
            playing.title.empty() ? L"AFTERGLOW" : playing.title.substr(0, 64);
        CharUpperBuffW(title.data(), DWORD(title.size()));
        title += L"  ";
        SIZE length{};
        GetTextExtentPoint32W(dc, title.data(), int(title.size()), &length);
        int advance = std::max(1, int(length.cx));
        for (int y = -size / 4, row = 0; y < h; y += size, ++row)
            for (int x = -(row % 4) * advance / 4; x < w; x += advance)
                TextOutW(dc, x, y, title.data(), int(title.size()));
        GdiFlush();
        memcpy(mask.data(), bits, mask.size() * 4);
        SelectObject(dc, old);
        DeleteObject(font);
        SelectObject(dc, previous);
    }
    if (bmp)
        DeleteObject(bmp);
    if (dc)
        DeleteDC(dc);
    return mask;
}

// Retain only the active treatments. clear() alone retains full-size storage.
void releasePixels(std::vector<DWORD>& v) {
    if (v.capacity())
        std::vector<DWORD>().swap(v);
}
struct Layer {
    int w = 0, h = 0;
    std::wstring title;
    bool thumbnailMode = false;
    std::vector<DWORD> source, images[5], previous, blend;
    void retain(int a, int b = -1) {
        for (int i = 0; i < 5; ++i)
            if (i != a && i != b)
                releasePixels(images[i]);
        if (b < 0) {
            releasePixels(merged);
            mergedSplit = -1;
        } else {
            releasePixels(previous);
            releasePixels(blend);
        }
    }
    ULONGLONG transition = 0;
    int lastStrength = -1, lastDensity = -1, mergedLeft = -1, mergedRight = -1,
        mergedSplit = -1;
    void prepare(int width, int height, bool poster, bool thumbnail = false) {
        bool same = w == width && h == height && source == playing.cover &&
                    title == playing.title;
        if (same && lastStrength == strength[poster] &&
            lastDensity == density[poster])
            return;
        lastStrength = strength[poster];
        lastDensity = density[poster];
        mergedSplit = -1;
        if (same) {
            for (int i = 1; i < 5; i++)
                images[i].clear();
            return;
        }
        releasePixels(previous);
        releasePixels(blend);
        if (width == w && height == h && !source.empty() &&
            source != playing.cover && !compare && !thumbnail) {
            int id = style[poster ? 1 : 0];
            if (!images[id].empty())
                previous.swap(images[id]);
            transition = GetTickCount64();
        }
        thumbnailMode = thumbnail;
        if (w != width || h != height) {
            releasePixels(merged);
            for (auto& image : images)
                releasePixels(image);
        }
        w = width;
        h = height;
        source = playing.cover;
        title = playing.title;
        for (auto& image : images)
            image.clear();
    }
    const std::vector<DWORD>& get(int id, bool poster) {
        auto& out = images[id];
        if (!out.empty() || source.size() != side * side)
            return out;
        // Sample from the small cover directly, without a second unstyled
        // frame.
        int span = std::max(w, h);
        out.resize(w * h);
        std::vector<DWORD> mask;
        if (id == 3)
            mask = lettering(w, h, poster);
        int pitch = std::max(
            3, (poster ? 7 : 10) - density[poster] * (poster ? 4 : 7) / 100);
        int cell = std::max(4, pitch + 1);
        int inkLevel = strength[poster];
        // 3 by 5 glyphs, from punctuation to dense strokes.
        constexpr int symbols[] = {
            0x2000, 0x0400, 0x0080, 0x0410, 0x01c0, 0x2492, 0x12a4, 0x44a2,
            0x05d0, 0x0e38, 0x54a5, 0x2aaa, 0x7b6f, 0x7bed, 0x5f7d, 0x7bde};
        for (int y = 0; y < h; y++)
            for (int x = 0; x < w; x++) {
                int i = y * w + x;
                int sx = (x + (span - w) / 2) * side / span;
                int sy = (y + (span - h) / 2) * side / span;
                DWORD c = source[sy * side + sx] & 0xffffff;
                if (!poster && !thumbnailMode)
                    c = light(c, 180 - 80 * y / h);
                if (!id) {
                    out[i] = c;
                    continue;
                }
                int lum = (int(c >> 16) * 3 + int((c >> 8) & 255) * 6 +
                           int(c & 255)) /
                          10;
                int factor = 256;
                if (id == 1) {
                    float dx =
                        ((x + (y / pitch % 2) * pitch / 2) % pitch + .5f) /
                            pitch -
                        .5f;
                    float dy = (y % pitch + .5f) / pitch - .5f;
                    float radius = .22f + .25f * lum / 255.f;
                    float coverage = std::clamp(
                        .5f + (radius - std::sqrt(dx * dx + dy * dy)) * pitch,
                        0.f, 1.f);
                    factor = 32 + int(coverage * 345);
                } else if (id == 2) {
                    int line = cell * 7 / 4;
                    int u = x % cell * 4 / cell, v = y % line * 7 / line;
                    unsigned seed = unsigned(x / cell) * 747796405u +
                                    unsigned(y / line) * 2891336453u;
                    seed = (seed ^ (seed >> 15)) * 2246822519u;
                    int group =
                        std::min(3, (lum + int((seed >> 24) % 52)) / 56);
                    int n = 4 * group + int((seed >> 10) & 3);
                    bool ink =
                        u < 3 && v < 5 && (symbols[n] & (1 << (v * 3 + u)));
                    factor = ink ? 420 : 38;
                } else if (id == 3) {
                    factor = 65 + int(mask[i] & 255);
                } else if (id == 4) {
                    int u = x % cell * 6 / cell, v = y % cell * 6 / cell;
                    int d = std::min(std::abs(u - v), std::abs(4 - u - v));
                    factor = (u == 5 || v == 5) ? 38
                             : d == 0           ? 350
                             : d == 1           ? 185
                                                : 65;
                }
                out[i] = light(c, 256 + (factor - 256) * inkLevel / 100);
            }
        return out;
    }
    std::vector<DWORD> merged;
    const std::vector<DWORD>& pixels(int which) {
        if (!active(which)) {
            retain(style[which]);
            const auto& next = get(style[which], which != 0);
            auto ms = GetTickCount64() - transition;
            if (ms >= 760 || previous.empty() ||
                previous.size() != next.size()) {
                releasePixels(previous);
                releasePixels(blend);
                return next;
            }
            float t = ms / 760.f;
            DWORD k = DWORD(256 * t * t * (3 - 2 * t));
            blend.resize(next.size());
            for (size_t i = 0; i < next.size(); ++i) {
                auto mix = [&](DWORD mask) {
                    return ((((previous[i] & mask) * (256 - k) +
                              (next[i] & mask) * k) >>
                             8) &
                            mask);
                };
                blend[i] = mix(0xff00ff) | mix(0xff00);
            }
            return blend;
        }
        retain(left, right);
        auto& a = get(left, which != 0);
        auto& b = get(right, which != 0);
        if (a.empty() || b.empty())
            return images[0];
        if (mergedSplit == split && mergedLeft == left && mergedRight == right)
            return merged;
        // Moving the divider changes only the strip between its positions.
        int n = MulDiv(w, split, units);
        if (mergedSplit >= 0 && mergedLeft == left && mergedRight == right &&
            merged.size() == a.size()) {
            int old = MulDiv(w, mergedSplit, units);
            auto& sourceSide = n > old ? a : b;
            if (old != n) {
                for (int y = 0; y < h; ++y) {
                    int offset = y * w + std::min(old, n);
                    std::copy_n(sourceSide.data() + offset, std::abs(n - old),
                                merged.data() + offset);
                }
            }
            mergedSplit = split;
            return merged;
        }
        mergedLeft = left;
        mergedRight = right;
        mergedSplit = split;
        merged.resize(a.size());

        for (int y = 0; y < h; y++) {
            std::copy_n(a.data() + y * w, n, merged.data() + y * w);
            std::copy_n(b.data() + y * w + n, w - n, merged.data() + y * w + n);
        }
        return merged;
    }
} wallpaper, cover;

void divider(HDC dc, int dpi) {
    if (!compare || playing.cover.empty() || IsRectEmpty(&bounds))
        return;
    auto px = [dpi](int n) { return MulDiv(n, dpi, 96); };
    int radius = px(15);
    auto r = bounds;
    int x = r.left + MulDiv(r.right - r.left, split, units);
    int y = target ? (r.top + r.bottom) / 2 : r.top + (r.bottom - r.top) / 3;
    int saved = SaveDC(dc);
    auto pen = CreatePen(PS_SOLID, px(2), RGB(243, 243, 255));
    SelectObject(dc, pen);
    MoveToEx(dc, x, r.top, nullptr);
    LineTo(dc, x, r.bottom);
    SelectObject(dc, GetStockObject(WHITE_BRUSH));
    Ellipse(dc, x - radius, y - radius, x + radius, y + radius);
    auto dark = CreatePen(PS_SOLID, px(2), RGB(31, 28, 52));
    SelectObject(dc, dark);
    for (int sign : {-1, 1}) {
        MoveToEx(dc, x + sign * px(3), y - px(4), nullptr);
        LineTo(dc, x + sign * px(7), y);
        LineTo(dc, x + sign * px(3), y + px(4));
    }
    RestoreDC(dc, saved);
    DeleteObject(pen);
    DeleteObject(dark);
}
}  // namespace looks

namespace transport {
constexpr UINT clickMessage = WM_APP + 46, slideMessage = WM_APP + 47,
               dividerMessage = WM_APP + 48;
constexpr int stylesButton = 6;
struct Layout {
    int cx = 0, cy = 0;
    bool visible = false;
    int half = 96;
    bool seekable = false;
    bool showStyles = false;
    RECT divider{};
    int dividerX = 0;
    POINT origin{};
    int dpi = 96;
    int local(int v) const { return MulDiv(v, 96, dpi); }
    int stylesX() const { return cx + 154; }
    int fraction(int x) const {
        return std::clamp((x - cx + half) * 5000 / half, 0, 10000);
    }
    int x(int key) const { return cx + (key - 2) * 54; }
    int radius(int key) const {
        return key == 2 ? 28 : key == 1 || key == 3 ? 21 : 18;
    }
    int hit(POINT point) const {
        POINT screen = point;
        point = {local(point.x - origin.x), local(point.y - origin.y)};
        if (visible && showStyles) {
            int dx = point.x - stylesX(), dy = point.y - cy;
            if (std::abs(dx) <= 19 && std::abs(dy) <= 19 &&
                dx * dx + dy * dy <= 19 * 19)
                return stylesButton;
        }
        if (visible && seekable && std::abs(point.y - cy - 40) <= 9 &&
            std::abs(point.x - cx) <= half + 5)
            return 5;
        if (visible)
            for (int k = 0; k < 5; k++) {
                int dx = point.x - x(k), dy = point.y - cy;
                if (std::abs(dx) < 32 && std::abs(dy) < 32 &&
                    dx * dx + dy * dy <= radius(k) * radius(k))
                    return k;
            }
        if (!IsRectEmpty(&divider) &&
            std::abs(screen.x - dividerX) <= MulDiv(17, dpi, 96) &&
            screen.y >= divider.top && screen.y < divider.bottom)
            return 7;
        return -1;
    }
};
Layout layout(RECT r, int bottomInset) {
    int h = r.bottom - bottomInset;
    return {int(r.right / 2),
            h - 63,
            enabled && playing.player.available && r.right >= 275 && h >= 172,
            std::min(108, int(r.right) / 2 - 60),
            playing.player.allowed[0] != 0 &&
                playing.player.high > playing.player.low,
            r.right >= 356};
}
int pressed = -1, flash = -1;
ULONGLONG flashEnd = 0;
int scrub = -1;
card::Track dragging;
void slide(int phase, int fraction) {
    if (phase == 3) {
        scrub = -1;
        return;
    }
    auto& state = playing.player;
    if (phase == 0)
        dragging = card::track();
    if (!enabled || !state.allowed[0] || !state.available ||
        (phase != 0 && scrub < 0) || !(dragging == card::track())) {
        scrub = -1;
        return;
    }
    scrub = std::clamp(fraction, 0, 10000);
    if (phase != 2)
        return;
    int value = scrub;
    scrub = -1;
    AcquireSRWLockExclusive(&songLock);
    if (wake && queue.size() < 8) {
        queue.push_back({0, state.app, value, state.high - state.low});
        SetEvent(wake);
    }
    ReleaseSRWLockExclusive(&songLock);
}
void act(int key) {
    auto& state = playing.player;
    if (!enabled || key < 0 || key >= 5 || !state.available ||
        !state.allowed[key])
        return;
    flash = key;
    flashEnd = GetTickCount64() + 180;
    AcquireSRWLockExclusive(&songLock);
    if (wake && queue.size() < 8) {
        queue.push_back({key, state.app});
        SetEvent(wake);
    }
    ReleaseSRWLockExclusive(&songLock);
}

std::wstring timeLabel(INT64 duration) {
    auto seconds = duration / second;
    return std::to_wstring(seconds / 60) + L":" +
           (seconds % 60 < 10 ? L"0" : L"") + std::to_wstring(seconds % 60);
}
void paint(HDC dc, Layout row, int xOffset, int yOffset) {
    if (!row.visible)
        return;
    using namespace Gdiplus;
    Graphics g(dc);
    g.TranslateTransform(float(xOffset), float(yOffset));
    g.ScaleTransform(row.dpi / 96.f, row.dpi / 96.f);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    auto& state = playing.player;
    auto now = GetTickCount64();
    int y = row.cy;
    StringFormat center;
    center.SetAlignment(StringAlignmentCenter);
    center.SetLineAlignment(StringAlignmentCenter);
    Font small(L"Segoe UI", 11.f, FontStyleBold, UnitPixel);
    for (int k = 0; k < 5; k++) {
        int x = row.x(k), r = row.radius(k);
        bool live = state.allowed[k];
        bool hot = live && ((flash == k && now < flashEnd) || pressed == k);
        Color fg(!live ? 0xff858693 : k == 2 ? 0xff19192b : 0xfffbfbff);
        SolidBrush fill(Color(hot              ? 0xffbba7ff
                              : live && k == 2 ? 0xfffaf9ff
                                               : 0xe21e1e2d));
        SolidBrush ink(fg);
        Pen line(fg, 1.6f), border(Color(70, 255, 255, 255), 1.f);
        g.FillEllipse(&fill, x - r, y - r, 2 * r, 2 * r);
        g.DrawEllipse(&border, x - r, y - r, 2 * r, 2 * r);
        if (k == 2) {
            if (state.active) {
                g.FillRectangle(&ink, x - 7, y - 9, 5, 18);
                g.FillRectangle(&ink, x + 2, y - 9, 5, 18);
            } else {
                Point pts[] = {{x - 5, y - 10}, {x + 10, y}, {x - 5, y + 10}};
                g.FillPolygon(&ink, pts, 3);
            }
        } else {
            int d = k < 2 ? -1 : 1;
            if (k == 1 || k == 3) {
                Point pts[] = {
                    {x - 7 * d, y - 7}, {x + 5 * d, y}, {x - 7 * d, y + 7}};
                g.FillPolygon(&ink, pts, 3);
                g.FillRectangle(&ink, x + 6 * d - 1, y - 7, 2, 14);
            } else {
                g.DrawArc(&line, x - 10, y - 9, 20, 20, -90.f, 302.f * d);
                Point arrow[] = {{x + 4 * d, y - 9},
                                 {x - 2 * d, y - 13},
                                 {x - 2 * d, y - 5}};
                g.FillPolygon(&ink, arrow, 3);
                g.DrawString(L"15", 2, &small,
                             RectF(float(x - 10), float(y - 8), 20, 18),
                             &center, &ink);
            }
        }
    }
    if (row.showStyles) {
        int x = row.stylesX();
        SolidBrush fill(
            Color(pressed == stylesButton ? 0xff6855bb : 0xee292638));
        Pen rim(Color(100, 222, 211, 255), 1.f);
        g.FillEllipse(&fill, x - 19, y - 19, 38, 38);
        g.DrawEllipse(&rim, x - 19, y - 19, 38, 38);
        // Draw the palette directly so it also works without colour emoji
        // fonts.
        GraphicsPath shape;
        shape.AddBezier(x + 10, y - 1, x + 9, y - 14, x - 10, y - 12, x - 11,
                        y);
        shape.AddBezier(x - 11, y, x - 12, y + 8, x - 3, y + 12, x + 2, y + 9);
        shape.AddBezier(x + 2, y + 9, x + 5, y + 7, x - 2, y + 3, x + 5, y + 3);
        shape.AddBezier(x + 5, y + 3, x + 8, y + 3, x + 10, y + 2, x + 10,
                        y - 1);
        shape.CloseFigure();
        SolidBrush enamel(Color(0xfffaf7ff));
        g.FillPath(&enamel, &shape);
        auto dab = [&](int dx, int dy, ARGB rgb) {
            SolidBrush paintDot{Color(rgb)};
            g.FillEllipse(&paintDot, x + dx - 2, y + dy - 2, 4, 4);
        };
        dab(-7, 1, 0xff387de0);
        dab(-4, -5, 0xff7351cf);
        dab(1, -6, 0xffec4676);
        dab(6, -2, 0xffef9320);
    }
    Font font(L"Segoe UI", 12.f, FontStyleRegular, UnitPixel);
    SolidBrush fg(Color(230, 245, 244, 252));
    if (now < failureUntil.load()) {
        g.DrawString(L"Player declined this action", -1, &font,
                     RectF(float(row.cx - 115), float(y + 30), 230, 20),
                     &center, &fg);
    } else if (state.high > state.low) {
        auto duration = state.high - state.low;
        auto elapsed = scrub >= 0 ? INT64(duration * (scrub / 10000.))
                                  : state.at(ticks()) - state.low;
        int x = row.cx - row.half, end = row.cx + row.half, bar = y + 40;
        float pos = x + float(double(elapsed) / duration) * (end - x);
        Pen track(Color(65, 255, 255, 255), 4.f),
            played(Color(245, 252, 250, 255), 4.f);
        for (auto pen : {&track, &played})
            pen->SetLineCap(LineCapRound, LineCapRound, DashCapFlat);
        g.DrawLine(&track, x, bar, end, bar);
        g.DrawLine(&played, float(x), float(bar), pos, float(bar));
        float r = scrub >= 0 ? 6 : 4;
        if (row.seekable)
            g.FillEllipse(&fg, pos - r, bar - r, 2 * r, 2 * r);
        g.DrawString(timeLabel(elapsed).c_str(), -1, &font,
                     RectF(float(x - 54), float(bar - 10), 48, 20), &center,
                     &fg);
        g.DrawString(timeLabel(duration).c_str(), -1, &font,
                     RectF(float(end + 6), float(bar - 10), 48, 20), &center,
                     &fg);
    }
}

// The wallpaper itself remains disabled. Explorer's icon view receives the
// mouse first. Only take a click when it starts and ends on a vacant button.
HWND list = nullptr;
SRWLOCK rowLock = SRWLOCK_INIT;
Layout desktopRow{};
int desktopDown = -1;
int hitDesktop(HWND hwnd, POINT point) {
    POINT screen = point;
    ClientToScreen(hwnd, &screen);
    AcquireSRWLockShared(&rowLock);
    int key = desktopRow.hit(screen);
    ReleaseSRWLockShared(&rowLock);
    if (key < 0)
        return -1;
    LVHITTESTINFO test{};
    test.pt = point;
    return ListView_HitTest(hwnd, &test) < 0 ? key : -1;
}
LRESULT CALLBACK
desktopProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp, DWORD_PTR target) {
    auto drag = [&](int phase) {
        POINT pt{short(LOWORD(lp)), short(HIWORD(lp))};
        ClientToScreen(hwnd, &pt);
        AcquireSRWLockShared(&rowLock);
        bool dividing = desktopDown == 7;
        int value = dividing ? looks::percentage(desktopRow.divider, pt.x)
                             : desktopRow.fraction(desktopRow.local(
                                   pt.x - desktopRow.origin.x));
        ReleaseSRWLockShared(&rowLock);
        PostMessageW((HWND)target, dividing ? dividerMessage : slideMessage,
                     phase, value);
    };
    if (msg == WM_MOUSEMOVE && (desktopDown == 5 || desktopDown == 7)) {
        drag(1);
        return 0;
    }
    if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONDBLCLK) {
        desktopDown = hitDesktop(hwnd, {short(LOWORD(lp)), short(HIWORD(lp))});
        if (desktopDown >= 0) {
            SetCapture(hwnd);
            if ((desktopDown == 5 || desktopDown == 7))
                drag(0);
            return 0;
        }
    }
    if (msg == WM_LBUTTONUP && desktopDown >= 0) {
        int key = desktopDown;
        if (key == 5 || key == 7)
            drag(2);
        desktopDown = -1;
        if (GetCapture() == hwnd)
            ReleaseCapture();
        if (key == 5 || key == 7)
            return 0;
        if (key == hitDesktop(hwnd, {short(LOWORD(lp)), short(HIWORD(lp))}))
            PostMessageW((HWND)target, clickMessage, key, 0);
        return 0;
    }
    if (msg == WM_CANCELMODE || msg == WM_CAPTURECHANGED ||
        msg == WM_NCDESTROY) {
        if ((desktopDown == 5 || desktopDown == 7))
            drag(3);
        desktopDown = -1;
    }
    if (msg == WM_SETCURSOR && LOWORD(lp) == HTCLIENT) {
        POINT pt{};
        GetCursorPos(&pt);
        ScreenToClient(hwnd, &pt);
        if (hitDesktop(hwnd, pt) >= 0) {
            SetCursor(LoadCursorW(nullptr, IDC_HAND));
            return TRUE;
        }
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}
BOOL CALLBACK findList(HWND root, LPARAM ptr) {
    DWORD pid = 0;
    GetWindowThreadProcessId(root, &pid);
    if (pid != GetCurrentProcessId())
        return TRUE;
    HWND view = FindWindowExW(root, nullptr, L"SHELLDLL_DefView", nullptr);
    if (view) {
        HWND icons =
            FindWindowExW(view, nullptr, L"SysListView32", L"FolderView");
        if (!icons)
            icons = FindWindowExW(view, nullptr, L"SysListView32", nullptr);
        if (icons) {
            *reinterpret_cast<HWND*>(ptr) = icons;
            return FALSE;
        }
    }
    return TRUE;
}
void attach(HWND window) {
    if (list && IsWindow(list))
        return;
    list = nullptr;
    HWND icons = nullptr;
    EnumWindows(findList, reinterpret_cast<LPARAM>(&icons));
    if (icons && WindhawkUtils::SetWindowSubclassFromAnyThread(
                     icons, desktopProc, (DWORD_PTR)window))
        list = icons;
}
void detach() {
    if (list && IsWindow(list))
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(list, desktopProc);
    list = nullptr;
}

}  // namespace transport

struct Buffer {
    void* bits = nullptr;
    HDC dc = nullptr;
    HBITMAP image = nullptr;
    HGDIOBJ saved = nullptr;
    int w = 0, h = 0;
    void reset() {
        if (saved)
            SelectObject(dc, saved);
        if (image)
            DeleteObject(image);
        if (dc)
            DeleteDC(dc);
        dc = nullptr;
        image = nullptr;
        bits = nullptr;
        saved = nullptr;
    }
    bool ensure(HDC ref, int width, int height) {
        if (dc && w == width && h == height)
            return true;
        reset();
        if (width <= 0 || height <= 0)
            return false;
        w = width;
        h = height;
        dc = CreateCompatibleDC(ref);
        // Keep the GDI+ composition target in CPU-accessible memory.
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
        image = CreateDIBSection(ref, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (dc && image)
            saved = SelectObject(dc, image);
        if (!saved) {
            reset();
            return false;
        }
        SetStretchBltMode(dc, HALFTONE);
        SetBrushOrgEx(dc, 0, 0, nullptr);
        return true;
    }
} frameBuffer;

static DWORD mixPixel(DWORD a, DWORD b, DWORD weight) {
    constexpr DWORD rb = 0xff00ff, g = 0xff00;
    DWORD inv = 256 - weight;
    return ((((a & rb) * inv + (b & rb) * weight) >> 8) & rb) |
           ((((a & g) * inv + (b & g) * weight) >> 8) & g);
}

// Average small tiles once, tint at low resolution, then interpolate the
// frosted surface into the native frame. No extra desktop-sized copies.
bool glassDib(HDC dc, int x, int y, int w, int h, int dpi) {
    if (dc != frameBuffer.dc || !frameBuffer.bits || x < 0 || y < 0 ||
        x + w > frameBuffer.w || y + h > frameBuffer.h)
        return false;
    GdiFlush();
    int pitch = frameBuffer.w;
    auto pixels = static_cast<DWORD*>(frameBuffer.bits) + y * pitch + x;
    int cols = std::max(4, w / 20), rows = std::max(4, h / 20);
    static std::vector<DWORD> tiles, scan;
    tiles.resize(rows * cols);
    scan.resize(w * 2);
    for (int j = 0; j < rows; j++) {
        int top = j * h / rows, bottom = (j + 1) * h / rows;
        for (int i = 0; i < cols; i++) {
            int left = i * w / cols, right = (i + 1) * w / cols;
            DWORD red = 0, green = 0, blue = 0;
            for (int v = top; v < bottom; ++v) {
                auto line = pixels + v * pitch;
                for (int u = left; u < right; ++u) {
                    DWORD p = line[u];
                    red += (p >> 16) & 255;
                    green += (p >> 8) & 255;
                    blue += p & 255;
                }
            }
            int n = (bottom - top) * (right - left);
            DWORD avg = (red / n << 16) | (green / n << 8) | (blue / n);
            float t = ((i + .5f) / cols * w * w + (j + .5f) / rows * h * h) /
                      (float(w) * w + float(h) * h);
            DWORD tint = mixPixel(0x2c2a35, 0x0e0d15, DWORD(t * 256));
            tiles[j * cols + i] =
                mixPixel(mixPixel(avg, tint, 145 + DWORD(40 * t)), 0xffffff,
                         22 * (rows - j) / rows);
        }
    }
    int radius = std::min({MulDiv(26, dpi, 96), w / 2, h / 2});
    int last = -1;
    for (int v = 0; v < h; v++) {
        int fy =
            std::clamp((2 * v + 1) * rows * 128 / h - 128, 0, (rows - 1) * 256);
        int j = fy >> 8, k = std::min(j + 1, rows - 1);
        while (last < k) {
            ++last;
            auto src = tiles.data() + last * cols;
            auto dst = scan.data() + (last & 1) * w;
            for (int u = 0; u < w; u++) {
                int fx = std::clamp((2 * u + 1) * cols * 128 / w - 128, 0,
                                    (cols - 1) * 256);
                int i = fx >> 8;
                dst[u] =
                    mixPixel(src[i], src[std::min(i + 1, cols - 1)], fx & 255);
            }
        }
        auto a = scan.data() + (j & 1) * w, b = scan.data() + (k & 1) * w;
        auto out = pixels + v * pitch;
        int edge = std::min(v, h - 1 - v);
        float dy = std::max(0.f, radius - edge - .5f);
        float cut = radius - std::sqrt(radius * radius - dy * dy);
        int inset = int(cut);
        DWORD oldLeft = out[inset], oldRight = out[w - 1 - inset];
        for (int u = inset; u < w - inset; u++)
            out[u] = mixPixel(a[u], b[u], fy & 255);
        if (edge == 0) {
            for (int u = inset; u < w - inset; u++)
                out[u] = mixPixel(out[u], 0xffffff, 53);
        } else {
            DWORD fraction = DWORD((cut - inset) * 256);
            for (int u : {inset, w - 1 - inset}) {
                DWORD bg = u == inset ? oldLeft : oldRight;
                out[u] = mixPixel(mixPixel(out[u], 0xffffff, 53), bg, fraction);
                int inner = u == inset ? u + 1 : u - 1;
                out[inner] =
                    mixPixel(out[inner], 0xffffff, 53 * fraction / 256);
            }
        }
    }
    return true;
}
// Use the GDI+ fallback for non-DIB targets.
void playerGlass(HDC dc, int cx, int top, int bottom, int width, int dpi) {
    using namespace Gdiplus;
    int x = cx - width / 2, h = bottom - top;
    if (width < 100 || h < 40)
        return;
    if (glassDib(dc, x, top, width, h, dpi))
        return;
    int sw = std::max(4, width / 20), sh = std::max(4, h / 20);
    HDC tmp = CreateCompatibleDC(dc);
    HBITMAP bmp = CreateCompatibleBitmap(dc, sw, sh);
    if (tmp && bmp) {
        auto old = SelectObject(tmp, bmp);
        SetStretchBltMode(tmp, HALFTONE);
        SetBrushOrgEx(tmp, 0, 0, nullptr);
        StretchBlt(tmp, 0, 0, sw, sh, dc, x, top, width, h, SRCCOPY);
        SelectObject(tmp, old);
    }
    {
        Graphics g(dc);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        GraphicsPath path;
        int d = std::min(MulDiv(52, dpi, 96), h);
        path.AddArc(x, top, d, d, 180, 90);
        path.AddArc(x + width - d, top, d, d, 270, 90);
        path.AddArc(x + width - d, bottom - d, d, d, 0, 90);
        path.AddArc(x, bottom - d, d, d, 90, 90);
        path.CloseFigure();
        auto saved = g.Save();
        g.SetClip(&path);
        if (tmp && bmp) {
            Bitmap blur(bmp, nullptr);
            g.SetInterpolationMode(InterpolationModeBilinear);
            g.DrawImage(&blur, x - 10, top - 10, width + 20, h + 20);
        }
        LinearGradientBrush tint(Point(x, top), Point(x + width, bottom),
                                 Color(145, 44, 42, 53),
                                 Color(185, 14, 13, 21));
        g.FillPath(&tint, &path);
        LinearGradientBrush shine(Point(x, top), Point(x, bottom),
                                  Color(22, 255, 255, 255),
                                  Color(0, 255, 255, 255));
        g.FillPath(&shine, &path);
        g.Restore(saved);
        Pen edge(Color(53, 255, 255, 255), 1.f);
        g.DrawPath(&edge, &path);
    }
    if (bmp)
        DeleteObject(bmp);
    if (tmp)
        DeleteDC(tmp);
}

void drawSong(HDC dc, RECT r, int ox, int oy, int dpi) {
    constexpr int inset = 0;
    auto px = [dpi](int n) { return MulDiv(n, dpi, 96); };
    auto logical = [dpi](int n) { return MulDiv(n, 96, dpi); };
    using namespace card;

    const bool compare = looks::active(1);
    bool paused = playing.player.available && !playing.active;
    if (!compare && (!showSong || (paused && !prefs[Paused])))
        return;
    const auto row = transport::layout(r, inset);
    const int cx = r.right / 2;
    const int bottom =
        row.visible ? row.cy - 28 - prefs[Gap] : r.bottom - inset - 32;
    if (bottom < 64 || r.right < 120)
        return;
    bool title = prefs[Title] && !labelFor(0).empty();
    bool artist = prefs[Artist] && !labelFor(1).empty();
    int th = title ? prefs[TitleSize] * 4 / 3 : 0,
        ah = artist ? prefs[ArtistSize] * 4 / 3 : 0;
    int lines = th + ah + (title && artist ? 2 : 0);
    bool compact = prefs[Compact] && r.right >= 380 && lines && !compare;
    bool image = (prefs[Cover] || compare) && !playing.cover.empty();
    int size =
        image ? std::max(
                    0, std::min({prefs[Size], int(r.right) / (compact ? 3 : 2),
                                 bottom - (compact ? 0 : lines) - 28}))
              : 0;
    int width = std::min(560, int(r.right) - 32);
    int top = bottom - lines;
    int x = cx - size / 2, y = top - size - (lines ? 12 : 0);
    int tx = cx - width / 2;
    if (compact && size) {
        int textWidth = 0;
        for (int i = 0; i < 2; i++) {
            if (i ? !artist : !title)
                continue;
            auto& str = i ? labelFor(1) : labelFor(0);
            auto font =
                CreateFontW(-px(prefs[i ? ArtistSize : TitleSize]), 0, 0, 0,
                            i ? 400 : 600, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                            ANTIALIASED_QUALITY, 0, L"Segoe UI");
            auto old = SelectObject(dc, font);
            SIZE extent{};
            GetTextExtentPoint32W(dc, str.c_str(), int(str.size()), &extent);
            textWidth = std::max(textWidth, logical(extent.cx) + 6);
            SelectObject(dc, old);
            DeleteObject(font);
        }
        width = std::min(width - size - 18, textWidth);
        x = cx - (size + 18 + width) / 2;
        tx = x + size + 18;
        y = bottom - size - (std::max(size, lines) - size) / 2;
        top = bottom - lines - (std::max(size, lines) - lines) / 2;
    } else
        compact = false;
    if (compare) {
        size = std::max(
            0, std::min({int(r.right) - 44, top - 32, std::max(226, size)}));
        x = cx - size / 2;
        y = top - size - (lines ? 12 : 0);
        looks::bounds = {ox + px(x), oy + px(y), ox + px(x) + px(size),
                         oy + px(y) + px(size)};
    }
    if (size || lines) {
        int span = compact ? size + 18 + width : std::max(size, 320);
        if (!compact) {
            for (int i = 0; i < 2; i++) {
                if (i ? !artist : !title)
                    continue;
                auto& str = labelFor(i);
                auto font =
                    CreateFontW(-px(prefs[i ? ArtistSize : TitleSize]), 0, 0, 0,
                                i ? 400 : 600, 0, 0, 0, DEFAULT_CHARSET, 0, 0,
                                ANTIALIASED_QUALITY, 0, L"Segoe UI");
                auto old = SelectObject(dc, font);
                SIZE extent{};
                GetTextExtentPoint32W(dc, str.c_str(), int(str.size()),
                                      &extent);
                span = std::max(span, std::min(width, logical(extent.cx) + 10));
                SelectObject(dc, old);
                DeleteObject(font);
            }
        }
        int glassWidth = std::min(
            int(r.right) - 8,
            std::max(row.visible && row.showStyles ? 386 : 364, span + 44));
        playerGlass(dc, ox + px(cx),
                    oy + px(std::max(2, (size ? std::min(y, top) : top) - 20)),
                    oy + px(row.visible ? row.cy + 56 : bottom + 18),
                    px(glassWidth), dpi);
    }
    if (image && size >= 24) {
        x = ox + px(x);
        y = oy + px(y);
        size = px(size);
        BITMAPINFO info{};
        int n = std::min(size, 512);
        looks::cover.prepare(n, n, true);
        auto& poster = looks::cover.pixels(1);
        if (!poster.empty()) {
            info.bmiHeader = {sizeof(BITMAPINFOHEADER), n, -n, 1, 32, BI_RGB};
            int saved = SaveDC(dc);
            int diameter = size * prefs[Radius] / 50;
            HRGN clip = CreateRoundRectRgn(x, y, x + size + 1, y + size + 1,
                                           diameter, diameter);
            ExtSelectClipRgn(dc, clip, RGN_AND);
            DeleteObject(clip);
            StretchDIBits(dc, x, y, size, size, 0, 0, n, n, poster.data(),
                          &info, DIB_RGB_COLORS, SRCCOPY);
            RestoreDC(dc, saved);
        }
    }
    if (compare)
        looks::divider(dc, dpi);
    int saved = SaveDC(dc);
    SetBkMode(dc, TRANSPARENT);
    auto label = [&](const std::wstring& str, int fontSize, int height,
                     bool bold) {
        HFONT font = CreateFontW(-px(fontSize), 0, 0, 0, bold ? 600 : 400, 0, 0,
                                 0, DEFAULT_CHARSET, 0, 0, ANTIALIASED_QUALITY,
                                 0, L"Segoe UI");
        auto old = SelectObject(dc, font);
        RECT box{ox + px(tx), oy + px(top), ox + px(tx + width),
                 oy + px(top + height)};
        int flags = DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX | DT_VCENTER |
                    (compact ? DT_LEFT : DT_CENTER);
        COLORREF color = bold ? RGB(255, 255, 255) : RGB(214, 213, 224);
        if (prefs[Tint] == 1) {
            auto c = current[bold ? 0 : 1];
            color = RGB(int(135 + c.r * .47f), int(135 + c.g * .47f),
                        int(135 + c.b * .47f));
        }
        bool dark = prefs[Tint] == 2;
        if (dark)
            color = bold ? RGB(10, 9, 16) : RGB(35, 30, 45);
        RECT shadow = box;
        OffsetRect(&shadow, 0, 1);
        SetTextColor(dc, dark ? RGB(240, 240, 240) : RGB(10, 9, 14));
        DrawTextW(dc, str.c_str(), -1, &shadow, flags);
        SetTextColor(dc, color);
        DrawTextW(dc, str.c_str(), -1, &box, flags);
        SelectObject(dc, old);
        DeleteObject(font);
        top += height + 2;
    };
    if (title)
        label(labelFor(0), prefs[TitleSize], th, true);
    if (artist)
        label(labelFor(1), prefs[ArtistSize], ah, false);
    RestoreDC(dc, saved);
}
// Precompute the distance falloff and angular coordinates once per size.
struct Sample {
    float x, y, halo, rim, wash;
};
struct Canvas {
    int w = 0, h = 0;
    float mixThreshold = 0;
    std::vector<Sample> grid;
    std::vector<DWORD> pixels;
    BITMAPINFO info{};

    void resize(int width, int height) {
        float scale = std::min(1.f, 720.f / std::max({1, width, height}));
        w = std::max(1, int(width * scale));
        h = std::max(1, int(height * scale));
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
        grid.resize(w * h);
        pixels.resize(w * h);
        for (int j = 0; j < h; j++)
            for (int i = 0; i < w; i++) {
                float x = (i + .5f) / w * 2 - 1, y = (j + .5f) / h * 2 - 1;
                float dx = (1 - std::abs(x)) * w, dy = (1 - std::abs(y)) * h;
                float k = 50.f / (std::min(w, h) * opt.spread);
                float hx = std::exp(-9 * dx * k), hy = std::exp(-9 * dy * k);
                float edge = 3750.f / (std::min(w, h) * opt.thickness);
                float rx = std::exp(-edge * dx), ry = std::exp(-edge * dy);
                if (opt.notch && y < 0) {
                    float safe =
                        std::clamp((std::abs(x) - .09f) * 45.f, 0.f, 1.f);
                    ry *= safe;
                    hy *= safe;
                }
                float len = std::sqrt(x * x + y * y + .001f);
                grid[j * w + i] = {
                    x / len, y / len, hx + hy - hx * hy, rx + ry - rx * ry,
                    .035f +
                        .26f * std::exp(-2.6f * (x + .44f) * (x + .44f) -
                                        1.9f * (y - .68f) * (y - .68f)) +
                        .14f * std::exp(-3 * (x - .7f) * (x - .7f) -
                                        2 * (y + .6f) * (y + .6f))};
            }
    }

    void render(float t, float pulse) {
        if (opt.animation != 0)
            pulse = 0;
        if (opt.animation == 3)
            t = 0;
        mixThreshold = std::cos(opt.balance * .0314159265f);
        float phase = opt.animation == 2 ? 0 : t * .105f;
        float cs = std::cos(phase), sn = std::sin(phase);
        float sway = opt.animation == 2 ? 0 : .21f * std::sin(t * .31f);
        float gain = opt.brightness * .01f *
                     (.93f + .07f * std::cos(t * .57f) + pulse * .8f);
        bool picture = looks::useArt() && !playing.cover.empty();
        auto& p = current;
        float tint =
            automatic && !opt.custom && !playing.cover.empty() && !picture
                ? gain
                : 0;
        for (size_t i = 0; i < grid.size(); ++i) {
            auto [x, y, halo, rim, wash] = grid[i];
            float u = x * cs + y * sn, v = y * cs - x * sn;
            float wave = 2 * u * v;
            float a = std::clamp(.5f + .95f * (u * u - v * v), 0.f, 1.f);
            float b = .5f + .5f * v;
            float c = .5f + .5f * u;
            if (countColors() == 2) {
                a = 1;
                c = std::clamp(.5f + 1.25f * (u + mixThreshold), 0.f, 1.f);
                if (opt.balance == 100)
                    c = 0;
                if (opt.balance == 0)
                    c = 1;
            }
            if (countColors() == 1) {
                a = 1;
                c = 0;
            }
            float spot = std::max(0.f, wave + sway * u);
            float energy = .27f + .66f * spot * spot + .31f * b;
            float swell = halo * (1 - halo) * pulse * .68f;
            float intensity =
                gain * (halo * (.82f + pulse * .35f) + swell + rim * .58f) *
                energy;
            float shine =
                countColors() == 4 ? gain * rim * (12 + 62 * spot * spot) : 0;
            auto channel = [&](float l, float r, float top, float bottom,
                               int base) {
                float mix = a * (l + (r - l) * c) +
                            (1 - a) * (top + (bottom - top) * b);
                return DWORD(
                    std::min(255.f, base + mix * intensity + shine +
                                        tint * wash * (.78f * l + .22f * mix)));
            };
            pixels[i] = (channel(p[0].r, p[1].r, p[2].r, p[3].r, 5) << 16) |
                        (channel(p[0].g, p[1].g, p[2].g, p[3].g, 6) << 8) |
                        channel(p[0].b, p[1].b, p[2].b, p[3].b, 15);
        }
    }
    std::vector<DWORD> output;
    std::vector<int> columns;
    int sourceWidth = 0;
    std::vector<DWORD> glowRow;
    static void screenBlend(DWORD* dst,
                            const DWORD* src,
                            const DWORD* glow,
                            int length) {
        int i = 0;
#if defined(__SSE2__)
        // Four BGRA pixels at a time. For products through 255*255,
        // high16((product+1)*257) is exactly floor(product/255).
        auto zero = _mm_setzero_si128();
        auto blend = [](__m128i a, __m128i b) {
            auto product =
                _mm_mullo_epi16(_mm_sub_epi16(_mm_set1_epi16(255), a), b);
            auto extra = _mm_mulhi_epu16(
                _mm_add_epi16(product, _mm_set1_epi16(1)), _mm_set1_epi16(257));
            return _mm_add_epi16(a, extra);
        };
        for (; i + 4 <= length; i += 4) {
            auto a = _mm_loadu_si128((const __m128i*)(src + i));
            auto b = _mm_loadu_si128((const __m128i*)(glow + i));
            auto lo =
                blend(_mm_unpacklo_epi8(a, zero), _mm_unpacklo_epi8(b, zero));
            auto hi =
                blend(_mm_unpackhi_epi8(a, zero), _mm_unpackhi_epi8(b, zero));
            _mm_storeu_si128((__m128i*)(dst + i), _mm_packus_epi16(lo, hi));
        }
#endif
        for (; i < length; ++i) {
            auto screen = [&](int shift) {
                DWORD c = (src[i] >> shift) & 255;
                return (c + (255 - c) * ((glow[i] >> shift) & 255) / 255)
                       << shift;
            };
            dst[i] = screen(16) | screen(8) | screen(0);
        }
    }
    // Separable bilinear upscale. Expand each source scanline once and
    // interpolate between the two neighboring rows directly into the DIB.
    struct Tap {
        int left, right;
        DWORD weight;
    };
    static Tap sample(int i, int src, int dst) {
        int pos = std::clamp(int((i + .5) * src * 256 / dst - 128), 0,
                             (src - 1) * 256);
        return {pos >> 8, std::min((pos >> 8) + 1, src - 1), DWORD(pos & 255)};
    }
    std::vector<Tap> taps;
    int tapSource = 0;
    std::vector<DWORD> lines[2];
    void upscale(DWORD* dest,
                 int width,
                 int height,
                 const DWORD* src,
                 int sw,
                 int sh) {
        if (taps.size() != size_t(width) || tapSource != sw) {
            tapSource = sw;
            taps.resize(width);
            for (int x = 0; x < width; ++x)
                taps[x] = sample(x, sw, width);
            for (auto& line : lines)
                line.resize(width);
        }
        GdiFlush();
        int last = -1;
        for (int y = 0; y < height; ++y) {
            auto v = sample(y, sh, height);
            while (last < v.right) {
                ++last;
                const auto* row = src + last * sw;
                auto* out = lines[last & 1].data();
                for (int x = 0; x < width; ++x) {
                    auto t = taps[x];
                    out[x] = mixPixel(row[t.left], row[t.right], t.weight);
                }
            }
            const auto* a = lines[v.left & 1].data();
            const auto* b = lines[v.right & 1].data();
            for (int x = 0; x < width; ++x)
                dest[x] = mixPixel(a[x], b[x], v.weight);
            dest += width;
        }
    }
    void paint(HDC dc, RECT r, DWORD* dest = nullptr) {
        int aw = w, ah = h;
        auto bitmap = info;
        auto data = pixels.data();
        if (!looks::useArt() || playing.cover.empty()) {
            if (!looks::wallpaper.source.empty())
                looks::wallpaper = {};
            looks::releasePixels(output);
        }
        if (looks::useArt() && !playing.cover.empty() && r.right > 0 &&
            r.bottom > 0) {
            float ratio = std::min(1.f, 1920.f / std::max(r.right, r.bottom));
            aw = std::max(1, int(r.right * ratio));
            ah = std::max(1, int(r.bottom * ratio));
            looks::wallpaper.prepare(aw, ah, false);
            // Blend each half straight into the destination. The divider
            // moves without allocating a third full-size comparison image.
            auto& wall = looks::wallpaper;
            bool comparing = looks::active(0);
            if (comparing)
                wall.retain(looks::left, looks::right);
            const auto& image =
                comparing ? wall.get(looks::left, false) : wall.pixels(0);
            const auto& other =
                comparing ? wall.get(looks::right, false) : image;
            int cut = comparing ? MulDiv(aw, looks::split, looks::units) : aw;
            if (image.size() == size_t(aw * ah) &&
                other.size() == image.size()) {
                bool direct = dest && aw == r.right && ah == r.bottom;
                if (direct) {
                    looks::releasePixels(output);
                    GdiFlush();
                } else
                    output.resize(image.size());
                DWORD* result = direct ? dest : output.data();
                glowRow.resize(aw);
                if (columns.size() != size_t(aw) || sourceWidth != w) {
                    sourceWidth = w;
                    columns.resize(aw);
                    for (int x = 0; x < aw; ++x)
                        columns[x] = x * w / aw;
                }
                int lastRow = -1;
                for (int y = 0; y < ah; ++y) {
                    int sy = y * h / ah;
                    if (sy != lastRow) {
                        auto row = pixels.data() + sy * w;
                        for (int x = 0; x < aw; ++x)
                            glowRow[x] = row[columns[x]];
                        lastRow = sy;
                    }
                    screenBlend(result + y * aw, image.data() + y * aw,
                                glowRow.data(), cut);
                    if (cut < aw)
                        screenBlend(result + y * aw + cut,
                                    other.data() + y * aw + cut,
                                    glowRow.data() + cut, aw - cut);
                }
                if (direct)
                    return;
                data = output.data();
                bitmap.bmiHeader.biWidth = aw;
                bitmap.bmiHeader.biHeight = -ah;
            } else {
                aw = w;
                ah = h;
            }
        }
        if (dest && (aw != r.right || ah != r.bottom)) {
            upscale(dest, r.right, r.bottom, data, aw, ah);
            return;
        }
        StretchDIBits(dc, 0, 0, r.right, r.bottom, 0, 0, aw, ah, data, &bitmap,
                      DIB_RGB_COLORS, SRCCOPY);
    }
} canvas;

// MinGW only forward-declares IAudioMeterInformation. GetPeakValue is
// the first method after IUnknown in the Windows Core Audio interface.
struct PeakMeter : IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetPeakValue(float*) = 0;
};
constexpr IID meterId = {0xc02216f6,
                         0x8c67,
                         0x4b5b,
                         {0x9d, 0x00, 0xd0, 0x08, 0xe7, 0x3e, 0x00, 0x64}};
// Compare short bass-energy windows against a rolling baseline. A second,
// weaker broadband path catches snare attacks in tracks with little bass.
struct BeatDetector {
    float bass = 0, low = 0, full = 0, average = 0, previous = 0, envelope = 0;
    int samples = 0, cooldown = 0, hits = 0, windows = 0;
    void sample(float input, int rate) {
        bass += (input - bass) * (1005.f / (rate + 1005.f));
        low += bass * bass;
        full += input * input;
        if (++samples < rate / 100)
            return;
        float energy =
            std::sqrt(low / samples) + .18f * std::sqrt(full / samples);
        low = full = 0;
        samples = 0;
        if (cooldown)
            --cooldown;
        if (++windows > 6 && !cooldown && energy > .004f &&
            energy > average * 1.48f && energy > previous * 1.12f) {
            envelope =
                std::clamp((energy - average) / (.01f + average), .45f, 1.f);
            cooldown = 17;
            ++hits;
        }
        average += .042f * (energy - average);
        previous = energy;
    }
};

struct Rhythm {
    ComPtr<IAudioClient> client;
    ComPtr<IAudioCaptureClient> capture;
    BeatDetector detector;
    std::wstring endpoint;
    ULONGLONG next = 0;
    int rate = 0, channels = 0, bytes = 0;
    bool floating = false;
    void close() {
        if (client)
            client->Stop();
        capture.Reset();
        client.Reset();
        endpoint.clear();
        detector = {};
        next = 0;
    }
    ~Rhythm() { close(); }
    bool open(IMMDevice* device) {
        LPWSTR raw = nullptr;
        if (FAILED(device->GetId(&raw)))
            return false;
        std::wstring name(raw);
        CoTaskMemFree(raw);
        if (capture && name == endpoint)
            return true;
        close();
        if (FAILED(device->Activate(__uuidof(IAudioClient),
                                    CLSCTX_INPROC_SERVER, nullptr,
                                    (void**)client.GetAddressOf())))
            return false;
        WAVEFORMATEX* fmt = nullptr;
        if (FAILED(client->GetMixFormat(&fmt)))
            return false;
        int tag = fmt->wFormatTag;
        if (tag == WAVE_FORMAT_EXTENSIBLE && fmt->cbSize >= 22)
            tag = reinterpret_cast<WAVEFORMATEXTENSIBLE*>(fmt)->SubFormat.Data1;
        floating = tag == WAVE_FORMAT_IEEE_FLOAT;
        rate = fmt->nSamplesPerSec;
        channels = fmt->nChannels;
        bytes = fmt->wBitsPerSample / 8;
        bool valid = rate >= 8000 && channels > 0 &&
                     fmt->nBlockAlign == channels * bytes &&
                     ((floating && bytes == 4) ||
                      (tag == WAVE_FORMAT_PCM &&
                       (bytes == 2 || bytes == 3 || bytes == 4)));
        bool ok =
            valid && SUCCEEDED(client->Initialize(AUDCLNT_SHAREMODE_SHARED,
                                                  AUDCLNT_STREAMFLAGS_LOOPBACK,
                                                  2000000, 0, fmt, nullptr));
        CoTaskMemFree(fmt);
        if (!ok || FAILED(client->GetService(IID_PPV_ARGS(&capture))) ||
            FAILED(client->Start()))
            return false;
        endpoint = name;
        return true;
    }
    float read(const BYTE* p) const {
        if (floating) {
            float v;
            memcpy(&v, p, 4);
            return std::isfinite(v) ? std::clamp(v, -1.f, 1.f) : 0.f;
        }
        int32_t n = 0;
        memcpy(reinterpret_cast<BYTE*>(&n) + 4 - bytes, p, bytes);
        return n / 2147483648.f;
    }
    float poll() {
        auto now = GetTickCount64();
        if (now >= next) {
            ComPtr<IMMDeviceEnumerator> devices;
            ComPtr<IMMDevice> device;
            if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                        CLSCTX_INPROC_SERVER,
                                        IID_PPV_ARGS(&devices))) ||
                FAILED(devices->GetDefaultAudioEndpoint(eRender, eMultimedia,
                                                        &device)) ||
                !open(device.Get()))
                close();
            next = now + 4000;
        }
        detector.envelope *= .74f;
        if (!capture)
            return 0;
        for (int packet = 0; packet < 48; packet++) {
            BYTE* data = nullptr;
            UINT32 frames = 0;
            DWORD flags = 0;
            auto hr =
                capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr);
            if (hr == AUDCLNT_S_BUFFER_EMPTY)
                break;
            if (FAILED(hr)) {
                close();
                break;
            }
            for (UINT32 i = 0; i < frames; i++) {
                float v = 0;
                if (data && !(flags & AUDCLNT_BUFFERFLAGS_SILENT)) {
                    auto ptr = data + i * channels * bytes;
                    v = read(ptr);
                    if (channels > 1)
                        v = (v + read(ptr + bytes)) * .5f;
                }
                detector.sample(v, rate);
            }
            capture->ReleaseBuffer(frames);
        }
        return detector.envelope;
    }
};

struct Audio {
    Rhythm rhythm;
    float beat = 0;
    ComPtr<PeakMeter> meter;
    ULONGLONG refresh = 0;
    float level = 0;

    float poll() {
        beat = 0;
        if (!playing.active) {
            if (rhythm.client)
                rhythm.close();
            meter.Reset();
            refresh = 0;
            level = 0;
            return 0;
        }
        if (opt.animation != 0 || !opt.beat || !opt.response) {
            if (rhythm.client)
                rhythm.close();
            if (opt.animation != 0 || !opt.response)
                return 0;
        } else
            beat = rhythm.poll() * opt.beat * .01f;
        auto now = GetTickCount64();
        if (now >= refresh) {
            refresh = now + 5000;
            meter.Reset();
            IMMDeviceEnumerator* devices = nullptr;
            if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator),
                                           nullptr, CLSCTX_INPROC_SERVER,
                                           IID_PPV_ARGS(&devices)))) {
                IMMDevice* device = nullptr;
                if (SUCCEEDED(devices->GetDefaultAudioEndpoint(
                        eRender, eMultimedia, &device))) {
                    device->Activate(
                        meterId, CLSCTX_INPROC_SERVER, nullptr,
                        reinterpret_cast<void**>(meter.GetAddressOf()));
                    device->Release();
                }
                devices->Release();
            }
        }
        float peak = 0;
        if (meter && FAILED(meter->GetPeakValue(&peak)))
            peak = 0;
        float target = std::sqrt(std::clamp(peak, 0.f, 1.f));
        level += (target - level) * (target > level ? .7f : .16f);
        float base = rhythm.capture ? .32f : 1.f;
        return (level * base + beat * 1.65f) * opt.response * .01f;
    }
};
Audio* audio = nullptr;
BOOL CALLBACK collectDisplay(HMONITOR m, HDC, LPRECT, LPARAM data) {
    MONITORINFO info{sizeof(info)};
    if (GetMonitorInfoW(m, &info)) {
        auto& items = *reinterpret_cast<std::vector<RECT>*>(data);
        if (info.dwFlags & MONITORINFOF_PRIMARY)
            items.insert(items.begin(), info.rcMonitor);
        else
            items.push_back(info.rcMonitor);
    }
    return TRUE;
}
std::vector<RECT> displays() {
    std::vector<RECT> list;
    EnumDisplayMonitors(nullptr, nullptr, collectDisplay,
                        reinterpret_cast<LPARAM>(&list));
    return list;
}
void positionDisplay(HWND window) {
    auto list = displays();
    HWND host = GetParent(window);
    RECT area{}, old{};
    if (!GetClientRect(host, &area))
        return;
    // On the raised desktop Explorer can raise WorkerW above our child
    // after Show Desktop or a Spotlight refresh. Only move our own surface.
    HWND icons = FindWindowExW(host, nullptr, L"SHELLDLL_DefView", nullptr);
    HWND wall = FindWindowExW(host, nullptr, L"WorkerW", nullptr);
    if (icons && wall) {
        HWND first =
            FindWindowExW(host, icons, L"AfterglowWallpaperSurface", nullptr);
        bool obscured = FindWindowExW(host, wall, L"AfterglowWallpaperSurface",
                                      nullptr) == window;
        if (first != window || obscured)
            SetWindowPos(
                window, icons, 0, 0, 0, 0,
                SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    if (opt.display > 0 && opt.display <= int(list.size())) {
        area = list[opt.display - 1];
        OffsetRect(&area, -GetSystemMetrics(SM_XVIRTUALSCREEN),
                   -GetSystemMetrics(SM_YVIRTUALSCREEN));
    }
    GetWindowRect(window, &old);
    MapWindowPoints(nullptr, host, (POINT*)&old, 2);
    if (!EqualRect(&area, &old))
        SetWindowPos(window, nullptr, area.left, area.top,
                     area.right - area.left, area.bottom - area.top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
}

constexpr UINT trayMessage = WM_APP + 12;
HWND surface = nullptr;
NOTIFYICONDATAW icon{};
bool awake = false;
void updatePower() {
    bool want = opt.awake && playing.active;
    if (want != awake && SetThreadExecutionState(
                             ES_CONTINUOUS | (want ? ES_DISPLAY_REQUIRED : 0)))
        awake = want;
}

void popup(HWND owner) {
    dirty = true;
    HMENU menu = CreatePopupMenu();
    auto item = [](HMENU m, int id, PCWSTR text, bool checked = false) {
        AppendMenuW(m, MF_STRING | (checked ? MF_CHECKED : 0), id, text);
    };
    auto sub = [&](PCWSTR text) {
        HMENU child = CreatePopupMenu();
        AppendMenuW(menu, MF_POPUP, (UINT_PTR)child, text);
        return child;
    };
    auto sep = [&]() { AppendMenuW(menu, MF_SEPARATOR, 0, nullptr); };
    AppendMenuW(menu, MF_DISABLED, 0, L"Afterglow Wallpaper");
    sep();
    item(menu, 1, L"Match album art", automatic && !opt.custom);
    item(menu, 2, L"Use custom colors", opt.custom);
    item(menu, 3, L"Choose primary color...");
    item(menu, 4, L"Choose secondary color...");
    auto gradient = sub(L"Gradient");
    item(gradient, 11, L"One color", countColors() == 1);
    item(gradient, 12, L"Two colors", countColors() == 2);
    item(gradient, 14, L"Four colors from art or preset", countColors() == 4);
    auto motion = sub(L"Animation");
    PCWSTR modes[] = {L"Music sync", L"Drift", L"Idle breathing", L"Still"};
    for (int i = 0; i < 4; i++)
        item(motion, 20 + i, modes[i], opt.animation == i);
    struct Range {
        PCWSTR name;
        int* field;
        int start, step;
    };
    Range ranges[] = {{L"Primary share", &opt.balance, 0, 10},
                      {L"Primary brightness", &opt.levels[0], 0, 10},
                      {L"Secondary brightness", &opt.levels[1], 0, 10},
                      {L"Edge thickness", &opt.thickness, 25, 25},
                      {L"Glow width", &opt.spread, 30, 10},
                      {L"Brightness", &opt.brightness, 0, 10}};
    for (int i = 0; i < 6; i++) {
        auto& r = ranges[i];
        auto child = sub(r.name);
        int max = i == 3 ? 300 : i == 4 ? 200 : 100;
        for (int j = 0; r.start + r.step * j <= max; j++) {
            int v = r.start + r.step * j;
            item(child, 100 + i * 20 + j, (std::to_wstring(v) + L"%").c_str(),
                 *r.field == v);
        }
    }
    sep();
    auto screens = sub(L"Display");
    item(screens, 300, L"Span desktop", opt.display == 0);
    int number = 0;
    for (auto r : displays()) {
        ++number;
        auto text = std::to_wstring(number) + L"   " +
                    std::to_wstring(r.right - r.left) + L" x " +
                    std::to_wstring(r.bottom - r.top) +
                    (number == 1 ? L"   Primary" : L"");
        item(screens, 300 + number, text.c_str(), opt.display == number);
    }
    item(menu, 5, L"Camera notch clearance", opt.notch);
    item(menu, 6, L"Now Playing", showSong);
    item(menu, 15, L"Playback controls", transport::enabled);

    item(menu, 7, L"Keep display awake during playback", opt.awake);
    sep();

    item(menu, 10, L"Quit Afterglow");
    POINT point{};
    GetCursorPos(&point);
    SetForegroundWindow(owner);
    int id = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON, point.x,
                            point.y, 0, owner, nullptr);
    DestroyMenu(menu);
    dirty = true;
    PostMessageW(owner, WM_NULL, 0, 0);
    if (!id)
        return;
    if (id == 1) {
        automatic = !automatic || opt.custom;
        opt.custom = false;
    }
    if (id == 2)
        opt.custom = !opt.custom;
    if (id == 3 || id == 4) {
        static COLORREF saved[16]{};
        CHOOSECOLORW choice{sizeof(choice)};
        choice.hwndOwner = owner;
        choice.rgbResult = opt.customColors[id - 3];
        choice.lpCustColors = saved;
        choice.Flags = CC_FULLOPEN | CC_RGBINIT;
        if (ChooseColorW(&choice)) {
            opt.customColors[id - 3] = choice.rgbResult;
            opt.custom = true;
            if (id == 4)
                opt.gradient = 2;
        }
    }
    if (id == 5)
        opt.notch = !opt.notch;
    if (id == 6)
        showSong = !showSong;
    if (id == 15)
        transport::enabled = !transport::enabled;

    if (id == 7)
        opt.awake = !opt.awake;

    if (id == 10) {
        PostMessageW(surface, WM_CLOSE, 0, 0);
        return;
    }
    if (id == 11 || id == 12 || id == 14) {
        opt.gradient = id - 10;
        if (id == 14)
            opt.custom = false;
    }
    if (id >= 20 && id <= 23)
        opt.animation = id - 20;
    if (id >= 100 && id < 220) {
        auto& range = ranges[(id - 100) / 20];
        *range.field = range.start + (id % 20) * range.step;
        if (id < 160 && opt.gradient == 4)
            opt.gradient = 2;
    }
    if (id >= 300) {
        opt.display = id - 300;
        positionDisplay(surface);
    }
    RECT area{};
    GetClientRect(surface, &area);
    canvas.resize(area.right, area.bottom);
}

namespace panel {
using namespace Gdiplus;
constexpr int width = 408, height = 646, styleHeight = 368;
bool compactStyles() {
    return looks::page && !card::page;
}
int pageHeight() {
    return compactStyles() ? styleHeight : height;
}
void place(HWND hwnd);
HWND handle = nullptr;
ULONG_PTR token = 0;
float scale = 1;
HWND inputs[2]{};
HFONT editFont = nullptr;
card::Track editing;
void endEdit(HWND hwnd, bool apply) {
    dirty = true;
    if (!inputs[0])
        return;
    if (apply && editing == card::track()) {
        for (int i = 0; i < 2; i++) {
            wchar_t buf[513]{};
            GetWindowTextW(inputs[i], buf, 513);
            card::caption[i] = buf;
        }
        card::edited = editing;
        card::overridden = true;
        showSong = true;
    }
    for (auto& input : inputs) {
        DestroyWindow(input);
        input = nullptr;
    }
    if (editFont)
        DeleteObject(editFont);
    editFont = nullptr;
    editing = {};
    SetFocus(hwnd);
    InvalidateRect(hwnd, nullptr, FALSE);
}
void editText(HWND hwnd) {
    if (inputs[0])
        return;
    editing = card::track();
    editFont = CreateFontW(-int(17 * scale), 0, 0, 0, 400, 0, 0, 0,
                           DEFAULT_CHARSET, 0, 0, 0, 0, L"Segoe UI");
    for (int i = 0; i < 2; i++) {
        inputs[i] = CreateWindowExW(
            WS_EX_CLIENTEDGE, L"EDIT", card::labelFor(i).c_str(),
            WS_VISIBLE | WS_CHILD | WS_TABSTOP | ES_AUTOHSCROLL,
            int(26 * scale), int((176 + 96 * i) * scale), int(356 * scale),
            int(36 * scale), hwnd, nullptr, (HINSTANCE)&__ImageBase, nullptr);
        SendMessageW(inputs[i], WM_SETFONT, (WPARAM)editFont, TRUE);
        SendMessageW(inputs[i], EM_SETLIMITTEXT, 512, 0);
    }
    SetFocus(inputs[0]);
    SendMessageW(inputs[0], EM_SETSEL, 0, -1);
}

int drag = -1;
bool glass = false;
HINSTANCE module = nullptr;
constexpr wchar_t className[] = L"AfterglowGlassPanel";
constexpr int center[] = {110, 298};
constexpr int wheelY = 210, radius = 72;
struct Slider {
    int x, y, w, lo, hi;
    int* value;
};
Slider sliders[] = {{38, 304, 144, 0, 100, &opt.levels[0]},
                    {226, 304, 144, 0, 100, &opt.levels[1]},
                    {26, 364, 356, 0, 100, &opt.balance},
                    {26, 479, 356, 10, 300, &opt.thickness},
                    {26, 528, 356, 30, 200, &opt.spread},
                    {26, 577, 356, 0, 100, &opt.beat}};

COLORREF wheel(float dx, float dy) {
    float hue = std::atan2(dy, dx) * .954929659f;
    if (hue < 0)
        hue += 6;
    float sat = std::min(1.f, std::hypot(dx, dy) / radius);
    auto component = [&](float shift) {
        float k = std::fmod(hue + shift, 6.f);
        return int(255 * (1 - sat * std::clamp(std::min(k, 4 - k), 0.f, 1.f)) +
                   .5f);
    };
    return RGB(component(5), component(3), component(1));
}
PointF marker(COLORREF rgb) {
    float r = GetRValue(rgb), g = GetGValue(rgb), b = GetBValue(rgb);
    float top = std::max({r, g, b}), d = top - std::min({r, g, b});
    if (!d)
        return {0, 0};
    float hue = top == r   ? (g - b) / d
                : top == g ? 2 + (b - r) / d
                           : 4 + (r - g) / d;
    float angle = hue * 1.04719755f;
    return {radius * d / top * std::cos(angle),
            radius * d / top * std::sin(angle)};
}
Color colorOf(COLORREF c) {
    return Color(255, GetRValue(c), GetGValue(c), GetBValue(c));
}
std::vector<DWORD> spectrum;
void drawWheel(Graphics& g, int cx, COLORREF rgb) {
    constexpr int size = radius * 2;
    if (spectrum.empty()) {
        spectrum.resize(size * size);
        for (int j = 0; j < size; j++)
            for (int i = 0; i < size; i++) {
                float x = i + .5f - radius, y = j + .5f - radius;
                auto c = colorOf(wheel(x, y));
                BYTE alpha =
                    BYTE(255 *
                         std::clamp(radius + .5f - std::hypot(x, y), 0.f, 1.f));
                spectrum[j * size + i] =
                    Color(alpha, c.GetR(), c.GetG(), c.GetB()).GetValue();
            }
    }
    Bitmap disk(size, size, size * 4, PixelFormat32bppARGB,
                (BYTE*)spectrum.data());
    g.DrawImage(&disk, cx - radius, wheelY - radius, size, size);
    auto m = marker(rgb);
    float x = cx + m.X, y = wheelY + m.Y;
    Pen shadow(Color(125, 10, 12, 22), 5), white(Color(255, 255, 255), 3);
    SolidBrush selected(colorOf(rgb));
    g.FillEllipse(&selected, x - 8, y - 8, 16.f, 16.f);
    g.DrawEllipse(&shadow, x - 8, y - 8, 16.f, 16.f);
    g.DrawEllipse(&white, x - 8, y - 8, 16.f, 16.f);
}

void render(DWORD* data, int w, int h, bool translucent) {
    Bitmap bitmap(w, h, w * 4, PixelFormat32bppPARGB, (BYTE*)data);
    Graphics g(&bitmap);
    g.ScaleTransform(w / float(width), h / float(pageHeight()));
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    g.Clear(Color(translucent ? 161 : 255, 16, 18, 28));
    LinearGradientBrush wash(Point(0, 0), Point(width, height),
                             Color(104, 65, 62, 104), Color(20, 37, 61, 85));
    g.FillRectangle(&wash, 0, 0, width, height);
    // Diffuse color behind the controls, also visible on systems without
    // acrylic.
    for (int i = 0; i < 2; i++) {
        auto c = current[i];
        GraphicsPath path;
        path.AddEllipse(center[i] - 195, 18, 390, 390);
        PathGradientBrush haze(&path);
        haze.SetCenterColor(Color(68, BYTE(c.r), BYTE(c.g), BYTE(c.b)));
        Color clear(0, BYTE(c.r), BYTE(c.g), BYTE(c.b));
        int count = 1;
        haze.SetSurroundColors(&clear, &count);
        g.FillPath(&haze, &path);
    }
    constexpr ARGB white = 0xfff8f8ff, muted = 0xffbdc0d2, accent = 0xffb4a5ff;
    auto text = [&](std::wstring value, int x, int y, int length, int size,
                    ARGB color = 0xfff8f8ff, int align = 0, bool bold = false) {
        Font font(L"Segoe UI", float(size),
                  bold ? FontStyleBold : FontStyleRegular, UnitPixel);
        SolidBrush paint{Color(color)};
        StringFormat format;
        format.SetAlignment(StringAlignment(align));
        format.SetLineAlignment(StringAlignmentCenter);
        format.SetFormatFlags(StringFormatFlagsNoWrap);
        g.DrawString(value.c_str(), -1, &font,
                     RectF(float(x), float(y), float(length), 26), &format,
                     &paint);
    };
    auto bar = [&](int x, int y, int w, int h, ARGB color) {
        Pen pen{Color(color), float(h)};
        pen.SetLineCap(LineCapRound, LineCapRound, DashCapFlat);
        g.DrawLine(&pen, x + h / 2, y, x + w - h / 2, y);
    };
    auto dot = [&](int x, int y, int r, ARGB color) {
        SolidBrush fill{Color(color)};
        g.FillEllipse(&fill, x - r, y - r, r * 2, r * 2);
    };
    Pen divider(Color(38, 255, 255, 255));
    if (compactStyles()) {
        using namespace looks;
        auto capsule = [&](int x, int y, int len, int thick, ARGB color) {
            if (len >= thick)
                bar(x, y, len, thick, color);
        };
        auto toggle = [&](int x, int y, bool on) {
            bar(x, y, 35, 20, on ? 0xff8172ed : 0x42ffffff);
            dot(x + (on ? 25 : 10), y, 8, white);
        };
        bar(17, 32, 312, 36, 0x66060510);
        bar(20 + 153 * target, 32, 153, 30, 0x49ffffff);
        text(L"Wallpaper", 20, 18, 153, 14, target ? muted : white, 1, true);
        text(L"Cover poster", 173, 18, 153, 14, target ? white : muted, 1,
             true);
        dot(373, 32, 15, 0x21ffffff);
        Pen cross(Color(230, 233, 246), 1.6f);
        g.DrawLine(&cross, 369, 28, 377, 36);
        g.DrawLine(&cross, 377, 28, 369, 36);
        text(target ? L"Show cover" : L"Album artwork", 18, 60, 144, 14, white,
             0, true);
        toggle(159, 73,
               target ? (showSong && card::prefs[card::Cover]) : backdrop);
        text(L"Compare", 246, 60, 98, 14, white, 0, true);
        toggle(353, 73, compare);
        static Layer samples[2];
        auto& sample = samples[target];
        sample.prepare(68, 58, target != 0, true);
        for (int i = 0; i < 5; i++) {
            int x = 20 + 75 * i;
            bool chosen =
                compare ? (editRight ? right : left) == i : style[target] == i;
            GraphicsPath path;
            path.AddArc(x, 99, 22, 22, 180, 90);
            path.AddArc(x + 46, 99, 22, 22, 270, 90);
            path.AddArc(x + 46, 135, 22, 22, 0, 90);
            path.AddArc(x, 135, 22, 22, 90, 90);
            path.CloseFigure();
            auto saved = g.Save();
            g.SetClip(&path);
            auto& src = sample.get(i, target != 0);
            if (!src.empty()) {
                Bitmap thumb(68, 58, 68 * 4, PixelFormat32bppRGB,
                             (BYTE*)src.data());
                g.DrawImage(&thumb, x, 99, 68, 58);
            } else {
                LinearGradientBrush fill(Point(x, 99), Point(x + 68, 157),
                                         Color(255, 93, 82, 152),
                                         Color(255, 31, 32, 46));
                g.FillPath(&fill, &path);
                text(L"♪", x, 114, 68, 20, muted, 1);
            }
            g.Restore(saved);
            Pen outline(Color(chosen ? 0xfff1edff : 0x40ffffff),
                        chosen ? 2.5f : 1.f);
            g.DrawPath(&outline, &path);
            if (compare && (i == left || i == right)) {
                dot(x + 13, 112, 10, i == left ? 0xff6650ce : 0xff136e79);
                text(i == left ? L"L" : L"R", x + 3, 98, 20, 11, white, 1,
                     true);
            } else if (chosen) {
                dot(x + 54, 112, 9, white);
                Pen tick(Color(255, 54, 43, 90), 2.f);
                g.DrawLine(&tick, x + 50, 112, x + 53, 115);
                g.DrawLine(&tick, x + 53, 115, x + 58, 109);
            }
            text(names[i], x - 4, 158, 76, 12, chosen ? white : muted, 1,
                 chosen);
        }
        for (int i = 0; i < 2; i++) {
            int y = 207 + i * 36,
                value = i ? density[target] : strength[target];
            text(i ? L"Density" : L"Intensity", 18, y - 14, 86, 14, white, 0,
                 true);
            bar(108, y, 226, 5, 0x35ffffff);
            capsule(108, y, 226 * value / 100, 5, 0xffbaafff);
            dot(108 + 226 * value / 100, y, 7, white);
            text(std::to_wstring(value) + L"%", 338, y - 14, 52, 13, muted, 2);
        }
        g.DrawLine(&divider, 20, 266, 388, 266);
        if (compare) {
            bar(18, 291, 372, 34, 0x60050510);
            bar(editRight ? 204 : 21, 291, 183, 28, 0x42ffffff);
            text(std::wstring(L"Left   ·   ") + names[left], 21, 277, 183, 13,
                 editRight ? muted : white, 1, true);
            text(std::wstring(L"Right   ·   ") + names[right], 204, 277, 183,
                 13, editRight ? white : muted, 1, true);
            text(L"Cancel", 14, 326, 82, 14, muted, 1);
            for (int i = 0; i < 2; i++) {
                bar(107 + i * 145, 339, 138, 34, i ? 0xff35747c : 0xff6555b8);
                text(i ? L"Keep right" : L"Keep left", 107 + i * 145, 325, 138,
                     14, white, 1, true);
            }
        } else {
            text(playing.cover.empty()
                     ? L"Play a track with cover art to preview styles."
                 : style[target] == 0
                     ? L"Choose a texture to adjust its intensity and density."
                     : L"Changes appear live on your desktop.",
                 12, 277, 384, 13, muted, 1);
            text(L"‹   Lighting", 18, 325, 120, 14, white, 0, true);
            bar(265, 338, 123, 35, 0xffe7e2ff);
            text(L"Done", 265, 324, 123, 14, 0xff211c36, 1, true);
        }
        return;
    }
    for (int i = 0; i < 5; i++) {
        int lengths[] = {9, 19, 28, 15, 7};
        Pen line(Color(i < 3 ? 0xffb6a2ff : 0xff8ddafa), 3.6f);
        line.SetLineCap(LineCapRound, LineCapRound, DashCapFlat);
        g.DrawLine(&line, 28 + i * 6, 33 - lengths[i] / 2, 28 + i * 6,
                   33 + lengths[i] / 2);
    }
    text(L"Afterglow", 62, 19, 180, 21, white, 0, true);
    dot(366, 33, 14, 0x1fffffff);
    Pen cross(Color(230, 233, 246), 1.6f);
    g.DrawLine(&cross, 362, 29, 370, 37);
    g.DrawLine(&cross, 370, 29, 362, 37);
    g.DrawLine(&divider, 24, 63, 384, 63);
    if (inputs[0]) {
        text(L"Edit track details", 24, 78, 360, 21, white, 0, true);
        text(L"Song title", 24, 141, 350, 15, muted);
        text(L"Artist", 24, 237, 350, 15, muted);
        text(L"Only this wallpaper changes. Edits clear when", 24, 327, 365, 14,
             muted);
        text(L"the track changes. Blank fields use the original.", 24, 349, 365,
             14, muted);
        bar(24, 420, 172, 38, 0x35ffffff);
        bar(210, 420, 172, 38, 0xff7161cf);
        text(L"Cancel", 24, 406, 172, 15, white, 1, true);
        text(L"Apply", 210, 406, 172, 15, white, 1, true);
        text(L"Restore original text", 24, 466, 360, 15, accent, 1, true);
        return;
    }
    if (card::page) {
        using namespace card;
        text(L"Now Playing", 24, 73, 167, 20, white, 0, true);
        text(L"Edit text", 196, 73, 113, 15, accent, 1, true);
        bar(337, 87, 44, 24, showSong ? 0xff8671f5 : 0x50ffffff);
        dot(showSong ? 369 : 349, 87, 9, white);
        bar(24, 135, 360, 40, 0x69050512);
        for (int i = 0; i < 2; i++) {
            if (prefs[Compact] == i)
                bar(28 + 176 * i, 135, 176, 32, 0xff7161cf);
            text(i ? L"Side by side" : L"Stacked", 28 + 176 * i, 121, 176, 15,
                 white, 1, true);
        }
        PCWSTR choices[] = {L"Album cover", L"Song title", L"Artist",
                            L"Show on pause"};
        for (int i = 0; i < 4; i++) {
            int x = 24 + i % 2 * 184, y = 185 + i / 2 * 40;
            text(choices[i], x, y - 14, 133, 14);
            bar(x + 132, y, 38, 22, prefs[i] ? 0xff8671f5 : 0x50ffffff);
            dot(x + 132 + (prefs[i] ? 27 : 11), y, 8, white);
        }
        g.DrawLine(&divider, 24, 252, 384, 252);
        PCWSTR labels[] = {L"Cover size", L"Corner radius", L"Title size",
                           L"Artist size", L"Space above controls"};
        for (int i = 0; i < 5; i++) {
            int k = card::Size + i, y = 294 + i * 50;
            auto f = fields[k];
            int pos = 356 * (prefs[k] - f.lo) / (f.hi - f.lo);
            text(labels[i], 24, y - 37, 265, 14);
            text(std::to_wstring(prefs[k]) + (k == Radius ? L"%" : L" px"), 270,
                 y - 37, 114, 14, accent, 2);
            bar(26, y, 356, 5, 0x40ffffff);
            if (pos > 5)
                bar(26, y, pos, 5, 0xffac99ff);
            dot(26 + pos, y, 7, white);
        }
        text(L"Text color", 24, 509, 260, 14);
        bar(24, 559, 360, 38, 0x69050512);
        PCWSTR tints[] = {L"Light", L"Album", L"Dark"};
        for (int i = 0; i < 3; i++) {
            if (prefs[Tint] == i)
                bar(28 + 117 * i, 559, 117, 30, 0xff7161cf);
            text(tints[i], 28 + 117 * i, 545, 117, 14, white, 1, true);
        }
        g.DrawLine(&divider, 24, 601, 384, 601);
        text(L"‹  Lighting", 24, 610, 140, 15, accent, 0, true);
        text(L"Reset", 167, 610, 75, 14, muted, 1);
        text(L"Cover styles  ›", 244, 610, 140, 14, accent, 2, true);
        return;
    }
    text(L"Match album colors", 24, 73, 260, 16, white, 0, true);
    bool match = automatic && !opt.custom;
    bar(337, 86, 44, 24, match ? 0xff8671f5 : 0x50ffffff);
    dot(match ? 369 : 349, 86, 9, white);
    for (int i = 0; i < 2; i++) {
        int cx = center[i];
        COLORREF c = opt.customColors[i];
        if (!opt.custom) {
            auto rgb = automatic && !playing.cover.empty()
                           ? playing.palette[i]
                           : colors[opt.palette][i];
            c = RGB(int(rgb.r), int(rgb.g), int(rgb.b));
        }
        text(i ? L"Secondary" : L"Primary", cx - 78, 104, 104, 14, white, 0,
             true);
        text(std::to_wstring(opt.levels[i]) + L"%", cx + 20, 104, 58, 13, muted,
             2);
        drawWheel(g, cx, c);
    }
    text(L"Color balance", 24, 325, 175, 14);
    text(std::to_wstring(opt.balance) + L"%   /   " +
             std::to_wstring(100 - opt.balance) + L"%",
         217, 325, 167, 14, accent, 2);
    bar(24, 412, 360, 38, 0x59030510);
    PCWSTR modes[] = {L"Beats", L"Drift", L"Idle", L"Still"};
    for (int i = 0; i < 4; i++) {
        if (i == opt.animation)
            bar(28 + 88 * i, 412, 88, 30, 0xff7161cf);
        text(modes[i], 28 + i * 88, 398, 88, 14,
             i == opt.animation ? white : muted, 1, true);
    }
    PCWSTR names[] = {L"Edge thickness", L"Glow width", L"Beat intensity"};
    for (int i = 0; i < 3; i++) {
        int y = 441 + i * 49;
        text(names[i], 24, y, 210, 14);
        text(std::to_wstring(*sliders[3 + i].value) + L"%", 261, y, 123, 14,
             accent, 2);
    }
    for (int i = 0; i < 7; i++) {
        float beat = audio ? audio->beat : 0;
        int heightPx = 3 + int(beat * (20 - std::abs(i - 3) * 4));
        bar(141 + i * 5, 552, 3, 2, 0xff9884f8);
        Pen pen(Color(0xffac9aff), 2.7f);
        g.DrawLine(&pen, 142 + i * 5, 552 - heightPx / 2, 142 + i * 5,
                   553 + heightPx / 2);
    }
    for (int i = 0; i < 6; i++) {
        auto s = sliders[i];
        int pos = s.w * (*s.value - s.lo) / (s.hi - s.lo);
        bar(s.x, s.y, s.w, 5, 0x40ffffff);
        if (i == 2) {
            LinearGradientBrush gradient(
                Point(s.x, s.y), Point(s.x + s.w, s.y),
                colorOf(opt.custom ? opt.customColors[0]
                                   : RGB(int(current[0].r), int(current[0].g),
                                         int(current[0].b))),
                colorOf(opt.custom ? opt.customColors[1]
                                   : RGB(int(current[1].r), int(current[1].g),
                                         int(current[1].b))));
            g.FillRectangle(&gradient, s.x, s.y - 3, s.w, 6);
        } else if (pos > 5)
            bar(s.x, s.y, pos, 5, 0xffac99ff);
        dot(s.x + pos, s.y + 1, 9, 0x50000000);
        dot(s.x + pos, s.y, 7, white);
    }
    g.DrawLine(&divider, 24, 601, 384, 601);
    text(L"Player   ›", 24, 610, 102, 15, accent, 0, true);
    text(L"Styles   ›", 130, 610, 115, 15, accent, 1, true);
    text(L"More settings   ›", 246, 610, 138, 14, muted, 2, true);
}
void adjust(int x, int y) {
    if (drag < 0)
        return;
    if (drag >= 9 && drag <= 13) {
        int k = card::Size + drag - 9;
        auto f = card::fields[k];
        card::prefs[k] =
            f.lo + int(std::round(std::clamp((x - 26) / 356.f, 0.f, 1.f) *
                                  (f.hi - f.lo)));
        return;
    }
    if (drag == 14 || drag == 15) {
        (drag == 14 ? looks::strength : looks::density)[looks::target] =
            std::clamp((x - 108) * 100 / 226, 0, 100);
        return;
    }
    if (drag < 2 && !opt.custom) {
        for (int i = 0; i < 2; i++) {
            auto c = automatic && !playing.cover.empty()
                         ? playing.palette[i]
                         : colors[opt.palette][i];
            opt.customColors[i] = RGB(int(c.r), int(c.g), int(c.b));
        }
        opt.custom = true;
    }
    if (drag < 2) {
        opt.customColors[drag] =
            wheel(float(x - center[drag]), float(y - wheelY));
        if (drag == 1)
            opt.gradient = 2;
    } else {
        auto s = sliders[drag - 2];
        *s.value =
            s.lo + int(std::round(std::clamp((x - s.x) / float(s.w), 0.f, 1.f) *
                                  (s.hi - s.lo)));
        if (drag == 3 || drag == 4 || (drag == 2 && opt.gradient == 4))
            opt.gradient = 2;
        if (drag == 5 || drag == 6)
            canvas.resize(canvas.w, canvas.h);
        if (drag == 7) {
            opt.animation = 0;
            if (!opt.response)
                opt.response = 70;
        }
    }
}
LRESULT CALLBACK proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == WM_LBUTTONDOWN || msg == WM_LBUTTONUP ||
        (msg == WM_MOUSEMOVE && drag >= 0) || msg == WM_KEYDOWN ||
        msg == WM_CLOSE || msg == WM_COMMAND)
        dirty = true;
    int x = int(short(LOWORD(lp)) / scale), y = int(short(HIWORD(lp)) / scale);
    switch (msg) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT paint{};
            HDC dc = BeginPaint(hwnd, &paint);
            RECT r{};
            GetClientRect(hwnd, &r);
            int w = r.right, h = r.bottom;
            if (w > 0 && h > 0) {
                BITMAPINFO info{};
                info.bmiHeader = {
                    sizeof(BITMAPINFOHEADER), w, -h, 1, 32, BI_RGB};
                void* pixels = nullptr;
                auto dib = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &pixels,
                                            nullptr, 0);
                if (dib) {
                    HDC mem = CreateCompatibleDC(dc);
                    auto old = SelectObject(mem, dib);
                    render((DWORD*)pixels, w, h, glass);
                    BitBlt(dc, 0, 0, w, h, mem, 0, 0, SRCCOPY);
                    SelectObject(mem, old);
                    DeleteDC(mem);
                    DeleteObject(dib);
                }
            }
            EndPaint(hwnd, &paint);
            return 0;
        }
        case WM_LBUTTONDOWN:
            if (compactStyles()) {
                using namespace looks;
                if (y < 10 || (y < 54 && x >= 330 && x <= 343)) {
                    SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
                    return 0;
                }
                if (y < 54) {
                    if (x > 343) {
                        ShowWindow(hwnd, SW_HIDE);
                    } else if (x < 330)
                        select(x >= 173);
                } else if (y < 93) {
                    if (x < 208) {
                        finish(-1);
                        if (target) {
                            card::prefs[card::Cover] =
                                !(showSong && card::prefs[card::Cover]);
                            showSong = true;
                        } else
                            backdrop = !backdrop;
                    } else if (compare)
                        finish(-1);
                    else
                        begin();
                } else if (y < 186 && x >= 17 && x < 392) {
                    int id = (x - 17) / 75;
                    if (!compare)
                        finish(id);
                    else {
                        int& side = editRight ? right : left;
                        int& other = editRight ? left : right;
                        if (other == id)
                            other = side;
                        side = id;
                    }
                } else if (y >= 189 && y < 262 && x >= 96 && x < 348) {
                    drag = y < 225 ? 14 : 15;
                    SetCapture(hwnd);
                    adjust(x, y);
                } else if (y >= 270 && y <= 310 && compare)
                    editRight = x >= 204;
                else if (y >= 316) {
                    if (compare)
                        finish(x < 101 ? -1 : x < 249 ? left : right);
                    else if (x < 150) {
                        page = false;
                        place(hwnd);
                    } else if (x >= 250)
                        ShowWindow(hwnd, SW_HIDE);
                }
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            if (y < 63) {
                if (x > 340) {
                    endEdit(hwnd, false);
                    ShowWindow(hwnd, SW_HIDE);
                } else
                    SendMessageW(hwnd, WM_NCLBUTTONDOWN, HTCAPTION, 0);
                return 0;
            }
            if (card::page) {
                using namespace card;
                if (inputs[0]) {
                    if (y >= 394 && y <= 446)
                        endEdit(hwnd, x >= 204);
                    else if (y >= 459 && y <= 501) {
                        clearText();
                        endEdit(hwnd, false);
                    }
                    return 0;
                }
                if (y < 109 && x >= 190 && x <= 315)
                    editText(hwnd);
                else if (y < 109)
                    showSong = !showSong;
                else if (y < 160) {
                    prefs[Compact] = x >= 204;
                    showSong = true;
                } else if (y < 246) {
                    prefs[(x >= 204) + 2 * (y >= 205)] ^= 1;
                    showSong = true;
                } else if (y >= 539 && y <= 580) {
                    prefs[Tint] = std::clamp((x - 28) / 117, 0, 2);
                    showSong = true;
                } else if (y > 601) {
                    if (x < 155)
                        page = false;
                    else if (x < 244) {
                        prefs = Settings{};
                        showSong = true;
                    } else {
                        page = false;
                        looks::page = true;
                        looks::select(1);
                        place(hwnd);
                    }
                } else {
                    for (int i = 0; i < 5; i++)
                        if (std::abs(y - 294 - i * 50) <= 15) {
                            drag = 9 + i;
                            showSong = true;
                            SetCapture(hwnd);
                            adjust(x, y);
                        }
                }
                if (drag < 0)
                    card::save();
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            if (y < 104) {
                automatic = !automatic || opt.custom;
                opt.custom = false;
            } else if (y > 601) {
                if (x >= 246)
                    popup(hwnd);
                else if (x >= 120) {
                    looks::page = true;
                    place(hwnd);
                } else
                    card::page = true;
            } else if (y >= 390 && y <= 433 && x >= 28 && x < 380) {
                opt.animation = (x - 28) / 88;
            } else {
                drag = -1;
                for (int i = 0; i < 2; i++)
                    if (std::hypot(x - center[i], y - wheelY) <= radius + 8)
                        drag = i;
                for (int i = 0; i < 6; i++) {
                    auto s = sliders[i];
                    if (x >= s.x - 12 && x <= s.x + s.w + 12 &&
                        std::abs(y - s.y) <= 13)
                        drag = i + 2;
                }
                if (drag >= 0) {
                    SetCapture(hwnd);
                    adjust(x, y);
                }
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_MOUSEMOVE:
            if (drag >= 0) {
                adjust(x, y);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP:
            if (drag >= 9 && drag <= 13)
                card::save();
            drag = -1;
            if (GetCapture() == hwnd)
                ReleaseCapture();
            return 0;
        case WM_CAPTURECHANGED:
            drag = -1;
            return 0;
        case WM_KEYDOWN:
            if (wp == VK_ESCAPE || wp == 'S') {
                ShowWindow(hwnd, SW_HIDE);
            }
            return 0;
        case WM_CLOSE:
            endEdit(hwnd, false);
            ShowWindow(hwnd, SW_HIDE);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
void open(HWND owner) {
    if (!handle) {
        GdiplusStartupInput options;
        if (!token && GdiplusStartup(&token, &options, nullptr) != Ok) {
            popup(owner);
            return;
        }
        module = (HINSTANCE)&__ImageBase;
        WNDCLASSW wc{};
        wc.hInstance = module;
        wc.lpfnWndProc = proc;
        wc.lpszClassName = className;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        RegisterClassW(&wc);
        handle = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_TOPMOST, className,
                                 L"Afterglow settings",
                                 WS_POPUP | WS_CLIPCHILDREN, 0, 0, width,
                                 height, owner, nullptr, module, nullptr);
        if (!handle) {
            popup(owner);
            return;
        }
        int transient = 3, rounded = 2;
        BOOL dark = TRUE;
        MARGINS all{-1, -1, -1, -1};
        DwmSetWindowAttribute(handle, 20, &dark, sizeof(dark));
        DwmSetWindowAttribute(handle, 33, &rounded, sizeof(rounded));
        glass = SUCCEEDED(DwmSetWindowAttribute(handle, 38, &transient,
                                                sizeof(transient))) &&
                SUCCEEDED(DwmExtendFrameIntoClientArea(handle, &all));
    }
    place(handle);
    SetForegroundWindow(handle);
}
void place(HWND hwnd) {
    POINT p{};
    GetCursorPos(&p);
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromPoint(p, MONITOR_DEFAULTTONEAREST), &mi))
        return;
    auto r = mi.rcWork;
    int ph = pageHeight();
    scale =
        std::min({GetDpiForWindow(hwnd) / 96.f, (r.bottom - r.top - 24.f) / ph,
                  (r.right - r.left - 24.f) / width});
    int w = int(width * scale), h = int(ph * scale);
    int x = r.right - w - 14, y = (r.top + r.bottom - h) / 2;
    if (compactStyles()) {
        int cx = (r.left + r.right) / 2;
        x = std::min(x, cx + int(218 * scale));
        y = r.bottom - h - 14;
        if (x < cx + int(195 * scale))
            y = std::max(int(r.top) + 8, int(r.bottom) - h - 142);
    }
    SetWindowPos(hwnd, HWND_TOPMOST, x, y, w, h, SWP_NOACTIVATE);
    if (!glass) {
        auto region = CreateRoundRectRgn(0, 0, w + 1, h + 1, int(32 * scale),
                                         int(32 * scale));
        if (!SetWindowRgn(hwnd, region, TRUE))
            DeleteObject(region);
    }
    if (hwnd == handle)
        ShowWindow(hwnd, SW_SHOWNOACTIVATE);
}
void shutdown() {
    if (inputs[0])
        endEdit(handle, false);
    if (handle && IsWindow(handle))
        DestroyWindow(handle);
    handle = nullptr;
    if (module)
        UnregisterClassW(className, module);
    if (token)
        GdiplusShutdown(token);
    token = 0;
}
}  // namespace panel

UINT taskbarCreated = 0;
bool trayAdded = false;
void restoreTray() {
    if (icon.hWnd && !trayAdded)
        trayAdded = Shell_NotifyIconW(NIM_ADD, &icon) != FALSE;
}
LRESULT CALLBACK trayProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    if (taskbarCreated && msg == taskbarCreated) {
        trayAdded = false;
        restoreTray();
        return 0;
    }
    if (msg == trayMessage && (lp == WM_RBUTTONUP || lp == WM_LBUTTONUP)) {
        panel::open(hwnd);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

float clockSeconds = 0;
void playerClick(HWND window, int key) {
    if (key != transport::stylesButton) {
        transport::act(key);
        return;
    }
    if (!transport::enabled || !playing.player.available)
        return;
    // Leave an unfinished text edit intact until it is saved or cancelled.
    if (!panel::inputs[0]) {
        card::page = false;
        looks::page = true;
    }
    panel::open(icon.hWnd ? icon.hWnd : window);
    if (panel::handle)
        InvalidateRect(panel::handle, nullptr, FALSE);
}
struct PlayerArea {
    RECT screen;
    int dpi;
    int width, height;
};
PlayerArea playerArea(RECT work, int dpi) {
    int w = std::min(680, MulDiv(work.right - work.left, 96, dpi));
    int h = std::min(740, MulDiv(work.bottom - work.top, 96, dpi));
    int width = MulDiv(w, dpi, 96), height = MulDiv(h, dpi, 96);
    int left = work.left + (work.right - work.left - width) / 2;
    return {{left, work.bottom - height, left + width, work.bottom}, dpi, w, h};
}
void paintPlayer(HWND window, HDC dc, RECT rect) {
    POINT offset{};
    ClientToScreen(window, &offset);
    RECT physical = rect;
    OffsetRect(&physical, offset.x, offset.y);
    HMONITOR monitor =
        opt.display > 0 ? MonitorFromRect(&physical, MONITOR_DEFAULTTOPRIMARY)
                        : MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{sizeof(mi)};
    RECT work{};
    if (!GetMonitorInfoW(monitor, &mi) ||
        !IntersectRect(&work, &mi.rcWork, &physical))
        return;
    UINT dpi = 96, dy = 96;
    if (FAILED(GetDpiForMonitor(monitor, MDT_EFFECTIVE_DPI, &dpi, &dy)) ||
        dpi < 96)
        dpi = 96;
    auto area = playerArea(work, int(dpi));
    auto box = area.screen;
    RECT logical{0, 0, area.width, area.height};
    int x = box.left - offset.x, y = box.top - offset.y;
    int w = box.right - box.left, h = box.bottom - box.top;
    auto row = transport::layout(logical, 0);
    row.origin = {box.left, box.top};
    row.dpi = area.dpi;
    if (!transport::list)
        row.visible = false;
    looks::bounds = {};
    if (looks::active(0) && !playing.cover.empty()) {
        looks::bounds = rect;
        looks::bounds.bottom =
            std::max(1L, work.bottom - offset.y - MulDiv(140, dpi, 96));
        looks::divider(dc, dpi);
        row.divider = looks::bounds;
        OffsetRect(&row.divider, offset.x, offset.y);
    }
    // Compose directly into the physical frame. Never resample the wallpaper
    // under the player. Only input and layout use logical coordinates.
    if (row.visible || showSong || looks::active(1)) {
        int saved = SaveDC(dc);
        if (saved) {
            IntersectClipRect(dc, x, y, x + w, y + h);
            drawSong(dc, logical, x, y, area.dpi);
            transport::paint(dc, row, x, y);
            RestoreDC(dc, saved);
            if (looks::active(1) && !playing.cover.empty()) {
                row.divider = looks::bounds;
                OffsetRect(&row.divider, offset.x, offset.y);
            }
        } else {
            row.visible = false;
        }
    }
    row.dividerX =
        row.divider.left + MulDiv(row.divider.right - row.divider.left,
                                  looks::split, looks::units);
    AcquireSRWLockExclusive(&transport::rowLock);
    transport::desktopRow = row;
    ReleaseSRWLockExclusive(&transport::rowLock);
}
// Conservatively suspend when a foreground window covers all work areas.
bool covered(HWND window) {
    HWND fg = GetForegroundWindow();
    RECT bounds{}, surfaceRect{};
    if (!fg || fg == GetAncestor(window, GA_ROOT) || fg == GetShellWindow() ||
        IsIconic(fg) || !IsWindowVisible(fg) ||
        (GetWindowLongPtrW(fg, GWL_EXSTYLE) &
         (WS_EX_LAYERED | WS_EX_TRANSPARENT)) ||
        !GetWindowRect(fg, &bounds) || !GetWindowRect(window, &surfaceRect))
        return false;
    bool any = false;
    for (auto display : displays()) {
        MONITORINFO info{sizeof(info)};
        RECT part{};
        if (!GetMonitorInfoW(MonitorFromRect(&display, MONITOR_DEFAULTTONULL),
                             &info))
            return false;
        if (!IntersectRect(&part, &surfaceRect, &info.rcWork))
            continue;
        any = true;
        if (bounds.left > part.left || bounds.top > part.top ||
            bounds.right < part.right || bounds.bottom < part.bottom)
            return false;
    }
    return any;
}
// Limit full-surface scaling and copies on large or spanning desktops.
UINT frameInterval(int width, int height) {
    auto pixels = INT64(width) * height;
    return pixels >= 7500000 ? 64 : pixels >= 3500000 ? 50 : 40;
}
UINT interval = 40;
bool sleeping = false, dividerPending = false;
void animate(HWND window) {
    static ULONGLONG checkAt = 0, nextTime = 0;
    static float previousPulse = 0;
    static bool wasHot = false;
    static ULONGLONG hiddenSince = 0;
    auto now = GetTickCount64();
    if (now >= checkAt) {
        checkAt = now + 500;
        bool hidden = covered(window) &&
                      !(panel::handle && IsWindowVisible(panel::handle));
        if (sleeping != hidden) {
            sleeping = hidden;
            hiddenSince = hidden ? now : 0;
            dirty = true;
            SetTimer(window, 1, hidden ? 500 : interval, nullptr);
            if (hidden && audio->rhythm.client)
                audio->rhythm.close();
        }
    }
    static ULONGLONG previousTick = 0;
    auto elapsed = std::min<ULONGLONG>(now - previousTick, 100);
    previousTick = now;
    if (sleeping) {
        // Give brief app switches a grace period. WM_PAINT can recreate
        // the frame on exposure using the small lighting canvas.
        if (hiddenSince && now - hiddenSince >= 10000) {
            frameBuffer.reset();
            looks::wallpaper = {};
            looks::cover = {};
            looks::releasePixels(canvas.output);
            hiddenSince = 0;
        }
        return;
    }
    float pulse = audio->poll();
    if (pulse < .005f)
        pulse = 0;
    bool motion = opt.animation != 3 && opt.speed &&
                  (playing.active || opt.animation == 1 || opt.animation == 2);
    bool hot =
        now < transport::flashEnd || now < transport::failureUntil.load();
    bool timer = transport::enabled && playing.player.active && now >= nextTime;
    if (timer)
        nextTime = now + 500;
    bool draw = dirty || motion || pulse != previousPulse ||
                now < crossfadeUntil || hot != wasHot || timer;
    previousPulse = pulse;
    wasHot = hot;
    if (!draw)
        return;
    if (motion)
        clockSeconds += elapsed * .001f * opt.speed * .01f;
    canvas.render(clockSeconds, pulse);
    dirty = false;
    InvalidateRect(window, nullptr, FALSE);
}

LRESULT CALLBACK wallpaperProc(HWND window, UINT msg, WPARAM wp, LPARAM lp) {
    if (msg == transport::slideMessage || msg == transport::clickMessage ||
        msg == WM_SIZE || msg == WM_DPICHANGED || msg == WM_DISPLAYCHANGE ||
        msg == WM_SETTINGCHANGE)
        dirty = true;
    switch (msg) {
        case WM_SIZE:
            interval = frameInterval(LOWORD(lp), HIWORD(lp));
            SetTimer(window, 1, sleeping ? 500 : interval, nullptr);
            canvas.resize(LOWORD(lp), HIWORD(lp));
            canvas.render(clockSeconds, 0);
            return 0;
        case WM_TIMER:
            if (wp == 3) {
                KillTimer(window, 3);
                dividerPending = false;
                if (looks::compare && !sleeping)
                    InvalidateRect(window, nullptr, FALSE);
                return 0;
            }
            if (wp == 2) {
                restoreTray();
                positionDisplay(window);
                if (transport::enabled || looks::compare)
                    transport::attach(window);
                else
                    transport::detach();
                return 0;
            }
            if (WaitForSingleObject(stopEvent, 0) == WAIT_OBJECT_0) {
                EndMenu();
                for (HWND owner : {window, icon.hWnd, panel::handle}) {
                    if (!owner)
                        continue;
                    auto child = GetLastActivePopup(owner);
                    if (child && child != owner && child != panel::handle)
                        PostMessageW(child, WM_CLOSE, 0, 0);
                }
                return 0;
            }
            wantMedia = (automatic && !opt.custom) || showSong || opt.awake ||
                        looks::backdrop || looks::compare ||
                        transport::enabled ||
                        (opt.animation == 0 && opt.response > 0);
            fade();
            if (playing.cover.empty() || !looks::useArt()) {
                looks::releasePixels(canvas.output);
                if (!looks::wallpaper.source.empty())
                    looks::wallpaper = {};
            }
            if (playing.cover.empty() ||
                (!looks::active(1) &&
                 (!showSong || !card::prefs[card::Cover]))) {
                if (!looks::cover.source.empty())
                    looks::cover = {};
            }
            updatePower();

            animate(window);
            if (panel::inputs[0] && !(panel::editing == card::track()))
                panel::endEdit(panel::handle, false);
            if (panel::handle && IsWindowVisible(panel::handle)) {
                static float lastBeat = -1;
                static ULONGLONG nextPaint = 0;
                if ((!panel::compactStyles() && !card::page &&
                     std::abs(lastBeat - audio->beat) > .025f) ||
                    GetTickCount64() >= nextPaint) {
                    InvalidateRect(panel::handle, nullptr, FALSE);
                    lastBeat = audio->beat;
                    nextPaint = GetTickCount64() + 350;
                }
            }

            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            if (dividerPending) {
                KillTimer(window, 3);
                dividerPending = false;
            }
            PAINTSTRUCT paint;
            HDC output = BeginPaint(window, &paint);
            RECT r;
            GetClientRect(window, &r);
            bool buffered = frameBuffer.ensure(output, r.right, r.bottom);
            HDC dc = buffered ? frameBuffer.dc : output;
            if (r.right > 0 && r.bottom > 0) {
                canvas.paint(
                    dc, r,
                    buffered ? static_cast<DWORD*>(frameBuffer.bits) : nullptr);
                paintPlayer(window, dc, r);
                if (buffered) {
                    auto box = paint.rcPaint;
                    BitBlt(output, box.left, box.top, box.right - box.left,
                           box.bottom - box.top, dc, box.left, box.top,
                           SRCCOPY);
                }
            }
            EndPaint(window, &paint);
            return 0;
        }
        case transport::dividerMessage:
            if (looks::compare && wp != 3) {
                int next = std::clamp(int(lp), 200, looks::units - 200);
                if (looks::split != next || wp == 2) {
                    looks::split = next;
                    // Coalesce mouse motion without delaying release or
                    // advancing the audio/lighting clock between ticks.
                    if (window && !sleeping) {
                        if (wp == 1) {
                            if (!dividerPending)
                                dividerPending =
                                    SetTimer(window, 3, 15, nullptr) != 0;
                        } else {
                            KillTimer(window, 3);
                            dividerPending = false;
                            InvalidateRect(window, nullptr, FALSE);
                        }
                    }
                }
            }
            return 0;
        case transport::slideMessage:
            transport::slide(int(wp), int(lp));
            return 0;
        case transport::clickMessage:
            playerClick(window, int(wp));
            return 0;
        case WM_DESTROY:
            frameBuffer.reset();
            PostQuitMessage(0);
            return 0;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
    }
    return DefWindowProcW(window, msg, wp, lp);
}

HANDLE worker = nullptr;
BOOL CALLBACK findWallpaperHost(HWND w, LPARAM data) {
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (pid != GetCurrentProcessId())
        return TRUE;
    if (!FindWindowExW(w, nullptr, L"SHELLDLL_DefView", nullptr))
        return TRUE;
    HWND host = FindWindowExW(nullptr, w, L"WorkerW", nullptr);
    if (!host || !GetWindowThreadProcessId(host, &pid) ||
        pid != GetCurrentProcessId())
        return TRUE;
    *reinterpret_cast<HWND*>(data) = host;
    return FALSE;
}
HWND desktopHost(HWND shell, HWND& insertAfter) {
    SendMessageTimeoutW(shell, 0x052c, 13, 0, SMTO_ABORTIFHUNG, 1000, nullptr);
    SendMessageTimeoutW(shell, 0x052c, 13, 1, SMTO_ABORTIFHUNG, 1000, nullptr);
    // Raised desktop on recent Windows 11 builds.
    HWND view = FindWindowExW(shell, nullptr, L"SHELLDLL_DefView", nullptr);
    if (view && FindWindowExW(shell, nullptr, L"WorkerW", nullptr)) {
        insertAfter = view;
        return shell;
    }
    HWND host = nullptr;
    EnumWindows(findWallpaperHost, reinterpret_cast<LPARAM>(&host));
    return host;
}

DWORD WINAPI run(void*) {
    HWND parent = nullptr, after = HWND_TOP;
    DWORD style = WS_OVERLAPPEDWINDOW, ex = 0;
    int x = CW_USEDEFAULT, y = CW_USEDEFAULT, w = 1080, h = 660;
    HWND shell = nullptr;
    while (!shell) {
        shell = FindWindowW(L"Progman", nullptr);
        if (!shell && WaitForSingleObject(stopEvent, 500) != WAIT_TIMEOUT)
            return 0;
    }
    DWORD pid = 0;
    if (!shell || !GetWindowThreadProcessId(shell, &pid) ||
        pid != GetCurrentProcessId())
        return 1;
    while (!parent && IsWindow(shell)) {
        parent = desktopHost(shell, after);
        if (!parent && WaitForSingleObject(stopEvent, 2000) != WAIT_TIMEOUT)
            return 0;
    }
    if (!parent) {
        Wh_Log(L"No wallpaper host found");
        return 1;
    }
    style = WS_CHILD | WS_DISABLED;
    ex = WS_EX_NOACTIVATE | WS_EX_TRANSPARENT;
    if (parent == shell)
        ex |= WS_EX_LAYERED;
    RECT area{};
    GetClientRect(parent, &area);
    x = y = 0;
    w = area.right;
    h = area.bottom;
    WNDCLASSW wc{};
    wc.hInstance = (HINSTANCE)&__ImageBase;
    wc.lpfnWndProc = wallpaperProc;
    wc.lpszClassName = L"AfterglowWallpaperSurface";
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    if (!RegisterClassW(&wc))
        return 1;
    HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    Gdiplus::GdiplusStartupInput startup;
    Gdiplus::GdiplusStartup(&panel::token, &startup, nullptr);
    {
        std::copy_n(colors[opt.palette], 4, current.begin());
        Audio levels;
        audio = &levels;
        HWND window =
            CreateWindowExW(ex, wc.lpszClassName, L"Afterglow Wallpaper", style,
                            x, y, w, h, parent, nullptr, wc.hInstance, nullptr);
        if (window) {
            if (ex & WS_EX_LAYERED)
                SetLayeredWindowAttributes(window, 0, 255, LWA_ALPHA);
            SetWindowPos(
                window, after, 0, 0, 0, 0,
                SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
            surface = window;
            positionDisplay(window);
            if (transport::enabled || looks::compare)
                transport::attach(window);
            WNDCLASSW helper{};
            helper.hInstance = wc.hInstance;
            helper.lpfnWndProc = trayProc;
            helper.lpszClassName = L"AfterglowTrayOwner";
            if (opt.tray && RegisterClassW(&helper)) {
                icon.cbSize = sizeof(icon);
                icon.hWnd =
                    CreateWindowExW(WS_EX_TOOLWINDOW, helper.lpszClassName,
                                    L"Afterglow", WS_POPUP, 0, 0, 0, 0, nullptr,
                                    nullptr, wc.hInstance, nullptr);
                icon.uID = 1;
                icon.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
                icon.uCallbackMessage = trayMessage;
                icon.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
                lstrcpynW(icon.szTip, L"Afterglow  |  Click for settings", 128);
                taskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
                restoreTray();
            }
            wantMedia = (automatic && !opt.custom) || showSong || opt.awake ||
                        looks::backdrop || looks::compare ||
                        transport::enabled ||
                        (opt.animation == 0 && opt.response > 0);
            transport::wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);

            HANDLE monitor = transport::wake
                                 ? CreateThread(nullptr, 0, monitorMedia,
                                                nullptr, 0, nullptr)
                                 : nullptr;
            SetTimer(window, 1, interval, nullptr);
            SetTimer(window, 2, 2000, nullptr);
            MSG msg;
            bool done = false;
            while (!done && MsgWaitForMultipleObjects(1, &stopEvent, FALSE,
                                                      INFINITE, QS_ALLINPUT) ==
                                WAIT_OBJECT_0 + 1) {
                while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                    if (msg.message == WM_QUIT) {
                        done = true;
                        break;
                    }
                    if (panel::inputs[0] && msg.message == WM_KEYDOWN &&
                        (msg.hwnd == panel::inputs[0] ||
                         msg.hwnd == panel::inputs[1])) {
                        if (msg.wParam == VK_TAB) {
                            SetFocus(
                                panel::inputs[msg.hwnd == panel::inputs[0]]);
                            continue;
                        }
                        if (msg.wParam == VK_RETURN ||
                            msg.wParam == VK_ESCAPE) {
                            panel::endEdit(panel::handle,
                                           msg.wParam == VK_RETURN);
                            continue;
                        }
                    }
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
            }
            SetEvent(stopEvent);
            transport::detach();
            if (awake)
                SetThreadExecutionState(ES_CONTINUOUS);
            if (icon.hWnd) {
                Shell_NotifyIconW(NIM_DELETE, &icon);
                DestroyWindow(icon.hWnd);
                icon.hWnd = nullptr;
            }
            if (opt.tray)
                UnregisterClassW(helper.lpszClassName, wc.hInstance);
            if (IsWindow(window))
                DestroyWindow(window);
            if (monitor) {
                WaitForSingleObject(monitor, INFINITE);
                CloseHandle(monitor);
            }

            if (transport::wake)
                CloseHandle(transport::wake);
            transport::wake = nullptr;
        }
        panel::shutdown();
        audio = nullptr;
    }
    if (SUCCEEDED(com))
        CoUninitialize();
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    return 0;
}
}  // namespace

BOOL Wh_ModInit() {
    card::load();

    automatic = Wh_GetIntSetting(L"AlbumColors") != 0;
    transport::enabled = Wh_GetIntSetting(L"PlayerControls") != 0;
    showSong = Wh_GetIntSetting(L"NowPlaying") != 0;
    auto setting = [](PCWSTR name, int lo, int hi) {
        return std::clamp(Wh_GetIntSetting(name), lo, hi);
    };
    auto option = [](PCWSTR key, int fallback, int maxValue) {
        auto value = Wh_GetStringSetting(key);
        int result = fallback;
        if (value && wcslen(value) == 8 && wcsncmp(value, L"option-", 7) == 0 &&
            value[7] >= L'0' && value[7] <= L'0' + maxValue)
            result = value[7] - L'0';
        Wh_FreeStringSetting(value);
        return result;
    };
    looks::backdrop = setting(L"CoverBackdrop", 0, 1);
    looks::style[0] = option(L"WallpaperStyle", 0, 4);
    looks::style[1] = option(L"PosterStyle", 0, 4);
    opt.gradient = option(L"Gradient", 4, 4);
    if (opt.gradient == 3)
        opt.gradient = 4;
    opt.animation = option(L"Animation", 0, 3);
    opt.thickness = setting(L"Thickness", 10, 300);
    opt.notch = setting(L"Notch", 0, 1);
    opt.custom = setting(L"Custom", 0, 1);
    opt.balance = setting(L"Balance", 0, 100);
    opt.display = setting(L"Display", 0, 128);
    opt.awake = setting(L"KeepAwake", 0, 1);
    opt.tray = setting(L"Tray", 0, 1);

    for (int i = 0; i < 2; i++) {
        opt.levels[i] =
            setting(i ? L"SecondaryLevel" : L"PrimaryLevel", 0, 100);
        auto value = Wh_GetStringSetting(i ? L"Secondary" : L"Primary");
        unsigned hex = 0;
        if (wcslen(value) == 7 && swscanf(value, L"#%6x", &hex) == 1)
            opt.customColors[i] = RGB(hex >> 16, hex >> 8, hex);
        Wh_FreeStringSetting(value);
    }
    opt.palette = option(L"Palette", 0, 2);
    opt.beat = setting(L"Beat", 0, 100);
    opt.response = std::clamp(Wh_GetIntSetting(L"Response"), 0, 100);
    opt.brightness = std::clamp(Wh_GetIntSetting(L"Brightness"), 0, 100);
    opt.speed = std::clamp(Wh_GetIntSetting(L"Speed"), 0, 200);
    opt.spread = std::clamp(Wh_GetIntSetting(L"Spread"), 30, 200);
    stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!stopEvent)
        return FALSE;
    worker = CreateThread(nullptr, 0, run, nullptr, 0, nullptr);
    if (!worker) {
        CloseHandle(stopEvent);
        return FALSE;
    }
    return TRUE;
}

void Wh_ModUninit() {
    SetEvent(stopEvent);
    WaitForSingleObject(worker, INFINITE);
    CloseHandle(worker);
    CloseHandle(stopEvent);
}

BOOL Wh_ModSettingsChanged(BOOL* reload) {
    *reload = TRUE;
    return TRUE;
}

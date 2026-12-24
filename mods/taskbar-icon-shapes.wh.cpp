// ==WindhawkMod==
// @id              taskbar-icon-shapes
// @name            Taskbar Icon Shapes
// @description     Crop app and Start icons on the taskbar into custom shapes with size, fit and background options
// @version         2.0.0
// @author          Abriham
// @github          https://github.com/abrihamdemisse
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -ld2d1
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Icon Shapes

Give your app icons and the Start button a new shape. Pick from 39 shapes,
including circles, squircles, flowers, clouds, hearts and blobs. Icons are
cropped live, and your icon files are never modified.


## Examples

![Example 1](https://raw.githubusercontent.com/abrihamdemisse/public_storage/0400a7c717ae93ceab3ad41dd99c73cb730d78e8/Photos/Screenshot%202026-12-24%20120116.png)
![Example 2](https://raw.githubusercontent.com/abrihamdemisse/public_storage/0400a7c717ae93ceab3ad41dd99c73cb730d78e8/Photos/Screenshot%202026-12-24%20120129.png)
![Example 3](https://raw.githubusercontent.com/abrihamdemisse/public_storage/0400a7c717ae93ceab3ad41dd99c73cb730d78e8/Photos/Screenshot%202026-12-24%20120141.png)
![Example 4](https://raw.githubusercontent.com/abrihamdemisse/public_storage/0400a7c717ae93ceab3ad41dd99c73cb730d78e8/Photos/Screenshot%202026-12-24%20120154.png)
![Example 5](https://raw.githubusercontent.com/abrihamdemisse/public_storage/0400a7c717ae93ceab3ad41dd99c73cb730d78e8/Photos/Screenshot%202026-12-24%20120205.png)
![Example 6](https://raw.githubusercontent.com/abrihamdemisse/public_storage/0400a7c717ae93ceab3ad41dd99c73cb730d78e8/Photos/Screenshot%202026-12-24%20120247.png)

## All Shapes

![All shapes](https://raw.githubusercontent.com/abrihamdemisse/public_storage/0400a7c717ae93ceab3ad41dd99c73cb730d78e8/Photos/taskbar-icon-shapes-preview.png)

## Fit styles

- **Cover**: the icon fills the shape, keeping its proportions.
- **Stretch**: the icon is stretched to the shape's bounds.
- **Contain**: the whole icon fits inside the shape.
- **Original**: native icon size, only cropped.


## Background

Add a colored background behind each icon, with your own color and opacity.
This makes the shape visible on icons with transparent edges.

## Settings

- Shape, shape size and corner radius
- Fit style and icon zoom
- Background color and opacity
- Start button on/off, with its own zoom
- Hide the running indicator or the hover/active background


## Notes

- Windows 11 only.
- Search, Task view, Widgets, tray icons and the separators of the Taskbar Icon
  Separators mod are left untouched.
- Round or irregular icons can leave gaps in some shapes: raise the icon zoom or
  add a background.
- Keep the shape size at or below about 40 with the default taskbar height.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- shape: squircle
  $name: Shape
  $options:
  - circle: Circle
  - rounded: Rounded square
  - squircle: Squircle
  - square: Square
  - pentagon: Pentagon
  - hexagon: Hexagon
  - hexagonFlat: Hexagon (flat top)
  - octagon: Octagon
  - diamond: Diamond
  - triangle: Triangle
  - flower: Flower
  - flower6: Flower (6 petals)
  - daisy: Daisy
  - clover: Clover
  - scallop: Scallop
  - cookie: Cookie
  - seal: Seal
  - burst: Burst
  - star: Star
  - star6: Star (6 points)
  - sparkle: Sparkle
  - heart: Heart
  - cloud: Cloud
  - blob: Blob
  - blob2: Blob 2
  - pebble: Pebble
  - splat: Splat
  - leaf: Leaf
  - petal: Petal
  - drop: Drop
  - egg: Egg
  - arch: Arch
  - shield: Shield
  - ghost: Ghost
  - cat: Cat
  - bubble: Speech bubble
  - gear: Gear
  - plus: Plus
  - stamp: Stamp
- shapeSize: 34
  $name: Shape size (px)
- cornerRadius: 28
  $name: Corner radius (% of size, rounded square only, 0-50)
- fitStyle: cover
  $name: Fit style
  $options:
  - cover: Cover
  - stretch: Stretch
  - contain: Contain
  - original: Original
- iconScale: 100
  $name: Icon zoom (%)
- backgroundColor: "#FFFFFF"
  $name: Background color (#RRGGBB)
- backgroundOpacity: 0
  $name: Background opacity (0-100)
- startButton: true
  $name: Apply to the Start button
- startZoom: 112
  $name: Start icon zoom (%, Cover and Stretch)
- hideRunningIndicator: false
  $name: Hide running indicator
- hideButtonBackground: false
  $name: Hide button hover/active background
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <d2d1_1.h>
#include <unknwn.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

using namespace winrt::Windows::UI::Xaml;
namespace wuc = winrt::Windows::UI::Composition;
namespace wf = winrt::Windows::Foundation;

struct IGeometrySource2DInterop : ::IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE
    TryGetGeometryUsingFactory(ID2D1Factory* factory,
                               ID2D1Geometry** value) = 0;
};

__CRT_UUID_DECL(IGeometrySource2DInterop, 0x0657AF73, 0x53FD, 0x47CF, 0x84,
                0xFF, 0xC8, 0x49, 0x2D, 0x2A, 0x80, 0xA3)

// Composition keeps the geometry source of a path alive for as long as the
// path lives. The count is waited on at unload so no release runs in the
// unloaded mod.
std::atomic<int> g_liveGeometrySources{0};

struct GeometrySource
    : winrt::implements<GeometrySource,
                        winrt::Windows::Graphics::IGeometrySource2D,
                        IGeometrySource2DInterop> {
    winrt::com_ptr<ID2D1Geometry> geometry;

    GeometrySource(winrt::com_ptr<ID2D1Geometry> const& g) : geometry(g) {
        g_liveGeometrySources.fetch_add(1);
    }

    ~GeometrySource() {
        g_liveGeometrySources.fetch_sub(1);
    }

    HRESULT STDMETHODCALLTYPE GetGeometry(ID2D1Geometry** value) noexcept
        override {
        geometry.copy_to(value);
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE
    TryGetGeometryUsingFactory(ID2D1Factory*, ID2D1Geometry**) noexcept
        override {
        return E_NOTIMPL;
    }
};

enum class Fit { cover, stretch, contain, original };

struct {
    float shapeSize;
    Fit fit;
    float iconScale;
    winrt::Windows::UI::Color background;
    bool startButton;
    float startZoom;
    bool hideRunningIndicator;
    bool hideButtonBackground;
} g_settings;

struct Content {
    winrt::weak_ref<FrameworkElement> element;
    Media::Transform originalTransform{nullptr};
    wf::Point originalOrigin{};
    winrt::event_token sizeChangedToken{};
    bool sizeChangedAttached = false;
};

// Visible (non-transparent) part of an icon, as fractions of its size.
struct Measurement {
    bool done = false;
    bool found = false;
    float x = 0, y = 0, width = 1, height = 1;
};

struct IconState {
    winrt::weak_ref<Controls::Panel> panel;
    std::vector<Content> contents;
    winrt::weak_ref<Controls::Border> plate;
    float width = 0, height = 0, centerX = 0, centerY = 0;
    float translateX = 0, translateY = 0;
    float originX = 0, originY = 0;
    std::shared_ptr<Measurement> measurement;
    Media::Imaging::RenderTargetBitmap capture{nullptr};
    wf::IAsyncAction render{nullptr};
    wf::IAsyncOperation<winrt::Windows::Storage::Streams::IBuffer> readback{
        nullptr};
    winrt::weak_ref<FrameworkElement> captureElement;
    float extraZoom = 1;
    bool retry = false;
    void* measuredElement = nullptr;
    void* measuredSource = nullptr;
    int attempts = 0;
    bool hidIndicator = false;
    bool hidBackground = false;
};

// Outline of the selected shape, and the square which fits inside it.
std::vector<D2D1_POINT_2F> g_shapePoints;
float g_containSide;
float g_containCenterY;

// Used only on the taskbar UI thread.
std::map<void*, IconState>* g_states;
[[clang::no_destroy]] DispatcherTimer g_captureTimer{nullptr};
winrt::event_token g_captureTimerToken;
bool g_captureTimerRunning;
ID2D1Factory* g_d2dFactory;

std::atomic<bool> g_started;
std::atomic<bool> g_unloading;
std::atomic<bool> g_taskbarViewDllLoaded;
HANDLE g_stopEvent;
HANDLE g_thread;

thread_local bool g_inStyling;

struct StylingScope {
    StylingScope() { g_inStyling = true; }
    ~StylingScope() { g_inStyling = false; }
};

void PollCaptures();

void StartCaptureTimer() {
    if (!g_captureTimer) {
        g_captureTimer = DispatcherTimer();
        g_captureTimer.Interval(std::chrono::milliseconds(50));
        g_captureTimerToken =
            g_captureTimer.Tick([](auto&&, auto&&) { PollCaptures(); });
    }
    if (!g_captureTimerRunning) {
        g_captureTimer.Start();
        g_captureTimerRunning = true;
    }
}

void StopCaptureTimer() {
    if (g_captureTimer && g_captureTimerRunning) {
        g_captureTimer.Stop();
    }
    g_captureTimerRunning = false;
}

////////////////////////////////////////////////////////////////////////////////
// Shapes
//
// Every shape is a closed outline, normalized to fill a 1x1 box.

using Points = std::vector<D2D1_POINT_2F>;

constexpr float kPi = 3.14159265f;

// Outline from a radius function, clockwise from the top.
template <typename F>
Points Polar(F const& radius) {
    Points points;
    for (int i = 0; i < 360; i++) {
        float a = i * 2 * kPi / 360 - kPi / 2;
        float r = radius(a);
        points.push_back({r * cosf(a), r * sinf(a)});
    }
    return points;
}

struct Circle {
    float x, y, r;
};

// Outline of overlapping circles around the origin.
Points Union(std::vector<Circle> const& circles) {
    return Polar([&](float a) {
        float best = 0;
        for (auto const& c : circles) {
            float b = cosf(a) * c.x + sinf(a) * c.y;
            float d = b * b - (c.x * c.x + c.y * c.y - c.r * c.r);
            if (d >= 0) {
                best = std::max(best, b + sqrtf(d));
            }
        }
        return best;
    });
}

Points Flower(int petals, float distance, float petal, float core) {
    std::vector<Circle> circles{{0, 0, core}};
    for (int i = 0; i < petals; i++) {
        float a = i * 2 * kPi / petals - kPi / 2;
        circles.push_back({distance * cosf(a), distance * sinf(a), petal});
    }
    return Union(circles);
}

Points Superellipse(float n) {
    return Polar([n](float a) {
        return powf(powf(fabsf(cosf(a)), n) + powf(fabsf(sinf(a)), n), -1 / n);
    });
}

Points Regular(int sides, float rotation = 0) {
    Points points;
    for (int i = 0; i < sides; i++) {
        float a = i * 2 * kPi / sides - kPi / 2 + rotation;
        points.push_back({cosf(a), sinf(a)});
    }
    return points;
}

Points Star(int tips, float inner) {
    Points points;
    for (int i = 0; i < tips * 2; i++) {
        float a = i * kPi / tips - kPi / 2;
        float r = i % 2 ? inner : 1;
        points.push_back({r * cosf(a), r * sinf(a)});
    }
    return points;
}

void Arc(Points& points, float x, float y, float r, float from, float to) {
    for (int i = 0; i <= 32; i++) {
        float a = from + (to - from) * i / 32;
        points.push_back({x + r * cosf(a), y + r * sinf(a)});
    }
}

// Cubic bezier from the last point.
void Curve(Points& points,
           D2D1_POINT_2F b,
           D2D1_POINT_2F c,
           D2D1_POINT_2F d) {
    D2D1_POINT_2F a = points.back();
    for (int i = 1; i <= 24; i++) {
        float t = i / 24.0f;
        float u = 1 - t;
        float wa = u * u * u, wb = 3 * u * u * t;
        float wc = 3 * u * t * t, wd = t * t * t;
        points.push_back({wa * a.x + wb * b.x + wc * c.x + wd * d.x,
                          wa * a.y + wb * b.y + wc * c.y + wd * d.y});
    }
}

// Box with a radius per corner: top left, top right, bottom right, bottom left.
Points Box(float tl, float tr, float br, float bl) {
    Points points;
    Arc(points, tl, tl, tl, kPi, kPi * 1.5f);
    Arc(points, 1 - tr, tr, tr, kPi * 1.5f, kPi * 2);
    Arc(points, 1 - br, 1 - br, br, 0, kPi * .5f);
    Arc(points, bl, 1 - bl, bl, kPi * .5f, kPi);
    return points;
}

// Perforated edge of a stamp.
float Bite(float t) {
    float s = t * 5 - floorf(t * 5);
    float d = (s - .5f) / .3f;
    return fabsf(d) < 1 ? .07f * sqrtf(1 - d * d) : 0;
}

Points Stamp() {
    Points points;
    for (int i = 0; i < 100; i++) {
        float t = i / 100.0f;
        points.push_back({t, Bite(t)});
    }
    for (int i = 0; i < 100; i++) {
        float t = i / 100.0f;
        points.push_back({1 - Bite(t), t});
    }
    for (int i = 0; i < 100; i++) {
        float t = 1 - i / 100.0f;
        points.push_back({t, 1 - Bite(t)});
    }
    for (int i = 0; i < 100; i++) {
        float t = 1 - i / 100.0f;
        points.push_back({Bite(t), t});
    }
    return points;
}

Points RawShape(std::wstring_view name, float cornerRadius) {
    auto is = [name](PCWSTR other) { return name == other; };

    if (is(L"circle")) return Superellipse(2);
    if (is(L"rounded")) {
        float r = cornerRadius;
        return Box(r, r, r, r);
    }
    if (is(L"square")) return {{0, 0}, {1, 0}, {1, 1}, {0, 1}};
    if (is(L"pentagon")) return Regular(5);
    if (is(L"hexagon")) return Regular(6);
    if (is(L"hexagonFlat")) return Regular(6, kPi / 6);
    if (is(L"octagon")) return Regular(8, kPi / 8);
    if (is(L"diamond")) return Regular(4);
    if (is(L"triangle")) return {{.5f, 0}, {1, 1}, {0, 1}};

    if (is(L"flower")) return Flower(5, .6f, .42f, .6f);
    if (is(L"flower6")) return Flower(6, .66f, .35f, .66f);
    if (is(L"daisy")) return Flower(8, .76f, .26f, .7f);
    if (is(L"clover")) {
        return Union({{-.4f, -.4f, .52f},
                      {.4f, -.4f, .52f},
                      {.4f, .4f, .52f},
                      {-.4f, .4f, .52f},
                      {0, 0, .5f}});
    }
    if (is(L"scallop")) return Flower(12, .8f, .22f, .82f);
    if (is(L"cookie")) {
        return Polar([](float a) { return 1 + .07f * cosf(9 * (a + kPi / 2)); });
    }
    if (is(L"seal")) {
        return Polar([](float a) { return 1 + .045f * cosf(18 * a); });
    }
    if (is(L"burst")) return Star(14, .8f);
    if (is(L"star")) return Star(5, .55f);
    if (is(L"star6")) return Star(6, .68f);
    if (is(L"sparkle")) return Superellipse(.8f);

    if (is(L"heart")) {
        Points points;
        for (int i = 0; i < 360; i++) {
            float t = i * 2 * kPi / 360;
            float s = sinf(t);
            points.push_back({16 * s * s * s,
                              -(13 * cosf(t) - 5 * cosf(2 * t) -
                                2 * cosf(3 * t) - cosf(4 * t))});
        }
        return points;
    }
    if (is(L"cloud")) {
        return Union({{-.55f, .12f, .42f},
                      {-.2f, -.22f, .48f},
                      {.34f, -.14f, .46f},
                      {.62f, .14f, .37f},
                      {0, .14f, .48f},
                      {-.3f, .2f, .36f},
                      {.3f, .2f, .36f}});
    }
    if (is(L"blob")) {
        return Polar([](float a) {
            return 1 + .09f * cosf(2 * a + .6f) + .07f * cosf(3 * a + 2.1f);
        });
    }
    if (is(L"blob2")) {
        return Polar([](float a) {
            return 1 + .11f * cosf(3 * a + .5f) + .05f * cosf(5 * a + 1.3f);
        });
    }
    if (is(L"pebble")) {
        return Polar([](float a) {
            return 1 + .08f * cosf(2 * a + 2.3f) + .04f * cosf(3 * a);
        });
    }
    if (is(L"splat")) {
        return Polar([](float a) {
            return 1 + .1f * cosf(7 * a) + .07f * cosf(3 * a + 1) +
                   .05f * cosf(11 * a + 2);
        });
    }
    if (is(L"leaf")) return Box(.5f, .06f, .5f, .06f);
    if (is(L"petal")) return Box(.5f, .5f, .06f, .5f);
    if (is(L"arch")) return Box(.5f, .5f, .12f, .12f);
    if (is(L"drop")) {
        Points p{{.5f, 0}};
        Curve(p, {.65f, .2f}, {.9f, .38f}, {.9f, .6f});
        Arc(p, .5f, .6f, .4f, 0, kPi);
        Curve(p, {.1f, .38f}, {.35f, .2f}, {.5f, 0});
        return p;
    }
    if (is(L"egg")) {
        Points points;
        for (int i = 0; i < 360; i++) {
            float t = i * 2 * kPi / 360;
            points.push_back({.8f * cosf(t) * (1 + .1f * sinf(t)), sinf(t)});
        }
        return points;
    }
    if (is(L"shield")) {
        Points p{{.5f, 0}};
        Curve(p, {.65f, .08f}, {.82f, .12f}, {.98f, .12f});
        p.push_back({.98f, .5f});
        Curve(p, {.98f, .76f}, {.78f, .92f}, {.5f, 1});
        Curve(p, {.22f, .92f}, {.02f, .76f}, {.02f, .5f});
        p.push_back({.02f, .12f});
        Curve(p, {.18f, .12f}, {.35f, .08f}, {.5f, 0});
        return p;
    }
    if (is(L"ghost")) {
        Points p;
        Arc(p, .5f, .45f, .45f, kPi, kPi * 2);
        for (int i = 0; i <= 90; i++) {
            float t = 1 - i / 90.0f;
            p.push_back({.05f + .9f * t, .92f + .08f * cosf(t * 6 * kPi)});
        }
        return p;
    }
    if (is(L"cat")) {
        Points p{{.1f, .02f}};
        Curve(p, {.2f, .05f}, {.3f, .13f}, {.36f, .18f});
        Curve(p, {.45f, .15f}, {.55f, .15f}, {.64f, .18f});
        Curve(p, {.7f, .13f}, {.8f, .05f}, {.9f, .02f});
        Curve(p, {.96f, .14f}, {.99f, .35f}, {.99f, .55f});
        Curve(p, {.99f, .82f}, {.77f, .96f}, {.5f, .96f});
        Curve(p, {.23f, .96f}, {.01f, .82f}, {.01f, .55f});
        Curve(p, {.01f, .35f}, {.04f, .14f}, {.1f, .02f});
        return p;
    }
    if (is(L"bubble")) {
        Points p{{.25f, 0}, {.75f, 0}};
        Curve(p, {.89f, 0}, {1, .11f}, {1, .25f});
        p.push_back({1, .59f});
        Curve(p, {1, .73f}, {.89f, .84f}, {.75f, .84f});
        p.push_back({.42f, .84f});
        p.push_back({.13f, 1});
        p.push_back({.21f, .83f});
        Curve(p, {.09f, .8f}, {0, .7f}, {0, .59f});
        p.push_back({0, .25f});
        Curve(p, {0, .11f}, {.11f, 0}, {.25f, 0});
        return p;
    }
    if (is(L"gear")) {
        return Polar([](float a) {
            return .9f + .1f * std::clamp(3 * cosf(8 * a), -1.0f, 1.0f);
        });
    }
    if (is(L"plus")) {
        return {{.2f, 0},  {.8f, 0},  {.8f, .2f}, {1, .2f},
                {1, .8f},  {.8f, .8f}, {.8f, 1},  {.2f, 1},
                {.2f, .8f}, {0, .8f},  {0, .2f},  {.2f, .2f}};
    }
    if (is(L"stamp")) return Stamp();

    return Superellipse(4);  // squircle
}

// Scales the outline to fill a 1x1 box, keeping its proportions.
Points ShapePoints(std::wstring_view name, float cornerRadius) {
    Points points = RawShape(name, cornerRadius);

    float left = points[0].x, right = left;
    float top = points[0].y, bottom = top;
    for (auto const& p : points) {
        left = std::min(left, p.x);
        right = std::max(right, p.x);
        top = std::min(top, p.y);
        bottom = std::max(bottom, p.y);
    }

    float scale = 1 / std::max(right - left, bottom - top);
    for (auto& p : points) {
        p.x = .5f + (p.x - (left + right) / 2) * scale;
        p.y = .5f + (p.y - (top + bottom) / 2) * scale;
    }
    return points;
}

bool Inside(Points const& points, float x, float y) {
    bool inside = false;
    for (size_t i = 0, j = points.size() - 1; i < points.size(); j = i++) {
        auto a = points[i];
        auto b = points[j];
        if ((a.y > y) != (b.y > y) &&
            x < (b.x - a.x) * (y - a.y) / (b.y - a.y) + a.x) {
            inside = !inside;
        }
    }
    return inside;
}

bool SquareFits(Points const& points, float centerY, float side) {
    float half = side / 2;
    for (auto const& p : points) {
        if (fabsf(p.x - .5f) < half - .002f &&
            fabsf(p.y - centerY) < half - .002f) {
            return false;
        }
    }
    float h = half * .995f;
    for (int i = 0; i <= 16; i++) {
        float t = h * (i / 8.0f - 1);
        if (!Inside(points, .5f + t, centerY - h) ||
            !Inside(points, .5f + t, centerY + h) ||
            !Inside(points, .5f - h, centerY + t) ||
            !Inside(points, .5f + h, centerY + t)) {
            return false;
        }
    }
    return true;
}

// Largest square inside the shape, used by the Contain fit.
void FindContainSquare(Points const& points, float& side, float& centerY) {
    side = 0;
    centerY = .5f;
    // Heights closest to the middle are tried first.
    for (int i = 0; i <= 30; i++) {
        float y = .5f + (i % 2 ? 1 : -1) * ((i + 1) / 2) * .01f;
        float low = 0, high = 1;
        for (int step = 0; step < 10; step++) {
            float middle = (low + high) / 2;
            (SquareFits(points, y, middle) ? low : high) = middle;
        }
        if (low > side + .01f) {
            side = low;
            centerY = y;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Geometry

winrt::com_ptr<ID2D1Geometry> PolygonGeometry(
    std::vector<D2D1_POINT_2F> const& points) {
    winrt::com_ptr<ID2D1PathGeometry> path;
    winrt::check_hresult(g_d2dFactory->CreatePathGeometry(path.put()));

    winrt::com_ptr<ID2D1GeometrySink> sink;
    winrt::check_hresult(path->Open(sink.put()));
    sink->BeginFigure(points[0], D2D1_FIGURE_BEGIN_FILLED);
    for (size_t i = 1; i < points.size(); i++) {
        sink->AddLine(points[i]);
    }
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    winrt::check_hresult(sink->Close());

    return path.as<ID2D1Geometry>();
}

// The selected shape, stretched to width x height.
wuc::CompositionPathGeometry MakeGeometry(wuc::Compositor const& compositor,
                                          float width,
                                          float height) {
    std::vector<D2D1_POINT_2F> points;
    for (auto const& p : g_shapePoints) {
        points.push_back(D2D1::Point2F(p.x * width, p.y * height));
    }

    auto source = winrt::make<GeometrySource>(PolygonGeometry(points));
    return compositor.CreatePathGeometry(wuc::CompositionPath(source));
}

////////////////////////////////////////////////////////////////////////////////
// Visual tree

FrameworkElement ChildAt(DependencyObject const& parent, int i) {
    return Media::VisualTreeHelper::GetChild(parent, i)
        .try_as<FrameworkElement>();
}

template <typename Predicate>
FrameworkElement FindDescendant(FrameworkElement const& element,
                                Predicate const& predicate) {
    int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        auto child = ChildAt(element, i);
        if (!child) {
            continue;
        }
        if (predicate(child)) {
            return child;
        }
        if (auto found = FindDescendant(child, predicate)) {
            return found;
        }
    }
    return nullptr;
}

FrameworkElement FindByName(FrameworkElement const& element, PCWSTR name) {
    return FindDescendant(element, [name](FrameworkElement const& e) {
        return e.Name() == name;
    });
}

////////////////////////////////////////////////////////////////////////////////
// Styling

void RemoveHost(Controls::Panel const& panel,
                winrt::weak_ref<Controls::Border>& weak) {
    if (auto host = weak.get()) {
        uint32_t index;
        if (panel && panel.Children().IndexOf(host, index)) {
            panel.Children().RemoveAt(index);
        }
    }
    weak = nullptr;
}

void CancelCapture(IconState& state) {
    try {
        if (state.render) {
            state.render.Cancel();
        }
        if (state.readback) {
            state.readback.Cancel();
        }
    } catch (...) {
    }
    state.render = nullptr;
    state.readback = nullptr;
    state.capture = nullptr;
}

void Restore(IconState& state) {
    try {
        for (auto& content : state.contents) {
            if (auto element = content.element.get()) {
                if (content.sizeChangedAttached) {
                    try {
                        element.SizeChanged(content.sizeChangedToken);
                    } catch (...) {
                    }
                }
                Hosting::ElementCompositionPreview::GetElementVisual(element)
                    .Clip(nullptr);
                element.RenderTransform(content.originalTransform);
                element.RenderTransformOrigin(content.originalOrigin);
            }
        }
        auto panel = state.panel.get();
        RemoveHost(panel, state.plate);
    } catch (...) {
        Wh_Log(L"Restore error %08X", winrt::to_hresult());
    }
    state.contents.clear();
}

// Restores the icon along with anything that was hidden for it.
void Release(IconState& state) {
    Restore(state);
    CancelCapture(state);
    state.measurement = nullptr;
    state.retry = false;

    try {
        if (auto panel = state.panel.get()) {
            if (state.hidIndicator) {
                if (auto e = FindByName(panel, L"RunningIndicator")) {
                    e.ClearValue(UIElement::OpacityProperty());
                }
            }
            if (state.hidBackground) {
                if (auto e = FindByName(panel, L"BackgroundElement")) {
                    e.ClearValue(UIElement::OpacityProperty());
                }
            }
        }
    } catch (...) {
        Wh_Log(L"Release error %08X", winrt::to_hresult());
    }
    state.hidIndicator = false;
    state.hidBackground = false;
}

// An empty element inside the panel, carrying a filled composition shape.
Controls::Border MakeHost(wuc::Compositor const& compositor,
                          winrt::Windows::UI::Color color,
                          float size) {
    Controls::Border host;
    host.IsHitTestVisible(false);
    Controls::Grid::SetRowSpan(host, 16);
    Controls::Grid::SetColumnSpan(host, 16);

    auto sprite =
        compositor.CreateSpriteShape(MakeGeometry(compositor, size, size));
    sprite.FillBrush(compositor.CreateColorBrush(color));

    auto visual = compositor.CreateShapeVisual();
    visual.Size({size, size});
    visual.Shapes().Append(sprite);

    Hosting::ElementCompositionPreview::SetElementChildVisual(host, visual);
    return host;
}

// Polls the off-screen render and readback, and scans the finished pixels for
// the bounds of the opaque part of the icon. Returns true while in flight.
bool PollCapture(IconState& state) {
    if (state.render) {
        auto status = state.render.Status();
        if (status == wf::AsyncStatus::Started) {
            return true;
        }
        state.render = nullptr;
        if (status == wf::AsyncStatus::Completed) {
            try {
                state.readback = state.capture.GetPixelsAsync();
                return true;
            } catch (...) {
                Wh_Log(L"Measure error %08X", winrt::to_hresult());
            }
        }
        state.capture = nullptr;
        if (state.measurement) {
            state.measurement->done = true;
        }
        return false;
    }

    if (state.readback) {
        auto status = state.readback.Status();
        if (status == wf::AsyncStatus::Started) {
            return true;
        }
        auto finished = std::exchange(state.readback, nullptr);
        if (status == wf::AsyncStatus::Completed) {
            try {
                auto buffer = finished.GetResults();
                int width = state.capture.PixelWidth();
                int height = state.capture.PixelHeight();
                if (state.measurement && width > 0 && height > 0 &&
                    buffer.Length() >= (uint32_t)width * height * 4) {
                    const uint8_t* pixels = buffer.data();
                    int left = width, top = height, right = -1, bottom = -1;
                    for (int y = 0; y < height; y++) {
                        for (int x = 0; x < width; x++) {
                            // BGRA. Faint shadows don't count.
                            if (pixels[(y * width + x) * 4 + 3] > 40) {
                                left = std::min(left, x);
                                right = std::max(right, x);
                                top = std::min(top, y);
                                bottom = std::max(bottom, y);
                            }
                        }
                    }
                    if (right >= left && bottom >= top) {
                        state.measurement->x = (float)left / width;
                        state.measurement->y = (float)top / height;
                        state.measurement->width =
                            (float)(right - left + 1) / width;
                        state.measurement->height =
                            (float)(bottom - top + 1) / height;
                        state.measurement->found = true;
                    }
                }
            } catch (...) {
                Wh_Log(L"Measure error %08X", winrt::to_hresult());
            }
        }
        state.capture = nullptr;
        if (state.measurement) {
            state.measurement->done = true;
        }
        return false;
    }

    return false;
}

void StartCapture(IconState& state,
                  FrameworkElement const& element,
                  float extraZoom) {
    CancelCapture(state);
    state.captureElement = winrt::make_weak(element);
    state.extraZoom = extraZoom;
    try {
        state.capture = Media::Imaging::RenderTargetBitmap();
        state.render = state.capture.RenderAsync(element);
        StartCaptureTimer();
    } catch (...) {
        Wh_Log(L"Measure error %08X", winrt::to_hresult());
        state.capture = nullptr;
        state.render = nullptr;
        if (state.measurement) {
            state.measurement->done = true;
        }
    }
}

void StyleIcon(Controls::Panel const& panel,
               std::vector<FrameworkElement> const& elements,
               float shapeSize,
               float extraZoom) {
    if (!g_states || g_inStyling) {
        return;
    }
    StylingScope stylingScope;

    void* key = winrt::get_abi(panel);
    auto& state = (*g_states)[key];

    if (state.panel.get() != panel) {
        Release(state);
        state = IconState{};
        state.panel = winrt::make_weak(panel);
    }

    FrameworkElement first{nullptr};
    for (auto const& e : elements) {
        if (e.Visibility() == Visibility::Visible && e.ActualWidth() > 0 &&
            e.ActualHeight() > 0) {
            first = e;
            break;
        }
    }
    if (!first) {
        Restore(state);
        return;
    }

    if (g_settings.hideRunningIndicator) {
        if (auto e = FindByName(panel, L"RunningIndicator")) {
            e.Opacity(0);
            state.hidIndicator = true;
        }
    }
    if (g_settings.hideButtonBackground) {
        if (auto e = FindByName(panel, L"BackgroundElement")) {
            e.Opacity(0);
            state.hidBackground = true;
        }
    }

    float width = (float)first.ActualWidth();
    float height = (float)first.ActualHeight();

    // Only bitmap icons can be measured.
    auto image = first.try_as<Controls::Image>();
    if (image) {
        void* elementKey = winrt::get_abi(first);
        auto source = image.Source();
        void* sourceKey = source ? winrt::get_abi(source) : nullptr;

        if (state.measuredElement != elementKey ||
            state.measuredSource != sourceKey) {
            CancelCapture(state);
            state.retry = false;
            state.measuredElement = elementKey;
            state.measuredSource = sourceKey;
            state.measurement = nullptr;
            state.attempts = 0;
        }

        // Retry if the image wasn't ready yet.
        bool retry = false;
        if (state.measurement && state.measurement->done &&
            !state.measurement->found && state.attempts < 20) {
            state.measurement = nullptr;
            retry = true;
        }

        if (!state.measurement) {
            if (!state.contents.empty()) {
                // Measure on the next poll, once the icon is unstyled.
                Restore(state);
                if (retry) {
                    state.retry = true;
                    state.captureElement = winrt::make_weak(first);
                    state.extraZoom = extraZoom;
                    StartCaptureTimer();
                }
                return;
            }
            state.retry = false;
            state.attempts++;
            state.measurement = std::make_shared<Measurement>();
            StartCapture(state, first, extraZoom);
            return;
        }

        if (!state.measurement->done) {
            return;
        }
        state.retry = false;
    }

    bool styled = !state.contents.empty() &&
                  state.contents.size() == elements.size();
    if (styled) {
        for (size_t i = 0; i < elements.size(); i++) {
            if (state.contents[i].element.get() != elements[i] ||
                !elements[i]
                     .RenderTransform()
                     .try_as<Media::CompositeTransform>()) {
                styled = false;
            }
        }
    }

    if (styled) {
        auto current = first.TransformToVisual(panel).TransformPoint(
            {width / 2, height / 2});
        if (fabsf(width - state.width) < .5f &&
            fabsf(height - state.height) < .5f &&
            fabsf(current.X - state.translateX - state.centerX) < .5f &&
            fabsf(current.Y - state.translateY - state.centerY) < .5f) {
            auto plate = state.plate.get();
            if (!plate) {
                return;
            }

            auto origin =
                plate.TransformToVisual(panel).TransformPoint({0, 0});
            if (fabsf(origin.X - state.originX) < .5f &&
                fabsf(origin.Y - state.originY) < .5f) {
                return;
            }
        }
    }

    Restore(state);

    Measurement bounds;
    if (image && state.measurement && state.measurement->found) {
        bounds = *state.measurement;
    }

    float visibleWidth = bounds.width * width;
    float visibleHeight = bounds.height * height;
    float longSide = std::max(visibleWidth, visibleHeight);
    float shortSide = std::min(visibleWidth, visibleHeight);

    float scaleX = 1;
    float scaleY = 1;
    Fit fit = g_settings.fit;
    switch (fit) {
        case Fit::cover:
            scaleX = scaleY = shapeSize / shortSide;
            break;
        case Fit::stretch:
            scaleX = shapeSize / visibleWidth;
            scaleY = shapeSize / visibleHeight;
            break;
        case Fit::contain:
            scaleX = scaleY = shapeSize * g_containSide * .96f / longSide;
            break;
        case Fit::original:
            break;
    }
    if (fit == Fit::cover || fit == Fit::stretch) {
        scaleX *= extraZoom;
        scaleY *= extraZoom;
    }
    scaleX *= g_settings.iconScale;
    scaleY *= g_settings.iconScale;

    // Some shapes are roomier above or below their middle.
    float shiftY = fit == Fit::contain
                       ? (g_containCenterY - .5f) * shapeSize
                       : 0;

    // Offset of the visible artwork from the element's center.
    float artX = (bounds.x + bounds.width / 2 - .5f) * width;
    float artY = (bounds.y + bounds.height / 2 - .5f) * height;
    float translateX = -artX * scaleX;
    float translateY = shiftY - artY * scaleY;

    auto position = first.TransformToVisual(panel).TransformPoint(
        {width / 2, height / 2});

    state.width = width;
    state.height = height;
    state.centerX = position.X;
    state.centerY = position.Y;
    state.translateX = translateX;
    state.translateY = translateY;

    auto compositor =
        Hosting::ElementCompositionPreview::GetElementVisual(panel)
            .Compositor();

    for (auto const& element : elements) {
        float w = (float)element.ActualWidth();
        float h = (float)element.ActualHeight();

        Content content;
        content.element = winrt::make_weak(element);
        content.originalTransform = element.RenderTransform();
        content.originalOrigin = element.RenderTransformOrigin();
        content.sizeChangedToken = element.SizeChanged(
            [weakPanel = winrt::make_weak(panel),
             weakElement = winrt::make_weak(element), extraZoom](auto&&,
                                                                 auto&&) {
                if (g_unloading || g_inStyling) {
                    return;
                }
                auto p = weakPanel.get();
                auto e = weakElement.get();
                if (!p || !e) {
                    return;
                }
                try {
                    StyleIcon(p, {e}, g_settings.shapeSize, extraZoom);
                } catch (...) {
                    Wh_Log(L"Styling error %08X", winrt::to_hresult());
                }
            });
        content.sizeChangedAttached = true;
        state.contents.push_back(content);

        Media::CompositeTransform transform;
        transform.ScaleX(scaleX);
        transform.ScaleY(scaleY);
        transform.TranslateX(translateX);
        transform.TranslateY(translateY);
        element.RenderTransformOrigin({.5f, .5f});
        element.RenderTransform(transform);

        // The clip is in the element's untransformed coordinates.
        float localWidth = shapeSize / scaleX;
        float localHeight = shapeSize / scaleY;
        auto clip = compositor.CreateGeometricClip(
            MakeGeometry(compositor, localWidth, localHeight));
        clip.Offset({w / 2 - translateX / scaleX - localWidth / 2,
                     h / 2 - translateY / scaleY - localHeight / 2});
        Hosting::ElementCompositionPreview::GetElementVisual(element).Clip(
            clip);
    }

    if (g_settings.background.A) {
        auto children = panel.Children();
        uint32_t index;
        if (children.IndexOf(elements.front(), index)) {
            auto plate =
                MakeHost(compositor, g_settings.background, shapeSize);
            children.InsertAt(index, plate);
            state.plate = winrt::make_weak(plate);

            // The panel's padding shifts its children, so place the shape
            // relative to where the plate actually ended up.
            panel.UpdateLayout();
            auto origin =
                plate.TransformToVisual(panel).TransformPoint({0, 0});
            state.originX = origin.X;
            state.originY = origin.Y;

            Hosting::ElementCompositionPreview::GetElementChildVisual(plate)
                .Offset({position.X - shapeSize / 2 - origin.X,
                         position.Y - shapeSize / 2 - origin.Y, 0});
        }
    }
}

void PollCaptures() {
    if (!g_states) {
        StopCaptureTimer();
        return;
    }
    bool any = false;
    for (auto& [key, state] : *g_states) {
        if (state.render || state.readback) {
            bool work = PollCapture(state);
            if (!work) {
                if (auto panel = state.panel.get()) {
                    if (auto element = state.captureElement.get()) {
                        try {
                            StyleIcon(panel, {element}, g_settings.shapeSize,
                                      state.extraZoom);
                        } catch (...) {
                            Wh_Log(L"Styling error %08X",
                                   winrt::to_hresult());
                        }
                    }
                }
            }
        } else if (state.retry) {
            state.retry = false;
            if (auto panel = state.panel.get()) {
                if (auto element = state.captureElement.get()) {
                    try {
                        StyleIcon(panel, {element}, g_settings.shapeSize,
                                  state.extraZoom);
                    } catch (...) {
                        Wh_Log(L"Styling error %08X", winrt::to_hresult());
                    }
                }
            }
        }
        if (state.render || state.readback || state.retry) {
            any = true;
        }
    }
    if (!any) {
        StopCaptureTimer();
    }
}

void StyleButton(FrameworkElement const& button,
                 FrameworkElement const& icon,
                 float extraZoom = 1) {
    if (!icon) {
        return;
    }

    auto panel =
        Media::VisualTreeHelper::GetParent(icon).try_as<Controls::Panel>();
    if (panel) {
        StyleIcon(panel, {icon}, g_settings.shapeSize, extraZoom);
    }
}

// Separators of the Taskbar Icon Separators mod are real taskbar buttons, told
// apart by the identity of their shortcut.
bool IsSeparator(FrameworkElement const& button) {
    auto name = Automation::AutomationProperties::GetName(button);
    std::wstring_view view{name};
    return view.find(L".8F31A7D2.") != std::wstring_view::npos ||
           view.find(L"WindhawkSeparator") != std::wstring_view::npos;
}

void Walk(FrameworkElement const& element) {
    auto className = winrt::get_class_name(element);
    std::wstring_view name{className};

    try {
        if (name == L"Taskbar.TaskListButton") {
            if (!IsSeparator(element)) {
                StyleButton(element, FindByName(element, L"Icon"));
            }
            return;
        }
        // Start shares its class with Search and Task view.
        if (name == L"Taskbar.ExperienceToggleButton") {
            if (g_settings.startButton &&
                Automation::AutomationProperties::GetAutomationId(element) ==
                    L"StartButton") {
                StyleButton(element, FindByName(element, L"Icon"),
                            g_settings.startZoom);
            }
            return;
        }
    } catch (...) {
        Wh_Log(L"Styling error %08X", winrt::to_hresult());
        return;
    }

    int count = Media::VisualTreeHelper::GetChildrenCount(element);
    for (int i = 0; i < count; i++) {
        if (auto child = ChildAt(element, i)) {
            Walk(child);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Taskbar XAML root

void* CTaskBand_ITaskListWndSite_vftable;
void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;
CTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot GetXamlRoot(HWND hTaskSwWnd,
                     void* vftable,
                     CTaskBand_GetTaskbarHost_t getTaskbarHost) {
    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand) {
        return nullptr;
    }

    for (int i = 0; *(void**)taskBand != vftable; i++) {
        if (i == 20) {
            return nullptr;
        }
        taskBand = (void**)taskBand + 1;
    }

    void* sharedPtr[2]{};
    getTaskbarHost(taskBand, sharedPtr);
    if (!sharedPtr[0]) {
        return nullptr;
    }

    size_t offset = 0x10;
#if defined(_M_X64)
    // 48:83EC 28 | sub rsp,28
    // 48:83C1 48 | add rcx,48
    const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
    if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
        b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
        offset = b[7];
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
    }
#elif defined(_M_ARM64)
    // pacibsp ; stp fp, lr, [sp, #-0x10]! ; mov fp, sp ; ldr x8, [x0, #XX]!
    const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
    if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
        p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
        offset = (p[3] >> 12) & 0xFF;
    } else {
        Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
    }
#else
#error "Unsupported architecture"
#endif

    XamlRoot result{nullptr};
    auto* unknown = *(::IUnknown**)((BYTE*)sharedPtr[0] + offset);
    if (unknown) {
        FrameworkElement element{nullptr};
        unknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                winrt::put_abi(element));
        if (element) {
            result = element.XamlRoot();
        }
    }

    std__Ref_count_base__Decref_Original(sharedPtr[1]);
    return result;
}

BOOL CALLBACK StyleTaskbarWindow(HWND hWnd, LPARAM) {
    WCHAR className[32];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return TRUE;
    }

    try {
        XamlRoot root{nullptr};
        if (_wcsicmp(className, L"Shell_TrayWnd") == 0) {
            if (HWND sw = (HWND)GetProp(hWnd, L"TaskbandHWND")) {
                root = GetXamlRoot(sw, CTaskBand_ITaskListWndSite_vftable,
                                   CTaskBand_GetTaskbarHost_Original);
            }
        } else if (_wcsicmp(className, L"Shell_SecondaryTrayWnd") == 0) {
            if (HWND sw = FindWindowEx(hWnd, nullptr, L"WorkerW", nullptr)) {
                root = GetXamlRoot(
                    sw, CSecondaryTaskBand_ITaskListWndSite_vftable,
                    CSecondaryTaskBand_GetTaskbarHost_Original);
            }
        }

        if (root) {
            if (auto content = root.Content().try_as<FrameworkElement>()) {
                Walk(content);
            }
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }

    return TRUE;
}

void WalkTaskbars() {
    if (!g_states) {
        return;
    }
    EnumThreadWindows(GetCurrentThreadId(), StyleTaskbarWindow, 0);
}

void RestoreAll() {
    if (!g_states) {
        return;
    }
    for (auto& [key, state] : *g_states) {
        Release(state);
    }
    g_states->clear();
    StopCaptureTimer();
}

////////////////////////////////////////////////////////////////////////////////
// UI thread

HWND FindTaskbarWindow() {
    HWND hTaskbarWnd = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD processId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &processId) &&
                processId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));
    return hTaskbarWnd;
}

using RunFromWindowThreadProc_t = void (*)();

bool RunFromWindowThread(HWND hWnd, RunFromWindowThreadProc_t proc) {
    static const UINT msg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    DWORD threadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (!threadId) {
        return false;
    }
    if (threadId == GetCurrentThreadId()) {
        proc();
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int code, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (code == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == msg) {
                    ((RunFromWindowThreadProc_t)cwp->lParam)();
                }
            }
            return CallNextHookEx(nullptr, code, wParam, lParam);
        },
        nullptr, threadId);
    if (!hook) {
        return false;
    }

    SendMessage(hWnd, msg, 0, (LPARAM)proc);
    UnhookWindowsHookEx(hook);
    return true;
}

void StartOnUiThread() {
    if (g_states) {
        return;
    }

    try {
        if (!g_d2dFactory) {
            winrt::check_hresult(D2D1CreateFactory(
                D2D1_FACTORY_TYPE_MULTI_THREADED, &g_d2dFactory));
        }
        g_states = new std::map<void*, IconState>();
        g_started = true;
        WalkTaskbars();
    } catch (...) {
        Wh_Log(L"Start error %08X", winrt::to_hresult());
    }
}

void StopOnUiThread() {
    if (g_captureTimer) {
        g_captureTimer.Stop();
        g_captureTimer.Tick(g_captureTimerToken);
        g_captureTimer = nullptr;
    }
    g_captureTimerRunning = false;
    RestoreAll();
    delete g_states;
    g_states = nullptr;
    if (g_d2dFactory) {
        g_d2dFactory->Release();
        g_d2dFactory = nullptr;
    }
}

// Waits for the taskbar to exist, for when explorer is just starting.
DWORD WINAPI StartThread(void*) {
    do {
        if (HWND hWnd = FindTaskbarWindow()) {
            RunFromWindowThread(hWnd, StartOnUiThread);
        }
    } while (!g_started &&
             WaitForSingleObject(g_stopEvent, 1000) == WAIT_TIMEOUT);
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Settings and mod lifecycle

winrt::Windows::UI::Color ColorSetting(PCWSTR name, PCWSTR opacityName) {
    PCWSTR value = Wh_GetStringSetting(name);
    PCWSTR hex = *value == L'#' ? value + 1 : value;
    unsigned long rgb = wcstoul(hex, nullptr, 16);
    Wh_FreeStringSetting(value);

    int opacity = std::clamp(Wh_GetIntSetting(opacityName), 0, 100);
    return {(uint8_t)(opacity * 255 / 100), (uint8_t)(rgb >> 16),
            (uint8_t)(rgb >> 8), (uint8_t)rgb};
}

void LoadSettings() {
    float cornerRadius =
        std::clamp(Wh_GetIntSetting(L"cornerRadius"), 0, 50) / 100.0f;
    PCWSTR shape = Wh_GetStringSetting(L"shape");
    g_shapePoints = ShapePoints(shape, cornerRadius);
    Wh_FreeStringSetting(shape);
    FindContainSquare(g_shapePoints, g_containSide, g_containCenterY);

    PCWSTR fit = Wh_GetStringSetting(L"fitStyle");
    g_settings.fit = wcscmp(fit, L"stretch") == 0    ? Fit::stretch
                     : wcscmp(fit, L"contain") == 0  ? Fit::contain
                     : wcscmp(fit, L"original") == 0 ? Fit::original
                                                     : Fit::cover;
    Wh_FreeStringSetting(fit);

    g_settings.shapeSize =
        (float)std::clamp(Wh_GetIntSetting(L"shapeSize"), 8, 96);
    g_settings.iconScale =
        std::clamp(Wh_GetIntSetting(L"iconScale"), 10, 300) / 100.0f;
    g_settings.startZoom =
        std::clamp(Wh_GetIntSetting(L"startZoom"), 50, 200) / 100.0f;
    g_settings.background =
        ColorSetting(L"backgroundColor", L"backgroundOpacity");
    g_settings.startButton = Wh_GetIntSetting(L"startButton");
    g_settings.hideRunningIndicator =
        Wh_GetIntSetting(L"hideRunningIndicator");
    g_settings.hideButtonBackground =
        Wh_GetIntSetting(L"hideButtonBackground");
}

void ReleasePanel(Controls::Panel const& panel) {
    if (!g_states) {
        return;
    }
    auto it = g_states->find(winrt::get_abi(panel));
    if (it != g_states->end()) {
        Release(it->second);
    }
}

void UpdateTaskListButtonFromNative(void* pThis) {
    try {
        void* taskListButtonIUnknownPtr = (void**)pThis + 3;
        winrt::Windows::Foundation::IUnknown taskListButtonIUnknown;
        winrt::copy_from_abi(taskListButtonIUnknown,
                             taskListButtonIUnknownPtr);
        auto button = taskListButtonIUnknown.as<FrameworkElement>();
        if (!button) {
            return;
        }
        if (IsSeparator(button)) {
            if (auto icon = FindByName(button, L"Icon")) {
                if (auto panel = Media::VisualTreeHelper::GetParent(icon)
                                    .try_as<Controls::Panel>()) {
                    ReleasePanel(panel);
                }
            }
            return;
        }
        StyleButton(button, FindByName(button, L"Icon"));
    } catch (...) {
        Wh_Log(L"Styling error %08X", winrt::to_hresult());
    }
}

void UpdateStartButtonFromNative(void* pThis) {
    try {
        FrameworkElement button{nullptr};
        ((IUnknown**)pThis)[1]->QueryInterface(
            winrt::guid_of<FrameworkElement>(), winrt::put_abi(button));
        if (!button || !g_settings.startButton) {
            return;
        }
        if (winrt::get_class_name(button) !=
                L"Taskbar.ExperienceToggleButton" ||
            Automation::AutomationProperties::GetAutomationId(button) !=
                L"StartButton") {
            return;
        }
        StyleButton(button, FindByName(button, L"Icon"),
                    g_settings.startZoom);
    } catch (...) {
        Wh_Log(L"Styling error %08X", winrt::to_hresult());
    }
}

using TaskListButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateVisualStates_t
    TaskListButton_UpdateVisualStates_Original;
void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    TaskListButton_UpdateVisualStates_Original(pThis);
    if (g_unloading || g_inStyling || !g_states) {
        return;
    }
    UpdateTaskListButtonFromNative(pThis);
}

using TaskListButton_Icon_t = void(WINAPI*)(void* pThis,
                                            LONG_PTR randomAccessStream);
TaskListButton_Icon_t TaskListButton_Icon_Original;
void WINAPI TaskListButton_Icon_Hook(void* pThis,
                                      LONG_PTR randomAccessStream) {
    TaskListButton_Icon_Original(pThis, randomAccessStream);
    if (g_unloading || g_inStyling || !g_states) {
        return;
    }
    UpdateTaskListButtonFromNative(pThis);
}

using ExperienceToggleButton_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
ExperienceToggleButton_UpdateButtonPadding_t
    ExperienceToggleButton_UpdateButtonPadding_Original;
void WINAPI ExperienceToggleButton_UpdateButtonPadding_Hook(void* pThis) {
    ExperienceToggleButton_UpdateButtonPadding_Original(pThis);
    if (g_unloading || g_inStyling || !g_states) {
        return;
    }
    UpdateStartButtonFromNative(pThis);
}

bool HookTaskbarViewDllSymbols(HMODULE module) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
            &TaskListButton_UpdateVisualStates_Original,
            TaskListButton_UpdateVisualStates_Hook,
        },
        {
            {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::Icon(struct winrt::Windows::Storage::Streams::IRandomAccessStream))"},
            &TaskListButton_Icon_Original,
            TaskListButton_Icon_Hook,
        },
        {
            {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateButtonPadding(void))"},
            &ExperienceToggleButton_UpdateButtonPadding_Original,
            ExperienceToggleButton_UpdateButtonPadding_Hook,
        },
    };

    if (!HookSymbols(module, hooks, ARRAYSIZE(hooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }
    return true;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }
    return module;
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module && !g_unloading && !g_taskbarViewDllLoaded &&
        GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);
        if (HookTaskbarViewDllSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
    return module;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        return false;
    }

    // taskbar.dll
    WindhawkUtils::SYMBOL_HOOK hooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };

    return HookSymbols(module, hooks, ARRAYSIZE(hooks));
}

BOOL Wh_ModInit() {
    LoadSettings();
    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoaded = true;
        if (!HookTaskbarViewDllSymbols(taskbarViewModule)) {
            return FALSE;
        }
    } else {
        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pLoadLibraryExW = (decltype(&LoadLibraryExW))GetProcAddress(
            kernelBaseModule, "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pLoadLibraryExW, LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_thread = CreateThread(nullptr, 0, StartThread, nullptr, 0, nullptr);
}

void Wh_ModUninit() {
    g_unloading = true;
    if (g_thread) {
        SetEvent(g_stopEvent);
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        CloseHandle(g_stopEvent);
    }

    if (HWND hWnd = FindTaskbarWindow()) {
        RunFromWindowThread(hWnd, StopOnUiThread);
    }

    // The geometry sources are objects of this DLL that composition holds for
    // as long as a path lives, and the paths are released on the taskbar
    // thread. Wait until the last one is gone.
    while (g_liveGeometrySources.load() > 0) {
        Sleep(10);
    }
}

void Wh_ModSettingsChanged() {
    if (HWND hWnd = FindTaskbarWindow()) {
        RunFromWindowThread(hWnd, [] {
            RestoreAll();
            LoadSettings();
            WalkTaskbars();
        });
    }
}

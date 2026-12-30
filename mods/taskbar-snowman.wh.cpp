// ==WindhawkMod==
// @id taskbar-snowman
// @name Taskbar Snowman
// @description A playful winter sandbox on your taskbar. Grow and throw snowballs, build snow constructions, enjoy falling snow, and decorate your creations with colorful holiday garlands.
// @version 0.6.2
// @author prbadash-lab
// @github https://github.com/prbadash-lab
// @include explorer.exe
// @architecture x86-64
// @compilerOptions -lgdiplus -lgdi32
// @license MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Taskbar Snowman

Bring a little winter fun to your Windows taskbar!

- Create and stack snowballs freely.
- Roll, drag, and throw snowballs.
- Enjoy animated snowfall.
- Build your own snow constructions.
- Decorate snowballs with colorful holiday garlands.
- Rotate garlands using the mouse wheel.

Have fun creating your own winter scene!
*/
// ==/WindhawkModReadme==

#include <windows.h>
#include <windowsx.h>
#include <gdiplus.h>
#include <windhawk_api.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

using namespace Gdiplus;

namespace {

constexpr wchar_t kOverlayClass[] = L"WindhawkTaskbarSnowmanOverlayV2";
constexpr UINT_PTR kTimerId = 1;
constexpr UINT kFrameIntervalMs = 16;

constexpr float kMinRadius = 9.0f;
constexpr float kMaxRadius = 42.0f;
constexpr float kGrowthPerPixel = 0.028f;
constexpr float kGravity = 780.0f;

constexpr size_t kMaxBalls = 120;
constexpr size_t kFlakeCount = 95;

constexpr int kExtraHeight = 142;
constexpr int kLightCount = 12;

constexpr float kPi = 3.14159265f;
constexpr float kGarlandWheelStep = kPi / 15.0f;

struct Snowball {
    float x = 0;
    float y = 0;
    float vx = 0;
    float vy = 0;
    float radius = kMinRadius;

    int stackLevel = 0;
    int attachedTo = -1;

    float attachedOffsetX = 0;
    float attachedOffsetY = 0;

    float garlandRotation = 0;

    bool dragging = false;
    bool hasGarland = false;
};

struct Snowflake {
    float x = 0;
    float y = 0;
    float speed = 0;
    float drift = 0;
    float size = 1.5f;
    float phase = 0;
};

HANDLE g_stopEvent = nullptr;
HANDLE g_thread = nullptr;
HWND g_overlay = nullptr;
ULONG_PTR g_gdiplusToken = 0;

std::vector<Snowball> g_balls;
std::vector<Snowflake> g_flakes;

int g_activeBall = -1;
bool g_dragging = false;

float g_dragOffsetX = 0;
float g_dragOffsetY = 0;

float g_lastMouseX = 0;
float g_lastMouseY = 0;

float g_mouseVelocityX = 0;
float g_mouseVelocityY = 0;

float g_overlayWidth = 0;
float g_overlayHeight = 0;

float g_groundY = 0;
float g_snowLineY = 0;

float g_virtualLeft = 0;
float g_virtualTop = 0;

float g_rollDistance = 0;
float g_spawnTimer = 0;

DWORD g_lastTick = 0;
uint32_t g_rng = 0xA53C91E7u;


// ------------------------------------------------------------
// RANDOM
// ------------------------------------------------------------

uint32_t RandomU32() {
    g_rng = g_rng * 1664525u + 1013904223u;
    return g_rng;
}

float RandomFloat(float minValue, float maxValue) {
    const float unit =
        static_cast<float>((RandomU32() >> 8) & 0x00FFFFFFu) /
        static_cast<float>(0x01000000u);

    return minValue + (maxValue - minValue) * unit;
}


// ------------------------------------------------------------
// SNOWFALL
// ------------------------------------------------------------

void InitFlakes() {
    g_flakes.clear();
    g_flakes.reserve(kFlakeCount);

    for (size_t i = 0; i < kFlakeCount; ++i) {
        Snowflake flake;

        flake.x = RandomFloat(
            0.0f,
            std::max(1.0f, g_overlayWidth)
        );

        flake.y = RandomFloat(
            std::max(0.0f, g_snowLineY),
            std::max(g_snowLineY + 1.0f, g_groundY - 4.0f)
        );

        flake.speed = RandomFloat(22.0f, 68.0f);
        flake.drift = RandomFloat(-10.0f, 10.0f);
        flake.size = RandomFloat(0.8f, 2.0f);
        flake.phase = RandomFloat(0.0f, 6.28f);

        g_flakes.push_back(flake);
    }
}

void SpawnSnowball() {
    if (g_overlayWidth < kMinRadius * 2.0f ||
        g_balls.size() >= kMaxBalls) {
        return;
    }

    Snowball ball;

    ball.x = RandomFloat(
        kMinRadius + 2.0f,
        std::max(
            kMinRadius + 2.0f,
            g_overlayWidth - kMinRadius - 2.0f
        )
    );

    ball.y = g_snowLineY;
    ball.vx = RandomFloat(-12.0f, 12.0f);
    ball.vy = RandomFloat(18.0f, 42.0f);
    ball.radius = RandomFloat(7.0f, 10.0f);

    g_balls.push_back(ball);
}


// ------------------------------------------------------------
// SNOWBALL SELECTION
// ------------------------------------------------------------

int HitBall(float x, float y) {
    for (int i = static_cast<int>(g_balls.size()) - 1; i >= 0; --i) {
        const auto& ball = g_balls[static_cast<size_t>(i)];

        const float dx = x - ball.x;
        const float dy = y - ball.y;
        const float hitRadius = ball.radius + 5.0f;

        if (dx * dx + dy * dy <= hitRadius * hitRadius) {
            return i;
        }
    }

    return -1;
}


// ------------------------------------------------------------
// GARLAND RENDERING
// ------------------------------------------------------------

void DrawGarland(Graphics& graphics, const Snowball& ball) {
    if (!ball.hasGarland) {
        return;
    }

    const float r = ball.radius;

    const Color lightColors[kLightCount] = {
        Color(255, 255, 75, 75),
        Color(255, 255, 190, 65),
        Color(255, 100, 235, 125),
        Color(255, 90, 175, 255),
        Color(255, 210, 105, 255),
        Color(255, 255, 100, 145),
        Color(255, 255, 220, 95),
        Color(255, 100, 240, 210),
        Color(255, 255, 120, 80),
        Color(255, 145, 145, 255),
        Color(255, 120, 235, 110),
        Color(255, 255, 155, 210)
    };

    const float centerY = ball.y + r * 0.08f;
    const float horizontalRadius = r * 0.83f;
    const float verticalRadius = r * 0.38f;

    const float rotation = ball.garlandRotation;

    const float cosRotation = std::cos(rotation);
    const float sinRotation = std::sin(rotation);

    PointF wirePoints[kLightCount + 1];

    for (int i = 0; i <= kLightCount; ++i) {
        const float angle =
            -kPi * 0.12f +
            (kPi * 1.24f) *
            static_cast<float>(i) /
            static_cast<float>(kLightCount);

        const float baseX =
            std::cos(angle) * horizontalRadius;

        const float baseY =
            std::sin(angle) * verticalRadius;

        const float rotatedX =
            baseX * cosRotation - baseY * sinRotation;

        const float rotatedY =
            baseX * sinRotation + baseY * cosRotation;

        wirePoints[i] = PointF(
            ball.x + rotatedX,
            centerY + rotatedY
        );
    }

    Pen wire(
        Color(255, 105, 78, 55),
        std::max(1.0f, r * 0.035f)
    );

    wire.SetLineJoin(LineJoinRound);

    graphics.DrawLines(
        &wire,
        wirePoints,
        kLightCount + 1
    );

    for (int i = 0; i < kLightCount; ++i) {
        const PointF& point = wirePoints[i];

        const float lightRadius = std::max(2.0f, r * 0.095f);
        const Color color = lightColors[i];

        SolidBrush glow(
            Color(
                55,
                color.GetR(),
                color.GetG(),
                color.GetB()
            )
        );

        graphics.FillEllipse(
            &glow,
            RectF(
                point.X - lightRadius * 2.0f,
                point.Y - lightRadius * 2.0f,
                lightRadius * 4.0f,
                lightRadius * 4.0f
            )
        );

        SolidBrush bulb(color);

        graphics.FillEllipse(
            &bulb,
            RectF(
                point.X - lightRadius,
                point.Y - lightRadius,
                lightRadius * 2.0f,
                lightRadius * 2.0f
            )
        );

        SolidBrush reflection(Color(210, 255, 255, 255));

        graphics.FillEllipse(
            &reflection,
            RectF(
                point.X - lightRadius * 0.45f,
                point.Y - lightRadius * 0.5f,
                lightRadius * 0.65f,
                lightRadius * 0.65f
            )
        );
    }
}


// ------------------------------------------------------------
// SNOWBALL RENDERING
// ------------------------------------------------------------

void DrawSnowball(Graphics& graphics, const Snowball& ball) {
    const float r = ball.radius;

    RectF shadow(
        ball.x - r * 0.85f + 2.0f,
        ball.y - r * 0.78f + 4.0f,
        r * 1.7f,
        r * 1.55f
    );

    SolidBrush shadowBrush(Color(55, 20, 35, 48));
    graphics.FillEllipse(&shadowBrush, shadow);

    RectF body(
        ball.x - r,
        ball.y - r,
        r * 2.0f,
        r * 2.0f
    );

    LinearGradientBrush bodyBrush(
        body,
        Color(255, 255, 255, 255),
        Color(255, 183, 213, 235),
        LinearGradientModeVertical
    );

    Pen outline(Color(225, 125, 165, 190), 1.25f);

    graphics.FillEllipse(&bodyBrush, body);
    graphics.DrawEllipse(&outline, body);

    SolidBrush highlight(Color(185, 255, 255, 255));

    graphics.FillEllipse(
        &highlight,
        RectF(
            ball.x - r * 0.52f,
            ball.y - r * 0.58f,
            r * 0.62f,
            std::max(2.0f, r * 0.27f)
        )
    );

    if (ball.stackLevel >= 2 &&
        ball.attachedTo >= 0 &&
        std::abs(ball.attachedOffsetX) < r * 0.45f &&
        ball.attachedOffsetY < -r * 0.65f &&
        r >= 11.0f) {

        SolidBrush dark(Color(255, 45, 54, 65));

        const float eyeY = ball.y - r * 0.20f;

        graphics.FillEllipse(
            &dark,
            RectF(ball.x - r * 0.35f, eyeY, 3.2f, 3.2f)
        );

        graphics.FillEllipse(
            &dark,
            RectF(ball.x + r * 0.18f, eyeY, 3.2f, 3.2f)
        );

        PointF nose[] = {
            PointF(ball.x + r * 0.02f, ball.y + r * 0.02f),
            PointF(ball.x + r * 0.55f, ball.y + r * 0.12f),
            PointF(ball.x + r * 0.02f, ball.y + r * 0.22f)
        };

        SolidBrush orange(Color(255, 235, 135, 55));
        graphics.FillPolygon(&orange, nose, 3);
    }

    if (ball.stackLevel == 1 &&
        ball.attachedTo >= 0 &&
        std::abs(ball.attachedOffsetX) < r * 0.45f &&
        ball.attachedOffsetY < -r * 0.65f &&
        r >= 11.0f) {

        SolidBrush buttons(Color(255, 65, 75, 82));

        for (int i = 0; i < 3; ++i) {
            const float by = ball.y - r * 0.30f + i * r * 0.30f;

            graphics.FillEllipse(
                &buttons,
                RectF(ball.x - 1.8f, by, 3.6f, 3.6f)
            );
        }
    }

    DrawGarland(graphics, ball);
}


// ------------------------------------------------------------
// SMALL SNOW DRIFTS
// ------------------------------------------------------------

void DrawSnowDrifts(Graphics& graphics) {
    SolidBrush snowShadow(Color(45, 80, 105, 120));
    SolidBrush snowBase(Color(170, 235, 243, 250));
    SolidBrush snowHighlight(Color(190, 255, 255, 255));

    const float bottom = g_overlayHeight - 3.0f;

    const PointF positions[] = {
        PointF(g_overlayWidth * 0.10f, bottom - 5.0f),
        PointF(g_overlayWidth * 0.28f, bottom - 3.0f),
        PointF(g_overlayWidth * 0.51f, bottom - 6.0f),
        PointF(g_overlayWidth * 0.73f, bottom - 4.0f),
        PointF(g_overlayWidth * 0.91f, bottom - 5.0f)
    };

    const float widths[] = {
        34.0f, 25.0f, 39.0f, 29.0f, 35.0f
    };

    for (int i = 0; i < 5; ++i) {
        const float x = positions[i].X;
        const float y = positions[i].Y;
        const float w = widths[i];

        graphics.FillEllipse(
            &snowShadow,
            RectF(x - w * 0.5f, y + 2.0f, w, 10.0f)
        );

        graphics.FillEllipse(
            &snowBase,
            RectF(x - w * 0.5f, y, w, 9.0f)
        );

        graphics.FillEllipse(
            &snowHighlight,
            RectF(x - w * 0.25f, y + 1.0f, w * 0.5f, 3.0f)
        );
    }
}


// ------------------------------------------------------------
// ATTACHMENT SYSTEM
// ------------------------------------------------------------

bool IsDescendantOf(int candidateIndex, int ancestorIndex) {
    int current = candidateIndex;

    for (int depth = 0; depth < static_cast<int>(g_balls.size()); ++depth) {
        if (current < 0 ||
            current >= static_cast<int>(g_balls.size())) {
            return false;
        }

        current = g_balls[static_cast<size_t>(current)].attachedTo;

        if (current == ancestorIndex) {
            return true;
        }
    }

    return false;
}

void UpdateAttachedBalls() {
    const int count = static_cast<int>(g_balls.size());

    for (int depth = 1; depth <= count; ++depth) {
        for (int i = 0; i < count; ++i) {
            auto& ball = g_balls[static_cast<size_t>(i)];

            if (ball.attachedTo < 0) {
                continue;
            }

            if (ball.attachedTo >= count || ball.attachedTo == i) {
                ball.attachedTo = -1;
                ball.stackLevel = 0;
                ball.attachedOffsetX = 0;
                ball.attachedOffsetY = 0;
                continue;
            }

            const auto& parent =
                g_balls[static_cast<size_t>(ball.attachedTo)];

            if (parent.stackLevel != depth - 1) {
                continue;
            }

            ball.x = parent.x + ball.attachedOffsetX;
            ball.y = parent.y + ball.attachedOffsetY;
            ball.vx = parent.vx;
            ball.vy = parent.vy;
            ball.stackLevel = depth;
        }
    }
}

void TryStackBall(int ballIndex) {
    if (ballIndex < 0 ||
        ballIndex >= static_cast<int>(g_balls.size())) {
        return;
    }

    auto& moving = g_balls[static_cast<size_t>(ballIndex)];

    int targetIndex = -1;
    float bestGap = 1.0e9f;

    for (int i = 0; i < static_cast<int>(g_balls.size()); ++i) {
        if (i == ballIndex) {
            continue;
        }

        if (IsDescendantOf(i, ballIndex)) {
            continue;
        }

        const auto& target = g_balls[static_cast<size_t>(i)];

        if (target.dragging) {
            continue;
        }

        const float dx = moving.x - target.x;
        const float dy = moving.y - target.y;
        const float distance = std::sqrt(dx * dx + dy * dy);
        const float touchDistance = moving.radius + target.radius;
        const float gap = distance - touchDistance;

        if (gap <= 22.0f && gap < bestGap) {
            bestGap = gap;
            targetIndex = i;
        }
    }

    if (targetIndex >= 0) {
        auto& target = g_balls[static_cast<size_t>(targetIndex)];

        float dx = moving.x - target.x;
        float dy = moving.y - target.y;
        float distance = std::sqrt(dx * dx + dy * dy);

        if (distance < 0.001f) {
            dx = 1.0f;
            dy = 0.0f;
            distance = 1.0f;
        }

        const float nx = dx / distance;
        const float ny = dy / distance;
        const float touchDistance = moving.radius + target.radius;

        moving.attachedTo = targetIndex;
        moving.attachedOffsetX = nx * touchDistance;
        moving.attachedOffsetY = ny * touchDistance;
        moving.stackLevel = target.stackLevel + 1;

        moving.x = target.x + moving.attachedOffsetX;
        moving.y = target.y + moving.attachedOffsetY;
        moving.vx = target.vx;
        moving.vy = target.vy;

        UpdateAttachedBalls();
    } else {
        moving.attachedTo = -1;
        moving.stackLevel = 0;
        moving.attachedOffsetX = 0;
        moving.attachedOffsetY = 0;
    }
}


// ------------------------------------------------------------
// OVERLAY POSITION
// ------------------------------------------------------------

void UpdateOverlayPosition() {
    HWND taskbar = FindWindowW(L"Shell_TrayWnd", nullptr);

    if (!taskbar || !IsWindow(taskbar)) {
        return;
    }

    RECT taskbarRect{};

    if (!GetWindowRect(taskbar, &taskbarRect)) {
        return;
    }

    const int left = taskbarRect.left;
    const int top = taskbarRect.top - kExtraHeight;
    const int width = taskbarRect.right - taskbarRect.left;

    const int screenBottom = GetSystemMetrics(SM_CYSCREEN);
    const int height = screenBottom - top;

    if (width <= 0 || height <= 0) {
        return;
    }

    const bool changed =
        std::abs(static_cast<float>(width) - g_overlayWidth) > 0.5f ||
        std::abs(static_cast<float>(height) - g_overlayHeight) > 0.5f ||
        std::abs(static_cast<float>(left) - g_virtualLeft) > 0.5f ||
        std::abs(static_cast<float>(top) - g_virtualTop) > 0.5f;

    g_virtualLeft = static_cast<float>(left);
    g_virtualTop = static_cast<float>(top);

    g_overlayWidth = static_cast<float>(width);
    g_overlayHeight = static_cast<float>(height);

    g_groundY = static_cast<float>(height);
    g_snowLineY = 2.0f;

    SetWindowPos(
        g_overlay,
        HWND_TOPMOST,
        left,
        top,
        width,
        height,
        SWP_NOACTIVATE | SWP_SHOWWINDOW
    );

    if (changed) {
        InitFlakes();
    }
}


// ------------------------------------------------------------
// RENDER
// ------------------------------------------------------------

void Render() {
    if (!g_overlay ||
        g_overlayWidth <= 0 ||
        g_overlayHeight <= 0) {
        return;
    }

    Bitmap frame(
        static_cast<INT>(g_overlayWidth),
        static_cast<INT>(g_overlayHeight),
        PixelFormat32bppPARGB
    );

    Graphics graphics(&frame);

    graphics.SetSmoothingMode(SmoothingModeAntiAlias);
    graphics.SetCompositingQuality(CompositingQualityHighQuality);

    graphics.Clear(Color(0, 0, 0, 0));

    for (const auto& flake : g_flakes) {
        const float twinkle =
            0.75f + 0.25f * std::sin(flake.phase);

        SolidBrush brush(
            Color(
                static_cast<BYTE>(150.0f + 90.0f * twinkle),
                245,
                250,
                255
            )
        );

        graphics.FillEllipse(
            &brush,
            RectF(flake.x, flake.y, flake.size, flake.size)
        );
    }

    DrawSnowDrifts(graphics);

    for (const auto& ball : g_balls) {
        DrawSnowball(graphics, ball);
    }

    Rect rect(
        0,
        0,
        static_cast<INT>(g_overlayWidth),
        static_cast<INT>(g_overlayHeight)
    );

    BitmapData data{};

    if (frame.LockBits(
            &rect,
            ImageLockModeRead,
            PixelFormat32bppPARGB,
            &data) != Ok) {
        return;
    }

    BITMAPINFO bmi{};

    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = static_cast<LONG>(g_overlayWidth);
    bmi.bmiHeader.biHeight = -static_cast<LONG>(g_overlayHeight);
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* dibBits = nullptr;

    HBITMAP dib = CreateDIBSection(
        nullptr,
        &bmi,
        DIB_RGB_COLORS,
        &dibBits,
        nullptr,
        0
    );

    if (!dib || !dibBits) {
        if (dib) {
            DeleteObject(dib);
        }

        frame.UnlockBits(&data);
        return;
    }

    for (int y = 0; y < static_cast<int>(g_overlayHeight); ++y) {
        const auto* src =
            static_cast<const BYTE*>(data.Scan0) + y * data.Stride;

        auto* dst =
            static_cast<BYTE*>(dibBits) +
            static_cast<size_t>(y) *
            static_cast<size_t>(g_overlayWidth) * 4;

        std::memcpy(
            dst,
            src,
            static_cast<size_t>(g_overlayWidth) * 4
        );
    }

    frame.UnlockBits(&data);

    HDC screenDc = GetDC(nullptr);
    HDC memoryDc = CreateCompatibleDC(screenDc);

    if (!screenDc || !memoryDc) {
        if (memoryDc) {
            DeleteDC(memoryDc);
        }

        if (screenDc) {
            ReleaseDC(nullptr, screenDc);
        }

        DeleteObject(dib);
        return;
    }

    HGDIOBJ oldBitmap = SelectObject(memoryDc, dib);

    POINT source{0, 0};

    SIZE size{
        static_cast<LONG>(g_overlayWidth),
        static_cast<LONG>(g_overlayHeight)
    };

    RECT windowRect{};
    GetWindowRect(g_overlay, &windowRect);

    POINT destination{
        windowRect.left,
        windowRect.top
    };

    BLENDFUNCTION blend{
        AC_SRC_OVER,
        0,
        255,
        AC_SRC_ALPHA
    };

    UpdateLayeredWindow(
        g_overlay,
        screenDc,
        &destination,
        &size,
        memoryDc,
        &source,
        0,
        &blend,
        ULW_ALPHA
    );

    SelectObject(memoryDc, oldBitmap);

    DeleteDC(memoryDc);
    ReleaseDC(nullptr, screenDc);

    DeleteObject(dib);
}


// ------------------------------------------------------------
// PHYSICS
// ------------------------------------------------------------

void UpdatePhysics(float dt) {
    for (auto& flake : g_flakes) {
        flake.y += flake.speed * dt;

        flake.x +=
            (flake.drift + std::sin(flake.phase) * 7.0f) * dt;

        flake.phase += dt * 1.8f;

        if (flake.y > g_groundY - 2.0f ||
            flake.x < -5.0f ||
            flake.x > g_overlayWidth + 5.0f) {

            flake.x = RandomFloat(
                0.0f,
                std::max(1.0f, g_overlayWidth)
            );

            flake.y = RandomFloat(
                std::max(0.0f, g_snowLineY - 18.0f),
                std::max(1.0f, g_snowLineY)
            );

            flake.speed = RandomFloat(22.0f, 68.0f);
            flake.drift = RandomFloat(-10.0f, 10.0f);
            flake.size = RandomFloat(0.8f, 2.0f);
        }
    }

    g_spawnTimer += dt;

    if (g_spawnTimer >= 2.25f) {
        g_spawnTimer = 0;
        SpawnSnowball();
    }

    for (auto& ball : g_balls) {
        if (ball.dragging || ball.attachedTo >= 0) {
            continue;
        }

        ball.vy += kGravity * dt;

        ball.x += ball.vx * dt;
        ball.y += ball.vy * dt;

        if (ball.x - ball.radius < 0) {
            ball.x = ball.radius;
            ball.vx = std::abs(ball.vx) * 0.55f;
        } else if (ball.x + ball.radius > g_overlayWidth) {
            ball.x = g_overlayWidth - ball.radius;
            ball.vx = -std::abs(ball.vx) * 0.55f;
        }

        const float floorY = g_groundY - ball.radius;

        if (ball.y >= floorY) {
            ball.y = floorY;

            if (std::abs(ball.vy) > 45.0f) {
                ball.vy = -ball.vy * 0.22f;
            } else {
                ball.vy = 0;
            }

            ball.vx *= 0.91f;

            if (std::abs(ball.vx) < 4.0f) {
                ball.vx = 0;
            }
        }
    }

    for (size_t i = 0; i < g_balls.size(); ++i) {
        for (size_t j = i + 1; j < g_balls.size(); ++j) {
            auto& a = g_balls[i];
            auto& b = g_balls[j];

            if (a.dragging || b.dragging ||
                a.attachedTo >= 0 || b.attachedTo >= 0) {
                continue;
            }

            const float dx = b.x - a.x;
            const float dy = b.y - a.y;

            const float distanceSq = dx * dx + dy * dy;
            const float minDistance = a.radius + b.radius;

            if (distanceSq <= 0.01f ||
                distanceSq >= minDistance * minDistance) {
                continue;
            }

            const float distance = std::sqrt(distanceSq);

            const float nx = dx / distance;
            const float ny = dy / distance;

            const float overlap = minDistance - distance;

            a.x -= nx * overlap * 0.5f;
            a.y -= ny * overlap * 0.5f;

            b.x += nx * overlap * 0.5f;
            b.y += ny * overlap * 0.5f;

            const float relative =
                (b.vx - a.vx) * nx +
                (b.vy - a.vy) * ny;

            if (relative < 0) {
                const float impulse = -relative * 0.28f;

                a.vx -= impulse * nx;
                a.vy -= impulse * ny;

                b.vx += impulse * nx;
                b.vy += impulse * ny;
            }
        }
    }

    UpdateAttachedBalls();
}


// ------------------------------------------------------------
// DRAGGING AND THROWING
// ------------------------------------------------------------

void FinishDrag() {
    if (g_activeBall >= 0 &&
        g_activeBall < static_cast<int>(g_balls.size())) {

        auto& ball = g_balls[static_cast<size_t>(g_activeBall)];

        ball.dragging = false;

        TryStackBall(g_activeBall);

        if (ball.attachedTo < 0) {
            ball.vx = std::clamp(
                g_mouseVelocityX * 0.72f,
                -850.0f,
                850.0f
            );

            ball.vy = std::clamp(
                g_mouseVelocityY * 0.72f,
                -850.0f,
                850.0f
            );

            if (std::abs(ball.vx) < 35.0f &&
                std::abs(ball.vy) < 35.0f) {
                ball.vx = 0;
                ball.vy = 0;
            }
        }
    }

    g_activeBall = -1;
    g_dragging = false;
}


// ------------------------------------------------------------
// WINDOW PROCEDURE
// ------------------------------------------------------------

LRESULT CALLBACK OverlayWndProc(
    HWND hwnd,
    UINT message,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (message) {

    case WM_TIMER: {
        const DWORD now = GetTickCount();

        float dt = g_lastTick
            ? static_cast<float>(now - g_lastTick) / 1000.0f
            : 0.016f;

        g_lastTick = now;

        dt = std::clamp(dt, 0.001f, 0.045f);

        UpdateOverlayPosition();
        UpdatePhysics(dt);
        Render();

        return 0;
    }

    case WM_NCHITTEST: {
        POINT point{
            GET_X_LPARAM(lParam),
            GET_Y_LPARAM(lParam)
        };

        ScreenToClient(hwnd, &point);

        return HitBall(
            static_cast<float>(point.x),
            static_cast<float>(point.y)
        ) >= 0 ? HTCLIENT : HTTRANSPARENT;
    }

    case WM_RBUTTONDOWN: {
        const float x = static_cast<float>(GET_X_LPARAM(lParam));
        const float y = static_cast<float>(GET_Y_LPARAM(lParam));

        const int hit = HitBall(x, y);

        if (hit >= 0) {
            auto& ball = g_balls[static_cast<size_t>(hit)];

            ball.hasGarland = !ball.hasGarland;

            Render();

            return 0;
        }

        break;
    }

    case WM_MOUSEWHEEL: {
        POINT point{
            GET_X_LPARAM(lParam),
            GET_Y_LPARAM(lParam)
        };

        ScreenToClient(hwnd, &point);

        const int hit = HitBall(
            static_cast<float>(point.x),
            static_cast<float>(point.y)
        );

        if (hit >= 0) {
            auto& ball = g_balls[static_cast<size_t>(hit)];

            if (ball.hasGarland) {
                const short delta = GET_WHEEL_DELTA_WPARAM(wParam);

                const float steps =
                    static_cast<float>(delta) /
                    static_cast<float>(WHEEL_DELTA);

                ball.garlandRotation +=
                    steps * kGarlandWheelStep;

                ball.garlandRotation = std::fmod(
                    ball.garlandRotation,
                    2.0f * kPi
                );

                Render();

                return 0;
            }
        }

        break;
    }

    case WM_LBUTTONDOWN: {
        const float x = static_cast<float>(GET_X_LPARAM(lParam));
        const float y = static_cast<float>(GET_Y_LPARAM(lParam));

        const int hit = HitBall(x, y);

        if (hit >= 0) {
            g_activeBall = hit;
            g_dragging = true;

            auto& ball = g_balls[static_cast<size_t>(hit)];

            ball.dragging = true;

            ball.attachedTo = -1;
            ball.stackLevel = 0;
            ball.attachedOffsetX = 0;
            ball.attachedOffsetY = 0;

            g_dragOffsetX = ball.x - x;
            g_dragOffsetY = ball.y - y;

            g_lastMouseX = x;
            g_lastMouseY = y;

            g_mouseVelocityX = 0;
            g_mouseVelocityY = 0;

            g_rollDistance = 0;

            UpdateAttachedBalls();

            SetCapture(hwnd);

            return 0;
        }

        break;
    }

    case WM_MOUSEMOVE:
        if (g_dragging &&
            g_activeBall >= 0 &&
            g_activeBall < static_cast<int>(g_balls.size())) {

            const float x = static_cast<float>(GET_X_LPARAM(lParam));
            const float y = static_cast<float>(GET_Y_LPARAM(lParam));

            const float dx = x - g_lastMouseX;
            const float dy = y - g_lastMouseY;

            g_mouseVelocityX = dx * 60.0f;
            g_mouseVelocityY = dy * 60.0f;

            g_lastMouseX = x;
            g_lastMouseY = y;

            auto& ball = g_balls[static_cast<size_t>(g_activeBall)];

            const float targetX = std::clamp(
                x + g_dragOffsetX,
                ball.radius + 1.0f,
                std::max(
                    ball.radius + 1.0f,
                    g_overlayWidth - ball.radius - 1.0f
                )
            );

            const float targetY = std::clamp(
                y + g_dragOffsetY,
                ball.radius + 1.0f,
                std::max(
                    ball.radius + 1.0f,
                    g_overlayHeight - ball.radius - 1.0f
                )
            );

            const float nearGround =
                std::abs((targetY + ball.radius) - g_groundY);

            if (nearGround <= 15.0f) {
                g_rollDistance += std::sqrt(dx * dx + dy * dy);

                const float growth =
                    g_rollDistance * kGrowthPerPixel;

                if (growth >= 0.35f) {
                    ball.radius = std::min(
                        kMaxRadius,
                        ball.radius + growth
                    );

                    g_rollDistance = 0.0f;
                }
            }

            ball.x = std::clamp(
                targetX,
                ball.radius + 1.0f,
                std::max(
                    ball.radius + 1.0f,
                    g_overlayWidth - ball.radius - 1.0f
                )
            );

            ball.y = std::clamp(
                targetY,
                ball.radius + 1.0f,
                std::max(
                    ball.radius + 1.0f,
                    g_overlayHeight - ball.radius - 1.0f
                )
            );

            UpdateAttachedBalls();

            Render();

            return 0;
        }

        break;

    case WM_LBUTTONUP:
        if (g_dragging) {
            ReleaseCapture();

            FinishDrag();
            Render();

            return 0;
        }

        break;

    case WM_CAPTURECHANGED:
        if (g_dragging) {
            FinishDrag();
        }

        return 0;

    case WM_ERASEBKGND:
        return 1;

    case WM_DESTROY:
        KillTimer(hwnd, kTimerId);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, message, wParam, lParam);
}


// ------------------------------------------------------------
// OVERLAY THREAD
// ------------------------------------------------------------

DWORD WINAPI OverlayThread(void*) {
    GdiplusStartupInput startupInput;

    if (GdiplusStartup(
            &g_gdiplusToken,
            &startupInput,
            nullptr) != Ok) {
        return 1;
    }

    g_rng ^= GetTickCount();

    WNDCLASSEXW wc{};

    wc.cbSize = sizeof(wc);
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpfnWndProc = OverlayWndProc;
    wc.lpszClassName = kOverlayClass;

    RegisterClassExW(&wc);

    g_overlay = CreateWindowExW(
        WS_EX_LAYERED |
        WS_EX_TOOLWINDOW |
        WS_EX_TOPMOST |
        WS_EX_NOACTIVATE,
        kOverlayClass,
        L"Taskbar Snowman",
        WS_POPUP,
        0,
        0,
        1,
        1,
        nullptr,
        nullptr,
        wc.hInstance,
        nullptr
    );

    if (!g_overlay) {
        GdiplusShutdown(g_gdiplusToken);
        return 1;
    }

    UpdateOverlayPosition();

    InitFlakes();
    SpawnSnowball();

    SetTimer(
        g_overlay,
        kTimerId,
        kFrameIntervalMs,
        nullptr
    );

    g_lastTick = GetTickCount();

    Render();

    MSG msg{};

    while (WaitForSingleObject(g_stopEvent, 0) != WAIT_OBJECT_0) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        Sleep(2);
    }

    if (IsWindow(g_overlay)) {
        DestroyWindow(g_overlay);
    }

    UnregisterClassW(kOverlayClass, wc.hInstance);

    GdiplusShutdown(g_gdiplusToken);

    g_overlay = nullptr;

    return 0;
}

} // namespace


// ------------------------------------------------------------
// WINDHAWK ENTRY POINTS
// ------------------------------------------------------------

BOOL Wh_ModInit() {
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);

    if (!g_stopEvent) {
        Wh_Log(L"Taskbar Snowman: failed to create stop event");
        return FALSE;
    }

    g_thread = CreateThread(
        nullptr,
        0,
        OverlayThread,
        nullptr,
        0,
        nullptr
    );

    if (!g_thread) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;

        Wh_Log(L"Taskbar Snowman: failed to create overlay thread");

        return FALSE;
    }

    Wh_Log(L"Taskbar Snowman 0.6.2 initialized");

    return TRUE;
}

void Wh_ModUninit() {
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }

    if (g_thread) {
        WaitForSingleObject(g_thread, 5000);

        CloseHandle(g_thread);
        g_thread = nullptr;
    }

    if (g_stopEvent) {
        CloseHandle(g_stopEvent);
        g_stopEvent = nullptr;
    }
}

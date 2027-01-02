// ==WindhawkMod==
// @id              mono-tray-icons
// @name            Mono Tray Icons
// @description     Makes the app icons in your tray black or white
// @version         1.0.0
// @author          Artistro08
// @github          https://github.com/artistro08
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lcomctl32 -lgdi32 -lshell32 -luser32 -ladvapi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Mono Tray Icons

Makes the colorful app icons next to your Windows clock black or white.

![Tray icons before and after](https://raw.githubusercontent.com/artistro08/mono-tray-icons/main/screenshot.png)

- Icons that are already black and white stay as they are.
- If an app comes with its own black and white icon, that one is used.
- Notification dots and warning badges keep their color.
- Icons switch between black and white to suit a light or dark taskbar.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- iconColor: auto
  $name: Icon color
  $description: Automatic uses white icons on a dark taskbar and black icons on a light one.
  $options:
  - auto: Automatic
  - white: White
  - black: Black
- keepBadgeColor: true
  $name: Keep badge colors
  $description: Leaves notification dots and warning badges in their original color. The rest of the icon is still mono.
- excludedApps: [""]
  $name: Excluded apps
  $description: Apps that keep their original icon. Use the .exe name, for example Discord.exe.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <shellapi.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <compare>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

// =========================================================================
// PIXELS
// =========================================================================

template <typename T>
struct Grid {
    int width  = 0;
    int height = 0;
    std::vector<T> cells;

    Grid() = default;
    Grid(int width, int height) : width(width), height(height), cells(static_cast<size_t>(width) * height) {}

    T& At(int x, int y) { return cells[static_cast<size_t>(y) * width + x]; }
    const T& At(int x, int y) const { return cells[static_cast<size_t>(y) * width + x]; }

    bool Contains(int x, int y) const { return x >= 0 && y >= 0 && x < width && y < height; }
    bool IsEmpty() const { return cells.empty(); }
    int LongestSide() const { return std::max(width, height); }
};

using Image = Grid<DWORD>;  // ARGB, not premultiplied
using Mask  = Grid<BYTE>;

/// Right and bottom are exclusive
struct Box {
    int left   = 0;
    int top    = 0;
    int right  = 0;
    int bottom = 0;

    int Width() const { return right - left; }
    int Height() const { return bottom - top; }
    bool IsEmpty() const { return Width() <= 0 || Height() <= 0; }
    bool Contains(int x, int y) const { return x >= left && x < right && y >= top && y < bottom; }

    void Include(int x, int y) {
        if (IsEmpty()) {
            *this = {x, y, x + 1, y + 1};
            return;
        }

        left   = std::min(left, x);
        top    = std::min(top, y);
        right  = std::max(right, x + 1);
        bottom = std::max(bottom, y + 1);
    }
};

int Alpha(DWORD pixel) { return pixel >> 24; }
int Red(DWORD pixel) { return (pixel >> 16) & 0xFF; }
int Green(DWORD pixel) { return (pixel >> 8) & 0xFF; }
int Blue(DWORD pixel) { return pixel & 0xFF; }

bool IsVisible(DWORD pixel) { return Alpha(pixel) > 128; }

/// Perceived brightness, 0 to 1
float Luma(DWORD pixel) {
    return (0.299f * Red(pixel) + 0.587f * Green(pixel) + 0.114f * Blue(pixel)) / 255.0f;
}

/// Color strength, 0 (gray) to 255
int Chroma(DWORD pixel) {
    const auto [weakest, strongest] = std::minmax({Red(pixel), Green(pixel), Blue(pixel)});
    return strongest - weakest;
}

/// Hue in degrees, 0 for gray
float Hue(DWORD pixel) {
    const float chroma = Chroma(pixel);

    if (chroma == 0) {
        return 0;
    }

    const int red       = Red(pixel);
    const int green     = Green(pixel);
    const int blue      = Blue(pixel);
    const int strongest = std::max({red, green, blue});

    if (strongest == red) {
        const float hue = (green - blue) / chroma * 60;
        return hue < 0 ? hue + 360 : hue;
    }

    if (strongest == green) {
        return ((blue - red) / chroma + 2) * 60;
    }

    return ((red - green) / chroma + 4) * 60;
}

float HueDistance(float a, float b) {
    const float distance = std::fabs(a - b);
    return std::min(distance, 360 - distance);
}

int ColorDistance(DWORD a, DWORD b) {
    return std::abs(Red(a) - Red(b)) + std::abs(Green(a) - Green(b)) + std::abs(Blue(a) - Blue(b));
}

float SmoothStep(float from, float to, float value) {
    const float t = std::clamp((value - from) / (to - from), 0.0f, 1.0f);
    return t * t * (3 - 2 * t);
}

BYTE ScaleAlpha(DWORD pixel, float factor) {
    return static_cast<BYTE>(std::lround(factor * Alpha(pixel)));
}

// =========================================================================
// READING AND CREATING ICONS
// =========================================================================

struct BitmapDeleter {
    void operator()(HBITMAP bitmap) const { DeleteObject(bitmap); }
};

struct IconDeleter {
    void operator()(HICON icon) const { DestroyIcon(icon); }
};

struct ModuleDeleter {
    void operator()(HMODULE module) const { FreeLibrary(module); }
};

using UniqueBitmap = std::unique_ptr<std::remove_pointer_t<HBITMAP>, BitmapDeleter>;
using UniqueIcon   = std::unique_ptr<std::remove_pointer_t<HICON>, IconDeleter>;
using UniqueModule = std::unique_ptr<std::remove_pointer_t<HMODULE>, ModuleDeleter>;

constexpr int kMaxSourceSize  = 1024;
constexpr int kMaxWorkingSize = 64;  // The tray never shows icons larger than this

DWORD AveragePixels(const Image& image, const Box& area) {
    unsigned long long alpha = 0, red = 0, green = 0, blue = 0;

    for (int y = area.top; y < area.bottom; y++) {
        for (int x = area.left; x < area.right; x++) {
            const DWORD pixel = image.At(x, y);

            alpha += Alpha(pixel);
            red   += Red(pixel) * Alpha(pixel);
            green += Green(pixel) * Alpha(pixel);
            blue  += Blue(pixel) * Alpha(pixel);
        }
    }

    if (!alpha) {
        return 0;
    }

    const auto averageAlpha = static_cast<DWORD>(alpha / (area.Width() * area.Height()));

    return averageAlpha << 24 | static_cast<DWORD>(red / alpha) << 16 | static_cast<DWORD>(green / alpha) << 8 |
           static_cast<DWORD>(blue / alpha);
}

Image ShrinkToWorkingSize(const Image& source) {
    const float scale = static_cast<float>(kMaxWorkingSize) / source.LongestSide();
    Image result(std::max(1, static_cast<int>(source.width * scale)), std::max(1, static_cast<int>(source.height * scale)));

    for (int y = 0; y < result.height; y++) {
        for (int x = 0; x < result.width; x++) {
            Box area;
            area.left   = x * source.width / result.width;
            area.top    = y * source.height / result.height;
            area.right  = std::max(area.left + 1, (x + 1) * source.width / result.width);
            area.bottom = std::max(area.top + 1, (y + 1) * source.height / result.height);

            result.At(x, y) = AveragePixels(source, area);
        }
    }

    return result;
}

std::optional<Image> ReadBitmap(HBITMAP bitmap, int width, int height) {
    Image image(width, height);

    BITMAPINFO format{};
    format.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    format.bmiHeader.biWidth       = width;
    format.bmiHeader.biHeight      = -height;  // Top row first
    format.bmiHeader.biPlanes      = 1;
    format.bmiHeader.biBitCount    = 32;
    format.bmiHeader.biCompression = BI_RGB;

    HDC dc             = GetDC(nullptr);
    const int rowsRead = GetDIBits(dc, bitmap, 0, height, image.cells.data(), &format, DIB_RGB_COLORS);
    ReleaseDC(nullptr, dc);

    return rowsRead == height ? std::optional(std::move(image)) : std::nullopt;
}

/// Returns nothing for icons that can't be read, and for mask-only icons, which are always black and white
std::optional<Image> ReadIcon(HICON icon) {
    ICONINFO info{};

    if (!icon || !GetIconInfo(icon, &info)) {
        return std::nullopt;
    }

    const UniqueBitmap color(info.hbmColor);
    const UniqueBitmap mask(info.hbmMask);
    BITMAP size{};

    if (!color || !GetObjectW(color.get(), sizeof(size), &size) || size.bmWidth > kMaxSourceSize || size.bmHeight > kMaxSourceSize) {
        return std::nullopt;
    }

    std::optional<Image> image = ReadBitmap(color.get(), size.bmWidth, size.bmHeight);

    if (!image) {
        return std::nullopt;
    }

    // Old icon formats have no alpha channel and store transparency in the mask instead
    if (std::ranges::all_of(image->cells, [](DWORD pixel) { return Alpha(pixel) == 0; })) {
        const std::optional<Image> transparency = ReadBitmap(mask.get(), size.bmWidth, size.bmHeight);

        if (!transparency) {
            return std::nullopt;
        }

        for (size_t i = 0; i < image->cells.size(); i++) {
            const bool isTransparent = transparency->cells[i] & 0xFFFFFF;
            image->cells[i]          = isTransparent ? 0 : image->cells[i] | 0xFF000000;
        }
    }

    return image->LongestSide() > kMaxWorkingSize ? ShrinkToWorkingSize(*image) : image;
}

UniqueIcon CreateIconFromImage(const Image& image) {
    const int maskStride = (image.width + 15) / 16 * 2;
    const std::vector<BYTE> emptyMask(static_cast<size_t>(maskStride) * image.height);

    const UniqueBitmap color(CreateBitmap(image.width, image.height, 1, 32, image.cells.data()));
    const UniqueBitmap mask(CreateBitmap(image.width, image.height, 1, 1, emptyMask.data()));

    if (!color || !mask) {
        return nullptr;
    }

    ICONINFO info{};
    info.fIcon    = TRUE;
    info.hbmColor = color.get();
    info.hbmMask  = mask.get();

    return UniqueIcon(CreateIconIndirect(&info));
}

// =========================================================================
// BADGE DETECTION
// =========================================================================

constexpr float kBadgeSearchArea     = 0.6f;  // Part of the icon's width and height searched per corner
constexpr float kBadgeMinArea        = 0.04f;  // Relative to the icon
constexpr float kBadgeMaxArea        = 0.32f;
constexpr float kBadgeMaxCornerGap   = 1 / 6.0f;
constexpr float kBadgeMinFill        = 0.45f;  // Relative to the badge's bounding box
constexpr float kBadgeMaxAspectRatio = 1.6f;
constexpr float kBadgeMaxStrayPixels = 0.1f;  // Badge-colored pixels elsewhere, relative to the badge
constexpr float kBadgeMinHueDistance = 60;
constexpr int kBadgeMinEdgeContrast  = 130;  // In ColorDistance() units

struct Corner {
    bool isRight;
    bool isTop;
};

struct Badge {
    Mask pixels;
    Box bounds;
    int pixelCount = 0;
};

bool IsVivid(DWORD pixel) { return IsVisible(pixel) && Chroma(pixel) > 90; }

Box GetCornerBox(const Image& image, Corner corner) {
    const int width  = static_cast<int>(image.width * kBadgeSearchArea);
    const int height = static_cast<int>(image.height * kBadgeSearchArea);
    const int left   = corner.isRight ? image.width - width : 0;
    const int top    = corner.isTop ? 0 : image.height - height;

    return {left, top, left + width, top + height};
}

/// The colors of an icon, leaving out one corner
struct Surroundings {
    bool canHaveBadge = false;
    std::optional<float> mainHue;  // Empty for black and white surroundings
};

Surroundings DescribeSurroundings(const Image& image, const Box& corner) {
    constexpr int kHueBins          = 12;
    constexpr float kBinDegrees     = 360.0f / kHueBins;
    constexpr float kMinColoredPart = 0.1f;
    constexpr float kMinMainHuePart = 0.9f;

    std::array<int, kHueBins> hueCounts{};
    int visible = 0;
    int vivid   = 0;

    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
            const DWORD pixel = image.At(x, y);

            if (corner.Contains(x, y) || !IsVisible(pixel)) {
                continue;
            }

            visible++;

            if (IsVivid(pixel)) {
                vivid++;
                hueCounts[static_cast<int>(Hue(pixel) / kBinDegrees) % kHueBins]++;
            }
        }
    }

    if (!visible) {
        return {};
    }

    if (vivid <= visible * kMinColoredPart) {
        return {true, std::nullopt};
    }

    const int mainBin       = static_cast<int>(std::ranges::max_element(hueCounts) - hueCounts.begin());
    const int previousBin   = (mainBin + kHueBins - 1) % kHueBins;
    const int nextBin       = (mainBin + 1) % kHueBins;
    const int mainHuePixels = hueCounts[previousBin] + hueCounts[mainBin] + hueCounts[nextBin];

    // In a multicolored logo, yet another color doesn't mean there's a badge
    if (mainHuePixels < vivid * kMinMainHuePart) {
        return {};
    }

    return {true, (mainBin + 0.5f) * kBinDegrees};
}

/// Collects the pixels in a corner whose color doesn't occur in the rest of the icon
std::optional<Badge> CollectBadgePixels(const Image& image, const Box& corner, std::optional<float> mainHue) {
    Badge badge{Mask(image.width, image.height), {}, 0};
    int strayPixels = 0;

    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
            const DWORD pixel = image.At(x, y);

            if (!IsVivid(pixel) || (mainHue && HueDistance(Hue(pixel), *mainHue) < kBadgeMinHueDistance)) {
                continue;
            }

            if (!corner.Contains(x, y)) {
                strayPixels++;
                continue;
            }

            badge.pixels.At(x, y) = 1;
            badge.bounds.Include(x, y);
            badge.pixelCount++;
        }
    }

    if (!badge.pixelCount || strayPixels > badge.pixelCount * kBadgeMaxStrayPixels) {
        return std::nullopt;
    }

    return badge;
}

/// A badge is a filled, roughly square blob that reaches its corner
bool IsBadgeShaped(const Badge& badge, const Image& image, Corner corner) {
    const Box& bounds    = badge.bounds;
    const float iconArea = static_cast<float>(image.width) * image.height;
    const float boxArea  = static_cast<float>(bounds.Width()) * bounds.Height();

    const int gapX = corner.isRight ? image.width - bounds.right : bounds.left;
    const int gapY = corner.isTop ? bounds.top : image.height - bounds.bottom;

    // The extra pixel keeps rounding from ruling out badges on small icons
    return badge.pixelCount >= iconArea * kBadgeMinArea &&
           badge.pixelCount <= iconArea * kBadgeMaxArea &&
           badge.pixelCount >= boxArea * kBadgeMinFill &&
           bounds.Width() <= bounds.Height() * kBadgeMaxAspectRatio + 1 &&
           bounds.Height() <= bounds.Width() * kBadgeMaxAspectRatio + 1 &&
           gapX <= std::max(1.0f, image.width * kBadgeMaxCornerGap) &&
           gapY <= std::max(1.0f, image.height * kBadgeMaxCornerGap);
}

/// Tells a badge from a color gradient. Compares pixels two apart, because the edge itself is smoothed.
bool HasSharpEdge(const Badge& badge, const Image& image) {
    constexpr std::array<POINT, 4> kDirections{{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}};

    int edges    = 0;
    int contrast = 0;

    for (int y = badge.bounds.top; y < badge.bounds.bottom; y++) {
        for (int x = badge.bounds.left; x < badge.bounds.right; x++) {
            if (!badge.pixels.At(x, y)) {
                continue;
            }

            for (const POINT& direction : kDirections) {
                const int outerX = x + direction.x * 2;
                const int outerY = y + direction.y * 2;

                if (!image.Contains(outerX, outerY) || badge.pixels.At(x + direction.x, y + direction.y) ||
                    badge.pixels.At(outerX, outerY) || !IsVisible(image.At(outerX, outerY))) {
                    continue;
                }

                edges++;
                contrast += ColorDistance(image.At(x, y), image.At(outerX, outerY));
            }
        }
    }

    return !edges || contrast / edges >= kBadgeMinEdgeContrast;
}

/// Adds what's inside the badge, such as a number or an exclamation mark
void FillBadge(Badge& badge) {
    for (int y = badge.bounds.top; y < badge.bounds.bottom; y++) {
        const std::span row(&badge.pixels.At(0, y), badge.pixels.width);
        const auto first = std::ranges::find(row, 1);
        const auto last  = std::find(row.rbegin(), row.rend(), 1).base();

        if (first != row.end()) {
            std::fill(first, last, 1);
        }
    }
}

/// Finds a notification dot or warning badge: a compact patch in one corner with a color of its own.
/// Returns an empty mask when there's none.
Mask FindBadge(const Image& image) {
    constexpr std::array<Corner, 4> kCorners{{{false, false}, {true, false}, {false, true}, {true, true}}};

    for (const Corner corner : kCorners) {
        const Box cornerBox             = GetCornerBox(image, corner);
        const Surroundings surroundings = DescribeSurroundings(image, cornerBox);

        if (!surroundings.canHaveBadge) {
            continue;
        }

        std::optional<Badge> badge = CollectBadgePixels(image, cornerBox, surroundings.mainHue);

        if (badge && IsBadgeShaped(*badge, image, corner) && HasSharpEdge(*badge, image)) {
            FillBadge(*badge);
            return std::move(badge->pixels);
        }
    }

    return {};
}

// =========================================================================
// MONO CONVERSION
// =========================================================================

/// A mono icon without its color: only how opaque each pixel is
struct MonoIcon {
    Mask opacity;
    Mask badge;               // Empty when the icon has no badge
    bool isMonoBody = false;  // Everything except the badge was already black and white
};

bool IsSet(const Mask& mask, int x, int y) { return !mask.IsEmpty() && mask.At(x, y); }

/// True when practically nothing visible has a color. Pixels set in the ignored mask don't count.
bool IsMono(const Image& image, const Mask& ignored = {}) {
    constexpr int kMinChroma         = 40;
    constexpr double kMaxColoredPart = 0.02;

    long long total   = 0;
    long long colored = 0;

    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
            if (IsSet(ignored, x, y)) {
                continue;
            }

            const DWORD pixel = image.At(x, y);
            total += Alpha(pixel);

            if (Chroma(pixel) * Alpha(pixel) / 255 > kMinChroma) {
                colored += Alpha(pixel);
            }
        }
    }

    return colored <= total * kMaxColoredPart;
}

bool IsOnOutline(const Image& image, int x, int y) {
    constexpr int kMinAlpha = 64;

    for (int nearY = y - 1; nearY <= y + 1; nearY++) {
        for (int nearX = x - 1; nearX <= x + 1; nearX++) {
            if (!image.Contains(nearX, nearY) || Alpha(image.At(nearX, nearY)) < kMinAlpha) {
                return true;
            }
        }
    }

    return false;
}

/// Brightness of the visible pixels accepted by the filter, in no particular order
template <typename Filter>
std::vector<float> CollectLumas(const Image& image, Filter isIncluded) {
    std::vector<float> lumas;

    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
            if (IsVisible(image.At(x, y)) && isIncluded(x, y)) {
                lumas.push_back(Luma(image.At(x, y)));
            }
        }
    }

    return lumas;
}

float Median(std::vector<float> values, float fallback) {
    if (values.empty()) {
        return fallback;
    }

    const auto middle = values.begin() + values.size() / 2;
    std::ranges::nth_element(values, middle);
    return *middle;
}

/// Pixels that match the brightness of the outline stay solid and the ones that contrast with it are cut out.
/// On a dark background it's the other way around, so the artwork is what remains.
Mask BuildBodyOpacity(const Image& image, const Mask& badge) {
    constexpr float kDarkBackground     = 0.28f;
    constexpr float kMinArtworkContrast = 0.25f;
    constexpr float kMinOutlineOpacity  = 0.45f;  // Keeps the silhouette in one piece

    const auto isBody        = [&](int x, int y) { return !IsSet(badge, x, y); };
    const auto isBodyOutline = [&](int x, int y) { return isBody(x, y) && IsOnOutline(image, x, y); };

    const std::vector<float> bodyLumas = CollectLumas(image, isBody);
    const float outlineLuma            = Median(CollectLumas(image, isBodyOutline), 1);
    const float brightestLuma          = bodyLumas.empty() ? 0 : std::ranges::max(bodyLumas);
    const float artworkContrast        = brightestLuma - outlineLuma;
    const bool hasDarkBackground       = outlineLuma < kDarkBackground && artworkContrast > kMinArtworkContrast;

    Mask opacity(image.width, image.height);

    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
            const DWORD pixel    = image.At(x, y);
            const float contrast = Luma(pixel) - outlineLuma;
            float solidity;

            if (hasDarkBackground) {
                solidity = SmoothStep(0.25f, 0.7f, contrast / artworkContrast);
            } else {
                solidity = 1 - SmoothStep(0.15f, 0.42f, std::fabs(contrast));

                if (IsOnOutline(image, x, y)) {
                    solidity = std::max(solidity, kMinOutlineOpacity);
                }
            }

            opacity.At(x, y) = ScaleAlpha(pixel, solidity);
        }
    }

    return opacity;
}

Mask GetAlphaMask(const Image& image) {
    Mask alpha(image.width, image.height);
    std::ranges::transform(image.cells, alpha.cells.begin(), Alpha);
    return alpha;
}

/// The badge plus the gap that separates it from the rest of the icon
Mask GetBadgeClearance(const Mask& badge) {
    const int gap = std::max(1, static_cast<int>(std::lround(badge.LongestSide() / 16.0)));
    Mask clearance(badge.width, badge.height);

    for (int y = 0; y < badge.height; y++) {
        for (int x = 0; x < badge.width; x++) {
            if (!badge.At(x, y)) {
                continue;
            }

            for (int nearY = y - gap; nearY <= y + gap; nearY++) {
                for (int nearX = x - gap; nearX <= x + gap; nearX++) {
                    if (clearance.Contains(nearX, nearY)) {
                        clearance.At(nearX, nearY) = 1;
                    }
                }
            }
        }
    }

    return clearance;
}

/// Draws a solid badge with its number or symbol cut out
void DrawBadge(Mask& opacity, const Image& image, const Mask& badge, const Mask& clearance) {
    const float badgeLuma = Median(CollectLumas(image, [&](int x, int y) { return IsSet(badge, x, y); }), 1);

    for (int y = 0; y < image.height; y++) {
        for (int x = 0; x < image.width; x++) {
            const DWORD pixel = image.At(x, y);

            if (badge.At(x, y)) {
                const float contrast = std::fabs(Luma(pixel) - badgeLuma);
                opacity.At(x, y)     = ScaleAlpha(pixel, 1 - SmoothStep(0.2f, 0.45f, contrast));
            } else if (clearance.At(x, y)) {
                opacity.At(x, y) = 0;
            }
        }
    }
}

MonoIcon BuildMonoIcon(const Image& image) {
    MonoIcon icon;
    icon.badge = FindBadge(image);

    if (icon.badge.IsEmpty()) {
        icon.opacity = BuildBodyOpacity(image, icon.badge);
        return icon;
    }

    const Mask clearance = GetBadgeClearance(icon.badge);
    icon.isMonoBody      = IsMono(image, clearance);
    icon.opacity         = icon.isMonoBody ? GetAlphaMask(image) : BuildBodyOpacity(image, icon.badge);
    DrawBadge(icon.opacity, image, icon.badge, clearance);

    return icon;
}

/// The original provides the parts that keep their own look: a body that's already mono and, if wanted, the badge
Image ColorizeMonoIcon(const MonoIcon& icon, const Image& original, bool isBlack, bool keepBadgeColor) {
    if (icon.isMonoBody) {
        // The badge matches the body, which keeps its own shade
        isBlack = Median(CollectLumas(original, [&](int x, int y) { return !IsSet(icon.badge, x, y); }), 1) < 0.5f;
    }

    const DWORD color = isBlack ? 0x000000 : 0xFFFFFF;
    Image result(icon.opacity.width, icon.opacity.height);

    for (int y = 0; y < result.height; y++) {
        for (int x = 0; x < result.width; x++) {
            const BYTE opacity      = icon.opacity.At(x, y);
            const bool keepOriginal = IsSet(icon.badge, x, y) ? keepBadgeColor : icon.isMonoBody && opacity;

            result.At(x, y) = keepOriginal ? original.At(x, y) : static_cast<DWORD>(opacity) << 24 | color;
        }
    }

    return result;
}

// =========================================================================
// COMPARING ICON SHAPES
// =========================================================================

/// A shape cropped to its content and scaled to a fixed size, so icons of any size can be compared
struct Signature {
    static constexpr int kSize = 16;

    float aspectRatio = 0;
    Mask shape{kSize, kSize};
};

std::optional<Signature> MakeSignature(const Mask& opacity) {
    constexpr int kMinOpacity     = 48;
    constexpr int kMinContentSize = 6;  // Anything smaller can't be compared reliably
    constexpr int kSamplesPerAxis = 4;

    Box content;

    for (int y = 0; y < opacity.height; y++) {
        for (int x = 0; x < opacity.width; x++) {
            if (opacity.At(x, y) > kMinOpacity) {
                content.Include(x, y);
            }
        }
    }

    if (content.Width() < kMinContentSize || content.Height() < kMinContentSize) {
        return std::nullopt;
    }

    // Center of a sample, as a position within the content from 0 to 1
    const auto getSamplePosition = [](int cell, int sample) {
        return (cell + (sample + 0.5f) / kSamplesPerAxis) / Signature::kSize;
    };

    Signature signature;
    signature.aspectRatio = static_cast<float>(content.Width()) / content.Height();

    for (int y = 0; y < Signature::kSize; y++) {
        for (int x = 0; x < Signature::kSize; x++) {
            int sum = 0;

            for (int sampleY = 0; sampleY < kSamplesPerAxis; sampleY++) {
                for (int sampleX = 0; sampleX < kSamplesPerAxis; sampleX++) {
                    sum += opacity.At(content.left + static_cast<int>(getSamplePosition(x, sampleX) * content.Width()),
                                      content.top + static_cast<int>(getSamplePosition(y, sampleY) * content.Height()));
                }
            }

            signature.shape.At(x, y) = static_cast<BYTE>(sum / (kSamplesPerAxis * kSamplesPerAxis));
        }
    }

    return signature;
}

/// Returns how much two shapes overlap, 0 to 1. One clearly different area is enough for a 0, so an icon for
/// another state (muted, paused, disconnected) isn't mistaken for the current one.
float CompareSignatures(const Signature& a, const Signature& b) {
    constexpr float kMaxAspectDifference = 1.2f;
    constexpr int kAreaSize              = 4;
    constexpr int kMaxAreaDifference     = 255 * kAreaSize * kAreaSize * 3 / 10;

    if (a.aspectRatio > b.aspectRatio * kMaxAspectDifference || b.aspectRatio > a.aspectRatio * kMaxAspectDifference) {
        return 0;
    }

    int overlap = 0;
    int total   = 0;

    for (int areaY = 0; areaY < Signature::kSize; areaY += kAreaSize) {
        for (int areaX = 0; areaX < Signature::kSize; areaX += kAreaSize) {
            int difference = 0;

            for (int y = areaY; y < areaY + kAreaSize; y++) {
                for (int x = areaX; x < areaX + kAreaSize; x++) {
                    const auto [lower, higher] = std::minmax({a.shape.At(x, y), b.shape.At(x, y)});

                    overlap    += lower;
                    total      += higher;
                    difference += a.shape.At(x, y) - b.shape.At(x, y);
                }
            }

            if (std::abs(difference) > kMaxAreaDifference) {
                return 0;
            }
        }
    }

    return total ? static_cast<float>(overlap) / total : 0;
}

// =========================================================================
// MONO ICONS INSIDE AN .EXE
// =========================================================================

constexpr int kMaxIconsPerExe = 128;

struct ExeIcon {
    MonoIcon icon;
    Signature signature;
};

/// Finds the mono icons in an .exe. The file is only mapped as data, none of its code runs.
std::vector<ExeIcon> FindMonoIconsInExe(const std::wstring& exePath, int iconSize) {
    const UniqueModule module(LoadLibraryExW(exePath.c_str(), nullptr, LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE));

    if (!module) {
        Wh_Log(L"Can't open %s: error %u", exePath.c_str(), GetLastError());
        return {};
    }

    struct Search {
        int iconSize;
        int checkedCount = 0;
        std::vector<ExeIcon> found;
    } search{iconSize};

    const auto checkIconGroup = [](HMODULE module, LPCWSTR, LPWSTR groupName, LONG_PTR param) -> BOOL {
        Search& search = *reinterpret_cast<Search*>(param);

        HANDLE handle = LoadImageW(module, groupName, IMAGE_ICON, search.iconSize, search.iconSize, LR_DEFAULTCOLOR);
        const UniqueIcon icon(static_cast<HICON>(handle));
        const std::optional<Image> image = ReadIcon(icon.get());

        if (image && IsMono(*image)) {
            MonoIcon monoIcon                        = BuildMonoIcon(*image);
            const std::optional<Signature> signature = MakeSignature(monoIcon.opacity);

            if (signature) {
                search.found.push_back({std::move(monoIcon), *signature});
            }
        }

        return ++search.checkedCount < kMaxIconsPerExe;
    };

    EnumResourceNamesW(module.get(), RT_GROUP_ICON, checkIconGroup, reinterpret_cast<LONG_PTR>(&search));

    return std::move(search.found);
}

/// Returns the .exe's mono version of an icon, or null when it doesn't have one
const MonoIcon* FindExeVersion(const std::vector<ExeIcon>& exeIcons, const Image& original, const MonoIcon& generated) {
    constexpr float kMinSimilarity = 0.72f;

    // The icons in the .exe don't have the badge that's being shown now
    if (exeIcons.empty() || !generated.badge.IsEmpty()) {
        return nullptr;
    }

    // An app's mono icon shows either the whole icon, or only the artwork without its background
    Mask artwork(original.width, original.height);

    for (size_t i = 0; i < artwork.cells.size(); i++) {
        artwork.cells[i] = static_cast<BYTE>(std::max(0, Alpha(original.cells[i]) - generated.opacity.cells[i]));
    }

    const std::array signatures{MakeSignature(generated.opacity), MakeSignature(artwork)};

    const MonoIcon* bestMatch = nullptr;
    float bestSimilarity      = kMinSimilarity;

    for (const ExeIcon& exeIcon : exeIcons) {
        for (const std::optional<Signature>& signature : signatures) {
            const float similarity = signature ? CompareSignatures(*signature, exeIcon.signature) : 0;

            if (similarity > bestSimilarity) {
                bestSimilarity = similarity;
                bestMatch      = &exeIcon.icon;
            }
        }
    }

    return bestMatch;
}

// =========================================================================
// STATE
// =========================================================================

enum class IconColor { Auto, White, Black };

struct Settings {
    IconColor iconColor = IconColor::Auto;
    bool keepBadgeColor = true;
    std::vector<std::wstring> excludedApps;
};

/// Identifies a tray icon the way Explorer does: by GUID if it has one, otherwise by window and ID
struct TrayIconKey {
    HWND window = nullptr;
    UINT id     = 0;
    std::optional<GUID> guid;

    bool operator==(const TrayIconKey& other) const {
        if (guid && other.guid) {
            return IsEqualGUID(*guid, *other.guid);
        }

        return !guid && !other.guid && window == other.window && id == other.id;
    }
};

/// A colored tray icon. The original is stored as pixels, because icon handles are a limited resource.
struct TrackedIcon {
    TrayIconKey key;
    std::wstring exePath;
    Image original;
};

struct ExeSearch {
    std::wstring exePath;
    int iconSize = 0;

    auto operator<=>(const ExeSearch&) const = default;
};

struct ExeSearchResult {
    ExeSearch search;
    std::vector<ExeIcon> icons;
};

enum Command : WPARAM { kReloadSettings = 1, kRefreshIcons, kApplySearchResults };

std::atomic<HWND> g_taskbar{nullptr};
std::atomic<bool> g_isUnloading{false};
UINT g_commandMessage = 0;
decltype(&CreateWindowExW) CreateWindowExW_Original;

// Used on the taskbar thread only
Settings g_settings;
bool g_isLightTaskbar = false;
std::vector<TrackedIcon> g_trackedIcons;
std::map<ExeSearch, std::vector<ExeIcon>> g_exeIcons;  // Has an entry for every search that was started

// Shared with the search thread
PTP_WORK g_searchWork = nullptr;
std::mutex g_searchMutex;
std::vector<ExeSearch> g_pendingSearches;
std::vector<ExeSearchResult> g_searchResults;

Settings ReadSettings() {
    Settings settings;

    const auto iconColor = WindhawkUtils::StringSetting::make(L"iconColor");

    if (!wcscmp(iconColor.get(), L"white")) {
        settings.iconColor = IconColor::White;
    } else if (!wcscmp(iconColor.get(), L"black")) {
        settings.iconColor = IconColor::Black;
    }

    settings.keepBadgeColor = Wh_GetIntSetting(L"keepBadgeColor");

    for (int i = 0;; i++) {
        const auto app = WindhawkUtils::StringSetting::make(L"excludedApps[%d]", i);

        if (!*app.get()) {
            break;
        }

        settings.excludedApps.emplace_back(app.get());
    }

    return settings;
}

bool ReadIsLightTaskbar() {
    DWORD isLight = 0;
    DWORD size    = sizeof(isLight);

    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &isLight, &size);

    return isLight;
}

std::wstring GetWindowExePath(HWND window) {
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);

    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);

    if (!process) {
        return {};
    }

    WCHAR path[MAX_PATH * 2];
    DWORD length         = ARRAYSIZE(path);
    const bool succeeded = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);

    return succeeded ? std::wstring(path, length) : std::wstring{};
}

bool ShouldUseBlack() {
    return g_settings.iconColor == IconColor::Auto ? g_isLightTaskbar : g_settings.iconColor == IconColor::Black;
}

bool IsExcluded(const std::wstring& exePath) {
    const std::wstring exeName = exePath.substr(exePath.find_last_of(L'\\') + 1);

    return std::ranges::any_of(g_settings.excludedApps,
                               [&](const std::wstring& app) { return !_wcsicmp(app.c_str(), exeName.c_str()); });
}

// =========================================================================
// BACKGROUND SEARCH
// =========================================================================

/// Runs on a separate thread, so the taskbar never waits for the disk
void CALLBACK RunNextSearch(PTP_CALLBACK_INSTANCE, void*, PTP_WORK) {
    ExeSearch search;

    {
        std::lock_guard lock(g_searchMutex);

        if (g_isUnloading || g_pendingSearches.empty()) {
            return;
        }

        search = std::move(g_pendingSearches.back());
        g_pendingSearches.pop_back();
    }

    std::vector<ExeIcon> icons = FindMonoIconsInExe(search.exePath, search.iconSize);
    Wh_Log(L"Found %zu mono icons in %s", icons.size(), search.exePath.c_str());

    if (icons.empty()) {
        return;
    }

    {
        std::lock_guard lock(g_searchMutex);
        g_searchResults.push_back({std::move(search), std::move(icons)});
    }

    PostMessageW(g_taskbar, g_commandMessage, kApplySearchResults, 0);
}

/// Returns the mono icons found so far. The first call for an .exe starts the search and returns an empty list.
const std::vector<ExeIcon>& GetExeIcons(const std::wstring& exePath, int iconSize) {
    const auto [entry, isNew] = g_exeIcons.try_emplace({exePath, iconSize});

    if (isNew && !exePath.empty() && g_searchWork) {
        {
            std::lock_guard lock(g_searchMutex);
            g_pendingSearches.push_back(entry->first);
        }

        SubmitThreadpoolWork(g_searchWork);
    }

    return entry->second;
}

// =========================================================================
// REPLACING TRAY ICONS
// =========================================================================

auto FindTrackedIcon(const TrayIconKey& key) {
    return std::ranges::find(g_trackedIcons, key, &TrackedIcon::key);
}

void StopTracking(const TrayIconKey& key) {
    std::erase_if(g_trackedIcons, [&](const TrackedIcon& icon) { return icon.key == key; });
}

const TrackedIcon& TrackIcon(const TrayIconKey& key, Image original) {
    auto tracked = FindTrackedIcon(key);

    if (tracked == g_trackedIcons.end()) {
        // Apps that crash never remove their icon
        std::erase_if(g_trackedIcons, [](const TrackedIcon& icon) { return !IsWindow(icon.key.window); });

        g_trackedIcons.push_back({key, GetWindowExePath(key.window), {}});
        tracked = std::prev(g_trackedIcons.end());
    }

    tracked->key      = key;  // An icon with a GUID can move to another window
    tracked->original = std::move(original);

    return *tracked;
}

/// Returns null when the icon should stay as it is
UniqueIcon CreateReplacementIcon(const TrayIconKey& key, HICON icon) {
    std::optional<Image> image = ReadIcon(icon);

    if (!image || IsMono(*image)) {
        StopTracking(key);
        return nullptr;
    }

    const TrackedIcon& tracked = TrackIcon(key, std::move(*image));
    const Image& original      = tracked.original;

    if (g_isUnloading || IsExcluded(tracked.exePath)) {
        return nullptr;
    }

    const MonoIcon generated = BuildMonoIcon(original);

    if (generated.isMonoBody && g_settings.keepBadgeColor) {
        return nullptr;
    }

    const std::vector<ExeIcon>& exeIcons = GetExeIcons(tracked.exePath, original.LongestSide());
    const MonoIcon* exeVersion           = FindExeVersion(exeIcons, original, generated);
    const MonoIcon& monoIcon             = exeVersion ? *exeVersion : generated;

    return CreateIconFromImage(ColorizeMonoIcon(monoIcon, original, ShouldUseBlack(), g_settings.keepBadgeColor));
}

/// Sends an original icon to the taskbar again, where it gets converted with the current settings
void ResendIcon(const TrackedIcon& tracked) {
    const UniqueIcon icon = CreateIconFromImage(tracked.original);

    if (!icon) {
        return;
    }

    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd   = tracked.key.window;
    data.uID    = tracked.key.id;
    data.uFlags = NIF_ICON;
    data.hIcon  = icon.get();

    if (tracked.key.guid) {
        data.uFlags  |= NIF_GUID;
        data.guidItem = *tracked.key.guid;
    }

    Shell_NotifyIconW(NIM_MODIFY, &data);
}

template <typename Filter>
void RefreshIcons(Filter isIncluded) {
    // Resending an icon changes g_trackedIcons
    const std::vector<TrackedIcon> icons = g_trackedIcons;

    for (const TrackedIcon& icon : icons) {
        if (isIncluded(icon)) {
            ResendIcon(icon);
        }
    }
}

void RefreshIcons() {
    RefreshIcons([](const TrackedIcon&) { return true; });
}

void ApplySearchResults() {
    std::vector<ExeSearchResult> results;

    {
        std::lock_guard lock(g_searchMutex);
        results.swap(g_searchResults);
    }

    for (ExeSearchResult& result : results) {
        g_exeIcons[result.search] = std::move(result.icons);
    }

    RefreshIcons([&](const TrackedIcon& icon) {
        return std::ranges::any_of(results, [&](const ExeSearchResult& result) { return result.search.exePath == icon.exePath; });
    });
}

// =========================================================================
// TASKBAR MESSAGES
// =========================================================================

/// What Shell_NotifyIcon sends to the taskbar. Handles are 32-bit, even when sent by 64-bit apps.
#pragma pack(push, 1)
struct TrayMessage {
    DWORD signature;
    DWORD operation;
    DWORD size;
    DWORD window;
    DWORD id;
    DWORD flags;
    DWORD callbackMessage;
    DWORD icon;
    WCHAR tip[128];
    DWORD state;
    DWORD stateMask;
    WCHAR info[256];
    DWORD version;
    WCHAR infoTitle[64];
    DWORD infoFlags;
    GUID guid;
};
#pragma pack(pop)

constexpr ULONG_PTR kTrayCopyDataId = 1;
constexpr DWORD kTraySignature      = 0x34753423;
constexpr size_t kMinTrayMessage    = offsetof(TrayMessage, tip);
constexpr size_t kMaxTrayMessage    = 4096;

static_assert(kMinTrayMessage == 32 && offsetof(TrayMessage, guid) == 944);

template <typename Handle>
Handle ExpandHandle(DWORD handle) {
    return reinterpret_cast<Handle>(static_cast<LONG_PTR>(static_cast<LONG>(handle)));
}

DWORD ShortenHandle(HANDLE handle) {
    return static_cast<DWORD>(reinterpret_cast<ULONG_PTR>(handle));
}

TrayIconKey GetTrayIconKey(const TrayMessage& message) {
    TrayIconKey key;
    key.window = ExpandHandle<HWND>(message.window);
    key.id     = message.id;

    if (message.flags & NIF_GUID) {
        key.guid = message.guid;
    }

    return key;
}

bool HasNewIcon(const TrayMessage& message) {
    return (message.operation == NIM_ADD || message.operation == NIM_MODIFY) && (message.flags & NIF_ICON);
}

/// Swaps the icon in a tray message before Explorer sees it
LRESULT HandleCopyData(HWND taskbar, WPARAM sender, const COPYDATASTRUCT& copyData) {
    const auto forward = [&](const COPYDATASTRUCT& data) {
        return DefSubclassProc(taskbar, WM_COPYDATA, sender, reinterpret_cast<LPARAM>(&data));
    };

    if (copyData.dwData != kTrayCopyDataId || !copyData.lpData || copyData.cbData < kMinTrayMessage || copyData.cbData > kMaxTrayMessage) {
        return forward(copyData);
    }

    // The sender's data is read-only and can be shorter or longer than TrayMessage
    alignas(TrayMessage) std::array<BYTE, kMaxTrayMessage> buffer{};
    std::memcpy(buffer.data(), copyData.lpData, copyData.cbData);
    auto& message = *reinterpret_cast<TrayMessage*>(buffer.data());

    if (message.signature != kTraySignature) {
        return forward(copyData);
    }

    const TrayIconKey key = GetTrayIconKey(message);

    if (message.operation == NIM_DELETE) {
        StopTracking(key);
    }

    const UniqueIcon replacement = HasNewIcon(message) ? CreateReplacementIcon(key, ExpandHandle<HICON>(message.icon)) : nullptr;

    if (!replacement) {
        return forward(copyData);
    }

    message.icon = ShortenHandle(replacement.get());

    COPYDATASTRUCT newCopyData = copyData;
    newCopyData.lpData         = buffer.data();
    LRESULT result             = forward(newCopyData);

    // Apps that respond to RequestIcons() add an icon that already exists, which Explorer rejects
    if (!result && message.operation == NIM_ADD) {
        message.operation = NIM_MODIFY;
        result            = forward(newCopyData);
    }

    return result;
}

void HandleCommand(WPARAM command) {
    switch (command) {
        case kReloadSettings:
            g_settings = ReadSettings();
            RefreshIcons();
            break;

        case kRefreshIcons:
            RefreshIcons();
            break;

        case kApplySearchResults:
            ApplySearchResults();
            break;
    }
}

void HandleThemeChange() {
    const bool wasLight = std::exchange(g_isLightTaskbar, ReadIsLightTaskbar());

    if (g_isLightTaskbar != wasLight && g_settings.iconColor == IconColor::Auto) {
        RefreshIcons();
    }
}

LRESULT CALLBACK TaskbarSubclassProc(HWND taskbar, UINT message, WPARAM wParam, LPARAM lParam, DWORD_PTR) {
    if (message == g_commandMessage) {
        HandleCommand(wParam);
        return 0;
    }

    switch (message) {
        case WM_COPYDATA:
            if (lParam) {
                return HandleCopyData(taskbar, wParam, *reinterpret_cast<const COPYDATASTRUCT*>(lParam));
            }
            break;

        case WM_SETTINGCHANGE:
            if (lParam && !wcscmp(reinterpret_cast<PCWSTR>(lParam), L"ImmersiveColorSet")) {
                HandleThemeChange();
            }
            break;

        case WM_NCDESTROY:
            g_taskbar = nullptr;
            break;
    }

    return DefSubclassProc(taskbar, message, wParam, lParam);
}

// =========================================================================
// MOD LIFECYCLE
// =========================================================================

bool IsOwnTaskbar(HWND window) {
    WCHAR className[32];
    DWORD processId = 0;
    GetWindowThreadProcessId(window, &processId);

    return processId == GetCurrentProcessId() &&
           GetClassNameW(window, className, ARRAYSIZE(className)) &&
           !wcscmp(className, L"Shell_TrayWnd");
}

bool AttachToTaskbar(HWND window) {
    if (g_taskbar || !IsOwnTaskbar(window)) {
        return false;
    }

    g_settings       = ReadSettings();
    g_isLightTaskbar = ReadIsLightTaskbar();
    g_taskbar        = window;

    if (!WindhawkUtils::SetWindowSubclassFromAnyThread(window, TaskbarSubclassProc, 0)) {
        Wh_Log(L"Can't subclass the taskbar");
        g_taskbar = nullptr;
        return false;
    }

    return true;
}

/// Asks running apps to add their tray icon again, the way Windows does after Explorer restarts
void RequestIcons() {
    const auto postToOtherProcess = [](HWND window, LPARAM message) -> BOOL {
        DWORD processId = 0;
        GetWindowThreadProcessId(window, &processId);

        if (processId != GetCurrentProcessId()) {
            PostMessageW(window, static_cast<UINT>(message), 0, 0);
        }

        return TRUE;
    };

    EnumWindows(postToOtherProcess, RegisterWindowMessageW(L"TaskbarCreated"));
}

HWND WINAPI CreateWindowExW_Hook(DWORD exStyle, LPCWSTR className, LPCWSTR title, DWORD style, int x, int y, int width, int height,
                                 HWND parent, HMENU menu, HINSTANCE instance, LPVOID param) {
    HWND window = CreateWindowExW_Original(exStyle, className, title, style, x, y, width, height, parent, menu, instance, param);

    if (window && !parent && !g_isUnloading) {
        AttachToTaskbar(window);
    }

    return window;
}

BOOL Wh_ModInit() {
    g_commandMessage = RegisterWindowMessageW(L"Windhawk_" WH_MOD_ID);
    g_searchWork     = CreateThreadpoolWork(RunNextSearch, nullptr, nullptr);

    if (!g_commandMessage || !g_searchWork) {
        return FALSE;
    }

    const bool isExplorerStarting = !FindWindowW(L"Shell_TrayWnd", nullptr);

    if (isExplorerStarting) {
        WindhawkUtils::SetFunctionHook(CreateWindowExW, CreateWindowExW_Hook, &CreateWindowExW_Original);
    }

    return TRUE;
}

void Wh_ModAfterInit() {
    if (AttachToTaskbar(FindWindowW(L"Shell_TrayWnd", nullptr))) {
        RequestIcons();
    }
}

void Wh_ModSettingsChanged() {
    if (HWND taskbar = g_taskbar) {
        SendMessageW(taskbar, g_commandMessage, kReloadSettings, 0);
    }
}

void Wh_ModBeforeUninit() {
    g_isUnloading = true;

    if (HWND taskbar = g_taskbar) {
        // While unloading, icons pass through unchanged, so this restores the originals
        SendMessageW(taskbar, g_commandMessage, kRefreshIcons, 0);
        WindhawkUtils::RemoveWindowSubclassFromAnyThread(taskbar, TaskbarSubclassProc);
    }

    WaitForThreadpoolWorkCallbacks(g_searchWork, TRUE);
    CloseThreadpoolWork(g_searchWork);
}

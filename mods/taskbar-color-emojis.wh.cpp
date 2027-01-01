// ==WindhawkMod==
// @id              taskbar-color-emojis
// @name            Color emojis on the taskbar (Windows 10)
// @name:fr-FR      Émojis en couleur dans la barre des tâches (Windows 10)
// @description     Shows the emojis of the window titles in color on the Windows 10 taskbar, like on Windows 11
// @description:fr-FR Affiche en couleur les émojis des noms de fenêtres dans la barre des tâches de Windows 10, comme sous Windows 11
// @version         1.0
// @author          Cédric
// @github          https://github.com/Cedric-IEF2I
// @include         explorer.exe
// @compilerOptions -ld2d1 -ldwrite -lgdi32 -lmsimg32 -luxtheme
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Color emojis on the taskbar (Windows 10)

On Windows 10, the emojis of the window titles are shown in color in the
programs, but the taskbar draws them in the color of the text. This mod shows
them in color on the taskbar as well.

![Before and after](https://raw.githubusercontent.com/Cedric-IEF2I/windhawk-mods/images/taskbar-color-emojis.png)

It's especially handy for the web pages and the documents that have an emoji in
their name: the button is much easier to spot.

## Notes

* Taskbar labels must be visible: in the taskbar settings, set "Combine taskbar
  buttons" to "Never" or to "When taskbar is full".
* The text is still drawn by Windows, so its font, color and position don't
  change. Only the emojis are replaced, with the "Segoe UI Emoji" font that
  comes with Windows.
* Symbols that have no color version in that font are left as they are.
* Titles with right-to-left text (Arabic, Hebrew...) are left as they are.
* The Windows 11 taskbar already shows color emojis, so the mod isn't needed
  there. It also works with the Windows 10 taskbar that
  [ExplorerPatcher](https://github.com/valinet/ExplorerPatcher) brings back on
  Windows 11.
*/
// ==/WindhawkModReadme==

#include <windhawk_utils.h>

#include <d2d1.h>
#include <dwrite.h>
#include <uxtheme.h>
#include <vssym32.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <string>
#include <unordered_map>
#include <vector>

using DrawThemeTextEx_t = decltype(&DrawThemeTextEx);

constexpr wchar_t kEmojiFont[] = L"Segoe UI Emoji";
constexpr wchar_t kMarker[] = L"|";

struct Range {
    char32_t first;
    char32_t last;
};

// Emojis that are always drawn in color (from the Unicode tables).
constexpr Range kEmoji[] = {
    {0x231A, 0x231B},   {0x23E9, 0x23EC},   {0x23F0, 0x23F0},
    {0x23F3, 0x23F3},   {0x25FD, 0x25FE},   {0x2600, 0x2604},
    {0x260E, 0x260E},   {0x2611, 0x2611},   {0x2614, 0x2615},
    {0x2618, 0x2618},   {0x261D, 0x261D},   {0x2620, 0x2620},
    {0x2622, 0x2623},   {0x2626, 0x2626},   {0x262A, 0x262A},
    {0x262E, 0x262F},   {0x2638, 0x263A},   {0x2640, 0x2640},
    {0x2642, 0x2642},   {0x2648, 0x2653},   {0x265F, 0x2660},
    {0x2663, 0x2663},   {0x2665, 0x2666},   {0x2668, 0x2668},
    {0x267B, 0x267B},   {0x267E, 0x267F},   {0x2692, 0x2697},
    {0x2699, 0x2699},   {0x269B, 0x269C},   {0x26A0, 0x26A1},
    {0x26A7, 0x26A7},   {0x26AA, 0x26AB},   {0x26B0, 0x26B1},
    {0x26BD, 0x26BE},   {0x26C4, 0x26C5},   {0x26C8, 0x26C8},
    {0x26CE, 0x26CF},   {0x26D1, 0x26D1},   {0x26D3, 0x26D4},
    {0x26E9, 0x26EA},   {0x26F0, 0x26F5},   {0x26F7, 0x26FA},
    {0x26FD, 0x26FD},   {0x2702, 0x2702},   {0x2705, 0x2705},
    {0x2708, 0x270D},   {0x270F, 0x270F},   {0x2712, 0x2712},
    {0x2714, 0x2714},   {0x2716, 0x2716},   {0x271D, 0x271D},
    {0x2721, 0x2721},   {0x2728, 0x2728},   {0x2733, 0x2734},
    {0x2744, 0x2744},   {0x2747, 0x2747},   {0x274C, 0x274C},
    {0x274E, 0x274E},   {0x2753, 0x2755},   {0x2757, 0x2757},
    {0x2763, 0x2764},   {0x2795, 0x2797},   {0x27A1, 0x27A1},
    {0x27B0, 0x27B0},   {0x27BF, 0x27BF},   {0x2B1B, 0x2B1C},
    {0x2B50, 0x2B50},   {0x2B55, 0x2B55},   {0x1F004, 0x1F004},
    {0x1F0CF, 0x1F0CF}, {0x1F170, 0x1F171}, {0x1F17E, 0x1F17F},
    {0x1F18E, 0x1F18E}, {0x1F191, 0x1F19A}, {0x1F1E6, 0x1F1FF},
    {0x1F201, 0x1F202}, {0x1F21A, 0x1F21A}, {0x1F22F, 0x1F22F},
    {0x1F232, 0x1F23A}, {0x1F250, 0x1F251}, {0x1F300, 0x1F321},
    {0x1F324, 0x1F393}, {0x1F396, 0x1F397}, {0x1F399, 0x1F39B},
    {0x1F39E, 0x1F3F0}, {0x1F3F3, 0x1F3F5}, {0x1F3F7, 0x1F4FD},
    {0x1F4FF, 0x1F53D}, {0x1F549, 0x1F54E}, {0x1F550, 0x1F567},
    {0x1F56F, 0x1F570}, {0x1F573, 0x1F57A}, {0x1F587, 0x1F587},
    {0x1F58A, 0x1F58D}, {0x1F590, 0x1F590}, {0x1F595, 0x1F596},
    {0x1F5A4, 0x1F5A5}, {0x1F5A8, 0x1F5A8}, {0x1F5B1, 0x1F5B2},
    {0x1F5BC, 0x1F5BC}, {0x1F5C2, 0x1F5C4}, {0x1F5D1, 0x1F5D3},
    {0x1F5DC, 0x1F5DE}, {0x1F5E1, 0x1F5E1}, {0x1F5E3, 0x1F5E3},
    {0x1F5E8, 0x1F5E8}, {0x1F5EF, 0x1F5EF}, {0x1F5F3, 0x1F5F3},
    {0x1F5FA, 0x1F64F}, {0x1F680, 0x1F6C5}, {0x1F6CB, 0x1F6D2},
    {0x1F6D5, 0x1F6D8}, {0x1F6DC, 0x1F6E5}, {0x1F6E9, 0x1F6E9},
    {0x1F6EB, 0x1F6EC}, {0x1F6F0, 0x1F6F0}, {0x1F6F3, 0x1F6FC},
    {0x1F7E0, 0x1F7EB}, {0x1F7F0, 0x1F7F0}, {0x1F90C, 0x1F93A},
    {0x1F93C, 0x1F945}, {0x1F947, 0x1F9FF}, {0x1FA70, 0x1FAF8},
};

// Emojis that are drawn in color only when followed by the U+FE0F selector
// (otherwise they are plain text symbols: copyright, arrows...).
constexpr Range kEmojiWithSelector[] = {
    {0x00A9, 0x00A9}, {0x00AE, 0x00AE}, {0x203C, 0x203C}, {0x2049, 0x2049},
    {0x2122, 0x2122}, {0x2139, 0x2139}, {0x2194, 0x2199}, {0x21A9, 0x21AA},
    {0x2328, 0x2328}, {0x23CF, 0x23CF}, {0x23ED, 0x23EF}, {0x23F1, 0x23F2},
    {0x23F8, 0x23FA}, {0x24C2, 0x24C2}, {0x25AA, 0x25AB}, {0x25B6, 0x25B6},
    {0x25C0, 0x25C0}, {0x25FB, 0x25FC}, {0x2934, 0x2935}, {0x2B05, 0x2B07},
    {0x3030, 0x3030}, {0x303D, 0x303D}, {0x3297, 0x3297}, {0x3299, 0x3299},
};

// Right-to-left letters and marks (Hebrew, Arabic, Syriac, N'Ko, Adlam...).
constexpr Range kRightToLeft[] = {
    {0x0590, 0x08FF}, {0x200F, 0x200F},   {0x202B, 0x202B},
    {0x202E, 0x202E}, {0x2067, 0x2067},   {0xFB1D, 0xFDFF},
    {0xFE70, 0xFEFC}, {0x10800, 0x10FFF}, {0x1E800, 0x1EFFF},
};

constexpr char32_t kVariationText = 0xFE0E;
constexpr char32_t kVariationEmoji = 0xFE0F;
constexpr char32_t kZeroWidthJoiner = 0x200D;
constexpr char32_t kKeycap = 0x20E3;

template <size_t N>
bool InRanges(const Range (&ranges)[N], char32_t cp) {
    auto it = std::upper_bound(
        std::begin(ranges), std::end(ranges), cp,
        [](char32_t value, const Range& r) { return value < r.first; });
    return it != std::begin(ranges) && cp <= std::prev(it)->last;
}

// Reads the code point at position i. Returns its length (1 or 2), or 0 at the
// end of the text.
size_t ReadCodePoint(const std::wstring& s, size_t i, char32_t* cp) {
    if (i >= s.size()) {
        *cp = 0;
        return 0;
    }
    wchar_t c = s[i];
    if (IS_HIGH_SURROGATE(c) && i + 1 < s.size() &&
        IS_LOW_SURROGATE(s[i + 1])) {
        *cp = 0x10000 + ((static_cast<char32_t>(c) - 0xD800) << 10) +
              (static_cast<char32_t>(s[i + 1]) - 0xDC00);
        return 2;
    }
    *cp = c;
    return 1;
}

// The runs are drawn one after the other, from left to right: a text with
// right-to-left parts would be in the wrong order.
bool HasRightToLeft(const std::wstring& s) {
    for (size_t i = 0; i < s.size();) {
        char32_t cp;
        i += ReadCodePoint(s, i, &cp);
        if (InRanges(kRightToLeft, cp)) {
            return true;
        }
    }
    return false;
}

bool IsRegionalLetter(char32_t cp) {
    return cp >= 0x1F1E6 && cp <= 0x1F1FF;
}

// Quick test: avoids any work for the texts without emojis.
bool MayContainEmoji(const wchar_t* text, int count) {
    if (!text) {
        return false;
    }
    size_t length = count < 0 ? wcslen(text) : count;
    for (size_t i = 0; i < length; i++) {
        wchar_t c = text[i];
        if (c == kVariationEmoji || (c >= 0xD83C && c <= 0xD83E) ||
            (c >= 0x231A && c <= 0x2B55 && InRanges(kEmoji, c))) {
            return true;
        }
    }
    return false;
}

struct EmojiBitmap {
    HBITMAP bitmap = nullptr;
    int width = 0;
    int height = 0;
    int padding = 0;
    int baseline = 0;  // from the top of the image to the baseline
    int advance = 0;   // width in the text
};

struct Run {
    bool emoji = false;
    std::wstring text;
    int width = 0;
    EmojiBitmap image;
};

struct FontInfo {
    TEXTMETRICW metrics{};
    bool ok = false;
};

class Renderer {
   public:
    // Same parameters as DrawThemeTextEx. Returns false when nothing was drawn:
    // the caller must then use the original function.
    bool TryDraw(DrawThemeTextEx_t original,
                 HTHEME theme,
                 HDC hdc,
                 int part,
                 int state,
                 const wchar_t* text,
                 int count,
                 DWORD flags,
                 const RECT* rect,
                 const DTTOPTS* pOptions) {
        if (!text || !rect || (flags & (DT_CALCRECT | DT_RTLREADING)) ||
            (pOptions && (pOptions->dwFlags & (DTT_CALCRECT | DTT_CALLBACK))) ||
            (GetLayout(hdc) & LAYOUT_RTL)) {  // mirrored taskbar
            return false;
        }
        DTTOPTS options{};
        if (pOptions) {
            memcpy(&options, pOptions,
                   std::min<size_t>(pOptions->dwSize, sizeof(options)));
        }
        options.dwSize = sizeof(options);
        try {
            size_t length = count < 0 ? wcslen(text) : count;
            return Draw(original, theme, hdc, part, state,
                        std::wstring(text, length), flags, *rect, options);
        } catch (...) {
            return false;
        }
    }

    void Release() {
        ClearCache();
        SafeRelease(&m_target);
        SafeRelease(&m_font);
        SafeRelease(&m_dwrite);
        SafeRelease(&m_d2d);
        m_initTried = false;
    }

   private:
    struct Context {
        DrawThemeTextEx_t original;
        HTHEME theme;
        HDC hdc;
        int part;
        int state;
        DWORD flags;
        const DTTOPTS* options;
        int markerWidth;  // see Measure
    };

    bool Draw(DrawThemeTextEx_t original,
              HTHEME theme,
              HDC hdc,
              int part,
              int state,
              const std::wstring& text,
              DWORD flags,
              const RECT& rect,
              const DTTOPTS& options) {
        if (rect.right <= rect.left || rect.bottom <= rect.top ||
            HasRightToLeft(text) || !Init()) {
            return false;
        }
        if (m_cache.size() > 300) {
            ClearCache();
        }

        std::vector<Run> runs = SplitRuns(text);
        if (std::none_of(runs.begin(), runs.end(),
                         [](const Run& r) { return r.emoji; })) {
            return false;
        }

        Context ctx{original, theme, hdc, part, state, flags, &options, 0};
        FontInfo font = GetFontInfo(ctx);
        if (!font.ok) {
            return false;
        }
        const TEXTMETRICW& tm = font.metrics;
        int lineHeight = tm.tmHeight;
        int rectHeight = rect.bottom - rect.top;
        bool singleLine = (flags & DT_SINGLELINE) != 0;
        if (!singleLine && rectHeight >= 2 * lineHeight) {
            return false;  // multiple lines are left to the system
        }

        // Everything is prepared before drawing anything.
        int emSize = std::max<int>(tm.tmHeight - tm.tmInternalLeading, 1);
        COLORREF color = GetColor(ctx);
        ctx.markerWidth = MeasureRaw(ctx, kMarker);
        int total = 0;
        for (Run& run : runs) {
            run.width = Measure(ctx, run.text);
            if (run.emoji) {
                if (!GetEmojiBitmap(run.text, emSize, color, &run.image)) {
                    return false;
                }
                run.width = std::max(run.width, run.image.advance);
            }
            total += run.width;
        }

        int top = rect.top;
        if (singleLine && (flags & DT_VCENTER)) {
            top += (rectHeight - lineHeight) / 2;
        } else if (singleLine && (flags & DT_BOTTOM)) {
            top = rect.bottom - lineHeight;
        }
        int baseline = top + tm.tmAscent;

        int x = rect.left;
        int spare = (rect.right - rect.left) - total;
        if (spare > 0) {
            if (flags & DT_RIGHT) {
                x += spare;
            } else if (flags & DT_CENTER) {
                x += spare / 2;
            }
        }
        ctx.flags &= ~(DT_CENTER | DT_RIGHT);

        for (size_t i = 0; i < runs.size() && x < rect.right; i++) {
            const Run& run = runs[i];
            RECT r{x, rect.top, rect.right, rect.bottom};
            bool fits = x + run.width <= rect.right;
            if (!run.emoji) {
                bool dots = i > 0 && !fits &&
                            !HasRoomForText(ctx, run.text, r.right - r.left);
                DrawPlain(ctx, dots ? std::wstring(L"...") : run.text, r);
            } else if (fits) {
                Blit(hdc, run.image, x + (run.width - run.image.advance) / 2,
                     baseline);
            } else {
                DrawPlain(ctx, L"...", r);
            }
            if (!fits) {
                break;
            }
            x += run.width;
        }
        return true;
    }

    template <typename T>
    static void SafeRelease(T** p) {
        if (*p) {
            (*p)->Release();
            *p = nullptr;
        }
    }

    bool Init() {
        if (m_font) {
            return true;
        }
        if (m_initTried) {
            return false;
        }
        m_initTried = true;

        if (FAILED(
                D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &m_d2d)) ||
            FAILED(DWriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                reinterpret_cast<IUnknown**>(&m_dwrite)))) {
            return false;
        }

        IDWriteFontCollection* fonts = nullptr;
        IDWriteFontFamily* family = nullptr;
        UINT32 index = 0;
        BOOL exists = FALSE;
        if (SUCCEEDED(m_dwrite->GetSystemFontCollection(&fonts, FALSE)) &&
            SUCCEEDED(fonts->FindFamilyName(kEmojiFont, &index, &exists)) &&
            exists && SUCCEEDED(fonts->GetFontFamily(index, &family))) {
            family->GetFirstMatchingFont(DWRITE_FONT_WEIGHT_NORMAL,
                                         DWRITE_FONT_STRETCH_NORMAL,
                                         DWRITE_FONT_STYLE_NORMAL, &m_font);
        }
        SafeRelease(&family);
        SafeRelease(&fonts);
        return m_font != nullptr;
    }

    bool FontHas(char32_t cp) {
        BOOL exists = FALSE;
        return SUCCEEDED(m_font->HasCharacter(cp, &exists)) && exists;
    }

    // Splits the text in runs: plain text / emojis.
    std::vector<Run> SplitRuns(const std::wstring& s) {
        std::vector<Run> runs;
        size_t i = 0;
        while (i < s.size()) {
            char32_t cp, next;
            size_t end = i + ReadCodePoint(s, i, &cp);
            size_t nextLength = ReadCodePoint(s, end, &next);

            bool emoji = false;
            if (InRanges(kEmoji, cp)) {
                emoji = next != kVariationText;
            } else if (next == kVariationEmoji) {
                emoji = InRanges(kEmojiWithSelector, cp) ||
                        (cp >= '0' && cp <= '9') || cp == '#' || cp == '*';
            }
            emoji = emoji && FontHas(cp);

            if (emoji && IsRegionalLetter(cp) && IsRegionalLetter(next)) {
                end += nextLength;
                nextLength = ReadCodePoint(s, end, &next);
            }
            if (emoji) {
                // Add the invisible characters and the linked sequences
                // (skin tones, families, keycaps...).
                while (nextLength > 0) {
                    bool joiner = next == kZeroWidthJoiner;
                    bool extends = joiner || next == kVariationEmoji ||
                                   next == kKeycap ||
                                   (next >= 0x1F3FB && next <= 0x1F3FF) ||
                                   (next >= 0xE0020 && next <= 0xE007F);
                    if (!extends) {
                        break;
                    }
                    end += nextLength;
                    nextLength = ReadCodePoint(s, end, &next);
                    if (joiner && nextLength > 0 &&
                        (InRanges(kEmoji, next) ||
                         InRanges(kEmojiWithSelector, next))) {
                        end += nextLength;
                        nextLength = ReadCodePoint(s, end, &next);
                    }
                }
            }

            // One run per emoji, the plain text is grouped.
            if (runs.empty() || emoji || runs.back().emoji) {
                runs.emplace_back();
                runs.back().emoji = emoji;
            }
            runs.back().text.append(s, i, end - i);
            i = end;
        }
        return runs;
    }

    static int CALLBACK
    CaptureFont(HDC hdc, LPWSTR, int, LPRECT, UINT, LPARAM lParam) {
        auto* info = reinterpret_cast<FontInfo*>(lParam);
        info->ok = GetTextMetricsW(hdc, &info->metrics) != FALSE;
        return info->metrics.tmHeight;
    }

    // Finds the font that is really used by the system for this text.
    FontInfo GetFontInfo(const Context& ctx) {
        FontInfo info;
        DTTOPTS options = *ctx.options;
        options.dwFlags &=
            ~(DTT_COMPOSITED | DTT_GLOWSIZE | DTT_CALCRECT | DTT_SHADOWTYPE);
        options.dwFlags |= DTT_CALLBACK;
        options.pfnDrawTextCallback = CaptureFont;
        options.lParam = reinterpret_cast<LPARAM>(&info);
        wchar_t sample[] = L" ";
        RECT r{0, 0, 1000, 1000};
        ctx.original(ctx.theme, ctx.hdc, ctx.part, ctx.state, sample, 1,
                     DT_SINGLELINE | DT_NOPREFIX, &r, &options);
        if (info.ok) {
            return info;
        }

        LOGFONTW lf{};
        HFONT font = nullptr;
        if (SUCCEEDED(GetThemeFont(ctx.theme, ctx.hdc, ctx.part, ctx.state,
                                   TMT_FONT, &lf))) {
            font = CreateFontIndirectW(&lf);
        }
        HGDIOBJ previous = font ? SelectObject(ctx.hdc, font) : nullptr;
        info.ok = GetTextMetricsW(ctx.hdc, &info.metrics) != FALSE;
        if (previous) {
            SelectObject(ctx.hdc, previous);
        }
        if (font) {
            DeleteObject(font);
        }
        return info;
    }

    COLORREF GetColor(const Context& ctx) {
        if (ctx.options->dwFlags & DTT_TEXTCOLOR) {
            return ctx.options->crText & 0xFFFFFF;
        }
        COLORREF color;
        if (SUCCEEDED(GetThemeColor(ctx.theme, ctx.part, ctx.state,
                                    TMT_TEXTCOLOR, &color))) {
            return color & 0xFFFFFF;
        }
        return GetTextColor(ctx.hdc) & 0xFFFFFF;
    }

    int MeasureRaw(const Context& ctx, std::wstring text) {
        DTTOPTS options = *ctx.options;
        options.dwFlags |= DTT_CALCRECT;
        RECT r{0, 0, 0, 0};
        if (FAILED(ctx.original(
                ctx.theme, ctx.hdc, ctx.part, ctx.state, text.data(),
                static_cast<int>(text.size()),
                DT_CALCRECT | DT_SINGLELINE | (ctx.flags & DT_NOPREFIX), &r,
                &options))) {
            return 0;
        }
        return r.right - r.left;
    }

    // The marker makes sure the trailing spaces are counted.
    int Measure(const Context& ctx, const std::wstring& text) {
        return std::max(MeasureRaw(ctx, text + kMarker) - ctx.markerWidth, 0);
    }

    // Is there enough room for one letter and the ellipsis?
    bool HasRoomForText(const Context& ctx,
                        const std::wstring& text,
                        int width) {
        size_t first = text.find_first_not_of(L' ');
        return first == std::wstring::npos ||
               Measure(ctx, text.substr(0, first + 1) + L"...") <= width;
    }

    void DrawPlain(const Context& ctx, std::wstring text, RECT r) {
        ctx.original(ctx.theme, ctx.hdc, ctx.part, ctx.state, text.data(),
                     static_cast<int>(text.size()), ctx.flags, &r, ctx.options);
    }

    // Blends the image of the emoji on the taskbar.
    void Blit(HDC hdc, const EmojiBitmap& image, int x, int baseline) {
        HDC memory = CreateCompatibleDC(hdc);
        if (!memory) {
            return;
        }
        HGDIOBJ previous = SelectObject(memory, image.bitmap);
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        AlphaBlend(hdc, x - image.padding, baseline - image.baseline,
                   image.width, image.height, memory, 0, 0, image.width,
                   image.height, blend);
        SelectObject(memory, previous);
        DeleteDC(memory);
    }

    // Each emoji is rendered only once.
    bool GetEmojiBitmap(const std::wstring& text,
                        int emSize,
                        COLORREF color,
                        EmojiBitmap* result) {
        std::wstring key = std::to_wstring(emSize) + L'|' +
                           std::to_wstring(color) + L'|' + text;
        auto it = m_cache.find(key);
        if (it != m_cache.end()) {
            *result = it->second;
            return true;
        }
        EmojiBitmap image;
        if (!Render(text, emSize, color, &image)) {
            return false;
        }
        m_cache.emplace(std::move(key), image);
        *result = image;
        return true;
    }

    bool Render(const std::wstring& text,
                int emSize,
                COLORREF color,
                EmojiBitmap* image) {
        IDWriteTextFormat* format = nullptr;
        IDWriteTextLayout* layout = nullptr;
        bool ok = false;
        if (SUCCEEDED(m_dwrite->CreateTextFormat(
                kEmojiFont, nullptr, DWRITE_FONT_WEIGHT_NORMAL,
                DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                static_cast<FLOAT>(emSize), L"", &format))) {
            format->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            if (SUCCEEDED(m_dwrite->CreateTextLayout(
                    text.c_str(), static_cast<UINT32>(text.size()), format,
                    10000.0f, 1000.0f, &layout))) {
                ok = RenderLayout(layout, color, image);
            }
        }
        SafeRelease(&layout);
        SafeRelease(&format);
        return ok;
    }

    bool RenderLayout(IDWriteTextLayout* layout,
                      COLORREF color,
                      EmojiBitmap* image) {
        DWRITE_TEXT_METRICS metrics{};
        DWRITE_LINE_METRICS line{};
        UINT32 lineCount = 0;
        if (FAILED(layout->GetMetrics(&metrics)) ||
            FAILED(layout->GetLineMetrics(&line, 1, &lineCount))) {
            return false;
        }

        image->padding = 2;
        image->advance = static_cast<int>(
            std::ceil(metrics.widthIncludingTrailingWhitespace));
        image->width = image->advance + 2 * image->padding;
        image->height =
            static_cast<int>(std::ceil(metrics.height)) + 2 * image->padding;
        image->baseline =
            image->padding + static_cast<int>(std::lround(line.baseline));

        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = image->width;
        info.bmiHeader.biHeight = -image->height;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        info.bmiHeader.biCompression = BI_RGB;
        void* bits = nullptr;
        HDC memory = CreateCompatibleDC(nullptr);
        image->bitmap =
            CreateDIBSection(memory, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
        bool ok = false;
        if (memory && image->bitmap) {
            HGDIOBJ previous = SelectObject(memory, image->bitmap);
            D2D1_POINT_2F origin = D2D1::Point2F(
                static_cast<FLOAT>(image->padding),
                static_cast<FLOAT>(image->baseline) - line.baseline);
            RECT bounds{0, 0, image->width, image->height};
            ok = Paint(memory, bounds, layout, origin, color) ||
                 Paint(memory, bounds, layout, origin, color);
            GdiFlush();
            SelectObject(memory, previous);
        }
        if (memory) {
            DeleteDC(memory);
        }
        if (!ok && image->bitmap) {
            DeleteObject(image->bitmap);
            image->bitmap = nullptr;
        }
        return ok;
    }

    bool Paint(HDC memory,
               const RECT& bounds,
               IDWriteTextLayout* layout,
               D2D1_POINT_2F origin,
               COLORREF color) {
        if (!m_target) {
            D2D1_RENDER_TARGET_PROPERTIES properties =
                D2D1::RenderTargetProperties(
                    D2D1_RENDER_TARGET_TYPE_SOFTWARE,  // don't load the
                                                       // graphics driver in
                                                       // Explorer
                    D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                                      D2D1_ALPHA_MODE_PREMULTIPLIED),
                    96.0f, 96.0f);
            if (FAILED(m_d2d->CreateDCRenderTarget(&properties, &m_target))) {
                return false;
            }
        }

        ID2D1SolidColorBrush* brush = nullptr;
        bool ok = SUCCEEDED(m_target->BindDC(memory, &bounds)) &&
                  SUCCEEDED(m_target->CreateSolidColorBrush(
                      D2D1::ColorF(GetRValue(color) / 255.0f,
                                   GetGValue(color) / 255.0f,
                                   GetBValue(color) / 255.0f),
                      &brush));
        if (ok) {
            m_target->BeginDraw();
            m_target->Clear(D2D1::ColorF(0.0f, 0.0f, 0.0f, 0.0f));
            m_target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
            m_target->DrawTextLayout(origin, layout, brush,
                                     D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT);
            ok = SUCCEEDED(m_target->EndDraw());
        }
        SafeRelease(&brush);
        if (!ok) {
            SafeRelease(&m_target);  // will be created again next time
        }
        return ok;
    }

    void ClearCache() {
        for (auto& item : m_cache) {
            DeleteObject(item.second.bitmap);
        }
        m_cache.clear();
    }

    bool m_initTried = false;
    ID2D1Factory* m_d2d = nullptr;
    IDWriteFactory* m_dwrite = nullptr;
    IDWriteFont* m_font = nullptr;
    ID2D1DCRenderTarget* m_target = nullptr;
    std::unordered_map<std::wstring, EmojiBitmap> m_cache;
};

Renderer g_renderer;  // only used by the taskbar thread while the mod is loaded
DrawThemeTextEx_t DrawThemeTextEx_Original;
std::atomic<int> g_hookRefCount;
std::atomic<bool> g_unloading;

// Is the current thread the one that draws the taskbar?
bool IsTaskbarThread() {
    static std::atomic<DWORD> taskbarThreadId;
    if (!taskbarThreadId) {
        HWND hWnd = nullptr;
        while (
            (hWnd = FindWindowEx(nullptr, hWnd, L"Shell_TrayWnd", nullptr))) {
            DWORD processId = 0;
            DWORD threadId = GetWindowThreadProcessId(hWnd, &processId);
            if (processId == GetCurrentProcessId()) {
                taskbarThreadId = threadId;
                break;
            }
        }
    }
    return taskbarThreadId == GetCurrentThreadId();
}

HRESULT WINAPI DrawThemeTextEx_Hook(HTHEME hTheme,
                                    HDC hdc,
                                    int iPartId,
                                    int iStateId,
                                    LPCWSTR pszText,
                                    int cchText,
                                    DWORD dwTextFlags,
                                    LPRECT pRect,
                                    const DTTOPTS* pOptions) {
    g_hookRefCount++;
    bool drawn = !g_unloading && MayContainEmoji(pszText, cchText) &&
                 IsTaskbarThread() &&
                 g_renderer.TryDraw(DrawThemeTextEx_Original, hTheme, hdc,
                                    iPartId, iStateId, pszText, cchText,
                                    dwTextFlags, pRect, pOptions);
    HRESULT hr = drawn ? S_OK
                       : DrawThemeTextEx_Original(hTheme, hdc, iPartId,
                                                  iStateId, pszText, cchText,
                                                  dwTextFlags, pRect, pOptions);
    g_hookRefCount--;
    return hr;
}

// Redraws the taskbars so that the change is visible right away.
void RedrawTaskbars() {
    for (PCWSTR className : {L"Shell_TrayWnd", L"Shell_SecondaryTrayWnd"}) {
        HWND hWnd = nullptr;
        while ((hWnd = FindWindowEx(nullptr, hWnd, className, nullptr))) {
            DWORD processId = 0;
            GetWindowThreadProcessId(hWnd, &processId);
            if (processId == GetCurrentProcessId()) {
                RedrawWindow(hWnd, nullptr, nullptr,
                             RDW_INVALIDATE | RDW_ALLCHILDREN);
            }
        }
    }
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    return WindhawkUtils::SetFunctionHook(DrawThemeTextEx, DrawThemeTextEx_Hook,
                                          &DrawThemeTextEx_Original);
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    RedrawTaskbars();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;
}

void Wh_ModUninit() {
    Wh_Log(L">");

    while (g_hookRefCount > 0) {
        Sleep(20);
    }

    g_renderer.Release();
    RedrawTaskbars();
}

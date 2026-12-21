// ==WindhawkMod==
// @id              qr-code-generator
// @name            QR Code Generator
// @description     Turn anything you copy, or type, into a crisp QR code with a native flyout, live preview, copying, and saving as PNG, JPG, SVG and more.
// @version         1.0.0
// @author          DpakB
// @homepage        https://dpakb.com
// @github          https://github.com/DeepakBalaraman
// @twitter         https://twitter.com/dpakb_
// @donateUrl       https://buymeacoffee.com/dpakb
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -luser32 -lgdi32 -lshell32 -lole32 -ladvapi32 -lcomctl32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# QR Code Generator

![Sample Screenshot](https://raw.githubusercontent.com/DeepakBalaraman/qr-code-generator/master/assets/screenshot.png)

Press **Win+Shift+Q** and a small flyout rises with whatever you
last copied already turned into a QR code. Type or paste to change the content
and the code redraws as you type. Copy the image or save it in whatever format
and folder you like without leaving the card.

The card opens where the Windows clipboard flyout does - centered just above the
taskbar, on the monitor you are working on - and closes with **Esc**, with the
shortcut again, or when you click away. Out of the box it follows the clipboard:
open it after copying something and that is what you see. The icon it puts in the
notification area is the other way in, and its left click opens the card too.

## What it does

- Reads the clipboard when it opens: text, a copied file from Explorer, or an
  ordinary link. An image on the clipboard gets a clear message instead of a
  broken code.
- Follows the clipboard while the card is open, as long as you have not started
  editing the field yourself.
- Clears or pastes with the two small buttons at the right end of the field, so
  the content can be swapped without reaching for the keyboard.
- Understands what it is looking at. Bare domains such as `example.com` become
  a working `https://` link, a copied file becomes a `file:///` link a phone can
  open, and the card labels the content as a link, Wi-Fi details, a vCard, an
  email address, a phone number, a location or plain text.
- Shows the QR version, error correction level and character count, and warns
  when the chosen colors are too close together to scan reliably.
- Keeps the modules on whole pixels and supports square, rounded and dot
  modules, so the code stays crisp and scans from the screen.
- Lets you restyle the code itself: the shape and color of the three finder
  squares, an optional two-color gradient across the modules, four ready-made
  color presets, and the quiet zone around them.
- Puts a small picture in the middle of the code when you point it at a logo
  file, stepping up to High error correction while it is there so the code
  still scans.
- Saves the way you want it: ask for a folder and a name every time or save
  straight to your own folder, as PNG, JPG, BMP, GIF, TIFF or a vector SVG, at
  any size from 128 to 4096 pixels, with or without a transparent background
  and with an optional caption underneath.
- Unfolds the same controls inside the card: the sliders button in the header
  shows rows of chips for the shape, the finder, the palette, the presets, the
  colors, the gradient, the save format and the export size, so the code can be
  restyled on the spot instead of through Settings.

## Shortcuts

- **Win+Shift+Q** opens or closes the card. Rebind it in Settings > Shortcut.
- **Esc** closes the card.
- **Ctrl+Shift+C** copies the QR image to the clipboard. Clicking the code does
  the same.
- **Ctrl+S** saves the code, asking for a folder, a name and a format first
  unless that question is turned off in Settings.

## Settings

- **Shortcut** - the key and the Win, Ctrl, Alt and Shift modifiers.
- **Behavior** - whether it follows the clipboard, domain and file path helpers,
  closing on focus loss or after copying, and the tray icon including what a
  left click on it does.
- **Placement** - where the card opens: above the taskbar like the clipboard
  flyout, pinned to any corner, edge or the center, or at the pointer. Pick the
  monitor it follows - the active window, the pointer or the primary display -
  and nudge the result with a horizontal and a vertical offset.
- **Code** - error correction level with automatic fallback for long text, mask
  pattern, quiet zone, size, module shape, finder pattern style and color, an
  optional gradient, the color style (classic, inverted, accent, custom or one
  of four presets), and an optional logo in the middle with its size.
- **Saving** - whether to ask where to save each time, the default format, the
  export size, a transparent background, a caption printed under the code, JPG
  quality, the folder used when it does not ask, and whether the encoded text
  goes into a .txt next to the image.
- **Appearance** - light, dark or system theme, the accent color, an accent
  tinted card, how solid the card is, the status line and keyboard hints, and
  the opening animation.

## Restyling from the card

The three-slider button in the header, left of the close button, unfolds the
design rows inside the card: Shape, Finder, Palette, Presets, Colors, Gradient,
Format and Export. A click on a chip applies it at once - the code redraws, the
status line and the save button follow, and the card grows to fit the panel and
shrinks back when it is folded away. On a short display the rows tighten and the
code gives up a little size so the buttons stay on screen.

The four color chips are painted with the color they set and open the Windows
color picker. Ink and Paper are the module and background colors, Finder paints
the three corner squares, and Fade is the second color of the gradient;
right-click the Finder chip to hand it back to Auto, where the finders follow
the ink again. The Presets chips are painted with their own colors, so a pair
can be judged before it is applied. The Export row pairs the saved pixel size
with a transparent background.

What you pick here is remembered between runs in the mod's own storage, and it
gives way to the settings: changing any of the same options in Settings clears
the card's copies, so the settings always have the last word.

## Good to know

Everything happens locally: the mod never sends the content anywhere, and the
clipboard is only read to build the code in front of you.

A QR code carries text, so a screenshot or photo on the clipboard cannot become
one. The field is a single line, which is what links and Wi-Fi details use;
line breaks in copied text are folded into spaces by the edit field.

Very long text is capped by the QR standard. When it no longer fits, the card
says so, and with **Adaptive error correction** on it first retries at a lower
error correction level. Text that could never fit is not shoved into the field at
all: the card keeps what you had and tells you the copy in the clipboard was
ignored.

A transparent background is kept by PNG, TIFF and SVG. JPG, BMP and GIF have no
real transparency, so they always get the background color instead. SVG is
vector output: the code stays sharp at any size, and every shape in it is the
one you see in the card.

A logo covers modules, so the code switches to High error correction while one
is set and long text walks down the adaptive ladder from there. Keep the logo
small - a fifth of the code's width or less is a good start - and scan the saved
file once before it goes anywhere important. If the file cannot be read, the
status line says so instead of quietly leaving the logo out.

A caption is printed under the code in the saved file, which means it needs an
opaque strip to sit on, so setting one turns the transparent background off for
that save. The SVG keeps the caption as real text, so it stays sharp at any
size, and the logo goes in as embedded image data so the file has no outside
dependencies.

The save dialog opens in the folder you used last and starts on a timestamped
name, and it swaps the extension whenever you pick another format, so a JPG is
never written with a .png on it.

The mod runs in a small process of its own rather than inside Explorer, so an
Explorer restart does not take it down.

## Credits

QR encoding is [Project Nayuki's QR Code generator library](https://github.com/nayuki/QR-Code-generator)
(MIT). It is embedded in the source with its copyright notice and adapted to
build without exceptions. Thanks, Nayuki.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Shortcut:
  - HotkeyKey: "Q"
    $name: Shortcut key
    $description: "A letter, digit or function key, for example Q or F8."
  - HotkeyWin: true
    $name: Use the Windows key
    $description: "Win+Shift+Q is free by default. Turn this off to use Ctrl, Alt or Shift alone."
  - HotkeyCtrl: false
    $name: Use Ctrl
    $description: "Add Ctrl to the shortcut."
  - HotkeyAlt: false
    $name: Use Alt
    $description: "Add Alt to the shortcut."
  - HotkeyShift: true
    $name: Use Shift
    $description: "Add Shift to the shortcut."
- Behavior:
  - FollowClipboard: true
    $name: Follow clipboard changes
    $description: "While the card is open, update the code when something new is copied, unless you have edited the field yourself."
  - AssumeHttps: true
    $name: Complete bare domains
    $description: "Turn example.com into https://example.com so phone cameras open it as a link."
  - FilePathToUrl: true
    $name: Turn copied files into links
    $description: "Encode a copied file as a file:/// link that another device on your network can open."
  - CloseOnFocusLoss: true
    $name: Close when clicking elsewhere
    $description: "Dismiss the card when it loses focus, like the clipboard flyout."
  - CloseOnCopy: false
    $name: Close after copying
    $description: "Dismiss the card once the QR image has been copied."
  - CopyOnClick: true
    $name: Copy when clicking the code
    $description: "Click the QR code itself to copy it as an image."
  - ShowTrayIcon: true
    $name: Show a tray icon
    $description: "Adds a notification area icon that can open the card and copy or save the last code. Useful when the shortcut is taken."
  - TrayClick: open
    $name: What a left click on the tray icon does
    $description: "Open shows the card, which is the quickest way in when the shortcut is taken. Menu shows the menu a right click gives you anywhere."
    $options:
      - open: Open the card
      - menu: Show the menu
  - AutoCloseSeconds: 0
    $name: Auto-close after (seconds)
    $description: "Close the card on its own after this many seconds. 0 keeps it open until you dismiss it."
- Placement:
  - Position: clipboard
    $name: Where the card opens
    $description: "Above the taskbar copies the Windows clipboard flyout. The grid choices pin the card to a corner, an edge or the center; At the pointer follows the mouse, and the offsets fine-tune any of them."
    $options:
      - clipboard: Above the taskbar (like Win+V)
      - topLeft: Top left
      - top: Top
      - topRight: Top right
      - left: Left
      - center: Center
      - right: Right
      - bottomLeft: Bottom left
      - bottom: Bottom
      - bottomRight: Bottom right
      - cursor: At the pointer
  - Monitor: active
    $name: Which monitor
    $description: "Active window follows the monitor of the window you are working in. Pointer follows the mouse, and Primary always uses the main display."
    $options:
      - active: The active window's monitor
      - pointer: The monitor with the pointer
      - primary: The primary monitor
  - HorizontalOffset: 0
    $name: Horizontal offset (pixels)
    $description: "Nudges the card right for a positive value, left for a negative one."
    #! $min: -4000
    #! $max: 4000
  - VerticalOffset: 0
    $name: Vertical offset (pixels)
    $description: "Nudges the card down for a positive value, up for a negative one."
    #! $min: -4000
    #! $max: 4000
- Code:
  - ErrorCorrection: medium
    $name: Error correction
    $description: "Higher levels survive more damage but hold less text. Medium is the usual choice."
    $options:
      - low: Low (7%)
      - medium: Medium (15%)
      - quartile: Quartile (25%)
      - high: High (30%)
  - AdaptiveEcc: true
    $name: Adaptive error correction
    $description: "When the text is too long for the chosen level, retry at a lower level rather than refusing to draw a code."
  - Mask: auto
    $name: Mask pattern
    $description: "Auto picks the pattern that scans best. A fixed pattern is for matching a particular look."
    $options:
      - auto: Auto
      - mask0: Mask 0
      - mask1: Mask 1
      - mask2: Mask 2
      - mask3: Mask 3
      - mask4: Mask 4
      - mask5: Mask 5
      - mask6: Mask 6
      - mask7: Mask 7
  - QuietZone: 4
    $name: Quiet zone (modules)
    $description: "The light margin around the code. The standard asks for 4; anything below 2 can be hard to scan."
  - Size: 240
    $name: Code size (pixels at 100% scale)
    $description: "How wide the QR code is drawn, from 160 to 360. The card grows with it."
  - ModuleShape: square
    $name: Module shape
    $description: "Square is the most reliable. Rounded softens the corners where modules meet; dots draws circles."
    $options:
      - square: Square
      - rounded: Rounded
      - dots: Dots
  - FinderStyle: square
    $name: Finder pattern style
    $description: "The three large squares in the corners. Square is the most reliable; rounded and circle soften the code without touching the data."
    $options:
      - square: Square
      - rounded: Rounded
      - circle: Circle
  - FinderColor: ""
    $name: Finder pattern color
    $description: "Hex color for the three corner squares, for example #2F6FEB. Leave empty to use the foreground color, or a gradient when one is on."
  - Gradient: off
    $name: Gradient
    $description: "Fades the modules from the foreground color into the one below. Keep the two colors well apart so the code still scans."
    $options:
      - off: Off
      - vertical: Top to bottom
      - horizontal: Left to right
      - diagonal: Corner to corner
  - GradientColor: "#4CC2FF"
    $name: Gradient end color
    $description: "The second color when a gradient is on, for example #4CC2FF."
  - ColorStyle: classic
    $name: Code colors
    $description: "Classic is dark modules on white, which scans best. Inverted flips it. Accent uses the accent color on white. Custom uses the two colors below. The four presets are ready-made pairs with a wide gap in lightness."
    $options:
      - classic: Classic
      - inverted: Inverted
      - accent: Accent
      - custom: Custom
      - midnight: Midnight preset
      - forest: Forest preset
      - sand: Sand preset
      - grape: Grape preset
  - Foreground: "#101010"
    $name: Custom foreground color
    $description: "Hex color for the dark modules when Code colors is Custom, for example #101010."
  - Background: "#FFFFFF"
    $name: Custom background color
    $description: "Hex color behind the code when Code colors is Custom, for example #FFFFFF."
  - Logo: ""
    $name: Center logo (image file)
    $description: "Full path to a PNG, JPG, GIF or BMP drawn in the middle of the code, for example C:\\Users\\You\\logo.png. Leave empty for none. The picture is a mark, so it is meant to be small: anything over 2048 pixels on a side is refused, and the card says so. The logo covers modules, so the code steps up to High error correction while it is on."
  - LogoSize: 18
    $name: Center logo size (% of the code)
    $description: "How much of the code's width the logo takes up. Keep it small: the bigger it is, the harder the code is to scan."
    #! $min: 8
    #! $max: 30
- Saving:
  - AskWhereToSave: true
    $name: Ask where to save
    $description: "Show the Windows save dialog every time, so the folder, the name and the format are yours to pick. Turn it off to save straight into the folder below."
  - Format: png
    $name: Default format
    $description: "The format the save dialog starts with. SVG keeps the code as vector shapes, and PNG, TIFF and SVG can keep a transparent background."
    $options:
      - png: PNG image
      - jpg: JPG image
      - bmp: BMP image
      - gif: GIF image
      - tiff: TIFF image
      - svg: SVG vector
  - ExportSize: 1024
    $name: Export size (pixels)
    $description: "How wide the saved image is. The card preview still fits the window; this only affects the file."
    #! $min: 128
    #! $max: 4096
  - TransparentBackground: false
    $name: Transparent background
    $description: "Saves the light modules as transparent so the code sits on any color. PNG, TIFF and SVG keep it; JPG, BMP and GIF fall back to the background color."
  - Caption: ""
    $name: Caption under the code
    $description: "A line of text printed under the code in the saved file, for example a name or a short note. It needs something to sit on, so a caption turns the transparent background off."
  - JpegQuality: 92
    $name: JPG quality
    $description: "90 and up looks lossless for a QR code. Lower values shrink the file and can soften the edges."
    #! $min: 40
    #! $max: 100
  - Folder: ""
    $name: Save folder
    $description: "Where the file goes when it does not ask. Leave empty for a QR Codes folder inside Pictures."
  - SaveTextFile: false
    $name: Save the text alongside
    $description: "Write a .txt file with the encoded content next to the image."
- Appearance:
  - Theme: system
    $name: Card theme
    $description: "System follows the Windows app theme."
    $options:
      - system: System
      - light: Light
      - dark: Dark
  - Accent: auto
    $name: Accent color
    $description: "Auto uses the Windows accent color, or enter a hex color such as #4CC2FF for the Copy button, chip and accent code style."
  - CardTint: false
    $name: Tint the card with the accent
    $description: "Washes a little of the accent color into the card surface."
  - Opacity: 100
    $name: Card opacity (%)
    $description: "How solid the card looks. Lower values let the desktop show through, which suits a floating flyout."
    #! $min: 40
    #! $max: 100
  - ShowStatus: true
    $name: Show the status line
    $description: "Shows the content type, character count, QR version and error correction level under the code."
  - ShowHints: true
    $name: Show keyboard hints
    $description: "Prints the Esc, Ctrl+Shift+C and Ctrl+S reminders in the footer."
  - Animation: true
    $name: Animate the card
    $description: "Let the card rise into place when it opens."
*/
// ==/WindhawkModSettings==

#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN

// MOD_NOREPEAT and SHGetKnownFolderPath need a modern target version. Both are
// already set by Windhawk's build, so only fill them in when they are missing.
#ifndef WINVER
#define WINVER 0x0A00
#endif
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <shlobj.h>
#include <gdiplus.h>
#include <d2d1.h>
#include <d2d1helper.h>
#include <dwrite.h>
#include <objbase.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Constants
// ---------------------------------------------------------------------------

constexpr PCWSTR kCardClass = L"WindhawkQrCard";
constexpr PCWSTR kToolMutexName = L"windhawk-tool-mod_" WH_MOD_ID;

constexpr UINT kMsgApplySettings = WM_APP + 0x101;

constexpr UINT kHotkeyId = 1;
constexpr UINT_PTR kAnimationTimer = 1;
constexpr UINT_PTR kAutoCloseTimer = 2;
constexpr UINT_PTR kFocusTimer = 3;
constexpr UINT_PTR kRegenTimer = 4;
constexpr UINT_PTR kToastTimer = 5;
constexpr UINT_PTR kClipboardTimer = 6;

constexpr UINT kTrayIconId = 1;

constexpr int kDefaultCodeSize = 240;
constexpr int kCardWidthDip = 400;
constexpr int kCardRadiusDip = 12;
constexpr int kCardPaddingDip = 20;
constexpr int kHeaderHeightDip = 26;
constexpr int kFieldHeightDip = 44;
constexpr int kFieldButtonDip = 24;
constexpr int kFooterHeightDip = 34;
constexpr int kButtonHeightDip = 30;
constexpr int kSaveButtonWidthDip = 92;
constexpr int kCopyButtonWidthDip = 78;
constexpr int kStatusHeightDip = 18;

// The card's own style panel: rows of segmented chips under the code. The rows
// come in two sizes, because eight of them at the roomy size are taller than the
// work area of a short display that is scaled up, and the footer with Copy and
// Save has to stay on screen. The card takes the size that fits before it starts
// taking space away from the code instead.
constexpr int kStylePanelPadDip = 12;
constexpr int kStyleLabelWidthDip = 58;
constexpr int kStyleRowHeightRoomy = 30;
constexpr int kStyleRowGapRoomy = 8;
constexpr int kStyleChipHeightRoomy = 26;
constexpr int kStyleRowHeightTight = 24;
constexpr int kStyleRowGapTight = 4;
constexpr int kStyleChipHeightTight = 20;
constexpr int kStyleChipGapDip = 5;
constexpr int kStyleRowCount = 8;
constexpr int kStyleOptionsPerRow = 6;

// The code is never drawn narrower than this, however little room is left.
constexpr int kCodeSizeFloorDip = 96;

// Everything the card draws above and below the code, in DIPs: the outer
// padding, the header, the field, the gap under the code, the status line and
// the footer. The code and the panel are added on top of this.
constexpr int kCardChromeDip =
    2 * kCardPaddingDip + kHeaderHeightDip + 12 + kFieldHeightDip + 16 + 12 +
    kStatusHeightDip + 14 + kFooterHeightDip;

constexpr DWORD kSlideDurationMs = 150;
constexpr int kSlideDistanceDip = 14;
constexpr DWORD kRegenDelayMs = 80;
constexpr DWORD kToastDurationMs = 1600;
constexpr DWORD kClipboardRetryMs = 60;
constexpr int kClipboardRetryLimit = 3;
constexpr int kScreenMarginDip = 24;

// The edit field holds more than any QR code can, so nothing that fits a code
// ever gets cut off here.
constexpr int kMaxContentChars = 8000;

// Message-only tray callback.
constexpr UINT kTrayCallbackMessage = WM_APP + 0x120;

// ---------------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------------

template <typename T>
void SafeRelease(T*& object) {
    if (object) {
        object->Release();
        object = nullptr;
    }
}

template <typename T>
T GetProc(PCWSTR module, const char* name) {
    HMODULE handle = GetModuleHandleW(module);
    if (!handle) {
        handle = LoadLibraryExW(module, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    }
    if (!handle) {
        return nullptr;
    }
    return reinterpret_cast<T>(GetProcAddress(handle, name));
}

std::wstring Trim(const std::wstring& text) {
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && iswspace(text[begin])) {
        begin++;
    }
    while (end > begin && iswspace(text[end - 1])) {
        end--;
    }
    return text.substr(begin, end - begin);
}

std::wstring Lower(std::wstring text) {
    for (wchar_t& c : text) {
        c = static_cast<wchar_t>(towlower(c));
    }
    return text;
}

bool EqualsNoCase(PCWSTR value, PCWSTR expected) {
    return value && _wcsicmp(value, expected) == 0;
}

float Clamp01(float value) {
    return value < 0.0f ? 0.0f : value > 1.0f ? 1.0f : value;
}

// ---------------------------------------------------------------------------
// Colors
// ---------------------------------------------------------------------------

struct Color {
    float r, g, b, a;
};

constexpr Color Rgb(int r, int g, int b, float a = 1.0f) {
    return {r / 255.0f, g / 255.0f, b / 255.0f, a};
}

inline Color Mix(const Color& x, const Color& y, float t) {
    return {x.r + (y.r - x.r) * t, x.g + (y.g - x.g) * t,
            x.b + (y.b - x.b) * t, x.a + (y.a - x.a) * t};
}

inline Color WithAlpha(Color c, float a) {
    c.a = a;
    return c;
}

inline D2D1_COLOR_F ToD2D(const Color& c) {
    return D2D1_COLOR_F{c.r, c.g, c.b, c.a};
}

constexpr Color kWhite = Rgb(255, 255, 255);
constexpr Color kBlack = Rgb(0, 0, 0);
constexpr Color kFallbackAccent = Rgb(76, 194, 255);
constexpr Color kWarning = Rgb(255, 185, 0);

bool ParseHexColor(PCWSTR raw, uint32_t& out) {
    if (!raw) {
        return false;
    }
    std::wstring text = Trim(raw);
    if (text.empty()) {
        return false;
    }
    if (text[0] == L'#') {
        text.erase(0, 1);
    } else if (text.size() > 2 && text[0] == L'0' &&
               (text[1] == L'x' || text[1] == L'X')) {
        text.erase(0, 2);
    }
    if (text.size() == 3) {
        text = {text[0], text[0], text[1], text[1], text[2], text[2]};
    }
    if (text.size() != 6 ||
        text.find_first_not_of(L"0123456789abcdefABCDEF") != std::wstring::npos) {
        return false;
    }
    out = static_cast<uint32_t>(wcstoul(text.c_str(), nullptr, 16));
    return true;
}

Color ColorFromRgbValue(uint32_t rgb) {
    return Rgb((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
}

// The stored Windows accent is 0xAABBGGRR.
Color WindowsAccentColor() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM",
                     L"AccentColor", RRF_RT_REG_DWORD, nullptr, &value,
                     &size) == ERROR_SUCCESS) {
        uint32_t rgb = ((value & 0xFF) << 16) | (value & 0xFF00) |
                       ((value >> 16) & 0xFF);
        return ColorFromRgbValue(rgb);
    }
    return kFallbackAccent;
}

bool SystemUsesDarkTheme() {
    DWORD value = 1;
    DWORD size = sizeof(value);
    if (RegGetValueW(
            HKEY_CURRENT_USER,
            L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
            L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value,
            &size) != ERROR_SUCCESS) {
        return true;
    }
    return value == 0;
}

float RelativeLuminance(const Color& c) {
    auto channel = [](float v) {
        return v <= 0.03928f ? v / 12.92f
                             : std::pow((v + 0.055f) / 1.055f, 2.4f);
    };
    return 0.2126f * channel(c.r) + 0.7152f * channel(c.g) +
           0.0722f * channel(c.b);
}

float ContrastRatio(const Color& a, const Color& b) {
    const float la = RelativeLuminance(a);
    const float lb = RelativeLuminance(b);
    return (std::max(la, lb) + 0.05f) / (std::min(la, lb) + 0.05f);
}

// Picks black or white for text drawn on top of the given fill.
Color OnColor(const Color& background) {
    return ContrastRatio(background, kBlack) >= ContrastRatio(background, kWhite)
               ? kBlack
               : kWhite;
}

// ---------------------------------------------------------------------------
// QR encoder: Project Nayuki's QR Code generator library (MIT).
// https://github.com/nayuki/QR-Code-generator
//
// Trimmed to the header and implementation this mod uses, and its throw
// statements are replaced with std::abort() so the mod never depends on
// exception support. The caller checks the version-40 capacity first, so
// those abort paths are unreachable.
// ---------------------------------------------------------------------------

/* 
 * QR Code generator library (C++)
 * 
 * Copyright (c) Project Nayuki. (MIT License)
 * https://www.nayuki.io/page/qr-code-generator-library
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 * - The above copyright notice and this permission notice shall be included in
 *   all copies or substantial portions of the Software.
 * - The Software is provided "as is", without warranty of any kind, express or
 *   implied, including but not limited to the warranties of merchantability,
 *   fitness for a particular purpose and noninfringement. In no event shall the
 *   authors or copyright holders be liable for any claim, damages or other
 *   liability, whether in an action of contract, tort or otherwise, arising from,
 *   out of or in connection with the Software or the use or other dealings in the
 *   Software.
 */


#include <array>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>


namespace qrcodegen {

/* 
 * A segment of character/binary/control data in a QR Code symbol.
 * Instances of this class are immutable.
 * The mid-level way to create a segment is to take the payload data
 * and call a static factory function such as QrSegment::makeNumeric().
 * The low-level way to create a segment is to custom-make the bit buffer
 * and call the QrSegment() constructor with appropriate values.
 * This segment class imposes no length restrictions, but QR Codes have restrictions.
 * Even in the most favorable conditions, a QR Code can only hold 7089 characters of data.
 * Any segment longer than this is meaningless for the purpose of generating QR Codes.
 */
class QrSegment final {
	
	/*---- Public helper enumeration ----*/
	
	/* 
	 * Describes how a segment's data bits are interpreted. Immutable.
	 */
	public: class Mode final {
		
		/*-- Constants --*/
		
		public: static const Mode NUMERIC;
		public: static const Mode ALPHANUMERIC;
		public: static const Mode BYTE;
		public: static const Mode KANJI;
		public: static const Mode ECI;
		
		
		/*-- Fields --*/
		
		// The mode indicator bits, which is a uint4 value (range 0 to 15).
		private: int modeBits;
		
		// Number of character count bits for three different version ranges.
		private: int numBitsCharCount[3];
		
		
		/*-- Constructor --*/
		
		private: Mode(int mode, int cc0, int cc1, int cc2);
		
		
		/*-- Methods --*/
		
		/* 
		 * (Package-private) Returns the mode indicator bits, which is an unsigned 4-bit value (range 0 to 15).
		 */
		public: int getModeBits() const;
		
		/* 
		 * (Package-private) Returns the bit width of the character count field for a segment in
		 * this mode in a QR Code at the given version number. The result is in the range [0, 16].
		 */
		public: int numCharCountBits(int ver) const;
		
	};
	
	
	
	/*---- Static factory functions (mid level) ----*/
	
	/* 
	 * Returns a segment representing the given binary data encoded in
	 * byte mode. All input byte vectors are acceptable. Any text string
	 * can be converted to UTF-8 bytes and encoded as a byte mode segment.
	 */
	public: static QrSegment makeBytes(const std::vector<std::uint8_t> &data);
	
	
	/* 
	 * Returns a segment representing the given string of decimal digits encoded in numeric mode.
	 */
	public: static QrSegment makeNumeric(const char *digits);
	
	
	/* 
	 * Returns a segment representing the given text string encoded in alphanumeric mode.
	 * The characters allowed are: 0 to 9, A to Z (uppercase only), space,
	 * dollar, percent, asterisk, plus, hyphen, period, slash, colon.
	 */
	public: static QrSegment makeAlphanumeric(const char *text);
	
	
	/* 
	 * Returns a list of zero or more segments to represent the given text string. The result
	 * may use various segment modes and switch modes to optimize the length of the bit stream.
	 */
	public: static std::vector<QrSegment> makeSegments(const char *text);
	
	
	/* 
	 * Returns a segment representing an Extended Channel Interpretation
	 * (ECI) designator with the given assignment value.
	 */
	public: static QrSegment makeEci(long assignVal);
	
	
	/*---- Public static helper functions ----*/
	
	/* 
	 * Tests whether the given string can be encoded as a segment in numeric mode.
	 * A string is encodable iff each character is in the range 0 to 9.
	 */
	public: static bool isNumeric(const char *text);
	
	
	/* 
	 * Tests whether the given string can be encoded as a segment in alphanumeric mode.
	 * A string is encodable iff each character is in the following set: 0 to 9, A to Z
	 * (uppercase only), space, dollar, percent, asterisk, plus, hyphen, period, slash, colon.
	 */
	public: static bool isAlphanumeric(const char *text);
	
	
	
	/*---- Instance fields ----*/
	
	/* The mode indicator of this segment. Accessed through getMode(). */
	private: const Mode *mode;
	
	/* The length of this segment's unencoded data. Measured in characters for
	 * numeric/alphanumeric/kanji mode, bytes for byte mode, and 0 for ECI mode.
	 * Always zero or positive. Not the same as the data's bit length.
	 * Accessed through getNumChars(). */
	private: int numChars;
	
	/* The data bits of this segment. Accessed through getData(). */
	private: std::vector<bool> data;
	
	
	/*---- Constructors (low level) ----*/
	
	/* 
	 * Creates a new QR Code segment with the given attributes and data.
	 * The character count (numCh) must agree with the mode and the bit buffer length,
	 * but the constraint isn't checked. The given bit buffer is copied and stored.
	 */
	public: QrSegment(const Mode &md, int numCh, const std::vector<bool> &dt);
	
	
	/* 
	 * Creates a new QR Code segment with the given parameters and data.
	 * The character count (numCh) must agree with the mode and the bit buffer length,
	 * but the constraint isn't checked. The given bit buffer is moved and stored.
	 */
	public: QrSegment(const Mode &md, int numCh, std::vector<bool> &&dt);
	
	
	/*---- Methods ----*/
	
	/* 
	 * Returns the mode field of this segment.
	 */
	public: const Mode &getMode() const;
	
	
	/* 
	 * Returns the character count field of this segment.
	 */
	public: int getNumChars() const;
	
	
	/* 
	 * Returns the data bits of this segment.
	 */
	public: const std::vector<bool> &getData() const;
	
	
	// (Package-private) Calculates the number of bits needed to encode the given segments at
	// the given version. Returns a non-negative number if successful. Otherwise returns -1 if a
	// segment has too many characters to fit its length field, or the total bits exceeds INT_MAX.
	public: static int getTotalBits(const std::vector<QrSegment> &segs, int version);
	
	
	/*---- Private constant ----*/
	
	/* The set of all legal characters in alphanumeric mode, where
	 * each character value maps to the index in the string. */
	private: static const char *ALPHANUMERIC_CHARSET;
	
};



/* 
 * A QR Code symbol, which is a type of two-dimension barcode.
 * Invented by Denso Wave and described in the ISO/IEC 18004 standard.
 * Instances of this class represent an immutable square grid of dark and light cells.
 * The class provides static factory functions to create a QR Code from text or binary data.
 * The class covers the QR Code Model 2 specification, supporting all versions (sizes)
 * from 1 to 40, all 4 error correction levels, and 4 character encoding modes.
 * 
 * Ways to create a QR Code object:
 * - High level: Take the payload data and call QrCode::encodeText() or QrCode::encodeBinary().
 * - Mid level: Custom-make the list of segments and call QrCode::encodeSegments().
 * - Low level: Custom-make the array of data codeword bytes (including
 *   segment headers and final padding, excluding error correction codewords),
 *   supply the appropriate version number, and call the QrCode() constructor.
 * (Note that all ways require supplying the desired error correction level.)
 */
class QrCode final {
	
	/*---- Public helper enumeration ----*/
	
	/* 
	 * The error correction level in a QR Code symbol.
	 */
	public: enum class Ecc {
		LOW = 0 ,  // The QR Code can tolerate about  7% erroneous codewords
		MEDIUM  ,  // The QR Code can tolerate about 15% erroneous codewords
		QUARTILE,  // The QR Code can tolerate about 25% erroneous codewords
		HIGH    ,  // The QR Code can tolerate about 30% erroneous codewords
	};
	
	
	// Returns a value in the range 0 to 3 (unsigned 2-bit integer).
	private: static int getFormatBits(Ecc ecl);
	
	
	
	/*---- Static factory functions (high level) ----*/
	
	/* 
	 * Returns a QR Code representing the given Unicode text string at the given error correction level.
	 * As a conservative upper bound, this function is guaranteed to succeed for strings that have 2953 or fewer
	 * UTF-8 code units (not Unicode code points) if the low error correction level is used. The smallest possible
	 * QR Code version is automatically chosen for the output. The ECC level of the result may be higher than
	 * the ecl argument if it can be done without increasing the version.
	 */
	public: static QrCode encodeText(const char *text, Ecc ecl);
	
	
	/* 
	 * Returns a QR Code representing the given binary data at the given error correction level.
	 * This function always encodes using the binary segment mode, not any text mode. The maximum number of
	 * bytes allowed is 2953. The smallest possible QR Code version is automatically chosen for the output.
	 * The ECC level of the result may be higher than the ecl argument if it can be done without increasing the version.
	 */
	public: static QrCode encodeBinary(const std::vector<std::uint8_t> &data, Ecc ecl);
	
	
	/*---- Static factory functions (mid level) ----*/
	
	/* 
	 * Returns a QR Code representing the given segments with the given encoding parameters.
	 * The smallest possible QR Code version within the given range is automatically
	 * chosen for the output. Iff boostEcl is true, then the ECC level of the result
	 * may be higher than the ecl argument if it can be done without increasing the
	 * version. The mask number is either between 0 to 7 (inclusive) to force that
	 * mask, or -1 to automatically choose an appropriate mask (which may be slow).
	 * This function allows the user to create a custom sequence of segments that switches
	 * between modes (such as alphanumeric and byte) to encode text in less space.
	 * This is a mid-level API; the high-level API is encodeText() and encodeBinary().
	 */
	public: static QrCode encodeSegments(const std::vector<QrSegment> &segs, Ecc ecl,
		int minVersion=1, int maxVersion=40, int mask=-1, bool boostEcl=true);  // All optional parameters
	
	
	
	/*---- Instance fields ----*/
	
	// Immutable scalar parameters:
	
	/* The version number of this QR Code, which is between 1 and 40 (inclusive).
	 * This determines the size of this barcode. */
	private: int version;
	
	/* The width and height of this QR Code, measured in modules, between
	 * 21 and 177 (inclusive). This is equal to version * 4 + 17. */
	private: int size;
	
	/* The error correction level used in this QR Code. */
	private: Ecc errorCorrectionLevel;
	
	/* The index of the mask pattern used in this QR Code, which is between 0 and 7 (inclusive).
	 * Even if a QR Code is created with automatic masking requested (mask = -1),
	 * the resulting object still has a mask value between 0 and 7. */
	private: int mask;
	
	// Private grids of modules/pixels, with dimensions of size*size:
	
	// The modules of this QR Code (false = light, true = dark).
	// Immutable after constructor finishes. Accessed through getModule().
	private: std::vector<std::vector<bool> > modules;
	
	// Indicates function modules that are not subjected to masking. Discarded when constructor finishes.
	private: std::vector<std::vector<bool> > isFunction;
	
	
	
	/*---- Constructor (low level) ----*/
	
	/* 
	 * Creates a new QR Code with the given version number,
	 * error correction level, data codeword bytes, and mask number.
	 * This is a low-level API that most users should not use directly.
	 * A mid-level API is the encodeSegments() function.
	 */
	public: QrCode(int ver, Ecc ecl, const std::vector<std::uint8_t> &dataCodewords, int msk);
	
	
	
	/*---- Public instance methods ----*/
	
	/* 
	 * Returns this QR Code's version, in the range [1, 40].
	 */
	public: int getVersion() const;
	
	
	/* 
	 * Returns this QR Code's size, in the range [21, 177].
	 */
	public: int getSize() const;
	
	
	/* 
	 * Returns this QR Code's error correction level.
	 */
	public: Ecc getErrorCorrectionLevel() const;
	
	
	/* 
	 * Returns this QR Code's mask, in the range [0, 7].
	 */
	public: int getMask() const;
	
	
	/* 
	 * Returns the color of the module (pixel) at the given coordinates, which is false
	 * for light or true for dark. The top left corner has the coordinates (x=0, y=0).
	 * If the given coordinates are out of bounds, then false (light) is returned.
	 */
	public: bool getModule(int x, int y) const;
	
	
	
	/*---- Private helper methods for constructor: Drawing function modules ----*/
	
	// Reads this object's version field, and draws and marks all function modules.
	private: void drawFunctionPatterns();
	
	
	// Draws two copies of the format bits (with its own error correction code)
	// based on the given mask and this object's error correction level field.
	private: void drawFormatBits(int msk);
	
	
	// Draws two copies of the version bits (with its own error correction code),
	// based on this object's version field, iff 7 <= version <= 40.
	private: void drawVersion();
	
	
	// Draws a 9*9 finder pattern including the border separator,
	// with the center module at (x, y). Modules can be out of bounds.
	private: void drawFinderPattern(int x, int y);
	
	
	// Draws a 5*5 alignment pattern, with the center module
	// at (x, y). All modules must be in bounds.
	private: void drawAlignmentPattern(int x, int y);
	
	
	// Sets the color of a module and marks it as a function module.
	// Only used by the constructor. Coordinates must be in bounds.
	private: void setFunctionModule(int x, int y, bool isDark);
	
	
	// Returns the color of the module at the given coordinates, which must be in range.
	private: bool module(int x, int y) const;
	
	
	/*---- Private helper methods for constructor: Codewords and masking ----*/
	
	// Returns a new byte string representing the given data with the appropriate error correction
	// codewords appended to it, based on this object's version and error correction level.
	private: std::vector<std::uint8_t> addEccAndInterleave(const std::vector<std::uint8_t> &data) const;
	
	
	// Draws the given sequence of 8-bit codewords (data and error correction) onto the entire
	// data area of this QR Code. Function modules need to be marked off before this is called.
	private: void drawCodewords(const std::vector<std::uint8_t> &data);
	
	
	// XORs the codeword modules in this QR Code with the given mask pattern.
	// The function modules must be marked and the codeword bits must be drawn
	// before masking. Due to the arithmetic of XOR, calling applyMask() with
	// the same mask value a second time will undo the mask. A final well-formed
	// QR Code needs exactly one (not zero, two, etc.) mask applied.
	private: void applyMask(int msk);
	
	
	// Calculates and returns the penalty score based on state of this QR Code's current modules.
	// This is used by the automatic mask choice algorithm to find the mask pattern that yields the lowest score.
	private: long getPenaltyScore() const;
	
	
	
	/*---- Private helper functions ----*/
	
	// Returns an ascending list of positions of alignment patterns for this version number.
	// Each position is in the range [0,177), and are used on both the x and y axes.
	// This could be implemented as lookup table of 40 variable-length lists of unsigned bytes.
	private: std::vector<int> getAlignmentPatternPositions() const;
	
	
	// Returns the number of data bits that can be stored in a QR Code of the given version number, after
	// all function modules are excluded. This includes remainder bits, so it might not be a multiple of 8.
	// The result is in the range [208, 29648]. This could be implemented as a 40-entry lookup table.
	private: static int getNumRawDataModules(int ver);
	
	
	// Returns the number of 8-bit data (i.e. not error correction) codewords contained in any
	// QR Code of the given version number and error correction level, with remainder bits discarded.
	// This stateless pure function could be implemented as a (40*4)-cell lookup table.
	private: static int getNumDataCodewords(int ver, Ecc ecl);
	
	
	// Returns a Reed-Solomon ECC generator polynomial for the given degree. This could be
	// implemented as a lookup table over all possible parameter values, instead of as an algorithm.
	private: static std::vector<std::uint8_t> reedSolomonComputeDivisor(int degree);
	
	
	// Returns the Reed-Solomon error correction codeword for the given data and divisor polynomials.
	private: static std::vector<std::uint8_t> reedSolomonComputeRemainder(const std::vector<std::uint8_t> &data, const std::vector<std::uint8_t> &divisor);
	
	
	// Returns the product of the two given field elements modulo GF(2^8/0x11D).
	// All inputs are valid. This could be implemented as a 256*256 lookup table.
	private: static std::uint8_t reedSolomonMultiply(std::uint8_t x, std::uint8_t y);
	
	
	// Can only be called immediately after a light run is added, and
	// returns either 0, 1, or 2. A helper function for getPenaltyScore().
	private: int finderPenaltyCountPatterns(const std::array<int,7> &runHistory) const;
	
	
	// Must be called at the end of a line (row or column) of modules. A helper function for getPenaltyScore().
	private: int finderPenaltyTerminateAndCount(bool currentRunColor, int currentRunLength, std::array<int,7> &runHistory) const;
	
	
	// Pushes the given value to the front and drops the last value. A helper function for getPenaltyScore().
	private: void finderPenaltyAddHistory(int currentRunLength, std::array<int,7> &runHistory) const;
	
	
	// Returns true iff the i'th bit of x is set to 1.
	private: static bool getBit(long x, int i);
	
	
	/*---- Constants and tables ----*/
	
	// The minimum version number supported in the QR Code Model 2 standard.
	public: static constexpr int MIN_VERSION =  1;
	
	// The maximum version number supported in the QR Code Model 2 standard.
	public: static constexpr int MAX_VERSION = 40;
	
	
	// For use in getPenaltyScore(), when evaluating which mask is best.
	private: static const int PENALTY_N1;
	private: static const int PENALTY_N2;
	private: static const int PENALTY_N3;
	private: static const int PENALTY_N4;
	
	
	private: static const std::int8_t ECC_CODEWORDS_PER_BLOCK[4][41];
	private: static const std::int8_t NUM_ERROR_CORRECTION_BLOCKS[4][41];
	
};



/*---- Public exception class ----*/

/* 
 * Thrown when the supplied data does not fit any QR Code version. Ways to handle this exception include:
 * - Decrease the error correction level if it was greater than Ecc::LOW.
 * - If the encodeSegments() function was called with a maxVersion argument, then increase
 *   it if it was less than QrCode::MAX_VERSION. (This advice does not apply to the other
 *   factory functions because they search all versions up to QrCode::MAX_VERSION.)
 * - Split the text data into better or optimal segments in order to reduce the number of bits required.
 * - Change the text or binary data to be shorter.
 * - Change the text to fit the character set of a particular segment mode (e.g. alphanumeric).
 * - Propagate the error upward to the caller/user.
 */
class data_too_long : public std::length_error {
	
	public: explicit data_too_long(const std::string &msg);
	
};



/* 
 * An appendable sequence of bits (0s and 1s). Mainly used by QrSegment.
 */
class BitBuffer final : public std::vector<bool> {
	
	/*---- Constructor ----*/
	
	// Creates an empty bit buffer (length 0).
	public: BitBuffer();
	
	
	
	/*---- Method ----*/
	
	// Appends the given number of low-order bits of the given value
	// to this buffer. Requires 0 <= len <= 31 and val < 2^len.
	public: void appendBits(std::uint32_t val, int len);
	
};

}

/* 
 * QR Code generator library (C++)
 * 
 * Copyright (c) Project Nayuki. (MIT License)
 * https://www.nayuki.io/page/qr-code-generator-library
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 * - The above copyright notice and this permission notice shall be included in
 *   all copies or substantial portions of the Software.
 * - The Software is provided "as is", without warranty of any kind, express or
 *   implied, including but not limited to the warranties of merchantability,
 *   fitness for a particular purpose and noninfringement. In no event shall the
 *   authors or copyright holders be liable for any claim, damages or other
 *   liability, whether in an action of contract, tort or otherwise, arising from,
 *   out of or in connection with the Software or the use or other dealings in the
 *   Software.
 */

#include <algorithm>
#include <cassert>
#include <climits>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <utility>

using std::int8_t;
using std::uint8_t;
using std::size_t;
using std::vector;


namespace qrcodegen {

/*---- Class QrSegment ----*/

QrSegment::Mode::Mode(int mode, int cc0, int cc1, int cc2) :
		modeBits(mode) {
	numBitsCharCount[0] = cc0;
	numBitsCharCount[1] = cc1;
	numBitsCharCount[2] = cc2;
}


int QrSegment::Mode::getModeBits() const {
	return modeBits;
}


int QrSegment::Mode::numCharCountBits(int ver) const {
	return numBitsCharCount[(ver + 7) / 17];
}


const QrSegment::Mode QrSegment::Mode::NUMERIC     (0x1, 10, 12, 14);
const QrSegment::Mode QrSegment::Mode::ALPHANUMERIC(0x2,  9, 11, 13);
const QrSegment::Mode QrSegment::Mode::BYTE        (0x4,  8, 16, 16);
const QrSegment::Mode QrSegment::Mode::KANJI       (0x8,  8, 10, 12);
const QrSegment::Mode QrSegment::Mode::ECI         (0x7,  0,  0,  0);


QrSegment QrSegment::makeBytes(const vector<uint8_t> &data) {
	if (data.size() > static_cast<unsigned int>(INT_MAX))
		std::abort();
	BitBuffer bb;
	for (uint8_t b : data)
		bb.appendBits(b, 8);
	return QrSegment(Mode::BYTE, static_cast<int>(data.size()), std::move(bb));
}


QrSegment QrSegment::makeNumeric(const char *digits) {
	BitBuffer bb;
	int accumData = 0;
	int accumCount = 0;
	int charCount = 0;
	for (; *digits != '\0'; digits++, charCount++) {
		char c = *digits;
		if (c < '0' || c > '9')
			std::abort();
		accumData = accumData * 10 + (c - '0');
		accumCount++;
		if (accumCount == 3) {
			bb.appendBits(static_cast<uint32_t>(accumData), 10);
			accumData = 0;
			accumCount = 0;
		}
	}
	if (accumCount > 0)  // 1 or 2 digits remaining
		bb.appendBits(static_cast<uint32_t>(accumData), accumCount * 3 + 1);
	return QrSegment(Mode::NUMERIC, charCount, std::move(bb));
}


QrSegment QrSegment::makeAlphanumeric(const char *text) {
	BitBuffer bb;
	int accumData = 0;
	int accumCount = 0;
	int charCount = 0;
	for (; *text != '\0'; text++, charCount++) {
		const char *temp = std::strchr(ALPHANUMERIC_CHARSET, *text);
		if (temp == nullptr)
			std::abort();
		accumData = accumData * 45 + static_cast<int>(temp - ALPHANUMERIC_CHARSET);
		accumCount++;
		if (accumCount == 2) {
			bb.appendBits(static_cast<uint32_t>(accumData), 11);
			accumData = 0;
			accumCount = 0;
		}
	}
	if (accumCount > 0)  // 1 character remaining
		bb.appendBits(static_cast<uint32_t>(accumData), 6);
	return QrSegment(Mode::ALPHANUMERIC, charCount, std::move(bb));
}


vector<QrSegment> QrSegment::makeSegments(const char *text) {
	// Select the most efficient segment encoding automatically
	vector<QrSegment> result;
	if (*text == '\0');  // Leave result empty
	else if (isNumeric(text))
		result.push_back(makeNumeric(text));
	else if (isAlphanumeric(text))
		result.push_back(makeAlphanumeric(text));
	else {
		vector<uint8_t> bytes;
		for (; *text != '\0'; text++)
			bytes.push_back(static_cast<uint8_t>(*text));
		result.push_back(makeBytes(bytes));
	}
	return result;
}


QrSegment QrSegment::makeEci(long assignVal) {
	BitBuffer bb;
	if (assignVal < 0)
		std::abort();
	else if (assignVal < (1 << 7))
		bb.appendBits(static_cast<uint32_t>(assignVal), 8);
	else if (assignVal < (1 << 14)) {
		bb.appendBits(2, 2);
		bb.appendBits(static_cast<uint32_t>(assignVal), 14);
	} else if (assignVal < 1000000L) {
		bb.appendBits(6, 3);
		bb.appendBits(static_cast<uint32_t>(assignVal), 21);
	} else
		std::abort();
	return QrSegment(Mode::ECI, 0, std::move(bb));
}


QrSegment::QrSegment(const Mode &md, int numCh, const std::vector<bool> &dt) :
		mode(&md),
		numChars(numCh),
		data(dt) {
	if (numCh < 0)
		std::abort();
}


QrSegment::QrSegment(const Mode &md, int numCh, std::vector<bool> &&dt) :
		mode(&md),
		numChars(numCh),
		data(std::move(dt)) {
	if (numCh < 0)
		std::abort();
}


int QrSegment::getTotalBits(const vector<QrSegment> &segs, int version) {
	int result = 0;
	for (const QrSegment &seg : segs) {
		int ccbits = seg.mode->numCharCountBits(version);
		if (seg.numChars >= (1L << ccbits))
			return -1;  // The segment's length doesn't fit the field's bit width
		if (4 + ccbits > INT_MAX - result)
			return -1;  // The sum will overflow an int type
		result += 4 + ccbits;
		if (seg.data.size() > static_cast<unsigned int>(INT_MAX - result))
			return -1;  // The sum will overflow an int type
		result += static_cast<int>(seg.data.size());
	}
	return result;
}


bool QrSegment::isNumeric(const char *text) {
	for (; *text != '\0'; text++) {
		char c = *text;
		if (c < '0' || c > '9')
			return false;
	}
	return true;
}


bool QrSegment::isAlphanumeric(const char *text) {
	for (; *text != '\0'; text++) {
		if (std::strchr(ALPHANUMERIC_CHARSET, *text) == nullptr)
			return false;
	}
	return true;
}


const QrSegment::Mode &QrSegment::getMode() const {
	return *mode;
}


int QrSegment::getNumChars() const {
	return numChars;
}


const std::vector<bool> &QrSegment::getData() const {
	return data;
}


const char *QrSegment::ALPHANUMERIC_CHARSET = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ $%*+-./:";



/*---- Class QrCode ----*/

int QrCode::getFormatBits(Ecc ecl) {
	switch (ecl) {
		case Ecc::LOW     :  return 1;
		case Ecc::MEDIUM  :  return 0;
		case Ecc::QUARTILE:  return 3;
		case Ecc::HIGH    :  return 2;
		default:  std::abort();
	}
}


QrCode QrCode::encodeText(const char *text, Ecc ecl) {
	vector<QrSegment> segs = QrSegment::makeSegments(text);
	return encodeSegments(segs, ecl);
}


QrCode QrCode::encodeBinary(const vector<uint8_t> &data, Ecc ecl) {
	vector<QrSegment> segs{QrSegment::makeBytes(data)};
	return encodeSegments(segs, ecl);
}


QrCode QrCode::encodeSegments(const vector<QrSegment> &segs, Ecc ecl,
		int minVersion, int maxVersion, int mask, bool boostEcl) {
	if (!(MIN_VERSION <= minVersion && minVersion <= maxVersion && maxVersion <= MAX_VERSION) || mask < -1 || mask > 7)
		std::abort();
	
	// Find the minimal version number to use
	int version, dataUsedBits;
	for (version = minVersion; ; version++) {
		int dataCapacityBits = getNumDataCodewords(version, ecl) * 8;  // Number of data bits available
		dataUsedBits = QrSegment::getTotalBits(segs, version);
		if (dataUsedBits != -1 && dataUsedBits <= dataCapacityBits)
			break;  // This version number is found to be suitable
		if (version >= maxVersion) {  // All versions in the range could not fit the given data
			std::ostringstream sb;
			if (dataUsedBits == -1)
				sb << "Segment too long";
			else {
				sb << "Data length = " << dataUsedBits << " bits, ";
				sb << "Max capacity = " << dataCapacityBits << " bits";
			}
			std::abort();
		}
	}
	assert(dataUsedBits != -1);
	
	// Increase the error correction level while the data still fits in the current version number
	for (Ecc newEcl : {Ecc::MEDIUM, Ecc::QUARTILE, Ecc::HIGH}) {  // From low to high
		if (boostEcl && dataUsedBits <= getNumDataCodewords(version, newEcl) * 8)
			ecl = newEcl;
	}
	
	// Concatenate all segments to create the data bit string
	BitBuffer bb;
	for (const QrSegment &seg : segs) {
		bb.appendBits(static_cast<uint32_t>(seg.getMode().getModeBits()), 4);
		bb.appendBits(static_cast<uint32_t>(seg.getNumChars()), seg.getMode().numCharCountBits(version));
		bb.insert(bb.end(), seg.getData().begin(), seg.getData().end());
	}
	assert(bb.size() == static_cast<unsigned int>(dataUsedBits));
	
	// Add terminator and pad up to a byte if applicable
	size_t dataCapacityBits = static_cast<size_t>(getNumDataCodewords(version, ecl)) * 8;
	assert(bb.size() <= dataCapacityBits);
	bb.appendBits(0, std::min(4, static_cast<int>(dataCapacityBits - bb.size())));
	bb.appendBits(0, (8 - static_cast<int>(bb.size() % 8)) % 8);
	assert(bb.size() % 8 == 0);
	
	// Pad with alternating bytes until data capacity is reached
	for (uint8_t padByte = 0xEC; bb.size() < dataCapacityBits; padByte ^= 0xEC ^ 0x11)
		bb.appendBits(padByte, 8);
	
	// Pack bits into bytes in big endian
	vector<uint8_t> dataCodewords(bb.size() / 8);
	for (size_t i = 0; i < bb.size(); i++)
		dataCodewords.at(i >> 3) |= (bb.at(i) ? 1 : 0) << (7 - (i & 7));
	
	// Create the QR Code object
	return QrCode(version, ecl, dataCodewords, mask);
}


QrCode::QrCode(int ver, Ecc ecl, const vector<uint8_t> &dataCodewords, int msk) :
		// Initialize fields and check arguments
		version(ver),
		errorCorrectionLevel(ecl) {
	if (ver < MIN_VERSION || ver > MAX_VERSION)
		std::abort();
	if (msk < -1 || msk > 7)
		std::abort();
	size = ver * 4 + 17;
	size_t sz = static_cast<size_t>(size);
	modules    = vector<vector<bool> >(sz, vector<bool>(sz));  // Initially all light
	isFunction = vector<vector<bool> >(sz, vector<bool>(sz));
	
	// Compute ECC, draw modules
	drawFunctionPatterns();
	const vector<uint8_t> allCodewords = addEccAndInterleave(dataCodewords);
	drawCodewords(allCodewords);
	
	// Do masking
	if (msk == -1) {  // Automatically choose best mask
		long minPenalty = LONG_MAX;
		for (int i = 0; i < 8; i++) {
			applyMask(i);
			drawFormatBits(i);
			long penalty = getPenaltyScore();
			if (penalty < minPenalty) {
				msk = i;
				minPenalty = penalty;
			}
			applyMask(i);  // Undoes the mask due to XOR
		}
	}
	assert(0 <= msk && msk <= 7);
	mask = msk;
	applyMask(msk);  // Apply the final choice of mask
	drawFormatBits(msk);  // Overwrite old format bits
	
	isFunction.clear();
	isFunction.shrink_to_fit();
}


int QrCode::getVersion() const {
	return version;
}


int QrCode::getSize() const {
	return size;
}


QrCode::Ecc QrCode::getErrorCorrectionLevel() const {
	return errorCorrectionLevel;
}


int QrCode::getMask() const {
	return mask;
}


bool QrCode::getModule(int x, int y) const {
	return 0 <= x && x < size && 0 <= y && y < size && module(x, y);
}


void QrCode::drawFunctionPatterns() {
	// Draw horizontal and vertical timing patterns
	for (int i = 0; i < size; i++) {
		setFunctionModule(6, i, i % 2 == 0);
		setFunctionModule(i, 6, i % 2 == 0);
	}
	
	// Draw 3 finder patterns (all corners except bottom right; overwrites some timing modules)
	drawFinderPattern(3, 3);
	drawFinderPattern(size - 4, 3);
	drawFinderPattern(3, size - 4);
	
	// Draw numerous alignment patterns
	const vector<int> alignPatPos = getAlignmentPatternPositions();
	size_t numAlign = alignPatPos.size();
	for (size_t i = 0; i < numAlign; i++) {
		for (size_t j = 0; j < numAlign; j++) {
			// Don't draw on the three finder corners
			if (!((i == 0 && j == 0) || (i == 0 && j == numAlign - 1) || (i == numAlign - 1 && j == 0)))
				drawAlignmentPattern(alignPatPos.at(i), alignPatPos.at(j));
		}
	}
	
	// Draw configuration data
	drawFormatBits(0);  // Dummy mask value; overwritten later in the constructor
	drawVersion();
}


void QrCode::drawFormatBits(int msk) {
	// Calculate error correction code and pack bits
	int data = getFormatBits(errorCorrectionLevel) << 3 | msk;  // errCorrLvl is uint2, msk is uint3
	int rem = data;
	for (int i = 0; i < 10; i++)
		rem = (rem << 1) ^ ((rem >> 9) * 0x537);
	int bits = (data << 10 | rem) ^ 0x5412;  // uint15
	assert(bits >> 15 == 0);
	
	// Draw first copy
	for (int i = 0; i <= 5; i++)
		setFunctionModule(8, i, getBit(bits, i));
	setFunctionModule(8, 7, getBit(bits, 6));
	setFunctionModule(8, 8, getBit(bits, 7));
	setFunctionModule(7, 8, getBit(bits, 8));
	for (int i = 9; i < 15; i++)
		setFunctionModule(14 - i, 8, getBit(bits, i));
	
	// Draw second copy
	for (int i = 0; i < 8; i++)
		setFunctionModule(size - 1 - i, 8, getBit(bits, i));
	for (int i = 8; i < 15; i++)
		setFunctionModule(8, size - 15 + i, getBit(bits, i));
	setFunctionModule(8, size - 8, true);  // Always dark
}


void QrCode::drawVersion() {
	if (version < 7)
		return;
	
	// Calculate error correction code and pack bits
	int rem = version;  // version is uint6, in the range [7, 40]
	for (int i = 0; i < 12; i++)
		rem = (rem << 1) ^ ((rem >> 11) * 0x1F25);
	long bits = static_cast<long>(version) << 12 | rem;  // uint18
	assert(bits >> 18 == 0);
	
	// Draw two copies
	for (int i = 0; i < 18; i++) {
		bool bit = getBit(bits, i);
		int a = size - 11 + i % 3;
		int b = i / 3;
		setFunctionModule(a, b, bit);
		setFunctionModule(b, a, bit);
	}
}


void QrCode::drawFinderPattern(int x, int y) {
	for (int dy = -4; dy <= 4; dy++) {
		for (int dx = -4; dx <= 4; dx++) {
			int dist = std::max(std::abs(dx), std::abs(dy));  // Chebyshev/infinity norm
			int xx = x + dx, yy = y + dy;
			if (0 <= xx && xx < size && 0 <= yy && yy < size)
				setFunctionModule(xx, yy, dist != 2 && dist != 4);
		}
	}
}


void QrCode::drawAlignmentPattern(int x, int y) {
	for (int dy = -2; dy <= 2; dy++) {
		for (int dx = -2; dx <= 2; dx++)
			setFunctionModule(x + dx, y + dy, std::max(std::abs(dx), std::abs(dy)) != 1);
	}
}


void QrCode::setFunctionModule(int x, int y, bool isDark) {
	size_t ux = static_cast<size_t>(x);
	size_t uy = static_cast<size_t>(y);
	modules   .at(uy).at(ux) = isDark;
	isFunction.at(uy).at(ux) = true;
}


bool QrCode::module(int x, int y) const {
	return modules.at(static_cast<size_t>(y)).at(static_cast<size_t>(x));
}


vector<uint8_t> QrCode::addEccAndInterleave(const vector<uint8_t> &data) const {
	if (data.size() != static_cast<unsigned int>(getNumDataCodewords(version, errorCorrectionLevel)))
		std::abort();
	
	// Calculate parameter numbers
	int numBlocks = NUM_ERROR_CORRECTION_BLOCKS[static_cast<int>(errorCorrectionLevel)][version];
	int blockEccLen = ECC_CODEWORDS_PER_BLOCK  [static_cast<int>(errorCorrectionLevel)][version];
	int rawCodewords = getNumRawDataModules(version) / 8;
	int numShortBlocks = numBlocks - rawCodewords % numBlocks;
	int shortBlockLen = rawCodewords / numBlocks;
	
	// Split data into blocks and append ECC to each block
	vector<vector<uint8_t> > blocks;
	const vector<uint8_t> rsDiv = reedSolomonComputeDivisor(blockEccLen);
	for (int i = 0, k = 0; i < numBlocks; i++) {
		vector<uint8_t> dat(data.cbegin() + k, data.cbegin() + (k + shortBlockLen - blockEccLen + (i < numShortBlocks ? 0 : 1)));
		k += static_cast<int>(dat.size());
		const vector<uint8_t> ecc = reedSolomonComputeRemainder(dat, rsDiv);
		if (i < numShortBlocks)
			dat.push_back(0);
		dat.insert(dat.end(), ecc.cbegin(), ecc.cend());
		blocks.push_back(std::move(dat));
	}
	
	// Interleave (not concatenate) the bytes from every block into a single sequence
	vector<uint8_t> result;
	for (size_t i = 0; i < blocks.at(0).size(); i++) {
		for (size_t j = 0; j < blocks.size(); j++) {
			// Skip the padding byte in short blocks
			if (i != static_cast<unsigned int>(shortBlockLen - blockEccLen) || j >= static_cast<unsigned int>(numShortBlocks))
				result.push_back(blocks.at(j).at(i));
		}
	}
	assert(result.size() == static_cast<unsigned int>(rawCodewords));
	return result;
}


void QrCode::drawCodewords(const vector<uint8_t> &data) {
	if (data.size() != static_cast<unsigned int>(getNumRawDataModules(version) / 8))
		std::abort();
	
	size_t i = 0;  // Bit index into the data
	// Do the funny zigzag scan
	for (int right = size - 1; right >= 1; right -= 2) {  // Index of right column in each column pair
		if (right == 6)
			right = 5;
		for (int vert = 0; vert < size; vert++) {  // Vertical counter
			for (int j = 0; j < 2; j++) {
				size_t x = static_cast<size_t>(right - j);  // Actual x coordinate
				bool upward = ((right + 1) & 2) == 0;
				size_t y = static_cast<size_t>(upward ? size - 1 - vert : vert);  // Actual y coordinate
				if (!isFunction.at(y).at(x) && i < data.size() * 8) {
					modules.at(y).at(x) = getBit(data.at(i >> 3), 7 - static_cast<int>(i & 7));
					i++;
				}
				// If this QR Code has any remainder bits (0 to 7), they were assigned as
				// 0/false/light by the constructor and are left unchanged by this method
			}
		}
	}
	assert(i == data.size() * 8);
}


void QrCode::applyMask(int msk) {
	if (msk < 0 || msk > 7)
		std::abort();
	size_t sz = static_cast<size_t>(size);
	for (size_t y = 0; y < sz; y++) {
		for (size_t x = 0; x < sz; x++) {
			bool invert;
			switch (msk) {
				case 0:  invert = (x + y) % 2 == 0;                    break;
				case 1:  invert = y % 2 == 0;                          break;
				case 2:  invert = x % 3 == 0;                          break;
				case 3:  invert = (x + y) % 3 == 0;                    break;
				case 4:  invert = (x / 3 + y / 2) % 2 == 0;            break;
				case 5:  invert = x * y % 2 + x * y % 3 == 0;          break;
				case 6:  invert = (x * y % 2 + x * y % 3) % 2 == 0;    break;
				case 7:  invert = ((x + y) % 2 + x * y % 3) % 2 == 0;  break;
				default:  std::abort();
			}
			modules.at(y).at(x) = modules.at(y).at(x) ^ (invert & !isFunction.at(y).at(x));
		}
	}
}


long QrCode::getPenaltyScore() const {
	long result = 0;
	
	// Adjacent modules in row having same color, and finder-like patterns
	for (int y = 0; y < size; y++) {
		bool runColor = false;
		int runX = 0;
		std::array<int,7> runHistory = {};
		for (int x = 0; x < size; x++) {
			if (module(x, y) == runColor) {
				runX++;
				if (runX == 5)
					result += PENALTY_N1;
				else if (runX > 5)
					result++;
			} else {
				finderPenaltyAddHistory(runX, runHistory);
				if (!runColor)
					result += finderPenaltyCountPatterns(runHistory) * PENALTY_N3;
				runColor = module(x, y);
				runX = 1;
			}
		}
		result += finderPenaltyTerminateAndCount(runColor, runX, runHistory) * PENALTY_N3;
	}
	// Adjacent modules in column having same color, and finder-like patterns
	for (int x = 0; x < size; x++) {
		bool runColor = false;
		int runY = 0;
		std::array<int,7> runHistory = {};
		for (int y = 0; y < size; y++) {
			if (module(x, y) == runColor) {
				runY++;
				if (runY == 5)
					result += PENALTY_N1;
				else if (runY > 5)
					result++;
			} else {
				finderPenaltyAddHistory(runY, runHistory);
				if (!runColor)
					result += finderPenaltyCountPatterns(runHistory) * PENALTY_N3;
				runColor = module(x, y);
				runY = 1;
			}
		}
		result += finderPenaltyTerminateAndCount(runColor, runY, runHistory) * PENALTY_N3;
	}
	
	// 2*2 blocks of modules having same color
	for (int y = 0; y < size - 1; y++) {
		for (int x = 0; x < size - 1; x++) {
			bool  color = module(x, y);
			if (  color == module(x + 1, y) &&
			      color == module(x, y + 1) &&
			      color == module(x + 1, y + 1))
				result += PENALTY_N2;
		}
	}
	
	// Balance of dark and light modules
	int dark = 0;
	for (const vector<bool> &row : modules) {
		for (bool color : row) {
			if (color)
				dark++;
		}
	}
	int total = size * size;  // Note that size is odd, so dark/total != 1/2
	// Compute the smallest integer k >= 0 such that (45-5k)% <= dark/total <= (55+5k)%
	int k = static_cast<int>((std::abs(dark * 20L - total * 10L) + total - 1) / total) - 1;
	assert(0 <= k && k <= 9);
	result += k * PENALTY_N4;
	assert(0 <= result && result <= 2568888L);  // Non-tight upper bound based on default values of PENALTY_N1, ..., N4
	return result;
}


vector<int> QrCode::getAlignmentPatternPositions() const {
	if (version == 1)
		return vector<int>();
	else {
		int numAlign = version / 7 + 2;
		int step = (version * 8 + numAlign * 3 + 5) / (numAlign * 4 - 4) * 2;
		vector<int> result;
		for (int i = 0, pos = size - 7; i < numAlign - 1; i++, pos -= step)
			result.insert(result.begin(), pos);
		result.insert(result.begin(), 6);
		return result;
	}
}


int QrCode::getNumRawDataModules(int ver) {
	if (ver < MIN_VERSION || ver > MAX_VERSION)
		std::abort();
	int result = (16 * ver + 128) * ver + 64;
	if (ver >= 2) {
		int numAlign = ver / 7 + 2;
		result -= (25 * numAlign - 10) * numAlign - 55;
		if (ver >= 7)
			result -= 36;
	}
	assert(208 <= result && result <= 29648);
	return result;
}


int QrCode::getNumDataCodewords(int ver, Ecc ecl) {
	return getNumRawDataModules(ver) / 8
		- ECC_CODEWORDS_PER_BLOCK    [static_cast<int>(ecl)][ver]
		* NUM_ERROR_CORRECTION_BLOCKS[static_cast<int>(ecl)][ver];
}


vector<uint8_t> QrCode::reedSolomonComputeDivisor(int degree) {
	if (degree < 1 || degree > 255)
		std::abort();
	// Polynomial coefficients are stored from highest to lowest power, excluding the leading term which is always 1.
	// For example the polynomial x^3 + 255x^2 + 8x + 93 is stored as the uint8 array {255, 8, 93}.
	vector<uint8_t> result(static_cast<size_t>(degree));
	result.at(result.size() - 1) = 1;  // Start off with the monomial x^0
	
	// Compute the product polynomial (x - r^0) * (x - r^1) * (x - r^2) * ... * (x - r^{degree-1}),
	// and drop the highest monomial term which is always 1x^degree.
	// Note that r = 0x02, which is a generator element of this field GF(2^8/0x11D).
	uint8_t root = 1;
	for (int i = 0; i < degree; i++) {
		// Multiply the current product by (x - r^i)
		for (size_t j = 0; j < result.size(); j++) {
			result.at(j) = reedSolomonMultiply(result.at(j), root);
			if (j + 1 < result.size())
				result.at(j) ^= result.at(j + 1);
		}
		root = reedSolomonMultiply(root, 0x02);
	}
	return result;
}


vector<uint8_t> QrCode::reedSolomonComputeRemainder(const vector<uint8_t> &data, const vector<uint8_t> &divisor) {
	vector<uint8_t> result(divisor.size());
	for (uint8_t b : data) {  // Polynomial division
		uint8_t factor = b ^ result.at(0);
		result.erase(result.begin());
		result.push_back(0);
		for (size_t i = 0; i < result.size(); i++)
			result.at(i) ^= reedSolomonMultiply(divisor.at(i), factor);
	}
	return result;
}


uint8_t QrCode::reedSolomonMultiply(uint8_t x, uint8_t y) {
	// Russian peasant multiplication
	int z = 0;
	for (int i = 7; i >= 0; i--) {
		z = (z << 1) ^ ((z >> 7) * 0x11D);
		z ^= ((y >> i) & 1) * x;
	}
	assert(z >> 8 == 0);
	return static_cast<uint8_t>(z);
}


int QrCode::finderPenaltyCountPatterns(const std::array<int,7> &runHistory) const {
	int n = runHistory.at(1);
	assert(n <= size * 3);
	bool core = n > 0 && runHistory.at(2) == n && runHistory.at(3) == n * 3 && runHistory.at(4) == n && runHistory.at(5) == n;
	return (core && runHistory.at(0) >= n * 4 && runHistory.at(6) >= n ? 1 : 0)
	     + (core && runHistory.at(6) >= n * 4 && runHistory.at(0) >= n ? 1 : 0);
}


int QrCode::finderPenaltyTerminateAndCount(bool currentRunColor, int currentRunLength, std::array<int,7> &runHistory) const {
	if (currentRunColor) {  // Terminate dark run
		finderPenaltyAddHistory(currentRunLength, runHistory);
		currentRunLength = 0;
	}
	currentRunLength += size;  // Add light border to final run
	finderPenaltyAddHistory(currentRunLength, runHistory);
	return finderPenaltyCountPatterns(runHistory);
}


void QrCode::finderPenaltyAddHistory(int currentRunLength, std::array<int,7> &runHistory) const {
	if (runHistory.at(0) == 0)
		currentRunLength += size;  // Add light border to initial run
	std::copy_backward(runHistory.cbegin(), runHistory.cend() - 1, runHistory.end());
	runHistory.at(0) = currentRunLength;
}


bool QrCode::getBit(long x, int i) {
	return ((x >> i) & 1) != 0;
}


/*---- Tables of constants ----*/

const int QrCode::PENALTY_N1 =  3;
const int QrCode::PENALTY_N2 =  3;
const int QrCode::PENALTY_N3 = 40;
const int QrCode::PENALTY_N4 = 10;


const int8_t QrCode::ECC_CODEWORDS_PER_BLOCK[4][41] = {
	// Version: (note that index 0 is for padding, and is set to an illegal value)
	//0,  1,  2,  3,  4,  5,  6,  7,  8,  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40    Error correction level
	{-1,  7, 10, 15, 20, 26, 18, 20, 24, 30, 18, 20, 24, 26, 30, 22, 24, 28, 30, 28, 28, 28, 28, 30, 30, 26, 28, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30},  // Low
	{-1, 10, 16, 26, 18, 24, 16, 18, 22, 22, 26, 30, 22, 22, 24, 24, 28, 28, 26, 26, 26, 26, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28, 28},  // Medium
	{-1, 13, 22, 18, 26, 18, 24, 18, 22, 20, 24, 28, 26, 24, 20, 30, 24, 28, 28, 26, 30, 28, 30, 30, 30, 30, 28, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30},  // Quartile
	{-1, 17, 28, 22, 16, 22, 28, 26, 26, 24, 28, 24, 28, 22, 24, 24, 30, 28, 28, 26, 28, 30, 24, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30, 30},  // High
};

const int8_t QrCode::NUM_ERROR_CORRECTION_BLOCKS[4][41] = {
	// Version: (note that index 0 is for padding, and is set to an illegal value)
	//0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40    Error correction level
	{-1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 4,  4,  4,  4,  4,  6,  6,  6,  6,  7,  8,  8,  9,  9, 10, 12, 12, 12, 13, 14, 15, 16, 17, 18, 19, 19, 20, 21, 22, 24, 25},  // Low
	{-1, 1, 1, 1, 2, 2, 4, 4, 4, 5, 5,  5,  8,  9,  9, 10, 10, 11, 13, 14, 16, 17, 17, 18, 20, 21, 23, 25, 26, 28, 29, 31, 33, 35, 37, 38, 40, 43, 45, 47, 49},  // Medium
	{-1, 1, 1, 2, 2, 4, 4, 6, 6, 8, 8,  8, 10, 12, 16, 12, 17, 16, 18, 21, 20, 23, 23, 25, 27, 29, 34, 34, 35, 38, 40, 43, 45, 48, 51, 53, 56, 59, 62, 65, 68},  // Quartile
	{-1, 1, 1, 2, 4, 4, 4, 5, 6, 8, 8, 11, 11, 16, 16, 18, 16, 19, 21, 25, 25, 25, 34, 30, 32, 35, 37, 40, 42, 45, 48, 51, 54, 57, 60, 63, 66, 70, 74, 77, 81},  // High
};


data_too_long::data_too_long(const std::string &msg) :
	std::length_error(msg) {}



/*---- Class BitBuffer ----*/

BitBuffer::BitBuffer()
	: std::vector<bool>() {}


void BitBuffer::appendBits(std::uint32_t val, int len) {
	if (len < 0 || len > 31 || val >> len != 0)
		std::abort();
	for (int i = len - 1; i >= 0; i--)  // Append bit by bit
		this->push_back(((val >> i) & 1) != 0);
}

}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------

enum PositionMode {
    kPosClipboard = 0,  // Above the taskbar, like the clipboard flyout.
    kPosTopLeft,
    kPosTop,
    kPosTopRight,
    kPosLeft,
    kPosCenter,
    kPosRight,
    kPosBottomLeft,
    kPosBottom,
    kPosBottomRight,
    kPosCursor,
};

enum MonitorMode {
    kMonitorActive = 0,
    kMonitorPointer,
    kMonitorPrimary,
};

enum ModuleShape {
    kShapeSquare = 0,
    kShapeRounded = 1,
    kShapeDots = 2,
};

enum FinderStyle {
    kFinderSquare = 0,
    kFinderRounded = 1,
    kFinderCircle = 2,
};

enum GradientMode {
    kGradientNone = 0,
    kGradientVertical = 1,
    kGradientHorizontal = 2,
    kGradientDiagonal = 3,
};

enum QrFormat {
    kFormatPng = 0,
    kFormatJpg = 1,
    kFormatBmp = 2,
    kFormatGif = 3,
    kFormatTiff = 4,
    kFormatSvg = 5,
};

enum ColorStyle {
    kStyleClassic = 0,
    kStyleInverted = 1,
    kStyleAccent = 2,
    kStyleCustom = 3,
    // Ready-made pairs that the card offers alongside the four styles above.
    kStyleMidnight = 4,
    kStyleForest = 5,
    kStyleSand = 6,
    kStyleGrape = 7,
};

enum ThemeMode {
    kThemeSystem = 0,
    kThemeLight = 1,
    kThemeDark = 2,
};

enum ContentKind {
    kContentEmpty = 0,
    kContentText,
    kContentLink,
    kContentWifi,
    kContentVCard,
    kContentEmail,
    kContentPhone,
    kContentLocation,
};

struct Settings {
    WORD hotkeyVk = 'Q';
    UINT hotkeyMods = MOD_WIN | MOD_SHIFT | MOD_NOREPEAT;
    std::wstring hotkeyText = L"Win+Shift+Q";

    int position = kPosClipboard;
    int monitor = kMonitorActive;
    int horizontalOffset = 0;
    int verticalOffset = 0;
    bool followClipboard = true;
    bool assumeHttps = true;
    bool filePathToUrl = true;
    bool closeOnFocusLoss = true;
    bool closeOnCopy = false;
    bool copyOnClick = true;
    bool showTrayIcon = true;
    bool trayClickMenu = false;
    int autoCloseSeconds = 0;

    int ecc = 1;  // Low, Medium, Quartile, High.
    bool adaptiveEcc = true;
    int mask = -1;
    int quietZone = 4;
    int codeSize = kDefaultCodeSize;
    int moduleShape = kShapeSquare;
    int finderStyle = kFinderSquare;
    bool hasFinderColor = false;
    uint32_t finderColor = 0x101010;
    int gradient = kGradientNone;
    uint32_t gradientEnd = 0x4CC2FF;
    int colorStyle = kStyleClassic;
    uint32_t customForeground = 0x101010;
    uint32_t customBackground = 0xFFFFFF;
    // A picture drawn over the middle of the code, and how much of the code's
    // width it may take up.
    std::wstring logoPath;
    int logoPercent = 18;

    int theme = kThemeSystem;
    bool hasAccent = false;
    uint32_t accent = 0;
    bool cardTint = false;
    int opacity = 100;
    bool showStatus = true;
    bool showHints = true;
    bool animation = true;

    bool askWhereToSave = true;
    int saveFormat = kFormatPng;
    int exportSize = 1024;
    bool transparentBackground = false;
    std::wstring caption;
    int jpegQuality = 92;
    std::wstring saveFolder;
    bool saveTextFile = false;
};

Settings g_settings;
Color g_accent = kFallbackAccent;

// The logo drawn over the middle of the code. It is decoded once from the file
// the settings name, and the card and the exported file both read it back from
// the same pixels so they cannot drift apart.
struct LogoImage {
    bool loaded = false;
    bool failed = false;
    // The file was readable but larger than a mark ever needs to be. It gets its
    // own flag so the status line does not call a good picture unreadable.
    bool tooLarge = false;
    std::wstring path;
    int width = 0;
    int height = 0;
    std::vector<uint8_t> pixels;  // BGRA, straight alpha, top-down.
};

LogoImage g_logo;

bool LogoActive() {
    return !g_settings.logoPath.empty();
}

void LoadLogoImage();

struct QrResult {
    bool ok = false;
    bool empty = true;
    std::wstring error;
    std::vector<uint8_t> modules;
    int size = 0;
    int version = 0;
    int ecc = 1;
    int mask = 0;
    int textLength = 0;
    std::wstring encodedText;
    std::string utf8;
};

HWND g_card = nullptr;
HWND g_edit = nullptr;

QrResult g_qr;
std::wstring g_content;
bool g_userEdited = false;
bool g_visible = false;
bool g_trayMenuOpen = false;
// The card's own style panel is open.
bool g_styleOpen = false;

std::wstring g_statusText;
DWORD g_statusUntil = 0;
std::wstring g_lastSavedPath;
std::wstring g_emptyTitle = L"Nothing to encode yet";
std::wstring g_emptyBody =
    L"Copy a link, a file or some text, or type in the field above.";

void SetStatusToast(const std::wstring& text, DWORD milliseconds = kToastDurationMs) {
    g_statusText = text;
    g_statusUntil = GetTickCount() + milliseconds;
    if (g_card) {
        SetTimer(g_card, kToastTimer, milliseconds + 20, nullptr);
        InvalidateRect(g_card, nullptr, FALSE);
    }
}

std::wstring GetStringSetting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result = value ? value : L"";
    if (value) {
        Wh_FreeStringSetting(value);
    }
    return Trim(result);
}

bool GetBoolSetting(PCWSTR name, bool fallback) {
    const std::wstring value = GetStringSetting(name);
    if (value.empty()) {
        return fallback;
    }
    return Wh_GetIntSetting(name) != 0;
}

int GetIntSetting(PCWSTR name, int fallback) {
    const std::wstring value = GetStringSetting(name);
    if (value.empty()) {
        return fallback;
    }
    return Wh_GetIntSetting(name);
}

// Turns the key named in the settings into a virtual-key code. Returns false
// for anything it cannot read, and gives back a label for the card's hints.
bool ParseHotkeyKey(const std::wstring& raw, WORD& vk, std::wstring& label) {
    std::wstring key;
    for (wchar_t c : raw) {
        if (!iswspace(c)) {
            key += static_cast<wchar_t>(towupper(c));
        }
    }
    if (key.empty()) {
        return false;
    }
    label = key;
    if (key == L"SPACE") {
        vk = VK_SPACE;
        return true;
    }
    if (key == L"TAB") {
        vk = VK_TAB;
        return true;
    }
    if (key == L"ENTER" || key == L"RETURN") {
        vk = VK_RETURN;
        label = L"Enter";
        return true;
    }
    if (key == L"ESC" || key == L"ESCAPE") {
        vk = VK_ESCAPE;
        label = L"Esc";
        return true;
    }
    if (key == L"BACKSPACE") {
        vk = VK_BACK;
        label = L"Backspace";
        return true;
    }
    if (key == L"INSERT" || key == L"INS") {
        vk = VK_INSERT;
        label = L"Insert";
        return true;
    }
    if (key == L"DELETE" || key == L"DEL") {
        vk = VK_DELETE;
        label = L"Delete";
        return true;
    }
    if (key == L"HOME") {
        vk = VK_HOME;
        return true;
    }
    if (key == L"END") {
        vk = VK_END;
        return true;
    }
    if (key == L"PAGEUP" || key == L"PGUP") {
        vk = VK_PRIOR;
        label = L"PgUp";
        return true;
    }
    if (key == L"PAGEDOWN" || key == L"PGDN") {
        vk = VK_NEXT;
        label = L"PgDn";
        return true;
    }
    if (key == L"LEFT" || key == L"LEFTARROW") {
        vk = VK_LEFT;
        label = L"Left";
        return true;
    }
    if (key == L"RIGHT" || key == L"RIGHTARROW") {
        vk = VK_RIGHT;
        label = L"Right";
        return true;
    }
    if (key == L"UP" || key == L"UPARROW") {
        vk = VK_UP;
        label = L"Up";
        return true;
    }
    if (key == L"DOWN" || key == L"DOWNARROW") {
        vk = VK_DOWN;
        label = L"Down";
        return true;
    }
    if (key.size() > 1 && key[0] == L'F') {
        const int number = _wtoi(key.c_str() + 1);
        if (number >= 1 && number <= 24) {
            vk = static_cast<WORD>(VK_F1 + number - 1);
            return true;
        }
        return false;
    }
    if (key.size() == 1) {
        const wchar_t c = key[0];
        if ((c >= L'A' && c <= L'Z') || (c >= L'0' && c <= L'9')) {
            vk = static_cast<WORD>(c);
            return true;
        }
    }
    return false;
}

int ParseEcc(const std::wstring& value) {
    if (value == L"low") {
        return 0;
    }
    if (value == L"quartile") {
        return 2;
    }
    if (value == L"high") {
        return 3;
    }
    return 1;
}

int ParseMask(const std::wstring& value) {
    if (value.rfind(L"mask", 0) == 0 && value.size() == 5) {
        const int number = value[4] - L'0';
        if (number >= 0 && number <= 7) {
            return number;
        }
    }
    return -1;
}

int ParsePosition(const std::wstring& value) {
    static const struct {
        PCWSTR name;
        int mode;
    } kPositions[] = {
        {L"clipboard", kPosClipboard}, {L"topLeft", kPosTopLeft},
        {L"top", kPosTop},             {L"topRight", kPosTopRight},
        {L"left", kPosLeft},           {L"center", kPosCenter},
        {L"right", kPosRight},         {L"bottomLeft", kPosBottomLeft},
        {L"bottom", kPosBottom},       {L"bottomRight", kPosBottomRight},
        {L"cursor", kPosCursor},
    };
    for (const auto& entry : kPositions) {
        if (EqualsNoCase(value.c_str(), entry.name)) {
            return entry.mode;
        }
    }
    return kPosClipboard;
}

int ParseMonitor(const std::wstring& value) {
    if (EqualsNoCase(value.c_str(), L"pointer")) {
        return kMonitorPointer;
    }
    if (EqualsNoCase(value.c_str(), L"primary")) {
        return kMonitorPrimary;
    }
    return kMonitorActive;
}

void RestoreDesign(Settings& settings);

// The caption is a single line printed under the code, so tabs, line breaks and
// other control characters are folded into spaces, runs of spaces are squeezed
// down, and the line is capped at a length that fits a normal code width. That
// keeps the file and the SVG showing the same text instead of one clipping what
// the other ellipsized.
std::wstring FoldCaption(const std::wstring& raw) {
    constexpr size_t kMaxCaptionChars = 64;
    std::wstring folded;
    folded.reserve(std::min(raw.size(), kMaxCaptionChars));
    bool lastWasSpace = true;  // Also drops a leading space.
    for (wchar_t c : raw) {
        if (folded.size() >= kMaxCaptionChars) {
            break;
        }
        if (c < 0x20 || c == 0x7F) {
            c = L' ';
        }
        if (c == L' ') {
            if (lastWasSpace) {
                continue;
            }
            lastWasSpace = true;
        } else {
            lastWasSpace = false;
        }
        folded += c;
    }
    while (!folded.empty() && folded.back() == L' ') {
        folded.pop_back();
    }
    return folded;
}

Settings LoadSettings(bool withDesign = true) {
    Settings s;

    WORD hotkeyVk = 'Q';
    std::wstring keyLabel = L"Q";
    const std::wstring keyText = GetStringSetting(L"Shortcut.HotkeyKey");
    if (!keyText.empty()) {
        WORD parsed = 0;
        std::wstring parsedLabel;
        if (ParseHotkeyKey(keyText, parsed, parsedLabel)) {
            hotkeyVk = parsed;
            keyLabel = parsedLabel;
        }
    }
    UINT mods = MOD_NOREPEAT;
    if (GetBoolSetting(L"Shortcut.HotkeyWin", true)) {
        mods |= MOD_WIN;
    }
    if (GetBoolSetting(L"Shortcut.HotkeyCtrl", false)) {
        mods |= MOD_CONTROL;
    }
    if (GetBoolSetting(L"Shortcut.HotkeyAlt", false)) {
        mods |= MOD_ALT;
    }
    if (GetBoolSetting(L"Shortcut.HotkeyShift", true)) {
        mods |= MOD_SHIFT;
    }
    if (!(mods & (MOD_WIN | MOD_CONTROL | MOD_ALT | MOD_SHIFT))) {
        // RegisterHotKey wants a real modifier, so keep the Windows key rather
        // than register a shortcut that could never fire.
        mods |= MOD_WIN;
    }
    s.hotkeyVk = hotkeyVk;
    s.hotkeyMods = mods;
    s.hotkeyText.clear();
    if (mods & MOD_CONTROL) {
        s.hotkeyText += L"Ctrl+";
    }
    if (mods & MOD_ALT) {
        s.hotkeyText += L"Alt+";
    }
    if (mods & MOD_SHIFT) {
        s.hotkeyText += L"Shift+";
    }
    if (mods & MOD_WIN) {
        s.hotkeyText += L"Win+";
    }
    s.hotkeyText += keyLabel;

    s.monitor = ParseMonitor(GetStringSetting(L"Placement.Monitor"));
    s.position = ParsePosition(GetStringSetting(L"Placement.Position"));
    s.horizontalOffset =
        std::clamp(GetIntSetting(L"Placement.HorizontalOffset", 0), -4000, 4000);
    s.verticalOffset =
        std::clamp(GetIntSetting(L"Placement.VerticalOffset", 0), -4000, 4000);
    s.followClipboard = GetBoolSetting(L"Behavior.FollowClipboard", true);
    s.assumeHttps = GetBoolSetting(L"Behavior.AssumeHttps", true);
    s.filePathToUrl = GetBoolSetting(L"Behavior.FilePathToUrl", true);
    s.closeOnFocusLoss = GetBoolSetting(L"Behavior.CloseOnFocusLoss", true);
    s.closeOnCopy = GetBoolSetting(L"Behavior.CloseOnCopy", false);
    s.copyOnClick = GetBoolSetting(L"Behavior.CopyOnClick", true);
    s.showTrayIcon = GetBoolSetting(L"Behavior.ShowTrayIcon", true);
    s.trayClickMenu =
        EqualsNoCase(GetStringSetting(L"Behavior.TrayClick").c_str(), L"menu");
    s.autoCloseSeconds = std::clamp(GetIntSetting(L"Behavior.AutoCloseSeconds", 0),
                                    0, 600);

    s.ecc = ParseEcc(GetStringSetting(L"Code.ErrorCorrection"));
    s.adaptiveEcc = GetBoolSetting(L"Code.AdaptiveEcc", true);
    s.mask = ParseMask(GetStringSetting(L"Code.Mask"));
    s.quietZone = std::clamp(GetIntSetting(L"Code.QuietZone", 4), 0, 8);
    s.codeSize = std::clamp(GetIntSetting(L"Code.Size", kDefaultCodeSize), 160,
                            360);
    const std::wstring shape = GetStringSetting(L"Code.ModuleShape");
    s.moduleShape = shape == L"rounded" ? kShapeRounded
                    : shape == L"dots"  ? kShapeDots
                                        : kShapeSquare;
    const std::wstring finder = GetStringSetting(L"Code.FinderStyle");
    s.finderStyle = finder == L"rounded" ? kFinderRounded
                    : finder == L"circle" ? kFinderCircle
                                          : kFinderSquare;
    const std::wstring gradient = GetStringSetting(L"Code.Gradient");
    s.gradient = gradient == L"vertical"     ? kGradientVertical
                 : gradient == L"horizontal" ? kGradientHorizontal
                 : gradient == L"diagonal"   ? kGradientDiagonal
                                             : kGradientNone;
    uint32_t color = 0;
    if (ParseHexColor(GetStringSetting(L"Code.FinderColor").c_str(), color)) {
        s.hasFinderColor = true;
        s.finderColor = color;
    }
    if (ParseHexColor(GetStringSetting(L"Code.GradientColor").c_str(), color)) {
        s.gradientEnd = color;
    }
    const std::wstring style = GetStringSetting(L"Code.ColorStyle");
    s.colorStyle = style == L"inverted" ? kStyleInverted
                   : style == L"accent" ? kStyleAccent
                   : style == L"custom" ? kStyleCustom
                   : style == L"midnight" ? kStyleMidnight
                   : style == L"forest"   ? kStyleForest
                   : style == L"sand"     ? kStyleSand
                   : style == L"grape"    ? kStyleGrape
                                          : kStyleClassic;
    if (ParseHexColor(GetStringSetting(L"Code.Foreground").c_str(), color)) {
        s.customForeground = color;
    }
    if (ParseHexColor(GetStringSetting(L"Code.Background").c_str(), color)) {
        s.customBackground = color;
    }
    s.logoPath = GetStringSetting(L"Code.Logo");
    s.logoPercent = std::clamp(GetIntSetting(L"Code.LogoSize", 18), 8, 30);

    const std::wstring theme = GetStringSetting(L"Appearance.Theme");
    s.theme = theme == L"light" ? kThemeLight
              : theme == L"dark" ? kThemeDark
                                 : kThemeSystem;
    const std::wstring accent = GetStringSetting(L"Appearance.Accent");
    if (!accent.empty() && _wcsicmp(accent.c_str(), L"auto") != 0) {
        if (ParseHexColor(accent.c_str(), color)) {
            s.hasAccent = true;
            s.accent = color;
        }
    }
    s.cardTint = GetBoolSetting(L"Appearance.CardTint", false);
    s.opacity = std::clamp(GetIntSetting(L"Appearance.Opacity", 100), 40, 100);
    s.showStatus = GetBoolSetting(L"Appearance.ShowStatus", true);
    s.showHints = GetBoolSetting(L"Appearance.ShowHints", true);
    s.animation = GetBoolSetting(L"Appearance.Animation", true);

    s.askWhereToSave = GetBoolSetting(L"Saving.AskWhereToSave", true);
    const std::wstring format = GetStringSetting(L"Saving.Format");
    s.saveFormat = format == L"jpg"    ? kFormatJpg
                   : format == L"bmp"  ? kFormatBmp
                   : format == L"gif"  ? kFormatGif
                   : format == L"tiff" ? kFormatTiff
                   : format == L"svg"  ? kFormatSvg
                                       : kFormatPng;
    s.exportSize =
        std::clamp(GetIntSetting(L"Saving.ExportSize", 1024), 128, 4096);
    s.transparentBackground =
        GetBoolSetting(L"Saving.TransparentBackground", false);
    s.caption = FoldCaption(GetStringSetting(L"Saving.Caption"));
    s.jpegQuality =
        std::clamp(GetIntSetting(L"Saving.JpegQuality", 92), 40, 100);
    s.saveFolder = GetStringSetting(L"Saving.Folder");
    s.saveTextFile = GetBoolSetting(L"Saving.SaveTextFile", false);
    if (withDesign) {
        RestoreDesign(s);
    }
    return s;
}

// ---------------------------------------------------------------------------
// Style panel storage
// ---------------------------------------------------------------------------

// The card's quick tweaks live on top of the settings. They are kept in the
// mod's own storage so they survive closing the card and restarting Windows,
// and a setting for one of the same options clears them, so Settings always has
// the last word.
constexpr int kDesignRevision = 1;

void ForgetDesign() {
    Wh_SetIntValue(L"design.revision", 0);
}

void StoreDesign() {
    Wh_SetIntValue(L"design.revision", kDesignRevision);
    Wh_SetIntValue(L"design.shape", g_settings.moduleShape);
    Wh_SetIntValue(L"design.finder", g_settings.finderStyle);
    Wh_SetIntValue(L"design.palette", g_settings.colorStyle);
    Wh_SetIntValue(L"design.gradient", g_settings.gradient);
    Wh_SetIntValue(L"design.ink", static_cast<int>(g_settings.customForeground));
    Wh_SetIntValue(L"design.paper", static_cast<int>(g_settings.customBackground));
    Wh_SetIntValue(L"design.finderInk", static_cast<int>(g_settings.finderColor));
    Wh_SetIntValue(L"design.finderOn", g_settings.hasFinderColor ? 1 : 0);
    Wh_SetIntValue(L"design.gradientEnd", static_cast<int>(g_settings.gradientEnd));
    Wh_SetIntValue(L"design.format", g_settings.saveFormat);
    Wh_SetIntValue(L"design.exportSize", g_settings.exportSize);
    Wh_SetIntValue(L"design.transparent",
                   g_settings.transparentBackground ? 1 : 0);
}

void RestoreDesign(Settings& s) {
    if (Wh_GetIntValue(L"design.revision", 0) != kDesignRevision) {
        return;
    }
    s.moduleShape = std::clamp(Wh_GetIntValue(L"design.shape", s.moduleShape), 0,
                               2);
    s.finderStyle =
        std::clamp(Wh_GetIntValue(L"design.finder", s.finderStyle), 0, 2);
    s.colorStyle =
        std::clamp(Wh_GetIntValue(L"design.palette", s.colorStyle), 0, 7);
    s.gradient = std::clamp(Wh_GetIntValue(L"design.gradient", s.gradient), 0,
                            3);
    s.customForeground = static_cast<uint32_t>(
        Wh_GetIntValue(L"design.ink", static_cast<int>(s.customForeground)));
    s.customBackground = static_cast<uint32_t>(
        Wh_GetIntValue(L"design.paper", static_cast<int>(s.customBackground)));
    s.finderColor = static_cast<uint32_t>(
        Wh_GetIntValue(L"design.finderInk", static_cast<int>(s.finderColor)));
    s.hasFinderColor =
        Wh_GetIntValue(L"design.finderOn", s.hasFinderColor ? 1 : 0) != 0;
    s.gradientEnd = static_cast<uint32_t>(
        Wh_GetIntValue(L"design.gradientEnd", static_cast<int>(s.gradientEnd)));
    s.saveFormat =
        std::clamp(Wh_GetIntValue(L"design.format", s.saveFormat), 0, 5);
    s.exportSize = std::clamp(
        Wh_GetIntValue(L"design.exportSize", s.exportSize), 128, 4096);
    s.transparentBackground =
        Wh_GetIntValue(L"design.transparent",
                       s.transparentBackground ? 1 : 0) != 0;
}

// The design options the card can also change, as the settings last delivered
// them. A settings edit only counts as a new word on these when the reloaded
// values differ from the snapshot, so an edit that never mentioned them leaves
// the card's look alone. Comparing against the stored design instead would
// always differ - the card's own choices live there - and every settings change
// would wipe the panel.
struct DesignBaseline {
    int shape;
    int finder;
    int palette;
    int gradient;
    uint32_t ink;
    uint32_t paper;
    uint32_t finderInk;
    int finderOn;
    uint32_t gradientEnd;
    int format;
    int exportSize;
    int transparent;
};

DesignBaseline g_designBaseline{};
bool g_designBaselineKnown = false;

DesignBaseline BaselineOf(const Settings& s) {
    DesignBaseline baseline;
    baseline.shape = s.moduleShape;
    baseline.finder = s.finderStyle;
    baseline.palette = s.colorStyle;
    baseline.gradient = s.gradient;
    baseline.ink = s.customForeground;
    baseline.paper = s.customBackground;
    baseline.finderInk = s.finderColor;
    baseline.finderOn = s.hasFinderColor ? 1 : 0;
    baseline.gradientEnd = s.gradientEnd;
    baseline.format = s.saveFormat;
    baseline.exportSize = s.exportSize;
    baseline.transparent = s.transparentBackground ? 1 : 0;
    return baseline;
}

void RememberDesignBaseline(const Settings& fresh) {
    g_designBaseline = BaselineOf(fresh);
    g_designBaselineKnown = true;
}

// A settings change is the newest word on the options the card can also set,
// but only for the options it actually moved: picking a new shortcut should not
// throw away the colors that were chosen in the card.
void ReconcileDesign(const Settings& fresh) {
    const DesignBaseline now = BaselineOf(fresh);
    const DesignBaseline before = g_designBaseline;
    const bool known = g_designBaselineKnown;
    g_designBaseline = now;
    g_designBaselineKnown = true;
    if (!known) {
        return;
    }
    const bool moved =
        now.shape != before.shape || now.finder != before.finder ||
        now.palette != before.palette || now.gradient != before.gradient ||
        now.ink != before.ink || now.paper != before.paper ||
        now.finderInk != before.finderInk || now.finderOn != before.finderOn ||
        now.gradientEnd != before.gradientEnd || now.format != before.format ||
        now.exportSize != before.exportSize ||
        now.transparent != before.transparent;
    if (moved && Wh_GetIntValue(L"design.revision", 0) == kDesignRevision) {
        ForgetDesign();
    }
}

struct CodeColors {
    Color foreground;
    Color background;
    Color finder;
    bool hasFinder = false;
    int gradient = kGradientNone;
    Color gradientEnd;
};

// The ready-made ink and paper pairs. Each one keeps a wide gap in lightness so
// the code still scans, and the hue is the only thing that changes.
bool PresetStyleColors(int style, Color& ink, Color& paper) {
    switch (style) {
        case kStyleMidnight:
            ink = ColorFromRgbValue(0x12233F);
            paper = ColorFromRgbValue(0xEEF3FA);
            return true;
        case kStyleForest:
            ink = ColorFromRgbValue(0x123A2A);
            paper = ColorFromRgbValue(0xF3F6EE);
            return true;
        case kStyleSand:
            ink = ColorFromRgbValue(0x3A2E1E);
            paper = ColorFromRgbValue(0xF6F0E4);
            return true;
        case kStyleGrape:
            ink = ColorFromRgbValue(0x2E1A4A);
            paper = ColorFromRgbValue(0xF3EEF9);
            return true;
        default:
            return false;
    }
}

CodeColors ResolveCodeColors() {
    CodeColors colors;
    Color ink{};
    Color paper{};
    if (PresetStyleColors(g_settings.colorStyle, ink, paper)) {
        colors.foreground = ink;
        colors.background = paper;
    } else {
        switch (g_settings.colorStyle) {
            case kStyleInverted:
                colors.foreground = Rgb(255, 255, 255);
                colors.background = Rgb(16, 16, 16);
                break;
            case kStyleAccent:
                colors.foreground = g_accent;
                colors.background = kWhite;
                break;
            case kStyleCustom:
                colors.foreground =
                    ColorFromRgbValue(g_settings.customForeground);
                colors.background =
                    ColorFromRgbValue(g_settings.customBackground);
                break;
            default:
                colors.foreground = Rgb(16, 16, 16);
                colors.background = kWhite;
                break;
        }
    }
    colors.hasFinder = g_settings.hasFinderColor;
    colors.finder = colors.hasFinder ? ColorFromRgbValue(g_settings.finderColor)
                                     : colors.foreground;
    colors.gradient = g_settings.gradient;
    colors.gradientEnd = ColorFromRgbValue(g_settings.gradientEnd);
    return colors;
}

// The ink of one module. With a gradient on, the color fades across the code,
// and the preview and the exported file both ask this so they always agree.
Color ModuleInk(const CodeColors& colors, int x, int y, int size) {
    if (colors.gradient == kGradientNone || size <= 1) {
        return colors.foreground;
    }
    float t = 0.0f;
    if (colors.gradient == kGradientVertical) {
        t = static_cast<float>(y) / static_cast<float>(size - 1);
    } else if (colors.gradient == kGradientHorizontal) {
        t = static_cast<float>(x) / static_cast<float>(size - 1);
    } else {
        t = static_cast<float>(x + y) / static_cast<float>((size - 1) * 2);
    }
    return Mix(colors.foreground, colors.gradientEnd, Clamp01(t));
}

bool CodeColorsAreLowContrast(const CodeColors& colors) {
    if (ContrastRatio(colors.foreground, colors.background) < 3.0f ||
        ContrastRatio(colors.finder, colors.background) < 3.0f) {
        return true;
    }
    // A gradient can end in a color so light that half the code fades away, and
    // that half is only worth judging when the gradient is actually on.
    return colors.gradient != kGradientNone &&
           ContrastRatio(colors.gradientEnd, colors.background) < 3.0f;
}

// ---------------------------------------------------------------------------
// Text conversion and content detection
// ---------------------------------------------------------------------------

std::string Utf8FromWide(const std::wstring& text) {
    if (text.empty()) {
        return {};
    }
    const int length =
        WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                            nullptr, 0, nullptr, nullptr);
    if (length <= 0) {
        return {};
    }
    std::string result(static_cast<size_t>(length), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                        result.data(), length, nullptr, nullptr);
    return result;
}

std::wstring WideFromUtf8(const std::string& text) {
    if (text.empty()) {
        return {};
    }
    const int length = MultiByteToWideChar(CP_UTF8, 0, text.data(),
                                           static_cast<int>(text.size()), nullptr,
                                           0);
    if (length <= 0) {
        return {};
    }
    std::wstring result(static_cast<size_t>(length), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()),
                        result.data(), length);
    return result;
}

bool StartsWithNoCase(const std::wstring& text, PCWSTR prefix) {
    const size_t length = wcslen(prefix);
    return text.size() >= length && _wcsnicmp(text.c_str(), prefix, length) == 0;
}

std::wstring StripInvisible(const std::wstring& raw) {
    std::wstring text;
    text.reserve(raw.size());
    for (wchar_t c : raw) {
        if (c == 0xFEFF || c == 0x200B || c == 0x200C || c == 0x200D) {
            continue;
        }
        text.push_back(c);
    }
    return Trim(text);
}

bool IsKnownTld(const std::wstring& tld) {
    static const PCWSTR kTlds[] = {
        L"com", L"org", L"net", L"edu", L"gov", L"io",  L"dev", L"app",
        L"co",  L"me",  L"info", L"xyz", L"ai", L"uk",  L"de",  L"fr",
        L"in",  L"us",  L"ca",  L"au",  L"jp", L"cn",   L"br",  L"nl",
        L"se",  L"no",  L"es",  L"it",  L"ru", L"ch",   L"at",  L"be",
        L"dk",  L"fi",  L"pl",  L"pt",  L"tr", L"kr",   L"tw",  L"hk",
        L"sg",  L"nz",  L"za",  L"ie",  L"il", L"mx",   L"ar",  L"cl",
        L"eu",  L"link", L"blog", L"shop", L"site", L"online",
    };
    for (PCWSTR known : kTlds) {
        if (tld == known) {
            return true;
        }
    }
    return false;
}

bool LooksLikeBareDomain(const std::wstring& text) {
    if (text.empty() || text.size() > 300 ||
        text.find(L"://") != std::wstring::npos) {
        return false;
    }
    for (wchar_t c : text) {
        if (iswspace(c)) {
            return false;
        }
    }
    const size_t pathStart = text.find_first_of(L"/?#");
    const std::wstring host = text.substr(0, pathStart);
    if (host.empty() || host.front() == L'.' || host.back() == L'.') {
        return false;
    }
    for (wchar_t c : host) {
        if (!(iswalnum(c) || c == L'.' || c == L'-' || c == L'_')) {
            return false;
        }
    }
    const size_t dot = host.rfind(L'.');
    if (dot == std::wstring::npos || dot == 0 || dot + 1 >= host.size()) {
        return false;
    }
    const std::wstring tld = Lower(host.substr(dot + 1));
    if (tld.size() < 2 || tld.size() > 24) {
        return false;
    }
    for (wchar_t c : tld) {
        if (!iswalpha(c)) {
            return false;
        }
    }
    return IsKnownTld(tld);
}

bool LooksLikeEmail(const std::wstring& text) {
    if (text.size() < 5 || text.size() > 254 ||
        text.find_first_of(L" \t\r\n") != std::wstring::npos) {
        return false;
    }
    const size_t at = text.find(L'@');
    if (at == std::wstring::npos || at == 0 || at + 1 >= text.size() ||
        text.find(L'@', at + 1) != std::wstring::npos) {
        return false;
    }
    const size_t dot = text.rfind(L'.');
    return dot != std::wstring::npos && dot > at + 1 && dot + 1 < text.size();
}

bool LooksLikePhone(const std::wstring& text) {
    if (text.size() < 5 || text.size() > 32) {
        return false;
    }
    int digits = 0;
    for (wchar_t c : text) {
        if (c >= L'0' && c <= L'9') {
            digits++;
        } else if (c != L'+' && c != L'-' && c != L'(' && c != L')' &&
                   c != L'.' && c != L' ' && c != L'/') {
            return false;
        }
    }
    return digits >= 5;
}

bool LooksLikeWindowsPath(const std::wstring& text) {
    if (text.size() < 3 || text.size() >= 260 ||
        text.find(L'\n') != std::wstring::npos ||
        text.find(L'\r') != std::wstring::npos) {
        return false;
    }
    const bool drive = iswalpha(text[0]) && text[1] == L':' &&
                       (text[2] == L'\\' || text[2] == L'/');
    const bool unc = text.size() > 2 && text[0] == L'\\' && text[1] == L'\\';
    if (!drive && !unc) {
        return false;
    }
    return GetFileAttributesW(text.c_str()) != INVALID_FILE_ATTRIBUTES;
}

// Encodes a path as a file URL, percent-encoding everything a phone needs.
std::wstring FilePathToFileUrl(const std::wstring& path) {
    wchar_t full[1024];
    const DWORD length = GetFullPathNameW(path.c_str(), ARRAYSIZE(full), full,
                                          nullptr);
    if (length == 0 || length >= ARRAYSIZE(full)) {
        return {};
    }
    std::wstring normalized = full;
    for (wchar_t& c : normalized) {
        if (c == L'\\') {
            c = L'/';
        }
    }
    const bool unc = normalized.size() > 2 && normalized[0] == L'/' &&
                     normalized[1] == L'/';
    std::string prefix = unc ? "file:" : "file:///";
    const std::string bytes = Utf8FromWide(normalized);
    std::string url = prefix;
    static const char kHex[] = "0123456789ABCDEF";
    for (unsigned char byte : bytes) {
        const bool safe = (byte >= 'A' && byte <= 'Z') ||
                          (byte >= 'a' && byte <= 'z') ||
                          (byte >= '0' && byte <= '9') || byte == '-' ||
                          byte == '.' || byte == '_' || byte == '~' ||
                          byte == '/' || byte == ':';
        if (safe) {
            url.push_back(static_cast<char>(byte));
        } else {
            url.push_back('%');
            url.push_back(kHex[byte >> 4]);
            url.push_back(kHex[byte & 0x0F]);
        }
    }
    return WideFromUtf8(url);
}

std::wstring NormalizeContent(const std::wstring& raw) {
    std::wstring text = StripInvisible(raw);
    if (text.empty()) {
        return text;
    }
    if (g_settings.filePathToUrl && LooksLikeWindowsPath(text)) {
        const std::wstring url = FilePathToFileUrl(text);
        if (!url.empty()) {
            return url;
        }
    }
    if (g_settings.assumeHttps && LooksLikeBareDomain(text)) {
        return L"https://" + text;
    }
    return text;
}

ContentKind DetectContentKind(const std::wstring& raw) {
    const std::wstring text = StripInvisible(raw);
    if (text.empty()) {
        return kContentEmpty;
    }
    if (StartsWithNoCase(text, L"WIFI:")) {
        return kContentWifi;
    }
    if (StartsWithNoCase(text, L"BEGIN:VCARD")) {
        return kContentVCard;
    }
    if (StartsWithNoCase(text, L"geo:")) {
        return kContentLocation;
    }
    if (StartsWithNoCase(text, L"http://") ||
        StartsWithNoCase(text, L"https://") ||
        StartsWithNoCase(text, L"ftp://") ||
        StartsWithNoCase(text, L"ftps://") ||
        StartsWithNoCase(text, L"file://") ||
        StartsWithNoCase(text, L"mailto:") ||
        StartsWithNoCase(text, L"tel:") ||
        StartsWithNoCase(text, L"smb://")) {
        return kContentLink;
    }
    if (LooksLikeEmail(text)) {
        return kContentEmail;
    }
    if (LooksLikePhone(text)) {
        return kContentPhone;
    }
    if (LooksLikeBareDomain(text)) {
        return kContentLink;
    }
    return kContentText;
}

PCWSTR ContentKindLabel(ContentKind kind) {
    switch (kind) {
        case kContentLink:
            return L"LINK";
        case kContentWifi:
            return L"WI-FI";
        case kContentVCard:
            return L"VCARD";
        case kContentEmail:
            return L"EMAIL";
        case kContentPhone:
            return L"PHONE";
        case kContentLocation:
            return L"LOCATION";
        case kContentEmpty:
            return L"EMPTY";
        default:
            return L"TEXT";
    }
}

// ---------------------------------------------------------------------------
// QR generation
// ---------------------------------------------------------------------------

constexpr int kByteCapacity[4] = {2953, 2331, 1663, 1273};
constexpr int kAlphanumericCapacity[4] = {4296, 3391, 2420, 1852};
constexpr int kNumericCapacity[4] = {7089, 5596, 3993, 3057};

bool IsAllDigits(const std::wstring& text) {
    if (text.empty()) {
        return false;
    }
    for (wchar_t c : text) {
        if (c < L'0' || c > L'9') {
            return false;
        }
    }
    return true;
}

bool IsAllAlphanumeric(const std::wstring& text) {
    if (text.empty()) {
        return false;
    }
    for (wchar_t c : text) {
        const bool ok = (c >= L'0' && c <= L'9') || (c >= L'A' && c <= L'Z') ||
                        c == L' ' || c == L'$' || c == L'%' || c == L'*' ||
                        c == L'+' || c == L'-' || c == L'.' || c == L'/' ||
                        c == L':';
        if (!ok) {
            return false;
        }
    }
    return true;
}

qrcodegen::QrCode::Ecc EccFromIndex(int index) {
    switch (index) {
        case 0:
            return qrcodegen::QrCode::Ecc::LOW;
        case 2:
            return qrcodegen::QrCode::Ecc::QUARTILE;
        case 3:
            return qrcodegen::QrCode::Ecc::HIGH;
        default:
            return qrcodegen::QrCode::Ecc::MEDIUM;
    }
}

enum QrTextMode {
    kQrModeNumeric = 0,
    kQrModeAlphanumeric,
    kQrModeByte,
};

QrTextMode QrTextModeFor(const std::wstring& normalized) {
    if (IsAllDigits(normalized)) {
        return kQrModeNumeric;
    }
    if (IsAllAlphanumeric(normalized)) {
        return kQrModeAlphanumeric;
    }
    return kQrModeByte;
}

int QrCapacity(QrTextMode mode, int level) {
    switch (mode) {
        case kQrModeNumeric:
            return kNumericCapacity[level];
        case kQrModeAlphanumeric:
            return kAlphanumericCapacity[level];
        default:
            return kByteCapacity[level];
    }
}

int QrUnitCount(QrTextMode mode, const std::wstring& normalized,
                const std::string& utf8) {
    return mode == kQrModeByte ? static_cast<int>(utf8.size())
                               : static_cast<int>(normalized.size());
}

// True when no QR code could carry this text, even at the lowest error
// correction level. Such a copy is dropped instead of filling the field.
bool ExceedsQrCapacity(const std::wstring& raw) {
    const std::wstring normalized = NormalizeContent(raw);
    if (normalized.empty()) {
        return false;
    }
    const QrTextMode mode = QrTextModeFor(normalized);
    const int units = QrUnitCount(mode, normalized, Utf8FromWide(normalized));
    return units > QrCapacity(mode, 0);
}

void BuildQr(const std::wstring& raw, QrResult& out) {
    out = QrResult();
    // The logo decides the error correction level, so read it before deciding
    // whether the text fits at all.
    LoadLogoImage();
    const std::wstring normalized = NormalizeContent(raw);
    if (normalized.empty()) {
        out.empty = true;
        return;
    }
    // There is something to encode, so the status line can stop saying it is
    // waiting for content.
    out.empty = false;
    out.encodedText = normalized;
    out.utf8 = Utf8FromWide(normalized);
    out.textLength = static_cast<int>(normalized.size());

    const QrTextMode mode = QrTextModeFor(normalized);
    const int units = QrUnitCount(mode, normalized, out.utf8);
    int ecc = g_settings.ecc;
    if (LogoActive() && g_logo.loaded) {
        // A logo covers modules, so the code wants the most correction it can
        // get. Text that still does not fit walks down the adaptive ladder.
        if (units <= QrCapacity(mode, 3) || g_settings.adaptiveEcc) {
            ecc = 3;
        }
    }
    int limit = QrCapacity(mode, ecc);
    if (units > limit && g_settings.adaptiveEcc) {
        for (int level = ecc - 1; level >= 0; level--) {
            if (units <= QrCapacity(mode, level)) {
                ecc = level;
                limit = QrCapacity(mode, level);
                break;
            }
        }
    }
    if (units > limit) {
        out.error = L"This needs ";
        out.error += std::to_wstring(units);
        out.error += mode == kQrModeByte ? L" bytes, the limit is "
                                         : L" characters, the limit is ";
        out.error += std::to_wstring(limit);
        out.error += L".";
        return;
    }

    // The capacity check above covers every input the encoder would otherwise
    // reject, so this cannot fail. The encoder itself is built without
    // exceptions, hence no try/catch here.
    const std::vector<qrcodegen::QrSegment> segments =
        qrcodegen::QrSegment::makeSegments(out.utf8.c_str());
    const qrcodegen::QrCode code = qrcodegen::QrCode::encodeSegments(
        segments, EccFromIndex(ecc), 1, 40, g_settings.mask, true);
    const int size = code.getSize();
    out.size = size;
    out.version = code.getVersion();
    out.ecc = static_cast<int>(code.getErrorCorrectionLevel());
    out.mask = code.getMask();
    out.modules.assign(static_cast<size_t>(size) * size, 0);
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            out.modules[static_cast<size_t>(y) * size + x] =
                code.getModule(x, y) ? 1 : 0;
        }
    }
    out.ok = true;
}

// ---------------------------------------------------------------------------
// Clipboard
// ---------------------------------------------------------------------------

struct ClipboardContent {
    std::wstring text;
    bool opened = false;
    bool hasText = false;
    bool hasBitmap = false;
    bool hasFiles = false;
};

bool OpenClipboardWithRetry(HWND owner) {
    for (int attempt = 0; attempt < 6; attempt++) {
        if (OpenClipboard(owner)) {
            return true;
        }
        Sleep(20);
    }
    return false;
}

ClipboardContent ReadClipboardContent(HWND owner) {
    ClipboardContent content;
    if (!OpenClipboardWithRetry(owner)) {
        return content;
    }
    content.opened = true;
    if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
        if (HANDLE handle = GetClipboardData(CF_UNICODETEXT)) {
            if (const wchar_t* text =
                    static_cast<const wchar_t*>(GlobalLock(handle))) {
                content.text = text;
                content.hasText = true;
            }
            GlobalUnlock(handle);
        }
    }
    if (!content.hasText && IsClipboardFormatAvailable(CF_TEXT)) {
        if (HANDLE handle = GetClipboardData(CF_TEXT)) {
            if (const char* text = static_cast<const char*>(GlobalLock(handle))) {
                const int length = MultiByteToWideChar(CP_ACP, 0, text, -1,
                                                       nullptr, 0);
                if (length > 1) {
                    std::wstring wide(static_cast<size_t>(length - 1), L'\0');
                    MultiByteToWideChar(CP_ACP, 0, text, -1, wide.data(), length);
                    content.text = wide;
                    content.hasText = true;
                }
            }
            GlobalUnlock(handle);
        }
    }
    if (!content.hasText && IsClipboardFormatAvailable(CF_HDROP)) {
        if (HANDLE handle = GetClipboardData(CF_HDROP)) {
            HDROP drop = static_cast<HDROP>(handle);
            wchar_t path[MAX_PATH * 4];
            if (DragQueryFileW(drop, 0, path, ARRAYSIZE(path))) {
                content.text = path;
                content.hasText = true;
                content.hasFiles = true;
            }
        }
    }
    content.hasBitmap = IsClipboardFormatAvailable(CF_DIB) ||
                        IsClipboardFormatAvailable(CF_BITMAP);
    CloseClipboard();
    return content;
}

// ---------------------------------------------------------------------------
// QR rasterizing for the clipboard and image files
// ---------------------------------------------------------------------------

struct RasterImage {
    int width = 0;
    int height = 0;
    std::vector<uint8_t> pixels;  // BGRA, top-down.
};

// Composites one pixel source-over, which keeps a transparent background at
// clean straight alpha instead of leaving dark fringes around the shapes.
void BlendPixel(RasterImage& image, int x, int y, const Color& ink,
                float coverage) {
    if (x < 0 || y < 0 || x >= image.width || y >= image.height ||
        coverage <= 0.0f) {
        return;
    }
    uint8_t* pixel =
        &image.pixels[(static_cast<size_t>(y) * image.width + x) * 4];
    const float source = Clamp01(coverage);
    const float destination = pixel[3] / 255.0f;
    const float alpha = source + destination * (1.0f - source);
    if (alpha <= 0.0f) {
        return;
    }
    const float weight = destination * (1.0f - source);
    const float red = (ink.r * source + (pixel[2] / 255.0f) * weight) / alpha;
    const float green = (ink.g * source + (pixel[1] / 255.0f) * weight) / alpha;
    const float blue = (ink.b * source + (pixel[0] / 255.0f) * weight) / alpha;
    pixel[0] = static_cast<uint8_t>(Clamp01(blue) * 255.0f + 0.5f);
    pixel[1] = static_cast<uint8_t>(Clamp01(green) * 255.0f + 0.5f);
    pixel[2] = static_cast<uint8_t>(Clamp01(red) * 255.0f + 0.5f);
    pixel[3] = static_cast<uint8_t>(Clamp01(alpha) * 255.0f + 0.5f);
}

struct FinderBlock {
    int x;
    int y;
};

struct FinderLayout {
    FinderBlock blocks[3];
};

FinderLayout FindersFor(int size) {
    FinderLayout layout{};
    layout.blocks[0] = FinderBlock{0, 0};
    layout.blocks[1] = FinderBlock{size - 7, 0};
    layout.blocks[2] = FinderBlock{0, size - 7};
    return layout;
}

// The three finder patterns in the corners are drawn as shapes rather than as
// modules, so their style can differ from the rest of the code.
bool InFinderBlock(int x, int y, int size) {
    if (size < 21) {
        return false;
    }
    const bool left = x < 7;
    const bool right = x >= size - 7;
    const bool top = y < 7;
    const bool bottom = y >= size - 7;
    return (left && top) || (right && top) || (left && bottom);
}

// Signed distance to a rounded box, negative inside. Shared by the rounded
// modules and the rounded finder pattern.
float RoundBoxDistance(float x, float y, float left, float top, float right,
                       float bottom, float radius) {
    const float centerX = (left + right) * 0.5f;
    const float centerY = (top + bottom) * 0.5f;
    const float halfWidth = (right - left) * 0.5f;
    const float halfHeight = (bottom - top) * 0.5f;
    const float dx = std::max(std::fabs(x - centerX) - halfWidth + radius, 0.0f);
    const float dy = std::max(std::fabs(y - centerY) - halfHeight + radius, 0.0f);
    return std::sqrt(dx * dx + dy * dy) - radius;
}

// A finder pattern inside its own 0..7 module box: an outer ring and a center.
bool FinderInkAt(float x, float y, int style) {
    switch (style) {
        case kFinderRounded:
            // The ring is the stroked outline of a 1..6 box: half a module grows it
            // to 0..7 on the outside and 1..6 on the inside, which is what the radii
            // below describe.
            return (RoundBoxDistance(x, y, 0.0f, 0.0f, 7.0f, 7.0f, 2.1f) <=
                        0.0f &&
                    RoundBoxDistance(x, y, 1.0f, 1.0f, 6.0f, 6.0f, 1.1f) >= 0.0f) ||
                   RoundBoxDistance(x, y, 2.0f, 2.0f, 5.0f, 5.0f, 0.9f) <= 0.0f;
        case kFinderCircle: {
            const float dx = x - 3.5f;
            const float dy = y - 3.5f;
            const float distance = std::sqrt(dx * dx + dy * dy);
            return (distance >= 2.5f && distance <= 3.5f) || distance <= 1.5f;
        }
        default:
            return x < 1.0f || x >= 6.0f || y < 1.0f || y >= 6.0f ||
                   (x >= 2.0f && x < 5.0f && y >= 2.0f && y < 5.0f);
    }
}

// How much of one pixel a shape covers, sampled on a 3x3 grid so circles and
// rounded corners stay smooth instead of stair-stepping.
template <typename Inside>
float ShapeCoverage(int px, int py, int scale, Inside inside) {
    int hits = 0;
    for (int sy = 0; sy < 3; sy++) {
        for (int sx = 0; sx < 3; sx++) {
            const float x = (px + (sx + 0.5f) / 3.0f) / scale;
            const float y = (py + (sy + 0.5f) / 3.0f) / scale;
            if (inside(x, y)) {
                hits++;
            }
        }
    }
    return static_cast<float>(hits) / 9.0f;
}

// Reads the logo with bilinear filtering, so a small picture scaled up does not
// turn into blocks. The color comes back as straight alpha.
Color SampleLogo(float x, float y) {
    const float maxX = static_cast<float>(g_logo.width - 1);
    const float maxY = static_cast<float>(g_logo.height - 1);
    x = std::clamp(x, 0.0f, maxX);
    y = std::clamp(y, 0.0f, maxY);
    const int x0 = static_cast<int>(x);
    const int y0 = static_cast<int>(y);
    const int x1 = std::min(x0 + 1, g_logo.width - 1);
    const int y1 = std::min(y0 + 1, g_logo.height - 1);
    const float fx = x - static_cast<float>(x0);
    const float fy = y - static_cast<float>(y0);
    auto pixel = [](int px, int py) {
        const uint8_t* p =
            &g_logo.pixels[(static_cast<size_t>(py) * g_logo.width + px) * 4];
        return Color{p[2] / 255.0f, p[1] / 255.0f, p[0] / 255.0f,
                     p[3] / 255.0f};
    };
    const Color top = Mix(pixel(x0, y0), pixel(x1, y0), fx);
    const Color bottom = Mix(pixel(x0, y1), pixel(x1, y1), fx);
    return Mix(top, bottom, fy);
}

// Puts the logo over the middle of the code. The modules underneath are painted
// back to the background - or cleared, when the file is transparent - so
// nothing shows through around the picture.
void DrawLogoIntoRaster(RasterImage& image, const CodeColors& colors,
                        int modulesWide, int scale, int quietZone,
                        bool transparent) {
    if (!LogoActive() || !g_logo.loaded || g_logo.width <= 0 ||
        g_logo.height <= 0) {
        return;
    }
    const int codePx = modulesWide * scale;
    const float logoPx =
        static_cast<float>(codePx) *
        static_cast<float>(std::clamp(g_settings.logoPercent, 8, 30)) / 100.0f;
    if (logoPx < 2.0f) {
        return;
    }
    const float padPx = std::max(1.0f, static_cast<float>(scale) * 0.75f);
    const float boxPx = logoPx + padPx * 2.0f;
    const float center = static_cast<float>(quietZone * scale) +
                         static_cast<float>(codePx) / 2.0f;
    const int boxStart = static_cast<int>(std::lround(center - boxPx / 2.0f));
    const int boxSize = std::max(1, static_cast<int>(std::lround(boxPx)));
    const uint8_t paper[4] = {
        static_cast<uint8_t>(Clamp01(colors.background.b) * 255.0f + 0.5f),
        static_cast<uint8_t>(Clamp01(colors.background.g) * 255.0f + 0.5f),
        static_cast<uint8_t>(Clamp01(colors.background.r) * 255.0f + 0.5f),
        255};
    for (int y = 0; y < boxSize; y++) {
        for (int x = 0; x < boxSize; x++) {
            const int px = boxStart + x;
            const int py = boxStart + y;
            if (px < 0 || py < 0 || px >= image.width || py >= image.height) {
                continue;
            }
            uint8_t* pixel =
                &image.pixels[(static_cast<size_t>(py) * image.width + px) * 4];
            if (transparent) {
                pixel[0] = 0;
                pixel[1] = 0;
                pixel[2] = 0;
                pixel[3] = 0;
            } else {
                memcpy(pixel, paper, 4);
            }
        }
    }

    // The picture keeps its own proportions, fitted inside the square the
    // setting describes, so a wide logo is not stretched into a square.
    const float aspect =
        static_cast<float>(g_logo.width) / static_cast<float>(g_logo.height);
    const float drawW = aspect >= 1.0f ? logoPx : logoPx * aspect;
    const float drawH = aspect >= 1.0f ? logoPx / aspect : logoPx;
    const int drawWpx = std::max(1, static_cast<int>(std::lround(drawW)));
    const int drawHpx = std::max(1, static_cast<int>(std::lround(drawH)));
    const int startX = static_cast<int>(std::lround(center - drawW / 2.0f));
    const int startY = static_cast<int>(std::lround(center - drawH / 2.0f));
    for (int y = 0; y < drawHpx; y++) {
        for (int x = 0; x < drawWpx; x++) {
            const float sx = (static_cast<float>(x) + 0.5f) *
                                 static_cast<float>(g_logo.width) /
                                 static_cast<float>(drawWpx) -
                             0.5f;
            const float sy = (static_cast<float>(y) + 0.5f) *
                                 static_cast<float>(g_logo.height) /
                                 static_cast<float>(drawHpx) -
                             0.5f;
            const Color ink = SampleLogo(sx, sy);
            if (ink.a <= 0.0f) {
                continue;
            }
            BlendPixel(image, startX + x, startY + y, ink, ink.a);
        }
    }
}

bool RasterizeQr(const QrResult& qr, const CodeColors& colors, int scale,
                 int quietZone, bool transparent, RasterImage& out) {
    if (!qr.ok || qr.size <= 0 || scale <= 0) {
        return false;
    }
    const int modules = qr.size + quietZone * 2;
    out.width = modules * scale;
    out.height = modules * scale;
    out.pixels.assign(static_cast<size_t>(out.width) * out.height * 4, 0);
    if (!transparent) {
        for (int y = 0; y < out.height; y++) {
            for (int x = 0; x < out.width; x++) {
                BlendPixel(out, x, y, colors.background, 1.0f);
            }
        }
    }

    const bool dots = g_settings.moduleShape == kShapeDots;
    const bool rounded = g_settings.moduleShape == kShapeRounded;
    for (int my = 0; my < qr.size; my++) {
        for (int mx = 0; mx < qr.size; mx++) {
            if (!qr.modules[static_cast<size_t>(my) * qr.size + mx] ||
                InFinderBlock(mx, my, qr.size)) {
                continue;
            }
            const Color ink = ModuleInk(colors, mx, my, qr.size);
            const int left = (mx + quietZone) * scale;
            const int top = (my + quietZone) * scale;
            if (!dots && !rounded) {
                for (int py = 0; py < scale; py++) {
                    for (int px = 0; px < scale; px++) {
                        BlendPixel(out, left + px, top + py, ink, 1.0f);
                    }
                }
                continue;
            }
            for (int py = 0; py < scale; py++) {
                for (int px = 0; px < scale; px++) {
                    const float coverage =
                        dots ? ShapeCoverage(px, py, scale, [](float x, float y) {
                            const float dx = x - 0.5f;
                            const float dy = y - 0.5f;
                            return dx * dx + dy * dy <= 0.42f * 0.42f;
                        })
                             : ShapeCoverage(px, py, scale, [](float x, float y) {
                                   return RoundBoxDistance(x, y, 0.0f, 0.0f, 1.0f,
                                                           1.0f, 0.30f) <= 0.0f;
                               });
                    BlendPixel(out, left + px, top + py, ink, coverage);
                }
            }
        }
    }

    const FinderLayout finders = FindersFor(qr.size);
    for (const FinderBlock& block : finders.blocks) {
        const Color ink =
            colors.hasFinder
                ? colors.finder
                : ModuleInk(colors, block.x + 3, block.y + 3, qr.size);
        const int left = (block.x + quietZone) * scale;
        const int top = (block.y + quietZone) * scale;
        for (int py = 0; py < scale * 7; py++) {
            for (int px = 0; px < scale * 7; px++) {
                const float coverage =
                    ShapeCoverage(px, py, scale, [](float x, float y) {
                        return FinderInkAt(x, y, g_settings.finderStyle);
                    });
                BlendPixel(out, left + px, top + py, ink, coverage);
            }
        }
    }

    DrawLogoIntoRaster(out, colors, qr.size, scale, quietZone, transparent);
    return true;
}

// The caption is printed under the code with GDI, which writes into a DIB
// section directly, so the file and the SVG end up with the same line in the
// same place. `unitPx` is the width of one module, which keeps the type in
// proportion whatever the export size is.
bool AppendCaption(RasterImage& image, const std::wstring& caption,
                   const Color& background, const Color& ink, float unitPx) {
    if (caption.empty() || image.width <= 0 || image.height <= 0) {
        return true;
    }
    if (unitPx < 1.0f) {
        unitPx = 1.0f;
    }
    const int fontSize = std::max(9, static_cast<int>(std::lround(unitPx)));
    const int pad = std::max(4, static_cast<int>(std::lround(unitPx * 0.8f)));
    const int strip = fontSize + pad * 2;

    // Only the caption strip is drawn with GDI. Making a second full copy of the
    // code to draw one line onto would cost another 64 MB at a 4096 pixel
    // export, so the strip gets a small buffer of its own instead.
    const int totalHeight = image.height + strip;
    const size_t rowBytes = static_cast<size_t>(image.width) * 4;
    const uint8_t paper[4] = {
        static_cast<uint8_t>(Clamp01(background.b) * 255.0f + 0.5f),
        static_cast<uint8_t>(Clamp01(background.g) * 255.0f + 0.5f),
        static_cast<uint8_t>(Clamp01(background.r) * 255.0f + 0.5f), 255};

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = image.width;
    info.bmiHeader.biHeight = -strip;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;

    HDC screen = GetDC(nullptr);
    HDC dc = screen ? CreateCompatibleDC(screen) : nullptr;
    void* bits = nullptr;
    HBITMAP bitmap =
        dc ? CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0)
           : nullptr;
    bool drawn = false;
    if (dc && bitmap && bits) {
        uint8_t* stripPixels = static_cast<uint8_t*>(bits);
        const size_t stripBytes = rowBytes * static_cast<size_t>(strip);
        for (size_t i = 0; i < stripBytes / 4; i++) {
            memcpy(stripPixels + i * 4, paper, 4);
        }
        HGDIOBJ oldBitmap = SelectObject(dc, bitmap);
        HFONT font = CreateFontW(
            -fontSize, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
            DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        HGDIOBJ oldFont = font ? SelectObject(dc, font) : nullptr;
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, RGB(static_cast<int>(Clamp01(ink.r) * 255.0f + 0.5f),
                             static_cast<int>(Clamp01(ink.g) * 255.0f + 0.5f),
                             static_cast<int>(Clamp01(ink.b) * 255.0f + 0.5f)));
        RECT textRect{pad, 0, image.width - pad, strip};
        DrawTextW(dc, caption.c_str(), -1, &textRect,
                  DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS |
                      DT_NOPREFIX);
        GdiFlush();
        if (oldFont) {
            SelectObject(dc, oldFont);
        }
        if (font) {
            DeleteObject(font);
        }
        SelectObject(dc, oldBitmap);
        // GDI does not touch the alpha channel, and the strip is opaque anyway.
        for (size_t i = 0; i < stripBytes / 4; i++) {
            stripPixels[i * 4 + 3] = 255;
        }
        image.pixels.resize(rowBytes * static_cast<size_t>(totalHeight), 0);
        memcpy(image.pixels.data() +
                   rowBytes * static_cast<size_t>(image.height),
               stripPixels, stripBytes);
        image.height = totalHeight;
        drawn = true;
    }
    if (bitmap) {
        DeleteObject(bitmap);
    }
    if (dc) {
        DeleteDC(dc);
    }
    if (screen) {
        ReleaseDC(nullptr, screen);
    }
    return drawn;
}

bool CopyQrImageToClipboard() {
    if (!g_qr.ok) {
        return false;
    }
    LoadLogoImage();
    RasterImage image;
    if (!RasterizeQr(g_qr, ResolveCodeColors(), 10, g_settings.quietZone, false,
                     image)) {
        return false;
    }
    const size_t pixelBytes = image.pixels.size();
    const size_t total = sizeof(BITMAPINFOHEADER) + pixelBytes;
    if (!OpenClipboardWithRetry(g_card)) {
        return false;
    }
    bool copied = false;
    if (EmptyClipboard()) {
        HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, total);
        if (memory) {
            auto* info = static_cast<BITMAPINFOHEADER*>(GlobalLock(memory));
            if (info) {
                ZeroMemory(info, sizeof(*info));
                info->biSize = sizeof(*info);
                info->biWidth = image.width;
                info->biHeight = -image.height;
                info->biPlanes = 1;
                info->biBitCount = 32;
                info->biCompression = BI_RGB;
                info->biSizeImage = static_cast<DWORD>(pixelBytes);
                memcpy(reinterpret_cast<uint8_t*>(info) + sizeof(*info),
                       image.pixels.data(), pixelBytes);
                GlobalUnlock(memory);
                if (SetClipboardData(CF_DIB, memory)) {
                    copied = true;
                } else {
                    GlobalFree(memory);
                }
            } else {
                GlobalFree(memory);
            }
        }
    }
    CloseClipboard();
    if (copied) {
        SetStatusToast(L"QR image copied");
    }
    return copied;
}

// ---------------------------------------------------------------------------
// Saving images
// ---------------------------------------------------------------------------

bool g_dialogOpen = false;
std::wstring g_lastSaveDir;

PCWSTR ExtensionForFormat(int format) {
    switch (format) {
        case kFormatJpg: return L".jpg";
        case kFormatBmp: return L".bmp";
        case kFormatGif: return L".gif";
        case kFormatTiff: return L".tif";
        case kFormatSvg: return L".svg";
        default: return L".png";
    }
}

PCWSTR FormatLabel(int format) {
    switch (format) {
        case kFormatJpg: return L"JPG";
        case kFormatBmp: return L"BMP";
        case kFormatGif: return L"GIF";
        case kFormatTiff: return L"TIFF";
        case kFormatSvg: return L"SVG";
        default: return L"PNG";
    }
}

bool FormatKeepsTransparency(int format) {
    return format == kFormatPng || format == kFormatTiff ||
           format == kFormatSvg;
}

const CLSID* EncoderForFormat(int format) {
    static const CLSID encoders[] = {
        {0x557CF406, 0x1A04, 0x11D3, {0x9A, 0x73, 0, 0, 0xF8, 0x1E, 0xF3, 0x2E}},
        {0x557CF401, 0x1A04, 0x11D3, {0x9A, 0x73, 0, 0, 0xF8, 0x1E, 0xF3, 0x2E}},
        {0x557CF400, 0x1A04, 0x11D3, {0x9A, 0x73, 0, 0, 0xF8, 0x1E, 0xF3, 0x2E}},
        {0x557CF402, 0x1A04, 0x11D3, {0x9A, 0x73, 0, 0, 0xF8, 0x1E, 0xF3, 0x2E}},
        {0x557CF405, 0x1A04, 0x11D3, {0x9A, 0x73, 0, 0, 0xF8, 0x1E, 0xF3, 0x2E}},
    };
    return &encoders[format == kFormatJpg ? 1 : format == kFormatBmp ? 2 :
                     format == kFormatGif ? 3 : format == kFormatTiff ? 4 : 0];
}

using GpStatus = int;
using GpImage = void;
using GpBitmap = void;
using GdiplusStartupFn = GpStatus(WINAPI*)(ULONG_PTR*, const void*, void*);
using GdiplusShutdownFn = void(WINAPI*)(ULONG_PTR);
using GdipCreateBitmapFromScan0Fn = GpStatus(WINAPI*)(INT, INT, INT, INT,
                                                     BYTE*, GpBitmap**);
using GdipSaveImageToFileFn = GpStatus(WINAPI*)(GpImage*, const WCHAR*,
                                               const CLSID*, const void*);
using GdipDisposeImageFn = GpStatus(WINAPI*)(GpImage*);
using GdipCreateBitmapFromFileFn = GpStatus(WINAPI*)(const WCHAR*, GpBitmap**);
using GdipGetImageWidthFn = GpStatus(WINAPI*)(GpImage*, UINT*);
using GdipGetImageHeightFn = GpStatus(WINAPI*)(GpImage*, UINT*);
using GdipBitmapLockBitsFn = GpStatus(WINAPI*)(GpBitmap*, const void*, UINT,
                                              int, void*);
using GdipBitmapUnlockBitsFn = GpStatus(WINAPI*)(GpBitmap*, void*);

struct GpRect {
    INT x;
    INT y;
    INT width;
    INT height;
};

// The shape GdipBitmapLockBits writes its locked view into.
struct GpBitmapData {
    UINT width;
    UINT height;
    INT stride;
    INT pixelFormat;
    void* scan0;
    UINT_PTR reserved;
};

struct GdiplusApi {
    ULONG_PTR token = 0;
    GdiplusShutdownFn shutdown = nullptr;
    GdipCreateBitmapFromScan0Fn createBitmap = nullptr;
    GdipSaveImageToFileFn saveImageToFile = nullptr;
    GdipDisposeImageFn disposeImage = nullptr;
    GdipCreateBitmapFromFileFn createBitmapFromFile = nullptr;
    GdipGetImageWidthFn getImageWidth = nullptr;
    GdipGetImageHeightFn getImageHeight = nullptr;
    GdipBitmapLockBitsFn lockBits = nullptr;
    GdipBitmapUnlockBitsFn unlockBits = nullptr;
};

GdiplusApi g_gdiplus;

template <typename T>
bool ResolveGdiplus(HMODULE module, const char* name, T& out) {
    out = reinterpret_cast<T>(GetProcAddress(module, name));
    return out != nullptr;
}

bool EnsureGdiplus() {
    if (g_gdiplus.token) {
        return true;
    }
    HMODULE module = LoadLibraryExW(L"gdiplus.dll", nullptr,
                                    LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"gdiplus.dll is unavailable");
        return false;
    }
    auto startup = reinterpret_cast<GdiplusStartupFn>(
        GetProcAddress(module, "GdiplusStartup"));
    if (!startup ||
        !ResolveGdiplus(module, "GdiplusShutdown", g_gdiplus.shutdown) ||
        !ResolveGdiplus(module, "GdipCreateBitmapFromScan0",
                        g_gdiplus.createBitmap) ||
        !ResolveGdiplus(module, "GdipSaveImageToFile",
                        g_gdiplus.saveImageToFile) ||
        !ResolveGdiplus(module, "GdipDisposeImage", g_gdiplus.disposeImage)) {
        return false;
    }
    struct StartupInput {
        uint32_t version;
        void* callback;
        BOOL suppressBackground;
        BOOL suppressExternal;
    } input = {1, nullptr, FALSE, FALSE};
    if (startup(&g_gdiplus.token, &input, nullptr) != 0) {
        g_gdiplus.token = 0;
        return false;
    }
    // Reading a picture is only needed by the logo, so a missing export turns
    // the logo off rather than breaking the save path.
    ResolveGdiplus(module, "GdipCreateBitmapFromFile",
                   g_gdiplus.createBitmapFromFile);
    ResolveGdiplus(module, "GdipGetImageWidth", g_gdiplus.getImageWidth);
    ResolveGdiplus(module, "GdipGetImageHeight", g_gdiplus.getImageHeight);
    ResolveGdiplus(module, "GdipBitmapLockBits", g_gdiplus.lockBits);
    ResolveGdiplus(module, "GdipBitmapUnlockBits", g_gdiplus.unlockBits);
    return true;
}

// Decodes the picture the settings point at into plain BGRA pixels. The result
// is cached against the path, and a file that cannot be read is remembered as a
// failure so a redraw never retries it.
void LoadLogoImage() {
    const std::wstring path = g_settings.logoPath;
    if (path == g_logo.path && (g_logo.loaded || g_logo.failed)) {
        return;
    }
    g_logo = LogoImage();
    g_logo.path = path;
    if (path.empty()) {
        return;
    }
    if (!EnsureGdiplus() || !g_gdiplus.createBitmapFromFile ||
        !g_gdiplus.getImageWidth || !g_gdiplus.getImageHeight ||
        !g_gdiplus.lockBits || !g_gdiplus.unlockBits) {
        g_logo.failed = true;
        return;
    }
    GpBitmap* bitmap = nullptr;
    if (g_gdiplus.createBitmapFromFile(path.c_str(), &bitmap) != 0 || !bitmap) {
        Wh_Log(L"Could not read the logo: %s", path.c_str());
        g_logo.failed = true;
        return;
    }
    UINT width = 0;
    UINT height = 0;
    g_gdiplus.getImageWidth(bitmap, &width);
    g_gdiplus.getImageHeight(bitmap, &height);
    // The logo is a mark, drawn at most a third of a code that tops out at 4096
    // pixels wide. Every pixel of the file is kept in this process for as long
    // as the setting names it, so a full size photograph - which is the easy
    // mistake to make here - is refused instead of quietly reserving hundreds
    // of megabytes.
    constexpr UINT kMaxLogoPixels = 2048;
    if (width == 0 || height == 0 || width > kMaxLogoPixels ||
        height > kMaxLogoPixels) {
        Wh_Log(L"Logo is not a usable size: %ux%u", width, height);
        g_gdiplus.disposeImage(bitmap);
        g_logo.failed = width == 0 || height == 0;
        g_logo.tooLarge = !g_logo.failed;
        return;
    }
    GpRect rect{0, 0, static_cast<INT>(width), static_cast<INT>(height)};
    GpBitmapData data{};
    constexpr int kPixelFormat32bppArgb = 0x0026200A;
    constexpr UINT kImageLockModeRead = 1;
    if (g_gdiplus.lockBits(bitmap, &rect, kImageLockModeRead,
                           kPixelFormat32bppArgb, &data) != 0 ||
        !data.scan0) {
        g_gdiplus.disposeImage(bitmap);
        g_logo.failed = true;
        return;
    }
    const size_t rowBytes = static_cast<size_t>(width) * 4;
    // A bottom-up buffer reports a negative stride and starts at its last row,
    // so the sign decides where each row actually begins. A stride narrower
    // than a row would read into the next one, so it is refused here instead.
    const long long stride = data.stride;
    const long long strideBytes = stride < 0 ? -stride : stride;
    if (strideBytes < static_cast<long long>(rowBytes)) {
        g_gdiplus.unlockBits(bitmap, &data);
        g_gdiplus.disposeImage(bitmap);
        g_logo.failed = true;
        return;
    }
    const uint8_t* scan0 = static_cast<const uint8_t*>(data.scan0);
    g_logo.pixels.resize(rowBytes * height);
    for (UINT y = 0; y < height; y++) {
        const long long rowOffset =
            stride < 0 ? strideBytes * (static_cast<long long>(height) - 1 - y)
                       : strideBytes * static_cast<long long>(y);
        memcpy(&g_logo.pixels[static_cast<size_t>(y) * rowBytes],
               scan0 + static_cast<size_t>(rowOffset), rowBytes);
    }
    g_gdiplus.unlockBits(bitmap, &data);
    g_gdiplus.disposeImage(bitmap);
    g_logo.width = static_cast<int>(width);
    g_logo.height = static_cast<int>(height);
    g_logo.loaded = true;
    Wh_Log(L"Logo loaded: %dx%d", g_logo.width, g_logo.height);
}

struct GdiplusEncoderParameter {
    GUID guid;
    ULONG values;
    ULONG type;
    ULONG* value;
};
struct GdiplusEncoderParameters {
    UINT count;
    GdiplusEncoderParameter parameter[1];
};

bool WriteImage(const std::wstring& path, const RasterImage& image,
                int format) {
    if (!EnsureGdiplus()) {
        return false;
    }
    GpBitmap* bitmap = nullptr;
    if (g_gdiplus.createBitmap(image.width, image.height, image.width * 4,
                               0x0026200A, const_cast<BYTE*>(image.pixels.data()),
                               &bitmap) != 0 || !bitmap) {
        return false;
    }
    static const GUID qualityGuid = {
        0x1D5BE4B5, 0xFA4A, 0x452D,
        {0x9C, 0xDD, 0x5D, 0xB3, 0x51, 0x05, 0xE7, 0xEB}};
    ULONG quality = static_cast<ULONG>(g_settings.jpegQuality);
    GdiplusEncoderParameters parameters{};
    parameters.count = 1;
    parameters.parameter[0] = {qualityGuid, 1, 4, &quality};
    GpStatus status = g_gdiplus.saveImageToFile(
        bitmap, path.c_str(), EncoderForFormat(format),
        format == kFormatJpg ? &parameters : nullptr);
    if (status != 0 && format == kFormatJpg) {
        status = g_gdiplus.saveImageToFile(bitmap, path.c_str(),
                                           EncoderForFormat(format), nullptr);
    }
    g_gdiplus.disposeImage(bitmap);
    if (status != 0) {
        Wh_Log(L"GdipSaveImageToFile failed, status %d", status);
        return false;
    }
    return true;
}

std::wstring DefaultSaveFolder() {
    static const GUID picturesFolder = {
        0x33E28130, 0x4E1E, 0x4676,
        {0x83, 0x5A, 0x98, 0x39, 0x5C, 0x3B, 0xC3, 0xBB}};
    PWSTR pictures = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(picturesFolder, 0, nullptr, &pictures))) {
        std::wstring folder = pictures;
        CoTaskMemFree(pictures);
        return folder + L"\\QR Codes";
    }
    return L"QR Codes";
}

std::wstring ResolveSaveFolder() {
    return g_settings.saveFolder.empty() ? DefaultSaveFolder()
                                         : g_settings.saveFolder;
}

std::wstring TimestampedBaseName() {
    SYSTEMTIME time;
    GetLocalTime(&time);
    wchar_t name[64];
    swprintf_s(name, L"QR-%04d%02d%02d-%02d%02d%02d", time.wYear, time.wMonth,
               time.wDay, time.wHour, time.wMinute, time.wSecond);
    return name;
}

std::wstring WithFormatExtension(const std::wstring& path, int format) {
    const size_t slash = path.find_last_of(L"\\/");
    const size_t dot = path.find_last_of(L'.');
    std::wstring stem = path;
    if (dot != std::wstring::npos &&
        (slash == std::wstring::npos || dot > slash) && path.size() - dot <= 6) {
        stem.erase(dot);
    }
    return stem + ExtensionForFormat(format);
}

std::wstring UniqueSavePath(const std::wstring& folder,
                            const std::wstring& stem, int format) {
    const std::wstring extension = ExtensionForFormat(format);
    std::wstring path = folder + L"\\" + stem + extension;
    for (int attempt = 1;
         attempt < 100 && GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES;
         attempt++) {
        path = folder + L"\\" + stem + L"-" + std::to_wstring(attempt) +
               extension;
    }
    return path;
}

bool WriteTextFile(const std::wstring& path, const std::wstring& text) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    const std::string utf8 = Utf8FromWide(text);
    DWORD written = 0;
    const bool ok = WriteFile(file, utf8.data(), static_cast<DWORD>(utf8.size()),
                              &written, nullptr) != FALSE &&
                    written == static_cast<DWORD>(utf8.size());
    CloseHandle(file);
    return ok;
}

std::wstring SvgNumber(float value) {
    wchar_t text[32];
    if (std::fabs(value - std::round(value)) < 0.01f) {
        swprintf_s(text, L"%d", static_cast<int>(std::lround(value)));
    } else {
        swprintf_s(text, L"%.2f", static_cast<double>(value));
    }
    return text;
}

std::wstring SvgColor(const Color& color) {
    wchar_t text[16];
    swprintf_s(text, L"#%02X%02X%02X",
               static_cast<int>(Clamp01(color.r) * 255.0f + 0.5f),
               static_cast<int>(Clamp01(color.g) * 255.0f + 0.5f),
               static_cast<int>(Clamp01(color.b) * 255.0f + 0.5f));
    return text;
}

// Text that goes into the SVG has to survive the XML parser, so the five
// characters that would end a value or an element are spelled out.
std::wstring SvgEscape(const std::wstring& text) {
    std::wstring escaped;
    escaped.reserve(text.size());
    for (wchar_t c : text) {
        switch (c) {
            case L'&':
                escaped += L"&amp;";
                break;
            case L'<':
                escaped += L"&lt;";
                break;
            case L'>':
                escaped += L"&gt;";
                break;
            case L'"':
                escaped += L"&quot;";
                break;
            case L'\'':
                escaped += L"&apos;";
                break;
            default:
                escaped += c;
                break;
        }
    }
    return escaped;
}

std::string ReadFileBytes(const std::wstring& path) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                              nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL,
                              nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return {};
    }
    std::string data;
    LARGE_INTEGER size{};
    // A vector file is not the place for a photograph, so anything past a
    // quarter of a megabyte is left out of the SVG.
    if (GetFileSizeEx(file, &size) && size.QuadPart > 0 &&
        size.QuadPart <= 256 * 1024) {
        data.resize(static_cast<size_t>(size.QuadPart));
        DWORD read = 0;
        if (!ReadFile(file, data.data(), static_cast<DWORD>(data.size()), &read,
                      nullptr) ||
            read != data.size()) {
            data.clear();
        }
    } else if (size.QuadPart > 256 * 1024) {
        Wh_Log(L"The logo is too large to embed in the SVG: %s", path.c_str());
    }
    CloseHandle(file);
    return data;
}

std::wstring Base64Encode(const std::string& bytes) {
    static const char kTable[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::wstring encoded;
    encoded.reserve((bytes.size() + 2) / 3 * 4);
    size_t i = 0;
    while (i + 2 < bytes.size()) {
        const uint32_t triple =
            (static_cast<uint32_t>(static_cast<uint8_t>(bytes[i])) << 16) |
            (static_cast<uint32_t>(static_cast<uint8_t>(bytes[i + 1])) << 8) |
            static_cast<uint8_t>(bytes[i + 2]);
        encoded += static_cast<wchar_t>(kTable[(triple >> 18) & 0x3F]);
        encoded += static_cast<wchar_t>(kTable[(triple >> 12) & 0x3F]);
        encoded += static_cast<wchar_t>(kTable[(triple >> 6) & 0x3F]);
        encoded += static_cast<wchar_t>(kTable[triple & 0x3F]);
        i += 3;
    }
    const size_t rest = bytes.size() - i;
    if (rest == 1) {
        const uint32_t triple =
            static_cast<uint32_t>(static_cast<uint8_t>(bytes[i])) << 16;
        encoded += static_cast<wchar_t>(kTable[(triple >> 18) & 0x3F]);
        encoded += static_cast<wchar_t>(kTable[(triple >> 12) & 0x3F]);
        encoded += L"==";
    } else if (rest == 2) {
        const uint32_t triple =
            (static_cast<uint32_t>(static_cast<uint8_t>(bytes[i])) << 16) |
            (static_cast<uint32_t>(static_cast<uint8_t>(bytes[i + 1])) << 8);
        encoded += static_cast<wchar_t>(kTable[(triple >> 18) & 0x3F]);
        encoded += static_cast<wchar_t>(kTable[(triple >> 12) & 0x3F]);
        encoded += static_cast<wchar_t>(kTable[(triple >> 6) & 0x3F]);
        encoded += L'=';
    }
    return encoded;
}

PCWSTR LogoMimeType(const std::wstring& path) {
    const size_t dot = path.find_last_of(L'.');
    if (dot == std::wstring::npos) {
        return L"image/png";
    }
    const std::wstring extension = Lower(path.substr(dot + 1));
    if (extension == L"jpg" || extension == L"jpeg") {
        return L"image/jpeg";
    }
    if (extension == L"gif") {
        return L"image/gif";
    }
    if (extension == L"bmp") {
        return L"image/bmp";
    }
    return L"image/png";
}

std::wstring BuildQrSvg(const QrResult& qr, const CodeColors& colors,
                        int quietZone, bool transparent, int pixelWidth,
                        const std::wstring& caption) {
    if (!qr.ok || qr.size <= 0) {
        return {};
    }
    const float extent = static_cast<float>(qr.size + quietZone * 2);
    const float offset = static_cast<float>(quietZone);
    const bool gradient = colors.gradient != kGradientNone;
    const std::wstring ink = gradient ? L"url(#ink)" : SvgColor(colors.foreground);
    // The caption takes a strip under the code that is measured in the same
    // module units as everything else, so the file and the raster agree.
    const float captionFont = 1.0f;
    const float captionPad = 0.8f;
    const float captionHeight =
        caption.empty() ? 0.0f : captionFont + captionPad * 2.0f;
    const float totalHeight = extent + captionHeight;
    const int widthPx = std::max(1, pixelWidth);
    const int heightPx = std::max(
        1, static_cast<int>(std::lround(widthPx * totalHeight / extent)));
    std::wstring svg = L"<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    svg += L"<svg xmlns=\"http://www.w3.org/2000/svg\" "
           L"xmlns:xlink=\"http://www.w3.org/1999/xlink\" width=\"" +
           std::to_wstring(widthPx) + L"\" height=\"" +
           std::to_wstring(heightPx) + L"\" viewBox=\"0 0 " +
           SvgNumber(extent) + L" " + SvgNumber(totalHeight) + L"\">\n";
    if (gradient) {
        const float first = offset + 0.5f;
        const float last = offset + static_cast<float>(qr.size) - 0.5f;
        float x2 = first, y2 = last;
        if (colors.gradient == kGradientHorizontal) {
            x2 = last;
            y2 = first;
        } else if (colors.gradient == kGradientDiagonal) {
            x2 = last;
        }
        svg += L"<defs><linearGradient id=\"ink\" gradientUnits=\"userSpaceOnUse\" x1=\"" +
               SvgNumber(first) + L"\" y1=\"" + SvgNumber(first) +
               L"\" x2=\"" + SvgNumber(x2) + L"\" y2=\"" + SvgNumber(y2) +
               L"\"><stop offset=\"0\" stop-color=\"" +
               SvgColor(colors.foreground) + L"\"/><stop offset=\"1\" stop-color=\"" +
               SvgColor(colors.gradientEnd) + L"\"/></linearGradient></defs>\n";
    }
    if (!transparent) {
        svg += L"<rect width=\"100%\" height=\"100%\" fill=\"" +
               SvgColor(colors.background) + L"\"/>\n";
    }
    if (g_settings.moduleShape == kShapeSquare) {
        std::wstring path;
        for (int y = 0; y < qr.size; y++) {
            int run = -1;
            for (int x = 0; x <= qr.size; x++) {
                const bool on = x < qr.size && !InFinderBlock(x, y, qr.size) &&
                    qr.modules[static_cast<size_t>(y) * qr.size + x] != 0;
                if (on && run < 0) run = x;
                else if (!on && run >= 0) {
                    const std::wstring width = SvgNumber(static_cast<float>(x - run));
                    path += L"M" + SvgNumber(offset + run) + L" " +
                            SvgNumber(offset + y) + L"h" + width + L"v1h-" +
                            width + L"z";
                    run = -1;
                }
            }
        }
        svg += L"<path fill=\"" + ink + L"\" d=\"" + path + L"\"/>\n";
    } else {
        const bool dots = g_settings.moduleShape == kShapeDots;
        svg += L"<g fill=\"" + ink + L"\">";
        for (int y = 0; y < qr.size; y++) {
            for (int x = 0; x < qr.size; x++) {
                if (!qr.modules[static_cast<size_t>(y) * qr.size + x] ||
                    InFinderBlock(x, y, qr.size)) continue;
                if (dots) {
                    svg += L"<circle cx=\"" + SvgNumber(offset + x + 0.5f) +
                           L"\" cy=\"" + SvgNumber(offset + y + 0.5f) +
                           L"\" r=\"0.42\"/>";
                } else {
                    svg += L"<rect x=\"" + SvgNumber(offset + x) + L"\" y=\"" +
                           SvgNumber(offset + y) + L"\" width=\"1\" height=\"1\" rx=\"0.3\"/>";
                }
            }
        }
        svg += L"</g>\n";
    }
    for (const FinderBlock& block : FindersFor(qr.size).blocks) {
        const std::wstring finderInk = SvgColor(colors.hasFinder ? colors.finder :
            ModuleInk(colors, block.x + 3, block.y + 3, qr.size));
        svg += L"<g transform=\"translate(" + SvgNumber(offset + block.x) + L"," +
               SvgNumber(offset + block.y) + L")\">";
        if (g_settings.finderStyle == kFinderCircle) {
            svg += L"<circle cx=\"3.5\" cy=\"3.5\" r=\"3\" fill=\"none\" stroke=\"" +
                   finderInk + L"\" stroke-width=\"1\"/><circle cx=\"3.5\" cy=\"3.5\" r=\"1.5\" fill=\"" +
                   finderInk + L"\"/>";
        } else if (g_settings.finderStyle == kFinderRounded) {
            svg += L"<rect x=\"0.5\" y=\"0.5\" width=\"6\" height=\"6\" rx=\"1.6\" fill=\"none\" stroke=\"" +
                   finderInk + L"\" stroke-width=\"1\"/><rect x=\"2\" y=\"2\" width=\"3\" height=\"3\" rx=\"0.9\" fill=\"" +
                   finderInk + L"\"/>";
        } else {
            svg += L"<path fill=\"" + finderInk +
                   L"\" fill-rule=\"evenodd\" d=\"M0 0h7v7H0zM1 1h5v5H1z\"/><rect x=\"2\" y=\"2\" width=\"3\" height=\"3\" fill=\"" +
                   finderInk + L"\"/>";
        }
        svg += L"</g>\n";
    }
    if (LogoActive()) {
        // The size is a share of the module area, not of the whole canvas, which
        // is what the card and the raster use. Measured against the canvas the
        // vector file would draw a noticeably larger mark than the preview.
        const float logoPad = 0.75f;
        const float logoSpan = static_cast<float>(qr.size) *
                               static_cast<float>(std::clamp(
                                   g_settings.logoPercent, 8, 30)) /
                               100.0f;
        const std::string bytes = ReadFileBytes(g_settings.logoPath);
        if (logoSpan >= 1.0f && !bytes.empty()) {
            const float center = offset + static_cast<float>(qr.size) / 2.0f;
            const float start = center - logoSpan / 2.0f;
            if (!transparent) {
                // The margin the raster clears around the mark is part of the
                // file too, so no modules peek out from behind the picture.
                svg += L"<rect x=\"" + SvgNumber(start - logoPad) + L"\" y=\"" +
                       SvgNumber(start - logoPad) + L"\" width=\"" +
                       SvgNumber(logoSpan + logoPad * 2.0f) + L"\" height=\"" +
                       SvgNumber(logoSpan + logoPad * 2.0f) + L"\" fill=\"" +
                       SvgColor(colors.background) + L"\"/>\n";
            }
            svg += L"<image x=\"" + SvgNumber(start) + L"\" y=\"" +
                   SvgNumber(start) + L"\" width=\"" + SvgNumber(logoSpan) +
                   L"\" height=\"" + SvgNumber(logoSpan) +
                   L"\" preserveAspectRatio=\"xMidYMid meet\" xlink:href=\"data:";
            svg += LogoMimeType(g_settings.logoPath);
            svg += L";base64,";
            svg += Base64Encode(bytes);
            svg += L"\"/>\n";
        }
    }
    if (!caption.empty()) {
        svg += L"<text x=\"" + SvgNumber(extent / 2.0f) + L"\" y=\"" +
               SvgNumber(extent + captionPad + captionFont * 0.78f) +
               L"\" font-family=\"Segoe UI, Arial, sans-serif\" font-size=\"" +
               SvgNumber(captionFont) +
               L"\" text-anchor=\"middle\" fill=\"" + SvgColor(colors.foreground) +
               L"\">" + SvgEscape(caption) + L"</text>\n";
    }
    svg += L"</svg>\n";
    return svg;
}

// The Windows save dialog, where the folder, the name and the format are
// picked. comdlg32 is loaded on demand so the mod needs no extra linker flags.
bool ShowSaveDialog(std::wstring& path, int& format) {
    using GetSaveFileNameW_t = BOOL(WINAPI*)(LPOPENFILENAMEW);
    static auto getSaveFileName =
        GetProc<GetSaveFileNameW_t>(L"comdlg32.dll", "GetSaveFileNameW");
    if (!getSaveFileName) {
        return false;
    }
    // One pattern per format, in the same order as the format enum.
    static const wchar_t kFilter[] =
        L"PNG image (*.png)\0*.png\0"
        L"JPEG image (*.jpg)\0*.jpg;*.jpeg\0"
        L"Bitmap image (*.bmp)\0*.bmp\0"
        L"GIF image (*.gif)\0*.gif\0"
        L"TIFF image (*.tif)\0*.tif;*.tiff\0"
        L"SVG vector (*.svg)\0*.svg\0";

    wchar_t name[512];
    const std::wstring suggested =
        TimestampedBaseName() + ExtensionForFormat(format);
    wcsncpy_s(name, ARRAYSIZE(name), suggested.c_str(), _TRUNCATE);

    const std::wstring folder =
        g_lastSaveDir.empty() ? ResolveSaveFolder() : g_lastSaveDir;
    if (g_lastSaveDir.empty()) {
        // A dialog pointed at a folder that does not exist opens somewhere
        // else, so the first save creates the folder it is about to offer.
        SHCreateDirectoryExW(nullptr, folder.c_str(), nullptr);
    }

    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = g_card;
    dialog.lpstrFilter = kFilter;
    dialog.nFilterIndex = static_cast<DWORD>(std::clamp(format, 0, 5) + 1);
    dialog.lpstrFile = name;
    dialog.nMaxFile = ARRAYSIZE(name);
    dialog.lpstrInitialDir = folder.c_str();
    dialog.lpstrTitle = L"Save QR code";
    dialog.Flags = OFN_EXPLORER | OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST |
                   OFN_NOCHANGEDIR | OFN_HIDEREADONLY;

    // The dialog is modal, but the card still receives its own messages, so the
    // focus handling is told to stand down while it is up.
    g_dialogOpen = true;
    const BOOL picked = getSaveFileName(&dialog);
    g_dialogOpen = false;
    if (!picked) {
        return false;
    }
    format = std::clamp(static_cast<int>(dialog.nFilterIndex) - 1, 0, 5);
    path = WithFormatExtension(name, format);
    const size_t slash = path.find_last_of(L"\\/");
    if (slash != std::wstring::npos) {
        g_lastSaveDir = path.substr(0, slash);
    }
    return true;
}

// The Windows color picker, used by the color chips in the style panel.
bool PickColor(uint32_t& rgb) {
    using ChooseColorW_t = BOOL(WINAPI*)(LPCHOOSECOLORW);
    static auto chooseColor =
        GetProc<ChooseColorW_t>(L"comdlg32.dll", "ChooseColorW");
    if (!chooseColor) {
        return false;
    }
    static COLORREF custom[16] = {};
    CHOOSECOLORW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = g_card;
    dialog.rgbResult = RGB((rgb >> 16) & 0xFF, (rgb >> 8) & 0xFF, rgb & 0xFF);
    dialog.lpCustColors = custom;
    dialog.Flags = CC_FULLOPEN | CC_RGBINIT | CC_ANYCOLOR;
    // Modal, so the card must not close itself while the dialog has the focus.
    g_dialogOpen = true;
    const BOOL picked = chooseColor(&dialog);
    g_dialogOpen = false;
    if (!picked) {
        return false;
    }
    rgb = (static_cast<uint32_t>(GetRValue(dialog.rgbResult)) << 16) |
          (static_cast<uint32_t>(GetGValue(dialog.rgbResult)) << 8) |
          static_cast<uint32_t>(GetBValue(dialog.rgbResult));
    return true;
}

bool SaveQrImage(std::wstring* savedPath = nullptr, bool* canceled = nullptr) {
    if (canceled) {
        *canceled = false;
    }
    if (!g_qr.ok) {
        return false;
    }
    int format = g_settings.saveFormat;
    std::wstring path;
    if (g_settings.askWhereToSave) {
        if (!ShowSaveDialog(path, format)) {
            if (canceled) {
                *canceled = true;
            }
            return false;
        }
    } else {
        const std::wstring folder = ResolveSaveFolder();
        SHCreateDirectoryExW(nullptr, folder.c_str(), nullptr);
        path = UniqueSavePath(folder, TimestampedBaseName(), format);
    }

    LoadLogoImage();
    const CodeColors colors = ResolveCodeColors();
    // The export size is a target width. The code is drawn in whole modules so
    // it stays sharp, so the result rounds down to the nearest module boundary
    // and can end up a little narrower than the number that was asked for.
    const int modules = g_qr.size + g_settings.quietZone * 2;
    const int scale =
        std::max(2, g_settings.exportSize / std::max(1, modules));
    // A caption needs something to sit on, so it turns the transparency off.
    const bool wantsTransparent =
        g_settings.transparentBackground && g_settings.caption.empty();

    bool saved = false;
    if (format == kFormatSvg) {
        const std::wstring svg = BuildQrSvg(
            g_qr, colors, g_settings.quietZone, wantsTransparent,
            modules * scale, g_settings.caption);
        saved = !svg.empty() && WriteTextFile(path, svg);
    } else {
        const bool transparent = wantsTransparent &&
                                 FormatKeepsTransparency(format);
        RasterImage image;
        if (RasterizeQr(g_qr, colors, scale, g_settings.quietZone, transparent,
                        image)) {
            saved =
                AppendCaption(image, g_settings.caption, colors.background,
                              colors.foreground, static_cast<float>(scale)) &&
                WriteImage(path, image, format);
        }
    }
    if (!saved) {
        return false;
    }
    if (g_settings.saveTextFile && !g_qr.encodedText.empty()) {
        const size_t dot = path.find_last_of(L'.');
        const std::wstring textPath =
            (dot == std::wstring::npos ? path : path.substr(0, dot)) + L".txt";
        WriteTextFile(textPath, g_qr.encodedText);
    }
    g_lastSavedPath = path;
    if (savedPath) {
        *savedPath = path;
    }
    SetStatusToast(L"Saved");
    return true;
}

void OpenContainingFolder() {
    if (g_lastSavedPath.empty()) {
        return;
    }
    std::wstring command = L"/select,\"" + g_lastSavedPath + L"\"";
    ShellExecuteW(nullptr, L"open", L"explorer.exe", command.c_str(), nullptr,
                  SW_SHOWNORMAL);
}

// ---------------------------------------------------------------------------
// Graphics
// ---------------------------------------------------------------------------

using D2D1CreateFactory_t = HRESULT(WINAPI*)(D2D1_FACTORY_TYPE, REFIID,
                                            const D2D1_FACTORY_OPTIONS*, void**);
using DWriteCreateFactory_t = HRESULT(WINAPI*)(DWRITE_FACTORY_TYPE, REFIID,
                                               IUnknown**);

D2D1CreateFactory_t g_d2d1CreateFactory = nullptr;
DWriteCreateFactory_t g_dwriteCreateFactory = nullptr;

ID2D1Factory* g_d2dFactory = nullptr;
IDWriteFactory* g_dwriteFactory = nullptr;
ID2D1HwndRenderTarget* g_renderTarget = nullptr;
ID2D1SolidColorBrush* g_brush = nullptr;
// The logo is handed to Direct2D as a premultiplied bitmap so the card can draw
// it with ordinary alpha blending. It is tied to the render target and is
// rebuilt whenever that one is lost.
ID2D1Bitmap* g_logoBitmap = nullptr;
std::wstring g_logoBitmapPath;

struct TextFormats {
    IDWriteTextFormat* title = nullptr;
    IDWriteTextFormat* chip = nullptr;
    IDWriteTextFormat* body = nullptr;
    IDWriteTextFormat* status = nullptr;
    IDWriteTextFormat* hint = nullptr;
    IDWriteTextFormat* button = nullptr;
    IDWriteTextFormat* emptyTitle = nullptr;
    IDWriteTextFormat* emptyBody = nullptr;
};

TextFormats g_formats;
// Trimming sign so long status lines and hints end in an ellipsis instead of
// being cut mid-glyph by the clip rectangle.
IDWriteInlineObject* g_ellipsis = nullptr;
int g_dpi = 96;
HFONT g_editFont = nullptr;
HBRUSH g_wellBrush = nullptr;

struct Theme {
    bool dark = true;
    Color card;
    Color cardTop;
    Color cardBottom;
    Color cardEdge;
    Color highlight;
    Color well;
    Color wellEdge;
    Color text;
    Color textMuted;
    Color textFaint;
    Color accent;
    Color onAccent;
    Color chipBackground;
    Color chipText;
    Color hover;
    Color pressed;
    Color warning;
};

Theme g_theme;

struct Layout {
    float width = 400.0f;
    float height = 456.0f;
    float padding = 20.0f;
    D2D1_RECT_F header{};
    D2D1_RECT_F field{};
    D2D1_RECT_F qrPanel{};
    D2D1_RECT_F stylePanel{};
    D2D1_RECT_F status{};
    D2D1_RECT_F footer{};
    D2D1_RECT_F closeButton{};
    D2D1_RECT_F tuneButton{};
    D2D1_RECT_F clearButton{};
    D2D1_RECT_F pasteButton{};
    D2D1_RECT_F saveButton{};
    D2D1_RECT_F copyButton{};
    D2D1_RECT_F openFolder{};
};

Layout g_layout;

enum HotZone {
    kZoneNone = 0,
    kZoneClose,
    kZoneTune,
    kZoneStyle,
    kZoneSave,
    kZoneCopy,
    kZoneQr,
    kZoneStatus,
    kZoneEdit,
    kZoneClear,
    kZonePaste,
};

HotZone g_hover = kZoneNone;
HotZone g_pressed = kZoneNone;
bool g_hasOpenFolder = false;
bool g_editFocused = false;

// The style panel is a grid of chips. Each chip carries the value it sets, so
// painting, hit testing and the click handler all read the same description.
enum StyleChipControl {
    kChipShape = 0,
    kChipFinder,
    kChipPalette,
    kChipPreset,
    kChipInk,
    kChipPaper,
    kChipFinderInk,
    kChipGradientEnd,
    kChipGradient,
    kChipFormat,
    kChipExport,
    kChipTransparent,
};

struct StyleChip {
    D2D1_RECT_F rect{};
    int control = kChipShape;
    int value = 0;
};

struct StyleRow {
    PCWSTR label = nullptr;
    float top = 0.0f;
    StyleChip chips[kStyleOptionsPerRow];
    int count = 0;
};

struct StylePanel {
    D2D1_RECT_F box{};
    StyleRow rows[kStyleRowCount];
    int count = 0;
};

StylePanel g_stylePanel;
StyleChip* g_hoverChip = nullptr;
StyleChip* g_pressedChip = nullptr;

ID2D1LinearGradientBrush* g_cardGradient = nullptr;

void ReleaseCardGradient() {
    SafeRelease(g_cardGradient);
}

// A soft top-to-bottom wash so the card reads as a surface rather than a flat
// rectangle, the way the shell's own flyouts do.
bool EnsureCardGradient() {
    if (g_cardGradient) {
        return true;
    }
    if (!g_renderTarget) {
        return false;
    }
    const D2D1_GRADIENT_STOP stops[] = {
        {0.0f, ToD2D(g_theme.cardTop)},
        {1.0f, ToD2D(g_theme.cardBottom)},
    };
    ID2D1GradientStopCollection* collection = nullptr;
    if (FAILED(g_renderTarget->CreateGradientStopCollection(
            stops, ARRAYSIZE(stops), &collection)) ||
        !collection) {
        return false;
    }
    const D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES properties =
        D2D1::LinearGradientBrushProperties(D2D1::Point2F(0.0f, 0.0f),
                                            D2D1::Point2F(0.0f, g_layout.height));
    const HRESULT result = g_renderTarget->CreateLinearGradientBrush(
        properties, collection, &g_cardGradient);
    collection->Release();
    return SUCCEEDED(result) && g_cardGradient != nullptr;
}

int ScaleDip(int value) {
    return MulDiv(value, g_dpi, 96);
}

float ScaleDipF(float value) {
    return value * g_dpi / 96.0f;
}

float PixelsToDip(int value) {
    return value * 96.0f / g_dpi;
}

bool LoadGraphicsFunctions() {
    static const bool loaded = [] {
        HMODULE d2d1 = LoadLibraryW(L"d2d1.dll");
        HMODULE dwrite = LoadLibraryW(L"dwrite.dll");
        if (!d2d1 || !dwrite) {
            Wh_Log(L"d2d1.dll or dwrite.dll is missing");
            return false;
        }
        g_d2d1CreateFactory = reinterpret_cast<D2D1CreateFactory_t>(
            GetProcAddress(d2d1, "D2D1CreateFactory"));
        g_dwriteCreateFactory = reinterpret_cast<DWriteCreateFactory_t>(
            GetProcAddress(dwrite, "DWriteCreateFactory"));
        return g_d2d1CreateFactory && g_dwriteCreateFactory;
    }();
    return loaded;
}

IDWriteTextFormat* CreateFormat(PCWSTR family, float size,
                                DWRITE_FONT_WEIGHT weight,
                                DWRITE_TEXT_ALIGNMENT alignment =
                                    DWRITE_TEXT_ALIGNMENT_LEADING,
                                DWRITE_WORD_WRAPPING wrapping =
                                    DWRITE_WORD_WRAPPING_NO_WRAP) {
    IDWriteTextFormat* format = nullptr;
    if (FAILED(g_dwriteFactory->CreateTextFormat(
            family, nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
            DWRITE_FONT_STRETCH_NORMAL, size, L"en-us", &format)) ||
        !format) {
        return nullptr;
    }
    format->SetTextAlignment(alignment);
    format->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    format->SetWordWrapping(wrapping);
    return format;
}

// Segoe UI Variable ships with Windows 11. Asking DirectWrite for a family
// that is not installed quietly hands back a different face instead of
// failing, so the card looks the family up first and settles on the plain
// Segoe UI that every supported version carries.
PCWSTR UiFontFamily() {
    static const std::wstring family = [] {
        if (!g_dwriteFactory) {
            return std::wstring(L"Segoe UI");
        }
        IDWriteFontCollection* collection = nullptr;
        if (FAILED(g_dwriteFactory->GetSystemFontCollection(&collection, FALSE)) ||
            !collection) {
            return std::wstring(L"Segoe UI");
        }
        std::wstring picked = L"Segoe UI";
        for (PCWSTR name : {L"Segoe UI Variable Text", L"Segoe UI"}) {
            UINT32 index = 0;
            BOOL exists = FALSE;
            if (SUCCEEDED(collection->FindFamilyName(name, &index, &exists)) &&
                exists) {
                picked = name;
                break;
            }
        }
        collection->Release();
        return picked;
    }();
    return family.c_str();
}

void CreateTextFormats() {
    if (g_formats.title) {
        return;
    }
    const PCWSTR family = UiFontFamily();
    g_formats.title =
        CreateFormat(family, 16.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD);
    // Chip labels are centered inside their pill so the text sits the same way
    // whether the chip is wide or narrow.
    g_formats.chip = CreateFormat(family, 11.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                  DWRITE_TEXT_ALIGNMENT_CENTER);
    g_formats.body = CreateFormat(family, 14.0f, DWRITE_FONT_WEIGHT_NORMAL);
    g_formats.status =
        CreateFormat(family, 11.5f, DWRITE_FONT_WEIGHT_NORMAL);
    g_formats.hint = CreateFormat(family, 11.0f, DWRITE_FONT_WEIGHT_NORMAL);
    g_formats.button = CreateFormat(family, 12.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                                    DWRITE_TEXT_ALIGNMENT_CENTER);
    g_formats.emptyTitle =
        CreateFormat(family, 14.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD,
                     DWRITE_TEXT_ALIGNMENT_CENTER, DWRITE_WORD_WRAPPING_WRAP);
    g_formats.emptyBody =
        CreateFormat(family, 12.0f, DWRITE_FONT_WEIGHT_NORMAL,
                     DWRITE_TEXT_ALIGNMENT_CENTER, DWRITE_WORD_WRAPPING_WRAP);
    // A status line or hint that runs out of room ends in an ellipsis instead
    // of being cut through the middle of a glyph by the clip rectangle.
    if (g_formats.status && g_formats.hint &&
        SUCCEEDED(g_dwriteFactory->CreateEllipsisTrimmingSign(
            g_formats.status, &g_ellipsis)) &&
        g_ellipsis) {
        const DWRITE_TRIMMING trimming = {DWRITE_TRIMMING_GRANULARITY_CHARACTER,
                                          0, 0};
        g_formats.status->SetTrimming(&trimming, g_ellipsis);
        g_formats.hint->SetTrimming(&trimming, g_ellipsis);
    }
}

bool EnsureFactories() {
    if (!LoadGraphicsFunctions()) {
        return false;
    }
    if (!g_d2dFactory) {
        D2D1_FACTORY_OPTIONS options{};
        if (FAILED(g_d2d1CreateFactory(
                D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory),
                &options, reinterpret_cast<void**>(&g_d2dFactory)))) {
            Wh_Log(L"D2D1CreateFactory failed");
            return false;
        }
    }
    if (!g_dwriteFactory) {
        if (FAILED(g_dwriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                reinterpret_cast<IUnknown**>(&g_dwriteFactory)))) {
            Wh_Log(L"DWriteCreateFactory failed");
            return false;
        }
    }
    CreateTextFormats();
    return g_formats.title != nullptr;
}

bool EnsureRenderTarget(HWND window) {
    if (!EnsureFactories()) {
        return false;
    }
    RECT client;
    GetClientRect(window, &client);
    const UINT width = static_cast<UINT>(client.right - client.left);
    const UINT height = static_cast<UINT>(client.bottom - client.top);
    if (g_renderTarget) {
        const D2D1_SIZE_U size = g_renderTarget->GetPixelSize();
        if (size.width != width || size.height != height) {
            g_renderTarget->Resize(D2D1::SizeU(width, height));
        }
        g_renderTarget->SetDpi(static_cast<float>(g_dpi),
                               static_cast<float>(g_dpi));
        return true;
    }
    const D2D1_RENDER_TARGET_PROPERTIES properties = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT,
        D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_IGNORE),
        static_cast<float>(g_dpi), static_cast<float>(g_dpi));
    const D2D1_HWND_RENDER_TARGET_PROPERTIES windowProperties =
        D2D1::HwndRenderTargetProperties(window, D2D1::SizeU(width, height),
                                         D2D1_PRESENT_OPTIONS_NONE);
    if (FAILED(g_d2dFactory->CreateHwndRenderTarget(
            properties, windowProperties, &g_renderTarget))) {
        Wh_Log(L"CreateHwndRenderTarget failed");
        return false;
    }
    g_renderTarget->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1), &g_brush);
    return g_brush != nullptr;
}

// Direct2D wants premultiplied alpha, while the decoder hands back straight
// alpha, so the picture is converted once per logo and kept with the render
// target that owns it.
bool EnsureLogoBitmap() {
    if (!g_logo.loaded || !g_renderTarget || g_logo.width <= 0) {
        return false;
    }
    if (g_logoBitmap && g_logoBitmapPath == g_logo.path) {
        return true;
    }
    SafeRelease(g_logoBitmap);
    g_logoBitmapPath.clear();
    std::vector<uint8_t> premultiplied(g_logo.pixels.size());
    for (size_t i = 0; i + 3 < premultiplied.size(); i += 4) {
        const uint32_t alpha = g_logo.pixels[i + 3];
        premultiplied[i + 0] =
            static_cast<uint8_t>(g_logo.pixels[i + 0] * alpha / 255);
        premultiplied[i + 1] =
            static_cast<uint8_t>(g_logo.pixels[i + 1] * alpha / 255);
        premultiplied[i + 2] =
            static_cast<uint8_t>(g_logo.pixels[i + 2] * alpha / 255);
        premultiplied[i + 3] = static_cast<uint8_t>(alpha);
    }
    const D2D1_BITMAP_PROPERTIES properties = D2D1::BitmapProperties(
        D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,
                          D2D1_ALPHA_MODE_PREMULTIPLIED),
        static_cast<float>(g_dpi), static_cast<float>(g_dpi));
    if (FAILED(g_renderTarget->CreateBitmap(
            D2D1::SizeU(static_cast<UINT32>(g_logo.width),
                        static_cast<UINT32>(g_logo.height)),
            premultiplied.data(), static_cast<UINT32>(g_logo.width) * 4,
            properties, &g_logoBitmap)) ||
        !g_logoBitmap) {
        g_logoBitmap = nullptr;
        return false;
    }
    g_logoBitmapPath = g_logo.path;
    return true;
}

// ---------------------------------------------------------------------------
// Theme
// ---------------------------------------------------------------------------

void ResolveTheme() {
    const bool dark =
        g_settings.theme == kThemeDark ||
        (g_settings.theme == kThemeSystem && SystemUsesDarkTheme());
    g_theme.dark = dark;
    if (dark) {
        g_theme.card = Rgb(32, 32, 32);
        g_theme.cardTop = Rgb(44, 44, 44);
        g_theme.cardBottom = Rgb(24, 24, 24);
        g_theme.cardEdge = Rgb(255, 255, 255, 0.12f);
        g_theme.highlight = Rgb(255, 255, 255, 0.08f);
        g_theme.well = Rgb(45, 45, 45);
        g_theme.wellEdge = Rgb(255, 255, 255, 0.10f);
        g_theme.text = Rgb(255, 255, 255);
        g_theme.textMuted = Rgb(178, 178, 178);
        g_theme.textFaint = Rgb(150, 150, 150);
        g_theme.hover = Rgb(255, 255, 255, 0.07f);
        g_theme.pressed = Rgb(255, 255, 255, 0.12f);
    } else {
        g_theme.card = Rgb(249, 249, 249);
        g_theme.cardTop = Rgb(254, 254, 254);
        g_theme.cardBottom = Rgb(240, 240, 240);
        g_theme.cardEdge = Rgb(0, 0, 0, 0.12f);
        g_theme.highlight = Rgb(255, 255, 255, 0.85f);
        g_theme.well = Rgb(255, 255, 255);
        g_theme.wellEdge = Rgb(0, 0, 0, 0.12f);
        g_theme.text = Rgb(26, 26, 26);
        g_theme.textMuted = Rgb(96, 96, 96);
        g_theme.textFaint = Rgb(112, 112, 112);
        g_theme.hover = Rgb(0, 0, 0, 0.05f);
        g_theme.pressed = Rgb(0, 0, 0, 0.09f);
    }
    g_theme.accent = g_accent;
    g_theme.onAccent = OnColor(g_accent);
    g_theme.chipBackground = WithAlpha(g_accent, dark ? 0.22f : 0.14f);
    // The selected chip and the header pill write on a tinted fill, so the
    // label keeps the accent hue but is pushed toward white on a dark card and
    // toward black on a light one, which keeps it clearly readable.
    g_theme.chipText = dark ? Mix(g_accent, kWhite, 0.72f)
                            : Mix(g_accent, kBlack, 0.45f);
    g_theme.warning = kWarning;
    if (g_settings.cardTint) {
        const float topTint = dark ? 0.10f : 0.06f;
        g_theme.card = Mix(g_theme.card, g_accent, topTint);
        g_theme.cardTop = Mix(g_theme.cardTop, g_accent, topTint);
        g_theme.cardBottom = Mix(g_theme.cardBottom, g_accent, topTint * 0.8f);
        g_theme.well = Mix(g_theme.well, g_accent, dark ? 0.05f : 0.03f);
    }
    ReleaseCardGradient();
}

void RefreshEditResources() {
    if (g_editFont) {
        DeleteObject(g_editFont);
        g_editFont = nullptr;
    }
    if (g_wellBrush) {
        DeleteObject(g_wellBrush);
        g_wellBrush = nullptr;
    }
    const int height = -MulDiv(14, g_dpi, 96);
    g_editFont = CreateFontW(height, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                             DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                             CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                             DEFAULT_PITCH | FF_DONTCARE,
                             L"Segoe UI Variable Text");
    if (!g_editFont) {
        g_editFont = CreateFontW(height, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                                 DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                 CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                                 DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    }
    g_wellBrush = CreateSolidBrush(
        RGB(static_cast<int>(Clamp01(g_theme.well.r) * 255.0f + 0.5f),
            static_cast<int>(Clamp01(g_theme.well.g) * 255.0f + 0.5f),
            static_cast<int>(Clamp01(g_theme.well.b) * 255.0f + 0.5f)));
    if (g_edit) {
        SendMessageW(g_edit, WM_SETFONT, reinterpret_cast<WPARAM>(g_editFont),
                     TRUE);
        InvalidateRect(g_edit, nullptr, TRUE);
    }
}

// ---------------------------------------------------------------------------
// Layout
// ---------------------------------------------------------------------------

// The work area height of the monitor the card is being placed on, in DIPs,
// captured before the layout is planned. 0 means it has not been measured yet
// and the card's current monitor is used instead.
int g_plannedWorkHeightDip = 0;

int WorkAreaHeightDip() {
    if (g_plannedWorkHeightDip > 0) {
        return g_plannedWorkHeightDip;
    }
    HMONITOR monitor = nullptr;
    if (g_card) {
        monitor = MonitorFromWindow(g_card, MONITOR_DEFAULTTONEAREST);
    }
    if (!monitor) {
        monitor = MonitorFromWindow(GetForegroundWindow(),
                                    MONITOR_DEFAULTTONEAREST);
    }
    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (!monitor || !GetMonitorInfoW(monitor, &info)) {
        return 0;  // Unknown, so nothing constrains the card.
    }
    return MulDiv(info.rcWork.bottom - info.rcWork.top, 96, g_dpi);
}

// 0 is the roomy row size, 1 the tight one.
int StylePanelHeightDip(int profile) {
    const int rowHeight =
        profile == 0 ? kStyleRowHeightRoomy : kStyleRowHeightTight;
    const int rowGap = profile == 0 ? kStyleRowGapRoomy : kStyleRowGapTight;
    return kStylePanelPadDip * 2 + rowHeight * kStyleRowCount +
           rowGap * (kStyleRowCount - 1);
}

int g_styleProfile = 0;
int g_fittedCodeSize = kDefaultCodeSize;

// Picks the row size and the code size that keep the whole card, footer
// included, inside the work area. The roomy rows are tried first, then the tight
// ones, and the code only gives up size once neither of those fits. A screen too
// short for the panel at any size still gets the floor rather than a card that
// runs off the bottom.
void PlanVerticalFit() {
    const int workDip = WorkAreaHeightDip();
    if (workDip <= 0) {
        g_styleProfile = 0;
        g_fittedCodeSize = g_settings.codeSize;
        return;
    }
    for (int profile = 0; profile < 2; profile++) {
        const int panel = g_styleOpen ? StylePanelHeightDip(profile) + 12 : 0;
        const int room = workDip - (kCardChromeDip + panel);
        const int code = std::min(g_settings.codeSize, room);
        if (code >= kCodeSizeFloorDip) {
            g_styleProfile = profile;
            g_fittedCodeSize = code;
            return;
        }
    }
    g_styleProfile = 1;
    g_fittedCodeSize = kCodeSizeFloorDip;
}

int AvailableCodeSizeDip() {
    return g_fittedCodeSize;
}

float StyleRowHeight() {
    return static_cast<float>(g_styleProfile == 0 ? kStyleRowHeightRoomy
                                                 : kStyleRowHeightTight);
}

float StyleRowGap() {
    return static_cast<float>(g_styleProfile == 0 ? kStyleRowGapRoomy
                                                 : kStyleRowGapTight);
}

float StyleChipHeight() {
    return static_cast<float>(g_styleProfile == 0 ? kStyleChipHeightRoomy
                                                 : kStyleChipHeightTight);
}

float StyleChipTop(const StyleRow& row) {
    return row.top + (StyleRowHeight() - StyleChipHeight()) / 2.0f;
}

void AddStyleChips(StyleRow& row, float left, float right, int control,
                   const int* values, int count) {
    const float gap = static_cast<float>(kStyleChipGapDip);
    const float width =
        (right - left - gap * static_cast<float>(count - 1)) / count;
    const float top = StyleChipTop(row);
    for (int i = 0; i < count; i++) {
        StyleChip& chip = row.chips[row.count++];
        chip.control = control;
        chip.value = values[i];
        const float chipLeft = left + i * (width + gap);
        chip.rect = D2D1::RectF(chipLeft, top, chipLeft + width,
                                top + StyleChipHeight());
    }
}

void BuildStylePanel(const D2D1_RECT_F& box) {
    g_stylePanel.box = box;
    g_stylePanel.count = 0;
    // Same inset the row labels are drawn with, so the two columns line up and
    // the panel breathes equally at the top and the bottom.
    const float pad = static_cast<float>(kStylePanelPadDip);
    const float controlsLeft = box.left + pad + kStyleLabelWidthDip;
    const float controlsRight = box.right - pad;
    float top = box.top + pad;

    auto startRow = [&](PCWSTR label) -> StyleRow& {
        StyleRow& row = g_stylePanel.rows[g_stylePanel.count++];
        row = StyleRow{};
        row.label = label;
        row.top = top;
        top += StyleRowHeight() + StyleRowGap();
        return row;
    };

    static const int kShapes[] = {kShapeSquare, kShapeRounded, kShapeDots};
    static const int kFinders[] = {kFinderSquare, kFinderRounded,
                                   kFinderCircle};
    static const int kPalettes[] = {kStyleClassic, kStyleInverted,
                                    kStyleAccent, kStyleCustom};
    static const int kPresets[] = {kStyleMidnight, kStyleForest, kStyleSand,
                                   kStyleGrape};
    static const int kGradients[] = {kGradientNone, kGradientVertical,
                                     kGradientHorizontal, kGradientDiagonal};
    static const int kFormats[] = {kFormatPng, kFormatJpg,  kFormatBmp,
                                   kFormatGif, kFormatTiff, kFormatSvg};
    static const int kExportSizes[] = {512, 1024, 2048};

    AddStyleChips(startRow(L"Shape"), controlsLeft, controlsRight, kChipShape,
                  kShapes, ARRAYSIZE(kShapes));
    AddStyleChips(startRow(L"Finder"), controlsLeft, controlsRight, kChipFinder,
                  kFinders, ARRAYSIZE(kFinders));
    AddStyleChips(startRow(L"Palette"), controlsLeft, controlsRight,
                  kChipPalette, kPalettes, ARRAYSIZE(kPalettes));
    AddStyleChips(startRow(L"Presets"), controlsLeft, controlsRight,
                  kChipPreset, kPresets, ARRAYSIZE(kPresets));

    // The color chips are their own control each, and they show the color
    // they set while the name inside says which part of the code it paints.
    StyleRow& colors = startRow(L"Colors");
    static const int kSwatches[] = {kChipInk, kChipPaper, kChipFinderInk,
                                    kChipGradientEnd};
    const float swatchGap = 6.0f;
    const float swatchWidth =
        (controlsRight - controlsLeft - swatchGap * 3.0f) / 4.0f;
    const float swatchTop = StyleChipTop(colors);
    const int swatchCount = static_cast<int>(ARRAYSIZE(kSwatches));
    for (int i = 0; i < swatchCount; i++) {
        StyleChip& chip = colors.chips[colors.count++];
        chip.control = kSwatches[i];
        const float chipLeft = controlsLeft + i * (swatchWidth + swatchGap);
        chip.rect = D2D1::RectF(chipLeft, swatchTop, chipLeft + swatchWidth,
                                swatchTop + StyleChipHeight());
    }

    AddStyleChips(startRow(L"Gradient"), controlsLeft, controlsRight,
                  kChipGradient, kGradients, ARRAYSIZE(kGradients));
    AddStyleChips(startRow(L"Format"), controlsLeft, controlsRight,
                  kChipFormat, kFormats, ARRAYSIZE(kFormats));

    // The last row pairs the export sizes with the transparency switch.
    StyleRow& exportRow = startRow(L"Export");
    const float exportGap = 5.0f;
    const float exportWidth = 48.0f;
    const float exportTop = StyleChipTop(exportRow);
    const int exportCount = static_cast<int>(ARRAYSIZE(kExportSizes));
    for (int i = 0; i < exportCount; i++) {
        StyleChip& chip = exportRow.chips[exportRow.count++];
        chip.control = kChipExport;
        chip.value = kExportSizes[i];
        const float chipLeft = controlsLeft + i * (exportWidth + exportGap);
        chip.rect = D2D1::RectF(chipLeft, exportTop, chipLeft + exportWidth,
                                exportTop + StyleChipHeight());
    }
    const float alphaLeft =
        controlsLeft + exportCount * (exportWidth + exportGap) + 3.0f;
    StyleChip& alpha = exportRow.chips[exportRow.count++];
    alpha.control = kChipTransparent;
    alpha.value = 1;
    alpha.rect = D2D1::RectF(alphaLeft, exportTop, controlsRight,
                             exportTop + StyleChipHeight());
}

void ComputeLayout() {
    // Decided before anything is measured, because the code and the panel both
    // size themselves from it.
    PlanVerticalFit();
    const float padding = static_cast<float>(kCardPaddingDip);
    const float width = static_cast<float>(kCardWidthDip);
    const float codeSize = static_cast<float>(AvailableCodeSizeDip());
    float y = padding;

    g_layout.padding = padding;
    g_layout.width = width;

    g_layout.header = D2D1::RectF(padding, y, width - padding, y + kHeaderHeightDip);
    g_layout.closeButton = D2D1::RectF(width - padding - 26.0f, y,
                                       width - padding, y + 26.0f);
    g_layout.tuneButton =
        D2D1::RectF(g_layout.closeButton.left - 32.0f, y,
                    g_layout.closeButton.left - 6.0f, y + 26.0f);
    y += kHeaderHeightDip + 12.0f;

    g_layout.field = D2D1::RectF(padding, y, width - padding, y + kFieldHeightDip);
    // Two small buttons sit inside the field's right end: one clears what is
    // typed and one pastes the clipboard. The edit control stops short of them.
    {
        const float button = static_cast<float>(kFieldButtonDip);
        const float buttonTop = y + (kFieldHeightDip - button) / 2.0f;
        const float clearRight = g_layout.field.right - 6.0f;
        g_layout.clearButton = D2D1::RectF(clearRight - button, buttonTop,
                                           clearRight, buttonTop + button);
        const float pasteRight = g_layout.clearButton.left - 2.0f;
        g_layout.pasteButton = D2D1::RectF(pasteRight - button, buttonTop,
                                           pasteRight, buttonTop + button);
    }
    y += kFieldHeightDip + 16.0f;

    const float qrLeft = (width - codeSize) / 2.0f;
    g_layout.qrPanel = D2D1::RectF(qrLeft, y, qrLeft + codeSize, y + codeSize);
    y += codeSize + 12.0f;

    if (g_styleOpen) {
        const float panelHeight =
            static_cast<float>(StylePanelHeightDip(g_styleProfile));
        g_layout.stylePanel =
            D2D1::RectF(padding, y, width - padding, y + panelHeight);
        BuildStylePanel(g_layout.stylePanel);
        y += panelHeight + 12.0f;
    } else {
        g_layout.stylePanel = D2D1::RectF(0, 0, 0, 0);
        g_stylePanel.count = 0;
    }

    if (g_settings.showStatus) {
        g_layout.status = D2D1::RectF(padding, y, width - padding, y + kStatusHeightDip);
        g_layout.openFolder = D2D1::RectF(width - padding - 78.0f, y,
                                          width - padding, y + kStatusHeightDip);
        y += kStatusHeightDip + 14.0f;
    } else {
        g_layout.status = D2D1::RectF(0, 0, 0, 0);
        g_layout.openFolder = D2D1::RectF(0, 0, 0, 0);
        y += 14.0f;
    }

    g_layout.footer = D2D1::RectF(padding, y, width - padding, y + kFooterHeightDip);
    const float buttonTop = y + (kFooterHeightDip - kButtonHeightDip) / 2.0f;
    g_layout.copyButton =
        D2D1::RectF(width - padding - kCopyButtonWidthDip, buttonTop,
                    width - padding, buttonTop + kButtonHeightDip);
    g_layout.saveButton =
        D2D1::RectF(g_layout.copyButton.left - 8.0f - kSaveButtonWidthDip,
                    buttonTop, g_layout.copyButton.left - 8.0f,
                    buttonTop + kButtonHeightDip);
    g_layout.height = y + kFooterHeightDip + padding;
    ReleaseCardGradient();
}

void PositionEdit();

void ApplyLayoutToWindow() {
    if (!g_card) {
        return;
    }
    SetWindowPos(g_card, nullptr, 0, 0, ScaleDip(static_cast<int>(g_layout.width)),
                 ScaleDip(static_cast<int>(g_layout.height)),
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    PositionEdit();
}
// ---------------------------------------------------------------------------
// Painting helpers
// ---------------------------------------------------------------------------

void FillRound(const D2D1_RECT_F& rect, float radius, const Color& color) {
    g_brush->SetColor(ToD2D(color));
    g_renderTarget->FillRoundedRectangle(
        D2D1::RoundedRect(rect, radius, radius), g_brush);
}

void StrokeRound(const D2D1_RECT_F& rect, float radius, const Color& color,
                 float width = 1.0f) {
    g_brush->SetColor(ToD2D(color));
    g_renderTarget->DrawRoundedRectangle(
        D2D1::RoundedRect(rect, radius, radius), g_brush, width);
}

void DrawTextAt(const std::wstring& text, IDWriteTextFormat* format,
                const D2D1_RECT_F& rect, const Color& color,
                D2D1_DRAW_TEXT_OPTIONS options = D2D1_DRAW_TEXT_OPTIONS_CLIP) {
    if (!format || text.empty()) {
        return;
    }
    g_brush->SetColor(ToD2D(color));
    g_renderTarget->DrawText(text.c_str(), static_cast<UINT32>(text.size()),
                             format, rect, g_brush, options);
}

float MeasureText(const std::wstring& text, IDWriteTextFormat* format) {
    if (!format || text.empty()) {
        return 0.0f;
    }
    IDWriteTextLayout* layout = nullptr;
    if (FAILED(g_dwriteFactory->CreateTextLayout(
            text.c_str(), static_cast<UINT32>(text.size()), format, 1000.0f,
            100.0f, &layout)) ||
        !layout) {
        return 0.0f;
    }
    DWRITE_TEXT_METRICS metrics{};
    layout->GetMetrics(&metrics);
    layout->Release();
    return metrics.widthIncludingTrailingWhitespace;
}

std::wstring EccLabel(int ecc) {
    switch (ecc) {
        case 0:
            return L"L";
        case 2:
            return L"Q";
        case 3:
            return L"H";
        default:
            return L"M";
    }
}

// The button names the format it will write, or makes it obvious that a dialog
// comes next.
std::wstring SaveButtonLabel() {
    if (g_settings.askWhereToSave) {
        return L"Save...";
    }
    return std::wstring(L"Save ") + FormatLabel(g_settings.saveFormat);
}

std::wstring BuildStatusText(bool& warning) {
    warning = false;
    if (!g_statusText.empty() && GetTickCount() < g_statusUntil) {
        return g_statusText;
    }
    if (!g_qr.error.empty()) {
        warning = true;
        return g_qr.error;
    }
    if (g_qr.empty) {
        return L"Waiting for something to encode";
    }
    const ContentKind kind = DetectContentKind(NormalizeContent(g_content));
    std::wstring text = ContentKindLabel(kind);
    text += L"  \x00B7  ";
    text += std::to_wstring(g_qr.textLength);
    text += L" chars  \x00B7  QR v";
    text += std::to_wstring(g_qr.version);
    text += L"  \x00B7  ECC ";
    text += EccLabel(g_qr.ecc);
    if (CodeColorsAreLowContrast(ResolveCodeColors())) {
        text += L"  \x00B7  Low contrast";
        warning = true;
    }
    if (LogoActive() && (g_logo.failed || g_logo.tooLarge)) {
        // Saying so beats quietly drawing a code without the logo that was
        // asked for, and a picture that is merely oversized gets its own words
        // rather than being called unreadable.
        text += g_logo.tooLarge ? L"  \x00B7  Logo is too big"
                                : L"  \x00B7  Logo could not be read";
        warning = true;
    }
    return text;
}

void DrawCloseGlyph(const D2D1_RECT_F& rect, const Color& color) {
    const float inset = 8.0f;
    g_brush->SetColor(ToD2D(color));
    g_renderTarget->DrawLine(D2D1::Point2F(rect.left + inset, rect.top + inset),
                             D2D1::Point2F(rect.right - inset,
                                           rect.bottom - inset),
                             g_brush, 1.4f);
    g_renderTarget->DrawLine(D2D1::Point2F(rect.right - inset, rect.top + inset),
                             D2D1::Point2F(rect.left + inset,
                                           rect.bottom - inset),
                             g_brush, 1.4f);
}

void DrawClearFieldGlyph(const D2D1_RECT_F& rect, const Color& color) {
    const float centerX = (rect.left + rect.right) / 2.0f;
    const float centerY = (rect.top + rect.bottom) / 2.0f;
    const float arm = 4.2f;
    g_brush->SetColor(ToD2D(color));
    g_renderTarget->DrawLine(D2D1::Point2F(centerX - arm, centerY - arm),
                             D2D1::Point2F(centerX + arm, centerY + arm),
                             g_brush, 1.4f);
    g_renderTarget->DrawLine(D2D1::Point2F(centerX + arm, centerY - arm),
                             D2D1::Point2F(centerX - arm, centerY + arm),
                             g_brush, 1.4f);
}

void DrawPasteFieldGlyph(const D2D1_RECT_F& rect, const Color& color) {
    const float left = rect.left + 7.5f;
    const float right = rect.right - 7.5f;
    const float top = rect.top + 9.0f;
    const float bottom = rect.bottom - 7.5f;
    g_brush->SetColor(ToD2D(color));
    g_renderTarget->DrawRoundedRectangle(
        D2D1::RoundedRect(D2D1::RectF(left, top, right, bottom), 2.0f, 2.0f),
        g_brush, 1.2f);
    g_renderTarget->FillRoundedRectangle(
        D2D1::RoundedRect(
            D2D1::RectF(left + 2.5f, top - 2.2f, right - 2.5f, top + 2.2f), 1.2f,
            1.2f),
        g_brush);
}

// The two buttons in the field share one look: no frame until the pointer is
// over them, so the field stays quiet when it is not being used.
void DrawFieldButton(const D2D1_RECT_F& rect, HotZone zone, bool paste) {
    const bool hovered = g_hover == zone;
    if (hovered) {
        FillRound(rect, 6.0f, g_pressed == zone ? g_theme.pressed : g_theme.hover);
    }
    const Color color = hovered ? g_theme.text : g_theme.textFaint;
    if (paste) {
        DrawPasteFieldGlyph(rect, color);
    } else {
        DrawClearFieldGlyph(rect, color);
    }
}

void DrawBrandMark(const D2D1_RECT_F& rect) {
    FillRound(rect, 6.0f, g_theme.accent);
    const float inset = 4.0f;
    const float module = (rect.right - rect.left - inset * 2.0f) / 7.0f;
    g_brush->SetColor(ToD2D(g_theme.onAccent));
    auto block = [&](int column, int row, int width, int height) {
        const D2D1_RECT_F cell = D2D1::RectF(
            rect.left + inset + column * module,
            rect.top + inset + row * module,
            rect.left + inset + (column + width) * module,
            rect.top + inset + (row + height) * module);
        g_renderTarget->FillRectangle(cell, g_brush);
    };
    block(0, 0, 3, 3);
    block(4, 0, 3, 3);
    block(0, 4, 3, 3);
    block(4, 4, 2, 2);
    block(4, 6, 1, 1);
    block(6, 4, 1, 1);
}

void DrawButton(const D2D1_RECT_F& rect, const std::wstring& label,
                bool primary, bool enabled, HotZone zone) {
    const bool hovered = g_hover == zone && enabled;
    const bool pressed = g_pressed == zone && enabled;
    Color fill = primary ? g_theme.accent : g_theme.well;
    if (!enabled) {
        fill = WithAlpha(primary ? g_theme.accent : g_theme.well, 0.35f);
    } else if (pressed) {
        fill = primary ? Mix(g_theme.accent, kBlack, 0.14f) : g_theme.pressed;
    } else if (hovered) {
        fill = primary ? Mix(g_theme.accent, kWhite, 0.12f) : g_theme.hover;
    }
    FillRound(rect, 8.0f, fill);
    if (primary) {
        StrokeRound(rect, 8.0f, WithAlpha(kWhite, hovered ? 0.26f : 0.16f));
    } else {
        StrokeRound(rect, 8.0f, g_theme.wellEdge);
    }
    Color textColor = primary ? g_theme.onAccent : g_theme.text;
    if (!enabled) {
        textColor = WithAlpha(textColor, 0.45f);
    }
    DrawTextAt(label, g_formats.button,
               D2D1::RectF(rect.left, rect.top, rect.right, rect.bottom),
               textColor, D2D1_DRAW_TEXT_OPTIONS_NONE);
}

// ---------------------------------------------------------------------------
// Style panel
// ---------------------------------------------------------------------------

uint32_t RgbValueOf(const Color& color) {
    return (static_cast<uint32_t>(Clamp01(color.r) * 255.0f + 0.5f) << 16) |
           (static_cast<uint32_t>(Clamp01(color.g) * 255.0f + 0.5f) << 8) |
           static_cast<uint32_t>(Clamp01(color.b) * 255.0f + 0.5f);
}

bool StyleChipSelected(const StyleChip& chip) {
    switch (chip.control) {
        case kChipShape:
            return g_settings.moduleShape == chip.value;
        case kChipFinder:
            return g_settings.finderStyle == chip.value;
        case kChipPalette:
            return g_settings.colorStyle == chip.value;
        case kChipPreset:
            return g_settings.colorStyle == chip.value;
        case kChipGradient:
            return g_settings.gradient == chip.value;
        case kChipFormat:
            return g_settings.saveFormat == chip.value;
        case kChipExport:
            return g_settings.exportSize == chip.value;
        case kChipTransparent:
            return g_settings.transparentBackground;
        default:
            return false;
    }
}

std::wstring StyleChipLabel(const StyleChip& chip) {
    switch (chip.control) {
        case kChipShape:
            return chip.value == kShapeRounded ? L"Rounded"
                   : chip.value == kShapeDots ? L"Dots"
                                              : L"Square";
        case kChipFinder:
            return chip.value == kFinderRounded ? L"Rounded"
                   : chip.value == kFinderCircle ? L"Circle"
                                                 : L"Square";
        case kChipPalette:
            return chip.value == kStyleInverted ? L"Inverted"
                   : chip.value == kStyleAccent ? L"Accent"
                   : chip.value == kStyleCustom ? L"Custom"
                                                : L"Classic";
        case kChipPreset:
            return chip.value == kStyleMidnight ? L"Midnight"
                   : chip.value == kStyleForest ? L"Forest"
                   : chip.value == kStyleSand   ? L"Sand"
                                                : L"Grape";
        case kChipGradient:
            return chip.value == kGradientVertical     ? L"Down"
                   : chip.value == kGradientHorizontal ? L"Across"
                   : chip.value == kGradientDiagonal   ? L"Diag"
                                                       : L"Off";
        case kChipFormat:
            return FormatLabel(chip.value);
        case kChipExport:
            return std::to_wstring(chip.value);
        default:
            return L"Transparent";
    }
}

void DrawChip(const StyleChip& chip, const std::wstring& label, bool selected) {
    Color fill = selected ? WithAlpha(g_theme.accent, g_theme.dark ? 0.32f : 0.16f)
                          : WithAlpha(g_theme.text, 0.05f);
    if (g_pressedChip == &chip) {
        fill = selected ? WithAlpha(g_theme.accent, 0.45f) : g_theme.pressed;
    } else if (g_hoverChip == &chip) {
        fill = selected ? WithAlpha(g_theme.accent, 0.40f) : g_theme.hover;
    }
    FillRound(chip.rect, 6.0f, fill);
    if (selected) {
        StrokeRound(chip.rect, 6.0f, WithAlpha(g_theme.accent, 0.85f));
    }
    DrawTextAt(label, g_formats.chip, chip.rect, selected ? g_theme.chipText : g_theme.text,
               D2D1_DRAW_TEXT_OPTIONS_NONE);
}

void DrawColorChip(const StyleChip& chip, const std::wstring& label,
                   const Color& swatch) {
    Color fill = swatch;
    if (g_pressedChip == &chip) {
        fill = Mix(swatch, kBlack, 0.20f);
    } else if (g_hoverChip == &chip) {
        fill = Mix(swatch, kWhite, 0.18f);
    }
    FillRound(chip.rect, 6.0f, fill);
    StrokeRound(chip.rect, 6.0f,
                g_hoverChip == &chip ? WithAlpha(g_theme.accent, 0.9f)
                                     : WithAlpha(kBlack, 0.22f));
    DrawTextAt(label, g_formats.chip, chip.rect, OnColor(fill),
               D2D1_DRAW_TEXT_OPTIONS_NONE);
}

// A preset chip shows the pair it sets: the paper as the fill and the ink as
// the label, so the row reads like a strip of swatches.
void DrawPresetChip(const StyleChip& chip, const std::wstring& label) {
    Color ink{};
    Color paper{};
    if (!PresetStyleColors(chip.value, ink, paper)) {
        DrawChip(chip, label, StyleChipSelected(chip));
        return;
    }
    Color fill = paper;
    if (g_pressedChip == &chip) {
        fill = Mix(paper, kBlack, 0.12f);
    } else if (g_hoverChip == &chip) {
        fill = Mix(paper, kWhite, 0.45f);
    }
    FillRound(chip.rect, 6.0f, fill);
    StrokeRound(chip.rect, 6.0f,
                StyleChipSelected(chip) ? WithAlpha(g_theme.accent, 0.9f)
                                        : WithAlpha(kBlack, 0.22f));
    DrawTextAt(label, g_formats.chip, chip.rect, ink,
               D2D1_DRAW_TEXT_OPTIONS_NONE);
}

void DrawStylePanel() {
    if (!g_styleOpen || g_stylePanel.count == 0) {
        return;
    }
    FillRound(g_stylePanel.box, 10.0f, g_theme.well);
    StrokeRound(g_stylePanel.box, 10.0f, g_theme.wellEdge);
    const CodeColors colors = ResolveCodeColors();
    for (int i = 0; i < g_stylePanel.count; i++) {
        const StyleRow& row = g_stylePanel.rows[i];
        const D2D1_RECT_F labelRect = D2D1::RectF(
            g_stylePanel.box.left + kStylePanelPadDip, row.top,
            g_stylePanel.box.left + kStylePanelPadDip + kStyleLabelWidthDip,
            row.top + StyleRowHeight());
        DrawTextAt(row.label, g_formats.hint, labelRect, g_theme.textFaint,
                   D2D1_DRAW_TEXT_OPTIONS_NONE);
        for (int c = 0; c < row.count; c++) {
            const StyleChip& chip = row.chips[c];
            switch (chip.control) {
                case kChipInk:
                    DrawColorChip(chip, L"Ink", colors.foreground);
                    break;
                case kChipPaper:
                    DrawColorChip(chip, L"Paper", colors.background);
                    break;
                case kChipFinderInk:
                    DrawColorChip(chip,
                                  colors.hasFinder ? L"Finder" : L"Auto",
                                  colors.hasFinder ? colors.finder
                                                   : colors.foreground);
                    break;
                case kChipGradientEnd:
                    DrawColorChip(chip, L"Fade", colors.gradientEnd);
                    break;
                case kChipPreset:
                    DrawPresetChip(chip, StyleChipLabel(chip));
                    break;
                default:
                    DrawChip(chip, StyleChipLabel(chip),
                             StyleChipSelected(chip));
                    break;
            }
        }
    }
}

// Three sliders: the button that opens and closes the style panel.
void DrawTuneGlyph(const D2D1_RECT_F& rect) {
    if (g_styleOpen) {
        FillRound(rect, 6.0f,
                  WithAlpha(g_theme.accent, g_theme.dark ? 0.28f : 0.16f));
    } else if (g_hover == kZoneTune) {
        FillRound(rect, 6.0f, g_theme.hover);
    }
    g_brush->SetColor(ToD2D(g_styleOpen ? g_theme.accent : g_theme.textMuted));
    const float centerX = (rect.left + rect.right) / 2.0f;
    for (int i = 0; i < 3; i++) {
        const float y = rect.top + 9.0f + i * 4.0f;
        g_renderTarget->DrawLine(D2D1::Point2F(rect.left + 7.0f, y),
                                 D2D1::Point2F(rect.right - 7.0f, y), g_brush,
                                 1.2f);
        const float knobX = i == 0 ? centerX - 3.0f
                            : i == 1 ? centerX + 3.0f
                                     : centerX - 5.0f;
        g_renderTarget->FillEllipse(
            D2D1::Ellipse(D2D1::Point2F(knobX, y), 2.2f, 2.2f), g_brush);
    }
}

// One finder pattern in device pixels, drawn the same way the exported file
// draws it: a ring and a center in the chosen style.
void DrawFinderShape(int leftPixel, int topPixel, float moduleDip,
                     const Color& ink) {
    const float left = PixelsToDip(leftPixel);
    const float top = PixelsToDip(topPixel);
    const float span = moduleDip * 7.0f;
    const D2D1_POINT_2F center =
        D2D1::Point2F(left + span / 2.0f, top + span / 2.0f);
    const D2D1_RECT_F outer =
        D2D1::RectF(left + moduleDip * 0.5f, top + moduleDip * 0.5f,
                    left + span - moduleDip * 0.5f,
                    top + span - moduleDip * 0.5f);
    const D2D1_RECT_F inner =
        D2D1::RectF(left + moduleDip * 2.0f, top + moduleDip * 2.0f,
                    left + moduleDip * 5.0f, top + moduleDip * 5.0f);
    g_brush->SetColor(ToD2D(ink));
    if (g_settings.finderStyle == kFinderCircle) {
        g_renderTarget->DrawEllipse(
            D2D1::Ellipse(center, moduleDip * 3.0f, moduleDip * 3.0f), g_brush,
            moduleDip);
        g_renderTarget->FillEllipse(
            D2D1::Ellipse(center, moduleDip * 1.5f, moduleDip * 1.5f), g_brush);
    } else if (g_settings.finderStyle == kFinderRounded) {
        g_renderTarget->DrawRoundedRectangle(
            D2D1::RoundedRect(outer, moduleDip * 1.6f, moduleDip * 1.6f),
            g_brush, moduleDip);
        g_renderTarget->FillRoundedRectangle(
            D2D1::RoundedRect(inner, moduleDip * 0.9f, moduleDip * 0.9f),
            g_brush);
    } else {
        g_renderTarget->DrawRectangle(outer, g_brush, moduleDip);
        g_renderTarget->FillRectangle(inner, g_brush);
    }
}

void DrawQrPanel(const D2D1_RECT_F& panel) {
    const CodeColors colors = ResolveCodeColors();
    const float radius = 8.0f;
    if (g_qr.ok) {
        // A soft edge below the plate lifts it off the card.
        FillRound(D2D1::RectF(panel.left, panel.top + 3.0f, panel.right,
                              panel.bottom + 3.0f),
                  radius + 1.0f,
                  WithAlpha(kBlack, g_theme.dark ? 0.30f : 0.10f));
        FillRound(panel, radius, colors.background);
        if (g_settings.copyOnClick && g_hover == kZoneQr) {
            StrokeRound(D2D1::RectF(panel.left - 3.0f, panel.top - 3.0f,
                                    panel.right + 3.0f, panel.bottom + 3.0f),
                        radius + 3.0f, WithAlpha(g_theme.accent, 0.75f),
                        1.5f);
        } else {
            StrokeRound(panel, radius, WithAlpha(kBlack, 0.06f));
        }

        const int panelWidthPx = static_cast<int>(
            std::lround(ScaleDipF(panel.right - panel.left)));
        const int panelHeightPx = static_cast<int>(
            std::lround(ScaleDipF(panel.bottom - panel.top)));
        const int modules = g_qr.size + g_settings.quietZone * 2;
        if (modules <= 0) {
            return;
        }
        const int modulePx = std::max(1, std::min(panelWidthPx, panelHeightPx) /
                                             modules);
        const int codePx = modulePx * modules;
        const int originX = static_cast<int>(std::lround(ScaleDipF(panel.left))) +
                            (panelWidthPx - codePx) / 2;
        const int originY = static_cast<int>(std::lround(ScaleDipF(panel.top))) +
                                                       (panelHeightPx - codePx) / 2;
        const float moduleDip = PixelsToDip(modulePx);
        const float radiusDip = moduleDip * 0.30f;

        // On a card squeezed by a short display a dense code can need more
        // room than the plate has, so everything drawn here stays inside it.
        g_renderTarget->PushAxisAlignedClip(panel, D2D1_ANTIALIAS_MODE_ALIASED);
        for (int my = 0; my < g_qr.size; my++) {
            for (int mx = 0; mx < g_qr.size; mx++) {
                if (!g_qr.modules[static_cast<size_t>(my) * g_qr.size + mx] ||
                    InFinderBlock(mx, my, g_qr.size)) {
                    continue;
                }
                const int px = originX + (g_settings.quietZone + mx) * modulePx;
                const int py = originY + (g_settings.quietZone + my) * modulePx;
                const D2D1_RECT_F rect =
                    D2D1::RectF(PixelsToDip(px), PixelsToDip(py),
                                PixelsToDip(px + modulePx),
                                PixelsToDip(py + modulePx));
                g_brush->SetColor(
                    ToD2D(ModuleInk(colors, mx, my, g_qr.size)));
                if (g_settings.moduleShape == kShapeDots) {
                    const float centerX = (rect.left + rect.right) / 2.0f;
                    const float centerY = (rect.top + rect.bottom) / 2.0f;
                    const float dot = moduleDip * 0.42f;
                    g_renderTarget->FillEllipse(
                        D2D1::Ellipse(D2D1::Point2F(centerX, centerY), dot, dot),
                        g_brush);
                } else if (g_settings.moduleShape == kShapeRounded &&
                           !(mx > 0 && g_qr.modules[static_cast<size_t>(my) * g_qr.size + mx - 1] &&
                             mx + 1 < g_qr.size &&
                             g_qr.modules[static_cast<size_t>(my) * g_qr.size + mx + 1] &&
                             my > 0 &&
                             g_qr.modules[static_cast<size_t>(my - 1) * g_qr.size + mx] &&
                             my + 1 < g_qr.size &&
                             g_qr.modules[static_cast<size_t>(my + 1) * g_qr.size + mx])) {
                    g_renderTarget->FillRoundedRectangle(
                        D2D1::RoundedRect(rect, radiusDip, radiusDip), g_brush);
                } else {
                    g_renderTarget->FillRectangle(rect, g_brush);
                }
            }
        }

        // The three corner squares follow the finder setting, not the module
        // shape, so a code can mix rounded modules with square finders.
        const FinderLayout finders = FindersFor(g_qr.size);
        for (const FinderBlock& block : finders.blocks) {
            const Color ink =
                colors.hasFinder ? colors.finder
                                 : ModuleInk(colors, block.x + 3, block.y + 3,
                                             g_qr.size);
            DrawFinderShape(
                originX + (g_settings.quietZone + block.x) * modulePx,
                originY + (g_settings.quietZone + block.y) * modulePx,
                moduleDip, ink);
        }

        // A logo sits in a clean hole in the middle, and only once the file it
        // names has actually been read.
        if (LogoActive() && g_logo.loaded && EnsureLogoBitmap()) {
            const float codeDip = PixelsToDip(codePx);
            const float centerX = PixelsToDip(originX) + codeDip / 2.0f;
            const float centerY = PixelsToDip(originY) + codeDip / 2.0f;
            const float logoDip =
                codeDip * static_cast<float>(std::clamp(g_settings.logoPercent,
                                                         8, 30)) /
                100.0f;
            const float padDip = PixelsToDip(modulePx) * 0.75f;
            const float hole = logoDip / 2.0f + padDip;
            FillRound(D2D1::RectF(centerX - hole, centerY - hole,
                                  centerX + hole, centerY + hole),
                      padDip, colors.background);
            // Same fit as the raster and the SVG: the picture keeps its own
            // proportions inside the square the setting describes.
            const float aspect = static_cast<float>(g_logo.width) /
                                 static_cast<float>(g_logo.height);
            const float logoW = aspect >= 1.0f ? logoDip : logoDip * aspect;
            const float logoH = aspect >= 1.0f ? logoDip / aspect : logoDip;
            g_renderTarget->DrawBitmap(
                g_logoBitmap,
                D2D1::RectF(centerX - logoW / 2.0f, centerY - logoH / 2.0f,
                            centerX + logoW / 2.0f, centerY + logoH / 2.0f),
                1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
        }
        g_renderTarget->PopAxisAlignedClip();
        return;
    }

    FillRound(panel, radius, g_theme.well);
    StrokeRound(panel, radius, g_theme.wellEdge);
    const bool error = !g_qr.error.empty();
    const std::wstring title = error ? L"Too much text" : g_emptyTitle;
    const std::wstring detail = error ? g_qr.error : g_emptyBody;
    const D2D1_RECT_F titleRect =
        D2D1::RectF(panel.left + 24.0f, panel.top + 54.0f, panel.right - 24.0f,
                    panel.top + 82.0f);
    const D2D1_RECT_F detailRect =
        D2D1::RectF(panel.left + 28.0f, panel.top + 88.0f, panel.right - 28.0f,
                    panel.bottom - 40.0f);
    DrawTextAt(title, g_formats.emptyTitle, titleRect,
               error ? g_theme.warning : g_theme.text,
               D2D1_DRAW_TEXT_OPTIONS_NONE);
    DrawTextAt(detail, g_formats.emptyBody, detailRect, g_theme.textMuted,
               D2D1_DRAW_TEXT_OPTIONS_NONE);
}

// The footer hints live in the strip left of the Save and Copy buttons. The
// three reminders are wider than that strip on one line, so they are laid out
// as two short lines that fit instead of being cut off mid-word.
void DrawFooterHints(const D2D1_RECT_F& rect) {
    static constexpr PCWSTR kLines[] = {
        L"Esc close  \x00B7  Ctrl+S save",
        L"Ctrl+Shift+C copy",
    };
    const float lineHeight = 15.0f;
    const float total = lineHeight * ARRAYSIZE(kLines);
    const float top =
        rect.top + std::max(0.0f, (rect.bottom - rect.top - total) / 2.0f);
    for (size_t i = 0; i < ARRAYSIZE(kLines); i++) {
        const float lineTop = top + static_cast<float>(i) * lineHeight;
        DrawTextAt(kLines[i], g_formats.hint,
                   D2D1::RectF(rect.left, lineTop, rect.right,
                               lineTop + lineHeight),
                   g_theme.textFaint);
    }
}

void PaintCard(HWND window) {
    PAINTSTRUCT paint;
    BeginPaint(window, &paint);
    if (!EnsureRenderTarget(window)) {
        EndPaint(window, &paint);
        return;
    }

    g_renderTarget->BeginDraw();
    g_renderTarget->Clear(ToD2D(g_theme.cardBottom));

    // Card surface: a soft wash inside the rounded window, a hairline edge, and
    // a light line along the top so it reads like a shell flyout.
    const D2D1_RECT_F surface =
        D2D1::RectF(0.0f, 0.0f, g_layout.width, g_layout.height);
    const float radius = static_cast<float>(kCardRadiusDip);
    if (EnsureCardGradient()) {
        g_renderTarget->FillRoundedRectangle(
            D2D1::RoundedRect(surface, radius, radius), g_cardGradient);
    } else {
        FillRound(surface, radius, g_theme.card);
    }
    StrokeRound(
        D2D1::RectF(0.5f, 0.5f, g_layout.width - 0.5f, g_layout.height - 0.5f),
        radius, g_theme.cardEdge);
    g_brush->SetColor(ToD2D(g_theme.highlight));
    g_renderTarget->DrawLine(D2D1::Point2F(radius, 1.5f),
                             D2D1::Point2F(g_layout.width - radius, 1.5f),
                             g_brush, 1.0f);

    // Header: accent mark, title and the content kind chip.
    const D2D1_RECT_F mark =
        D2D1::RectF(g_layout.header.left, g_layout.header.top + 3.0f,
                    g_layout.header.left + 20.0f, g_layout.header.top + 23.0f);
    DrawBrandMark(mark);
    const float titleLeft = mark.right + 8.0f;
    DrawTextAt(L"QR Code", g_formats.title,
               D2D1::RectF(titleLeft, g_layout.header.top, g_layout.header.right,
                           g_layout.header.bottom),
               g_theme.text);
    const ContentKind kind = DetectContentKind(NormalizeContent(g_content));
    if (kind != kContentEmpty) {
        const std::wstring chip = ContentKindLabel(kind);
        const float chipWidth = MeasureText(chip, g_formats.chip) + 16.0f;
        const float titleWidth = MeasureText(L"QR Code", g_formats.title);
        const D2D1_RECT_F chipRect =
            D2D1::RectF(titleLeft + titleWidth + 10.0f,
                        g_layout.header.top + 4.0f,
                        titleLeft + titleWidth + 10.0f + chipWidth,
                        g_layout.header.top + 22.0f);
        FillRound(chipRect, 8.0f, g_theme.chipBackground);
        DrawTextAt(chip, g_formats.chip, chipRect, g_theme.chipText,
                   D2D1_DRAW_TEXT_OPTIONS_NONE);
    }

    if (g_hover == kZoneClose) {
        FillRound(g_layout.closeButton, 6.0f, g_theme.hover);
    }
    DrawCloseGlyph(g_layout.closeButton, g_theme.textMuted);
    DrawTuneGlyph(g_layout.tuneButton);

    // Field well. The real EDIT child sits inside it, and the ring follows the
    // keyboard focus so it is obvious where typing goes.
    FillRound(g_layout.field, 8.0f, g_theme.well);
    if (g_editFocused) {
        StrokeRound(g_layout.field, 8.0f, WithAlpha(g_theme.accent, 0.85f),
                    1.5f);
    } else {
        StrokeRound(g_layout.field, 8.0f, g_theme.wellEdge);
    }
    DrawFieldButton(g_layout.pasteButton, kZonePaste, true);
    DrawFieldButton(g_layout.clearButton, kZoneClear, false);

    // QR panel.
    DrawQrPanel(g_layout.qrPanel);
    DrawStylePanel();

    // Status line.
    if (g_settings.showStatus) {
        bool warning = false;
        const std::wstring status = BuildStatusText(warning);
        D2D1_RECT_F statusRect = g_layout.status;
        const float dotY =
            (g_layout.status.top + g_layout.status.bottom) / 2.0f;
        g_brush->SetColor(
            ToD2D(warning ? g_theme.warning : WithAlpha(g_theme.accent, 0.9f)));
        g_renderTarget->FillEllipse(
            D2D1::Ellipse(D2D1::Point2F(g_layout.status.left + 2.5f, dotY),
                          2.5f, 2.5f),
            g_brush);
        statusRect.left += 12.0f;
        g_hasOpenFolder = !g_lastSavedPath.empty();
        if (g_hasOpenFolder) {
            statusRect.right = g_layout.openFolder.left - 10.0f;
            g_formats.status->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
            DrawTextAt(L"Open folder", g_formats.status, g_layout.openFolder,
                       g_hover == kZoneStatus ? g_theme.accent
                                              : g_theme.textMuted,
                       D2D1_DRAW_TEXT_OPTIONS_NONE);
            g_formats.status->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        }
        DrawTextAt(status, g_formats.status, statusRect,
                   warning ? g_theme.warning : g_theme.textMuted);
    } else {
        g_hasOpenFolder = false;
    }

    // Footer.
    if (g_settings.showHints) {
        DrawFooterHints(D2D1::RectF(g_layout.footer.left, g_layout.footer.top,
                                    g_layout.saveButton.left - 10.0f,
                                    g_layout.footer.bottom));
    }
    DrawButton(g_layout.saveButton, SaveButtonLabel(), false, g_qr.ok,
               kZoneSave);
    DrawButton(g_layout.copyButton, L"Copy", true, g_qr.ok, kZoneCopy);

    const HRESULT result = g_renderTarget->EndDraw();
    if (result == static_cast<HRESULT>(D2DERR_RECREATE_TARGET)) {
        SafeRelease(g_renderTarget);
        SafeRelease(g_brush);
        SafeRelease(g_logoBitmap);
        g_logoBitmapPath.clear();
        ReleaseCardGradient();
    }
    EndPaint(window, &paint);
}

HotZone HitTest(POINT client) {
    const D2D1_POINT_2F point =
        D2D1::Point2F(PixelsToDip(client.x), PixelsToDip(client.y));
    auto inside = [&](const D2D1_RECT_F& rect) {
        return point.x >= rect.left && point.x <= rect.right &&
               point.y >= rect.top && point.y <= rect.bottom;
    };
    if (inside(g_layout.closeButton)) {
        return kZoneClose;
    }
    if (inside(g_layout.tuneButton)) {
        return kZoneTune;
    }
    if (g_styleOpen && inside(g_layout.stylePanel)) {
        return kZoneStyle;
    }
    if (inside(g_layout.copyButton)) {
        return kZoneCopy;
    }
    if (inside(g_layout.saveButton)) {
        return kZoneSave;
    }
    if (inside(g_layout.qrPanel)) {
        return kZoneQr;
    }
    // The field's own buttons sit on top of the field, so they are asked first.
    if (inside(g_layout.clearButton)) {
        return kZoneClear;
    }
    if (inside(g_layout.pasteButton)) {
        return kZonePaste;
    }
    if (inside(g_layout.field)) {
        return kZoneEdit;
    }
    if (g_settings.showStatus && g_hasOpenFolder &&
        inside(g_layout.openFolder)) {
        return kZoneStatus;
    }
    return kZoneNone;
}

StyleChip* StyleChipAt(POINT client) {
    if (!g_styleOpen) {
        return nullptr;
    }
    const D2D1_POINT_2F point =
        D2D1::Point2F(PixelsToDip(client.x), PixelsToDip(client.y));
    for (int i = 0; i < g_stylePanel.count; i++) {
        StyleRow& row = g_stylePanel.rows[i];
        for (int c = 0; c < row.count; c++) {
            StyleChip& chip = row.chips[c];
            if (point.x >= chip.rect.left && point.x <= chip.rect.right &&
                point.y >= chip.rect.top && point.y <= chip.rect.bottom) {
                return &chip;
            }
        }
    }
    return nullptr;
}

// ---------------------------------------------------------------------------
// Window, tray and interaction
// ---------------------------------------------------------------------------

constexpr int kEditId = 1;
constexpr DWORD kDwmUseImmersiveDarkMode = 20;
constexpr DWORD kDwmWindowCornerPreference = 33;

HINSTANCE g_instance = nullptr;
HANDLE g_readyEvent = nullptr;
HANDLE g_uiThread = nullptr;
HANDLE g_toolModProcessMutex = nullptr;
bool g_isToolModProcessLauncher = false;

bool g_registeredHotkey = false;
bool g_suppressEditChange = false;
bool g_trackingMouse = false;

int g_targetX = 0;
int g_targetY = 0;
int g_animFromY = 0;
int g_animToY = 0;
int g_animFromAlpha = 255;
int g_animToAlpha = 255;
DWORD g_animStart = 0;
HWND g_previousForeground = nullptr;

// The card slides and fades in, and does the same in reverse when it closes.
enum AnimPhase {
    kAnimNone = 0,
    kAnimOpening,
    kAnimClosing,
};

AnimPhase g_animPhase = kAnimNone;
BYTE g_windowAlpha = 255;
int g_clipboardRetries = 0;
DWORD g_ignoreFocusLossUntil = 0;

struct TrayState {
    HICON icon = nullptr;
    bool added = false;
};

TrayState g_tray;
UINT g_taskbarCreatedMessage = 0;

void HideCard();

COLORREF ToColorRef(const Color& color) {
    return RGB(static_cast<int>(Clamp01(color.r) * 255.0f + 0.5f),
               static_cast<int>(Clamp01(color.g) * 255.0f + 0.5f),
               static_cast<int>(Clamp01(color.b) * 255.0f + 0.5f));
}

BYTE TargetWindowAlpha() {
    return static_cast<BYTE>(
        MulDiv(255, std::clamp(g_settings.opacity, 40, 100), 100));
}

// The card is a layered window so the opacity setting and the fade can both
// work without touching the Direct2D surface.
void SetCardAlpha(BYTE alpha) {
    if (!g_card || alpha == g_windowAlpha) {
        return;
    }
    SetLayeredWindowAttributes(g_card, 0, alpha, LWA_ALPHA);
    g_windowAlpha = alpha;
}

HICON CreateTrayIcon() {
    const int size = 32;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = size;
    info.bmiHeader.biHeight = -size;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HDC dc = CreateCompatibleDC(screen);
    HBITMAP color = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!color || !bits) {
        if (color) {
            DeleteObject(color);
        }
        DeleteDC(dc);
        ReleaseDC(nullptr, screen);
        return nullptr;
    }
    ZeroMemory(bits, static_cast<size_t>(size) * size * 4);

    HGDIOBJ oldBitmap = SelectObject(dc, color);
    HBRUSH accentBrush = CreateSolidBrush(ToColorRef(g_accent));
    HBRUSH inkBrush = CreateSolidBrush(ToColorRef(OnColor(g_accent)));
    HPEN pen = CreatePen(PS_NULL, 0, 0);
    HGDIOBJ oldBrush = SelectObject(dc, accentBrush);
    HGDIOBJ oldPen = SelectObject(dc, pen);

    // A rounded tile with a QR glyph made of three finder patterns and a few
    // modules. Crude on purpose: it is 32 pixels.
    RoundRect(dc, 0, 0, size, size, 9, 9);
    auto fill = [&](HBRUSH brush, int x, int y, int extent) {
        RECT rect{x, y, x + extent, y + extent};
        FillRect(dc, &rect, brush);
    };
    fill(inkBrush, 5, 5, 7);
    fill(inkBrush, 20, 5, 7);
    fill(inkBrush, 5, 20, 7);
    fill(accentBrush, 6, 6, 5);
    fill(accentBrush, 21, 6, 5);
    fill(accentBrush, 6, 21, 5);
    fill(inkBrush, 7, 7, 3);
    fill(inkBrush, 22, 7, 3);
    fill(inkBrush, 7, 22, 3);
    fill(inkBrush, 20, 20, 2);
    fill(inkBrush, 23, 21, 2);
    fill(inkBrush, 20, 24, 2);
    fill(inkBrush, 24, 23, 2);

    // GDI leaves the alpha channel alone, so mark the rounded tile opaque. The
    // glyph is drawn inside it and can use any color, black included.
    auto insideTile = [&](float x, float y) {
        const float radius = 4.5f;
        const float nearestX = std::clamp(x, radius, size - radius);
        const float nearestY = std::clamp(y, radius, size - radius);
        const float dx = x - nearestX;
        const float dy = y - nearestY;
        return dx * dx + dy * dy <= radius * radius;
    };
    auto* pixels = static_cast<uint8_t*>(bits);
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            if (insideTile(x + 0.5f, y + 0.5f)) {
                pixels[(y * size + x) * 4 + 3] = 255;
            }
        }
    }

    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(accentBrush);
    DeleteObject(inkBrush);
    DeleteObject(pen);

    std::vector<uint8_t> maskBits(
        static_cast<size_t>((size + 15) / 16 * 2) * size, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, maskBits.data());

    ICONINFO iconInfo{};
    iconInfo.fIcon = TRUE;
    iconInfo.hbmMask = mask;
    iconInfo.hbmColor = color;
    HICON icon = CreateIconIndirect(&iconInfo);

    SelectObject(dc, oldBitmap);
    DeleteObject(mask);
    DeleteObject(color);
    DeleteDC(dc);
    ReleaseDC(nullptr, screen);
    return icon;
}

void TrayAdd() {
    if (!g_card || g_tray.added) {
        return;
    }
    if (!g_tray.icon) {
        g_tray.icon = CreateTrayIcon();
    }
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_card;
    data.uID = kTrayIconId;
    data.uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP | NIF_SHOWTIP;
    data.uCallbackMessage = kTrayCallbackMessage;
    data.hIcon = g_tray.icon;
    const std::wstring tip = L"QR Code Generator  " + g_settings.hotkeyText;
    wcsncpy_s(data.szTip, ARRAYSIZE(data.szTip), tip.c_str(), _TRUNCATE);
    if (Shell_NotifyIconW(NIM_ADD, &data)) {
        data.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &data);
        g_tray.added = true;
    }
}

void TrayRemove() {
    if (!g_tray.added) {
        return;
    }
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_card;
    data.uID = kTrayIconId;
    Shell_NotifyIconW(NIM_DELETE, &data);
    g_tray.added = false;
}

void TrayRefresh() {
    if (!g_settings.showTrayIcon) {
        TrayRemove();
        return;
    }
    // The icon can be dropped when the accent changes, so put it back before
    // the shell is told about it again.
    if (!g_tray.icon) {
        g_tray.icon = CreateTrayIcon();
    }
    if (!g_tray.added) {
        TrayAdd();
        return;
    }
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_card;
    data.uID = kTrayIconId;
    data.uFlags = NIF_TIP | NIF_ICON;
    data.hIcon = g_tray.icon;
    const std::wstring tip = L"QR Code Generator  " + g_settings.hotkeyText;
    wcsncpy_s(data.szTip, ARRAYSIZE(data.szTip), tip.c_str(), _TRUNCATE);
    Shell_NotifyIconW(NIM_MODIFY, &data);
}

void ShowBalloon(PCWSTR title, PCWSTR text) {
    if (!g_tray.added) {
        return;
    }
    NOTIFYICONDATAW data{};
    data.cbSize = sizeof(data);
    data.hWnd = g_card;
    data.uID = kTrayIconId;
    data.uFlags = NIF_INFO;
    wcsncpy_s(data.szInfoTitle, ARRAYSIZE(data.szInfoTitle), title, _TRUNCATE);
    wcsncpy_s(data.szInfo, ARRAYSIZE(data.szInfo), text, _TRUNCATE);
    data.dwInfoFlags = NIIF_INFO;
    Shell_NotifyIconW(NIM_MODIFY, &data);
}

void RegenerateQr() {
    BuildQr(g_content, g_qr);
    InvalidateRect(g_card, nullptr, FALSE);
}

void SetContentInternal(const std::wstring& text) {
    g_content = text;
    g_userEdited = false;
    if (!g_edit) {
        return;
    }
    g_suppressEditChange = true;
    SetWindowTextW(g_edit, text.c_str());
    g_suppressEditChange = false;
    InvalidateRect(g_card, nullptr, FALSE);
}

void SeedFromClipboard() {
    const ClipboardContent clip = ReadClipboardContent(g_card);
    g_clipboardRetries = 0;
    if (!clip.opened) {
        // Another app is holding the clipboard; read it again in a moment.
        SetTimer(g_card, kClipboardTimer, kClipboardRetryMs, nullptr);
    }
    if (clip.hasText) {
        const std::wstring text = Trim(clip.text);
        if (!text.empty()) {
            if (ExceedsQrCapacity(text)) {
                // Never worth showing: drop it instead of filling the field.
                g_emptyTitle = L"That copy is too long";
                g_emptyBody =
                    L"QR codes hold a few kilobytes at most, so the text on "
                    L"the clipboard was ignored. Copy something shorter.";
                if (g_content.empty()) {
                    RegenerateQr();
                } else {
                    SetStatusToast(
                        L"Copied text is too long - kept what you had");
                }
                return;
            }
            SetContentInternal(text);
            g_emptyTitle = L"Nothing to encode yet";
            g_emptyBody =
                L"Copy a link, a file or some text, or type in the field above.";
            RegenerateQr();
            return;
        }
    }
    if (!g_content.empty()) {
        // The clipboard holds no text, so keep what the user already had.
        RegenerateQr();
        return;
    }
    if (clip.hasBitmap) {
        g_emptyTitle = L"The clipboard holds an image";
        g_emptyBody =
            L"QR codes carry text. Copy a link, a path or some text instead.";
    } else {
        g_emptyTitle = L"Nothing on the clipboard";
        g_emptyBody =
            L"Copy a link, a file or some text. You can also type above.";
    }
    RegenerateQr();
}

// Reads the clipboard again a moment after a copy, so a new selection shows up
// in the card straight away even while another app still had it locked.
void SyncFromClipboard() {
    if (!g_visible || !g_settings.followClipboard || g_userEdited) {
        return;
    }
    const ClipboardContent clip = ReadClipboardContent(g_card);
    if (!clip.opened) {
        if (g_clipboardRetries < kClipboardRetryLimit) {
            g_clipboardRetries++;
            SetTimer(g_card, kClipboardTimer, kClipboardRetryMs, nullptr);
        }
        return;
    }
    g_clipboardRetries = 0;
    if (!clip.hasText) {
        return;
    }
    const std::wstring text = Trim(clip.text);
    if (text.empty() || text == g_content) {
        return;
    }
    if (ExceedsQrCapacity(text)) {
        SetStatusToast(L"Copied text is too long for a QR code");
        return;
    }
    SetContentInternal(text);
    RegenerateQr();
}

bool PrepareQrFromClipboard() {
    if (g_qr.ok) {
        return true;
    }
    const ClipboardContent clip = ReadClipboardContent(g_card);
    if (!clip.hasText || Trim(clip.text).empty()) {
        ShowBalloon(L"Nothing to encode",
                    L"The clipboard does not hold any text or files.");
        return false;
    }
    BuildQr(clip.text, g_qr);
    return g_qr.ok;
}

void CopyFromCard() {
    if (!g_qr.ok) {
        return;
    }
    if (CopyQrImageToClipboard() && g_settings.closeOnCopy) {
        HideCard();
    }
}

void SaveFromCard() {
    if (!g_qr.ok) {
        return;
    }
    bool canceled = false;
    const bool saved = SaveQrImage(nullptr, &canceled);
    // The save dialog takes the focus away for a moment, so give the card a
    // grace period before it is allowed to close itself.
    g_ignoreFocusLossUntil = GetTickCount() + 400;
    if (!saved && !canceled) {
        SetStatusToast(L"Could not save the image");
    }
}

// The clear button empties the field and goes back to the waiting state. The
// edit control raises its own change notification, so the content and the code
// are rebuilt the same way typing would rebuild them.
void ClearField() {
    if (!g_edit) {
        return;
    }
    SetWindowTextW(g_edit, L"");
    g_content.clear();
    // Editing starts here even though the field is now empty: leaving the flag
    // cleared would let a clipboard change put the text straight back, and the
    // button is a deliberate wipe.
    g_userEdited = true;
    g_emptyTitle = L"Nothing to encode yet";
    g_emptyBody = L"Type or paste something above.";
    RegenerateQr();
    SetFocus(g_edit);
}

// Paste takes the clipboard's text straight into the field, with the line
// breaks the edit control cannot hold folded into spaces.
void PasteIntoField() {
    const ClipboardContent clip = ReadClipboardContent(g_card);
    if (!clip.opened) {
        SetStatusToast(L"The clipboard is busy - try again");
        return;
    }
    const std::wstring text = Trim(clip.text);
    if (text.empty()) {
        SetStatusToast(L"The clipboard holds no text to paste");
        return;
    }
    std::wstring single;
    single.reserve(text.size());
    for (wchar_t c : text) {
        single += (c == L'\r' || c == L'\n' || c == L'\t') ? L' ' : c;
    }
    if (ExceedsQrCapacity(single)) {
        SetStatusToast(L"That copy is too long for a QR code");
        return;
    }
    SetContentInternal(single);
    RegenerateQr();
    SetFocus(g_edit);
    if (g_edit) {
        SendMessageW(g_edit, EM_SETSEL, 0, -1);
    }
}

void PositionEdit() {
    if (!g_edit) {
        return;
    }
    // The edit stops just short of the field's own buttons, which have to stay
    // clickable.
    const float right = g_layout.pasteButton.left - 6.0f;
    const int left = ScaleDip(static_cast<int>(g_layout.field.left + 10.0f));
    const int top = ScaleDip(static_cast<int>(
        (g_layout.field.top + g_layout.field.bottom) / 2.0f - 13.0f));
    const int width = std::max(
        1, ScaleDip(static_cast<int>(right - g_layout.field.left - 10.0f)));
    SetWindowPos(g_edit, nullptr, left, top, width, ScaleDip(26),
                 SWP_NOZORDER | SWP_NOACTIVATE);
    SendMessageW(g_edit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN,
                 MAKELPARAM(0, 0));
}

UINT MonitorDpi(HMONITOR monitor) {
    using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    static auto getDpi =
        GetProc<GetDpiForMonitor_t>(L"shcore.dll", "GetDpiForMonitor");
    UINT dpiX = 96;
    UINT dpiY = 96;
    if (getDpi && SUCCEEDED(getDpi(monitor, 0, &dpiX, &dpiY)) && dpiX >= 48) {
        return dpiX;
    }
    HDC dc = GetDC(nullptr);
    const int fallback = dc ? GetDeviceCaps(dc, LOGPIXELSX) : 96;
    if (dc) {
        ReleaseDC(nullptr, dc);
    }
    return fallback >= 48 ? static_cast<UINT>(fallback) : 96;
}

void ComputeTargetPosition() {
    POINT cursor;
    GetCursorPos(&cursor);

    HMONITOR monitor = nullptr;
    switch (g_settings.monitor) {
        case kMonitorPointer:
            monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTONEAREST);
            break;
        case kMonitorPrimary:
            monitor = MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
            break;
        default: {
            HWND foreground = GetForegroundWindow();
            monitor = MonitorFromWindow(
                foreground && foreground != g_card ? foreground : g_card,
                MONITOR_DEFAULTTONEAREST);
            break;
        }
    }

    MONITORINFO info{};
    info.cbSize = sizeof(info);
    if (!monitor || !GetMonitorInfoW(monitor, &info)) {
        return;
    }

    g_dpi = static_cast<int>(MonitorDpi(monitor));
    // The vertical fit is planned against the monitor the card is opening on,
    // which may not be the one it is currently sitting on.
    g_plannedWorkHeightDip = MulDiv(
        static_cast<int>(info.rcWork.bottom - info.rcWork.top), 96, g_dpi);
    ResolveTheme();
    RefreshEditResources();
    ComputeLayout();
    ApplyLayoutToWindow();
    PositionEdit();

    const int width = ScaleDip(static_cast<int>(g_layout.width));
    const int height = ScaleDip(static_cast<int>(g_layout.height));
    const int margin = ScaleDip(kScreenMarginDip);
    const int workLeft = static_cast<int>(info.rcWork.left);
    const int workTop = static_cast<int>(info.rcWork.top);
    const int workRight = static_cast<int>(info.rcWork.right);
    const int workBottom = static_cast<int>(info.rcWork.bottom);
    const int centeredX = workLeft + (workRight - workLeft - width) / 2;
    const int centeredY = workTop + (workBottom - workTop - height) / 2;
    const int leftX = workLeft + margin;
    const int rightX = workRight - width - margin;
    const int topY = workTop + margin;
    const int bottomY = workBottom - height - margin;

    int x = centeredX;
    int y = bottomY;
    switch (g_settings.position) {
        case kPosTopLeft:
            x = leftX;
            y = topY;
            break;
        case kPosTop:
            x = centeredX;
            y = topY;
            break;
        case kPosTopRight:
            x = rightX;
            y = topY;
            break;
        case kPosLeft:
            x = leftX;
            y = centeredY;
            break;
        case kPosCenter:
            x = centeredX;
            y = centeredY;
            break;
        case kPosRight:
            x = rightX;
            y = centeredY;
            break;
        case kPosBottomLeft:
            x = leftX;
            y = bottomY;
            break;
        case kPosBottomRight:
            x = rightX;
            y = bottomY;
            break;
        case kPosCursor:
            x = cursor.x + ScaleDip(16);
            y = cursor.y + ScaleDip(16);
            break;
        default:  // kPosClipboard, kPosBottom.
            break;
    }
    x += g_settings.horizontalOffset;
    y += g_settings.verticalOffset;

    // Keep the whole card on the monitor, whatever the offsets ask for.
    x = std::clamp(x, workLeft, std::max(workLeft, workRight - width));
    y = std::clamp(y, workTop, std::max(workTop, workBottom - height));
    g_targetX = x;
    g_targetY = y;
}

// The style panel changes the code without leaving the card, so opening and
// closing it has to resize and reposition the window as well.
void RelayoutCard() {
    if (g_visible) {
        ComputeTargetPosition();
        // The card grows upwards from the taskbar, so the taller window has to
        // be placed again or it would hang off the bottom of the screen.
        SetWindowPos(g_card, nullptr, g_targetX, g_targetY, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    } else {
        ComputeLayout();
        ApplyLayoutToWindow();
        PositionEdit();
    }
    InvalidateRect(g_card, nullptr, TRUE);
}

void ToggleStylePanel() {
    g_styleOpen = !g_styleOpen;
    Wh_SetIntValue(L"design.panel", g_styleOpen ? 1 : 0);
    g_hoverChip = nullptr;
    g_pressedChip = nullptr;
    g_hover = kZoneNone;
    RelayoutCard();
}

// One click on a chip is a whole setting: the shape, a color, the save
// format. Nothing is written to the image until the code is saved.
void ActivateStyleChip(StyleChip& chip) {
    // A color chip hands the focus to the system dialog, so the card must
    // hold itself open across that trip, whether or not a color is picked.
    g_ignoreFocusLossUntil = GetTickCount() + 400;
    switch (chip.control) {
        case kChipShape:
            g_settings.moduleShape = chip.value;
            break;
        case kChipFinder:
            g_settings.finderStyle = chip.value;
            break;
        case kChipPalette:
            g_settings.colorStyle = chip.value;
            break;
        case kChipPreset:
            g_settings.colorStyle = chip.value;
            break;
        case kChipGradient:
            g_settings.gradient = chip.value;
            break;
        case kChipFormat:
            g_settings.saveFormat = chip.value;
            break;
        case kChipExport:
            g_settings.exportSize = chip.value;
            break;
        case kChipTransparent:
            g_settings.transparentBackground =
                !g_settings.transparentBackground;
            break;
        case kChipInk: {
            uint32_t rgb = RgbValueOf(ResolveCodeColors().foreground);
            if (!PickColor(rgb)) {
                return;
            }
            g_settings.customForeground = rgb;
            g_settings.colorStyle = kStyleCustom;
            break;
        }
        case kChipPaper: {
            uint32_t rgb = RgbValueOf(ResolveCodeColors().background);
            if (!PickColor(rgb)) {
                return;
            }
            g_settings.customBackground = rgb;
            g_settings.colorStyle = kStyleCustom;
            break;
        }
        case kChipFinderInk: {
            uint32_t rgb = RgbValueOf(ResolveCodeColors().finder);
            if (!PickColor(rgb)) {
                return;
            }
            g_settings.finderColor = rgb;
            g_settings.hasFinderColor = true;
            break;
        }
        case kChipGradientEnd: {
            uint32_t rgb = g_settings.gradientEnd;
            if (!PickColor(rgb)) {
                return;
            }
            g_settings.gradientEnd = rgb;
            break;
        }
        default:
            return;
    }
    StoreDesign();
    InvalidateRect(g_card, nullptr, TRUE);
}

void ForceForeground() {
    HWND foreground = GetForegroundWindow();
    const DWORD foregroundThread =
        foreground ? GetWindowThreadProcessId(foreground, nullptr) : 0;
    const DWORD currentThread = GetCurrentThreadId();
    if (foregroundThread && foregroundThread != currentThread) {
        AttachThreadInput(foregroundThread, currentThread, TRUE);
    }
    SetForegroundWindow(g_card);
    if (g_edit) {
        SetFocus(g_edit);
    }
    if (foregroundThread && foregroundThread != currentThread) {
        AttachThreadInput(foregroundThread, currentThread, FALSE);
    }
}

void RestorePreviousForeground() {
    if (g_previousForeground && IsWindow(g_previousForeground) &&
        g_previousForeground != g_card) {
        SetForegroundWindow(g_previousForeground);
    }
    g_previousForeground = nullptr;
}

void FinishAnimation();

void HideCard() {
    if (!g_visible || g_animPhase == kAnimClosing) {
        return;
    }
    g_visible = false;
    KillTimer(g_card, kAutoCloseTimer);
    KillTimer(g_card, kFocusTimer);
    KillTimer(g_card, kClipboardTimer);
    if (g_settings.animation && g_card) {
        RECT current{};
        GetWindowRect(g_card, &current);
        g_animPhase = kAnimClosing;
        g_animFromY = current.top;
        g_animToY = current.top + ScaleDip(kSlideDistanceDip);
        g_animFromAlpha = g_windowAlpha;
        g_animToAlpha = 0;
        g_animStart = GetTickCount();
        SetTimer(g_card, kAnimationTimer, 10, nullptr);
        return;
    }
    KillTimer(g_card, kAnimationTimer);
    g_animPhase = kAnimNone;
    ShowWindow(g_card, SW_HIDE);
    SetCardAlpha(TargetWindowAlpha());
    RestorePreviousForeground();
}

void ShowCard() {
    if (!g_card) {
        return;
    }
    if (g_animPhase == kAnimClosing) {
        // The close was still fading out; finish it and open again.
        FinishAnimation();
    }
    if (g_visible) {
        ForceForeground();
        return;
    }

    g_previousForeground = GetForegroundWindow();
    g_clipboardRetries = 0;
    SeedFromClipboard();
    ComputeTargetPosition();
    g_visible = true;
    KillTimer(g_card, kFocusTimer);
    KillTimer(g_card, kAnimationTimer);
    ShowWindow(g_card, SW_SHOWNOACTIVATE);

    const int startY =
        g_settings.animation ? g_targetY + ScaleDip(kSlideDistanceDip)
                             : g_targetY;
    SetWindowPos(g_card, HWND_TOPMOST, g_targetX, startY, 0, 0,
                 SWP_NOSIZE | SWP_NOACTIVATE);
    if (g_settings.animation) {
        g_animPhase = kAnimOpening;
        g_animFromY = startY;
        g_animToY = g_targetY;
        g_animFromAlpha = 0;
        g_animToAlpha = TargetWindowAlpha();
        g_animStart = GetTickCount();
        SetCardAlpha(0);
        SetTimer(g_card, kAnimationTimer, 10, nullptr);
    } else {
        g_animPhase = kAnimNone;
        SetCardAlpha(TargetWindowAlpha());
    }
    ForceForeground();
    // Focus can bounce back to the app the card was opened from (a tray click
    // does exactly that), so give it a moment to settle before trusting it.
    g_ignoreFocusLossUntil = GetTickCount() + 400;
    if (g_edit) {
        SendMessageW(g_edit, EM_SETSEL, 0, -1);
    }
    if (g_settings.autoCloseSeconds > 0) {
        SetTimer(g_card, kAutoCloseTimer,
                 static_cast<UINT>(g_settings.autoCloseSeconds) * 1000, nullptr);
    } else {
        KillTimer(g_card, kAutoCloseTimer);
    }
    InvalidateRect(g_card, nullptr, TRUE);
}

void ToggleCard() {
    if (g_animPhase == kAnimClosing) {
        ShowCard();
    } else if (g_visible) {
        HideCard();
    } else {
        ShowCard();
    }
}

void RegisterHotkey() {
    if (!g_card) {
        return;
    }
    if (g_registeredHotkey) {
        UnregisterHotKey(g_card, kHotkeyId);
        g_registeredHotkey = false;
    }
    if (!RegisterHotKey(g_card, kHotkeyId, g_settings.hotkeyMods,
                        g_settings.hotkeyVk)) {
        Wh_Log(L"%s is taken by another app (error %u)",
               g_settings.hotkeyText.c_str(), GetLastError());
        const std::wstring text =
            g_settings.hotkeyText +
            L" is already in use. Pick another shortcut in the mod settings.";
        ShowBalloon(L"Shortcut unavailable", text.c_str());
        return;
    }
    g_registeredHotkey = true;
    Wh_Log(L"Shortcut registered: %s", g_settings.hotkeyText.c_str());
}

void ApplySettings(bool initial) {
    const Settings fresh = LoadSettings(false);
    if (initial) {
        RememberDesignBaseline(fresh);
    } else {
        // A settings change is the newest word, but only for the options it
        // actually moved, so an unrelated tweak leaves the card's look alone.
        ReconcileDesign(fresh);
    }
    g_settings = fresh;
    RestoreDesign(g_settings);
    g_accent = g_settings.hasAccent ? ColorFromRgbValue(g_settings.accent)
                                    : WindowsAccentColor();
    ResolveTheme();
    RefreshEditResources();
    // The tray icon is painted with the accent, so a new accent needs a new
    // icon; TrayRefresh builds it in a moment.
    if (g_tray.icon) {
        DestroyIcon(g_tray.icon);
        g_tray.icon = nullptr;
    }
    g_hoverChip = nullptr;
    g_pressedChip = nullptr;
    ComputeLayout();
    ApplyLayoutToWindow();
    PositionEdit();
    if (g_animPhase == kAnimNone) {
        SetCardAlpha(TargetWindowAlpha());
    }
    if (initial) {
        return;
    }
    TrayRefresh();
    RegisterHotkey();
    if (g_visible) {
        ComputeTargetPosition();
        SetWindowPos(g_card, nullptr, g_targetX, g_targetY, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
    RegenerateQr();
    InvalidateRect(g_card, nullptr, TRUE);
}

void SetDwmWindowEffects() {
    using DwmSetWindowAttribute_t = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID,
                                                     DWORD);
    static auto setAttribute = GetProc<DwmSetWindowAttribute_t>(
        L"dwmapi.dll", "DwmSetWindowAttribute");
    if (!setAttribute) {
        return;
    }
    const BOOL dark = g_theme.dark ? TRUE : FALSE;
    setAttribute(g_card, kDwmUseImmersiveDarkMode, &dark, sizeof(dark));
    const int round = 2;  // DWMWCP_ROUND.
    setAttribute(g_card, kDwmWindowCornerPreference, &round, sizeof(round));
}

void ShowTrayMenu() {
    HMENU menu = CreatePopupMenu();
    if (!menu) {
        return;
    }
    AppendMenuW(menu, MF_STRING, 1, L"Show QR code");
    AppendMenuW(menu, MF_STRING, 2, L"Copy QR image");
    AppendMenuW(menu, MF_STRING, 3, L"Save QR image");
    SetMenuDefaultItem(menu, 1, FALSE);

    POINT point;
    GetCursorPos(&point);
    g_trayMenuOpen = true;
    SetForegroundWindow(g_card);
    const int command = static_cast<int>(TrackPopupMenu(
        menu, TPM_RETURNCMD | TPM_NONOTIFY | TPM_RIGHTBUTTON, point.x, point.y,
        0, g_card, nullptr));
    g_trayMenuOpen = false;
    DestroyMenu(menu);
    PostMessageW(g_card, WM_NULL, 0, 0);

    if (command == 1) {
        ShowCard();
    } else if (command == 2) {
        if (PrepareQrFromClipboard() && CopyQrImageToClipboard()) {
            ShowBalloon(L"QR image copied",
                        L"The code is on the clipboard and ready to paste.");
        }
    } else if (command == 3) {
        if (PrepareQrFromClipboard()) {
            std::wstring path;
            if (SaveQrImage(&path)) {
                ShowBalloon(L"QR image saved", path.c_str());
            }
        }
    }
}

void OnClipboardUpdate() {
    if (!g_visible || !g_settings.followClipboard || g_userEdited) {
        return;
    }
    // The app that just copied may still be holding the clipboard, so read it a
    // moment later rather than risking an empty answer.
    g_clipboardRetries = 0;
    SetTimer(g_card, kClipboardTimer, kClipboardRetryMs, nullptr);
}

LRESULT CALLBACK EditSubclassProc(HWND hwnd, UINT message, WPARAM wParam,
                                  LPARAM lParam, DWORD_PTR) {
    switch (message) {
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                HideCard();
                return 0;
            }
            if (GetKeyState(VK_CONTROL) & 0x8000) {
                if (wParam == 'C' && (GetKeyState(VK_SHIFT) & 0x8000)) {
                    CopyFromCard();
                    return 0;
                }
                if (wParam == 'S') {
                    SaveFromCard();
                    return 0;
                }
            }
            break;
        case WM_CHAR:
            if (wParam == VK_ESCAPE) {
                return 0;
            }
            break;
        case WM_SETFOCUS:
            g_editFocused = true;
            InvalidateRect(g_card, nullptr, FALSE);
            break;
        case WM_KILLFOCUS:
            g_editFocused = false;
            InvalidateRect(g_card, nullptr, FALSE);
            break;
        default:
            break;
    }
    return DefSubclassProc(hwnd, message, wParam, lParam);
}

void FinishAnimation() {
    KillTimer(g_card, kAnimationTimer);
    const AnimPhase phase = g_animPhase;
    g_animPhase = kAnimNone;
    if (phase == kAnimClosing) {
        ShowWindow(g_card, SW_HIDE);
        SetCardAlpha(TargetWindowAlpha());
        RestorePreviousForeground();
        return;
    }
    if (phase == kAnimOpening) {
        SetWindowPos(g_card, nullptr, g_targetX, g_targetY, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
        SetCardAlpha(TargetWindowAlpha());
    }
}

void AnimateStep() {
    if (g_animPhase == kAnimNone) {
        KillTimer(g_card, kAnimationTimer);
        return;
    }
    const DWORD elapsed = GetTickCount() - g_animStart;
    if (elapsed >= kSlideDurationMs) {
        FinishAnimation();
        return;
    }
    const float progress =
        static_cast<float>(elapsed) / static_cast<float>(kSlideDurationMs);
    const float eased = 1.0f - std::pow(1.0f - progress, 3.0f);
    const int y = g_animFromY +
                  static_cast<int>((g_animToY - g_animFromY) * eased + 0.5f);
    SetWindowPos(g_card, nullptr, g_targetX, y, 0, 0,
                 SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    const int alpha = g_animFromAlpha +
                      static_cast<int>((g_animToAlpha - g_animFromAlpha) *
                                       eased + 0.5f);
    SetCardAlpha(static_cast<BYTE>(std::clamp(alpha, 0, 255)));
}

LRESULT CALLBACK CardProc(HWND hwnd, UINT message, WPARAM wParam,
                          LPARAM lParam) {
    switch (message) {
        case WM_CREATE: {
            g_edit = CreateWindowExW(
                0, L"EDIT", L"",
                WS_CHILD | WS_VISIBLE | ES_LEFT | ES_AUTOHSCROLL | WS_TABSTOP,
                0, 0, 10, 10, hwnd, reinterpret_cast<HMENU>(kEditId),
                g_instance, nullptr);
            if (g_edit) {
                // Subclass through Windhawk's helper so the shortcut keys can
                // be picked up before the edit control handles them.
                WindhawkUtils::SetWindowSubclassFromAnyThread(g_edit,
                                                              EditSubclassProc,
                                                              0);
                SendMessageW(g_edit, EM_SETCUEBANNER, TRUE,
                             reinterpret_cast<LPARAM>(
                                 L"Paste a link, a file or text"));
                SendMessageW(g_edit, EM_SETLIMITTEXT, kMaxContentChars, 0);
                SendMessageW(g_edit, WM_SETFONT,
                             reinterpret_cast<WPARAM>(g_editFont), TRUE);
            }
            return 0;
        }
        case WM_NCCALCSIZE:
            if (wParam) return 0;
            break;
        case WM_NCHITTEST:
            return HTCLIENT;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT:
            PaintCard(hwnd);
            return 0;
        case WM_SIZE:
            PositionEdit();
            return 0;
        case WM_DPICHANGED: {
            g_dpi = HIWORD(wParam);
            g_plannedWorkHeightDip = 0;
            RefreshEditResources();
            g_hoverChip = nullptr;
            g_pressedChip = nullptr;
            ComputeLayout();
            ApplyLayoutToWindow();
            PositionEdit();
            const RECT* suggested = reinterpret_cast<const RECT*>(lParam);
            if (suggested) {
                g_targetX = suggested->left;
                g_targetY = suggested->top;
                SetWindowPos(g_card, nullptr, g_targetX, g_targetY, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;
        }
        case WM_SETTINGCHANGE:
            // The accent is only followed when the settings did not pin one, and
            // the shell raises this message when it changes.
            if (!g_settings.hasAccent) {
                const Color accent = WindowsAccentColor();
                if (ToColorRef(accent) != ToColorRef(g_accent)) {
                    g_accent = accent;
                    if (g_tray.icon) {
                        DestroyIcon(g_tray.icon);
                        g_tray.icon = nullptr;
                    }
                    TrayRefresh();
                }
            }
            ResolveTheme();
            RefreshEditResources();
            SetDwmWindowEffects();
            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;
        case WM_CTLCOLOREDIT: {
            HDC dc = reinterpret_cast<HDC>(wParam);
            SetTextColor(dc, ToColorRef(g_theme.text));
            SetBkColor(dc, ToColorRef(g_theme.well));
            return reinterpret_cast<LRESULT>(g_wellBrush);
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == kEditId && HIWORD(wParam) == EN_CHANGE &&
                !g_suppressEditChange) {
                wchar_t buffer[kMaxContentChars + 1];
                GetWindowTextW(g_edit, buffer, ARRAYSIZE(buffer));
                g_content = buffer;
                g_userEdited = true;
                if (g_content.empty()) {
                    g_emptyTitle = L"Nothing to encode yet";
                    g_emptyBody = L"Type or paste something above.";
                }
                SetTimer(g_card, kRegenTimer, kRegenDelayMs, nullptr);
            }
            return 0;
        case WM_MOUSEMOVE: {
            POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            StyleChip* chip = StyleChipAt(point);
            const HotZone zone = HitTest(point);
            if (chip != g_hoverChip || zone != g_hover) {
                g_hoverChip = chip;
                g_hover = zone;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            SetCursor(LoadCursor(nullptr, zone == kZoneNone ||
                                                zone == kZoneEdit ||
                                                zone == kZoneQr
                                            ? IDC_ARROW
                                            : IDC_HAND));
            if (!g_trackingMouse) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&track);
                g_trackingMouse = true;
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_trackingMouse = false;
            if (g_hover != kZoneNone || g_hoverChip) {
                g_hover = kZoneNone;
                g_hoverChip = nullptr;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONDOWN: {
            POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            if (StyleChip* chip = StyleChipAt(point)) {
                g_pressedChip = chip;
                if (g_edit) SetFocus(g_edit);
                SetCapture(hwnd);
                InvalidateRect(hwnd, nullptr, FALSE);
                return 0;
            }
            const HotZone zone = HitTest(point);
            if (zone == kZoneEdit) {
                if (g_edit) SetFocus(g_edit);
                return 0;
            }
            // Clicking anywhere that is not one of the action buttons leaves
            // the caret in the field, so typing can continue straight away and
            // the field keeps its focus ring.
            if ((zone == kZoneNone || zone == kZoneTune || zone == kZoneStyle ||
                 zone == kZoneQr) && g_edit) {
                SetFocus(g_edit);
            }
            g_pressed = zone;
            if (zone != kZoneNone) {
                SetCapture(hwnd);
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }
        case WM_LBUTTONUP: {
            POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            StyleChip* pressedChip = g_pressedChip;
            g_pressedChip = nullptr;
            const HotZone pressed = g_pressed;
            g_pressed = kZoneNone;
            if (GetCapture() == hwnd) ReleaseCapture();
            InvalidateRect(hwnd, nullptr, FALSE);
            if (pressedChip) {
                g_hoverChip = StyleChipAt(point);
                if (pressedChip == g_hoverChip) {
                    ActivateStyleChip(*pressedChip);
                    // A color dialog can hand the focus back to the card
                    // itself, so the field takes it again afterwards.
                    if (g_edit) SetFocus(g_edit);
                }
                return 0;
            }
            if (pressed == kZoneNone || pressed != HitTest(point)) return 0;
            if (pressed == kZoneClose) HideCard();
            else if (pressed == kZoneTune) {
                ToggleStylePanel();
                if (g_edit) SetFocus(g_edit);
            }
            else if (pressed == kZoneSave) SaveFromCard();
            else if (pressed == kZoneCopy) CopyFromCard();
            else if (pressed == kZoneClear) ClearField();
            else if (pressed == kZonePaste) PasteIntoField();
            else if (pressed == kZoneQr && g_settings.copyOnClick) CopyFromCard();
            else if (pressed == kZoneStatus) OpenContainingFolder();
            return 0;
        }
        case WM_RBUTTONUP: {
            POINT point{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            StyleChip* chip = StyleChipAt(point);
            if (chip && chip->control == kChipFinderInk &&
                g_settings.hasFinderColor) {
                g_settings.hasFinderColor = false;
                StoreDesign();
                SetStatusToast(L"Finder follows the ink");
                InvalidateRect(hwnd, nullptr, TRUE);
            }
            return 0;
        }
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                HideCard();
                return 0;
            }
            if (GetKeyState(VK_CONTROL) & 0x8000) {
                if (wParam == 'C' && (GetKeyState(VK_SHIFT) & 0x8000)) {
                    CopyFromCard();
                    return 0;
                }
                if (wParam == 'S') {
                    SaveFromCard();
                    return 0;
                }
            }
            break;
        case WM_ACTIVATE:
            if (LOWORD(wParam) == WA_INACTIVE && g_visible &&
                g_settings.closeOnFocusLoss && !g_trayMenuOpen &&
                !g_dialogOpen) {
                SetTimer(hwnd, kFocusTimer, 150, nullptr);
            }
            return 0;
        case WM_HOTKEY:
            if (wParam == kHotkeyId) ToggleCard();
            return 0;
        case WM_CLIPBOARDUPDATE:
            OnClipboardUpdate();
            return 0;
        case WM_TIMER:
            switch (wParam) {
                case kAnimationTimer: AnimateStep(); return 0;
                case kAutoCloseTimer:
                    KillTimer(hwnd, kAutoCloseTimer);
                    if (!g_dialogOpen) HideCard();
                    return 0;
                case kFocusTimer: {
                    KillTimer(hwnd, kFocusTimer);
                    const DWORD now = GetTickCount();
                    if (now < g_ignoreFocusLossUntil) {
                        SetTimer(hwnd, kFocusTimer,
                                 static_cast<UINT>(g_ignoreFocusLossUntil - now + 20),
                                 nullptr);
                        return 0;
                    }
                    if (g_visible && !g_trayMenuOpen && !g_dialogOpen &&
                        GetForegroundWindow() != g_card) HideCard();
                    return 0;
                }
                case kRegenTimer:
                    KillTimer(hwnd, kRegenTimer);
                    RegenerateQr();
                    return 0;
                case kClipboardTimer:
                    KillTimer(hwnd, kClipboardTimer);
                    SyncFromClipboard();
                    return 0;
                case kToastTimer:
                    KillTimer(hwnd, kToastTimer);
                    InvalidateRect(hwnd, nullptr, FALSE);
                    return 0;
                default:
                    break;
            }
            break;
        case WM_DISPLAYCHANGE:
            if (g_visible) {
                ComputeTargetPosition();
                SetWindowPos(hwnd, nullptr, g_targetX, g_targetY, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
            }
            return 0;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            TrayRemove();
            if (g_registeredHotkey) {
                UnregisterHotKey(hwnd, kHotkeyId);
                g_registeredHotkey = false;
            }
            RemoveClipboardFormatListener(hwnd);
            KillTimer(hwnd, kAnimationTimer);
            KillTimer(hwnd, kAutoCloseTimer);
            KillTimer(hwnd, kFocusTimer);
            KillTimer(hwnd, kRegenTimer);
            KillTimer(hwnd, kToastTimer);
            KillTimer(hwnd, kClipboardTimer);
            PostQuitMessage(0);
            return 0;
        default:
            break;
    }
    if (g_taskbarCreatedMessage && message == g_taskbarCreatedMessage &&
        g_settings.showTrayIcon) {
        g_tray.added = false;
        TrayAdd();
        return 0;
    }
    if (message == kTrayCallbackMessage) {
        const UINT event = LOWORD(lParam);
        if (event == WM_LBUTTONUP || event == NIN_SELECT ||
            event == NIN_KEYSELECT) {
            if (g_settings.trayClickMenu) ShowTrayMenu();
            else ToggleCard();
        } else if (event == WM_RBUTTONUP || event == WM_CONTEXTMENU) {
            ShowTrayMenu();
        }
        return 0;
    }
    if (message == kMsgApplySettings) {
        ApplySettings(false);
        SetDwmWindowEffects();
        return 0;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

void ReleaseAllGraphicsResources() {
    ReleaseCardGradient();
    SafeRelease(g_renderTarget);
    SafeRelease(g_brush);
    SafeRelease(g_logoBitmap);
    g_logoBitmapPath.clear();
    SafeRelease(g_ellipsis);
    SafeRelease(g_formats.title);
    SafeRelease(g_formats.chip);
    SafeRelease(g_formats.body);
    SafeRelease(g_formats.status);
    SafeRelease(g_formats.hint);
    SafeRelease(g_formats.button);
    SafeRelease(g_formats.emptyTitle);
    SafeRelease(g_formats.emptyBody);
    SafeRelease(g_dwriteFactory);
    SafeRelease(g_d2dFactory);
    if (g_wellBrush) {
        DeleteObject(g_wellBrush);
        g_wellBrush = nullptr;
    }
    if (g_editFont) {
        DeleteObject(g_editFont);
        g_editFont = nullptr;
    }
    if (g_gdiplus.token && g_gdiplus.shutdown) {
        g_gdiplus.shutdown(g_gdiplus.token);
        g_gdiplus.token = 0;
    }
}

// ---------------------------------------------------------------------------
// Worker thread and mod lifecycle
// ---------------------------------------------------------------------------

DWORD WINAPI UiThreadProc(LPVOID) {
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    g_instance = GetModuleHandleW(nullptr);

    WNDCLASSEXW windowClass{};
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = CardProc;
    windowClass.hInstance = g_instance;
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    windowClass.lpszClassName = kCardClass;
    if (!RegisterClassExW(&windowClass)) {
        Wh_Log(L"RegisterClassExW failed: %u", GetLastError());
        SetEvent(g_readyEvent);
        CoUninitialize();
        return 1;
    }

    g_card = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_LAYERED, kCardClass,
                             L"QR Code", WS_POPUP | WS_THICKFRAME, 0, 0, 400,
                             456, nullptr, nullptr, g_instance, nullptr);
    if (!g_card) {
        Wh_Log(L"CreateWindowExW failed: %u", GetLastError());
        SetEvent(g_readyEvent);
        CoUninitialize();
        return 1;
    }

    g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
    g_dpi = 96;
    // The style panel is remembered the way it was left.
    g_styleOpen = Wh_GetIntValue(L"design.panel", 0) != 0;
    ApplySettings(true);
    SetDwmWindowEffects();
    AddClipboardFormatListener(g_card);
    TrayRefresh();
    RegisterHotkey();
    SetEvent(g_readyEvent);

    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    // The card's Direct2D, DirectWrite and GDI objects belong to this thread,
    // so the teardown has to happen here as well. Releasing them from whichever
    // thread stops the mod would race with a paint that is still in flight.
    if (g_tray.icon) {
        DestroyIcon(g_tray.icon);
        g_tray.icon = nullptr;
    }
    ReleaseAllGraphicsResources();
    CoUninitialize();
    return 0;
}

BOOL WhTool_ModInit() {
    Wh_Log(L">");
    g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_readyEvent) {
        Wh_Log(L"CreateEventW failed: %u", GetLastError());
        return FALSE;
    }
    g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, nullptr);
    if (!g_uiThread) {
        Wh_Log(L"CreateThread failed: %u", GetLastError());
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
        return FALSE;
    }
    WaitForSingleObject(g_readyEvent, 5000);
    if (!g_card) {
        Wh_Log(L"The card window could not be created");
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L">");
    if (g_card) {
        PostMessageW(g_card, kMsgApplySettings, 0, 0);
    }
}

void WhTool_ModUninit() {
    Wh_Log(L">");
    // Closing the card makes the UI thread stop its message loop, tear its own
    // graphics down and take the tray icon with it, so this thread only asks
    // for that and waits for it to finish.
    if (g_card) {
        PostMessageW(g_card, WM_CLOSE, 0, 0);
    }
    if (g_uiThread) {
        WaitForSingleObject(g_uiThread, 5000);
        CloseHandle(g_uiThread);
        g_uiThread = nullptr;
    }
    if (g_readyEvent) {
        CloseHandle(g_readyEvent);
        g_readyEvent = nullptr;
    }
}

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId = 0;
    if (!ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) ||
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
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
        g_toolModProcessMutex = CreateMutex(nullptr, TRUE, kToolMutexName);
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
            reinterpret_cast<IMAGE_DOS_HEADER*>(GetModuleHandle(nullptr));
        IMAGE_NT_HEADERS* ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(
            reinterpret_cast<BYTE*>(dosHeader) + dosHeader->e_lfanew);
        DWORD entryPointRva = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = reinterpret_cast<BYTE*>(dosHeader) + entryPointRva;
        Wh_SetFunctionHook(entryPoint, reinterpret_cast<void*>(EntryPoint_Hook),
                           nullptr);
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
    switch (GetModuleFileNameW(nullptr, currentProcessPath,
                               ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR commandLine[MAX_PATH + 2 +
                     (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) -
                     1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandleW(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandleW(L"kernel32.dll");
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
    auto createProcessInternal = reinterpret_cast<CreateProcessInternalW_t>(
        GetProcAddress(kernelModule, "CreateProcessInternalW"));
    if (!createProcessInternal) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFOW startupInfo{};
    startupInfo.cb = sizeof(startupInfo);
    startupInfo.dwFlags = STARTF_FORCEOFFFEEDBACK;
    PROCESS_INFORMATION processInfo{};
    if (!createProcessInternal(nullptr, currentProcessPath, commandLine,
                               nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                               nullptr, nullptr, &startupInfo, &processInfo,
                               nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(processInfo.hProcess);
    CloseHandle(processInfo.hThread);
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

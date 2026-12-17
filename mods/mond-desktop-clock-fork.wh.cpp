// ==WindhawkMod==
// @id mond-desktop-clock-fork
// @name Mond Desktop Clock - Fork
// @description A universal desktop clock widget with configurable typography, layout, and placement.
// @version 5.4.0
// @author MightyPotato22
// @github https://github.com/MightyPotato22
// @license MIT
// @include windhawk.exe
// @compilerOptions -lgdi32 -luser32 -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*

A fork of [Mond Desktop Clock by Elmidin Mahmud](https://github.com/elmidin), with additional features and changes maintained by MightyPotato22. The original mod was inspired by the [Mond Rainmeter skin by HipHopium](https://www.deviantart.com/hiphopium). It runs in a dedicated tool process, not in Explorer.

---
**Differentiating Feature Set**
While many desk clock widgets offer customizable styles, Mond provides unparalleled granular control over every character. Unlike standard overlays, we allow for **per-letter customization**, letting you set unique colors and shadows for individual characters within the day, date, or time (e.g., coloring only the 'S' in September). This level of detail, combined with multi-row support and precise offset controls, makes Mond a highly flexible styling tool.

---
The clock shows the weekday, date, and time in three independently styled rows. Hold Alt and drag the text to move the clock. Hold Ctrl+Alt and drag outward or inward to resize around its centre. The size applies to all monitors and is saved after dragging. Lock position to disable both gestures. The clock stays with the desktop when you press Win+D.

![Mond Desktop Clock on the desktop](https://i.imgur.com/dj71eKl.png)

![Mond Desktop Clock alternate layout](https://i.imgur.com/ux3bwti.png)

**Key Features & Advanced Customization:**
*   **Three Independent Rows:** Display Weekday, Date, and Time in separate, independently configurable rows.
*   **Seconds:** Optionally show seconds. Digits use fixed-width cells so the time doesn't jitter as it ticks.
*   **Left, Centre or Right Alignment:** Align the whole clock, or override the alignment for each row. Aligned edges stay put when the weekday or month name changes length.
*   **Monitor Selection:** Show the clock on all monitors, only the primary monitor, or one specific monitor.
*   **Independent Positions:** Optionally drag and save the clock separately on each monitor.
*   **Granular Letter Control:** Set individual colors and shadow colours for every single character in the day, date, or time.
*   **Soft Drop Shadow:** Set opacity, angle, distance, blur, and colour behind the full clock. Disabled by default.
*   **Advanced Typography:** Full control over font families (Quicksand, Anurati, etc.), size, bold/italic styling, letter spacing, and per-row horizontal offsets.
*   **Layout Flexibility:** Select a "Main Heading" row to automatically reorder the display (e.g., Date on top, Weekday below).

**Settings layout:**
Settings are grouped in this order: Layout, Placement, Weekday, Date, Time, then per-letter colours. Each row's settings (font, size, style, spacing, alignment, colours, shadow) sit together.

**Upgrading from 3.x:** The shadow offset for each row moved next to that row's shadow colour, and the per-letter weekday colours moved into the per-letter group alongside the weekday shadows. Both need to be set again after updating: shadow offsets reset to 2 DIPs, and weekday letter colours reset to the row colour until re-entered in the per-letter group.

**Styling & Fonts:**
The Mond date and time preset uses bold Quicksand, sized in proportion to the weekday. It formats the date as `25  NOVEMBER,  2026.` and the time as `- 10:42 PM -`. Turn off the preset to use the individual Date and Time font, size, style, and spacing settings.

The mod loads Quicksand privately if it finds the font in the Mond Rainmeter skin under Documents or OneDrive Documents. Other fonts come from the Windows font collection.
*   [Quicksand](https://fonts.google.com/specimen/Quicksand)
*   [Anurati](https://www.dafont.com/anurati.font)

**Coloring & Formatting:**
*   Separate text and shadow colors are available for the overall row, but individual letter overrides take precedence.
*   The optional soft drop shadow is a separate effect behind the complete clock; it can be combined with row shadows.
*   Per-letter styles are indexed by 1-based character position from left to right (including spaces). In 12-hour time the hour isn't zero-padded, so time-row letter numbers shift by one between 12:xx and 1:xx; use 24-hour time if you colour individual time characters.
*   In the Mond preset, added punctuation and spacing leave existing per-letter colour positions intact.
*   Colours accept `#RRGGBB` or `#AARRGGBB`; the alpha component in the latter form is ignored.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- mainHeading: day
  $name: "Layout: Main heading (top row)"
  $options:
    - day: Weekday
    - date: Date
    - time: Time

- alignment: center
  $name: "Layout: Text alignment"
  $description: Aligns all rows to a shared left edge, centre line, or right edge. Each row can override this in its own section.
  $options:
    - left: Left
    - center: Centre
    - right: Right

- showWeekday: true
  $name: "Layout: Show weekday"

- showDate: true
  $name: "Layout: Show date"

- showTime: true
  $name: "Layout: Show time"

- timeFormat24: false
  $name: "Layout: Use 24-hour time"

- showSeconds: false
  $name: "Layout: Show seconds"

- mondDateTimeStyle: true
  $name: "Layout: Mond date and time style"
  $description: Uses bold Quicksand, an uppercase date with punctuation, and dashes around the time. Turn off to use the individual date and time typography settings.

- gapDayToDate: 42
  $name: "Layout: Gap below main heading"

- gapDateToTime: 25
  $name: "Layout: Gap between other rows"

- showShadows: false
  $name: "Layout: Draw text shadows"
  $description: Off gives plain text. On uses each row's existing shadow settings.

- dropShadowEnabled: false
  $name: "Layout: Soft drop shadow"
  $description: Adds one soft shadow behind the complete clock. Off by default.

- dropShadowOpacity: 35
  $name: "Layout: Drop shadow opacity (%)"

- dropShadowAngle: 135
  $name: "Layout: Drop shadow angle (degrees)"
  $description: 0 points right, 90 down, 180 left, and 270 up.

- dropShadowDistance: 6
  $name: "Layout: Drop shadow distance (DIPs)"

- dropShadowBlur: 8
  $name: "Layout: Drop shadow blur (DIPs)"

- dropShadowColor: "#000000"
  $name: "Layout: Drop shadow colour"
  #! $format: colorRgb

- monitorMode: all
  $name: "Placement: Show on"
  $options:
    - all: All monitors
    - primary: Primary monitor only
    - number: A specific monitor

- monitorNumber: 1
  $name: "Placement: Monitor number"
  $description: Used with "A specific monitor". This is Windows' internal display number (\\.\DISPLAYn). It usually matches Settings > System > Display > Identify, but can differ with multiple graphics adapters or after a driver reinstall. Falls back to the primary monitor if that number isn't connected.

- syncPositions: true
  $name: "Placement: Same position on every monitor"
  $description: When off, the clock on each monitor is dragged and saved independently.

- lockWidgetPosition: false
  $name: "Placement: Lock position"
  $description: Lock the clock against Alt-drag and Ctrl+Alt-drag.

- widgetSizePercent: 100
  $name: "Placement: Clock size (%)"
  $description: Enter 50 to 200. A size saved by Ctrl+Alt-drag takes precedence until you change this setting.

- offsetX: 0
  $name: "Placement: Horizontal offset"
  $description: Distance from the monitor centre in DIPs. Changing this value resets any dragged positions.

- offsetY: 0
  $name: "Placement: Vertical offset"
  $description: Distance from the monitor centre in DIPs. Changing this value resets any dragged positions.

- dayFontFamily: Anurati
  $name: "Weekday: Font"
  $options:
    - Anurati: Anurati
    - Quicksand: Quicksand
    - Segoe UI: Segoe UI
    - Arial: Arial
    - Calibri: Calibri
    - Cambria: Cambria
    - Consolas: Consolas
    - Georgia: Georgia
    - Tahoma: Tahoma
    - Times New Roman: Times New Roman
    - Trebuchet MS: Trebuchet MS
    - Verdana: Verdana
    - custom: Custom...

- dayCustomFontFamily: ""
  $name: "Weekday: Custom font name"
  $description: Used when the font is set to Custom. Enter the exact name of any installed font.
  #! $format: fontFamily

- dayFontSize: 72
  $name: "Weekday: Size"

- dayBold: false
  $name: "Weekday: Bold"

- dayItalic: false
  $name: "Weekday: Italic"

- dayLetterSpacing: 40
  $name: "Weekday: Letter spacing"

- dayAlignment: default
  $name: "Weekday: Alignment"
  $options:
    - default: Same as layout
    - left: Left
    - center: Centre
    - right: Right

- dayTextColor: "#FFFFFF"
  $name: "Weekday: Text colour"
  $description: Leave blank to use white.
  #! $format: colorRgb

- dayShadowColor: "#404040"
  $name: "Weekday: Shadow colour"
  #! $format: colorRgb

- dayShadowOffset: "2"
  $name: "Weekday: Shadow offset"
  $options:
    - "0": "Off"
    - "1": 1 DIP
    - "2": 2 DIPs
    - "3": 3 DIPs
    - "4": 4 DIPs
    - "5": 5 DIPs
    - "8": 8 DIPs
    - "10": 10 DIPs
    - "16": 16 DIPs
    - "20": 20 DIPs

- dateFontFamily: Quicksand
  $name: "Date: Font"
  $description: When Anurati is selected, digits and punctuation are rendered in Quicksand for readability.
  $options:
    - Anurati: Anurati
    - Quicksand: Quicksand
    - Segoe UI: Segoe UI
    - Arial: Arial
    - Calibri: Calibri
    - Cambria: Cambria
    - Consolas: Consolas
    - Georgia: Georgia
    - Tahoma: Tahoma
    - Times New Roman: Times New Roman
    - Trebuchet MS: Trebuchet MS
    - Verdana: Verdana
    - custom: Custom...

- dateCustomFontFamily: ""
  $name: "Date: Custom font name"
  $description: Used when the font is set to Custom. Enter the exact name of any installed font.
  #! $format: fontFamily

- dateFontSize: 18
  $name: "Date: Size"

- dateBold: true
  $name: "Date: Bold"

- dateItalic: false
  $name: "Date: Italic"

- dateLetterSpacing: 4
  $name: "Date: Letter spacing"

- dateAlignment: default
  $name: "Date: Alignment"
  $options:
    - default: Same as layout
    - left: Left
    - center: Centre
    - right: Right

- dateLeftOffset: 0
  $name: "Date: Horizontal nudge"
  $description: Positive values shift the date left, negative values shift it right.

- dateTextColor: "#FFFFFF"
  $name: "Date: Text colour"
  $description: Leave blank to use white.
  #! $format: colorRgb

- dateShadowColor: "#404040"
  $name: "Date: Shadow colour"
  #! $format: colorRgb

- dateShadowOffset: "2"
  $name: "Date: Shadow offset"
  $options:
    - "0": "Off"
    - "1": 1 DIP
    - "2": 2 DIPs
    - "3": 3 DIPs
    - "4": 4 DIPs
    - "5": 5 DIPs
    - "8": 8 DIPs
    - "10": 10 DIPs
    - "16": 16 DIPs
    - "20": 20 DIPs

- timeFontFamily: Quicksand
  $name: "Time: Font"
  $description: When Anurati is selected, digits and punctuation are rendered in Quicksand for readability.
  $options:
    - Anurati: Anurati
    - Quicksand: Quicksand
    - Segoe UI: Segoe UI
    - Arial: Arial
    - Calibri: Calibri
    - Cambria: Cambria
    - Consolas: Consolas
    - Georgia: Georgia
    - Tahoma: Tahoma
    - Times New Roman: Times New Roman
    - Trebuchet MS: Trebuchet MS
    - Verdana: Verdana
    - custom: Custom...

- timeCustomFontFamily: ""
  $name: "Time: Custom font name"
  $description: Used when the font is set to Custom. Enter the exact name of any installed font.
  #! $format: fontFamily

- timeFontSize: 18
  $name: "Time: Size"

- timeBold: true
  $name: "Time: Bold"

- timeItalic: false
  $name: "Time: Italic"

- timeLetterSpacing: 4
  $name: "Time: Letter spacing"

- timeAlignment: default
  $name: "Time: Alignment"
  $options:
    - default: Same as layout
    - left: Left
    - center: Centre
    - right: Right

- timeLeftOffset: 0
  $name: "Time: Horizontal nudge"
  $description: Positive values shift the time left, negative values shift it right.

- timeTextColor: "#FFFFFF"
  $name: "Time: Text colour"
  $description: Leave blank to use white.
  #! $format: colorRgb

- timeShadowColor: "#404040"
  $name: "Time: Shadow colour"
  #! $format: colorRgb

- timeShadowOffset: "2"
  $name: "Time: Shadow offset"
  $options:
    - "0": "Off"
    - "1": 1 DIP
    - "2": 2 DIPs
    - "3": 3 DIPs
    - "4": 4 DIPs
    - "5": 5 DIPs
    - "8": 8 DIPs
    - "10": 10 DIPs
    - "16": 16 DIPs
    - "20": 20 DIPs

- customLetterStyles:
    - weekday:
        - color1: ""
          $name: Weekday letter 1 colour
        - shadow1: ""
          $name: Weekday letter 1 shadow
        - color2: ""
          $name: Weekday letter 2 colour
        - shadow2: ""
          $name: Weekday letter 2 shadow
        - color3: ""
          $name: Weekday letter 3 colour
        - shadow3: ""
          $name: Weekday letter 3 shadow
        - color4: ""
          $name: Weekday letter 4 colour
        - shadow4: ""
          $name: Weekday letter 4 shadow
        - color5: ""
          $name: Weekday letter 5 colour
        - shadow5: ""
          $name: Weekday letter 5 shadow
        - color6: ""
          $name: Weekday letter 6 colour
        - shadow6: ""
          $name: Weekday letter 6 shadow
        - color7: ""
          $name: Weekday letter 7 colour
        - shadow7: ""
          $name: Weekday letter 7 shadow
        - color8: ""
          $name: Weekday letter 8 colour
        - shadow8: ""
          $name: Weekday letter 8 shadow
        - color9: ""
          $name: Weekday letter 9 colour
        - shadow9: ""
          $name: Weekday letter 9 shadow
      $name: Weekday letters
    - date:
        - color1: ""
          $name: Date letter 1 colour
        - shadow1: ""
          $name: Date letter 1 shadow
        - color2: ""
          $name: Date letter 2 colour
        - shadow2: ""
          $name: Date letter 2 shadow
        - color3: ""
          $name: Date letter 3 colour
        - shadow3: ""
          $name: Date letter 3 shadow
        - color4: ""
          $name: Date letter 4 colour
        - shadow4: ""
          $name: Date letter 4 shadow
        - color5: ""
          $name: Date letter 5 colour
        - shadow5: ""
          $name: Date letter 5 shadow
        - color6: ""
          $name: Date letter 6 colour
        - shadow6: ""
          $name: Date letter 6 shadow
        - color7: ""
          $name: Date letter 7 colour
        - shadow7: ""
          $name: Date letter 7 shadow
        - color8: ""
          $name: Date letter 8 colour
        - shadow8: ""
          $name: Date letter 8 shadow
        - color9: ""
          $name: Date letter 9 colour
        - shadow9: ""
          $name: Date letter 9 shadow
        - color10: ""
          $name: Date letter 10 colour
        - shadow10: ""
          $name: Date letter 10 shadow
        - color11: ""
          $name: Date letter 11 colour
        - shadow11: ""
          $name: Date letter 11 shadow
        - color12: ""
          $name: Date letter 12 colour
        - shadow12: ""
          $name: Date letter 12 shadow
        - color13: ""
          $name: Date letter 13 colour
        - shadow13: ""
          $name: Date letter 13 shadow
        - color14: ""
          $name: Date letter 14 colour
        - shadow14: ""
          $name: Date letter 14 shadow
        - color15: ""
          $name: Date letter 15 colour
        - shadow15: ""
          $name: Date letter 15 shadow
        - color16: ""
          $name: Date letter 16 colour
        - shadow16: ""
          $name: Date letter 16 shadow
        - color17: ""
          $name: Date letter 17 colour
        - shadow17: ""
          $name: Date letter 17 shadow
      $name: Date letters
    - time:
        - color1: ""
          $name: Time letter 1 colour
        - shadow1: ""
          $name: Time letter 1 shadow
        - color2: ""
          $name: Time letter 2 colour
        - shadow2: ""
          $name: Time letter 2 shadow
        - color3: ""
          $name: Time letter 3 colour
        - shadow3: ""
          $name: Time letter 3 shadow
        - color4: ""
          $name: Time letter 4 colour
        - shadow4: ""
          $name: Time letter 4 shadow
        - color5: ""
          $name: Time letter 5 colour
        - shadow5: ""
          $name: Time letter 5 shadow
        - color6: ""
          $name: Time letter 6 colour
        - shadow6: ""
          $name: Time letter 6 shadow
        - color7: ""
          $name: Time letter 7 colour
        - shadow7: ""
          $name: Time letter 7 shadow
        - color8: ""
          $name: Time letter 8 colour
        - shadow8: ""
          $name: Time letter 8 shadow
        - color9: ""
          $name: Time letter 9 colour
        - shadow9: ""
          $name: Time letter 9 shadow
        - color10: ""
          $name: Time letter 10 colour
        - shadow10: ""
          $name: Time letter 10 shadow
        - color11: ""
          $name: Time letter 11 colour
        - shadow11: ""
          $name: Time letter 11 shadow
      $name: Time letters
  $name: "Per-letter colours and shadows"
  $description: Letters are numbered from the left starting at 1, counting spaces. Blank entries use the row's colours. In 12-hour time the hour isn't zero-padded, so time letters shift by one between 12:00 and 1:00 (letter 3 is ":" in 1:05 but "0" in 12:05).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>
#include <cwchar>
#include <cwctype>
#include <cmath>
#include <cstdlib>
#include <atomic>
#include <iterator>
#include <memory>

static constexpr wchar_t kWindowClass[] = L"WindhawkMondDesktopClock";
static constexpr wchar_t kControllerClass[] = L"WindhawkMondDesktopClockController";
static constexpr UINT kShutdownMessage = WM_APP + 1;
static constexpr UINT kSettingsMessage = WM_APP + 2;
static constexpr UINT kDesktopPlacementMessage = WM_APP + 3;
static constexpr UINT_PTR kWatchTimerId = 1;
static constexpr UINT_PTR kRelayoutTimerId = 3;
static constexpr UINT_PTR kClockTimerId = 4;
static constexpr UINT_PTR kGestureTimerId = 5;
static constexpr UINT_PTR kIdleGestureTimerId = 6;
static constexpr UINT kWatchIntervalMs = 2000;
static constexpr UINT kDragIntervalMs = 20;
static constexpr UINT kIdleGestureIntervalMs = 125;
static constexpr size_t kWeekdayCharacterCount = 9;
static constexpr size_t kDateCharacterCount = 17;
static constexpr size_t kTimeCharacterCount = 11;  // "12:59:59 PM"
static constexpr size_t kMaxHeaderCharacters = kDateCharacterCount;
static constexpr int kEdgePaddingDip = 24;
static constexpr int kMinSizePercent = 50;
static constexpr int kMaxSizePercent = 200;
using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);

enum class Row { Day, Date, Time };
enum class Align { Left, Center, Right };
enum class MonitorMode { All, Primary, Number };

struct Overlay {
  HWND hwnd = nullptr;
  UINT dpi = 96;
  HFONT dayFont = nullptr;
  HFONT timeFont = nullptr;
  HFONT dateFont = nullptr;
  HFONT timeFallbackFont = nullptr;
  HFONT dateFallbackFont = nullptr;
  // Monitor this overlay was created for, and its own position (DIPs from
  // the monitor centre to the text anchor).
  std::wstring monitorKey;
  RECT monitorRect{};
  int offsetX = 0;
  int offsetY = 0;
  // Horizontal padding between the window edge and the aligned text edge.
  int edgePad = 0;
};

static std::vector<Overlay*> g_overlays;
static HINSTANCE g_hinstance = nullptr;
static std::atomic<HWND> g_controller{nullptr};
static HWND g_desktopHost = nullptr;
static HWINEVENTHOOK g_foregroundHook = nullptr;
static bool g_desktopPlacementPending = false;
static bool g_gestureTracking = false;
static UINT g_taskbarCreatedMessage = 0;
static HANDLE g_uiThread = nullptr;
static DWORD g_uiThreadId = 0;
static HANDLE g_readyEvent = nullptr;
static bool g_uiStartOk = false;
static bool g_rebuilding = false;
struct Drag {
  Overlay* overlay = nullptr;
  bool resize = false;
  bool changed = false;
  POINT cursor{};
  RECT startRect{};
  int startSize = 100;
  int primaryButton = VK_LBUTTON;
  double directionX = 0;
  double directionY = 0;
};
static Drag g_drag;
static bool g_settingsUpdatePending = false;
static bool g_rebuildPending = false;
static long long g_currentStamp = -1;
static int g_positionSettingX = 0;
static int g_positionSettingY = 0;
static int g_positionGeneration = 0;
static int g_sizeSetting = 100;
static HMODULE g_shcore = nullptr;
static GetDpiForMonitor_t g_getDpiForMonitor = nullptr;

struct Settings {
  // Layout
  std::wstring mainHeading;
  Align alignment;
  bool showWeekday;
  bool showDate;
  bool showTime;
  bool timeFormat24;
  bool showSeconds;
  bool mondDateTimeStyle;
  bool showShadows;
  bool dropShadowEnabled;
  int dropShadowOpacity;
  int dropShadowAngle;
  int dropShadowDistance;
  int dropShadowBlur;
  COLORREF dropShadowColor;
  int gapDayToDate;
  int gapDateToTime;
  // Placement
  MonitorMode monitorMode;
  int monitorNumber;
  bool syncPositions;
  bool lockWidgetPosition;
  int sizePercent = 100;
  int offsetX;
  int offsetY;
  // Weekday
  std::wstring dayFontFamily;
  int dayFontSize;
  bool dayBold;
  bool dayItalic;
  int dayLetterSpacing;
  Align dayAlignment;
  COLORREF dayTextColor;
  COLORREF dayShadowColor;
  int dayShadowOffset;
  // Date
  std::wstring dateFontFamily;
  int dateFontSize;
  bool dateBold;
  bool dateItalic;
  int dateLetterSpacing;
  Align dateAlignment;
  int dateLeftOffset;
  COLORREF dateTextColor;
  COLORREF dateShadowColor;
  int dateShadowOffset;
  // Time
  std::wstring timeFontFamily;
  int timeFontSize;
  bool timeBold;
  bool timeItalic;
  int timeLetterSpacing;
  Align timeAlignment;
  int timeLeftOffset;
  COLORREF timeTextColor;
  COLORREF timeShadowColor;
  int timeShadowOffset;
  // Per-letter
  COLORREF weekdayLetterColors[kMaxHeaderCharacters];
  COLORREF weekdayLetterShadowColors[kMaxHeaderCharacters];
  COLORREF dateLetterColors[kMaxHeaderCharacters];
  COLORREF dateLetterShadowColors[kMaxHeaderCharacters];
  COLORREF timeLetterColors[kMaxHeaderCharacters];
  COLORREF timeLetterShadowColors[kMaxHeaderCharacters];
};
static Settings g_settings;

static COLORREF ParseColor(const wchar_t* s) {
  if (*s == L'#') ++s;
  const size_t n = wcslen(s);
  const unsigned long v = wcstoul(s, nullptr, 16);
  if (n == 8 || n == 6) {
    return RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
  }
  return RGB(255, 255, 255);
}

static COLORREF LoadColorSetting(const wchar_t* name, COLORREF fallback) {
  auto value = WindhawkUtils::StringSetting::make(name);
  return *value.get() ? ParseColor(value.get()) : fallback;
}

static int LoadShadowOffset(const wchar_t* name, int fallback) {
  auto value = WindhawkUtils::StringSetting::make(name);
  return *value.get() ? std::clamp(_wtoi(value.get()), 0, 20) : fallback;
}

static std::wstring LoadStringSetting(const wchar_t* name,
                                      const wchar_t* fallback) {
  auto value = WindhawkUtils::StringSetting::make(name);
  return *value.get() ? value.get() : fallback;
}

static Align ParseAlign(const std::wstring& value, Align fallback) {
  if (value == L"left") return Align::Left;
  if (value == L"right") return Align::Right;
  if (value == L"center") return Align::Center;
  return fallback;
}

static std::wstring LoadFontFamily(const wchar_t* name,
                                   const wchar_t* customName,
                                   const wchar_t* fallback) {
  std::wstring family = LoadStringSetting(name, fallback);
  if (family == L"custom")
    family = LoadStringSetting(customName, L"Segoe UI");
  return family;
}

static std::wstring LoadRainmeterQuicksand() {
  constexpr wchar_t fontSuffix[] = L"\\Rainmeter\\Skins\\Mond\\@Resources\\Fonts\\Quicksand.otf";
  wchar_t folder[MAX_PATH]{};
  if (SUCCEEDED(SHGetFolderPathW(nullptr, CSIDL_PERSONAL, nullptr,
                                 SHGFP_TYPE_CURRENT, folder))) {
    std::wstring path = std::wstring(folder) + fontSuffix;
    if (AddFontResourceExW(path.c_str(), FR_PRIVATE, nullptr)) return path;
  }
  const DWORD length = GetEnvironmentVariableW(L"OneDrive", folder, ARRAYSIZE(folder));
  if (length && length < ARRAYSIZE(folder)) {
    std::wstring path = std::wstring(folder) + L"\\Documents" + fontSuffix;
    if (AddFontResourceExW(path.c_str(), FR_PRIVATE, nullptr)) return path;
  }
  return {};
}

static void DeleteFonts(Overlay* overlay) {
  if (overlay->dayFont) DeleteObject(overlay->dayFont);
  if (overlay->timeFont) DeleteObject(overlay->timeFont);
  if (overlay->dateFont) DeleteObject(overlay->dateFont);
  if (overlay->timeFallbackFont) DeleteObject(overlay->timeFallbackFont);
  if (overlay->dateFallbackFont) DeleteObject(overlay->dateFallbackFont);
  overlay->dayFont = overlay->timeFont = overlay->dateFont = nullptr;
  overlay->timeFallbackFont = overlay->dateFallbackFont = nullptr;
}

static HFONT MakeFont(int size, bool bold, bool italic, const wchar_t* family) {
  return CreateFontW(-size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, italic,
      FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
      ANTIALIASED_QUALITY, DEFAULT_PITCH, family);
}

static int DateTimeFontSize(int configuredSize) {
  // The original Mond skin uses a 14:40 size ratio to the weekday.
  return g_settings.mondDateTimeStyle
      ? std::max(8, MulDiv(g_settings.dayFontSize, 14, 40))
      : configuredSize;
}

static int ScaleVisual(int value, UINT dpi) {
  return MulDiv(value, static_cast<int>(dpi) * g_settings.sizePercent, 9600);
}

static void CreateFonts(Overlay* overlay) {
  DeleteFonts(overlay);
  const int daySize = ScaleVisual(g_settings.dayFontSize, overlay->dpi);
  const int timeSize = ScaleVisual(DateTimeFontSize(g_settings.timeFontSize), overlay->dpi);
  const int dateSize = ScaleVisual(DateTimeFontSize(g_settings.dateFontSize), overlay->dpi);
  overlay->dayFont = MakeFont(daySize, g_settings.dayBold,
      g_settings.dayItalic, g_settings.dayFontFamily.c_str());
  if (g_settings.mondDateTimeStyle) {
    overlay->timeFont = MakeFont(timeSize, true, false, L"Quicksand");
    overlay->dateFont = MakeFont(dateSize, true, false, L"Quicksand");
  } else {
    overlay->timeFont = MakeFont(timeSize, g_settings.timeBold,
        g_settings.timeItalic, g_settings.timeFontFamily.c_str());
    overlay->dateFont = MakeFont(dateSize, g_settings.dateBold,
        g_settings.dateItalic, g_settings.dateFontFamily.c_str());
    overlay->timeFallbackFont = MakeFont(timeSize, g_settings.timeBold,
        g_settings.timeItalic, L"Quicksand");
    overlay->dateFallbackFont = MakeFont(dateSize, g_settings.dateBold,
        g_settings.dateItalic, L"Quicksand");
  }
}

static BOOL CALLBACK FindDesktopHostProc(HWND hwnd, LPARAM lParam) {
  if (FindWindowExW(hwnd, nullptr, L"SHELLDLL_DefView", nullptr)) {
    *reinterpret_cast<HWND*>(lParam) = hwnd;
    return FALSE;
  }
  return TRUE;
}

static HWND FindDesktopHost() {
  HWND progman = FindWindowW(L"Progman", nullptr);
  if (progman && FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr)) {
    return progman;
  }
  HWND host = nullptr;
  EnumWindows(FindDesktopHostProc, reinterpret_cast<LPARAM>(&host));
  if (host) return host;
  return progman ? progman : GetShellWindow();
}

static bool IsTopmost(HWND hwnd) {
  return (GetWindowLongPtrW(hwnd, GWL_EXSTYLE) & WS_EX_TOPMOST) != 0;
}

static bool AboveInZOrder(HWND upper, HWND lower) {
  if (!upper || !lower) return false;
  for (HWND sibling = GetWindow(upper, GW_HWNDNEXT); sibling;
       sibling = GetWindow(sibling, GW_HWNDNEXT)) {
    if (sibling == lower) return true;
  }
  return false;
}

static bool IsOverlayWindow(HWND hwnd) {
  return std::any_of(g_overlays.begin(), g_overlays.end(),
                     [hwnd](const Overlay* overlay) { return overlay->hwnd == hwnd; });
}

static HWND PreviousVisibleWindow(HWND hwnd, bool topmost) {
  for (HWND window = GetWindow(hwnd, GW_HWNDPREV); window;
       window = GetWindow(window, GW_HWNDPREV)) {
    if (IsTopmost(window) != topmost) break;
    if (!IsOverlayWindow(window) && IsWindowVisible(window) && !IsIconic(window))
      return window;
  }
  return nullptr;
}

static bool DesktopIsRaised(HWND marker) {
  HWND foreground = GetForegroundWindow();
  const HWND root = foreground ? GetAncestor(foreground, GA_ROOT) : nullptr;
  const bool desktopFocused = root && (root == g_desktopHost || root == GetShellWindow());
  wchar_t windowClass[32]{};
  if (root) GetClassNameW(root, windowClass, ARRAYSIZE(windowClass));
  const bool taskbarFocused = wcscmp(windowClass, L"Shell_TrayWnd") == 0 ||
                              wcscmp(windowClass, L"Shell_SecondaryTrayWnd") == 0;
  if (root && !desktopFocused && !taskbarFocused) return false;
  // Explorer can raise the desktop above the normal window band for Show
  // Desktop. The hidden controller is placed at the back as a reference.
  return IsTopmost(g_desktopHost) || AboveInZOrder(g_desktopHost, marker);
}

static void PlaceOverlaysOnDesktop(bool raised) {
  if (!g_desktopHost || !IsWindow(g_desktopHost)) return;
  const bool hostTopmost = IsTopmost(g_desktopHost);
  HWND predecessor = nullptr;
  if (raised && !hostTopmost) {
    // Stay below taskbars and existing always-on-top windows.
    for (HWND window = GetTopWindow(nullptr); window && IsTopmost(window);
         window = GetWindow(window, GW_HWNDNEXT)) {
      if (!IsOverlayWindow(window) && IsWindowVisible(window) && !IsIconic(window))
        predecessor = window;
    }
  } else if (raised == hostTopmost) {
    predecessor = PreviousVisibleWindow(g_desktopHost, raised);
  }

  constexpr UINT flags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_NOOWNERZORDER | SWP_NOSENDCHANGING;
  const HWND anchor = predecessor ? predecessor :
      raised ? HWND_TOPMOST : hostTopmost ? HWND_BOTTOM : HWND_TOP;
  for (Overlay* overlay : g_overlays) {
    HWND hwnd = overlay->hwnd;
    if (!IsWindow(hwnd)) continue;
    if (IsIconic(hwnd) || !IsWindowVisible(hwnd))
      ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    const bool topmost = IsTopmost(hwnd);
    const bool aboveHost = AboveInZOrder(hwnd, g_desktopHost);
    const bool onExpectedSide = (topmost == raised) &&
        (aboveHost == (raised || !hostTopmost));
    if (onExpectedSide && PreviousVisibleWindow(hwnd, raised) == predecessor) continue;
    if (topmost && !raised) SetWindowPos(hwnd, HWND_NOTOPMOST, 0, 0, 0, 0, flags);
    else if (!topmost && raised) SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, flags);
    SetWindowPos(hwnd, anchor, 0, 0, 0, 0, flags);
  }
}

// Delivered on the controller's message-loop thread by the out-of-context hook.
static void CALLBACK OnForegroundChanged(HWINEVENTHOOK, DWORD, HWND, LONG, LONG,
                                         DWORD, DWORD) {
  HWND controller = g_controller.load();
  if (controller && !g_desktopPlacementPending) {
    g_desktopPlacementPending =
        PostMessageW(controller, kDesktopPlacementMessage, 0, 0) != FALSE;
  }
}

static void StopForegroundTracking() {
  if (g_foregroundHook) {
    UnhookWinEvent(g_foregroundHook);
    g_foregroundHook = nullptr;
  }
}

static UINT GetMonitorDpi(HMONITOR monitor, HDC dc) {
  if (g_getDpiForMonitor) {
    UINT dpiX = 0, dpiY = 0;
    if (SUCCEEDED(g_getDpiForMonitor(monitor, 0, &dpiX, &dpiY)) && dpiX)
      return dpiX;
  }
  int dpi = dc ? GetDeviceCaps(dc, LOGPIXELSX) : 96;
  return dpi > 0 ? static_cast<UINT>(dpi) : 96;
}

static int Scale(int value, UINT dpi) {
  return MulDiv(value, static_cast<int>(dpi), 96);
}

static int WeekdayKerning(UINT dpi) {
  return g_settings.dayFontFamily == L"Anurati" ? ScaleVisual(14, dpi) : 0;
}

// ---------------------------------------------------------------------------
// Text

static const wchar_t* const kWeekdays[] = {
    L"SUNDAY", L"MONDAY", L"TUESDAY", L"WEDNESDAY",
    L"THURSDAY", L"FRIDAY", L"SATURDAY"};
static const wchar_t* const kMonths[] = {
    L"January", L"February", L"March", L"April", L"May", L"June",
    L"July", L"August", L"September", L"October", L"November", L"December"};

static std::wstring FormatWeekday(const SYSTEMTIME& st) {
  return kWeekdays[st.wDayOfWeek % 7];
}

static std::wstring FormatTime(const SYSTEMTIME& st) {
  wchar_t b[64]{};
  if (g_settings.timeFormat24) {
    if (g_settings.showSeconds)
      swprintf_s(b, L"%02u:%02u:%02u", st.wHour, st.wMinute, st.wSecond);
    else
      swprintf_s(b, L"%02u:%02u", st.wHour, st.wMinute);
  } else {
    unsigned h = st.wHour % 12;
    if (!h) h = 12;
    const wchar_t* suffix = st.wHour >= 12 ? L"PM" : L"AM";
    if (g_settings.showSeconds)
      swprintf_s(b, L"%u:%02u:%02u %ls", h, st.wMinute, st.wSecond, suffix);
    else
      swprintf_s(b, L"%u:%02u %ls", h, st.wMinute, suffix);
  }
  return b;
}

static std::wstring FormatDate(const SYSTEMTIME& st) {
  wchar_t b[64]{};
  const unsigned month = std::clamp<unsigned>(st.wMonth, 1, 12);
  swprintf_s(b, L"%02u %ls %04u", st.wDay, kMonths[month - 1], st.wYear);
  return b;
}

static std::wstring MondDate(std::wstring date) {
  const auto firstSpace = date.find(L' ');
  const auto lastSpace = date.rfind(L' ');
  if (firstSpace == std::wstring::npos || firstSpace == lastSpace) return date;
  date.insert(lastSpace, L", ");
  date.insert(firstSpace, 1, L' ');
  date += L'.';
  std::transform(date.begin(), date.end(), date.begin(), [](wchar_t ch) {
    return static_cast<wchar_t>(towupper(ch));
  });
  return date;
}

static std::wstring MondTime(const std::wstring& time) {
  return L"- " + time + L" -";
}

// ---------------------------------------------------------------------------
// Row layout. Measuring and drawing share one layout routine so the measured
// width always matches what is painted.

struct RowStyle {
  HFONT font = nullptr;
  HFONT fallback = nullptr;
  int spacing = 0;
  int kerning = 0;
  bool tabularDigits = false;
};

struct RowLayout {
  std::vector<int> x;      // left edge of each character's cell
  std::vector<int> cell;   // cell width
  std::vector<int> glyph;  // actual glyph width
  int width = 0;
};

static RowStyle StyleForRow(const Overlay* overlay, Row row) {
  RowStyle style;
  switch (row) {
    case Row::Day:
      style.font = overlay->dayFont;
      style.spacing = ScaleVisual(g_settings.dayLetterSpacing, overlay->dpi);
      style.kerning = WeekdayKerning(overlay->dpi);
      break;
    case Row::Date:
      style.font = overlay->dateFont;
      style.fallback = g_settings.dateFontFamily == L"Anurati"
          ? overlay->dateFallbackFont : nullptr;
      style.spacing = g_settings.mondDateTimeStyle
          ? 0 : ScaleVisual(g_settings.dateLetterSpacing, overlay->dpi);
      style.tabularDigits = true;
      break;
    case Row::Time:
      style.font = overlay->timeFont;
      style.fallback = g_settings.timeFontFamily == L"Anurati"
          ? overlay->timeFallbackFont : nullptr;
      style.spacing = g_settings.mondDateTimeStyle
          ? 0 : ScaleVisual(g_settings.timeLetterSpacing, overlay->dpi);
      style.tabularDigits = true;
      break;
  }
  return style;
}

static HFONT FontForCharacter(const RowStyle& style, wchar_t character) {
  return style.fallback && !iswalpha(character) ? style.fallback : style.font;
}

static int DigitCellWidth(HDC dc, const RowStyle& style) {
  HGDIOBJ oldFont = SelectObject(dc, FontForCharacter(style, L'0'));
  int width = 0;
  for (wchar_t digit = L'0'; digit <= L'9'; ++digit) {
    SIZE size{};
    GetTextExtentPoint32W(dc, &digit, 1, &size);
    width = std::max(width, static_cast<int>(size.cx));
  }
  SelectObject(dc, oldFont);
  return width;
}

static RowLayout LayoutRow(HDC dc, const std::wstring& text,
                           const RowStyle& style) {
  RowLayout layout;
  const size_t count = text.size();
  layout.x.resize(count);
  layout.cell.resize(count);
  layout.glyph.resize(count);
  const int digitCell = style.tabularDigits ? DigitCellWidth(dc, style) : 0;
  HGDIOBJ oldFont = SelectObject(dc, style.font);
  int x = 0;
  for (size_t i = 0; i < count; ++i) {
    if (i > 0) {
      x += style.spacing;
      if (text[i] == L'A' && text[i - 1] == L'D') x -= style.kerning;
    }
    SelectObject(dc, FontForCharacter(style, text[i]));
    SIZE size{};
    GetTextExtentPoint32W(dc, &text[i], 1, &size);
    layout.glyph[i] = size.cx;
    layout.cell[i] = style.tabularDigits && iswdigit(text[i])
        ? std::max(digitCell, static_cast<int>(size.cx))
        : static_cast<int>(size.cx);
    layout.x[i] = x;
    x += layout.cell[i];
  }
  SelectObject(dc, oldFont);
  layout.width = x;
  return layout;
}

struct BgraPixel {
  BYTE blue, green, red, alpha;
};
static_assert(sizeof(BgraPixel) == 4);

// A top-down DIB lets GDI draw a coverage mask and gives us direct access to
// the pixels that UpdateLayeredWindow will composite.
class DibSurface {
 public:
  DibSurface(int width, int height) : width(width), height(height) {
    dc = CreateCompatibleDC(nullptr);
    if (!dc) return;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!bitmap) return;
    oldBitmap = SelectObject(dc, bitmap);
    if (oldBitmap && oldBitmap != HGDI_ERROR) {
      pixels = static_cast<BgraPixel*>(bits);
    }
  }

  ~DibSurface() {
    if (pixels) SelectObject(dc, oldBitmap);
    if (bitmap) DeleteObject(bitmap);
    if (dc) DeleteDC(dc);
  }

  DibSurface(const DibSurface&) = delete;
  DibSurface& operator=(const DibSurface&) = delete;

  const int width;
  const int height;
  HDC dc = nullptr;
  BgraPixel* pixels = nullptr;

 private:
  HBITMAP bitmap = nullptr;
  HGDIOBJ oldBitmap = nullptr;
};

static BYTE BlendChannel(unsigned source, unsigned destination,
                         unsigned coverage) {
  return static_cast<BYTE>((source * coverage +
      destination * (255 - coverage) + 127) / 255);
}

// Rasterize one glyph at a time so a 4x mask does not require a 16x frame.
class GlyphMask {
 public:
  explicit GlyphMask(int preferredSamples = 4) : preferredSamples(preferredSamples) {}

  ~GlyphMask() {
    for (const auto& entry : scaledFonts) DeleteObject(entry.font);
  }

  bool Draw(HFONT font, wchar_t character, int x, int baseline, int width, int height) {
    constexpr size_t maxMaskPixels = 4 * 1024 * 1024;
    for (int samples = preferredSamples; samples >= 1; samples /= 2) {
      const int pixelWidth = width * samples;
      const int pixelHeight = height * samples;
      if (samples > 1 && static_cast<size_t>(pixelWidth) * pixelHeight > maxMaskPixels)
        continue;
      if (!surface || pixelWidth > surface->width || pixelHeight > surface->height) {
        auto next = std::make_unique<DibSurface>(pixelWidth, pixelHeight);
        if (!next->pixels) continue;
        surface = std::move(next);
        SetBkMode(surface->dc, TRANSPARENT);
        SetBkColor(surface->dc, RGB(0, 0, 0));
        SetTextColor(surface->dc, RGB(255, 255, 255));
        SetTextAlign(surface->dc, TA_LEFT | TA_BASELINE | TA_NOUPDATECP);
      }

      HDC dc = surface->dc;
      HFONT rasterFont = FontAtScale(font, samples);
      if (!rasterFont) continue;
      HGDIOBJ oldFont = SelectObject(dc, rasterFont);
      if (!oldFont || oldFont == HGDI_ERROR) return false;
      const RECT bounds{0, 0, pixelWidth, pixelHeight};
      const BOOL drawn = ExtTextOutW(dc, x * samples, baseline * samples,
                                     ETO_OPAQUE | ETO_CLIPPED, &bounds,
                                     &character, 1, nullptr);
      SelectObject(dc, oldFont);
      GdiFlush();
      if (!drawn) return false;
      samplesPerAxis = samples;
      return true;
    }
    return false;
  }

  unsigned Coverage(int x, int y) const {
    const size_t stride = surface->width;
    const BgraPixel* sample = surface->pixels +
        static_cast<size_t>(y) * samplesPerAxis * stride + x * samplesPerAxis;
    unsigned sum = 0;
    for (int row = 0; row < samplesPerAxis; ++row) {
      for (int col = 0; col < samplesPerAxis; ++col)
        sum += sample[static_cast<size_t>(row) * stride + col].red;
    }
    const unsigned count = samplesPerAxis * samplesPerAxis;
    return (sum + count / 2) / count;
  }

 private:
  struct ScaledFont {
    HFONT original;
    int samples;
    HFONT font;
  };

  HFONT FontAtScale(HFONT font, int samples) {
    if (samples == 1) return font;
    for (const auto& entry : scaledFonts) {
      if (entry.original == font && entry.samples == samples) return entry.font;
    }
    LOGFONTW spec{};
    if (!GetObjectW(font, sizeof(spec), &spec)) return nullptr;
    spec.lfHeight *= samples;
    spec.lfWidth *= samples;
    HFONT scaled = CreateFontIndirectW(&spec);
    if (scaled) scaledFonts.push_back({font, samples, scaled});
    return scaled;
  }

  std::vector<ScaledFont> scaledFonts;
  std::unique_ptr<DibSurface> surface;
  const int preferredSamples;
  int samplesPerAxis = 1;
};

static void DrawRow(DibSurface& frame, GlyphMask& mask,
                    const std::wstring& text, const RowLayout& layout,
                    const RowStyle& style, int startX, int y,
                    const COLORREF* colors, COLORREF defaultColor,
                    std::wstring_view undecorated = {}) {
  HGDIOBJ oldFont = GetCurrentObject(frame.dc, OBJ_FONT);
  HFONT selectedFont = nullptr;
  TEXTMETRICW metrics{};
  size_t nextLetter = 0;
  for (size_t i = 0; i < text.size(); ++i) {
    size_t colorIndex = i;
    if (!undecorated.empty()) {
      // Added punctuation uses the row colour without shifting letter styles.
      colorIndex = kMaxHeaderCharacters;
      if (nextLetter < undecorated.size() &&
          text[i] == towupper(undecorated[nextLetter])) {
        colorIndex = nextLetter++;
      }
    }
    if (iswspace(text[i])) continue;
    HFONT font = FontForCharacter(style, text[i]);
    if (!font) continue;
    if (font != selectedFont) {
      if (!SelectObject(frame.dc, font) || !GetTextMetricsW(frame.dc, &metrics)) {
        continue;
      }
      selectedFont = font;
    }

    const int x = startX + layout.x[i] + (layout.cell[i] - layout.glyph[i]) / 2;
    // Leave space for italic overhang and for glyphs from font fallback.
    int leftPad = std::max(2L, metrics.tmMaxCharWidth + metrics.tmOverhang);
    int rightPad = leftPad;
    ABC abc{};
    if (GetCharABCWidthsW(frame.dc, text[i], text[i], &abc)) {
      leftPad = 3 + metrics.tmOverhang + std::max(0, -abc.abcA);
      rightPad = 3 + metrics.tmOverhang + std::max(0, -abc.abcC);
    }
    const int verticalPad = std::max(2L, metrics.tmHeight / 4);
    const RECT bounds{
        std::max(0, x - leftPad),
        std::max(0, y - verticalPad),
        std::min(frame.width, x + layout.glyph[i] + rightPad),
        std::min(frame.height, y + static_cast<int>(metrics.tmHeight) + verticalPad),
    };
    if (IsRectEmpty(&bounds)) continue;

    if (!mask.Draw(font, text[i], x - bounds.left, y + metrics.tmAscent - bounds.top,
                   bounds.right - bounds.left, bounds.bottom - bounds.top)) continue;

    const COLORREF color = colorIndex < kMaxHeaderCharacters ? colors[colorIndex] : defaultColor;
    for (LONG row = bounds.top; row < bounds.bottom; ++row) {
      const size_t offset = static_cast<size_t>(row) * frame.width;
      for (LONG col = bounds.left; col < bounds.right; ++col) {
        const unsigned coverage = mask.Coverage(col - bounds.left, row - bounds.top);
        if (!coverage) continue;
        BgraPixel& dst = frame.pixels[offset + col];
        dst.blue = BlendChannel(GetBValue(color), dst.blue, coverage);
        dst.green = BlendChannel(GetGValue(color), dst.green, coverage);
        dst.red = BlendChannel(GetRValue(color), dst.red, coverage);
        dst.alpha = BlendChannel(255, dst.alpha, coverage);
      }
    }
  }
  SelectObject(frame.dc, oldFont);
}

// x coordinate (window client space) of the edge or centre a row is aligned to.
static int AnchorX(const Overlay* overlay, int windowWidth, Align align) {
  switch (align) {
    case Align::Left: return overlay->edgePad;
    case Align::Right: return windowWidth - overlay->edgePad;
    default: return windowWidth / 2;
  }
}

// Point of the window that the position offset refers to. Using the aligned
// edge keeps that edge fixed on screen when the window size changes.
static int ReferenceX(const Overlay* overlay, int windowWidth) {
  return AnchorX(overlay, windowWidth, g_settings.alignment);
}

static int StartXForRow(int anchorX, int width, Align align) {
  switch (align) {
    case Align::Left: return anchorX;
    case Align::Right: return anchorX - width;
    default: return anchorX - width / 2;
  }
}

static std::vector<Row> VisibleRows() {
  std::vector<Row> rows;
  if (g_settings.mainHeading == L"date") {
    rows = {Row::Date, Row::Day, Row::Time};
  } else if (g_settings.mainHeading == L"time") {
    rows = {Row::Time, Row::Day, Row::Date};
  } else {
    rows = {Row::Day, Row::Date, Row::Time};
  }
  std::vector<Row> visible;
  for (Row row : rows) {
    if ((row == Row::Day && g_settings.showWeekday) ||
        (row == Row::Date && g_settings.showDate) ||
        (row == Row::Time && g_settings.showTime)) {
      visible.push_back(row);
    }
  }
  return visible;
}

// ---------------------------------------------------------------------------
// Painting

static bool Paint(Overlay* overlay, const RECT* bounds = nullptr) {
  HWND hwnd = overlay->hwnd;
  RECT client{};
  POINT position{};
  if (bounds) {
    client.right = bounds->right - bounds->left;
    client.bottom = bounds->bottom - bounds->top;
    position = {bounds->left, bounds->top};
  } else if (!GetClientRect(hwnd, &client) || !ClientToScreen(hwnd, &position)) {
    return false;
  }
  const int width = client.right, height = client.bottom;
  if (width <= 0 || height <= 0) return false;
  DibSurface frame(width, height);
  if (!frame.pixels) return false;
  GlyphMask mask;
  std::fill_n(frame.pixels, static_cast<size_t>(width) * height, BgraPixel{});

  SYSTEMTIME now{};
  GetLocalTime(&now);
  const std::wstring day = FormatWeekday(now);
  const std::wstring plainDate = FormatDate(now);
  const std::wstring plainTime = FormatTime(now);
  const std::wstring date = g_settings.mondDateTimeStyle ? MondDate(plainDate) : plainDate;
  const std::wstring time = g_settings.mondDateTimeStyle ? MondTime(plainTime) : plainTime;
  const int shadowPadDip = g_settings.dropShadowEnabled
      ? g_settings.dropShadowBlur + g_settings.dropShadowDistance + 2 : 0;
  int y = ScaleVisual(10 + shadowPadDip, overlay->dpi);

  const std::vector<Row> visibleRows = VisibleRows();
  for (size_t index = 0; index < visibleRows.size(); ++index) {
    const Row row = visibleRows[index];
    const std::wstring* text = &day;
    std::wstring_view undecorated;
    int fontSize = g_settings.dayFontSize;
    int nudge = 0;
    int shadowOffsetDip = g_settings.dayShadowOffset;
    Align align = g_settings.dayAlignment;
    COLORREF textColor = g_settings.dayTextColor;
    COLORREF shadowColor = g_settings.dayShadowColor;
    const COLORREF* letterColors = g_settings.weekdayLetterColors;
    const COLORREF* letterShadowColors = g_settings.weekdayLetterShadowColors;

    if (row == Row::Date) {
      text = &date;
      if (g_settings.mondDateTimeStyle) undecorated = plainDate;
      fontSize = DateTimeFontSize(g_settings.dateFontSize);
      nudge = g_settings.dateLeftOffset;
      shadowOffsetDip = g_settings.dateShadowOffset;
      align = g_settings.dateAlignment;
      textColor = g_settings.dateTextColor;
      shadowColor = g_settings.dateShadowColor;
      letterColors = g_settings.dateLetterColors;
      letterShadowColors = g_settings.dateLetterShadowColors;
    } else if (row == Row::Time) {
      text = &time;
      if (g_settings.mondDateTimeStyle) undecorated = plainTime;
      fontSize = DateTimeFontSize(g_settings.timeFontSize);
      nudge = g_settings.timeLeftOffset;
      shadowOffsetDip = g_settings.timeShadowOffset;
      align = g_settings.timeAlignment;
      textColor = g_settings.timeTextColor;
      shadowColor = g_settings.timeShadowColor;
      letterColors = g_settings.timeLetterColors;
      letterShadowColors = g_settings.timeLetterShadowColors;
    }

    const RowStyle style = StyleForRow(overlay, row);
    const RowLayout layout = LayoutRow(frame.dc, *text, style);
    const int anchorX = AnchorX(overlay, width, align) -
        ScaleVisual(nudge, overlay->dpi);
    const int startX = StartXForRow(anchorX, layout.width, align);
    const int shadowOffset = ScaleVisual(shadowOffsetDip, overlay->dpi);
    if (g_settings.showShadows && shadowOffset > 0) {
      DrawRow(frame, mask, *text, layout, style, startX + shadowOffset,
          y + shadowOffset, letterShadowColors, shadowColor, undecorated);
    }
    DrawRow(frame, mask, *text, layout, style, startX, y, letterColors,
            textColor, undecorated);

    y += ScaleVisual(fontSize, overlay->dpi);
    if (index + 1 < visibleRows.size()) {
      y += ScaleVisual(index == 0 ? g_settings.gapDayToDate
                            : g_settings.gapDateToTime,
          overlay->dpi);
    }
  }
  if (g_settings.dropShadowEnabled && g_settings.dropShadowOpacity > 0) {
    // Build a soft shadow from the completed clock alpha, then composite the
    // original premultiplied text above it. The row shadows remain independent.
    const int radius = std::clamp(ScaleVisual(g_settings.dropShadowBlur,
                                               overlay->dpi), 0, 48);
    const int distance = ScaleVisual(g_settings.dropShadowDistance, overlay->dpi);
    const double radians = g_settings.dropShadowAngle * 3.14159265358979323846 / 180.0;
    const int dx = static_cast<int>(std::lround(std::cos(radians) * distance));
    const int dy = static_cast<int>(std::lround(std::sin(radians) * distance));
    const size_t pixelCount = static_cast<size_t>(width) * height;
    std::vector<unsigned char> alpha(pixelCount), temp(pixelCount), blurred(pixelCount);
    for (size_t i = 0; i < pixelCount; ++i) alpha[i] = frame.pixels[i].alpha;
    if (radius > 0) {
      for (int row = 0; row < height; ++row) {
        unsigned sum = 0;
        for (int x = -radius; x <= width + radius - 1; ++x) {
          const int addX = x + radius;
          const int removeX = x - radius - 1;
          if (addX >= 0 && addX < width) sum += alpha[static_cast<size_t>(row) * width + addX];
          if (removeX >= 0 && removeX < width) sum -= alpha[static_cast<size_t>(row) * width + removeX];
          if (x >= 0 && x < width) temp[static_cast<size_t>(row) * width + x] =
              static_cast<unsigned char>(sum / (2 * radius + 1));
        }
      }
      for (int x = 0; x < width; ++x) {
        unsigned sum = 0;
        for (int y = -radius; y <= height + radius - 1; ++y) {
          const int addY = y + radius;
          const int removeY = y - radius - 1;
          if (addY >= 0 && addY < height) sum += temp[static_cast<size_t>(addY) * width + x];
          if (removeY >= 0 && removeY < height) sum -= temp[static_cast<size_t>(removeY) * width + x];
          if (y >= 0 && y < height) blurred[static_cast<size_t>(y) * width + x] =
              static_cast<unsigned char>(sum / (2 * radius + 1));
        }
      }
    } else {
      blurred = std::move(alpha);
    }

    DibSurface composited(width, height);
    if (composited.pixels) {
      const unsigned opacity = static_cast<unsigned>(std::clamp(g_settings.dropShadowOpacity, 0, 100) * 255 / 100);
      const int colorX = GetRValue(g_settings.dropShadowColor);
      const int colorY = GetGValue(g_settings.dropShadowColor);
      const int colorZ = GetBValue(g_settings.dropShadowColor);
      for (int y = 0; y < height; ++y) for (int x = 0; x < width; ++x) {
        const int sx = x - dx, sy = y - dy;
        const unsigned shadowAlpha = sx >= 0 && sx < width && sy >= 0 && sy < height
            ? static_cast<unsigned>(blurred[static_cast<size_t>(sy) * width + sx]) * opacity / 255 : 0;
        const BgraPixel& fg = frame.pixels[static_cast<size_t>(y) * width + x];
        const unsigned inv = 255 - fg.alpha;
        BgraPixel& out = composited.pixels[static_cast<size_t>(y) * width + x];
        out.alpha = static_cast<BYTE>(fg.alpha + shadowAlpha * inv / 255);
        out.blue = static_cast<BYTE>(fg.blue + colorZ * shadowAlpha * inv / (255 * 255));
        out.green = static_cast<BYTE>(fg.green + colorY * shadowAlpha * inv / (255 * 255));
        out.red = static_cast<BYTE>(fg.red + colorX * shadowAlpha * inv / (255 * 255));
      }
      POINT source{0, 0};
      SIZE size{width, height};
      BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
      return UpdateLayeredWindow(hwnd, nullptr, &position, &size, composited.dc, &source,
                                 0, &blend, ULW_ALPHA) != FALSE;
    }
  }
  POINT source{0, 0};
  SIZE size{width, height};
  BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
  return UpdateLayeredWindow(hwnd, nullptr, &position, &size, frame.dc, &source,
                             0, &blend, ULW_ALPHA) != FALSE;
}

static long long ClockStamp(const SYSTEMTIME& st) {
  long long stamp = (static_cast<long long>(st.wYear) * 400 +
      st.wMonth * 32 + st.wDay) * 86400LL + st.wHour * 3600 + st.wMinute * 60;
  if (g_settings.showSeconds) stamp += st.wSecond;
  return stamp;
}

static void UpdateClock(bool force = false) {
  SYSTEMTIME now{};
  GetLocalTime(&now);
  const long long stamp = ClockStamp(now);
  if (!force && stamp == g_currentStamp) return;
  g_currentStamp = stamp;
  for (Overlay* overlay : g_overlays) Paint(overlay);
}

// Arms a one-shot timer for just after the next second (or minute) boundary,
// so the display flips over in step with the system clock.
static void ScheduleClockTick() {
  HWND controller = g_controller.load();
  if (!controller) return;
  SYSTEMTIME now{};
  GetLocalTime(&now);
  UINT delay = 1000 - std::min<UINT>(now.wMilliseconds, 999);
  if (!g_settings.showSeconds) delay += (59 - std::min<UINT>(now.wSecond, 59)) * 1000;
  SetTimer(controller, kClockTimerId, delay + 15, nullptr);
}

// ---------------------------------------------------------------------------
// Positions

static std::wstring PerMonitorValueName(const wchar_t* prefix,
                                        const std::wstring& monitorKey) {
  return std::wstring(prefix) + L"_" + monitorKey;
}

static void SavePerMonitorPosition(const Overlay* overlay) {
  Wh_SetIntValue(PerMonitorValueName(L"offsetX", overlay->monitorKey).c_str(),
      overlay->offsetX);
  Wh_SetIntValue(PerMonitorValueName(L"offsetY", overlay->monitorKey).c_str(),
      overlay->offsetY);
  Wh_SetIntValue(
      PerMonitorValueName(L"positionGeneration", overlay->monitorKey).c_str(),
      g_positionGeneration);
}

static void LoadPositionFor(Overlay* overlay) {
  overlay->offsetX = g_settings.offsetX;
  overlay->offsetY = g_settings.offsetY;
  if (g_settings.syncPositions) return;
  const int generation = Wh_GetIntValue(
      PerMonitorValueName(L"positionGeneration", overlay->monitorKey).c_str(), -1);
  if (generation != g_positionGeneration) return;
  overlay->offsetX = Wh_GetIntValue(
      PerMonitorValueName(L"offsetX", overlay->monitorKey).c_str(),
      g_settings.offsetX);
  overlay->offsetY = Wh_GetIntValue(
      PerMonitorValueName(L"offsetY", overlay->monitorKey).c_str(),
      g_settings.offsetY);
}

static POINT MonitorCenter(const RECT& rect) {
  return {rect.left + (rect.right - rect.left) / 2,
          rect.top + (rect.bottom - rect.top) / 2};
}

static void DestroyOverlays() {
  for (Overlay* overlay : g_overlays) {
    if (overlay->hwnd) DestroyWindow(overlay->hwnd);
    DeleteFonts(overlay);
    delete overlay;
  }
  g_overlays.clear();
}

static void OnOverlayMoved(Overlay* overlay) {
  HWND hwnd = overlay->hwnd;
  RECT windowRect{};
  if (!GetWindowRect(hwnd, &windowRect)) return;
  const int windowWidth = windowRect.right - windowRect.left;
  const int refX = windowRect.left + ReferenceX(overlay, windowWidth);
  const int refY = MonitorCenter(windowRect).y;

  if (!g_settings.syncPositions) {
    // Independent: measure against this overlay's own monitor, even if it
    // has been dragged partly onto another one.
    const POINT center = MonitorCenter(overlay->monitorRect);
    const int dpi = static_cast<int>(overlay->dpi);
    overlay->offsetX = MulDiv(refX - center.x, 96, dpi);
    overlay->offsetY = MulDiv(refY - center.y, 96, dpi);
    return;
  }

  MONITORINFO info{sizeof(info)};
  HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
  if (!GetMonitorInfoW(monitor, &info)) return;
  const POINT center = MonitorCenter(info.rcMonitor);
  const int dpi = static_cast<int>(GetMonitorDpi(monitor, nullptr));
  g_settings.offsetX = MulDiv(refX - center.x, 96, dpi);
  g_settings.offsetY = MulDiv(refY - center.y, 96, dpi);
  overlay->offsetX = g_settings.offsetX;
  overlay->offsetY = g_settings.offsetY;

  for (Overlay* other : g_overlays) {
    if (other == overlay || !IsWindow(other->hwnd)) continue;
    MONITORINFO otherInfo{sizeof(otherInfo)};
    RECT otherRect{};
    HMONITOR otherMonitor = MonitorFromWindow(
        other->hwnd, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoW(otherMonitor, &otherInfo) ||
        !GetWindowRect(other->hwnd, &otherRect)) {
      continue;
    }
    const POINT otherCenter = MonitorCenter(otherInfo.rcMonitor);
    const int otherWidth = otherRect.right - otherRect.left;
    const int otherX = otherCenter.x + Scale(g_settings.offsetX, other->dpi) -
        ReferenceX(other, otherWidth);
    const int otherY = otherCenter.y + Scale(g_settings.offsetY, other->dpi) -
        (otherRect.bottom - otherRect.top) / 2;
    other->offsetX = g_settings.offsetX;
    other->offsetY = g_settings.offsetY;
    SetWindowPos(other->hwnd, nullptr, otherX, otherY, 0, 0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
  }
}

static SIZE MeasureOverlay(Overlay* overlay);

static RECT CenteredBounds(const RECT& original, SIZE size) {
  const POINT center = MonitorCenter(original);
  const LONG left = center.x - size.cx / 2;
  const LONG top = center.y - size.cy / 2;
  return {left, top, left + size.cx, top + size.cy};
}

static bool ResizeClock(int percent) {
  const int previousPercent = g_settings.sizePercent;
  if (percent == previousPercent) return false;

  struct PreviousLayout {
    Overlay* overlay;
    RECT bounds;
    int padding;
  };
  std::vector<PreviousLayout> layouts;
  layouts.reserve(g_overlays.size());
  for (Overlay* overlay : g_overlays) {
    RECT bounds;
    if (!GetWindowRect(overlay->hwnd, &bounds)) return false;
    layouts.push_back({overlay, bounds, overlay->edgePad});
  }

  g_settings.sizePercent = percent;
  for (const auto& layout : layouts) {
    const SIZE size = MeasureOverlay(layout.overlay);
    const RECT bounds = CenteredBounds(layout.bounds, size);
    if (size.cx > 0 && size.cy > 0 && Paint(layout.overlay, &bounds)) continue;

    g_settings.sizePercent = previousPercent;
    for (const auto& old : layouts) {
      CreateFonts(old.overlay);
      old.overlay->edgePad = old.padding;
      Paint(old.overlay, &old.bounds);
    }
    return false;
  }
  return true;
}

static bool KeyDown(int key) {
  return (GetAsyncKeyState(key) & 0x8000) != 0;
}

static void RefreshDragInput() {
  const bool clickThrough = g_settings.lockWidgetPosition ||
                            (!g_drag.overlay && !KeyDown(VK_MENU));
  for (Overlay* overlay : g_overlays) {
    const LONG_PTR style = GetWindowLongPtrW(overlay->hwnd, GWL_EXSTYLE);
    if (((style & WS_EX_TRANSPARENT) != 0) == clickThrough) continue;
    SetWindowLongPtrW(overlay->hwnd, GWL_EXSTYLE, style ^ WS_EX_TRANSPARENT);
  }
}

static void UpdateIdleGestureTimer() {
  if (HWND controller = g_controller.load()) {
    if (g_gestureTracking && !g_settings.lockWidgetPosition && !g_drag.overlay) {
      // Only poll Alt while idle to arm the otherwise click-through overlays.
      SetTimer(controller, kIdleGestureTimerId, kIdleGestureIntervalMs, nullptr);
    } else {
      KillTimer(controller, kIdleGestureTimerId);
    }
  }
}

static void SavePosition(const Overlay* overlay) {
  if (g_settings.syncPositions) {
    Wh_SetIntValue(L"offsetX", g_settings.offsetX);
    Wh_SetIntValue(L"offsetY", g_settings.offsetY);
  } else {
    SavePerMonitorPosition(overlay);
  }
  Wh_SetIntValue(L"offsetXSetting", g_positionSettingX);
  Wh_SetIntValue(L"offsetYSetting", g_positionSettingY);
}

static void FinishDrag(bool save = true) {
  const Drag finished = g_drag;
  if (!finished.overlay) return;
  g_drag = {};
  if (HWND controller = g_controller.load()) KillTimer(controller, kGestureTimerId);
  if (GetCapture() == finished.overlay->hwnd) ReleaseCapture();
  if (save && finished.changed) {
    if (finished.resize) {
      Wh_SetIntValue(L"widgetSizePercent", g_settings.sizePercent);
      Wh_SetIntValue(L"widgetSizeSetting", g_sizeSetting);
    }
    if (finished.resize && !g_settings.syncPositions) {
      for (Overlay* overlay : g_overlays) {
        OnOverlayMoved(overlay);
        SavePosition(overlay);
      }
    } else {
      OnOverlayMoved(finished.overlay);
      SavePosition(finished.overlay);
    }
  }
  RefreshDragInput();
  UpdateIdleGestureTimer();
}

static int DragSize(Drag& drag, POINT cursor) {
  const double dx = cursor.x - drag.cursor.x;
  const double dy = cursor.y - drag.cursor.y;
  if (!drag.directionX && !drag.directionY) {
    // If the grab started in the centre, right/down grows and left/up shrinks.
    if (std::max(std::abs(dx), std::abs(dy)) < 3) return drag.startSize;
    drag.directionX = std::abs(dx) >= std::abs(dy) ? 1 : 0;
    drag.directionY = 1 - drag.directionX;
  }
  const POINT center = MonitorCenter(drag.startRect);
  const double grabRadius = std::hypot(drag.cursor.x - center.x, drag.cursor.y - center.y);
  const double lever = std::max({32.0, grabRadius,
      (drag.startRect.bottom - drag.startRect.top) / 2.0});
  const double scale = 1 + (dx * drag.directionX + dy * drag.directionY) / lever;
  return static_cast<int>(std::lround(std::clamp(scale * drag.startSize,
      static_cast<double>(kMinSizePercent), static_cast<double>(kMaxSizePercent))));
}

static void BeginDrag(Overlay* overlay, bool resize) {
  HWND controller = g_controller.load();
  if (!controller || !g_gestureTracking || g_settings.lockWidgetPosition ||
      g_drag.overlay) {
    return;
  }
  Drag drag;
  if (!GetCursorPos(&drag.cursor) || !GetWindowRect(overlay->hwnd, &drag.startRect)) return;
  drag.overlay = overlay;
  drag.resize = resize;
  drag.startSize = g_settings.sizePercent;
  // Mouse messages follow the logical mapping; GetAsyncKeyState is physical.
  drag.primaryButton = GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON;
  const POINT center = MonitorCenter(drag.startRect);
  const double x = drag.cursor.x - center.x, y = drag.cursor.y - center.y;
  const double radius = std::hypot(x, y);
  if (radius >= 12) {
    drag.directionX = x / radius;
    drag.directionY = y / radius;
  }
  if (!SetTimer(controller, kGestureTimerId, kDragIntervalMs, nullptr)) return;
  g_drag = drag;
  UpdateIdleGestureTimer();
  SetCapture(overlay->hwnd);
}

static void UpdateDrag() {
  Overlay* overlay = g_drag.overlay;
  if (!overlay) return;
  POINT cursor;
  if (!GetCursorPos(&cursor)) return;
  if (g_drag.resize) {
    if (ResizeClock(DragSize(g_drag, cursor))) g_drag.changed = true;
    return;
  }
  const int x = g_drag.startRect.left + cursor.x - g_drag.cursor.x;
  const int y = g_drag.startRect.top + cursor.y - g_drag.cursor.y;
  RECT current;
  if (GetWindowRect(overlay->hwnd, &current) && (x != current.left || y != current.top) &&
      SetWindowPos(overlay->hwnd, nullptr, x, y, 0, 0,
                   SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE)) {
    g_drag.changed = true;
    OnOverlayMoved(overlay);
  }
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  Overlay* overlay = reinterpret_cast<Overlay*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
  if (msg == WM_NCCREATE) {
    auto create = reinterpret_cast<CREATESTRUCTW*>(lp);
    overlay = static_cast<Overlay*>(create->lpCreateParams);
    overlay->hwnd = hwnd;
    SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(overlay));
  }
  switch (msg) {
    case WM_MOUSEACTIVATE:
      return MA_NOACTIVATE;
    case WM_NCHITTEST:
      return !g_settings.lockWidgetPosition && KeyDown(VK_MENU) ? HTCLIENT : HTTRANSPARENT;
    case WM_LBUTTONDOWN:
      if (overlay && !g_settings.lockWidgetPosition && KeyDown(VK_MENU))
        BeginDrag(overlay, KeyDown(VK_CONTROL));
      return 0;
    case WM_LBUTTONUP:
      if (g_drag.overlay == overlay) {
        UpdateDrag();
        FinishDrag();
      }
      return 0;
    case WM_CANCELMODE:
    case WM_CAPTURECHANGED:
      if (g_drag.overlay == overlay) FinishDrag();
      return 0;
    case WM_WINDOWPOSCHANGING: {
      auto position = reinterpret_cast<WINDOWPOS*>(lp);
      if (position) position->flags |= SWP_NOZORDER;
      break;
    }
    case WM_DPICHANGED:
      if (HWND controller = g_controller.load())
        SetTimer(controller, kRelayoutTimerId, 300, nullptr);
      return 0;
    case WM_DESTROY:
      if (g_drag.overlay == overlay) FinishDrag(false);
      return 0;
    case WM_NCDESTROY:
      SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
      break;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

// ---------------------------------------------------------------------------
// Monitors and overlay creation

struct MonitorEntry {
  HMONITOR handle = nullptr;
  MONITORINFOEXW info{};
};

static BOOL CALLBACK CollectMonitor(HMONITOR monitor, HDC, LPRECT, LPARAM lp) {
  MonitorEntry entry;
  entry.handle = monitor;
  entry.info.cbSize = sizeof(entry.info);
  if (GetMonitorInfoW(monitor, &entry.info))
    reinterpret_cast<std::vector<MonitorEntry>*>(lp)->push_back(entry);
  return TRUE;
}

// Storage key for a monitor's saved position. DISPLAYn names can be
// renumbered on dock/undock or driver changes, so prefer a hash of the
// monitor's device interface path, which stays with the physical display.
static std::wstring MonitorKey(const MonitorEntry& entry) {
  DISPLAY_DEVICEW device{};
  device.cb = sizeof(device);
  if (EnumDisplayDevicesW(entry.info.szDevice, 0, &device,
                          EDD_GET_DEVICE_INTERFACE_NAME) &&
      device.DeviceID[0]) {
    unsigned long long hash = 1469598103934665603ULL;  // FNV-1a
    for (const wchar_t* c = device.DeviceID; *c; ++c) {
      hash ^= static_cast<unsigned long long>(towlower(*c));
      hash *= 1099511628211ULL;
    }
    wchar_t key[32];
    swprintf_s(key, L"mon%016llx", hash);
    return key;
  }
  std::wstring name = entry.info.szDevice;
  const size_t slash = name.find_last_of(L'\\');
  name = slash == std::wstring::npos ? name : name.substr(slash + 1);
  return name.empty() ? L"DISPLAY" : name;
}

// "\\.\DISPLAY2" -> 2. This is Windows' internal display number; it usually
// matches Settings > Display > Identify, but not always.
static int MonitorNumber(const MonitorEntry& entry) {
  const std::wstring device = entry.info.szDevice;
  size_t end = device.size();
  size_t start = end;
  while (start > 0 && iswdigit(device[start - 1])) --start;
  return start < end ? _wtoi(device.c_str() + start) : 0;
}

static std::vector<MonitorEntry> SelectedMonitors() {
  std::vector<MonitorEntry> all;
  EnumDisplayMonitors(nullptr, nullptr, CollectMonitor,
      reinterpret_cast<LPARAM>(&all));
  if (g_settings.monitorMode == MonitorMode::All || all.empty()) return all;

  std::vector<MonitorEntry> selected;
  for (const MonitorEntry& entry : all) {
    if (g_settings.monitorMode == MonitorMode::Number &&
        MonitorNumber(entry) == g_settings.monitorNumber) {
      selected.push_back(entry);
      break;
    }
  }
  if (selected.empty()) {
    for (const MonitorEntry& entry : all) {
      if (entry.info.dwFlags & MONITORINFOF_PRIMARY) {
        selected.push_back(entry);
        break;
      }
    }
  }
  if (selected.empty()) selected.push_back(all.front());
  return selected;
}

static SIZE MeasureOverlay(Overlay* overlay) {
  CreateFonts(overlay);
  HDC measureDc = CreateCompatibleDC(nullptr);
  if (!measureDc) return {};

  // Widest possible content for each visible row, so the window never needs
  // to resize as the text changes.
  int contentWidth = 0;
  if (g_settings.showWeekday) {
    const RowStyle style = StyleForRow(overlay, Row::Day);
    for (const wchar_t* name : kWeekdays)
      contentWidth = std::max(contentWidth, LayoutRow(measureDc, name, style).width);
  }
  const int dateNudge = std::abs(ScaleVisual(g_settings.dateLeftOffset, overlay->dpi));
  const int timeNudge = std::abs(ScaleVisual(g_settings.timeLeftOffset, overlay->dpi));
  int nudge = 0;
  if (g_settings.showDate) {
    const RowStyle style = StyleForRow(overlay, Row::Date);
    for (const wchar_t* month : kMonths) {
      std::wstring sample = std::wstring(L"00 ") + month + L" 0000";
      if (g_settings.mondDateTimeStyle) sample = MondDate(std::move(sample));
      contentWidth = std::max(contentWidth,
          LayoutRow(measureDc, sample, style).width);
    }
    nudge = std::max(nudge, dateNudge);
  }
  if (g_settings.showTime) {
    const RowStyle style = StyleForRow(overlay, Row::Time);
    std::vector<std::wstring> samples;
    if (g_settings.timeFormat24) {
      samples = {g_settings.showSeconds ? L"00:00:00" : L"00:00"};
    } else if (g_settings.showSeconds) {
      samples = {L"00:00:00 AM", L"00:00:00 PM"};
    } else {
      samples = {L"00:00 AM", L"00:00 PM"};
    }
    for (std::wstring& sample : samples) {
      if (g_settings.mondDateTimeStyle) sample = MondTime(sample);
      contentWidth = std::max(contentWidth,
          LayoutRow(measureDc, sample, style).width);
    }
    nudge = std::max(nudge, timeNudge);
  }
  DeleteDC(measureDc);

  const int shadowPadDip = g_settings.dropShadowEnabled
      ? g_settings.dropShadowBlur + g_settings.dropShadowDistance + 2 : 0;
  overlay->edgePad = ScaleVisual(kEdgePaddingDip + shadowPadDip, overlay->dpi) + nudge;
  const int width = std::max(contentWidth, ScaleVisual(48, overlay->dpi)) +
      2 * overlay->edgePad;
  const int visibleRows = static_cast<int>(g_settings.showWeekday) +
      static_cast<int>(g_settings.showDate) +
      static_cast<int>(g_settings.showTime);
  int heightDip = 40;
  if (g_settings.showWeekday) heightDip += g_settings.dayFontSize;
  if (g_settings.showDate) heightDip += DateTimeFontSize(g_settings.dateFontSize);
  if (g_settings.showTime) heightDip += DateTimeFontSize(g_settings.timeFontSize);
  if (visibleRows > 1) {
    heightDip += g_settings.gapDayToDate;
    if (visibleRows > 2) heightDip += g_settings.gapDateToTime;
  }
  heightDip += shadowPadDip * 2;
  return {width, ScaleVisual(heightDip, overlay->dpi)};
}

static void CreateOverlay(const MonitorEntry& monitor) {
  auto overlay = new Overlay;
  overlay->dpi = GetMonitorDpi(monitor.handle, nullptr);
  overlay->monitorKey = MonitorKey(monitor);
  overlay->monitorRect = monitor.info.rcMonitor;
  const SIZE size = MeasureOverlay(overlay);
  if (size.cx <= 0 || size.cy <= 0) {
    DeleteFonts(overlay);
    delete overlay;
    return;
  }
  const int width = size.cx, height = size.cy;
  LoadPositionFor(overlay);
  const POINT center = MonitorCenter(monitor.info.rcMonitor);
  const int x = center.x + Scale(overlay->offsetX, overlay->dpi) -
      ReferenceX(overlay, width);
  const int y = center.y + Scale(overlay->offsetY, overlay->dpi) - height / 2;
  const DWORD extendedStyle =
      WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT;
  overlay->hwnd = CreateWindowExW(extendedStyle, kWindowClass,
    L"Mond Desktop Clock", WS_POPUP, x, y, width, height,
    nullptr, nullptr, g_hinstance, overlay);
  if (overlay->hwnd) {
    g_overlays.push_back(overlay);
    ShowWindow(overlay->hwnd, SW_SHOWNOACTIVATE);
    Paint(overlay);
  } else {
    DeleteFonts(overlay);
    delete overlay;
  }
}

static void RebuildOverlays() {
  if (g_rebuilding) return;
  g_rebuilding = true;
  DestroyOverlays();
  for (const MonitorEntry& monitor : SelectedMonitors()) CreateOverlay(monitor);
  RefreshDragInput();
  PlaceOverlaysOnDesktop(DesktopIsRaised(g_controller.load()));
  SYSTEMTIME now{};
  GetLocalTime(&now);
  g_currentStamp = ClockStamp(now);
  g_rebuilding = false;
}

// ---------------------------------------------------------------------------
// Settings

static void LoadLetterColors(const wchar_t* group, size_t count,
                             COLORREF textColor, COLORREF shadowColor,
                             COLORREF* colors, COLORREF* shadows) {
  std::fill_n(colors, kMaxHeaderCharacters, textColor);
  std::fill_n(shadows, kMaxHeaderCharacters, shadowColor);
  for (size_t i = 0; i < count; ++i) {
    wchar_t name[96];
    swprintf_s(name, L"customLetterStyles.%s.color%u", group,
               static_cast<unsigned>(i + 1));
    colors[i] = LoadColorSetting(name, textColor);
    swprintf_s(name, L"customLetterStyles.%s.shadow%u", group,
               static_cast<unsigned>(i + 1));
    shadows[i] = LoadColorSetting(name, shadowColor);
  }
}

static void LoadSettings() {
  // Layout
  g_settings.mainHeading = LoadStringSetting(L"mainHeading", L"day");
  if (g_settings.mainHeading != L"day" &&
      g_settings.mainHeading != L"date" &&
      g_settings.mainHeading != L"time") {
    g_settings.mainHeading = L"day";
  }
  g_settings.alignment = ParseAlign(
      LoadStringSetting(L"alignment", L"center"), Align::Center);
  g_settings.showWeekday = Wh_GetIntSetting(L"showWeekday") != 0;
  g_settings.showDate = Wh_GetIntSetting(L"showDate") != 0;
  g_settings.showTime = Wh_GetIntSetting(L"showTime") != 0;
  g_settings.timeFormat24 = Wh_GetIntSetting(L"timeFormat24") != 0;
  g_settings.showSeconds = Wh_GetIntSetting(L"showSeconds") != 0;
  g_settings.mondDateTimeStyle = Wh_GetIntSetting(L"mondDateTimeStyle") != 0;
  g_settings.showShadows = Wh_GetIntSetting(L"showShadows") != 0;
  g_settings.dropShadowEnabled = Wh_GetIntSetting(L"dropShadowEnabled") != 0;
  g_settings.dropShadowOpacity = std::clamp(Wh_GetIntSetting(L"dropShadowOpacity"), 0, 100);
  g_settings.dropShadowAngle = ((Wh_GetIntSetting(L"dropShadowAngle") % 360) + 360) % 360;
  g_settings.dropShadowDistance = std::clamp(Wh_GetIntSetting(L"dropShadowDistance"), 0, 100);
  g_settings.dropShadowBlur = std::clamp(Wh_GetIntSetting(L"dropShadowBlur"), 0, 48);
  g_settings.dropShadowColor = LoadColorSetting(L"dropShadowColor", RGB(0, 0, 0));
  g_settings.gapDayToDate = std::clamp(Wh_GetIntSetting(L"gapDayToDate"), 0, 200);
  g_settings.gapDateToTime = std::clamp(Wh_GetIntSetting(L"gapDateToTime"), 0, 200);

  // Placement
  const std::wstring monitorMode = LoadStringSetting(L"monitorMode", L"all");
  g_settings.monitorMode = monitorMode == L"primary" ? MonitorMode::Primary
      : monitorMode == L"number" ? MonitorMode::Number
      : MonitorMode::All;
  g_settings.monitorNumber = std::max(1, Wh_GetIntSetting(L"monitorNumber"));
  g_settings.syncPositions = Wh_GetIntSetting(L"syncPositions") != 0;
  g_settings.lockWidgetPosition = Wh_GetIntSetting(L"lockWidgetPosition") != 0;
  const int configuredSize = Wh_GetIntSetting(L"widgetSizePercent");
  g_sizeSetting = std::clamp(configuredSize ? configuredSize : 100,
                             kMinSizePercent, kMaxSizePercent);
  if (Wh_GetIntValue(L"widgetSizeSetting", g_sizeSetting) != g_sizeSetting) {
    Wh_DeleteValue(L"widgetSizePercent");
    Wh_SetIntValue(L"widgetSizeSetting", g_sizeSetting);
  }
  g_settings.sizePercent = std::clamp(Wh_GetIntValue(L"widgetSizePercent", g_sizeSetting),
                                     kMinSizePercent, kMaxSizePercent);

  const int configuredOffsetX = Wh_GetIntSetting(L"offsetX");
  const int configuredOffsetY = Wh_GetIntSetting(L"offsetY");
  int savedOffsetXSetting = Wh_GetIntValue(L"offsetXSetting", configuredOffsetX);
  int savedOffsetYSetting = Wh_GetIntValue(L"offsetYSetting", configuredOffsetY);
  if (Wh_GetIntValue(L"positionSettingsVersion", 0) == 0) {
    Wh_SetIntValue(L"offsetXSetting", configuredOffsetX);
    Wh_SetIntValue(L"offsetYSetting", configuredOffsetY);
    Wh_SetIntValue(L"positionSettingsVersion", 1);
    savedOffsetXSetting = configuredOffsetX;
    savedOffsetYSetting = configuredOffsetY;
  }
  g_positionGeneration = Wh_GetIntValue(L"positionGeneration", 0);
  if (configuredOffsetX != savedOffsetXSetting ||
      configuredOffsetY != savedOffsetYSetting) {
    // The offset setting was edited: discard dragged positions, both the
    // shared one and every per-monitor one.
    Wh_DeleteValue(L"offsetX");
    Wh_DeleteValue(L"offsetY");
    Wh_SetIntValue(L"offsetXSetting", configuredOffsetX);
    Wh_SetIntValue(L"offsetYSetting", configuredOffsetY);
    ++g_positionGeneration;
    Wh_SetIntValue(L"positionGeneration", g_positionGeneration);
  }
  g_positionSettingX = configuredOffsetX;
  g_positionSettingY = configuredOffsetY;
  g_settings.offsetX = Wh_GetIntValue(L"offsetX", configuredOffsetX);
  g_settings.offsetY = Wh_GetIntValue(L"offsetY", configuredOffsetY);

  // Weekday
  g_settings.dayFontFamily = LoadFontFamily(
      L"dayFontFamily", L"dayCustomFontFamily", L"Anurati");
  g_settings.dayFontSize = std::clamp(Wh_GetIntSetting(L"dayFontSize"), 12, 300);
  g_settings.dayBold = Wh_GetIntSetting(L"dayBold") != 0;
  g_settings.dayItalic = Wh_GetIntSetting(L"dayItalic") != 0;
  g_settings.dayLetterSpacing = std::clamp(Wh_GetIntSetting(L"dayLetterSpacing"), 0, 200);
  g_settings.dayAlignment = ParseAlign(
      LoadStringSetting(L"dayAlignment", L"default"), g_settings.alignment);
  g_settings.dayTextColor = LoadColorSetting(L"dayTextColor", RGB(255, 255, 255));
  g_settings.dayShadowColor = LoadColorSetting(L"dayShadowColor", RGB(64, 64, 64));
  g_settings.dayShadowOffset = LoadShadowOffset(L"dayShadowOffset", 2);

  // Date
  g_settings.dateFontFamily = LoadFontFamily(
      L"dateFontFamily", L"dateCustomFontFamily", L"Quicksand");
  g_settings.dateFontSize = std::clamp(Wh_GetIntSetting(L"dateFontSize"), 8, 100);
  g_settings.dateBold = Wh_GetIntSetting(L"dateBold") != 0;
  g_settings.dateItalic = Wh_GetIntSetting(L"dateItalic") != 0;
  g_settings.dateLetterSpacing = std::clamp(Wh_GetIntSetting(L"dateLetterSpacing"), 0, 50);
  g_settings.dateAlignment = ParseAlign(
      LoadStringSetting(L"dateAlignment", L"default"), g_settings.alignment);
  g_settings.dateLeftOffset = Wh_GetIntSetting(L"dateLeftOffset");
  g_settings.dateTextColor = LoadColorSetting(L"dateTextColor", RGB(255, 255, 255));
  g_settings.dateShadowColor = LoadColorSetting(L"dateShadowColor", RGB(64, 64, 64));
  g_settings.dateShadowOffset = LoadShadowOffset(L"dateShadowOffset", 2);

  // Time
  g_settings.timeFontFamily = LoadFontFamily(
      L"timeFontFamily", L"timeCustomFontFamily", L"Quicksand");
  g_settings.timeFontSize = std::clamp(Wh_GetIntSetting(L"timeFontSize"), 8, 100);
  g_settings.timeBold = Wh_GetIntSetting(L"timeBold") != 0;
  g_settings.timeItalic = Wh_GetIntSetting(L"timeItalic") != 0;
  g_settings.timeLetterSpacing = std::clamp(Wh_GetIntSetting(L"timeLetterSpacing"), 0, 50);
  g_settings.timeAlignment = ParseAlign(
      LoadStringSetting(L"timeAlignment", L"default"), g_settings.alignment);
  g_settings.timeLeftOffset = Wh_GetIntSetting(L"timeLeftOffset");
  g_settings.timeTextColor = LoadColorSetting(L"timeTextColor", RGB(255, 255, 255));
  g_settings.timeShadowColor = LoadColorSetting(L"timeShadowColor", RGB(64, 64, 64));
  g_settings.timeShadowOffset = LoadShadowOffset(L"timeShadowOffset", 2);

  // Per-letter
  LoadLetterColors(L"weekday", kWeekdayCharacterCount,
      g_settings.dayTextColor, g_settings.dayShadowColor,
      g_settings.weekdayLetterColors, g_settings.weekdayLetterShadowColors);
  LoadLetterColors(L"date", kDateCharacterCount,
      g_settings.dateTextColor, g_settings.dateShadowColor,
      g_settings.dateLetterColors, g_settings.dateLetterShadowColors);
  LoadLetterColors(L"time", kTimeCharacterCount,
      g_settings.timeTextColor, g_settings.timeShadowColor,
      g_settings.timeLetterColors, g_settings.timeLetterShadowColors);
}

template <size_t N>
static bool SameArray(const COLORREF (&first)[N], const COLORREF (&second)[N]) {
  return std::equal(std::begin(first), std::end(first), std::begin(second));
}

// Everything except the lock flag and the dragged position.
static bool SameAppearanceSettings(const Settings& a, const Settings& b) {
  return a.mainHeading == b.mainHeading &&
      a.alignment == b.alignment &&
      a.showWeekday == b.showWeekday &&
      a.showDate == b.showDate &&
      a.showTime == b.showTime &&
      a.timeFormat24 == b.timeFormat24 &&
      a.showSeconds == b.showSeconds &&
      a.mondDateTimeStyle == b.mondDateTimeStyle &&
      a.showShadows == b.showShadows &&
      a.dropShadowEnabled == b.dropShadowEnabled &&
      a.dropShadowOpacity == b.dropShadowOpacity &&
      a.dropShadowAngle == b.dropShadowAngle &&
      a.dropShadowDistance == b.dropShadowDistance &&
      a.dropShadowBlur == b.dropShadowBlur &&
      a.dropShadowColor == b.dropShadowColor &&
      a.sizePercent == b.sizePercent &&
      a.gapDayToDate == b.gapDayToDate &&
      a.gapDateToTime == b.gapDateToTime &&
      a.monitorMode == b.monitorMode &&
      a.monitorNumber == b.monitorNumber &&
      a.syncPositions == b.syncPositions &&
      a.dayFontFamily == b.dayFontFamily &&
      a.dayFontSize == b.dayFontSize &&
      a.dayBold == b.dayBold &&
      a.dayItalic == b.dayItalic &&
      a.dayLetterSpacing == b.dayLetterSpacing &&
      a.dayAlignment == b.dayAlignment &&
      a.dayTextColor == b.dayTextColor &&
      a.dayShadowColor == b.dayShadowColor &&
      a.dayShadowOffset == b.dayShadowOffset &&
      a.dateFontFamily == b.dateFontFamily &&
      a.dateFontSize == b.dateFontSize &&
      a.dateBold == b.dateBold &&
      a.dateItalic == b.dateItalic &&
      a.dateLetterSpacing == b.dateLetterSpacing &&
      a.dateAlignment == b.dateAlignment &&
      a.dateLeftOffset == b.dateLeftOffset &&
      a.dateTextColor == b.dateTextColor &&
      a.dateShadowColor == b.dateShadowColor &&
      a.dateShadowOffset == b.dateShadowOffset &&
      a.timeFontFamily == b.timeFontFamily &&
      a.timeFontSize == b.timeFontSize &&
      a.timeBold == b.timeBold &&
      a.timeItalic == b.timeItalic &&
      a.timeLetterSpacing == b.timeLetterSpacing &&
      a.timeAlignment == b.timeAlignment &&
      a.timeLeftOffset == b.timeLeftOffset &&
      a.timeTextColor == b.timeTextColor &&
      a.timeShadowColor == b.timeShadowColor &&
      a.timeShadowOffset == b.timeShadowOffset &&
      SameArray(a.weekdayLetterColors, b.weekdayLetterColors) &&
      SameArray(a.weekdayLetterShadowColors, b.weekdayLetterShadowColors) &&
      SameArray(a.dateLetterColors, b.dateLetterColors) &&
      SameArray(a.dateLetterShadowColors, b.dateLetterShadowColors) &&
      SameArray(a.timeLetterColors, b.timeLetterColors) &&
      SameArray(a.timeLetterShadowColors, b.timeLetterShadowColors);
}

static void ApplySettings(bool forceRebuild = false) {
  Settings previous = g_settings;
  LoadSettings();
  if (previous.lockWidgetPosition != g_settings.lockWidgetPosition)
    UpdateIdleGestureTimer();
  if (!forceRebuild &&
      previous.lockWidgetPosition != g_settings.lockWidgetPosition &&
      SameAppearanceSettings(previous, g_settings)) {
    g_settings.offsetX = previous.offsetX;
    g_settings.offsetY = previous.offsetY;
    RefreshDragInput();
    return;
  }
  RebuildOverlays();
  ScheduleClockTick();
}

static void ScheduleRebuild(HWND hwnd) {
  g_rebuildPending = true;
  SetTimer(hwnd, kRelayoutTimerId, 300, nullptr);
}

static LRESULT CALLBACK ControllerWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  if (g_taskbarCreatedMessage && msg == g_taskbarCreatedMessage) {
    g_desktopHost = FindDesktopHost();
    ScheduleRebuild(hwnd);
    return 0;
  }
  switch (msg) {
    case WM_TIMER:
      if (wp == kGestureTimerId) {
        if (g_drag.overlay) {
          if (!KeyDown(g_drag.primaryButton) || !KeyDown(VK_MENU) ||
              (g_drag.resize && !KeyDown(VK_CONTROL))) {
            FinishDrag();
          } else {
            UpdateDrag();
          }
        }
        return 0;
      }
      if (wp == kIdleGestureTimerId) {
        if (g_gestureTracking && !g_settings.lockWidgetPosition && !g_drag.overlay)
          RefreshDragInput();
        return 0;
      }
      if (wp == kClockTimerId) {
        UpdateClock();
        ScheduleClockTick();
        return 0;
      }
      if (wp == kWatchTimerId) {
        HWND host = FindDesktopHost();
        bool missingWindow = std::any_of(g_overlays.begin(), g_overlays.end(),
          [](Overlay* overlay) { return !IsWindow(overlay->hwnd); });
        if (host != g_desktopHost || missingWindow) {
          g_desktopHost = host;
          ScheduleRebuild(hwnd);
        } else {
          // Also catches desktop z-order changes without a foreground event.
          PlaceOverlaysOnDesktop(DesktopIsRaised(hwnd));
        }
        UpdateClock();
        return 0;
      }
      if (wp == kRelayoutTimerId) {
        KillTimer(hwnd, kRelayoutTimerId);
        if (g_drag.overlay) {
          SetTimer(hwnd, kRelayoutTimerId, 300, nullptr);
          return 0;
        }
        if (g_settingsUpdatePending) {
          g_settingsUpdatePending = false;
          const bool rebuild = g_rebuildPending;
          g_rebuildPending = false;
          ApplySettings(rebuild);
          return 0;
        }
        g_rebuildPending = false;
        RebuildOverlays();
        return 0;
      }
      break;
    case WM_DISPLAYCHANGE:
      g_desktopHost = FindDesktopHost();
      ScheduleRebuild(hwnd);
      return 0;
    case WM_DPICHANGED:
      ScheduleRebuild(hwnd);
      return 0;
    case WM_TIMECHANGE:
    case WM_SETTINGCHANGE:
      UpdateClock(true);
      ScheduleClockTick();
      return 0;
    case WM_POWERBROADCAST:
      if (wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND) {
        UpdateClock(true);
        ScheduleClockTick();
        return TRUE;
      }
      return 0;
    case kDesktopPlacementMessage:
      g_desktopPlacementPending = false;
      if (!g_rebuilding) PlaceOverlaysOnDesktop(DesktopIsRaised(hwnd));
      return 0;
    case kSettingsMessage:
      if (g_drag.overlay) {
        g_settingsUpdatePending = true;
        SetTimer(hwnd, kRelayoutTimerId, 300, nullptr);
        return 0;
      }
      g_settingsUpdatePending = false;
      KillTimer(hwnd, kRelayoutTimerId);
      {
        const bool rebuild = g_rebuildPending;
        g_rebuildPending = false;
        ApplySettings(rebuild);
      }
      return 0;
    case kShutdownMessage:
      KillTimer(hwnd, kWatchTimerId);
      KillTimer(hwnd, kClockTimerId);
      g_gestureTracking = false;
      KillTimer(hwnd, kGestureTimerId);
      KillTimer(hwnd, kIdleGestureTimerId);
      StopForegroundTracking();
      FinishDrag();
      DestroyOverlays();
      DestroyWindow(hwnd);
      return 0;
    case WM_DESTROY:
      g_controller.store(nullptr);
      PostQuitMessage(0);
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI UiThreadProc(void*) {
  LoadSettings();
  const std::wstring privateQuicksand = LoadRainmeterQuicksand();
  WNDCLASSW windowClass{};
  windowClass.lpfnWndProc = WndProc;
  windowClass.hInstance = g_hinstance;
  windowClass.lpszClassName = kWindowClass;
  windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
  bool windowClassRegistered = RegisterClassW(&windowClass) != 0;
  WNDCLASSW controllerClass{};
  controllerClass.lpfnWndProc = ControllerWndProc;
  controllerClass.hInstance = g_hinstance;
  controllerClass.lpszClassName = kControllerClass;
  bool controllerClassRegistered = windowClassRegistered &&
                    RegisterClassW(&controllerClass) != 0;
  if (controllerClassRegistered) {
    g_controller.store(CreateWindowExW(WS_EX_TOOLWINDOW, kControllerClass, L"",
      WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, g_hinstance, nullptr));
  }
  if (g_controller.load()) {
    SetWindowPos(g_controller.load(), HWND_BOTTOM, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    g_shcore = LoadLibraryExW(L"shcore.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (g_shcore) {
      g_getDpiForMonitor = reinterpret_cast<GetDpiForMonitor_t>(
          GetProcAddress(g_shcore, "GetDpiForMonitor"));
    }
    g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
    g_desktopHost = FindDesktopHost();
    RebuildOverlays();
    g_uiStartOk = !g_overlays.empty();
    if (g_uiStartOk) {
      SetTimer(g_controller.load(), kWatchTimerId, kWatchIntervalMs, nullptr);
      g_gestureTracking = true;
      UpdateIdleGestureTimer();
      g_foregroundHook = SetWinEventHook(
          EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
          OnForegroundChanged, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
      ScheduleClockTick();
    }
  }
  SetEvent(g_readyEvent);

  if (g_uiStartOk) {
    MSG message{};
    BOOL result;
    while ((result = GetMessageW(&message, nullptr, 0, 0)) > 0) {
      TranslateMessage(&message);
      DispatchMessageW(&message);
    }
  }
  // Also clean up when the message loop exits without kShutdownMessage.
  StopForegroundTracking();
  g_gestureTracking = false;
  DestroyOverlays();
  if (!privateQuicksand.empty()) {
    RemoveFontResourceExW(privateQuicksand.c_str(), FR_PRIVATE, nullptr);
  }
  if (HWND controller = g_controller.load()) DestroyWindow(controller);
  if (g_shcore) FreeLibrary(g_shcore);
  g_shcore = nullptr;
  g_getDpiForMonitor = nullptr;
  if (controllerClassRegistered) UnregisterClassW(kControllerClass, g_hinstance);
  if (windowClassRegistered) UnregisterClassW(kWindowClass, g_hinstance);
  return 0;
}

BOOL WhTool_ModInit() {
  if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
              GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
              reinterpret_cast<LPCWSTR>(&g_hinstance),
              &g_hinstance)) {
    return FALSE;
  }
  g_readyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_readyEvent) return FALSE;
  g_uiThread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, &g_uiThreadId);
  if (!g_uiThread) {
    CloseHandle(g_readyEvent);
    g_readyEvent = nullptr;
    return FALSE;
  }
  WaitForSingleObject(g_readyEvent, INFINITE);
  CloseHandle(g_readyEvent);
  g_readyEvent = nullptr;
  if (!g_uiStartOk) {
    WaitForSingleObject(g_uiThread, INFINITE);
    CloseHandle(g_uiThread);
    g_uiThread = nullptr;
    return FALSE;
  }
  return TRUE;
}

void WhTool_ModUninit() {
  if (g_uiThread) {
    HWND controller = g_controller.load();
    if (!controller || !PostMessageW(controller, kShutdownMessage, 0, 0)) {
      PostThreadMessageW(g_uiThreadId, WM_QUIT, 0, 0);
    }
    WaitForSingleObject(g_uiThread, INFINITE);
    CloseHandle(g_uiThread);
    g_uiThread = nullptr;
  }
}

void WhTool_ModSettingsChanged() {
  if (HWND controller = g_controller.load())
    PostMessageW(controller, kSettingsMessage, 0, 0);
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

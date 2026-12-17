// ==WindhawkMod==
// @id              macos-notifications
// @name            macOS-style Notifications
// @description     Replaces Windows notification banners with macOS Tahoe-style cards: top right, icon on the left, stacking, Time Sensitive apps
// @version         1.0.0
// @author          mdozkanji
// @github          https://github.com/mdozkanji
// @license         GPL-3.0
// @include         explorer.exe
// @include         ShellExperienceHost.exe
// @compilerOptions -lole32 -loleaut32 -ld2d1 -ldwrite -lshcore -lgdi32 -lwindowscodecs -ladvapi32 -lshell32 -ldwmapi -lwinmm
// ==/WindhawkMod==

// Derived in part from "Compact Notifications" by Wheatlay (GPL-3.0), which in turn credits "Toast auto-dismiss" by
// nikitor32 and "Notifications placement" by m417z (both GPL-3.0). This file is therefore GPL-3.0 as well.

// ==WindhawkModReadme==
/*
# macOS-style Notifications

Replaces the Windows notification banner with a card styled after macOS Tahoe.

**How it works.** Toasts are read from the notification database. For every app, the mod sets the per-app
"Show notification banners" value to off, so Windows keeps the toast in the notification center but draws no
banner. The original values are saved and restored when the mod is unloaded. A fallback hook also moves any
banner that still appears off the screen, and mutes Windows' own sound unless you choose otherwise.

**Important:** disable other mods that move the banner (e.g. "Notifications placement"). This mod has its own
placement settings, and two mods moving the same window will fight.

**Time Sensitive.** Add apps (display name, or part of the AppUserModelID) in the list. Their cards show a header,
stay at the top of the stack and stay until you dismiss them. "Show even during Do not disturb" lets them through
Focus. Toasts that declare reminder / alarm / call / urgent scenarios are treated as Time Sensitive automatically.

**Blur.** The screen behind each card is captured, blurred and saturated in software. To avoid capturing itself,
the card window is excluded from screen capture, so notifications don't appear in screenshots or recordings.
Turn "Background blur" off to change that (cards are then plain translucent).

**Clicking a card** clicks the real toast in the notification center (opened off the screen for a moment), so the
app receives its own arguments: Telegram opens the right chat, Outlook the right mail. If the toast can't be found
there, the app's window is brought forward, or the app is started.

**Options.** Move the pointer over a card and choose Options. The list holds Reply (if the toast has a reply box),
the toast's own buttons (for example "Mark as read"; pressed through the notification center), and the snooze times
(times and the "This Afternoon" / "Tomorrow" entries are in the settings). A snoozed card disappears and comes back
later as a new card; the notification stays in the notification center. Snoozed cards are forgotten if Explorer
restarts.

**Reply.** Reply is in the Options list, and only for notifications whose toast has a reply box (chat apps do this
when replies are enabled in the app). Type in the field, press Return (or the arrow) to send, Esc to
cancel. The text is put into the real toast's reply box and its Send button is pressed, through UI Automation in the
notification center, so it works only while the toast is still in the notification center. If sending fails the
field turns red and keeps your text. Typing uses the keyboard layout's characters (no IME composition yet).

**Notification Center.** Every notification you haven't dismissed by hand stays in the Notification Center after its
card has gone (also when Do not disturb or full screen hid it). Open it with the shortcut (Win+Shift+N by default),
close it with the shortcut, Esc or a click outside. It is a column of all cards, newest first, over the full height
of the screen on the side you choose; scroll with the mouse wheel. Notifications of the same app fold into a stack
(newest in front, a count on its icon): click the stack to unfold it, "Show Less" folds it back, and the X on a folded
stack clears the whole stack. After a few stacks a "N more notifications" button reveals the rest. Cards show when they
arrived. A notification leaves the center when you dismiss
it with its X button, press one of its buttons (such as Mark as read, or Reply and send), click it to open the app, or
use Clear All, or when its app takes it back. Notifications are forgotten when Explorer restarts. Dismissing here
doesn't remove the notification from Windows' own notification center.

**Not in this version:** grouping by app, expanding grouped notifications.

Fonts: SF Pro cannot be redistributed. Leave the font empty to use SF Pro if you installed it, then Inter, then
Segoe UI Variable.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- appearance:
  - theme: system
    $name: Theme
    $description: "Light or dark card styling. 'Follow Windows' uses your Windows app mode and switches automatically."
    $options:
    - system: Follow Windows
    - light: Light
    - dark: Dark
  - opacity: 70
    $name: Card tint opacity (%)
    $description: "How opaque the card's color is, from 20 (almost see-through) to 100 (solid). Default 70. With blur on, about 60-75 looks closest to macOS; if you turn blur off, use 85 or more so the text stays readable."
  - blur: true
    $name: Background blur
    $description: "Blurs what is behind each card, like macOS. To do this the card window is hidden from screen capture, so notifications will not appear in screenshots or screen recordings while this is on."
  - blurStrength: 20
    $name: Blur strength
    $description: "How soft the blur is, from 2 (barely blurred) to 80 (very soft), in pixels at 100% size. Default 20. Higher values blur more and need slightly more CPU."
  - blurSaturation: 150
    $name: Blur color saturation (%)
    $description: "Boosts the colors of the blurred background, from 50 (washed out) to 300 (vivid). 100 leaves the colors unchanged. Default 150, similar to macOS."
  - size: 100
    $name: Size (%)
    $description: "Scales the whole card (text, icon, spacing), from 60 to 250. Default 100. This is on top of Windows display scaling."
  - width: 344
    $name: Card width
    $description: "Card width at 100% size, from 240 to 700. Default 344, the width of macOS notifications."
  - cornerRadius: 24
    $name: Corner radius
    $description: "Roundness of the card corners, from 0 (square) to 40. Default 24. Never more than half the card height."
  - cardColor: ""
    $name: Custom card color
    $description: "Overrides the theme's card color. Enter #RRGGBB, for example #1E1E2E. Leave empty to use the theme color. The tint opacity above still applies."
  - textColor: ""
    $name: Custom text color
    $description: "Overrides the theme's text color. Enter #RRGGBB, for example #FFFFFF. Leave empty to use the theme color."
  - fontFamily: ""
    $name: Font family
    $description: "Name of an installed font, for example Inter. Leave empty to pick automatically: SF Pro (if you installed it), then Inter, then Segoe UI Variable."
  - maxLines: 4
    $name: Maximum text lines
    $description: "The most lines a card can show, from 1 to 10. Default 4, like macOS. Counts the Time Sensitive header, the title and the message together; longer text is cut with an ellipsis (...)."
  - minLines: 2
    $name: Minimum card height
    $description: "The card is never shorter than this many text lines, from 1 to 10 (not more than the maximum above). Default 2, like macOS: a card is as tall as its text, but never shorter than the 32 px icon plus padding (56 px with a title and one line of text; a 3-line card is 72 px). Raise it to make short cards taller. Shorter messages are centered vertically."
  - showAppName: false
    $name: Show the app name above the title
    $description: "Adds the app's name as a first line, like some macOS notifications. It uses one of the text lines."
  - timeSensitiveLabel: TIME SENSITIVE
    $name: Time Sensitive label
    $description: "The small gray header shown on Time Sensitive notifications. It is shown in capital letters. Change it to translate it."
  $name: Appearance
- position:
  - corner: topRight
    $name: Corner
    $description: "Which corner of the screen the cards appear in. New cards appear next to the screen edge and older ones move away from it."
    $options:
    - topRight: Top right
    - topLeft: Top left
    - bottomRight: Bottom right
    - bottomLeft: Bottom left
  - monitor: cursor
    $name: Monitor
    $description: "Which screen shows the cards. 'Where the cursor is' picks the screen the mouse is on when a new group of cards appears."
    $options:
    - cursor: Where the cursor is
    - primary: Primary
  - marginX: 14
    $name: Horizontal margin
    $description: "Distance in pixels from the side of the work area (the screen minus the taskbar), from 0 to 400. Default 14."
  - marginY: 10
    $name: Vertical margin
    $description: "Distance in pixels from the top or bottom of the work area, from 0 to 400. Default 10."
  $name: Position
- behavior:
  - durationSec: 5
    $name: Seconds before a card goes away
    $description: "How long a normal card stays, from 1 to 120 seconds. Default 5. Moving the mouse over a card keeps it open. Time Sensitive cards ignore this and stay until you dismiss them."
  - maxCards: 5
    $name: Most cards at once
    $description: "How many cards can be on the screen together, from 1 to 10. Default 5. Past this, the oldest normal cards fade out first. Time Sensitive cards are never removed this way."
  - honorScenarios: true
    $name: Treat reminders, alarms and calls as Time Sensitive
    $description: "Some apps mark their notifications as a reminder, alarm, incoming call or urgent. When on, those are handled like Time Sensitive apps. Alarms and calls also show during Do not disturb."
  $name: Behavior
- sound:
  - mode: card
    $name: Notification sound
    $description: "Who plays the notification sound. 'When the card shows' plays it with the card (once for a group of cards). 'By Windows' leaves Windows' own timing, which can be late when notifications come in a row."
    $options:
    - card: When the card shows
    - windows: By Windows
    - "off": None
  $name: Sound
- center:
  - hotkey: "Win+Shift+N"
    $name: Shortcut to open the Notification Center
    $description: "Modifiers Ctrl, Alt, Shift and Win joined with +, then a letter, a digit or F1-F24, for example Win+Shift+N or Ctrl+Alt+N. Leave empty to turn the shortcut off. Win+N cannot be used: Windows and this mod need it. Press the shortcut again, press Esc or click outside to close the center."
  - visibleStacks: 3
    $name: Stacks shown before "N more notifications"
    $description: "How many stacks (or single cards) the center shows before the rest are hidden behind a button that shows how many more there are. From 1 to 20. Default 3, like macOS."
  - side: right
    $name: Side of the screen
    $description: "Which side of the screen the Notification Center takes. It uses the full height of the work area and the same margins as the cards."
    $options:
    - left: Left
    - right: Right
  $name: Notification Center
  $description: "Every notification that you haven't dismissed by hand (with the X button or by pressing a button such as Mark as read) is kept in the Notification Center, also after its card has gone and also while Do not disturb hid it. Scroll with the mouse wheel. Notifications are forgotten when Explorer restarts."
- snooze:
  - durations: "15, 60"
    $name: Snooze durations (minutes)
    $description: "The Options menu on a card lists these snooze times, as whole minutes separated by commas, for example 15, 60, 180. Each value is from 1 to 1440 (24 hours); up to 6 are used. 60 shows as 'in an Hour'."
  - afternoon: true
    $name: Offer "This Afternoon"
    $description: "Adds a snooze until 3:00 PM. Shown only while it is before 3:00 PM."
  - tomorrow: true
    $name: Offer "Tomorrow"
    $description: "Adds a snooze until 9:00 AM tomorrow."
  $name: Snooze (Options menu)
  $description: "Move the pointer over a card and choose Options to snooze it. The card disappears and comes back later as a new card. The notification stays in the notification center. Snoozed cards are forgotten if Explorer restarts."
- test:
  - fire: false
    $name: Send a test notification
    $description: "Turn this switch on or off, then save: each change shows two test cards (a normal one and a Time Sensitive one) with your current settings. The Time Sensitive card stays until you dismiss it."
  $name: Test
- timeSensitive:
  - - app: ""
      $name: App
      $description: "The app's name as it appears on its notifications (for example Calendar), or part of its AppUserModelID. Not case sensitive."
    - breakFocus: true
      $name: Show even during Do not disturb
      $description: "When on, this app's notifications are shown while Do not disturb is on. Without it they are held back, as Windows would."
  $name: Time Sensitive apps
  $description: "Notifications from these apps show a Time Sensitive header, stay at the top of the stack, and stay until you dismiss them."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <shellscalingapi.h>
#include <wincodec.h>
#include <appmodel.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <dwmapi.h>
#include <mmsystem.h>
#include <uiautomation.h>
#include <shlobj.h>
#include <propsys.h>

#include <windhawk_utils.h>

#include <climits>
#include <map>
#include <cmath>
#include <wchar.h>

#include <algorithm>
#include <atomic>
#include <mutex>
#include <string>
#include <vector>

#ifndef Log
#define Log(format, ...) Wh_Log(format, ##__VA_ARGS__)
#endif

// Privacy: notification titles and texts are never logged.

////////////////////////////////////////////////////////////////////////////////
// Banner detection (from "Notifications placement" by m417z: the banner window title in every display language).

// clang-format off
const wchar_t* const kBannerTitles[] = {
    L"Nuwe kennisgewing", L"አዲስ ማሳወቂያ", L"নতুন জাননী", L"Yeni bildiriş", L"Новае апавяшчэнне", L"নতুন বিজ্ঞপ্তি",
    L"Novo obavještenje", L"Notificació nova", L"ᎢᏤᎢ ᎧᏃᎮᏓ", L"Hysbysiad newydd", L"اعلان جدید", L"Bagong notification",
    L"Fógra nua", L"Brath ùr", L"નવી સૂચના", L"नई अधिसूचना", L"Նոր ծանուցում", L"Ný tilkynning", L"ახალი შეტყობინება",
    L"Жаңа хабарландыру", L"ការ\u200bជូន\u200bដំណឹង\u200bថ្មី", L"ಹೊಸ ಪ್ರಕಟಣೆ", L"नवी अधिसुचोवणी", L"Nei Notifikatioun",
    L"ການແຈ້ງເຕືອນໃໝ່", L"Whakamōhiotanga hōu", L"Ново известување", L"പുതിയ അറിയിപ്പ്", L"नवीन सूचना",
    L"Pemberitahuan baharu", L"Notifika ġdida", L"नयाँ सूचना", L"Nytt varsel", L"ନୂତନ ବିଜ୍ଞପ୍ତି", L"ਨਵੀਂ ਸੂਚਨਾ",
    L"Musuq willana", L"Njoftim i ri", L"Ново обавјештење", L"Ново обавештење", L"புதிய அறிவிப்பு",
    L"కొత్త నోటిఫికేషన్", L"Яңа белдерү", L"يېڭى ئۇقتۇرۇش", L"نئی اطلاع", L"Yangi xabarnoma",
    L"\u200f\u200fإعلام جديد", L"Ново известие", L"Nové oznámení", L"Ny meddelelse", L"Neue Benachrichtigung",
    L"Νέα ειδοποίηση", L"New notification", L"Notificación nueva", L"Nueva notificación", L"Uus teatis",
    L"Jakinarazpen berria", L"Uusi ilmoitus", L"Nouvelle notification", L"Nova notificación", L"הודעה חדשה",
    L"Nova obavijesti", L"Új értesítés", L"Pemberitahuan baru", L"Nuova notifica", L"新しい通知", L"새 알림",
    L"Naujas pranešimas", L"Jauns paziņojums", L"Ny varsling", L"Nieuwe melding", L"Nowe powiadomienie",
    L"Nova notificação", L"Notificare nouă", L"Новое уведомление", L"Nové oznámenie", L"Novo obvestilo",
    L"Novo obaveštenje", L"Nytt meddelande", L"การแจ้งให้ทราบใหม่", L"Yeni bildirim", L"Нове сповіщення",
    L"Thông báo mới", L"新通知",
};
// clang-format on

bool IsBannerTitle(HWND hwnd) {
    WCHAR title[64];
    if (!InternalGetWindowText(hwnd, title, ARRAYSIZE(title))) {
        return false;
    }
    for (auto known : kBannerTitles) {
        if (wcscmp(title, known) == 0) {
            return true;
        }
    }
    return false;
}

bool IsCoreWindowClass(HWND hwnd) {
    WCHAR className[32];
    return GetClassNameW(hwnd, className, ARRAYSIZE(className)) && wcscmp(className, L"Windows.UI.Core.CoreWindow") == 0;
}

bool ProcessIsShellExperienceHost(DWORD pid) {
    bool result = false;
    HANDLE h = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (h) {
        WCHAR path[MAX_PATH] = {};
        DWORD size = ARRAYSIZE(path);
        if (QueryFullProcessImageNameW(h, 0, path, &size)) {
            const WCHAR* base = wcsrchr(path, L'\\');
            result = _wcsicmp(base ? base + 1 : path, L"ShellExperienceHost.exe") == 0;
        }
        CloseHandle(h);
    }
    return result;
}

bool IsBannerWindow(HWND hwnd) {
    static std::atomic<HWND> lastYes{nullptr};
    if (!hwnd || !IsCoreWindowClass(hwnd) || !IsBannerTitle(hwnd)) {
        return false;
    }
    if (lastYes.load() == hwnd) {
        return true;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (!ProcessIsShellExperienceHost(pid)) {
        return false;
    }
    lastYes.store(hwnd);
    return true;
}

// The notification center is another core window of ShellExperienceHost (any that isn't the banner).
bool IsCenterWindow(HWND hwnd) {
    if (!hwnd || !IsCoreWindowClass(hwnd) || IsBannerTitle(hwnd)) {
        return false;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return ProcessIsShellExperienceHost(pid);
}

////////////////////////////////////////////////////////////////////////////////
// Fallback hiding: any banner that still shows (an app's first toast, before its banner setting is changed) is
// moved off the screen while the card window exists.

constexpr wchar_t kWindowClass[] = L"MacStyleNotifications";
constexpr wchar_t kCardTitle[] = L"macOS-style Notifications";
// While the mod uses the notification center to act on a toast, the card window carries this title: the hook in
// ShellExperienceHost sees it and keeps the center off the screen.
constexpr wchar_t kCenterTitle[] = L"macOS-style Notifications (center)";

bool g_explorer = false;
std::atomic<int> g_bannerX{INT_MIN};
std::atomic<int> g_soundMode{0};  // 0 card, 1 windows, 2 off (read by the CreateFileW hook)

int OffscreenX() {
    return GetSystemMetrics(SM_XVIRTUALSCREEN) + GetSystemMetrics(SM_CXVIRTUALSCREEN) + 200;
}

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;

BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if ((uFlags & (SWP_NOMOVE | SWP_NOSIZE)) != (SWP_NOMOVE | SWP_NOSIZE) && IsCenterWindow(hWnd) &&
        FindWindowW(kWindowClass, kCenterTitle)) {
        if (uFlags & SWP_NOMOVE) {
            RECT rc{};
            GetWindowRect(hWnd, &rc);
            Y = rc.top;
            uFlags &= ~SWP_NOMOVE;
        }
        X = OffscreenX();
    }
    if ((uFlags & (SWP_NOMOVE | SWP_NOSIZE)) != (SWP_NOMOVE | SWP_NOSIZE) && IsBannerWindow(hWnd) &&
        FindWindowW(kWindowClass, nullptr)) {
        if (uFlags & SWP_NOMOVE) {
            RECT rc{};
            GetWindowRect(hWnd, &rc);
            Y = rc.top;
            uFlags &= ~SWP_NOMOVE;
        } else {
            g_bannerX = X;
        }
        X = OffscreenX();
    }
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

HWND OwnBanner() {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(HWND_DESKTOP, hwnd, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == GetCurrentProcessId() && IsBannerWindow(hwnd)) {
            return hwnd;
        }
    }
    return nullptr;
}

void HideExistingBanner() {
    HWND hwnd = OwnBanner();
    RECT rc{};
    if (hwnd && FindWindowW(kWindowClass, nullptr) && GetWindowRect(hwnd, &rc)) {
        SetWindowPos_Original(hwnd, nullptr, OffscreenX(), rc.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void RestoreBanner() {
    HWND hwnd = OwnBanner();
    RECT rc{};
    int x = g_bannerX;
    if (hwnd && x != INT_MIN && GetWindowRect(hwnd, &rc) && rc.left >= OffscreenX()) {
        SetWindowPos_Original(hwnd, nullptr, x, rc.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

// Windows plays a toast's sound by opening its .wav when the banner shows. Unless the user wants Windows to play
// it, opening a sound from %WINDIR%\Media fails in ShellExperienceHost while the card window exists.
using CreateFileW_t = decltype(&CreateFileW);
CreateFileW_t CreateFileW_Original;
HANDLE WINAPI CreateFileW_Hook(LPCWSTR name, DWORD access, DWORD share, LPSECURITY_ATTRIBUTES sa, DWORD disposition,
                               DWORD flags, HANDLE templateFile) {
    static const std::wstring media = [] {
        WCHAR dir[MAX_PATH];
        UINT n = GetWindowsDirectoryW(dir, ARRAYSIZE(dir));
        return n && n < ARRAYSIZE(dir) ? std::wstring(dir) + L"\\Media\\" : std::wstring();
    }();
    if (name && !media.empty() && g_soundMode != 1) {
        size_t n = wcslen(name);
        const WCHAR* file = name + std::min(n, media.size());
        if (n > media.size() + 4 && _wcsnicmp(name, media.c_str(), media.size()) == 0 &&
            _wcsicmp(name + n - 4, L".wav") == 0 && !wcschr(file, L'\\') && _wcsnicmp(file, L"Alarm", 5) != 0 &&
            _wcsnicmp(file, L"Ring", 4) != 0 && FindWindowW(kWindowClass, nullptr)) {
            SetLastError(ERROR_FILE_NOT_FOUND);
            return INVALID_HANDLE_VALUE;
        }
    }
    return CreateFileW_Original(name, access, share, sa, disposition, flags, templateFile);
}

////////////////////////////////////////////////////////////////////////////////
// Toast data

struct ToastInfo {
    long long arrival = 0;  // ArrivalTime: the row in the database
    std::wstring app, aumid, title, text, image;
    std::wstring launch, activationType;
    bool scenarioUrgent = false;  // reminder, alarm, incomingCall, urgent
    bool scenarioBreaksFocus = false;  // alarm, incomingCall
    bool timeSensitive = false, persistent = false, breakFocus = false;
    bool silent = false, appSound = false;
    std::wstring sound;
    // Inline reply: the toast declares a text <input>; the button that sends it is found by its label, else by index.
    bool hasReply = false;
    std::wstring replyPlaceholder, replyButtonLabel;
    int replyButtonIndex = 0;
    unsigned long long when = 0;  // FILETIME when the mod received it (shown in the Notification Center)
    std::vector<std::wstring> actionLabels;  // the toast's other buttons (not the reply's, not system ones)
};

////////////////////////////////////////////////////////////////////////////////
// Settings

enum class ThemeChoice { Auto, Dark, Light };
constexpr UINT32 kNoColor = 0xFFFFFFFF;

struct TsRule {
    std::wstring app;
    bool persistent = true, breakFocus = true;
};

struct Settings {
    ThemeChoice theme = ThemeChoice::Auto;
    float opacity = 0.70f;
    float zoom = 1.0f;
    float width = 344;
    float radius = 24;
    UINT32 cardColor = kNoColor, textColor = kNoColor;
    std::wstring font;
    int maxLines = 4, minLines = 2;
    bool blur = true;
    float blurStrength = 20, blurSaturation = 1.5f;
    bool showAppName = false;
    std::wstring tsLabel = L"TIME SENSITIVE";
    bool top = true, left = false;
    bool cursorMonitor = true;
    float marginX = 14, marginY = 10;
    DWORD durationMs = 5000;
    int maxCards = 5;
    bool honorScenarios = true;
    int soundMode = 0;
    std::vector<int> snoozeMinutes{15, 60};
    bool snoozeAfternoon = true, snoozeTomorrow = true;
    std::wstring centerHotkey = L"Win+Shift+N";
    bool centerLeft = false;
    int centerVisible = 3;
} g_settings;

std::mutex g_rulesMutex;
std::vector<TsRule> g_rules;  // guarded by g_rulesMutex (read by the worker, written by the card thread)
std::atomic<bool> g_honorScenarios{true};

std::wstring StringSetting(const wchar_t* name) {
    return WindhawkUtils::StringSetting(Wh_GetStringSetting(name)).get();
}

UINT32 ColorSetting(const wchar_t* name) {
    std::wstring color = StringSetting(name);
    if (!color.empty() && color[0] == L'#') {
        color.erase(0, 1);
    }
    if (color.size() == 6 && color.find_first_not_of(L"0123456789abcdefABCDEF") == std::wstring::npos) {
        return wcstoul(color.c_str(), nullptr, 16);
    }
    return kNoColor;
}

std::wstring Lower(std::wstring s) {
    for (auto& c : s) {
        c = towlower(c);
    }
    return s;
}

void LoadSettings() {
    Settings s;
    std::wstring theme = StringSetting(L"appearance.theme");
    s.theme = theme == L"dark" ? ThemeChoice::Dark : theme == L"light" ? ThemeChoice::Light : ThemeChoice::Auto;
    if (int v = Wh_GetIntSetting(L"appearance.opacity")) s.opacity = std::clamp(v, 20, 100) / 100.0f;
    if (int v = Wh_GetIntSetting(L"appearance.size")) s.zoom = std::clamp(v, 60, 250) / 100.0f;
    if (int v = Wh_GetIntSetting(L"appearance.width")) s.width = (float)std::clamp(v, 240, 700);
    s.radius = (float)std::clamp(Wh_GetIntSetting(L"appearance.cornerRadius"), 0, 40);
    s.cardColor = ColorSetting(L"appearance.cardColor");
    s.textColor = ColorSetting(L"appearance.textColor");
    s.font = StringSetting(L"appearance.fontFamily");
    if (int v = Wh_GetIntSetting(L"appearance.maxLines")) s.maxLines = std::clamp(v, 1, 10);
    if (int v = Wh_GetIntSetting(L"appearance.minLines")) s.minLines = std::clamp(v, 1, 10);
    s.minLines = std::min(s.minLines, s.maxLines);
    s.blur = Wh_GetIntSetting(L"appearance.blur") != 0;
    if (int v = Wh_GetIntSetting(L"appearance.blurStrength")) s.blurStrength = (float)std::clamp(v, 2, 80);
    if (int v = Wh_GetIntSetting(L"appearance.blurSaturation")) s.blurSaturation = std::clamp(v, 50, 300) / 100.0f;
    s.showAppName = Wh_GetIntSetting(L"appearance.showAppName") != 0;
    std::wstring label = StringSetting(L"appearance.timeSensitiveLabel");
    if (!label.empty()) s.tsLabel = label;
    std::wstring corner = StringSetting(L"position.corner");
    s.top = corner.rfind(L"top", 0) == 0 || corner.empty();
    s.left = corner.find(L"Left") != std::wstring::npos;
    s.cursorMonitor = StringSetting(L"position.monitor") != L"primary";
    s.marginX = (float)std::clamp(Wh_GetIntSetting(L"position.marginX"), 0, 400);
    s.marginY = (float)std::clamp(Wh_GetIntSetting(L"position.marginY"), 0, 400);
    if (int v = Wh_GetIntSetting(L"behavior.durationSec")) s.durationMs = (DWORD)std::clamp(v, 1, 120) * 1000;
    if (int v = Wh_GetIntSetting(L"behavior.maxCards")) s.maxCards = std::clamp(v, 1, 10);
    s.honorScenarios = Wh_GetIntSetting(L"behavior.honorScenarios") != 0;
    std::wstring sound = StringSetting(L"sound.mode");
    s.soundMode = sound == L"windows" ? 1 : sound == L"off" ? 2 : 0;
    g_soundMode = s.soundMode;
    s.centerHotkey = StringSetting(L"center.hotkey");
    s.centerLeft = StringSetting(L"center.side") != L"right";
    if (int v = Wh_GetIntSetting(L"center.visibleStacks")) s.centerVisible = std::clamp(v, 1, 20);
    {
        s.snoozeMinutes.clear();
        std::wstring list = StringSetting(L"snooze.durations");
        for (size_t at = 0; at < list.size() && s.snoozeMinutes.size() < 6;) {
            if (iswdigit(list[at])) {
                size_t used = 0;
                int minutes = std::stoi(list.substr(at, 5), &used);
                if (minutes >= 1 && minutes <= 1440) s.snoozeMinutes.push_back(minutes);
                at += std::max<size_t>(used, 1);
            } else {
                at++;
            }
        }
        s.snoozeAfternoon = Wh_GetIntSetting(L"snooze.afternoon") != 0;
        s.snoozeTomorrow = Wh_GetIntSetting(L"snooze.tomorrow") != 0;
    }
    g_honorScenarios = s.honorScenarios;

    std::vector<TsRule> rules;
    for (int i = 0; i < 100; i++) {
        TsRule rule;
        rule.app = StringSetting((std::wstring(L"timeSensitive[") + std::to_wstring(i) + L"].app").c_str());
        if (rule.app.empty()) break;
        rule.breakFocus = Wh_GetIntSetting(L"timeSensitive[%d].breakFocus", i) != 0;
        rules.push_back(rule);
    }
    {
        std::lock_guard<std::mutex> lock(g_rulesMutex);
        g_rules = rules;
    }
    g_settings = s;
}

const TsRule* FindRule(const ToastInfo& info, TsRule& out) {
    std::lock_guard<std::mutex> lock(g_rulesMutex);
    std::wstring app = Lower(info.app), aumid = Lower(info.aumid);
    for (const TsRule& rule : g_rules) {
        std::wstring want = Lower(rule.app);
        if (want == app || (!aumid.empty() && aumid.find(want) != std::wstring::npos)) {
            out = rule;
            return &out;
        }
    }
    return nullptr;
}

////////////////////////////////////////////////////////////////////////////////
// Notification database (read-only) through the SQLite that ships with Windows.

struct sqlite3;
struct sqlite3_stmt;
struct Sqlite {
    int (*open_v2)(const char*, sqlite3**, int, const char*);
    int (*prepare_v2)(sqlite3*, const char*, int, sqlite3_stmt**, const char**);
    int (*step)(sqlite3_stmt*);
    const void* (*column_blob)(sqlite3_stmt*, int);
    int (*column_bytes)(sqlite3_stmt*, int);
    int (*finalize)(sqlite3_stmt*);
    int (*close)(sqlite3*);
    bool loaded = false;
} g_sqlite;

constexpr int SQLITE_OPEN_READONLY = 0x1;
constexpr int SQLITE_ROW = 100;
constexpr int SQLITE_DONE = 101;

bool LoadSqlite() {
    if (g_sqlite.loaded) return true;
    HMODULE module = LoadLibraryExW(L"winsqlite3.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) return false;
    auto get = [module](const char* name) { return (void*)GetProcAddress(module, name); };
    *(void**)&g_sqlite.open_v2 = get("sqlite3_open_v2");
    *(void**)&g_sqlite.prepare_v2 = get("sqlite3_prepare_v2");
    *(void**)&g_sqlite.step = get("sqlite3_step");
    *(void**)&g_sqlite.column_blob = get("sqlite3_column_blob");
    *(void**)&g_sqlite.column_bytes = get("sqlite3_column_bytes");
    *(void**)&g_sqlite.finalize = get("sqlite3_finalize");
    *(void**)&g_sqlite.close = get("sqlite3_close");
    g_sqlite.loaded = g_sqlite.open_v2 && g_sqlite.prepare_v2 && g_sqlite.step && g_sqlite.column_blob &&
                      g_sqlite.column_bytes && g_sqlite.finalize && g_sqlite.close;
    return g_sqlite.loaded;
}

std::string ToUtf8(const std::wstring& text) {
    int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), nullptr, 0, nullptr, nullptr);
    std::string result(size, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.c_str(), (int)text.size(), result.data(), size, nullptr, nullptr);
    return result;
}

std::wstring FromUtf8(const std::string& text) {
    int size = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), (int)text.size(), nullptr, 0);
    std::wstring result(size, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), (int)text.size(), result.data(), size);
    return result;
}

std::string XmlUnescape(std::string s) {
    const std::pair<const char*, const char*> entities[] = {
        {"&lt;", "<"}, {"&gt;", ">"}, {"&quot;", "\""}, {"&apos;", "'"}, {"&#xA;", "\n"}, {"&amp;", "&"}};
    for (auto [from, to] : entities) {
        for (size_t at = 0; (at = s.find(from, at)) != std::string::npos; at += strlen(to)) {
            s.replace(at, strlen(from), to);
        }
    }
    return s;
}

std::string PercentDecode(const std::string& s) {
    std::string result;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '%' && i + 2 < s.size() && isxdigit((unsigned char)s[i + 1]) && isxdigit((unsigned char)s[i + 2])) {
            result += (char)strtol(s.substr(i + 1, 2).c_str(), nullptr, 16);
            i += 2;
        } else {
            result += s[i];
        }
    }
    return result;
}

std::string Attribute(const std::string& tag, const char* name) {
    std::string key = std::string(" ") + name + "=\"";
    size_t at = tag.find(key);
    if (at == std::string::npos) return {};
    at += key.size();
    size_t end = tag.find('"', at);
    return end == std::string::npos ? std::string() : tag.substr(at, end - at);
}

std::vector<std::pair<std::string, std::string>> Elements(const std::string& xml, const char* name) {
    std::vector<std::pair<std::string, std::string>> result;
    std::string open = std::string("<") + name, close = std::string("</") + name + ">";
    for (size_t at = 0; (at = xml.find(open, at)) != std::string::npos; at += open.size()) {
        char next = at + open.size() < xml.size() ? xml[at + open.size()] : 0;
        if (next != ' ' && next != '>' && next != '/') continue;
        size_t end = xml.find('>', at);
        if (end == std::string::npos) break;
        std::string content;
        if (xml[end - 1] != '/') {
            size_t stop = xml.find(close, end);
            if (stop == std::string::npos) break;
            content = xml.substr(end + 1, stop - end - 1);
        }
        result.push_back({xml.substr(at, end - at), content});
    }
    return result;
}

bool FileExists(const std::wstring& path) {
    DWORD attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

std::wstring PackagePath(const std::wstring& family) {
    UINT32 count = 0, bufferLength = 0;
    if (GetPackagesByPackageFamily(family.c_str(), &count, nullptr, &bufferLength, nullptr) != ERROR_INSUFFICIENT_BUFFER ||
        !count) {
        return {};
    }
    std::vector<PWSTR> names(count);
    std::vector<WCHAR> buffer(bufferLength);
    if (GetPackagesByPackageFamily(family.c_str(), &count, names.data(), &bufferLength, buffer.data()) != ERROR_SUCCESS) {
        return {};
    }
    UINT32 length = 0;
    GetPackagePathByFullName(names[0], &length, nullptr);
    std::wstring path(length, L'\0');
    if (!length || GetPackagePathByFullName(names[0], &length, path.data()) != ERROR_SUCCESS) return {};
    path.resize(wcslen(path.c_str()));
    return path;
}

std::wstring WithScale(const std::wstring& path) {
    if (FileExists(path)) return path;
    size_t dot = path.rfind(L'.');
    if (dot == std::wstring::npos) return {};
    for (const wchar_t* scale : {L".scale-200", L".scale-150", L".scale-125", L".scale-100", L".scale-400"}) {
        std::wstring candidate = path.substr(0, dot) + scale + path.substr(dot);
        if (FileExists(candidate)) return candidate;
    }
    return {};
}

std::wstring ImageFromPayload(const std::string& payload, const std::wstring& aumid, bool logoOnly) {
    for (size_t at = 0; (at = payload.find("<image", at)) != std::string::npos; at++) {
        size_t end = payload.find('>', at);
        if (end == std::string::npos) break;
        std::string tag = payload.substr(at, end - at);
        if ((Attribute(tag, "placement") == "appLogoOverride") != logoOnly) continue;
        std::wstring src = FromUtf8(XmlUnescape(Attribute(tag, "src")));
        std::wstring family = aumid.substr(0, aumid.find(L'!'));
        auto after = [&](const wchar_t* prefix) {
            std::wstring rest = FromUtf8(PercentDecode(ToUtf8(src.substr(wcslen(prefix)))));
            std::replace(rest.begin(), rest.end(), L'/', L'\\');
            return rest;
        };
        auto starts = [&](const wchar_t* prefix) { return _wcsnicmp(src.c_str(), prefix, wcslen(prefix)) == 0; };
        if (starts(L"http://") || starts(L"https://")) continue;  // never fetched
        if (starts(L"ms-appx:///")) {
            std::wstring root = PackagePath(family);
            return root.empty() ? std::wstring() : WithScale(root + L"\\" + after(L"ms-appx:///"));
        }
        if (starts(L"ms-appdata:///")) {
            std::wstring rest = after(L"ms-appdata:///");
            const std::pair<const wchar_t*, const wchar_t*> folders[] = {
                {L"local\\", L"LocalState\\"}, {L"roaming\\", L"RoamingState\\"}, {L"temp\\", L"TempState\\"}};
            WCHAR localAppData[MAX_PATH];
            if (!GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, ARRAYSIZE(localAppData))) return {};
            for (auto [from, to] : folders) {
                if (_wcsnicmp(rest.c_str(), from, wcslen(from)) == 0) {
                    return WithScale(std::wstring(localAppData) + L"\\Packages\\" + family + L"\\" + to +
                                     rest.substr(wcslen(from)));
                }
            }
            return {};
        }
        if (starts(L"file:///")) {
            std::wstring path = after(L"file:///");  // local drives only, never a network path
            return path.size() > 2 && path[1] == L':' ? path : std::wstring();
        }
        std::replace(src.begin(), src.end(), L'/', L'\\');
        return src.size() > 2 && src[1] == L':' ? src : std::wstring();
    }
    return {};
}

std::wstring AvatarFromPayload(const std::string& payload, const std::wstring& aumid) {
    std::wstring logo = ImageFromPayload(payload, aumid, true);
    return logo.empty() ? ImageFromPayload(payload, aumid, false) : logo;
}

std::wstring NotificationFolder() {
    WCHAR localAppData[MAX_PATH];
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, ARRAYSIZE(localAppData))) return {};
    return std::wstring(localAppData) + L"\\Microsoft\\Windows\\Notifications";
}

sqlite3* g_db = nullptr;  // only the worker thread touches it

sqlite3* OpenNotificationDb() {
    if (g_db) return g_db;
    std::wstring folder = NotificationFolder();
    if (folder.empty() || !LoadSqlite()) return nullptr;
    std::string path = ToUtf8(folder + L"\\wpndatabase.db");
    if (g_sqlite.open_v2(path.c_str(), &g_db, SQLITE_OPEN_READONLY, nullptr) != 0) {
        Log(L"Opening the notification database failed");
        if (g_db) {
            g_sqlite.close(g_db);
            g_db = nullptr;
        }
    }
    return g_db;
}

void CloseNotificationDb() {
    if (g_db) {
        g_sqlite.close(g_db);
        g_db = nullptr;
    }
}

sqlite3_stmt* Prepare(const std::string& sql) {
    sqlite3* db = OpenNotificationDb();
    sqlite3_stmt* stmt = nullptr;
    if (db && g_sqlite.prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != 0) {
        stmt = nullptr;
        CloseNotificationDb();
    }
    return stmt;
}

std::string Column(sqlite3_stmt* stmt, int index) {
    auto data = (const char*)g_sqlite.column_blob(stmt, index);
    int size = g_sqlite.column_bytes(stmt, index);
    return data && size > 0 ? std::string(data, size) : std::string();
}

std::wstring AppName(const std::wstring& aumid) {
    std::wstring name;
    IShellItem* item = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName((L"shell:AppsFolder\\" + aumid).c_str(), nullptr, IID_PPV_ARGS(&item)))) {
        PWSTR display = nullptr;
        if (SUCCEEDED(item->GetDisplayName(SIGDN_NORMALDISPLAY, &display)) && display) {
            name = display;
            CoTaskMemFree(display);
        }
        item->Release();
    }
    if (name.empty()) {
        WCHAR value[256];
        DWORD size = sizeof(value);
        if (RegGetValueW(HKEY_CURRENT_USER, (L"Software\\Classes\\AppUserModelId\\" + aumid).c_str(), L"DisplayName",
                         RRF_RT_REG_SZ, nullptr, value, &size) == ERROR_SUCCESS) {
            name = value;
        }
    }
    return name;
}

std::wstring AppIcon(const std::wstring& aumid) {
    WCHAR value[MAX_PATH];
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, (L"Software\\Classes\\AppUserModelId\\" + aumid).c_str(), L"IconUri",
                     RRF_RT_REG_SZ, nullptr, value, &size) == ERROR_SUCCESS &&
        value[0] && value[1] == L':' && FileExists(value)) {
        return value;
    }
    return {};
}

void ReadAudio(const std::string& payload, ToastInfo& info) {
    for (auto& [tag, content] : Elements(payload, "audio")) {
        info.silent = Attribute(tag, "silent") == "true";
        std::string src = Attribute(tag, "src");
        if (src.rfind("ms-winsoundevent:", 0) == 0) {
            info.sound = FromUtf8(src.substr(17));
        } else {
            info.appSound = !src.empty();
        }
        break;
    }
}

ToastInfo ToastFromPayload(const std::string& payload, const std::wstring& aumid) {
    ToastInfo info;
    info.aumid = aumid;
    std::vector<std::wstring> texts;
    for (auto& [tag, content] : Elements(payload, "text")) {
        if (!content.empty() && Attribute(tag, "placement") != "attribution") {
            texts.push_back(FromUtf8(XmlUnescape(content)));
        }
    }
    for (size_t i = 0; i < texts.size(); i++) {
        if (i == 0) {
            info.title = texts[0];
        } else {
            info.text += (i > 1 ? L"\n" : L"") + texts[i];
        }
    }
    std::string toastTag = payload.substr(0, payload.find('>'));
    std::string scenario = Attribute(toastTag, "scenario");
    info.scenarioUrgent = scenario == "reminder" || scenario == "alarm" || scenario == "incomingCall" || scenario == "urgent";
    info.scenarioBreaksFocus = scenario == "alarm" || scenario == "incomingCall";
    info.launch = FromUtf8(XmlUnescape(Attribute(toastTag, "launch")));
    info.activationType = FromUtf8(Attribute(toastTag, "activationType"));
    ReadAudio(payload, info);
    // Reply: a text input, and the action bound to it (hint-inputId).
    std::string inputId;
    for (auto& [tag, content] : Elements(payload, "input")) {
        if (Attribute(tag, "type") == "text") {
            inputId = Attribute(tag, "id");
            info.replyPlaceholder = FromUtf8(XmlUnescape(Attribute(tag, "placeHolderContent")));
            info.hasReply = true;
            break;
        }
    }
    if (info.hasReply) {
        int index = 0;
        for (auto& [tag, content] : Elements(payload, "action")) {
            if (!inputId.empty() && Attribute(tag, "hint-inputId") == inputId) {
                info.replyButtonIndex = index;
                info.replyButtonLabel = FromUtf8(XmlUnescape(Attribute(tag, "content")));
                break;
            }
            index++;
        }
    }
    for (auto& [tag, content] : Elements(payload, "action")) {
        std::wstring label = FromUtf8(XmlUnescape(Attribute(tag, "content")));
        if (label.empty() || !Attribute(tag, "hint-inputId").empty() || Attribute(tag, "activationType") == "system") {
            continue;
        }
        if (info.actionLabels.size() < 4) info.actionLabels.push_back(label);
    }
    info.app = AppName(aumid);
    info.image = AvatarFromPayload(payload, aumid);
    if (info.image.empty()) info.image = AppIcon(aumid);
    return info;
}

////////////////////////////////////////////////////////////////////////////////
// Suppressing Windows' banners: per-app "ShowBanner" = 0 (the toast still reaches the notification center and the
// database). The originals are kept in the mod's storage, so a crash or unload never leaves the user's settings
// changed: they are restored on unload, or at the next load if the shell crashed.

const std::wstring kSettingsKey = L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";

struct Original {
    std::wstring aumid;
    int showBanner;  // -1: the value didn't exist
};
std::vector<Original> g_originals;  // worker thread, then unload after it ended
bool g_ownsManifest = false;

DWORD UserDword(const std::wstring& key, const wchar_t* name, DWORD missing) {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, key.c_str(), name, RRF_RT_REG_DWORD, nullptr, &value, &size) == ERROR_SUCCESS
               ? value
               : missing;
}

void SaveManifest() {
    int count = 0;
    for (const Original& o : g_originals) {
        WCHAR id[32], val[32];
        swprintf_s(id, L"sb%d.id", count);
        swprintf_s(val, L"sb%d.val", count);
        Wh_SetStringValue(id, o.aumid.c_str());
        Wh_SetIntValue(val, o.showBanner);
        count++;
    }
    Wh_SetIntValue(L"sb.count", count);
}

void LoadManifest() {
    g_originals.clear();
    int count = Wh_GetIntValue(L"sb.count", 0);
    for (int i = 0; i < count; i++) {
        WCHAR id[32], val[32], aumid[512] = L"";
        swprintf_s(id, L"sb%d.id", i);
        swprintf_s(val, L"sb%d.val", i);
        if (Wh_GetStringValue(id, aumid, ARRAYSIZE(aumid)) && *aumid) {
            g_originals.push_back({aumid, Wh_GetIntValue(val, 1)});
        }
    }
}

int OriginalShowBanner(const std::wstring& aumid) {
    for (const Original& o : g_originals) {
        if (_wcsicmp(o.aumid.c_str(), aumid.c_str()) == 0) return o.showBanner;
    }
    return (int)UserDword(kSettingsKey + L"\\" + aumid, L"ShowBanner", 1);
}

void SuppressApp(const std::wstring& aumid) {
    if (aumid.empty()) return;
    for (const Original& o : g_originals) {
        if (_wcsicmp(o.aumid.c_str(), aumid.c_str()) == 0) return;
    }
    std::wstring key = kSettingsKey + L"\\" + aumid;
    DWORD original = UserDword(key, L"ShowBanner", 0xFFFFFFFF);
    g_originals.push_back({aumid, original == 0xFFFFFFFF ? -1 : (int)original});
    SaveManifest();  // first, so a crash right after still has the original
    DWORD zero = 0;
    RegSetKeyValueW(HKEY_CURRENT_USER, key.c_str(), L"ShowBanner", REG_DWORD, &zero, sizeof(zero));
}

void SuppressAll() {
    HKEY root;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, kSettingsKey.c_str(), 0, KEY_READ, &root) != ERROR_SUCCESS) return;
    WCHAR name[512];
    for (DWORD i = 0;; i++) {
        DWORD length = ARRAYSIZE(name);
        if (RegEnumKeyExW(root, i, name, &length, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) break;
        SuppressApp(name);
    }
    RegCloseKey(root);
}

void RestoreAll() {
    for (const Original& o : g_originals) {
        std::wstring key = kSettingsKey + L"\\" + o.aumid;
        if (o.showBanner < 0) {
            RegDeleteKeyValueW(HKEY_CURRENT_USER, key.c_str(), L"ShowBanner");
        } else {
            DWORD value = (DWORD)o.showBanner;
            RegSetKeyValueW(HKEY_CURRENT_USER, key.c_str(), L"ShowBanner", REG_DWORD, &value, sizeof(value));
        }
    }
    g_originals.clear();
    SaveManifest();
}

////////////////////////////////////////////////////////////////////////////////
// Would Windows have shown this toast? (Our own check, since the banner is off.)

// Do not disturb: WNF_SHEL_QUIETHOURS_ACTIVE_PROFILE_CHANGED (undocumented; if unavailable the check is skipped).
bool QuietHours() {
    using Query = LONG(NTAPI*)(const ULONGLONG*, const void*, const void*, ULONG*, void*, ULONG*);
    static Query query = (Query)(void*)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryWnfStateData");
    if (!query) return false;
    const ULONGLONG name = 0x0D83063EA3BF1C75;
    ULONG changeStamp = 0, profile = 0, size = sizeof(profile);
    return query(&name, nullptr, nullptr, &changeStamp, &profile, &size) >= 0 && size == sizeof(profile) && profile;
}

// 0: drop (notifications are off for the app), 1: show a card, 2: only keep it in the Notification Center.
int ToastDecision(ToastInfo& info) {
    TsRule rule;
    bool ruled = FindRule(info, rule) != nullptr;
    bool scenario = g_honorScenarios && info.scenarioUrgent;
    info.timeSensitive = ruled || scenario;
    info.persistent = ruled || scenario;  // Time Sensitive cards always stay until dismissed
    info.breakFocus = (ruled && rule.breakFocus) || (g_honorScenarios && info.scenarioBreaksFocus);

    const std::wstring settings = L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";
    if (!UserDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications", L"ToastEnabled", 1) ||
        !UserDword(settings, L"NOC_GLOBAL_SETTING_TOASTS_ENABLED", 1) ||
        !UserDword(settings + L"\\" + info.aumid, L"Enabled", 1)) {
        return 0;
    }
    if (OriginalShowBanner(info.aumid) == 0) return 2;  // banners are off for the app: it only lands in the center
    QUERY_USER_NOTIFICATION_STATE state;
    if (SUCCEEDED(SHQueryUserNotificationState(&state)) &&
        (state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN || state == QUNS_PRESENTATION_MODE)) {
        return 2;
    }
    return !QuietHours() || info.breakFocus ? 1 : 2;  // Do not disturb: no card, but it is kept
}

////////////////////////////////////////////////////////////////////////////////
// Worker: reads new toasts from the database and tells the card thread.

struct Event {
    bool remove = false;
    ToastInfo info;
    bool storeOnly = false;  // no card (Do not disturb, full screen, banners off), only the Notification Center
};

std::mutex g_mutex;
std::vector<Event> g_events;  // guarded by g_mutex

HANDLE g_stopEvent = nullptr;
HANDLE g_workerReady = nullptr;
HANDLE g_workerThread = nullptr;
HANDLE g_uiThread = nullptr;
std::atomic<HWND> g_window{nullptr};
std::atomic<int> g_liveCards{0};  // cards on the screen (card thread), so the worker can poll faster

constexpr UINT WM_APP_EVENTS = WM_APP + 1;
constexpr UINT WM_APP_SETTINGS = WM_APP + 2;

bool Stopping() {
    return WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0;
}

bool IsShellProcess() {
    for (;;) {
        if (HWND shell = GetShellWindow()) {
            DWORD pid = 0;
            GetWindowThreadProcessId(shell, &pid);
            return pid == GetCurrentProcessId();
        }
        if (WaitForSingleObject(g_stopEvent, 500) == WAIT_OBJECT_0) return false;
    }
}

// Toasts that arrived after lastArrival. The first call (-1) only finds the newest one: older toasts came before
// the mod and get no card.
std::vector<ToastInfo> NewStoredToasts(long long& lastArrival) {
    std::vector<ToastInfo> result;
    bool first = lastArrival < 0;
    bool read = false;
    std::string sql = first ? "SELECT MAX(ArrivalTime) FROM Notification"
                            : "SELECT n.ArrivalTime, n.Payload, h.PrimaryId FROM Notification n JOIN NotificationHandler h "
                              "ON h.RecordId = n.HandlerId WHERE n.Type = 'toast' AND n.ArrivalTime > " +
                                  std::to_string(lastArrival) + " ORDER BY n.ArrivalTime";
    if (sqlite3_stmt* stmt = Prepare(sql)) {
        while (g_sqlite.step(stmt) == SQLITE_ROW) {
            read = true;
            long long arrival = atoll(Column(stmt, 0).c_str());
            lastArrival = std::max(lastArrival, arrival);
            if (first) break;
            std::wstring aumid = FromUtf8(Column(stmt, 2));
            SuppressApp(aumid);  // an app seen for the first time: its banner is off from now on
            ToastInfo info = ToastFromPayload(Column(stmt, 1), aumid);
            if (info.title.empty() && info.text.empty()) continue;
            info.arrival = arrival;
            result.push_back(info);
        }
        g_sqlite.finalize(stmt);
    }
    if (!first || read) lastArrival = std::max(lastArrival, 0LL);
    return result;
}

// Which of the given toasts the apps took back (an answered call, a message read elsewhere).
std::vector<long long> StoredToastsGone(const std::vector<long long>& arrivals) {
    if (arrivals.empty()) return {};
    std::string sql = "SELECT ArrivalTime FROM Notification WHERE ArrivalTime IN (";
    for (size_t i = 0; i < arrivals.size(); i++) {
        sql += (i ? "," : "") + std::to_string(arrivals[i]);
    }
    sql += ")";
    sqlite3_stmt* stmt = Prepare(sql);
    if (!stmt) return {};
    std::vector<long long> gone = arrivals;
    int rc;
    while ((rc = g_sqlite.step(stmt)) == SQLITE_ROW) {
        std::erase(gone, atoll(Column(stmt, 0).c_str()));
    }
    g_sqlite.finalize(stmt);
    return rc == SQLITE_DONE ? gone : std::vector<long long>();
}

void Post(std::vector<Event>&& events) {
    if (events.empty()) return;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        for (auto& e : events) g_events.push_back(std::move(e));
    }
    if (HWND window = g_window) PostMessage(window, WM_APP_EVENTS, 0, 0);
}

DWORD WINAPI WorkerThread(LPVOID) {
    if (!IsShellProcess() || FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return 0;
    g_ownsManifest = true;
    LoadManifest();  // after a crash the originals are still there: they are not overwritten
    SuppressAll();
    SetEvent(g_workerReady);  // only now the card window (and the fallback hiding) may come

    long long lastArrival = -1;
    NewStoredToasts(lastArrival);
    std::vector<long long> live;  // toasts sent to the card thread and not yet taken back
    HANDLE dbChange = FindFirstChangeNotificationW(NotificationFolder().c_str(), FALSE,
                                                   FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_SIZE);
    HANDLE waits[] = {g_stopEvent, dbChange};
    DWORD waitCount = dbChange != INVALID_HANDLE_VALUE ? 2 : 1;
    DWORD woke;
    while ((woke = WaitForMultipleObjects(waitCount, waits, FALSE, g_liveCards > 0 ? 500 : 1500)) != WAIT_OBJECT_0) {
        if (woke == WAIT_OBJECT_0 + 1) FindNextChangeNotification(dbChange);
        std::vector<Event> events;
        for (ToastInfo& info : NewStoredToasts(lastArrival)) {
            int decision = ToastDecision(info);
            if (!decision) continue;
            live.push_back(info.arrival);
            events.push_back({false, info});
            events.back().storeOnly = decision == 2;
        }
        for (long long arrival : StoredToastsGone(live)) {
            std::erase(live, arrival);
            Event e;
            e.remove = true;
            e.info.arrival = arrival;
            events.push_back(e);
        }
        if (live.size() > 200) live.erase(live.begin(), live.begin() + 100);
        Post(std::move(events));
    }
    if (dbChange != INVALID_HANDLE_VALUE) FindCloseChangeNotification(dbChange);
    CloseNotificationDb();
    CoUninitialize();
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Acting on the real toast: opening it (so the app gets its own arguments, e.g. Telegram opening the right chat) and
// sending a reply typed on the card. There is no public API for this; like the attached mod, this opens the
// notification center off the screen (Win+N), finds the toast there with UI Automation, acts on it and closes the
// center again. Titles and texts are used only to find the toast and are never logged.

constexpr UINT WM_APP_CENTER = WM_APP + 3;       // wParam 1: the mod is using the notification center
constexpr UINT WM_APP_REPLYRESULT = WM_APP + 4;  // wParam: arrival of the toast, lParam: 1 sent, 0 failed

template <typename T>
struct Com {
    T* p = nullptr;
    Com() = default;
    Com(const Com&) = delete;
    Com& operator=(const Com&) = delete;
    ~Com() {
        if (p) p->Release();
    }
    T** put() {
        if (p) {
            p->Release();
            p = nullptr;
        }
        return &p;
    }
    T* operator->() const { return p; }
    explicit operator bool() const { return p != nullptr; }
};

struct Found {  // elements found by FindAll, released together
    std::vector<IUIAutomationElement*> v;
    Found() = default;
    Found(const Found&) = delete;
    Found& operator=(const Found&) = delete;
    void clear() {
        for (auto e : v) e->Release();
        v.clear();
    }
    ~Found() { clear(); }
};

std::wstring Plain(const std::wstring& s) {  // without the direction marks some apps put around names
    std::wstring r;
    for (wchar_t c : s) {
        if (c < 0x2066 || c > 0x2069) r += iswspace(c) ? L' ' : c;
    }
    size_t a = r.find_first_not_of(L' '), b = r.find_last_not_of(L' ');
    return a == std::wstring::npos ? std::wstring() : r.substr(a, b - a + 1);
}

// Title equal, and the start of the text (the center may cut or rewrap it).
bool SameToast(const ToastInfo& info, const std::wstring& title, const std::wstring& text) {
    if (Plain(info.title) != Plain(title)) return false;
    std::wstring a = Plain(info.text), b = Plain(text);
    size_t n = std::min({a.size(), b.size(), (size_t)24});
    return a.compare(0, n, b, 0, n) == 0;
}

enum class Action { Open, Reply, Button };
struct Command {
    ToastInfo info;
    Action action = Action::Open;
    std::wstring reply;
    std::wstring button;  // Action::Button: the label of the toast button to press
};

std::mutex g_cmdMutex;
std::vector<Command> g_commands;  // guarded by g_cmdMutex
HANDLE g_cmdEvent = nullptr, g_cmdThread = nullptr;

void ActivateToast(const ToastInfo& info);  // fallback when the toast isn't in the center, defined with the cards

void QueueCommand(Command command) {
    {
        std::lock_guard<std::mutex> lock(g_cmdMutex);
        g_commands.push_back(std::move(command));
    }
    if (g_cmdEvent) SetEvent(g_cmdEvent);
}

struct Uia {
    Com<IUIAutomation> a;
    Com<IUIAutomationCondition> item, header, more, expand, title, content, verb, edit, button;
};

void IdCondition(Uia& u, const wchar_t* id, Com<IUIAutomationCondition>& out) {
    VARIANT v{};
    v.vt = VT_BSTR;
    v.bstrVal = SysAllocString(id);
    u.a->CreatePropertyCondition(UIA_AutomationIdPropertyId, v, out.put());
    VariantClear(&v);
}

void ClassCondition(Uia& u, const wchar_t* name, Com<IUIAutomationCondition>& out) {
    VARIANT v{};
    v.vt = VT_BSTR;
    v.bstrVal = SysAllocString(name);
    u.a->CreatePropertyCondition(UIA_ClassNamePropertyId, v, out.put());
    VariantClear(&v);
}

bool InitUia(Uia& u) {
    if (FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER, __uuidof(IUIAutomation),
                                reinterpret_cast<void**>(u.a.put())))) {
        Log(L"UI Automation unavailable");
        return false;
    }
    Com<IUIAutomation2> u2;  // a stalled ShellExperienceHost must not hang the mod
    if (SUCCEEDED(u.a->QueryInterface(__uuidof(IUIAutomation2), reinterpret_cast<void**>(u2.put())))) {
        u2->put_ConnectionTimeout(2000);
        u2->put_TransactionTimeout(2000);
    }
    ClassCondition(u, L"ListViewItem", u.item);  // the center: a list item per toast under a header per app
    ClassCondition(u, L"ListViewHeaderItem", u.header);
    IdCondition(u, L"SeeMoreLessButton", u.more);
    IdCondition(u, L"ExpandButton", u.expand);
    IdCondition(u, L"Title", u.title);
    IdCondition(u, L"Content", u.content);
    IdCondition(u, L"VerbButton", u.verb);
    IdCondition(u, L"Edit", u.edit);
    {  // every button of an item, whatever its id (a reply box's send arrow isn't always a "VerbButton")
        VARIANT v{};
        v.vt = VT_I4;
        v.lVal = UIA_ButtonControlTypeId;
        u.a->CreatePropertyCondition(UIA_ControlTypePropertyId, v, u.button.put());
    }
    return true;
}

void FindAll(IUIAutomationElement* root, IUIAutomationCondition* condition, Found& out) {
    Com<IUIAutomationElementArray> array;
    if (!condition || FAILED(root->FindAll(TreeScope_Descendants, condition, array.put())) || !array) return;
    int count = 0;
    array->get_Length(&count);
    for (int i = 0; i < count; i++) {
        IUIAutomationElement* e = nullptr;
        if (SUCCEEDED(array->GetElement(i, &e)) && e) out.v.push_back(e);
    }
}

std::wstring NameOf(IUIAutomationElement* e) {
    std::wstring result;
    BSTR name = nullptr;
    if (SUCCEEDED(e->get_CurrentName(&name)) && name) {
        result = name;
        SysFreeString(name);
    }
    return result;
}

std::wstring ChildName(IUIAutomationElement* parent, IUIAutomationCondition* condition) {
    Com<IUIAutomationElement> child;
    if (condition && SUCCEEDED(parent->FindFirst(TreeScope_Descendants, condition, child.put())) && child) {
        return NameOf(child.p);
    }
    return {};
}

void InvokeElement(IUIAutomationElement* e) {
    Com<IUIAutomationInvokePattern> invoke;
    if (SUCCEEDED(e->GetCurrentPatternAs(UIA_InvokePatternId, __uuidof(IUIAutomationInvokePattern),
                                         reinterpret_cast<void**>(invoke.put()))) &&
        invoke) {
        invoke->Invoke();
    }
}

void PressKeys(std::initializer_list<WORD> keys) {
    std::vector<INPUT> inputs;
    for (WORD key : keys) {
        INPUT input{};
        input.type = INPUT_KEYBOARD;
        input.ki.wVk = key;
        inputs.push_back(input);
    }
    for (size_t i = keys.size(); i-- > 0;) {
        INPUT input = inputs[i];
        input.ki.dwFlags = KEYEVENTF_KEYUP;
        inputs.push_back(input);
    }
    SendInput((UINT)inputs.size(), inputs.data(), sizeof(INPUT));
}

void SetCenterHidden(bool hidden) {
    if (HWND window = g_window) {
        SendMessageTimeoutW(window, WM_APP_CENTER, hidden, 0, SMTO_ABORTIFHUNG, 500, nullptr);
    }
}

DWORD ShellExperiencePid() {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(HWND_DESKTOP, hwnd, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (ProcessIsShellExperienceHost(pid)) return pid;
    }
    return 0;
}

HWND ForegroundCenter() {  // the center takes the foreground while it is open
    HWND hwnd = GetForegroundWindow();
    return IsCenterWindow(hwnd) ? hwnd : nullptr;
}

// Windows keeps the center where it last was, so the mod puts it back after using it.
int g_centerX = INT_MIN;

int CenterHomeX(HWND hwnd) {
    if (g_centerX != INT_MIN) return g_centerX;
    RECT rc{};
    GetWindowRect(hwnd, &rc);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfo(MonitorFromWindow(FindWindowW(L"Shell_TrayWnd", nullptr), MONITOR_DEFAULTTOPRIMARY), &mi);
    return mi.rcWork.right - (rc.right - rc.left);
}

void RestoreCenter(HWND hwnd) {
    RECT rc;
    if (hwnd && GetWindowRect(hwnd, &rc) && rc.left >= OffscreenX() - 200) {
        SetWindowPos_Original(hwnd, nullptr, CenterHomeX(hwnd), rc.top, 0, 0,
                              SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    }
}

void RestoreLostCenter(DWORD shellPid) {  // at load: left off the screen by a crash
    HWND hwnd = nullptr;
    while (shellPid && (hwnd = FindWindowExW(HWND_DESKTOP, hwnd, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == shellPid && !IsBannerTitle(hwnd)) RestoreCenter(hwnd);
    }
}

HWND OpenCenter() {
    if (HWND hwnd = ForegroundCenter()) return hwnd;
    SetCenterHidden(true);
    PressKeys({VK_LWIN, 'N'});
    for (int i = 0; i < 75 && !Stopping(); i++) {
        if (HWND hwnd = ForegroundCenter()) {
            RECT rc;
            if (GetWindowRect(hwnd, &rc) && rc.left < OffscreenX() - 200) {
                g_centerX = rc.left;
                SetWindowPos_Original(hwnd, nullptr, OffscreenX(), rc.top, 0, 0,
                                      SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
            }
            return hwnd;
        }
        Sleep(20);
    }
    Log(L"The notification center didn't open");
    SetCenterHidden(false);
    RestoreLostCenter(ShellExperiencePid());
    return nullptr;
}

void CloseCenter(HWND hwnd) {
    // Opening an item closes the center by itself (and the app takes the foreground): Esc only if it is still open.
    for (int i = 0; i < 25 && ForegroundCenter() == hwnd; i++) Sleep(20);
    if (ForegroundCenter() == hwnd) {
        PressKeys({VK_ESCAPE});
        Sleep(300);
    }
    SetCenterHidden(false);
    RestoreCenter(hwnd);
}

// The toast's item in the open center. Loose: some apps show other texts in the center than in the toast payload, so
// the title may differ; then the start of the message alone decides.
void FindItem(Uia& u, IUIAutomationElement* root, const ToastInfo& info, Com<IUIAutomationElement>& out,
              bool loose = false, int* itemCount = nullptr) {
    Found items;
    FindAll(root, u.item.p, items);
    if (itemCount) *itemCount = (int)items.v.size();
    std::wstring want = Plain(info.text);
    for (auto it : items.v) {
        std::wstring title = ChildName(it, u.title.p), text = ChildName(it, u.content.p);
        bool same = SameToast(info, title, text);
        if (!same && loose && want.size() >= 4) {
            std::wstring have = Plain(text);
            size_t n = std::min({want.size(), have.size(), (size_t)24});
            same = n >= 4 && want.compare(0, n, have, 0, n) == 0;
        }
        if (same) {
            it->AddRef();
            *out.put() = it;
            return;
        }
    }
}

// Older toasts of an app are folded under its newest one.
void Unfold(Uia& u, IUIAutomationElement* root, const std::wstring& app) {
    Found headers;
    FindAll(root, u.header.p, headers);
    for (auto header : headers.v) {
        if (Plain(ChildName(header, u.title.p)) == Plain(app)) {
            Found more;
            FindAll(header, u.more.p, more);
            for (auto button : more.v) InvokeElement(button);
        }
    }
}

// Result codes of a center command (also sent to the card: 1 is success).
enum Result { kSent = 1, kNoToast = 2, kNoReplyBox = 3, kNoSendButton = 4, kNoText = 5, kNoCenter = 6 };

// Types the text with real key events: a fallback for reply boxes that ignore a value set through UI Automation.
void TypeText(IUIAutomationElement* edit, const std::wstring& text) {
    edit->SetFocus();
    Sleep(100);
    PressKeys({VK_CONTROL, 'A'});
    std::vector<INPUT> inputs;
    for (wchar_t c : text) {
        INPUT in{};
        in.type = INPUT_KEYBOARD;
        in.ki.wScan = c;
        in.ki.dwFlags = KEYEVENTF_UNICODE;
        inputs.push_back(in);
        in.ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;
        inputs.push_back(in);
    }
    if (!inputs.empty()) SendInput((UINT)inputs.size(), inputs.data(), sizeof(INPUT));
}

bool ValueIs(IUIAutomationValuePattern* value, const std::wstring& text) {
    BSTR now = nullptr;
    bool same = SUCCEEDED(value->get_CurrentValue(&now)) && now && text == now;
    SysFreeString(now);
    return same;
}

int SendReply(Uia& u, IUIAutomationElement* root, Com<IUIAutomationElement>& item, const Command& cmd) {
    // The reply box shows only when the item is expanded, which builds it anew: wait for it.
    Found edits;
    for (int attempt = 0; attempt < 6 && !Stopping(); attempt++) {
        FindAll(item.p, u.edit.p, edits);
        if (!edits.v.empty()) break;
        if (attempt == 0 || attempt == 3) {
            Found expand;
            FindAll(item.p, u.expand.p, expand);
            if (!expand.v.empty()) InvokeElement(expand.v[0]);
        }
        Sleep(200);
        Com<IUIAutomationElement> fresh;
        FindItem(u, root, cmd.info, fresh, attempt >= 2);
        if (fresh) {
            fresh.p->AddRef();
            *item.put() = fresh.p;
        }
    }
    Found buttons;
    FindAll(item.p, u.button.p, buttons);
    Log(L"Reply: %d reply box(es), %d button(s)", (int)edits.v.size(), (int)buttons.v.size());
    if (edits.v.empty()) return kNoReplyBox;

    std::vector<int> enabledBefore;  // the send button is the one that enables once there is text
    for (auto b : buttons.v) {
        BOOL enabled = TRUE;
        b->get_CurrentIsEnabled(&enabled);
        enabledBefore.push_back(enabled ? 1 : 0);
    }
    Com<IUIAutomationValuePattern> value;
    edits.v[0]->GetCurrentPatternAs(UIA_ValuePatternId, __uuidof(IUIAutomationValuePattern),
                                    reinterpret_cast<void**>(value.put()));
    bool filled = false;
    if (value) {
        BSTR text = SysAllocString(cmd.reply.c_str());
        filled = SUCCEEDED(value->SetValue(text)) && ValueIs(value.p, cmd.reply);
        SysFreeString(text);
    }
    if (!filled) {
        Log(L"Reply: setting the value failed, typing it");
        TypeText(edits.v[0], cmd.reply);
        Sleep(150);
        filled = value && ValueIs(value.p, cmd.reply);
    }
    if (!filled) return kNoText;

    // Which button sends: the one that became enabled, else the one named like the toast's reply action. A button that
    // was enabled all along (such as "Mark as read") is never pressed.
    Found now;
    int chosen = -1;
    for (int attempt = 0; attempt < 5 && chosen < 0 && !Stopping(); attempt++) {
        Sleep(100);
        now.clear();
        FindAll(item.p, u.button.p, now);
        for (size_t i = 0; i < now.v.size() && chosen < 0 && now.v.size() == enabledBefore.size(); i++) {
            BOOL enabled = FALSE;
            now.v[i]->get_CurrentIsEnabled(&enabled);
            if (enabled && !enabledBefore[i]) chosen = (int)i;
        }
    }
    for (size_t i = 0; i < now.v.size() && chosen < 0 && !cmd.info.replyButtonLabel.empty(); i++) {
        if (Plain(NameOf(now.v[i])) == Plain(cmd.info.replyButtonLabel)) chosen = (int)i;
    }
    if (chosen >= 0) {
        Log(L"Reply: pressing button %d of %d", chosen, (int)now.v.size());
        InvokeElement(now.v[chosen]);
        return kSent;
    }
    // No send button to press (it may be drawn inside the reply box): Return in the reply box sends, as by hand.
    for (auto b : now.v) {  // labels and ids of controls, never message text
        BSTR id = nullptr;
        b->get_CurrentAutomationId(&id);
        Log(L"Reply: button '%s' (id '%s')", NameOf(b).c_str(), id ? id : L"");
        SysFreeString(id);
    }
    if (FAILED(edits.v[0]->SetFocus())) return kNoSendButton;
    Sleep(150);
    PressKeys({VK_RETURN});
    Log(L"Reply: sent with Return");
    Sleep(400);
    return kSent;
}

// Presses one of the toast's own buttons (by its label); the buttons show only when the item is expanded.
int PressAction(Uia& u, IUIAutomationElement* root, Com<IUIAutomationElement>& item, const Command& cmd) {
    std::wstring want = Plain(cmd.button);
    for (int attempt = 0; attempt < 6 && !Stopping(); attempt++) {
        {
            Found buttons;
            FindAll(item.p, u.button.p, buttons);
            for (auto b : buttons.v) {
                if (Plain(NameOf(b)) == want) {
                    InvokeElement(b);
                    return kSent;
                }
            }
            if (attempt == 0 || attempt == 3) {
                Found expand;
                FindAll(item.p, u.expand.p, expand);
                if (!expand.v.empty()) InvokeElement(expand.v[0]);
            }
        }
        Sleep(200);
        Com<IUIAutomationElement> fresh;
        FindItem(u, root, cmd.info, fresh, attempt >= 2);
        if (fresh) {
            fresh.p->AddRef();
            *item.put() = fresh.p;
        }
    }
    return kNoSendButton;
}

int CenterCommand(Uia& u, const Command& cmd) {
    HWND hwnd = OpenCenter();
    if (!hwnd) return kNoCenter;
    int result = kNoToast, itemCount = 0;
    Com<IUIAutomationElement> root;
    if (SUCCEEDED(u.a->ElementFromHandle(hwnd, root.put())) && root) {
        Com<IUIAutomationElement> item;
        for (int attempt = 0; attempt < 10 && !item && !Stopping(); attempt++) {  // the list fills in a moment
            if (attempt) Sleep(150);
            if (attempt == 3) {
                Unfold(u, root.p, cmd.info.app);
                Sleep(250);
            }
            FindItem(u, root.p, cmd.info, item, attempt >= 5, &itemCount);
        }
        if (item) {
            if (cmd.action == Action::Open) {
                InvokeElement(item.p);
                result = kSent;
            } else if (cmd.action == Action::Button) {
                result = PressAction(u, root.p, item, cmd);
            } else {
                result = SendReply(u, root.p, item, cmd);
            }
        }
    }
    Log(L"Center: action %d, %d item(s) in the center, result %d", (int)cmd.action, itemCount, result);
    CloseCenter(hwnd);
    return result;
}

DWORD WINAPI ActionThread(LPVOID) {
    if (!IsShellProcess() || FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return 0;
    {
        Uia u;
        if (InitUia(u)) {
            RestoreLostCenter(ShellExperiencePid());
            HANDLE waits[] = {g_stopEvent, g_cmdEvent};
            while (WaitForMultipleObjects(2, waits, FALSE, INFINITE) == WAIT_OBJECT_0 + 1) {
                std::vector<Command> list;
                {
                    std::lock_guard<std::mutex> lock(g_cmdMutex);
                    list.swap(g_commands);
                }
                for (Command& c : list) {
                    if (Stopping()) break;
                    int result = CenterCommand(u, c);
                    if (c.action == Action::Open && result != kSent) ActivateToast(c.info);
                    if (c.action == Action::Reply) {
                        if (HWND window = g_window) PostMessage(window, WM_APP_REPLYRESULT, (WPARAM)c.info.arrival, result);
                    }
                }
            }
        }
    }
    CoUninitialize();
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Cards. Metrics are in DIPs and follow macOS Tahoe (344 pt wide, 12 pt vertical and 13 pt horizontal padding, a 32 pt
// icon, 13 pt text on a 16 pt line, 7 pt between cards).

constexpr float kPad = 22;  // room around the stack for the shadow and the close button
constexpr float kPadX = 13, kPadY = 12, kIcon = 32, kIconGap = 13, kGap = 6;
constexpr float kFont = 13, kHeaderFont = 11, kLine = 16;
constexpr DWORD kInMs = 380, kOutMs = 280;

struct Theme {
    UINT32 card;
    float cardAlpha;
    UINT32 ink;
    float inkAlpha, subAlpha;
    UINT32 border;
    float borderAlpha;
    UINT32 button;
};
constexpr Theme kLight{0xF4F4F6, 0.78f, 0x000000, 0.85f, 0.50f, 0xFFFFFF, 0.55f, 0x8A8A8E};
constexpr Theme kDark{0x2B2B2E, 0.72f, 0xFFFFFF, 0.90f, 0.55f, 0xFFFFFF, 0.16f, 0xAAAAAE};

bool SystemUsesLightTheme() {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size) == ERROR_SUCCESS &&
           value != 0;
}

Theme CurrentTheme() {
    bool light = g_settings.theme == ThemeChoice::Light ||
                 (g_settings.theme == ThemeChoice::Auto && SystemUsesLightTheme());
    Theme t = light ? kLight : kDark;
    t.cardAlpha = g_settings.opacity;
    if (g_settings.cardColor != kNoColor) t.card = g_settings.cardColor;
    if (g_settings.textColor != kNoColor) t.ink = g_settings.textColor;
    return t;
}

enum class HitKind { None, Card, Close, Options, Reply, Item, Field, Send, ClearAll, MorePill, GroupLess, GroupClear };
struct Hit {
    int card = -1;
    HitKind kind = HitKind::None;
    int item = -1;  // menu item
    bool operator==(const Hit&) const = default;
};

struct Backdrop {  // the blurred screen behind a card or its menu (reduced size), see CaptureBackdrop
    ID2D1Bitmap* bitmap = nullptr;
    ULONGLONG at = 0;
    float top = 0;
    int capL = 0, capT = 0, capW = 0, capH = 0;  // the captured screen region, in screen pixels
};

struct Card {
    ToastInfo info;
    IDWriteTextLayout* header = nullptr;
    IDWriteTextLayout* title = nullptr;
    IDWriteTextLayout* text = nullptr;
    ID2D1Bitmap* icon = nullptr;
    float height = 0, textHeight = 0;
    ULONGLONG shownAt = 0, expireAt = 0, goneAt = 0;  // expireAt 0: stays until dismissed
    float edge = -1, top = 0;  // distance from the stack's edge (animated) and the drawn top
    Backdrop bd, menuBd;
    float baseHeight = 0, extra = 0;  // extra: the animated height of the reply row
    bool menuOpen = false;
    bool replyOpen = false, sending = false, replyError = false;
    int errorReason = 0;  // Result code of the failed reply
    float vis = 1;        // Notification Center: fades out while folded into a stack or hidden by "N more"
    int stackN = 1;       // Notification Center: size of the collapsed stack this card is the front of
    std::wstring draft;
};

std::vector<Card> g_cards;
// The Notification Center is the same window as a tall panel; g_cards then holds its cards, newest first from the top.
bool g_centerOpen = false;
float g_scroll = 0, g_scrollTarget = 0, g_viewH = 0, g_maxScroll = 0;  // DIPs
bool g_scrollLogged[5] = {};  // which kinds of scroll input were seen (logged once, to learn what a touchpad sends)
POINT g_dragStart{};
float g_dragScroll = 0;
bool g_dragDown = false, g_dragged = false;
Backdrop g_centerBd;  // one blurred backdrop for the whole panel (cheap: cards just slide over it)
std::vector<ToastInfo> g_stored;  // every notification not dismissed by hand, oldest first
constexpr float kHeaderH = 0;     // room above the center's first card
Hit g_hover;
Theme g_theme = kDark;
HMONITOR g_monitor = nullptr;
std::wstring g_fontName = L"Segoe UI";

ID2D1Factory* g_d2d = nullptr;
IDWriteFactory* g_dwrite = nullptr;
IWICImagingFactory* g_wic = nullptr;
IDWriteTextFormat *g_titleFormat = nullptr, *g_textFormat = nullptr, *g_headerFormat = nullptr,
                  *g_letterFormat = nullptr, *g_buttonFormat = nullptr, *g_timeFormat = nullptr, *g_badgeFormat = nullptr,
                  *g_groupFormat = nullptr;
ID2D1DCRenderTarget* g_target = nullptr;
HDC g_memDC = nullptr;
HBITMAP g_bitmap = nullptr;
SIZE g_bitmapSize{};
bool g_animating = false;

ULONGLONG NowMs() {
    static LARGE_INTEGER frequency = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return f;
    }();
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (ULONGLONG)(counter.QuadPart * 1000 / frequency.QuadPart);
}

float Progress(ULONGLONG elapsed, DWORD ms) {
    return ms ? std::clamp(elapsed / (float)ms, 0.0f, 1.0f) : 1.0f;
}
float EaseOut(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return 1 - (1 - t) * (1 - t) * (1 - t);
}

HMONITOR Monitor() {
    return g_monitor ? g_monitor : MonitorFromPoint(POINT{0, 0}, MONITOR_DEFAULTTOPRIMARY);
}

float Scale() {
    UINT dpiX = 96, dpiY = 96;
    GetDpiForMonitor(Monitor(), MDT_EFFECTIVE_DPI, &dpiX, &dpiY);
    return dpiX / 96.0f * g_settings.zoom;
}

RECT WorkArea() {
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfo(Monitor(), &mi);
    return mi.rcWork;
}

bool FontExists(const std::wstring& family) {
    IDWriteFontCollection* fonts = nullptr;
    bool found = false;
    if (!family.empty() && SUCCEEDED(g_dwrite->GetSystemFontCollection(&fonts, FALSE))) {
        UINT32 at = 0;
        BOOL exists = FALSE;
        found = SUCCEEDED(fonts->FindFamilyName(family.c_str(), &at, &exists)) && exists;
        fonts->Release();
    }
    return found;
}

std::wstring PickFont() {
    for (const std::wstring& candidate : {g_settings.font, std::wstring(L"SF Pro Text"), std::wstring(L"SF Pro Display"),
                                          std::wstring(L"SF Pro"), std::wstring(L"Inter"),
                                          std::wstring(L"Segoe UI Variable Text")}) {
        if (FontExists(candidate)) return candidate;
    }
    return L"Segoe UI";
}

void ReleaseFormats() {
    for (IDWriteTextFormat** f : {&g_titleFormat, &g_textFormat, &g_headerFormat, &g_letterFormat, &g_buttonFormat, &g_timeFormat, &g_badgeFormat, &g_groupFormat}) {
        if (*f) {
            (*f)->Release();
            *f = nullptr;
        }
    }
}

bool CreateFormats() {
    ReleaseFormats();
    g_fontName = PickFont();
    auto make = [](DWRITE_FONT_WEIGHT weight, float size, IDWriteTextFormat** out) {
        g_dwrite->CreateTextFormat(g_fontName.c_str(), nullptr, weight, DWRITE_FONT_STYLE_NORMAL,
                                   DWRITE_FONT_STRETCH_NORMAL, size, L"", out);
    };
    make(DWRITE_FONT_WEIGHT_SEMI_BOLD, kFont, &g_titleFormat);
    make(DWRITE_FONT_WEIGHT_NORMAL, kFont, &g_textFormat);
    make(DWRITE_FONT_WEIGHT_SEMI_BOLD, kHeaderFont, &g_headerFormat);
    make(DWRITE_FONT_WEIGHT_SEMI_BOLD, 15, &g_letterFormat);
    make(DWRITE_FONT_WEIGHT_MEDIUM, kFont, &g_buttonFormat);
    make(DWRITE_FONT_WEIGHT_NORMAL, 11, &g_timeFormat);
    make(DWRITE_FONT_WEIGHT_SEMI_BOLD, 11, &g_badgeFormat);
    make(DWRITE_FONT_WEIGHT_BOLD, 15, &g_groupFormat);
    if (g_groupFormat) {  // the app name above an unfolded stack
        g_groupFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        g_groupFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    }
    if (!g_titleFormat || !g_textFormat || !g_headerFormat || !g_letterFormat || !g_buttonFormat || !g_timeFormat ||
        !g_badgeFormat || !g_groupFormat) {
        return false;
    }
    g_timeFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
    g_timeFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    g_badgeFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    g_badgeFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    g_badgeFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    g_buttonFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    g_buttonFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    g_buttonFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    for (IDWriteTextFormat* f : {g_titleFormat, g_textFormat, g_headerFormat}) {
        IDWriteInlineObject* ellipsis = nullptr;
        g_dwrite->CreateEllipsisTrimmingSign(f, &ellipsis);
        f->SetTrimming(&trimming, ellipsis);
        if (ellipsis) ellipsis->Release();
        f->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, kLine, kLine * 0.8f);
    }
    if (g_groupFormat) {  // long app names get an ellipsis
        IDWriteInlineObject* ellipsis = nullptr;
        g_dwrite->CreateEllipsisTrimmingSign(g_groupFormat, &ellipsis);
        g_groupFormat->SetTrimming(&trimming, ellipsis);
        if (ellipsis) ellipsis->Release();
    }
    g_titleFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    g_headerFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    g_textFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_EMERGENCY_BREAK);
    g_letterFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    g_letterFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    return true;
}

void ReleaseCard(Card& card) {
    for (IUnknown* object : std::initializer_list<IUnknown*>{card.header, card.title, card.text, card.icon, card.bd.bitmap, card.menuBd.bitmap}) {
        if (object) object->Release();
    }
    card.header = card.title = card.text = nullptr;
    card.icon = nullptr;
    card.bd = {};
    card.menuBd = {};
}

ID2D1Bitmap* LoadBitmapUncached(const std::wstring& path) {
    if (path.empty() || !g_wic) return nullptr;
    ID2D1Bitmap* bitmap = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* converter = nullptr;
    if (SUCCEEDED(g_wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad,
                                                   &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame))) {
        IWICBitmapSource* source = frame;
        UINT width = 0, height = 0;
        UINT side = (UINT)(kIcon * Scale() * 2 + 1);  // 2x for crisp downscaling
        if (SUCCEEDED(frame->GetSize(&width, &height)) && width && height && std::min(width, height) > side &&
            SUCCEEDED(g_wic->CreateBitmapScaler(&scaler))) {
            double fit = (double)side / std::min(width, height);
            UINT w = std::max(1u, (UINT)(width * fit + 0.5)), h = std::max(1u, (UINT)(height * fit + 0.5));
            if (SUCCEEDED(scaler->Initialize(frame, w, h, WICBitmapInterpolationModeFant))) source = scaler;
        }
        if (SUCCEEDED(g_wic->CreateFormatConverter(&converter)) &&
            SUCCEEDED(converter->Initialize(source, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                            WICBitmapPaletteTypeMedianCut))) {
            g_target->CreateBitmapFromWicBitmap(converter, nullptr, &bitmap);
        }
    }
    for (IUnknown* object : std::initializer_list<IUnknown*>{converter, scaler, frame, decoder}) {
        if (object) object->Release();
    }
    return bitmap;
}

std::map<std::wstring, ID2D1Bitmap*> g_iconCache;  // the center shows many cards: each icon is decoded once

ID2D1Bitmap* LoadBitmap(const std::wstring& path) {
    if (path.empty()) return nullptr;
    std::wstring key = path + L"|" + std::to_wstring((UINT)(kIcon * Scale() * 2 + 1));
    auto it = g_iconCache.find(key);
    if (it != g_iconCache.end()) {
        it->second->AddRef();
        return it->second;
    }
    ID2D1Bitmap* bitmap = LoadBitmapUncached(path);
    if (bitmap) {
        bitmap->AddRef();  // the cache keeps one reference
        g_iconCache[key] = bitmap;
    }
    return bitmap;
}

void ClearIconCache() {
    for (auto& entry : g_iconCache) entry.second->Release();
    g_iconCache.clear();
}

// Chat apps leave Markdown in toasts: marks are dropped, the text stays plain.
std::wstring Unmark(std::wstring text) {
    for (const wchar_t* mark : {L"**", L"__", L"~~"}) {
        for (size_t at; (at = text.find(mark)) != std::wstring::npos;) text.erase(at, 2);
    }
    return text;
}

void LayoutCard(Card& card) {
    float textWidth = g_settings.width - 2 * kPadX - kIcon - kIconGap;
    float headW = g_centerOpen ? textWidth - 56 : textWidth;  // header and title leave room for the time in the center
    std::wstring header = card.info.timeSensitive ? g_settings.tsLabel : L"";
    std::wstring title = card.info.title.empty() ? card.info.app : card.info.title;
    if (g_settings.showAppName && !card.info.app.empty() && title != card.info.app) {
        title = card.info.app + L"\n" + title;  // app name as its own first line, like macOS
    }
    bool twoLineTitle = title.find(L'\n') != std::wstring::npos;
    std::wstring body = Unmark(card.info.text);
    for (auto& c : header) c = towupper(c);
    if (!header.empty()) {
        g_dwrite->CreateTextLayout(header.c_str(), (UINT32)header.size(), g_headerFormat, headW, kLine, &card.header);
    }
    g_dwrite->CreateTextLayout(title.c_str(), (UINT32)title.size(), twoLineTitle ? g_textFormat : g_titleFormat,
                               headW, twoLineTitle ? 2 * kLine : kLine, &card.title);
    if (twoLineTitle && card.title) {
        size_t nl = title.find(L'\n');
        card.title->SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD, DWRITE_TEXT_RANGE{0, (UINT32)title.size()});
        (void)nl;
    }
    // macOS: the text block is at most maxLines lines in total (header, title and body together); what doesn't fit is
    // cut with an ellipsis. The card is never shorter than minLines lines, and the text stays centered in it.
    int usedLines = (card.header ? 1 : 0) + (twoLineTitle ? 2 : 1);
    float bodyMax = (float)std::max(1, g_settings.maxLines - usedLines) * kLine;
    if (!body.empty()) {
        g_dwrite->CreateTextLayout(body.c_str(), (UINT32)body.size(), g_textFormat, textWidth, bodyMax, &card.text);
    }
    float height = card.header ? kLine : 0;
    DWRITE_TEXT_METRICS m{};
    if (card.title && SUCCEEDED(card.title->GetMetrics(&m))) height += std::min(m.height, (twoLineTitle ? 2 : 1) * kLine);
    if (card.text && SUCCEEDED(card.text->GetMetrics(&m))) height += std::min(m.height, bodyMax);
    card.textHeight = height;
    card.height = std::max({height, g_settings.minLines * kLine, kIcon}) + 2 * kPadY;
    card.baseHeight = card.height;
    card.icon = LoadBitmap(card.info.image);
}

////////////////////////////////////////////////////////////////////////////////
// Background blur. The screen behind a card is captured (the card window is excluded from capture, so it never
// sees itself), reduced 4x, blurred with three box passes, saturated, and drawn under the translucent card. Only the
// card's own region is processed, so it is cheap; it is refreshed twice a second and when a card has moved.

float g_winX = 0, g_winY = 0, g_drawScale = 1;  // window origin in screen pixels and the scale, set by Render
HDC g_capDC = nullptr;
HBITMAP g_capBitmap = nullptr;
void* g_capBits = nullptr;
SIZE g_capSize{};
bool g_blurActive = false;  // the window could be excluded from capture
constexpr int kDownscale = 4;

// Sliding-window box blur of an RGB float image, edges clamped.
void BoxBlur(std::vector<float>& a, int w, int h, int r) {
    if (r < 1 || w < 1 || h < 1) return;
    std::vector<float> line((size_t)std::max(w, h));
    float norm = 1.0f / (2 * r + 1);
    for (int c = 0; c < 3; c++) {
        for (int y = 0; y < h; y++) {
            float* row = &a[(size_t)y * w * 3 + c];
            float sum = 0;
            for (int i = -r; i <= r; i++) sum += row[std::clamp(i, 0, w - 1) * 3];
            for (int x = 0; x < w; x++) {
                line[x] = sum * norm;
                sum += row[std::min(x + r + 1, w - 1) * 3] - row[std::max(x - r, 0) * 3];
            }
            for (int x = 0; x < w; x++) row[x * 3] = line[x];
        }
        size_t stride = (size_t)w * 3;
        for (int x = 0; x < w; x++) {
            float* col = &a[(size_t)x * 3 + c];
            float sum = 0;
            for (int i = -r; i <= r; i++) sum += col[(size_t)std::clamp(i, 0, h - 1) * stride];
            for (int y = 0; y < h; y++) {
                line[y] = sum * norm;
                sum += col[(size_t)std::min(y + r + 1, h - 1) * stride] - col[(size_t)std::max(y - r, 0) * stride];
            }
            for (int y = 0; y < h; y++) col[(size_t)y * stride] = line[y];
        }
    }
}

void CaptureBackdrop(Backdrop& bd, float dipTop, float dipHeight, float dipLeft, float dipWidth, float scale, ULONGLONG now) {
    bd.at = now;  // also when it fails: no retry on every frame
    bd.top = dipTop;
    float radiusPx = g_settings.blurStrength * scale;
    int pad = (int)(radiusPx * 1.5f) + 2;
    float left = g_winX + dipLeft * scale, top = g_winY + dipTop * scale;
    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN), vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN), vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    int l = std::max(vx, (int)std::floor(left) - pad), t = std::max(vy, (int)std::floor(top) - pad);
    int r = std::min(vx + vw, (int)std::ceil(left + dipWidth * scale) + pad);
    int b = std::min(vy + vh, (int)std::ceil(top + dipHeight * scale) + pad);
    int cw = r - l, ch = b - t;
    if (cw <= 0 || ch <= 0 || cw > 4000 || ch > 4000) return;

    if (!g_capDC) g_capDC = CreateCompatibleDC(nullptr);
    if (!g_capDC) return;
    if (!g_capBitmap || g_capSize.cx != cw || g_capSize.cy != ch) {
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), cw, -ch, 1, 32, BI_RGB};
        void* bits = nullptr;
        HBITMAP created = CreateDIBSection(g_capDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!created) return;
        SelectObject(g_capDC, created);
        if (g_capBitmap) DeleteObject(g_capBitmap);
        g_capBitmap = created;
        g_capBits = bits;
        g_capSize = {cw, ch};
    }
    HDC screen = GetDC(nullptr);
    BOOL ok = screen && BitBlt(g_capDC, 0, 0, cw, ch, screen, l, t, SRCCOPY);
    if (screen) ReleaseDC(nullptr, screen);
    if (!ok) return;

    int sw = (cw + kDownscale - 1) / kDownscale, sh = (ch + kDownscale - 1) / kDownscale;
    std::vector<float> small((size_t)sw * sh * 3);
    const UINT32* pixels = (const UINT32*)g_capBits;
    for (int y = 0; y < sh; y++) {
        for (int x = 0; x < sw; x++) {
            float sum[3] = {0, 0, 0};
            int count = 0;
            for (int yy = y * kDownscale; yy < std::min(ch, (y + 1) * kDownscale); yy++) {
                for (int xx = x * kDownscale; xx < std::min(cw, (x + 1) * kDownscale); xx++) {
                    UINT32 p = pixels[(size_t)yy * cw + xx];
                    sum[0] += (p >> 16) & 0xff;
                    sum[1] += (p >> 8) & 0xff;
                    sum[2] += p & 0xff;
                    count++;
                }
            }
            for (int c = 0; c < 3; c++) small[((size_t)y * sw + x) * 3 + c] = count ? sum[c] / count : 0;
        }
    }
    int blurRadius = std::max(1, (int)(radiusPx / kDownscale));
    for (int pass = 0; pass < 3; pass++) BoxBlur(small, sw, sh, blurRadius);

    std::vector<UINT32> out((size_t)sw * sh);
    float saturation = g_settings.blurSaturation;
    for (size_t i = 0; i < out.size(); i++) {
        float R = small[i * 3], G = small[i * 3 + 1], B = small[i * 3 + 2];
        float gray = 0.299f * R + 0.587f * G + 0.114f * B;
        R = std::clamp(gray + (R - gray) * saturation, 0.0f, 255.0f);
        G = std::clamp(gray + (G - gray) * saturation, 0.0f, 255.0f);
        B = std::clamp(gray + (B - gray) * saturation, 0.0f, 255.0f);
        out[i] = 0xFF000000u | ((UINT32)(R + 0.5f) << 16) | ((UINT32)(G + 0.5f) << 8) | (UINT32)(B + 0.5f);
    }
    D2D1_BITMAP_PROPERTIES props{{DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED}, 96, 96};
    ID2D1Bitmap* bitmap = nullptr;
    if (SUCCEEDED(g_target->CreateBitmap(D2D1_SIZE_U{(UINT32)sw, (UINT32)sh}, out.data(), sw * 4, &props, &bitmap))) {
        if (bd.bitmap) bd.bitmap->Release();
        bd.bitmap = bitmap;
        bd.capL = l;
        bd.capT = t;
        bd.capW = cw;
        bd.capH = ch;
    }
}

float MenuHeight();  // defined with the menu

void UpdateOneBackdrop(Backdrop& bd, float top, float height, float left, float width, float scale, ULONGLONG now) {
    ULONGLONG age = now - bd.at;
    bool moved = std::fabs(top - bd.top) > 4;
    if (!bd.at || age >= 500 || (moved && age >= 120)) CaptureBackdrop(bd, top, height, left, width, scale, now);
}

void UpdateBackdrops(ULONGLONG now, float scale) {
    if (!g_blurActive || !g_settings.blur) return;
    if (g_centerOpen) {
        UpdateOneBackdrop(g_centerBd, 0, g_viewH, 0, g_settings.width + 2 * kPad, scale, now);
        return;
    }
    for (auto& card : g_cards) {
        UpdateOneBackdrop(card.bd, card.top, card.height, kPad, g_settings.width, scale, now);
        if (card.menuOpen && !card.goneAt) {
            float menuTop = g_settings.top ? card.top + card.height - 4 : card.top + 4 - MenuHeight();
            UpdateOneBackdrop(card.menuBd, menuTop, MenuHeight(), kPad + g_settings.width + 10 - 190, 190, scale, now);
        }
    }
}

// Excluding the card window from capture is what lets it capture what's behind it; without blur it stays capturable.
void ApplyCaptureAffinity() {
    g_blurActive = false;
    HWND window = g_window;
    if (!window) return;
    constexpr DWORD kExcludeFromCapture = 0x11;  // WDA_EXCLUDEFROMCAPTURE
    if (g_settings.blur) {
        g_blurActive = SetWindowDisplayAffinity(window, kExcludeFromCapture) != 0;
    } else {
        SetWindowDisplayAffinity(window, 0);
    }
    Log(L"Blur %s", g_blurActive ? L"on" : L"off");
}

ID2D1SolidColorBrush* Brush(UINT32 rgb, float alpha) {
    ID2D1SolidColorBrush* brush = nullptr;
    D2D1_COLOR_F color{((rgb >> 16) & 0xff) / 255.0f, ((rgb >> 8) & 0xff) / 255.0f, (rgb & 0xff) / 255.0f, alpha};
    g_target->CreateSolidColorBrush(&color, nullptr, &brush);
    return brush;
}

void FillRounded(D2D1_RECT_F rect, float radius, UINT32 rgb, float alpha) {
    if (ID2D1SolidColorBrush* brush = Brush(rgb, alpha)) {
        D2D1_ROUNDED_RECT rounded{rect, radius, radius};
        g_target->FillRoundedRectangle(&rounded, brush);
        brush->Release();
    }
}

void StrokeRounded(D2D1_RECT_F rect, float radius, UINT32 rgb, float alpha, float width) {
    if (ID2D1SolidColorBrush* brush = Brush(rgb, alpha)) {
        D2D1_RECT_F inner{rect.left + width / 2, rect.top + width / 2, rect.right - width / 2, rect.bottom - width / 2};
        D2D1_ROUNDED_RECT rounded{inner, radius, radius};
        g_target->DrawRoundedRectangle(&rounded, brush, width);
        brush->Release();
    }
}

void DrawLayout(IDWriteTextLayout* layout, float x, float y, UINT32 rgb, float alpha) {
    if (!layout) return;
    if (ID2D1SolidColorBrush* ink = Brush(rgb, alpha)) {
        g_target->DrawTextLayout(D2D1_POINT_2F{x, y}, layout, ink, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        ink->Release();
    }
}

D2D1_POINT_2F CloseCenter(const D2D1_RECT_F& rect) {
    return {rect.left + 4, rect.top + 6};
}

// One translucent panel (a card or the snooze list): shadow, blurred backdrop, tint, border.
void DrawPanel(D2D1_RECT_F rect, float radius, Backdrop& bd, float xOff, float alpha) {
    const Theme& th = g_theme;
    for (int layer = 5; layer >= 1; layer--) {  // soft shadow
        float grow = layer * 2.5f;
        FillRounded({rect.left - grow, rect.top - grow + 6, rect.right + grow, rect.bottom + grow + 6}, radius + grow,
                    0x000000, 0.03f * alpha);
    }
    if (bd.bitmap && g_settings.blur && g_blurActive) {
        D2D1_SIZE_U px = bd.bitmap->GetPixelSize();
        float sx = (bd.capW / g_drawScale) / px.width, sy = (bd.capH / g_drawScale) / px.height;
        float bx = (bd.capL - g_winX) / g_drawScale + xOff, by = (bd.capT - g_winY) / g_drawScale;
        D2D1_BITMAP_BRUSH_PROPERTIES bp{D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP,
                                        D2D1_BITMAP_INTERPOLATION_MODE_LINEAR};
        D2D1_BRUSH_PROPERTIES common{alpha, D2D1::Matrix3x2F::Scale(sx, sy) * D2D1::Matrix3x2F::Translation(bx, by)};
        ID2D1BitmapBrush* backdropBrush = nullptr;
        if (SUCCEEDED(g_target->CreateBitmapBrush(bd.bitmap, &bp, &common, &backdropBrush)) && backdropBrush) {
            D2D1_ROUNDED_RECT clip{rect, radius, radius};
            g_target->FillRoundedRectangle(&clip, backdropBrush);
            backdropBrush->Release();
        }
    }
    FillRounded(rect, radius, th.card, th.cardAlpha * alpha);
    StrokeRounded(rect, radius, th.border, th.borderAlpha * alpha, 1);
}

// Card actions, in DIPs (the Options button, the snooze list and the reply row follow the macOS Tahoe screenshot).
constexpr float kReplyExtra = 34;  // height the reply row adds to a card
constexpr float kMenuW = 190, kMenuItemH = 24, kMenuPad = 6, kMenuRadius = 14;
constexpr float kBtnH = 20, kOptionsW = 80, kReplyW = 56, kFieldH = 28;

enum class MenuKind { Reply, Action, Snooze };
constexpr float kMenuSep = 9;  // extra space (with a thin line) between groups of items
struct MenuItem {
    std::wstring label;
    MenuKind kind;
    int value;  // Action: index in the toast's buttons; Snooze: minutes
    float y;    // top, from the top of the list
};
std::vector<MenuItem> g_menuItems;  // the items of the open Options list
float g_menuHeight = 0;

float MenuHeight() {
    return g_menuHeight;
}
D2D1_RECT_F RectOptions(const D2D1_RECT_F& r) {
    return {r.right - kPadX - kOptionsW, r.bottom - kPadY - kBtnH, r.right - kPadX, r.bottom - kPadY};
}
D2D1_RECT_F RectReply(const D2D1_RECT_F& r) {
    D2D1_RECT_F o = RectOptions(r);
    return {o.left - 6 - kReplyW, o.top, o.left - 6, o.bottom};
}
D2D1_RECT_F RectField(const D2D1_RECT_F& r) {
    return {r.left + kPadX, r.bottom - kPadY - kFieldH, r.right - kPadX, r.bottom - kPadY};
}
D2D1_RECT_F RectSend(const D2D1_RECT_F& f) {
    return {f.right - 25, f.top + 3, f.right - 3, f.bottom - 3};
}
bool HasMenu(const Card& card) {
    return !g_centerOpen || card.info.hasReply || !card.info.actionLabels.empty();
}
D2D1_RECT_F RectMenu(const D2D1_RECT_F& r) {
    float left = r.right + 10 - kMenuW;
    bool up = !g_settings.top;
    if (g_centerOpen) up = r.bottom - 4 + MenuHeight() > g_viewH - kPad;  // no room below: open upward
    float top = up ? r.top + 4 - MenuHeight() : r.bottom - 4;
    return {left, top, left + kMenuW, top + MenuHeight()};
}
D2D1_RECT_F RectItem(const D2D1_RECT_F& m, int i) {
    float y = g_menuItems[i].y;
    return {m.left + 4, m.top + y, m.right - 4, m.top + y + kMenuItemH};
}

// The Options list: Reply (if the toast has a reply box), the toast's own buttons, then the snooze times.
void BuildMenuItems(const Card& card) {
    g_menuItems.clear();
    float y = kMenuPad;
    auto add = [&](const std::wstring& label, MenuKind kind, int value, bool firstOfGroup) {
        if (firstOfGroup && !g_menuItems.empty()) y += kMenuSep;
        g_menuItems.push_back({label, kind, value, y});
        y += kMenuItemH;
    };
    if (card.info.hasReply) add(L"Reply\u2026", MenuKind::Reply, 0, false);
    for (size_t i = 0; i < card.info.actionLabels.size(); i++) {
        add(card.info.actionLabels[i], MenuKind::Action, (int)i, i == 0);
    }
    bool first = true;
    if (g_centerOpen) {  // a notification in the center is already waiting: no snooze
        g_menuHeight = y + kMenuPad;
        return;
    }
    auto snooze = [&](const std::wstring& label, int minutes) {
        add(label, MenuKind::Snooze, minutes, first);
        first = false;
    };
    for (int m : g_settings.snoozeMinutes) {
        snooze(m == 1    ? L"Remind Me in a Minute"
               : m == 60 ? L"Remind Me in an Hour"
               : m > 60 && m % 60 == 0 ? L"Remind Me in " + std::to_wstring(m / 60) + L" Hours"
                                       : L"Remind Me in " + std::to_wstring(m) + L" Minutes",
               m);
    }
    SYSTEMTIME st;
    GetLocalTime(&st);
    int nowMinute = st.wHour * 60 + st.wMinute;
    if (g_settings.snoozeAfternoon && nowMinute < 15 * 60) snooze(L"Remind Me This Afternoon", 15 * 60 - nowMinute);
    if (g_settings.snoozeTomorrow) snooze(L"Remind Me Tomorrow", 24 * 60 - nowMinute + 9 * 60);
    if (first) snooze(L"Remind Me in 15 Minutes", 15);
    g_menuHeight = y + kMenuPad;
}

void DrawButton(const D2D1_RECT_F& r, const wchar_t* label, bool chevron, bool hover, float alpha) {
    const Theme& th = g_theme;
    FillRounded({r.left - 2, r.top - 2, r.right + 2, r.bottom + 2}, kBtnH / 2 + 2, th.card, 0.85f * alpha);  // text below
    FillRounded(r, kBtnH / 2, th.button, (hover ? 0.42f : 0.28f) * alpha);
    D2D1_RECT_F box{r.left, r.top + 1, r.right - (chevron ? 12 : 0), r.bottom + 1};
    if (ID2D1SolidColorBrush* ink = Brush(th.ink, th.inkAlpha * alpha)) {
        g_target->DrawText(label, (UINT32)wcslen(label), g_buttonFormat, &box, ink);
        if (chevron) {
            float x = r.right - 14, y = (r.top + r.bottom) / 2;
            g_target->DrawLine({x - 3.5f, y - 1.5f}, {x, y + 2}, ink, 1.5f);
            g_target->DrawLine({x, y + 2}, {x + 3.5f, y - 1.5f}, ink, 1.5f);
        }
        ink->Release();
    }
}

void DrawReplyField(Card& card, const D2D1_RECT_F& rect, float alpha) {
    const Theme& th = g_theme;
    D2D1_RECT_F f = RectField(rect);
    FillRounded(f, kFieldH / 2, th.ink, 0.08f * alpha);
    if (card.replyError) StrokeRounded(f, kFieldH / 2, 0xFF453A, 0.85f * alpha, 1);
    else StrokeRounded(f, kFieldH / 2, th.ink, 0.15f * alpha, 1);
    D2D1_RECT_F inner{f.left + 12, f.top, f.right - 32, f.bottom};
    float innerW = inner.right - inner.left, textX = 0;
    g_target->PushAxisAlignedClip(inner, D2D1_ANTIALIAS_MODE_ALIASED);
    if (card.draft.empty()) {
        std::wstring hint = card.replyError ? (card.errorReason == 2   ? L"Notification not found in the center"
                                               : card.errorReason == 3 ? L"No reply box found in the toast"
                                               : card.errorReason == 4 ? L"Send button not found"
                                               : card.errorReason == 5 ? L"Couldn't enter the text"
                                               : card.errorReason == 6 ? L"Couldn't open the center"
                                                                       : L"Couldn't send. Press Return to retry.")
                            : card.info.replyPlaceholder.empty() ? L"Reply" : card.info.replyPlaceholder;
        if (ID2D1SolidColorBrush* ink = Brush(th.ink, th.subAlpha * alpha)) {
            D2D1_RECT_F box{inner.left, f.top + 6, inner.right, f.bottom};
            g_target->DrawText(hint.c_str(), (UINT32)hint.size(), g_textFormat, &box, ink);
            ink->Release();
        }
    } else {
        IDWriteTextLayout* layout = nullptr;
        g_dwrite->CreateTextLayout(card.draft.c_str(), (UINT32)card.draft.size(), g_textFormat, 10000, kLine, &layout);
        if (layout) {
            layout->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
            DWRITE_TEXT_METRICS m{};
            layout->GetMetrics(&m);
            textX = std::min(0.0f, innerW - m.widthIncludingTrailingWhitespace - 2);  // the end stays visible
            DrawLayout(layout, inner.left + textX, f.top + 6, th.ink, (card.sending ? 0.5f : th.inkAlpha) * alpha);
            textX += m.widthIncludingTrailingWhitespace;
            layout->Release();
        }
    }
    if (!card.sending && (NowMs() / 500) % 2 == 0) {  // caret (at the end of the text)
        if (ID2D1SolidColorBrush* ink = Brush(th.ink, 0.9f * alpha)) {
            float x = inner.left + textX + 1;
            g_target->DrawLine({x, f.top + 7}, {x, f.bottom - 7}, ink, 1.0f);
            ink->Release();
        }
    }
    g_target->PopAxisAlignedClip();
    D2D1_RECT_F s = RectSend(f);
    bool ready = !card.draft.empty() && !card.sending;
    float cx = (s.left + s.right) / 2, cy = (s.top + s.bottom) / 2;
    D2D1_ELLIPSE circle{{cx, cy}, (s.right - s.left) / 2, (s.right - s.left) / 2};
    if (ID2D1SolidColorBrush* fill = Brush(0x0A84FF, (ready ? 1.0f : 0.35f) * alpha)) {
        g_target->FillEllipse(&circle, fill);
        fill->Release();
    }
    if (ID2D1SolidColorBrush* white = Brush(0xFFFFFF, alpha)) {  // arrow up
        g_target->DrawLine({cx, cy + 4}, {cx, cy - 4}, white, 1.6f);
        g_target->DrawLine({cx - 3.5f, cy - 0.5f}, {cx, cy - 4}, white, 1.6f);
        g_target->DrawLine({cx + 3.5f, cy - 0.5f}, {cx, cy - 4}, white, 1.6f);
        white->Release();
    }
}

void DrawCardActions(Card& card, int index, const D2D1_RECT_F& rect, float alpha, bool hovered) {
    if (card.replyOpen) {
        DrawReplyField(card, rect, alpha);
        return;
    }
    if ((!hovered && !card.menuOpen) || !HasMenu(card)) return;
    bool mine = g_hover.card == index;
    DrawButton(RectOptions(rect), L"Options", true, card.menuOpen || (mine && g_hover.kind == HitKind::Options), alpha);
}

// The snooze list: styled like its card (same shadow, blur, tint and border), drawn above the cards below it.
void DrawMenu(Card& card, int index, float xOff, float alpha) {
    const Theme& th = g_theme;
    D2D1_RECT_F cardRect{kPad + xOff, card.top, kPad + xOff + g_settings.width, card.top + card.height};
    D2D1_RECT_F m = RectMenu(cardRect);
    DrawPanel(m, kMenuRadius, g_centerOpen ? g_centerBd : card.menuBd, xOff, alpha);
    for (size_t i = 0; i < g_menuItems.size(); i++) {
        D2D1_RECT_F item = RectItem(m, (int)i);
        if (i > 0 && g_menuItems[i].y - g_menuItems[i - 1].y > kMenuItemH + 0.5f) {  // between groups
            if (ID2D1SolidColorBrush* line = Brush(th.ink, 0.14f * alpha)) {
                float ly = m.top + g_menuItems[i - 1].y + kMenuItemH + kMenuSep / 2;
                g_target->DrawLine({m.left + 12, ly}, {m.right - 12, ly}, line, 1.0f);
                line->Release();
            }
        }
        if (g_hover.card == index && g_hover.kind == HitKind::Item && g_hover.item == (int)i) {
            FillRounded(item, 6, th.ink, 0.10f * alpha);
        }
        if (ID2D1SolidColorBrush* ink = Brush(th.ink, th.inkAlpha * alpha)) {
            D2D1_RECT_F box{item.left + 12, item.top + 4, item.right - 6, item.bottom};
            g_target->DrawText(g_menuItems[i].label.c_str(), (UINT32)g_menuItems[i].label.size(), g_textFormat, &box, ink);
            ink->Release();
        }
    }
}

std::wstring FormatWhen(unsigned long long when);  // defined with the center layout

void DrawCard(Card& card, int index, float xOff, float alpha) {
    const Theme& th = g_theme;
    float width = g_settings.width;
    D2D1_RECT_F rect{kPad + xOff, card.top, kPad + xOff + width, card.top + card.height};
    float radius = std::min(g_settings.radius, card.height / 2);
    bool hovered = !card.goneAt && g_hover.card == index;

    DrawPanel(rect, radius, g_centerOpen ? g_centerBd : card.bd, xOff, alpha);

    // Icon: rounded square (an approximation of the macOS icon shape), centered vertically.
    float cx = rect.left + kPadX + kIcon / 2, cy = rect.top + card.baseHeight / 2;
    D2D1_ROUNDED_RECT shape{{cx - kIcon / 2, cy - kIcon / 2, cx + kIcon / 2, cy + kIcon / 2}, kIcon * 0.225f,
                            kIcon * 0.225f};
    ID2D1BitmapBrush* iconBrush = nullptr;
    if (card.icon) {
        D2D1_SIZE_F size = card.icon->GetSize();
        float fit = kIcon / std::min(size.width, size.height);
        D2D1_BITMAP_BRUSH_PROPERTIES props{D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP,
                                           D2D1_BITMAP_INTERPOLATION_MODE_LINEAR};
        D2D1_BRUSH_PROPERTIES common{alpha, D2D1::Matrix3x2F::Scale(fit, fit) *
                                                D2D1::Matrix3x2F::Translation(cx - size.width * fit / 2,
                                                                              cy - size.height * fit / 2)};
        g_target->CreateBitmapBrush(card.icon, &props, &common, &iconBrush);
    }
    if (iconBrush) {
        g_target->FillRoundedRectangle(&shape, iconBrush);
        iconBrush->Release();
    } else {
        if (ID2D1SolidColorBrush* fill = Brush(0x808080, 0.3f * alpha)) {
            g_target->FillRoundedRectangle(&shape, fill);
            fill->Release();
        }
        std::wstring source = card.info.app.empty() ? card.info.title : card.info.app;
        if (!source.empty()) {
            if (ID2D1SolidColorBrush* ink = Brush(th.ink, alpha)) {
                std::wstring letter(1, (wchar_t)towupper(source[0]));
                D2D1_RECT_F box{cx - kIcon / 2, cy - kIcon / 2, cx + kIcon / 2, cy + kIcon / 2};
                g_target->DrawText(letter.c_str(), 1, g_letterFormat, &box, ink);
                ink->Release();
            }
        }
    }

    if (g_centerOpen && card.stackN >= 2) {  // how many notifications are in the stack
        float bx = cx + kIcon / 2 - 1, by = cy - kIcon / 2 + 1;
        D2D1_ELLIPSE badge{{bx, by}, 8.5f, 8.5f};
        if (ID2D1SolidColorBrush* fill = Brush(th.card, 0.97f * alpha)) {
            g_target->FillEllipse(&badge, fill);
            fill->Release();
        }
        std::wstring count = std::to_wstring(card.stackN);
        if (ID2D1SolidColorBrush* ink = Brush(th.ink, th.inkAlpha * alpha)) {
            D2D1_RECT_F box{bx - 9, by - 9, bx + 9, by + 9};
            g_target->DrawText(count.c_str(), (UINT32)count.size(), g_badgeFormat, &box, ink);
            ink->Release();
        }
    }
    float textLeft = rect.left + kPadX + kIcon + kIconGap;
    float y = rect.top + (card.baseHeight - card.textHeight) / 2;
    if (card.header) {
        DrawLayout(card.header, textLeft, y, th.ink, th.subAlpha * alpha);
        y += kLine;
    }
    DrawLayout(card.title, textLeft, y, th.ink, th.inkAlpha * alpha);
    if (g_centerOpen && card.info.when) {  // when it arrived, at the right of the title row
        std::wstring when = FormatWhen(card.info.when);
        if (ID2D1SolidColorBrush* ink = Brush(th.ink, th.subAlpha * alpha)) {
            D2D1_RECT_F box{rect.right - kPadX - 80, y + 1, rect.right - kPadX, y + kLine};
            g_target->DrawText(when.c_str(), (UINT32)when.size(), g_timeFormat, &box, ink);
            ink->Release();
        }
    }
    DWRITE_TEXT_METRICS m{};
    if (card.title && SUCCEEDED(card.title->GetMetrics(&m))) y += std::max(kLine, m.height);
    DrawLayout(card.text, textLeft, y, th.ink, th.inkAlpha * alpha);

    DrawCardActions(card, index, rect, alpha, hovered);

    if (hovered) {  // close button in the top-left corner, as on macOS
        D2D1_POINT_2F c = CloseCenter(rect);
        bool over = g_hover.kind == HitKind::Close;
        D2D1_ELLIPSE circle{c, 10, 10};
        if (ID2D1SolidColorBrush* fill = Brush(th.card, 0.96f)) {
            g_target->FillEllipse(&circle, fill);
            fill->Release();
        }
        if (ID2D1SolidColorBrush* fill = Brush(th.button, over ? 0.45f : 0.3f)) {
            g_target->FillEllipse(&circle, fill);
            fill->Release();
        }
        if (ID2D1SolidColorBrush* ink = Brush(th.ink, 0.75f)) {
            g_target->DrawLine({c.x - 3.5f, c.y - 3.5f}, {c.x + 3.5f, c.y + 3.5f}, ink, 1.3f);
            g_target->DrawLine({c.x + 3.5f, c.y - 3.5f}, {c.x - 3.5f, c.y + 3.5f}, ink, 1.3f);
            ink->Release();
        }
    }
}

// Returns whether anything is still animating.
////////////////////////////////////////////////////////////////////////////////
// Notification Center layout: cards of one app fold into a stack (newest in front); only the first few stacks show,
// the rest wait behind "N more notifications"; a click on a stack unfolds it.

constexpr float kPeek = 8, kLayerInset = 12, kStackGap = 8, kPillH = 24;

struct Group {
    std::wstring key;
    std::vector<int> members;  // card indices, newest first
    bool expanded = false;
};
struct Pill {
    D2D1_RECT_F r;
    HitKind kind;
    int group;
    std::wstring label;
};
std::vector<Group> g_groups;  // computed by LayoutCenter every frame
std::vector<Pill> g_pills;
std::vector<std::wstring> g_expandedKeys;
bool g_showAll = false;  // "N more notifications" was pressed

std::wstring GroupKey(const ToastInfo& info) {
    return Lower(info.aumid.empty() ? info.app : info.aumid);
}
bool IsExpanded(const std::wstring& key) {
    return std::find(g_expandedKeys.begin(), g_expandedKeys.end(), key) != g_expandedKeys.end();
}
void SetExpanded(const std::wstring& key, bool expanded) {
    std::erase(g_expandedKeys, key);
    if (expanded) g_expandedKeys.push_back(key);
}
void StoreRemove(long long arrival, ULONGLONG now);  // defined with the center view

void ClearGroup(const std::wstring& key, ULONGLONG now) {
    std::vector<long long> arrivals;
    for (const Card& c : g_cards) {
        if (!c.goneAt && GroupKey(c.info) == key) arrivals.push_back(c.info.arrival);
    }
    for (long long a : arrivals) StoreRemove(a, now);
    SetExpanded(key, false);
}

std::wstring FormatWhen(unsigned long long when) {
    FILETIME nowFt;
    GetSystemTimeAsFileTime(&nowFt);
    unsigned long long now = ((unsigned long long)nowFt.dwHighDateTime << 32) | nowFt.dwLowDateTime;
    long long minutes = (long long)((now > when ? now - when : 0) / 600000000ULL);
    if (minutes < 1) return L"now";
    if (minutes < 60) return std::to_wstring(minutes) + L"m ago";
    FILETIME w{(DWORD)when, (DWORD)(when >> 32)}, wl, nl;
    FileTimeToLocalFileTime(&w, &wl);
    FileTimeToLocalFileTime(&nowFt, &nl);
    SYSTEMTIME ws, ns;
    FileTimeToSystemTime(&wl, &ws);
    FileTimeToSystemTime(&nl, &ns);
    WCHAR buffer[64] = L"";
    if (ws.wYear == ns.wYear && ws.wMonth == ns.wMonth && ws.wDay == ns.wDay) {
        GetTimeFormatW(LOCALE_USER_DEFAULT, TIME_NOSECONDS, &ws, nullptr, buffer, ARRAYSIZE(buffer));
        return buffer;
    }
    auto day = [](const FILETIME& f) { return (((unsigned long long)f.dwHighDateTime << 32) | f.dwLowDateTime) / 864000000000ULL; };
    if (day(nl) - day(wl) == 1) return L"Yesterday";
    GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &ws, nullptr, buffer, ARRAYSIZE(buffer));
    return buffer;
}

void LayoutCenter(float follow, bool& animating, float& distance) {
    g_groups.clear();
    g_pills.clear();
    for (int n = (int)g_cards.size() - 1; n >= 0; n--) {
        if (g_cards[n].goneAt) continue;
        std::wstring key = GroupKey(g_cards[n].info);
        Group* group = nullptr;
        for (Group& g : g_groups) {
            if (g.key == key) group = &g;
        }
        if (!group) {
            g_groups.push_back({key, {}, IsExpanded(key)});
            group = &g_groups.back();
        }
        group->members.push_back(n);
    }
    std::vector<float> targetEdge(g_cards.size(), 0), targetVis(g_cards.size(), 0);
    for (Card& c : g_cards) c.stackN = 1;
    float y = distance, right = kPad + g_settings.width, mid = kPad + g_settings.width / 2;
    size_t shown = g_showAll ? g_groups.size() : std::min<size_t>(g_groups.size(), g_settings.centerVisible);
    int hidden = 0;
    std::vector<int> hiddenCards;
    for (size_t gi = 0; gi < g_groups.size(); gi++) {
        Group& g = g_groups[gi];
        int n = (int)g.members.size();
        if (gi >= shown) {
            hidden += n;
            hiddenCards.insert(hiddenCards.end(), g.members.begin(), g.members.end());
            continue;
        }
        if (n >= 2 && g.expanded) {  // unfolded: "Show Less" and an X (clears the stack) above its cards
            if (!g_cards[g.members[0]].info.app.empty()) {  // the app's name, bold, at the left
                g_pills.push_back({{kPad + 8, y, right - 22 - 6 - 84 - 6, y + 22}, HitKind::None, (int)gi,
                                   std::wstring(L"\x01") + g_cards[g.members[0]].info.app});
            }
            g_pills.push_back({{right - 22, y, right, y + 22}, HitKind::GroupClear, (int)gi, L"x"});  // X: clears the stack
            g_pills.push_back({{right - 22 - 6 - 84, y, right - 28, y + 22}, HitKind::GroupLess, (int)gi, L"Show Less"});
            y += 22 + kGap;
            for (int m : g.members) {
                targetEdge[m] = y;
                targetVis[m] = 1;
                y += g_cards[m].height + kGap;
            }
        } else {  // a single card, or a folded stack with the newest card in front
            for (int m : g.members) {
                targetEdge[m] = y;
                targetVis[m] = m == g.members[0] ? 1.0f : 0.0f;
            }
            Card& front = g_cards[g.members[0]];
            int layers = std::min(2, n - 1);
            if (n >= 2) front.stackN = n;
            y += front.height + layers * kPeek + (layers ? kStackGap : kGap);
        }
    }
    if (g_groups.size() > (size_t)g_settings.centerVisible) {  // "N more notifications" / "Show Less"
        std::wstring label = g_showAll ? L"Show Less" : std::to_wstring(hidden) + (hidden == 1 ? L" more notification" : L" more notifications");
        g_pills.push_back({{mid - 75, y + 2, mid + 75, y + 2 + kPillH}, HitKind::MorePill, -1, label});
        y += kPillH + kGap + 2;
    }
    for (int m : hiddenCards) targetEdge[m] = y;
    if (!g_stored.empty()) {  // "Clear All" closes the list, in the style of the "N more notifications" button
        g_pills.push_back({{mid - 75, y + 2, mid + 75, y + 2 + kPillH}, HitKind::ClearAll, -1, L"Clear All"});
        y += kPillH + kGap + 2;
    }
    for (size_t i = 0; i < g_cards.size(); i++) {
        Card& c = g_cards[i];
        if (c.goneAt) continue;
        if (c.edge < 0) {
            c.edge = targetEdge[i];
            c.vis = targetVis[i];
            continue;
        }
        c.edge += (targetEdge[i] - c.edge) * follow;
        if (std::fabs(targetEdge[i] - c.edge) < 0.3f) c.edge = targetEdge[i];
        else animating = true;
        c.vis += (targetVis[i] - c.vis) * std::min(1.0f, follow * 1.6f);
        if (std::fabs(targetVis[i] - c.vis) < 0.02f) c.vis = targetVis[i];
        else animating = true;
    }
    distance = y;
}

void DrawCenterPill(const D2D1_RECT_F& r, const wchar_t* label, bool hover) {
    const Theme& th = g_theme;
    if (label[0] == L'\x01') {  // a plain bold title, no button
        if (ID2D1SolidColorBrush* ink = Brush(th.ink, th.inkAlpha)) {
            g_target->DrawText(label + 1, (UINT32)wcslen(label + 1), g_groupFormat, &r, ink);
            ink->Release();
        }
        return;
    }
    float radius = (r.bottom - r.top) / 2;
    DrawPanel(r, radius, g_centerBd, 0, 1.0f);
    if (hover) FillRounded(r, radius, th.ink, 0.10f);
    if (wcscmp(label, L"x") == 0) {  // the round X button
        if (ID2D1SolidColorBrush* ink = Brush(th.ink, th.inkAlpha)) {
            float cx = (r.left + r.right) / 2, cy = (r.top + r.bottom) / 2, d = 3.5f;
            g_target->DrawLine({cx - d, cy - d}, {cx + d, cy + d}, ink, 1.5f);
            g_target->DrawLine({cx - d, cy + d}, {cx + d, cy - d}, ink, 1.5f);
            ink->Release();
        }
        return;
    }
    if (ID2D1SolidColorBrush* ink = Brush(th.ink, th.inkAlpha)) {
        D2D1_RECT_F box{r.left, r.top + 1, r.right, r.bottom + 1};
        g_target->DrawText(label, (UINT32)wcslen(label), g_buttonFormat, &box, ink);
        ink->Release();
    }
}

// The layers peeking out below the front card of a folded stack.
void DrawStackLayers(const Card& card, float xOff, float alpha) {
    int layers = std::min(2, card.stackN - 1);
    float right = kPad + xOff + g_settings.width, bottom = card.top + card.height;
    for (int i = layers; i >= 1; i--) {
        D2D1_RECT_F layer{kPad + xOff + i * kLayerInset, bottom - 20, right - i * kLayerInset, bottom + i * kPeek};
        g_target->PushAxisAlignedClip({layer.left - 10, bottom - 6, layer.right + 10, layer.bottom + 12},
                                      D2D1_ANTIALIAS_MODE_ALIASED);  // below the front card only
        DrawPanel(layer, 18, g_centerBd, xOff, alpha * (i == 1 ? 0.92f : 0.84f));
        g_target->PopAxisAlignedClip();
    }
}

// The top of the center when it is empty.
void DrawCenterHeader() {
    const Theme& th = g_theme;
    if (!g_stored.empty()) return;
    float mid = kPad + g_settings.width / 2;
    D2D1_RECT_F r{mid - 80, kPad + 2, mid + 80, kPad + 28};
    float radius = (r.bottom - r.top) / 2;
    DrawPanel(r, radius, g_centerBd, 0, 1.0f);
    const wchar_t* label = L"No Notifications";
    if (ID2D1SolidColorBrush* ink = Brush(th.ink, th.subAlpha)) {
        D2D1_RECT_F box{r.left, r.top + 1, r.right, r.bottom + 1};
        g_target->DrawText(label, (UINT32)wcslen(label), g_buttonFormat, &box, ink);
        ink->Release();
    }
}

bool Render() {
    ULONGLONG now = NowMs();
    g_cards.erase(std::remove_if(g_cards.begin(), g_cards.end(),
                                 [&](Card& c) {
                                     bool done = c.goneAt && now - c.goneAt >= kOutMs;
                                     if (done) ReleaseCard(c);
                                     return done;
                                 }),
                  g_cards.end());
    g_liveCards = (int)std::count_if(g_cards.begin(), g_cards.end(), [](const Card& c) { return !c.goneAt; });
    if (g_cards.empty() && !g_centerOpen) {
        ShowWindow(g_window, SW_HIDE);
        g_hover = {};
        return false;
    }

    static ULONGLONG lastFrame = 0;
    float dt = lastFrame ? (float)std::min<ULONGLONG>(now - lastFrame, 100) : 16.0f;
    lastFrame = now;
    float follow = 1 - std::exp(-dt / 70.0f);

    // Newest card next to the stack's edge, older ones further away; positions glide to their places.
    float distance = kPad + (g_centerOpen ? kHeaderH : 0), total = kPad;
    bool animating = false;
    for (Card& c : g_cards) {  // the reply row grows and shrinks
        float target = c.replyOpen && !c.goneAt ? kReplyExtra : 0;
        c.extra += (target - c.extra) * follow;
        if (std::fabs(target - c.extra) < 0.3f) c.extra = target;
        else animating = true;
        c.height = c.baseHeight + c.extra;
    }
    // Time Sensitive cards are pinned next to the edge (newest first), the others follow (newest first).
    std::vector<size_t> order;
    for (int pinned = 1; pinned >= 0; pinned--) {
        for (size_t n = g_cards.size(); n-- > 0;) {
            // In the center every card is just newest first.
            if (!g_centerOpen && g_cards[n].info.persistent == (pinned == 1)) order.push_back(n);
        }
    }
    if (g_centerOpen) LayoutCenter(follow, animating, distance);  // (the center groups its cards into stacks)
    for (size_t n : order) {
        Card& card = g_cards[n];
        if (card.edge < 0) {
            card.edge = distance;
        } else {
            card.edge += (distance - card.edge) * follow;
            if (std::fabs(distance - card.edge) < 0.3f) card.edge = distance;
            else animating = true;
        }
        total = std::max(total, card.edge + card.height + kPad);
        if (card.menuOpen && !card.goneAt) {  // the snooze list hangs out of the card and needs room in the window
            total = std::max(total, (g_settings.top ? 0.0f : kPad) + card.edge + card.height - 4 + MenuHeight() + kPad);
        }
        distance += card.height + kGap;
    }
    float scale = Scale();
    RECT work = WorkArea();
    float px = scale / g_settings.zoom;  // margins are in screen pixels, not zoomed
    LONG padPx = (LONG)(kPad * scale + 0.5f);
    LONG mx = (LONG)(g_settings.marginX * px + 0.5f), my = (LONG)(g_settings.marginY * px + 0.5f);
    SIZE size{(LONG)((g_settings.width + 2 * kPad) * scale + 0.5f), (LONG)(total * scale + 0.5f)};
    if (g_centerOpen) {  // the whole height of the work area, scrolled
        size.cy = std::max<LONG>(1, work.bottom - work.top - 2 * my + 2 * padPx);
        g_viewH = size.cy / scale;
        float contentEnd = distance - kGap + kPad;
        g_maxScroll = std::max(0.0f, contentEnd - g_viewH);
        g_scrollTarget = std::clamp(g_scrollTarget, 0.0f, g_maxScroll);
        g_scroll = std::clamp(g_scroll, 0.0f, g_maxScroll);
        g_scroll += (g_scrollTarget - g_scroll) * follow;
        if (std::fabs(g_scrollTarget - g_scroll) < 0.3f) g_scroll = g_scrollTarget;
        else animating = true;
        for (Pill& pill : g_pills) {  // the pills scroll with the cards
            pill.r.top -= g_scroll;
            pill.r.bottom -= g_scroll;
        }
    }
    if (size.cx != g_bitmapSize.cx || size.cy != g_bitmapSize.cy) {
        if (g_bitmap) DeleteObject(g_bitmap);
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), size.cx, -size.cy, 1, 32, BI_RGB};
        void* bits = nullptr;
        g_bitmap = CreateDIBSection(g_memDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        SelectObject(g_memDC, g_bitmap);
        g_bitmapSize = size;
    }
    // Where the window will be, and where each card is in it, before drawing: the backdrop is captured from there.
    g_drawScale = scale;
    bool atLeft = g_centerOpen ? g_settings.centerLeft : g_settings.left;
    POINT dst{atLeft ? work.left + mx - padPx : work.right - size.cx - mx + padPx,
              g_centerOpen || g_settings.top ? work.top + my - padPx : work.bottom - size.cy - my + padPx};
    g_winX = (float)dst.x;
    g_winY = (float)dst.y;
    auto topOf = [&](const Card& c) {
        return g_centerOpen ? c.edge - g_scroll : g_settings.top ? c.edge : total - c.edge - c.height;
    };
    for (Card& c : g_cards) c.top = topOf(c);
    UpdateBackdrops(now, scale);
    RECT bindRect{0, 0, size.cx, size.cy};
    g_target->BindDC(g_memDC, &bindRect);
    g_target->SetDpi(96 * scale, 96 * scale);
    g_target->BeginDraw();
    D2D1_COLOR_F transparent{0, 0, 0, 0};
    g_target->Clear(&transparent);

    for (size_t i = 0; i < g_cards.size(); i++) {
        Card& card = g_cards[i];
        card.top = topOf(card);
        float in = EaseOut(Progress(now - card.shownAt, kInMs));
        // Like macOS: cards slide in from the screen's edge and slide back out to it (no fading). The window ends
        // at the card's edge, so a card pushed this far is out of sight.
        float off = g_settings.width + kPad + 12;
        float out = Progress(now - card.goneAt, kOutMs);
        float alpha = 1;
        float slide = card.goneAt ? out * out * off : (1 - in) * off;
        if (g_centerOpen) alpha *= card.vis;  // folding into / out of a stack still fades
        animating |= in < 1 || card.goneAt;
        if (g_centerOpen && (card.vis < 0.02f || card.top + card.height < 0 || card.top > g_viewH)) continue;  // not shown
        if (g_centerOpen && card.stackN >= 2 && !card.goneAt) DrawStackLayers(card, atLeft ? -slide : slide, alpha);
        DrawCard(card, (int)i, atLeft ? -slide : slide, alpha);
    }
    if (g_centerOpen) {
        for (const Pill& pill : g_pills) {
            if (pill.r.bottom > 0 && pill.r.top < g_viewH) {
                DrawCenterPill(pill.r, pill.label.c_str(), g_hover.kind == pill.kind && g_hover.item == pill.group);
            }
        }
        DrawCenterHeader();  // "No Notifications" when empty
    }
    if (g_centerOpen && g_maxScroll > 0) {  // scroll indicator
        float trackTop = kPad + kHeaderH, trackH = g_viewH - trackTop - kPad;
        float barH = std::max(24.0f, trackH * g_viewH / (g_maxScroll + g_viewH));
        float barY = trackTop + (trackH - barH) * (g_scroll / g_maxScroll);
        float barX = kPad + g_settings.width + 9;
        FillRounded({barX, barY, barX + 3, barY + barH}, 1.5f, g_theme.ink, 0.35f);
    }
    for (size_t i = 0; i < g_cards.size(); i++) {  // snooze lists above all cards
        if (g_cards[i].menuOpen && !g_cards[i].goneAt) DrawMenu(g_cards[i], (int)i, 0, 1.0f);
    }
    g_target->EndDraw();

    POINT src{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_window, nullptr, &dst, &size, g_memDC, &src, 0, &blend, ULW_ALPHA);
    if (!IsWindowVisible(g_window)) ShowWindow(g_window, SW_SHOWNOACTIVATE);
    SetWindowPos(g_window, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    return animating;
}

void Redraw() {
    g_animating = Render();
}

Hit HitTest(POINT pt) {
    float scale = Scale();
    float x = pt.x / scale, y = pt.y / scale;
    auto inside = [&](const D2D1_RECT_F& r) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; };
    for (size_t i = 0; i < g_cards.size(); i++) {  // an open snooze list lies over everything
        const Card& card = g_cards[i];
        if (!card.menuOpen || card.goneAt) continue;
        D2D1_RECT_F m = RectMenu({kPad, card.top, kPad + g_settings.width, card.top + card.height});
        if (!inside(m)) continue;
        for (size_t k = 0; k < g_menuItems.size(); k++) {
            if (inside(RectItem(m, (int)k))) return {(int)i, HitKind::Item, (int)k};
        }
        return {(int)i, HitKind::Card, -1};
    }
    if (g_centerOpen) {
        for (const Pill& pill : g_pills) {
            if (inside(pill.r) && y >= kHeaderH) return {-1, pill.kind, pill.group};
        }
    }
    for (size_t i = 0; i < g_cards.size(); i++) {
        const Card& card = g_cards[i];
        if (card.goneAt) continue;
        if (g_centerOpen && card.vis < 0.5f) continue;  // folded away or hidden behind "more"
        D2D1_RECT_F rect{kPad, card.top, kPad + g_settings.width, card.top + card.height};
        if (!inside(rect) && !(g_hover.card == (int)i && g_hover.kind == HitKind::Close)) {
            D2D1_POINT_2F c = CloseCenter(rect);  // the close button sticks out of the card's corner
            if ((x - c.x) * (x - c.x) + (y - c.y) * (y - c.y) > 12 * 12 || g_hover.card != (int)i) continue;
        }
        D2D1_POINT_2F c = CloseCenter(rect);
        bool onClose = (x - c.x) * (x - c.x) + (y - c.y) * (y - c.y) <= 12 * 12;
        if (onClose && g_hover.card == (int)i) return {(int)i, HitKind::Close, -1};  // shown only while hovered
        if (!inside(rect)) continue;
        if (card.replyOpen) {
            D2D1_RECT_F f = RectField(rect);
            if (inside(RectSend(f))) return {(int)i, HitKind::Send, -1};
            if (inside(f)) return {(int)i, HitKind::Field, -1};
        } else if (g_hover.card == (int)i) {  // the buttons show only while hovered
            if (HasMenu(card) && inside(RectOptions(rect))) return {(int)i, HitKind::Options, -1};
        }
        return {(int)i, HitKind::Card, -1};
    }
    return {};
}

// Fallback when the real toast can't be clicked (not in the center): protocol launches go to the shell; otherwise the
// app's own window is brought forward (found by its AppUserModelID); otherwise the app is started, which for a classic
// app that is already running (Telegram in the tray) hands over to the running copy.
struct FindWindowData {
    std::wstring aumid;
    HWND found = nullptr;
};

BOOL CALLBACK FindAppWindow(HWND hwnd, LPARAM lParam) {
    auto* data = (FindWindowData*)lParam;
    if (!IsWindowVisible(hwnd) || GetWindow(hwnd, GW_OWNER)) return TRUE;
    IPropertyStore* store = nullptr;
    if (SUCCEEDED(SHGetPropertyStoreForWindow(hwnd, IID_PPV_ARGS(&store))) && store) {
        const PROPERTYKEY key{{0x9F4C2855, 0x9F79, 0x4B39, {0xA8, 0xD0, 0xE1, 0xD4, 0x2D, 0xE1, 0xD5, 0xF3}}, 5};
        PROPVARIANT value;
        PropVariantInit(&value);
        if (SUCCEEDED(store->GetValue(key, &value)) && value.vt == VT_LPWSTR && value.pwszVal &&
            _wcsicmp(value.pwszVal, data->aumid.c_str()) == 0) {
            data->found = hwnd;
        }
        PropVariantClear(&value);
        store->Release();
    }
    return data->found == nullptr;
}

void ActivateToast(const ToastInfo& info) {
    if (_wcsicmp(info.activationType.c_str(), L"protocol") == 0 && !info.launch.empty()) {
        ShellExecuteW(nullptr, L"open", info.launch.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        return;
    }
    if (info.aumid.empty()) return;
    FindWindowData data{info.aumid};
    EnumWindows(FindAppWindow, (LPARAM)&data);
    if (data.found) {
        if (IsIconic(data.found)) ShowWindow(data.found, SW_RESTORE);
        SetForegroundWindow(data.found);
        return;
    }
    IApplicationActivationManager* manager = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(ApplicationActivationManager), nullptr, CLSCTX_INPROC_SERVER,
                                   IID_PPV_ARGS(&manager)))) {
        DWORD pid = 0;
        HRESULT hr = manager->ActivateApplication(info.aumid.c_str(), nullptr, AO_NONE, &pid);
        manager->Release();
        if (SUCCEEDED(hr)) return;
    }
    ShellExecuteW(nullptr, L"open", (L"shell:AppsFolder\\" + info.aumid).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

void PlayCardSound(const ToastInfo& info) {
    if (g_settings.soundMode != 0 || info.silent || info.appSound || info.sound.find(L"Looping") != std::wstring::npos) {
        return;
    }
    const std::wstring settings = L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";
    if (!UserDword(settings, L"NOC_GLOBAL_SETTING_ALLOW_NOTIFICATION_SOUND", 1) ||
        !UserDword(settings + L"\\" + info.aumid, L"SoundFile", 1)) {
        return;
    }
    constexpr DWORD kFlags = SND_ASYNC | SND_NODEFAULT | SND_SYSTEM | SND_ALIAS;
    std::wstring alias = info.sound.empty() ? L"Notification.Default" : info.sound;
    if (!PlaySoundW(alias.c_str(), nullptr, kFlags) && alias != L"Notification.Default") {
        PlaySoundW(L"Notification.Default", nullptr, kFlags);
    }
}

struct Snoozed {
    ToastInfo info;
    ULONGLONG due;
};
std::vector<Snoozed> g_snoozed;  // snoozed cards (lost if Explorer restarts)
HWND g_prevForeground = nullptr;

void AddCard(const ToastInfo& info, ULONGLONG now) {
    if (std::all_of(g_cards.begin(), g_cards.end(), [](const Card& c) { return c.goneAt; })) {
        POINT cursor{};
        GetCursorPos(&cursor);
        g_monitor = g_settings.cursorMonitor ? MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY) : nullptr;
        g_theme = CurrentTheme();
    }
    Card card;
    card.info = info;
    card.shownAt = now;
    card.expireAt = card.info.persistent ? 0 : now + g_settings.durationMs;
    LayoutCard(card);
    g_cards.push_back(card);
}

Card* ReplyingCard() {
    for (auto& c : g_cards) {
        if (c.replyOpen && !c.goneAt) return &c;
    }
    return nullptr;
}

// Typing needs the keyboard focus, which the card window normally never takes (it must not steal focus from the app).
void BeginReply(HWND hwnd, Card& card) {
    for (auto& c : g_cards) {
        if (&c != &card && c.replyOpen && !c.sending) c.replyOpen = false;
    }
    card.replyOpen = true;
    card.replyError = false;
    card.menuOpen = false;
    g_prevForeground = GetForegroundWindow();
    SetWindowLongPtr(hwnd, GWL_EXSTYLE, GetWindowLongPtr(hwnd, GWL_EXSTYLE) & ~(LONG_PTR)WS_EX_NOACTIVATE);
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
}

void EndReply(HWND hwnd, Card& card, bool giveBackFocus) {
    card.replyOpen = false;
    if (ReplyingCard() || g_centerOpen) return;
    SetWindowLongPtr(hwnd, GWL_EXSTYLE, GetWindowLongPtr(hwnd, GWL_EXSTYLE) | WS_EX_NOACTIVATE);
    if (giveBackFocus && g_prevForeground && g_prevForeground != hwnd && IsWindow(g_prevForeground)) {
        SetForegroundWindow(g_prevForeground);
    }
    g_prevForeground = nullptr;
}

void SendDraft(Card& card) {
    if (card.draft.empty() || card.sending) return;
    card.sending = true;
    card.replyError = false;
    if (card.info.arrival < 0) {  // the test card: nothing to send to
        PostMessage(g_window, WM_APP_REPLYRESULT, (WPARAM)card.info.arrival, 1);
        return;
    }
    Command command;
    command.info = card.info;
    command.action = Action::Reply;
    command.reply = card.draft;
    QueueCommand(std::move(command));
}

void PasteInto(HWND hwnd, std::wstring& draft) {
    if (!OpenClipboard(hwnd)) return;
    if (HANDLE data = GetClipboardData(CF_UNICODETEXT)) {
        if (auto text = (const wchar_t*)GlobalLock(data)) {
            for (size_t i = 0; text[i] && draft.size() < 2000; i++) {
                draft += text[i] == L'\r' || text[i] == L'\n' || text[i] == L'\t' ? L' ' : text[i];
            }
            GlobalUnlock(data);
        }
    }
    CloseClipboard();
}

// Scrolling arrives in different ways: the mouse wheel, precision touchpads (pointer wheel), older touchpad drivers
// (WM_VSCROLL), keys, and dragging with the mouse or a finger.
void ScrollCenter(float dip, int source, const wchar_t* name) {
    if (!g_scrollLogged[source]) {
        g_scrollLogged[source] = true;
        Log(L"Scrolling the center with: %s", name);
    }
    g_scrollTarget += dip;
    Redraw();
}

void StoreAdd(ToastInfo& info) {
    for (const ToastInfo& t : g_stored) {
        if (t.arrival == info.arrival) return;
    }
    if (!info.when) {
        FILETIME ft;
        GetSystemTimeAsFileTime(&ft);
        info.when = ((unsigned long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
    }
    g_stored.push_back(info);
}

// Out of the Notification Center (dismissed by hand, opened, answered, or taken back by its app).
void StoreRemove(long long arrival, ULONGLONG now) {
    std::erase_if(g_stored, [&](const ToastInfo& t) { return t.arrival == arrival; });
    if (g_centerOpen) {
        for (auto& c : g_cards) {
            if (c.info.arrival == arrival && !c.goneAt) c.goneAt = now;
        }
    }
}

void AddCenterCard(const ToastInfo& info, ULONGLONG now) {
    Card card;
    card.info = info;
    card.shownAt = now;
    card.expireAt = 0;
    LayoutCard(card);
    g_cards.push_back(card);
}

void ReleaseBackdrop(Backdrop& bd) {
    if (bd.bitmap) bd.bitmap->Release();
    bd = {};
}

void OpenCenterView(HWND hwnd) {
    if (g_centerOpen) return;
    ULONGLONG now = NowMs();
    for (auto& c : g_cards) ReleaseCard(c);  // the cards on the screen are all in the center anyway
    g_cards.clear();
    g_hover = {};
    POINT cursor{};
    GetCursorPos(&cursor);
    g_monitor = g_settings.cursorMonitor ? MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY) : nullptr;
    g_theme = CurrentTheme();
    g_centerOpen = true;
    g_scroll = g_scrollTarget = 0;
    g_expandedKeys.clear();
    g_showAll = false;
    ReleaseBackdrop(g_centerBd);
    for (const ToastInfo& info : g_stored) AddCenterCard(info, now);
    g_prevForeground = GetForegroundWindow();
    GESTURECONFIG pan{GID_PAN, GC_PAN, 0};
    SetGestureConfig(hwnd, 0, 1, &pan, sizeof(GESTURECONFIG));
    SetWindowLongPtr(hwnd, GWL_EXSTYLE, GetWindowLongPtr(hwnd, GWL_EXSTYLE) & ~(LONG_PTR)WS_EX_NOACTIVATE);
    Redraw();  // shows the window; only a visible window can take the focus
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
}

void CloseCenterView(HWND hwnd, bool giveBackFocus) {
    if (!g_centerOpen) return;
    g_centerOpen = false;
    for (auto& c : g_cards) ReleaseCard(c);
    g_cards.clear();
    g_hover = {};
    ReleaseBackdrop(g_centerBd);
    SetWindowLongPtr(hwnd, GWL_EXSTYLE, GetWindowLongPtr(hwnd, GWL_EXSTYLE) | WS_EX_NOACTIVATE);
    if (giveBackFocus && g_prevForeground && g_prevForeground != hwnd && IsWindow(g_prevForeground)) {
        SetForegroundWindow(g_prevForeground);
    }
    g_prevForeground = nullptr;
}

// "Win+Shift+N": modifiers (Ctrl, Alt, Shift, Win) and one key (a letter, a digit or F1-F24).
constexpr int kHotkeyId = 0x4D4E;

bool ParseHotkey(const std::wstring& text, UINT& mods, UINT& vk) {
    mods = MOD_NOREPEAT;
    vk = 0;
    size_t at = 0;
    while (at <= text.size()) {
        size_t end = text.find(L'+', at);
        if (end == std::wstring::npos) end = text.size();
        std::wstring token;
        for (size_t i = at; i < end; i++) {
            if (!iswspace(text[i])) token += (wchar_t)towlower(text[i]);
        }
        at = end + 1;
        if (token.empty()) continue;
        if (token == L"ctrl" || token == L"control") mods |= MOD_CONTROL;
        else if (token == L"alt") mods |= MOD_ALT;
        else if (token == L"shift") mods |= MOD_SHIFT;
        else if (token == L"win" || token == L"windows") mods |= MOD_WIN;
        else if (token.size() >= 2 && token[0] == L'f' && iswdigit(token[1])) {
            int n = _wtoi(token.c_str() + 1);
            if (n >= 1 && n <= 24) vk = VK_F1 + n - 1;
        } else if (token.size() == 1 && (iswalpha(token[0]) || iswdigit(token[0]))) {
            vk = (UINT)towupper(token[0]);
        } else {
            return false;
        }
    }
    return vk != 0 && (mods & ~(UINT)MOD_NOREPEAT) != 0;
}

void RegisterCenterHotkey(HWND hwnd) {
    UnregisterHotKey(hwnd, kHotkeyId);
    if (g_settings.centerHotkey.empty()) return;
    UINT mods = 0, vk = 0;
    if (!ParseHotkey(g_settings.centerHotkey, mods, vk)) {
        Log(L"The Notification Center shortcut isn't understood");
    } else if (!RegisterHotKey(hwnd, kHotkeyId, mods, vk)) {
        Log(L"The Notification Center shortcut is used by another program (%lu)", GetLastError());
    }
}

void ApplyEvents() {
    std::vector<Event> events;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        events.swap(g_events);
    }
    ULONGLONG now = NowMs();
    bool played = false;
    for (Event& e : events) {
        if (e.remove) {
            for (auto& card : g_cards) {
                if (card.info.arrival == e.info.arrival && !card.goneAt) card.goneAt = now;
            }
            StoreRemove(e.info.arrival, now);
            std::erase_if(g_snoozed, [&](const Snoozed& z) { return z.info.arrival == e.info.arrival; });
            continue;
        }
        StoreAdd(e.info);
        if (g_centerOpen) {
            AddCenterCard(e.info, now);
        } else if (e.storeOnly) {
            continue;  // Do not disturb: no card and no sound, it waits in the center
        } else {
            AddCard(e.info, now);
        }
        if (e.storeOnly) continue;
        if (!played) {
            PlayCardSound(e.info);  // one sound for cards that come together
            played = true;
        }
    }
    // Over the limit the oldest cards that aren't waiting to be dismissed fade out.
    int showing = (int)std::count_if(g_cards.begin(), g_cards.end(), [](const Card& c) { return !c.goneAt; });
    for (auto& card : g_cards) {
        if (showing <= g_settings.maxCards) break;
        if (!card.goneAt && card.expireAt) {
            card.goneAt = now;
            showing--;
        }
    }
}

void Tick() {
    ULONGLONG now = NowMs();
    for (size_t i = 0; i < g_cards.size(); i++) {
        Card& card = g_cards[i];
        if (card.goneAt && card.replyOpen) {
            card.menuOpen = false;
            EndReply(g_window, card, false);
        }
        if (card.goneAt || !card.expireAt) continue;
        if (g_hover.card == (int)i || card.menuOpen || card.replyOpen || card.sending) {
            card.expireAt = std::max<ULONGLONG>(card.expireAt, now + 2000);  // not under the mouse
        } else if (now >= card.expireAt) {
            card.goneAt = now;
        }
    }
    for (size_t k = 0; k < g_snoozed.size();) {  // snoozed cards that are due come back as new cards
        if (now >= g_snoozed[k].due) {
            ToastInfo info = g_snoozed[k].info;
            g_snoozed.erase(g_snoozed.begin() + k);
            if (!g_centerOpen) AddCard(info, now);  // (in the center it is already listed)
            PlayCardSound(info);
        } else {
            k++;
        }
    }
    Redraw();
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_centerOpen && msg >= 0x0200 && msg != WM_MOUSEMOVE && msg != WM_TIMER) {  // learn what a touchpad sends
        static std::vector<UINT> seen;
        if (std::find(seen.begin(), seen.end(), msg) == seen.end() && seen.size() < 24) {
            seen.push_back(msg);
            Log(L"Message while the center is open: 0x%04X", msg);
        }
    }
    switch (msg) {
        case WM_APP_EVENTS:
            ApplyEvents();
            Redraw();
            return 0;
        case WM_APP_SETTINGS:
            LoadSettings();
            g_theme = CurrentTheme();
            CreateFormats();
            ApplyCaptureAffinity();
            RegisterCenterHotkey(hwnd);
            ClearIconCache();
            for (auto& card : g_cards) {
                ReleaseCard(card);
                LayoutCard(card);
            }
            Redraw();
            return 0;
        case WM_TIMER:
            Tick();
            return 0;
        case WM_MOUSEACTIVATE:
            return ReplyingCard() || g_centerOpen ? MA_ACTIVATE : MA_NOACTIVATE;
        case WM_APP_CENTER:
            SetWindowTextW(hwnd, wParam ? kCenterTitle : kCardTitle);
            return 0;
        case WM_APP_REPLYRESULT: {
            for (auto& card : g_cards) {
                if (card.info.arrival != (long long)wParam || !card.sending) continue;
                card.sending = false;
                if (lParam == 1) {  // sent (any other value is the reason it failed)
                    StoreRemove(card.info.arrival, NowMs());
                    card.draft.clear();
                    card.menuOpen = false;
                    card.goneAt = NowMs();
                    EndReply(hwnd, card, false);
                } else {
                    card.replyError = true;  // the draft stays: Return tries again
                    card.errorReason = (int)lParam;
                }
            }
            Redraw();
            return 0;
        }
        case WM_HOTKEY:
            if (wParam == kHotkeyId) {
                if (g_centerOpen) CloseCenterView(hwnd, true);
                else OpenCenterView(hwnd);
                Redraw();
            }
            return 0;
        case WM_MOUSEWHEEL:  // small steps (a touchpad) add up smoothly
        case 0x024E:         // WM_POINTERWHEEL: precision touchpads and pointer-based wheels
            if (g_centerOpen) {
                ScrollCenter(-(short)HIWORD(wParam) / 120.0f * 56, msg == WM_MOUSEWHEEL ? 0 : 1,
                             msg == WM_MOUSEWHEEL ? L"mouse wheel / touchpad" : L"pointer wheel");
            }
            return 0;
        case 0x0119: {  // WM_GESTURE: some touchpads pan with gestures instead of wheel messages
            GESTUREINFO gi{};
            gi.cbSize = sizeof(gi);
            static LONG lastY = 0;
            if (GetGestureInfo((HGESTUREINFO)lParam, &gi)) {
                if (g_centerOpen && gi.dwID == GID_PAN) {
                    if (!(gi.dwFlags & GF_BEGIN)) {
                        ScrollCenter((float)(lastY - gi.ptsLocation.y) / Scale(), 4, L"pan gesture");
                    }
                    lastY = gi.ptsLocation.y;
                }
                CloseGestureInfoHandle((HGESTUREINFO)lParam);
                return 0;
            }
            break;
        }
        case WM_VSCROLL:  // some touchpad drivers send scroll bar messages
            if (g_centerOpen) {
                switch (LOWORD(wParam)) {
                    case SB_LINEUP: ScrollCenter(-40, 2, L"scroll bar messages"); break;
                    case SB_LINEDOWN: ScrollCenter(40, 2, L"scroll bar messages"); break;
                    case SB_PAGEUP: ScrollCenter(-g_viewH * 0.8f, 2, L"scroll bar messages"); break;
                    case SB_PAGEDOWN: ScrollCenter(g_viewH * 0.8f, 2, L"scroll bar messages"); break;
                    case SB_TOP: ScrollCenter(-1e6f, 2, L"scroll bar messages"); break;
                    case SB_BOTTOM: ScrollCenter(1e6f, 2, L"scroll bar messages"); break;
                }
            }
            return 0;
        case WM_KEYDOWN:
            if (g_centerOpen && !ReplyingCard()) {
                switch (wParam) {
                    case VK_UP: ScrollCenter(-56, 3, L"keys"); return 0;
                    case VK_DOWN: ScrollCenter(56, 3, L"keys"); return 0;
                    case VK_PRIOR: ScrollCenter(-g_viewH * 0.8f, 3, L"keys"); return 0;
                    case VK_NEXT: ScrollCenter(g_viewH * 0.8f, 3, L"keys"); return 0;
                    case VK_HOME: ScrollCenter(-1e6f, 3, L"keys"); return 0;
                    case VK_END: ScrollCenter(1e6f, 3, L"keys"); return 0;
                }
            }
            break;
        case WM_LBUTTONDOWN:  // dragging the list scrolls it (touch screens, or no scroll gesture at all)
            if (g_centerOpen) {
                g_dragDown = true;
                g_dragged = false;
                g_dragStart = POINT{(short)LOWORD(lParam), (short)HIWORD(lParam)};
                g_dragScroll = g_scrollTarget;
                SetCapture(hwnd);
            }
            return 0;
        case WM_KILLFOCUS: {  // clicking elsewhere closes the center, or the reply row (the draft is kept)
            bool sending = std::any_of(g_cards.begin(), g_cards.end(), [](const Card& c) { return c.sending; });
            if (g_centerOpen && !sending) {
                CloseCenterView(hwnd, false);
                Redraw();
                return 0;
            }
            for (auto& card : g_cards) {
                if (card.replyOpen && !card.sending) EndReply(hwnd, card, false);
            }
            Redraw();
            return 0;
        }
        case WM_CHAR: {
            Card* card = ReplyingCard();
            if (!card && wParam == 27 && g_centerOpen) {
                CloseCenterView(hwnd, true);
                Redraw();
            }
            if (!card || card->sending) return 0;
            wchar_t c = (wchar_t)wParam;
            if (c == 13) {
                SendDraft(*card);
            } else if (c == 27) {
                EndReply(hwnd, *card, true);
            } else if (c == 8) {
                if (!card->draft.empty()) {
                    wchar_t last = card->draft.back();
                    card->draft.pop_back();
                    if ((last & 0xFC00) == 0xDC00 && !card->draft.empty() && (card->draft.back() & 0xFC00) == 0xD800) {
                        card->draft.pop_back();  // both halves of a surrogate pair
                    }
                }
            } else if (c == 127) {  // Ctrl+Backspace: the last word
                while (!card->draft.empty() && card->draft.back() == L' ') card->draft.pop_back();
                while (!card->draft.empty() && card->draft.back() != L' ') card->draft.pop_back();
            } else if (c == 22) {
                PasteInto(hwnd, card->draft);
            } else if (c >= 32 && card->draft.size() < 2000) {
                card->draft += c;
            }
            card->replyError = false;
            Redraw();
            return 0;
        }
        case WM_MOUSEMOVE: {
            if (g_dragDown && g_centerOpen) {
                float dy = ((short)HIWORD(lParam) - g_dragStart.y) / Scale();
                if (g_dragged || std::fabs(dy) > 6) {
                    g_dragged = true;
                    g_scrollTarget = g_dragScroll - dy;
                    Redraw();
                    return 0;
                }
            }
            Hit hit = HitTest(POINT{(short)LOWORD(lParam), (short)HIWORD(lParam)});
            if (!(hit == g_hover)) {
                g_hover = hit;
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                Redraw();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_hover = {};
            for (auto& card : g_cards) card.menuOpen = false;
            Redraw();
            return 0;
        case WM_LBUTTONUP: {
            if (g_dragDown) {
                g_dragDown = false;
                ReleaseCapture();
                if (g_dragged) {  // it was a drag, not a click
                    g_dragged = false;
                    return 0;
                }
            }
            Hit hit = HitTest(POINT{(short)LOWORD(lParam), (short)HIWORD(lParam)});
            ULONGLONG now = NowMs();
            bool menuWasOpen = false;
            if (hit.kind != HitKind::Item && hit.kind != HitKind::Options) {  // a click elsewhere closes the list
                for (auto& card : g_cards) {
                    menuWasOpen |= card.menuOpen;
                    card.menuOpen = false;
                }
                if (menuWasOpen && hit.kind != HitKind::Close && hit.kind != HitKind::Reply) {
                    Redraw();
                    return 0;
                }
            }
            if (hit.kind == HitKind::ClearAll) {
                for (auto& c : g_cards) {
                    c.menuOpen = false;
                    if (!c.goneAt) c.goneAt = now;
                }
                g_stored.clear();
                g_expandedKeys.clear();
                g_showAll = false;
                Redraw();
                return 0;
            }
            if (hit.kind == HitKind::MorePill) {
                g_showAll = !g_showAll;
                Redraw();
                return 0;
            }
            if ((hit.kind == HitKind::GroupLess || hit.kind == HitKind::GroupClear) && hit.item >= 0 &&
                hit.item < (int)g_groups.size()) {
                std::wstring key = g_groups[hit.item].key;
                if (hit.kind == HitKind::GroupLess) SetExpanded(key, false);
                else ClearGroup(key, now);
                g_hover = {};
                Redraw();
                return 0;
            }
            if (hit.card < 0 || hit.card >= (int)g_cards.size()) return 0;
            Card& card = g_cards[hit.card];
            switch (hit.kind) {
                case HitKind::Close:
                    if (g_centerOpen && card.stackN >= 2) {  // the X on a collapsed stack clears the whole stack
                        ClearGroup(GroupKey(card.info), now);
                        g_hover = {};
                        break;
                    }
                    StoreRemove(card.info.arrival, now);
                    card.goneAt = now;
                    if (card.replyOpen) EndReply(hwnd, card, true);
                    g_hover = {};
                    break;
                case HitKind::Options: {
                    bool open = !card.menuOpen;
                    for (auto& c : g_cards) c.menuOpen = false;
                    if (open) {
                        BuildMenuItems(card);
                        card.menuOpen = true;
                    }
                    break;
                }
                case HitKind::Item:
                    if (hit.item >= 0 && hit.item < (int)g_menuItems.size()) {
                        MenuItem item = g_menuItems[hit.item];
                        card.menuOpen = false;
                        if (item.kind == MenuKind::Reply) {
                            BeginReply(hwnd, card);
                        } else if (item.kind == MenuKind::Action) {
                            StoreRemove(card.info.arrival, now);
                            if (card.info.arrival >= 0 && item.value < (int)card.info.actionLabels.size()) {
                                Command command;
                                command.info = card.info;
                                command.action = Action::Button;
                                command.button = card.info.actionLabels[item.value];
                                QueueCommand(std::move(command));
                            }
                            card.goneAt = now;
                            g_hover = {};
                        } else {
                            g_snoozed.push_back({card.info, now + (ULONGLONG)item.value * 60000ULL});
                            card.goneAt = now;
                            g_hover = {};
                        }
                    }
                    break;
                case HitKind::Reply:
                    BeginReply(hwnd, card);
                    break;
                case HitKind::Send:
                    SendDraft(card);
                    break;
                case HitKind::Field:
                    break;
                default:  // the card itself: open the toast (a click during a reply does nothing)
                    if (card.replyOpen) break;
                    if (g_centerOpen && card.stackN >= 2) {  // a collapsed stack opens up into its cards
                        SetExpanded(GroupKey(card.info), true);
                        break;
                    }
                    StoreRemove(card.info.arrival, now);
                    if (_wcsicmp(card.info.activationType.c_str(), L"protocol") == 0 && !card.info.launch.empty()) {
                        ActivateToast(card.info);
                    } else if (card.info.arrival >= 0) {
                        Command command;
                        command.info = card.info;
                        QueueCommand(std::move(command));
                    }
                    card.goneAt = now;
                    g_hover = {};
                    break;
            }
            Redraw();
            return 0;
        }
        case WM_SETCURSOR:
            SetCursor(LoadCursor(nullptr, g_hover.kind == HitKind::Field ? IDC_IBEAM : IDC_HAND));
            return TRUE;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

bool CreateResources() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), nullptr,
                                 reinterpret_cast<void**>(&g_d2d))) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(&g_dwrite)))) {
        return false;
    }
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_wic));
    if (!CreateFormats()) return false;
    D2D1_RENDER_TARGET_PROPERTIES props{D2D1_RENDER_TARGET_TYPE_DEFAULT,
                                        {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED},
                                        0,
                                        0,
                                        D2D1_RENDER_TARGET_USAGE_NONE,
                                        D2D1_FEATURE_LEVEL_DEFAULT};
    if (FAILED(g_d2d->CreateDCRenderTarget(&props, &g_target))) return false;
    g_target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    g_memDC = CreateCompatibleDC(nullptr);
    g_theme = CurrentTheme();
    return true;
}

void ReleaseResources() {
    ClearIconCache();
    for (auto& card : g_cards) ReleaseCard(card);
    g_cards.clear();
    if (g_bitmap) DeleteObject(g_bitmap);
    if (g_memDC) DeleteDC(g_memDC);
    if (g_capDC) DeleteDC(g_capDC);
    if (g_capBitmap) DeleteObject(g_capBitmap);
    g_capDC = nullptr;
    g_capBitmap = nullptr;
    g_capBits = nullptr;
    g_capSize = {};
    ReleaseFormats();
    for (IUnknown* object : std::initializer_list<IUnknown*>{g_target, g_dwrite, g_wic, g_d2d}) {
        if (object) object->Release();
    }
    g_target = nullptr;
    g_dwrite = nullptr;
    g_wic = nullptr;
    g_d2d = nullptr;
    g_bitmap = nullptr;
    g_memDC = nullptr;
}

extern "C" IMAGE_DOS_HEADER __ImageBase;

DWORD WINAPI UiThread(LPVOID) {
    if (!IsShellProcess()) return 0;
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = (HINSTANCE)&__ImageBase;
    wc.lpszClassName = kWindowClass;
    // The card window triggers the fallback banner hiding, so it comes only after the worker is running.
    HANDLE waits[] = {g_stopEvent, g_workerReady, g_workerThread};
    bool workerReady = WaitForMultipleObjects(3, waits, FALSE, INFINITE) == WAIT_OBJECT_0 + 1;
    if (!workerReady) {
        Log(L"No card window: the worker didn't start");
    } else if (!CreateResources()) {
        Log(L"Direct2D/DirectWrite unavailable");
    } else if (!RegisterClassW(&wc)) {
        Log(L"Registering the window class failed (%lu)", GetLastError());
    } else {
        g_window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kWindowClass,
                                   kCardTitle, WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
        Log(L"Card window %p, font %s", g_window.load(), g_fontName.c_str());
        ApplyCaptureAffinity();
        RegisterCenterHotkey(g_window);
        SetTimer(g_window, 1, 250, nullptr);
        PostMessage(g_window, WM_APP_EVENTS, 0, 0);  // events that arrived before the window existed
        for (;;) {
            DWORD woke = MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, g_animating ? 0 : INFINITE, QS_ALLINPUT);
            if (woke == WAIT_OBJECT_0 || woke == WAIT_FAILED) break;
            MSG msg;
            while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
            if (g_animating) {
                if (FAILED(DwmFlush())) Sleep(8);
                Redraw();
            }
        }
        HWND window = g_window.exchange(nullptr);
        UnregisterHotKey(window, kHotkeyId);
        KillTimer(window, 1);
        DestroyWindow(window);
        UnregisterClassW(kWindowClass, wc.hInstance);
    }
    ReleaseResources();
    CoUninitialize();
    return 0;
}

bool StartCards() {
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_workerReady = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_cmdEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_workerReady || !g_cmdEvent) return false;
    g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (!g_workerThread) return false;
    g_cmdThread = CreateThread(nullptr, 0, ActionThread, nullptr, 0, nullptr);
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    return g_uiThread != nullptr;
}

void StopCards() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    for (HANDLE* handle : {&g_uiThread, &g_workerThread, &g_cmdThread, &g_cmdEvent, &g_workerReady, &g_stopEvent}) {
        if (*handle) {
            if (handle == &g_uiThread || handle == &g_workerThread || handle == &g_cmdThread) {
                WaitForSingleObject(*handle, INFINITE);
            }
            CloseHandle(*handle);
            *handle = nullptr;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////

BOOL Wh_ModInit() {
    WCHAR path[MAX_PATH];
    if (!GetModuleFileName(nullptr, path, ARRAYSIZE(path))) return FALSE;
    const WCHAR* base = wcsrchr(path, L'\\');
    base = base ? base + 1 : path;
    bool explorer = _wcsicmp(base, L"explorer.exe") == 0;
    if (!explorer && _wcsicmp(base, L"ShellExperienceHost.exe") != 0) return FALSE;
    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
    if (!explorer) {
        if (auto createFile = (CreateFileW_t)(void*)GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "CreateFileW")) {
            WindhawkUtils::SetFunctionHook(createFile, CreateFileW_Hook, &CreateFileW_Original);
        }
    }
    g_explorer = explorer;
    Log(L"Loaded in %s", base);
    return TRUE;
}

void Wh_ModAfterInit() {
    HideExistingBanner();
    LoadSettings();
    if (g_explorer && !StartCards()) Log(L"Starting the cards failed");
}

// Two cards straight to the card thread (not through Windows): a normal one and a Time Sensitive one. They show how the
// current settings look; they don't test the database path or Do not disturb.
void SendTestNotification() {
    static long long counter = 0;  // negative "arrival" times never match a database row
    ToastInfo normal;
    normal.arrival = --counter;
    normal.app = L"Test";
    normal.title = L"Notification test";
    normal.text = L"This is how your notifications look with the current settings.";
    normal.hasReply = true;  // shows the Reply button and field; sending is simulated on test cards
    normal.replyPlaceholder = L"Type a reply (test card)";
    normal.actionLabels = {L"Mark as read"};  // shows a toast button in the Options list; pressing it does nothing
    ToastInfo urgent = normal;
    urgent.arrival = --counter;
    urgent.title = L"Reminder";
    urgent.text = L"Time Sensitive apps get a header, and can stay until you dismiss them.";
    urgent.timeSensitive = true;
    urgent.persistent = true;
    std::vector<Event> events;
    events.push_back({false, normal});
    events.push_back({false, urgent});
    Post(std::move(events));
}

void Wh_ModSettingsChanged() {
    if (!g_explorer) {
        LoadSettings();  // ShellExperienceHost: only the sound mode matters
        return;
    }
    HWND window = g_window;  // only the shell's explorer has the card window
    if (!window) return;
    PostMessage(window, WM_APP_SETTINGS, 0, 0);  // first, so the test card already uses the new settings
    int fire = Wh_GetIntSetting(L"test.fire") != 0;
    if (Wh_GetIntValue(L"testSeen", 0) != fire) {
        Wh_SetIntValue(L"testSeen", fire);
        SendTestNotification();
    }
}

void Wh_ModBeforeUninit() {
    RestoreBanner();
}

void Wh_ModUninit() {
    if (g_explorer) {
        StopCards();
        if (g_ownsManifest) RestoreAll();  // the user's own banner settings come back
    }
}

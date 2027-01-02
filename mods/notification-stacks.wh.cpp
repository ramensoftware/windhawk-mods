// ==WindhawkMod==
// @id              notification-stacks
// @name            Notification Stacks
// @description     Phone-style notification cards that stack by app, in glass or Material style, and show together after the screen was off
// @version         1.1
// @author          gabekao
// @github          https://github.com/gabekao
// @license         GPL-3.0
// @include         ShellExperienceHost.exe
// @include         explorer.exe
// @compilerOptions -lole32 -loleaut32 -ld2d1 -ldwrite -lshcore -lgdi32 -lwindowscodecs -ladvapi32 -lshell32 -ldwmapi -lwinmm -ld3d11 -ldxgi -lruntimeobject -lwtsapi32
// ==/WindhawkMod==

// Based on "Compact Notifications" 1.2 by Wheatlay (https://github.com/Wheatlay/compact-notifications, GPL-3.0), modified
// since December 2026. Parts marked "fork" are the changes: stacks, the batch after the screen was off, notification
// cooldown, Start menu icons, top and bottom middle positions, one card for Phone Link duplicates, the notification
// history, glass cards.
// The banner detection idea comes from the "Toast auto-dismiss" mod by nikitor32 (GPL-3.0),
// the way the banner window is told apart from other shell windows from "Notifications placement" by m417z (GPL-3.0),
// so this file is GPL-3.0 as well.

// ==WindhawkModReadme==
/*
# Notification Stacks

Phone-style notifications for Windows 11.

![Notification cards stacked by app](https://raw.githubusercontent.com/gabekao/notification-stacks/main/screenshots/corner-two-apps.png)

Step away from your PC for a while and Windows plays back everything you missed, one banner at a time. This mod shows it
all at once, grouped by app.

**If you have Compact Notifications, turn it off first.** The two can't run at the same time. Compact Notifications gives
every notification its own card; this mod groups them.

## What it does

* **Stacks**: notifications from the same app fold into one card, with the newest message and a count.
* **When you're back**: everything you missed while the screen was off or the PC was locked shows up together, with one
  sound, and stays until you clear it.
* **Buttons and replies**: reply, snooze a reminder or copy a one-time code right on the card.
* **Sounds**: two chimes of its own, the Windows sound or your own file. Chatty apps get quieter, then go silent until
  they calm down. To hear a sound, pick it in the settings and save.
* **Phone Link**: skips the phone's copy of a message you already got on your PC.

![Cards with a reply box, a copy code button and a reminder](https://raw.githubusercontent.com/gabekao/notification-stacks/main/screenshots/buttons-replies-codes.png)

## Using the cards

Cards show at the top middle of the screen. You can move them under *Position* in the settings.

Click a card to open the notification. Hover over it and two buttons show beside it: × (close) and a moon (mute the app
for a while, or for good).
Closed and stacked notifications stay in the notification center. The round button at the end of the stack closes all the
cards you missed.

New cards stay as long as Windows' own banners would. To change that, go to *Settings > Accessibility > Visual effects* in
Windows. Reminders, alarms and calls stay until you handle them.

## Two styles

Pick one under *Style*. Both follow Windows' dark and light mode, or stay dark or light if you prefer.

![Both styles in dark and light mode](https://raw.githubusercontent.com/gabekao/notification-stacks/main/screenshots/themes.png)

**Glass**, inspired by iOS, blurs what's behind the cards and bends it at the edges. **These cards don't show in
screenshots, recordings, screen sharing or streams.** If you need them to, set *Cards are made of* to *Windows' blur* or
*Solid*. The mod looks at the screen only while cards show, and nothing it sees is saved or sent anywhere. On Windows 10
the cards are always solid.

![Glass cards stacking up by app](https://raw.githubusercontent.com/gabekao/notification-stacks/main/screenshots/glass.gif)

**Material**, inspired by Android, has solid, very round cards with buttons in the color of the app's icon. They always
show in screenshots and streams.

![Material cards stacking up by app](https://raw.githubusercontent.com/gabekao/notification-stacks/main/screenshots/material.gif)

## Good to know

* There are no cards while a full-screen app or *Do not disturb* holds back Windows' banners.
* Progress bars and large images aren't shown.
* Pressing a button on a card can take the keyboard focus for a second or two. A full-screen game may minimize.
* The notification history is off by default. If you turn it on, the file isn't encrypted and includes one-time codes.
  Turning it off again keeps the file:
  [where to find it](https://github.com/gabekao/notification-stacks#notification-history).

More on [GitHub](https://github.com/gabekao/notification-stacks): how it works, the smaller limitations and the history
file.

## Credits

Based on [Compact Notifications](https://github.com/Wheatlay/compact-notifications) by Wheatlay, where the original cards,
replies and muting come from. GPL-3.0.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- appearance:
  - style: glass
    $name: Style
    $options:
    - glass: Glass (inspired by iOS)
    - material: Material (inspired by Android)
  - theme: auto
    $name: Theme
    $options:
    - auto: Follow Windows (black in dark mode, white in light mode)
    - dark: Always black
    - light: Always white
    $description: Material cards are near-black or light gray instead, and the main button takes the color of the app's icon.
  - size: 130
    $name: Size (%)
    $description: 100 is the base size. From 80 to 200.
  - maxLines: 4
    $name: Lines of text
    $description: Longer messages make the card taller up to this many lines; the rest is cut off with "…". From 1 to 10.
  - width: 360
    $name: Card width
    $description: In pixels at 100% size. From 280 to 600.
  - cornerRadius: 20
    $name: Corner radius
    $description: Roundness of the cards, in pixels. 0 makes square corners. From 0 to 24. Only for the Glass style. Material cards are always very round.
  - opacity: 100
    $name: Background opacity (%)
    $description: For solid cards in the Glass style. Below 100 the desktop shows through them. From 30 to 100. Material cards are never see-through.
  - accentTint: false
    $name: Tint cards with the Windows accent color
    $description: For Material cards. When off, they are near-black in dark mode and light gray in light mode. The buttons take the app's color either way.
  - cardColor: ""
    $name: Card color
    $description: Hex color like #202020. Empty uses the theme's color.
  - textColor: ""
    $name: Text color
    $description: Hex color like #FFFFFF. Empty uses the theme's color.
  - margin: 0
    $name: Distance from the screen edge
    $description: Extra space between the cards and the screen edge, in pixels. From 0 to 200.
  $name: Appearance
- glass:
  - material: lens
    $name: Cards are made of
    $options:
    - lens: Lens (blurs what is behind and bends it at the edges; not in screenshots or on a stream)
    - blur: Windows' blur (also shows in screenshots and on a stream)
    - solid: Solid (black or white)
    $description: The lens turns to Windows' blur where the screen can't be captured. Without transparency effects, with high contrast or on battery saver the cards are solid.
  - tint: 50
    $name: Tint (%)
    $description: How much of the card's color is in the glass. Windows' blur gets a heavier one, to keep the text readable. From 10 to 95.
  - blur: 14
    $name: Blur
    $description: Lens only. From 0 to 50.
  - bend: 34
    $name: Edge bend
    $description: Lens only. How far the edges bend what is behind them. From 0 to 80.
  $name: Glass
  $description: Only for the Glass style. Material cards are always solid.
- avatars:
  - show: true
    $name: Show avatars
    $description: When off, the text starts at the left edge of the card.
  - shape: circle
    $name: Shape
    $options:
    - circle: Circle
    - rounded: Rounded square
    - square: Square
  - appName: false
    $name: Show the app name
    $description: Adds the app's name before the sender, e.g. "Discord · Anna".
  $name: Avatars
- animation:
  - enabled: true
    $name: Animate cards
    $description: Slide in and fade out. When off, cards appear and disappear at once.
  - playful: true
    $name: Playful animations
    $description: Cards come and go with a motion inspired by phones (iOS in Glass, Android in Material). The other cards glide to their new place, pressed buttons bounce. When off, cards just slide in and fade out. When Windows animation effects are off, they only fade.
  - speed: 100
    $name: Animation speed (%)
    $description: 200 is twice as fast, 50 half as fast. From 25 to 400.
  - maxCards: 5
    $name: Most cards at once
    $description: When more notifications come, the oldest cards fade out (the notifications stay in the notification center). From 1 to 10.
  $name: Animation
- position:
  - monitor: cursor
    $name: Monitor
    $options:
    - cursor: The one with the mouse pointer
    - primary: The primary monitor
  - corner: topCenter
    $name: Corner
    $options:
    - topCenter: Top middle
    - bottomCenter: Bottom middle
    - bottomRight: Bottom right
    - topRight: Top right
    - bottomLeft: Bottom left
    - topLeft: Top left
  $name: Position
- stacking:
  - mode: app
    $name: Stack notifications
    $options:
    - app: From the same app
    - all: From any app
    - off: Don't stack
    $description: A notification that comes soon after another one takes that card's place, and the older card folds behind it. The card shows the newest message and how many came in a row (+3, or the total in Material); the older ones stay in the notification center. Reminders, alarms, calls and cards with a code never fold.
  - window: 10
    $name: Stack within (seconds)
    $description: Only stack a notification that comes this soon after the card on top of the stack. From 1 to 60.
  - screenOff: true
    $name: Show missed notifications together
    $description: Notifications that come while the screen is off or the PC is locked wait, and all show at once when you are back (stacked as set above, with one sound). When off, each gets its card as it comes, seen or not, and those from while the screen was off show one after another later.
  - keepMissed: true
    $name: Keep missed notifications until cleared
    $description: Those cards stay until you open or close them, and a round button at the end of the stack closes them all (they stay in the notification center). When off, they leave by themselves after a few seconds. New notifications always leave by themselves. Only with "Show missed notifications together".
  $name: Stacking
- behavior:
  - showActions: true
    $name: Show buttons and reply boxes
    $description: When off, cards only show the text; use the notification center to reply.
  - copyCodes: true
    $name: Copy button for codes
    $description: A notification with a one-time code (for example an SMS from Phone Link) gets a button that copies the code, unless the app already has its own copy button.
  - copyInSystemLanguage: true
    $name: Copy button in the Windows language
    $description: The button says "Copy" in the language of Windows (the word Windows uses in its own menus). Turn off for English.
  - markdown: true
    $name: Format chat text
    $description: Shows **bold**, *italic*, __underline__, ~~strike~~ and `code` as chat apps (Discord, Slack, Teams) mean them, instead of the raw marks. Turn off if an app's text loses characters (e.g. file names like __init__.py).
  - phoneLinkDuplicates: true
    $name: One card for Phone Link duplicates
    $description: When a message comes both from an app on this PC (Discord, Claude in the browser) and from your phone through Phone Link, only one card shows and one sound plays. If the phone's copy came first, the PC's copy takes over its card, so clicking and replying go to the app on this PC. Both stay in the notification center.
  - highlightPriority: true
    $name: Highlight priority notifications
    $description: Colored outline for reminders, alarms and incoming calls.
  - unmuteAll: false
    $name: Unmute apps muted for good
    $description: The moon button's ∞ mutes an app until you change this switch (either way) and save.
  - priorityColor: "#F0A020"
    $name: Priority color
    $description: Hex color, for example #F0A020 (orange) or #E0102F (red).
  $name: Behavior
- sound:
  - mode: card
    $name: Notification sound
    $options:
    - card: When the card shows
    - windows: As Windows plays it (when its banner would show, can come after the card is gone)
    - off: No sound
    $description: Reminders, alarms and calls keep their looping sound from Windows either way.
  - chime: windows
    $name: Sound to play
    $options:
    - windows: Windows sound
    - soft: Soft chime (kalimba)
    - bright: Bright chime (latch click)
    $description: The Windows sound is the one from the Windows sound scheme. The chimes are the mod's own. Saving plays the sound you picked. Only with "When the card shows".
  - file: ""
    $name: Sound file
    $description: Full path to a .wav file played instead of the sound above, e.g. C:\Users\Me\ding.wav. Empty uses the sound above. Saving plays the file, or the sound above if the file can't be played. Only with "When the card shows".
  - cooldown: true
    $name: Quieter repeats (notification cooldown)
    $description: Inspired by Android. The first notification from an app plays at full volume and the next one within a minute at 30%. After that, ones less than 10 seconds apart are silent. A minute of quiet brings back the full volume, and so does opening a card, pressing one of its buttons or replying. An app never sounds twice within a second. Reminders, alarms and calls are never quieted. Only with "When the card shows".
  $name: Sound
- history:
  - days: 0
    $name: Keep for (days)
    $description: 0 (the default) writes nothing. Otherwise every notification the mod sees is written to notification-history.db in the mod's storage folder, with what became of it, and removed after this many days. Only your Windows account and administrators can open the file, but it is not encrypted and holds the full text, including one-time codes. Going back to 0 stops the writing but keeps the file.
  $name: Notification history
- appRules:
  - - app: ""
      $name: App name
      $description: As shown on the notification or in the notification center, e.g. "Discord" or "Mozilla Firefox". Not case-sensitive.
    - show: card
      $name: Notifications from this app
      $options:
      - card: Show a card
      - mute: Don't show (they still go to the notification center)
    - buttons: true
      $name: Show buttons
    - replyBox: true
      $name: Show the reply box
    - avatar: true
      $name: Show the avatar
  $name: Per-app rules
  $description: Settings for single apps; they override the ones above. Add one entry per app.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <wtsapi32.h>
#include <unknwn.h>
#include <aclapi.h>
#include <d2d1_1.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dispatcherqueue.h>
#include <dwrite.h>
#include <dxgi1_3.h>
#include <sddl.h>
#include <shellscalingapi.h>
#include <uiautomation.h>
#include <wincodec.h>
#include <appmodel.h>
#include <shellapi.h>
#include <shobjidl.h>
#include <dwmapi.h>
#include <mmsystem.h>
#include <windows.ui.composition.interop.h>

#include <windhawk_utils.h>

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.Numerics.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Effects.h>
#include <winrt/Windows.Graphics.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.Desktop.h>
#include <winrt/Windows.UI.Composition.h>

#include <climits>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <wchar.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <iterator>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

// The banner window title in every Windows display language (String resource \ActionCenter\AC_ToastCenter_Title in
// Windows.UI.ShellCommon.<locale>.pri). The list comes from the "Notifications placement" mod by m417z, which collected
// it from https://github.com/m417z/windows-language-files.
// clang-format off
const wchar_t* const kBannerTitles[] = {
    L"Nuwe kennisgewing", // AF-ZA
    L"አዲስ ማሳወቂያ", // AM-ET
    L"নতুন জাননী", // AS-IN
    L"Yeni bildiriş", // AZ-LATN-AZ
    L"Новае апавяшчэнне", // BE-BY
    L"নতুন বিজ্ঞপ্তি", // BN-IN
    L"Novo obavještenje", // BS-LATN-BA
    L"Notificació nova", // CA-ES-VALENCIA
    L"ᎢᏤᎢ ᎧᏃᎮᏓ", // CHR-CHER-US
    L"Hysbysiad newydd", // CY-GB
    L"اعلان جدید", // FA-IR
    L"Bagong notification", // FIL-PH
    L"Fógra nua", // GA-IE
    L"Brath ùr", // GD-GB
    L"નવી સૂચના", // GU-IN
    L"नई अधिसूचना", // HI-IN
    L"Նոր ծանուցում", // HY-AM
    L"Ný tilkynning", // IS-IS
    L"ახალი შეტყობინება", // KA-GE
    L"Жаңа хабарландыру", // KK-KZ
    L"ការ\u200bជូន\u200bដំណឹង\u200bថ្មី", // KM-KH
    L"ಹೊಸ ಪ್ರಕಟಣೆ", // KN-IN
    L"नवी अधिसुचोवणी", // KOK-IN
    L"Nei Notifikatioun", // LB-LU
    L"ການແຈ້ງເຕືອນໃໝ່", // LO-LA
    L"Whakamōhiotanga hōu", // MI-NZ
    L"Ново известување", // MK-MK
    L"പുതിയ അറിയിപ്പ്", // ML-IN
    L"नवीन सूचना", // MR-IN
    L"Pemberitahuan baharu", // MS-MY
    L"Notifika ġdida", // MT-MT
    L"नयाँ सूचना", // NE-NP
    L"Nytt varsel", // NN-NO
    L"ନୂତନ ବିଜ୍ଞପ୍ତି", // OR-IN
    L"ਨਵੀਂ ਸੂਚਨਾ", // PA-IN
    L"Musuq willana", // QUZ-PE
    L"Njoftim i ri", // SQ-AL
    L"Ново обавјештење", // SR-CYRL-BA
    L"Ново обавештење", // SR-CYRL-RS
    L"புதிய அறிவிப்பு", // TA-IN
    L"కొత్త నోటిఫికేషన్", // TE-IN
    L"Яңа белдерү", // TT-RU
    L"يېڭى ئۇقتۇرۇش", // UG-CN
    L"نئی اطلاع", // UR-PK
    L"Yangi xabarnoma", // UZ-LATN-UZ
    L"\u200f\u200fإعلام جديد", // AR-SA
    L"Ново известие", // BG-BG
    L"Notificació nova", // CA-ES
    L"Nové oznámení", // CS-CZ
    L"Ny meddelelse", // DA-DK
    L"Neue Benachrichtigung", // DE-DE
    L"Νέα ειδοποίηση", // EL-GR
    L"New notification", // EN-GB
    L"New notification", // EN-US
    L"Notificación nueva", // ES-ES
    L"Nueva notificación", // ES-MX
    L"Uus teatis", // ET-EE
    L"Jakinarazpen berria", // EU-ES
    L"Uusi ilmoitus", // FI-FI
    L"Nouvelle notification", // FR-CA
    L"Nouvelle notification", // FR-FR
    L"Nova notificación", // GL-ES
    L"הודעה חדשה", // HE-IL
    L"Nova obavijesti", // HR-HR
    L"Új értesítés", // HU-HU
    L"Pemberitahuan baru", // ID-ID
    L"Nuova notifica", // IT-IT
    L"新しい通知", // JA-JP
    L"새 알림", // KO-KR
    L"Naujas pranešimas", // LT-LT
    L"Jauns paziņojums", // LV-LV
    L"Ny varsling", // NB-NO
    L"Nieuwe melding", // NL-NL
    L"Nowe powiadomienie", // PL-PL
    L"Nova notificação", // PT-BR
    L"Nova notificação", // PT-PT
    L"Notificare nouă", // RO-RO
    L"Новое уведомление", // RU-RU
    L"Nové oznámenie", // SK-SK
    L"Novo obvestilo", // SL-SI
    L"Novo obaveštenje", // SR-LATN-RS
    L"Nytt meddelande", // SV-SE
    L"การแจ้งให้ทราบใหม่", // TH-TH
    L"Yeni bildirim", // TR-TR
    L"Нове сповіщення", // UK-UA
    L"Thông báo mới", // VI-VN
    L"新通知", // ZH-CN
    L"新通知", // ZH-TW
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

// The banner window, cached by handle: a window never changes process or class.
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

////////////////////////////////////////////////////////////////////////////////
// Hiding: inside ShellExperienceHost and explorer, every move of the banner window goes off the screen.

using SetWindowPos_t = decltype(&SetWindowPos);
SetWindowPos_t SetWindowPos_Original;

int OffscreenX() {
    return GetSystemMetrics(SM_XVIRTUALSCREEN) + GetSystemMetrics(SM_CXVIRTUALSCREEN) + 200;
}

// The card window (in the shell's explorer). The banner is hidden only while it exists, so if nothing draws cards
// (explorer restarting, Direct2D unavailable) the normal banners show.
constexpr wchar_t kWindowClass[] = L"NotificationStacks";

// The card window's title while the mod opens the notification center itself (see OpenCenter): the center is kept
// off the screen then. A window title is the flag because ShellExperienceHost, an app container, can't open the
// named objects of explorer, but can find its windows.
constexpr wchar_t kCardTitle[] = L"Notification Stacks";
constexpr wchar_t kCenterTitle[] = L"Notification Stacks (center)";

bool g_explorer = false;  // this copy runs in explorer (else in ShellExperienceHost)

std::atomic<int> g_bannerX{INT_MIN};  // where Windows last put the banner, for RestoreBanner

// The notification center: ShellExperienceHost's other core window.
bool IsCenterWindow(HWND hwnd) {
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return !g_explorer && pid == GetCurrentProcessId() && IsCoreWindowClass(hwnd) && !IsBannerTitle(hwnd);
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
    if ((uFlags & (SWP_NOMOVE | SWP_NOSIZE)) != (SWP_NOMOVE | SWP_NOSIZE) &&
        ((IsBannerWindow(hWnd) && FindWindowW(kWindowClass, nullptr)) ||
         (IsCenterWindow(hWnd) && FindWindowW(kWindowClass, kCenterTitle)))) {
        if (uFlags & SWP_NOMOVE) {
            RECT rc{};
            GetWindowRect(hWnd, &rc);
            Y = rc.top;
            uFlags &= ~SWP_NOMOVE;
        } else if (IsBannerTitle(hWnd)) {
            g_bannerX = X;
        }
        X = OffscreenX();
    }
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

// This process's banner window, if it has one (ShellExperienceHost).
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

////////////////////////////////////////////////////////////////////////////////
// Reading: a worker thread finds the banner and reads its toasts through UI Automation.

struct ToastInfo {
    // App, title and text (plus a counter for identical toasts). UIA runtime ids change while the banner lives.
    std::wstring id;
    long long arrival = 0;  // a stored toast's ArrivalTime (its row in the database), 0 for one read from the banner
    long long dbId = 0;     // and its [Id]: unique, while two toasts can arrive at the same time (fork)
    std::wstring app;
    std::wstring title;
    std::wstring text;
    std::wstring image;  // local file of the avatar (appLogoOverride), empty if none
    bool imageIsIcon = false;  // the app's own icon (see SetAppIcon): drawn whole, not cropped like a photo
    std::vector<std::wstring> buttons;
    bool hasInput = false;
    std::wstring placeholder;
    std::wstring inputValue;  // the reply typed on the card (the card thread's own state)
    bool inputFocused = false;
    bool priority = false;  // reminders, alarms, calls: they stay until handled
    std::wstring aumid;     // the app's id (stored toasts only), for its sound setting
    bool silent = false;    // <audio silent="true"/>
    std::wstring sound;     // sound alias from <audio src="ms-winsoundevent:...">, empty for the default
    bool appSound = false;  // <audio src> is the app's own file: Windows plays it (it isn't under %WINDIR%\Media)
    bool late = false;      // it was kept back (g_away) and shows with the others (fork)
    bool stays = false;     // its card stays until the user closes it (g_keepMissed)
    // Phone Link duplicates (fork), from the toast's database row (see SetDupeFields); a banner toast gets them when
    // its row comes.
    int source = 0;              // kUnknown, kNative (an app on this PC) or kPhoneLink
    std::wstring package;        // the phone app's package (Phone Link app notifications only, not SMS or the phone)
    std::wstring dupTitle;       // title and message, normalized, without Phone Link's app line
    std::wstring dupBody;
    std::wstring dupApp;         // the phone app's name, or what names the PC's app (its id, "via claude.ai")
    long long dupArrival = 0;    // the row's ArrivalTime
    long long serial = 0;        // unique per toast, for as long as the mod knows it; its row in the mod's history
    long long twin = 0;          // the serial of the other copy of the same message (0: none known)
};

constexpr int kUnknown = 0, kNative = 1, kPhoneLink = 2;

// The <audio> element of a toast: silent, a Windows sound event or the app's own file.
void ReadAudio(const std::string& payload, const std::wstring& aumid, ToastInfo& info);

////////////////////////////////////////////////////////////////////////////////
// Avatar: UI Automation doesn't expose images, so the toast XML is read from the notification database
// (%LOCALAPPDATA%\Microsoft\Windows\Notifications\wpndatabase.db) through the SQLite that ships with Windows.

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
    if (g_sqlite.loaded) {
        return true;
    }
    HMODULE module = LoadLibraryExW(L"winsqlite3.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"winsqlite3.dll unavailable");
        return false;
    }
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

// Value of an attribute inside one tag, still XML-escaped.
std::string Attribute(const std::string& tag, const char* name) {
    std::string key = std::string(" ") + name + "=\"";
    size_t at = tag.find(key);
    if (at == std::string::npos) {
        return {};
    }
    at += key.size();
    size_t end = tag.find('"', at);
    return end == std::string::npos ? std::string() : tag.substr(at, end - at);
}

bool FileExists(const std::wstring& path) {
    DWORD attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_DIRECTORY);
}

// Install folder of a Store app from its package family name (the part of the AUMID before "!").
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
    if (!length || GetPackagePathByFullName(names[0], &length, path.data()) != ERROR_SUCCESS) {
        return {};
    }
    path.resize(wcslen(path.c_str()));
    return path;
}

// Store apps ship images in several scales (logo.scale-200.png) and refer to them without one (logo.png).
std::wstring WithScale(const std::wstring& path) {
    if (FileExists(path)) {
        return path;
    }
    size_t dot = path.rfind(L'.');
    if (dot == std::wstring::npos) {
        return {};
    }
    for (const wchar_t* scale : {L".scale-200", L".scale-150", L".scale-125", L".scale-100", L".scale-400"}) {
        std::wstring candidate = path.substr(0, dot) + scale + path.substr(dot);
        if (FileExists(candidate)) {
            return candidate;
        }
    }
    return {};
}

// The avatar file from a toast payload: the appLogoOverride image as a local file (web images are skipped);
// ms-appx and ms-appdata point into the app's package and data folders.
// Without one, any other image (hero or inline) stands in, e.g. the screenshot Snipping Tool attaches.
std::wstring ImageFromPayload(const std::string& payload, const std::wstring& aumid, bool logoOnly);
std::wstring AvatarFromPayload(const std::string& payload, const std::wstring& aumid) {
    std::wstring logo = ImageFromPayload(payload, aumid, true);
    return logo.empty() ? ImageFromPayload(payload, aumid, false) : logo;
}

std::wstring ImageFromPayload(const std::string& payload, const std::wstring& aumid, bool logoOnly) {
    for (size_t at = 0; (at = payload.find("<image", at)) != std::string::npos; at++) {
        size_t end = payload.find('>', at);
        if (end == std::string::npos) {
            break;
        }
        std::string tag = payload.substr(at, end - at);
        if ((Attribute(tag, "placement") == "appLogoOverride") != logoOnly) {
            continue;
        }
        std::wstring src = FromUtf8(XmlUnescape(Attribute(tag, "src")));
        std::wstring family = aumid.substr(0, aumid.find(L'!'));
        auto after = [&](const wchar_t* prefix) {
            std::wstring rest = FromUtf8(PercentDecode(ToUtf8(src.substr(wcslen(prefix)))));
            std::replace(rest.begin(), rest.end(), L'/', L'\\');
            return rest;
        };
        auto starts = [&](const wchar_t* prefix) { return _wcsnicmp(src.c_str(), prefix, wcslen(prefix)) == 0; };
        if (starts(L"http://") || starts(L"https://")) {
            continue;  // web images aren't fetched (no network access); the app icon or the letter is used instead
        }
        if (starts(L"ms-appx:///")) {
            std::wstring root = PackagePath(family);
            return root.empty() ? std::wstring() : WithScale(root + L"\\" + after(L"ms-appx:///"));
        }
        if (starts(L"ms-appdata:///")) {
            // ms-appdata:///local/x.png -> %LOCALAPPDATA%\Packages\<family>\LocalState\x.png (also roaming, temp).
            std::wstring rest = after(L"ms-appdata:///");
            const std::pair<const wchar_t*, const wchar_t*> folders[] = {
                {L"local\\", L"LocalState\\"}, {L"roaming\\", L"RoamingState\\"}, {L"temp\\", L"TempState\\"}};
            WCHAR localAppData[MAX_PATH];
            if (!GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, ARRAYSIZE(localAppData))) {
                return {};
            }
            for (auto [from, to] : folders) {
                if (_wcsnicmp(rest.c_str(), from, wcslen(from)) == 0) {
                    return WithScale(std::wstring(localAppData) + L"\\Packages\\" + family + L"\\" + to +
                                     rest.substr(wcslen(from)));
                }
            }
            return {};
        }
        if (starts(L"file:///")) {
            // Local drives only: a network path (file://///server/share) would be opened over SMB.
            std::wstring path = after(L"file:///");
            return path.size() > 2 && path[1] == L':' ? path : std::wstring();
        }
        std::replace(src.begin(), src.end(), L'/', L'\\');
        return src.size() > 2 && src[1] == L':' ? src : std::wstring();
    }
    return {};
}

std::wstring NotificationFolder() {
    WCHAR localAppData[MAX_PATH];
    if (!GetEnvironmentVariableW(L"LOCALAPPDATA", localAppData, ARRAYSIZE(localAppData))) {
        return {};
    }
    return std::wstring(localAppData) + L"\\Microsoft\\Windows\\Notifications";
}

// One read-only connection, opened when first needed and kept by the worker thread (the only one that reads the
// database) until it ends: the worker reads every pass while cards are up. Closed and opened again after an error.
sqlite3* g_db = nullptr;

sqlite3* OpenNotificationDb() {
    if (g_db) {
        return g_db;
    }
    std::wstring folder = NotificationFolder();
    if (folder.empty() || !LoadSqlite()) {
        return nullptr;
    }
    std::string path = ToUtf8(folder + L"\\wpndatabase.db");
    if (g_sqlite.open_v2(path.c_str(), &g_db, SQLITE_OPEN_READONLY, nullptr) != 0) {
        Wh_Log(L"Opening the notification database failed");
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

// Runs a query on the shared connection; on a failed prepare the connection is dropped, so the next read reopens it.
sqlite3_stmt* Prepare(const std::string& sql) {
    sqlite3* db = OpenNotificationDb();
    sqlite3_stmt* stmt = nullptr;
    if (db && g_sqlite.prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != 0) {
        stmt = nullptr;
        CloseNotificationDb();
    }
    return stmt;
}

// Finds the newest stored toast whose text contains both the title and the message, and returns its avatar.
// A card made from the banner also takes the toast's sound details from it (into audio, when given).
std::wstring FindAvatar(const std::wstring& title, const std::wstring& text, ToastInfo* audio = nullptr) {
    // Only the start of the message: the banner can show it with other line breaks or cut off (Firefox, Gmail).
    std::wstring start = text.substr(0, std::min(text.find_first_of(L"\r\n"), (size_t)24));
    std::string wantTitle = ToUtf8(title), wantText = ToUtf8(start);
    std::string payload, aumid;
    if (sqlite3_stmt* stmt =
            Prepare("SELECT n.Payload, h.PrimaryId FROM Notification n JOIN NotificationHandler h "
                    "ON h.RecordId = n.HandlerId WHERE n.Type = 'toast' ORDER BY n.ArrivalTime DESC LIMIT 30")) {
        while (g_sqlite.step(stmt) == SQLITE_ROW) {
            auto data = (const char*)g_sqlite.column_blob(stmt, 0);
            int size = g_sqlite.column_bytes(stmt, 0);
            if (!data || size <= 0) {
                continue;
            }
            std::string candidate(data, size);
            std::string plain = XmlUnescape(candidate);
            if (plain.find(wantTitle) != std::string::npos && plain.find(wantText) != std::string::npos) {
                payload = candidate;
                if (auto id = (const char*)g_sqlite.column_blob(stmt, 1)) {
                    aumid.assign(id, g_sqlite.column_bytes(stmt, 1));
                }
                break;
            }
        }
        g_sqlite.finalize(stmt);
    }
    if (payload.empty()) {
        return std::wstring();
    }
    if (audio) {
        ReadAudio(payload, FromUtf8(aumid), *audio);
    }
    return AvatarFromPayload(payload, FromUtf8(aumid));
}

// The icon a desktop app registered for its notifications (HKCU\Software\Classes\AppUserModelId\<id>, IconUri),
// found by the app name the banner shows. Used when the toast itself has no image or isn't in the database
// (older Firefox versions didn't store their toasts there).
std::wstring AppIcon(const std::wstring& app) {
    HKEY root;
    if (app.empty() || RegOpenKeyExW(HKEY_CURRENT_USER, L"Software\\Classes\\AppUserModelId", 0, KEY_READ, &root) !=
                           ERROR_SUCCESS) {
        return {};
    }
    std::wstring icon;
    WCHAR name[512];
    for (DWORD i = 0; icon.empty(); i++) {
        DWORD nameLength = ARRAYSIZE(name);
        if (RegEnumKeyExW(root, i, name, &nameLength, nullptr, nullptr, nullptr, nullptr) != ERROR_SUCCESS) {
            break;
        }
        WCHAR value[MAX_PATH];
        DWORD size = sizeof(value);
        if (RegGetValueW(root, name, L"DisplayName", RRF_RT_REG_SZ, nullptr, value, &size) != ERROR_SUCCESS ||
            app != value) {
            continue;
        }
        size = sizeof(value);
        if (RegGetValueW(root, name, L"IconUri", RRF_RT_REG_SZ, nullptr, value, &size) == ERROR_SUCCESS &&
            value[1] == L':' && FileExists(value)) {  // local drives only, no network paths
            icon = value;
        }
    }
    RegCloseKey(root);
    return icon;
}

////////////////////////////////////////////////////////////////////////////////
// Stored toasts: Windows shows one banner at a time and queues the rest (about 7 s each), but writes every toast
// to the database at once. Cards are made from there, so toasts that come in a row show together.

// Every <name ...>content</name> (self-closing ones with empty content): the opening tag and the content,
// both still XML-escaped.
std::vector<std::pair<std::string, std::string>> Elements(const std::string& xml, const char* name) {
    std::vector<std::pair<std::string, std::string>> result;
    std::string open = std::string("<") + name, close = std::string("</") + name + ">";
    for (size_t at = 0; (at = xml.find(open, at)) != std::string::npos; at += open.size()) {
        char next = at + open.size() < xml.size() ? xml[at + open.size()] : 0;
        if (next != ' ' && next != '>' && next != '/') {
            continue;  // <actions> when looking for <action>
        }
        size_t end = xml.find('>', at);
        if (end == std::string::npos) {
            break;
        }
        std::string content;
        if (xml[end - 1] != '/') {
            size_t stop = xml.find(close, end);
            if (stop == std::string::npos) {
                break;
            }
            content = xml.substr(end + 1, stop - end - 1);
        }
        result.push_back({xml.substr(at, end - at), content});
    }
    return result;
}

// The app's name as the banner shows it: what Start shows for the AppUserModelID, else the name the app registered
// for its notifications (HKCU\Software\Classes\AppUserModelId\<id>, e.g. Firefox's per-install id).
// The app's own icon when a toast brings no image: the one it registered for its notifications, else the one the
// Start menu shows (packaged apps like Claude, apps known by their shortcut like PowerShell). That one isn't a file:
// LoadBitmap asks the shell for it on the card thread. Without either the card shows the app's first letter.
constexpr wchar_t kShellAppIcon[] = L"shell:AppsFolder\\";

void SetAppIcon(ToastInfo& info) {
    info.image = AppIcon(info.app);
    if (info.image.empty() && !info.aumid.empty()) {
        info.image = kShellAppIcon + info.aumid;
    }
    info.imageIsIcon = !info.image.empty();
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

DWORD UserDword(const std::wstring& key, const wchar_t* name, DWORD missing) {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, key.c_str(), name, RRF_RT_REG_DWORD, nullptr, &value, &size) == ERROR_SUCCESS
               ? value
               : missing;
}

// Do not disturb (Focus assist): SHQueryUserNotificationState doesn't report it on Windows 11. The shell publishes the
// active profile as the WNF state WNF_SHEL_QUIETHOURS_ACTIVE_PROFILE_CHANGED (0 off, 1 priority only, 2 alarms only),
// read through ntdll's NtQueryWnfStateData (undocumented; if it's missing or fails, the check is skipped).
bool QuietHours() {
    using Query = LONG(NTAPI*)(const ULONGLONG*, const void*, const void*, ULONG*, void*, ULONG*);
    static Query query = (Query)(void*)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtQueryWnfStateData");
    if (!query) {
        return false;
    }
    const ULONGLONG name = 0x0D83063EA3BF1C75;
    ULONG changeStamp = 0, profile = 0, size = sizeof(profile);
    return query(&name, nullptr, nullptr, &changeStamp, &profile, &size) >= 0 && size == sizeof(profile) && profile;
}

// Set by the card thread: the screen is off or the PC is locked, and toasts wait for the user to be back (see kWakeDelayMs).
std::atomic<bool> g_away{false};
std::atomic<bool> g_locked{false};  // the PC is locked (WM_WTSSESSION_CHANGE)

// Whether Windows shows a banner for the app's toasts: notifications on, the app's banners on, no Do not disturb
// or full-screen app. Otherwise the toast only goes to the notification center, and gets no card either. (With Do not
// disturb, apps allowed through it still get cards: from their banner, which Windows does show.)
bool BannerAllowed(const std::wstring& aumid) {
    QUERY_USER_NOTIFICATION_STATE state;
    if (SUCCEEDED(SHQueryUserNotificationState(&state)) && state != QUNS_ACCEPTS_NOTIFICATIONS && state != QUNS_APP &&
        !(state == QUNS_NOT_PRESENT && g_away)) {  // locked: it is kept back, and its card comes after the unlock
        return false;
    }
    if (QuietHours()) {
        return false;
    }
    const std::wstring settings = L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";
    return UserDword(L"Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications", L"ToastEnabled", 1) &&
           UserDword(settings, L"NOC_GLOBAL_SETTING_TOASTS_ENABLED", 1) &&
           UserDword(settings + L"\\" + aumid, L"Enabled", 1) && UserDword(settings + L"\\" + aumid, L"ShowBanner", 1);
}

void ReadAudio(const std::string& payload, const std::wstring& aumid, ToastInfo& info) {
    info.aumid = aumid;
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

// The .wav behind a sound in the Windows sound scheme (what PlaySound plays for the alias), empty for "(None)".
std::wstring SchemeSoundFile(const std::wstring& alias) {
    std::wstring key = L"AppEvents\\Schemes\\Apps\\.Default\\" + alias + L"\\.Current";
    WCHAR value[MAX_PATH] = L"";
    DWORD size = sizeof(value);
    if (RegGetValueW(HKEY_CURRENT_USER, key.c_str(), nullptr, RRF_RT_REG_SZ | RRF_RT_REG_EXPAND_SZ | RRF_NOEXPAND,
                     nullptr, value, &size) != ERROR_SUCCESS || !value[0]) {
        return L"";
    }
    WCHAR expanded[MAX_PATH] = L"";
    DWORD n = ExpandEnvironmentStringsW(value, expanded, ARRAYSIZE(expanded));
    std::wstring path = n && n <= ARRAYSIZE(expanded) ? expanded : value;
    if (path.find(L'\\') == std::wstring::npos) {  // a bare name is in %WINDIR%\Media
        WCHAR dir[MAX_PATH];
        UINT len = GetWindowsDirectoryW(dir, ARRAYSIZE(dir));
        path = std::wstring(dir, len < ARRAYSIZE(dir) ? len : 0) + L"\\Media\\" + path;
    }
    return path;
}

// PlaySound with SND_ASYNC says it plays even when the file is missing or no .wav, so that is checked first.
bool IsWav(const std::wstring& path) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    char head[12];
    DWORD read = 0;
    bool wav = ReadFile(file, head, sizeof(head), &read, nullptr) && read == sizeof(head) &&
               memcmp(head, "RIFF", 4) == 0 && memcmp(head + 8, "WAVE", 4) == 0;
    CloseHandle(file);
    return wav;
}

// Scales a PCM (8, 16, 24 or 32 bit) or float .wav in memory. False for anything else.
bool ScaleWav(std::vector<BYTE>& wav, float volume) {
    if (wav.size() < 12 || memcmp(wav.data(), "RIFF", 4) != 0 || memcmp(wav.data() + 8, "WAVE", 4) != 0) {
        return false;
    }
    WORD format = 0, bits = 0;
    size_t data = 0, dataSize = 0;
    for (size_t pos = 12; pos + 8 <= wav.size();) {
        DWORD size;
        memcpy(&size, wav.data() + pos + 4, 4);
        size_t body = pos + 8;
        size_t length = std::min<size_t>(size, wav.size() - body);
        if (memcmp(wav.data() + pos, "fmt ", 4) == 0 && length >= 16) {
            memcpy(&format, wav.data() + body, 2);
            memcpy(&bits, wav.data() + body + 14, 2);
            if (format == 0xFFFE && length >= 26) {  // WAVE_FORMAT_EXTENSIBLE: the tag starts the SubFormat GUID
                memcpy(&format, wav.data() + body + 24, 2);
            }
        } else if (memcmp(wav.data() + pos, "data", 4) == 0) {
            data = body;
            dataSize = length;
        }
        pos = body + length + (length & 1);
    }
    if (!data || !bits || bits % 8) {
        return false;
    }
    BYTE* p = wav.data() + data;
    size_t step = bits / 8, count = dataSize / step;
    for (size_t i = 0; i < count; i++, p += step) {
        if (format == 3 && bits == 32) {
            float s;
            memcpy(&s, p, 4);
            s *= volume;
            memcpy(p, &s, 4);
        } else if (format != 1) {
            return false;
        } else if (bits == 8) {
            *p = (BYTE)std::lround(128 + (*p - 128) * volume);
        } else if (bits == 16) {
            short s;
            memcpy(&s, p, 2);
            s = (short)std::lround(s * volume);
            memcpy(p, &s, 2);
        } else if (bits == 24) {
            int s = (int)((UINT32)p[0] << 8 | (UINT32)p[1] << 16 | (UINT32)p[2] << 24) >> 8;
            s = (int)std::lround(s * volume);
            p[0] = (BYTE)s, p[1] = (BYTE)(s >> 8), p[2] = (BYTE)(s >> 16);
        } else if (bits == 32) {
            int s;
            memcpy(&s, p, 4);
            s = (int)std::lround(s * (double)volume);
            memcpy(p, &s, 4);
        } else {
            return false;
        }
    }
    return true;
}

// PlaySound has no volume: a softer sound is a scaled copy of the .wav, played from memory, as the chimes are. The
// copy must live while it plays, so the last one is stopped before its buffer is replaced (a new sound stops it
// anyway). Card thread only.
std::vector<BYTE> g_softSound;

bool PlayFromMemory(std::vector<BYTE> wav, float volume, DWORD flags) {
    if (wav.empty() || (volume < 1 && !ScaleWav(wav, volume))) {
        return false;
    }
    PlaySoundW(nullptr, nullptr, 0);
    g_softSound.swap(wav);
    return PlaySoundW((LPCWSTR)g_softSound.data(), nullptr, flags | SND_MEMORY);
}

bool PlaySoftly(const std::wstring& path, float volume, DWORD flags) {
    if (path.empty()) {
        return false;
    }
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    std::vector<BYTE> wav;
    LARGE_INTEGER size{};
    DWORD read = 0;
    if (GetFileSizeEx(file, &size) && size.QuadPart > 0 && size.QuadPart < 8 * 1024 * 1024) {
        wav.resize((size_t)size.QuadPart);
        if (!ReadFile(file, wav.data(), (DWORD)wav.size(), &read, nullptr) || read != wav.size()) {
            wav.clear();
        }
    }
    CloseHandle(file);
    return PlayFromMemory(std::move(wav), volume, flags);
}

// The mod's own chimes, made here so that it needs no sound files: a 16-bit stereo .wav in memory. Each sound is a few
// hits on an object. A hit is a short push with some noise, the roughness of what touches, and it sets off resonators:
// the tones the object rings with, higher ones dying first as in real materials, and a few that die at once and make
// the click. Click and tone come from the same push, so they are heard as one touch and not as a tone with a noise.
//   Soft: a thumb across three tines of a kalimba (B4, G#5, E5), on a wooden box.
//   Bright: a small latch snaps, and two steel tines (B5, F#6) ring from it.
// The gains make both equally loud.
enum class Chime { None, Soft, Bright };

struct ChimeHit {
    double at, hz, level, push, noise, noiseTime;  // hz: 0 for a click without a tone; all times in seconds
};
struct ChimeTone {
    double ratio, level;  // ratio: to the hit's pitch
};
struct ChimeClick {
    double hz, level, decay;  // decay: to 1/e
};
struct ChimeSound {
    double seconds, fade, gain;        // fade: the end of it, down to exactly 0
    double damping, highDamping, box;  // highDamping: how much sooner high tones die; box: how loud the reflections are
    std::vector<ChimeHit> hits;
    std::vector<ChimeTone> tones;
    std::vector<ChimeClick> clicks;
};

std::vector<BYTE> ChimeWav(Chime chime) {
    const ChimeSound sound =
        chime == Chime::Soft
            ? ChimeSound{0.72, 0.25, 0.3437742, 6, 0.0018, 0.28,
                         {{0, 493.9, 0.85, 0.0005, 1.2, 0.0016}, {0.028, 830.6, 0.5, 0.0005, 1, 0.0016},
                          {0.1, 659.3, 0.9, 0.0005, 1.2, 0.0016}},
                         {{1, 1}, {2, 0.05}, {5.4, 0.2}, {6.1, 0.1}, {13.2, 0.06}},
                         {{265, 0.55, 0.014}, {620, 0.3, 0.006}, {2300, 0.8, 0.0015}, {4100, 0.4, 0.0008}}}
            : ChimeSound{0.65, 0.25, 0.5014326, 7, 0.0013, 0.25,
                         {{0, 0, 1, 0.0003, 2, 0.0014}, {0.042, 987.8, 0.8, 0.0003, 2, 0.0018},
                          {0.058, 1480, 0.5, 0.0003, 0.4, 0.001}},
                         {{1, 1}, {2, 0.12}, {3, 0.1}, {6.27, 0.12}},
                         {{260, 0.7, 0.008}, {1450, 0.7, 0.003}, {2650, 0.7, 0.0022}, {4700, 0.4, 0.0011}}};
    constexpr double kPi = 3.14159265358979;
    constexpr int kRate = 48000;
    const int frames = (int)std::lround(sound.seconds * kRate);

    // -1 to 1, the same numbers every time. The order they are taken in is part of how the chimes sound.
    UINT32 seed = 7;
    auto random = [&] {
        seed = seed * 1664525 + 1013904223;
        return (seed >> 8) / 8388608.0 - 1;
    };

    std::vector<double> mix((size_t)frames * 2), push(frames), noise(frames);
    for (const ChimeHit& hit : sound.hits) {
        const int start = (int)std::lround(hit.at * kRate), count = frames - start;
        const int pushed = (int)std::lround(hit.push * kRate), noisy = (int)std::lround(5 * hit.noiseTime * kRate);
        const double noiseDecay = hit.noiseTime * kRate;
        for (int i = 0; i < count; i++) {
            push[i] = i < pushed ? (1 - std::cos(2 * kPi * (i + 0.5) / pushed)) / pushed : 0;
            noise[i] = i < noisy ? random() * std::min(1.0, (i + 1) * 2.0 / pushed) * std::exp(-i / noiseDecay) *
                                       hit.noise / std::sqrt(noiseDecay)
                                 : 0;
        }
        // A tone that the hit sets off, each sample from the two before it. side: how far to the left it is.
        auto ring = [&](double hz, double decay, double level, double side, double pushPart, double noisePart) {
            double step = 2 * kPi * hz / kRate, keep = std::exp(-1 / (decay * kRate));
            double in = std::sin(step), next = 2 * keep * std::cos(step), last = keep * keep;
            double y = 0, before = 0;
            for (int i = 0; i < count; i++) {
                double now = in * (pushPart * push[i] + noisePart * noise[i]) + next * y - last * before;
                before = y;
                y = now;
                mix[(size_t)(start + i) * 2] += level * y * (1 + side);
                mix[(size_t)(start + i) * 2 + 1] += level * y * (1 - side);
            }
        };
        // The overtones and clicks are a little off at each hit, as no two touches are the same.
        for (size_t i = 0; hit.hz > 0 && i < sound.tones.size(); i++) {
            double off = random(), louder = random(), side = 0.18 * random();
            double hz = hit.hz * sound.tones[i].ratio * (i ? 1 + 0.004 * off : 1);
            double level = hit.level * sound.tones[i].level * (i ? 1 + 0.2 * louder : 1);
            ring(hz, 1 / (sound.damping + sound.highDamping * kPi * hz), level, side, 1, 0.35);
        }
        for (const ChimeClick& click : sound.clicks) {
            double side = 0.3 * random(), hz = click.hz * (1 + 0.05 * random());
            ring(hz, click.decay, hit.level * click.level, side, 0.6, 1);
        }
    }

    // A few early reflections, each duller and from the other side: the sound is on a table and not in the void.
    const std::vector<double> dry = mix;
    const struct {
        double after, level;
        int side;
    } reflections[] = {{0.0031, 0.8, 0}, {0.0043, 0.75, 1},  {0.0079, -0.55, 1},
                       {0.0097, 0.5, 0}, {0.0143, 0.35, 0}, {0.0169, -0.33, 1}};
    for (const auto& reflection : reflections) {
        double y = 0;
        for (int from = 0, to = (int)std::lround(reflection.after * kRate); to < frames; from++, to++) {
            y = 0.45 * dry[(size_t)from * 2 + 1 - reflection.side] + 0.55 * y;
            mix[(size_t)to * 2 + reflection.side] += sound.box * reflection.level * y;
        }
    }

    const DWORD size = (DWORD)frames * 4;
    const DWORD header[] = {FOURCC_RIFF, 36 + size, mmioFOURCC('W', 'A', 'V', 'E'), mmioFOURCC('f', 'm', 't', ' '), 16,
                            1 | 2 << 16,   // PCM, stereo
                            kRate, kRate * 4,
                            4 | 16 << 16,  // bytes per frame, bits per sample
                            mmioFOURCC('d', 'a', 't', 'a'), size};
    std::vector<BYTE> wav(sizeof(header) + size);
    memcpy(wav.data(), header, sizeof(header));
    const double fade = sound.fade * kRate, low = std::exp(-2 * kPi * 90 / kRate);
    double before[2] = {}, y[2] = {};
    for (int i = 0; i < frames * 2; i++) {
        int side = i % 2, left = frames - 1 - i / 2;
        y[side] = mix[i] - before[side] + low * y[side];  // nothing below 90 Hz: it only rattles speakers
        before[side] = mix[i];
        double end = left < fade ? 0.5 - 0.5 * std::cos(kPi * left / fade) : 1;
        short sample = (short)std::lround(std::clamp(y[side] * sound.gain * end, -1.0, 1.0) * 32767);
        memcpy(wav.data() + sizeof(header) + (size_t)i * 2, &sample, 2);
    }
    return wav;
}

// Whether a new card may sound, as Windows would for its banner (see CreateFileW_Hook): not for silent toasts, with
// notification sounds turned off (for all apps or for this one), or for a toast that isn't fresh (cards made for
// toasts already there when the mod starts). Looping sounds stay with the banner, and Windows plays the app's own.
bool MaySound(const ToastInfo& info) {
    if (info.silent || info.appSound || info.sound.find(L"Looping") != std::wstring::npos) {
        return false;
    }
    const std::wstring settings = L"Software\\Microsoft\\Windows\\CurrentVersion\\Notifications\\Settings";
    if (!UserDword(settings, L"NOC_GLOBAL_SETTING_ALLOW_NOTIFICATION_SOUND", 1) ||
        (!info.aumid.empty() && !UserDword(settings + L"\\" + info.aumid, L"SoundFile", 1))) {
        return false;
    }
    if (info.arrival && !info.late) {  // late ones are old by design: the batch still gets its one sound
        FILETIME ft;
        GetSystemTimeAsFileTime(&ft);
        long long now = ((long long)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
        if (now - info.arrival > 30LL * 10000000) {
            return false;
        }
    }
    return true;
}

// The sound for a new card that may have one (MaySound): the user's own file, else the chosen chime, else the Windows
// sound. volume: 1 as Windows plays it, less from the notification cooldown. Returns whether it played.
bool PlayCardSound(const ToastInfo& info, const std::wstring& file, Chime chime, float volume) {
    // On the system sounds volume, without blocking the card thread, and nothing when the sound is missing.
    constexpr DWORD kFlags = SND_ASYNC | SND_NODEFAULT | SND_SYSTEM;
    std::wstring alias = info.sound.empty() ? L"Notification.Default" : info.sound;
    std::wstring scheme = SchemeSoundFile(alias);
    if (!IsWav(scheme) && alias != L"Notification.Default") {
        alias = L"Notification.Default";
        scheme = SchemeSoundFile(alias);
    }
    if (volume < 1) {
        // The same sound, softer: the own file, else the chime, else the scheme's sound for the toast, else the default
        // one. One that can't be made softer (an unusual format) plays as it is.
        if ((!file.empty() && PlaySoftly(file, volume, kFlags)) ||
            (chime != Chime::None && PlayFromMemory(ChimeWav(chime), volume, kFlags)) ||
            PlaySoftly(scheme, volume, kFlags)) {
            Wh_Log(L"Card sound played at %d%%", (int)(volume * 100 + 0.5f));
            return true;
        }
    }
    // Own file from the settings; a missing or broken file falls back to the chime or the Windows sound scheme.
    if (IsWav(file) && PlaySoundW(file.c_str(), nullptr, kFlags | SND_FILENAME)) {
        Wh_Log(L"Card sound played (own file)");
        return true;
    }
    if (chime != Chime::None && PlayFromMemory(ChimeWav(chime), volume, kFlags)) {
        Wh_Log(L"Card sound played (chime)");
        return true;
    }
    if (IsWav(scheme) && PlaySoundW(alias.c_str(), nullptr, kFlags | SND_ALIAS)) {
        Wh_Log(L"Card sound played");
        return true;
    }
    Wh_Log(L"No card sound to play");
    return false;
}

ToastInfo ToastFromPayload(const std::string& payload, const std::wstring& aumid) {
    ToastInfo info;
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
    for (auto& [tag, content] : Elements(payload, "action")) {
        if (_stricmp(Attribute(tag, "placement").c_str(), "contextMenu") != 0) {  // Firefox writes "contextmenu"
            info.buttons.push_back(FromUtf8(XmlUnescape(Attribute(tag, "content"))));
        }
    }
    for (auto& [tag, content] : Elements(payload, "input")) {
        if (Attribute(tag, "type") == "text") {
            info.hasInput = true;
            info.placeholder = FromUtf8(XmlUnescape(Attribute(tag, "placeHolderContent")));
            break;
        }
    }
    std::string scenario = Attribute(payload.substr(0, payload.find('>')), "scenario");
    info.priority = scenario == "reminder" || scenario == "alarm" || scenario == "incomingCall" || scenario == "urgent";
    ReadAudio(payload, aumid, info);
    info.app = AppName(aumid);
    info.image = AvatarFromPayload(payload, aumid);
    if (info.image.empty()) {
        SetAppIcon(info);
    }
    return info;
}

////////////////////////////////////////////////////////////////////////////////
// Phone Link duplicates (fork). Phone Link mirrors the phone's notifications with its own id per phone app
// (Microsoft.YourPhone_...!YourPhoneNotifications_<package>) and its own layout: the phone app's name, then the title
// (sometimes with ": <app>" added), then the message, wrapped in direction marks. The same message from an app on
// this PC (Discord, Claude in Firefox) comes within a second or so. Each pair gets one card (see the worker).

constexpr wchar_t kPhoneLinkPrefix[] = L"Microsoft.YourPhone_";
constexpr wchar_t kPhoneAppMarker[] = L"!YourPhoneNotifications_";
constexpr long long kDupeWindow = 10 * 10000000LL;  // the two copies' ArrivalTimes (FILETIME) at most 10 s apart
constexpr ULONGLONG kDupeKeepMs = 60 * 1000;        // a toast waits this long for its copy
constexpr size_t kDupeShort = 20;                   // shorter messages also need the same app or sender
constexpr size_t kDupeCut = 40;                     // one copy cut short: at least this much of it must match

// Lower case, one space for any run of white space, without direction and zero-width marks.
std::wstring DupeNormal(const std::wstring& s) {
    std::wstring r;
    bool space = false;
    for (wchar_t c : s) {
        if ((c >= 0x200B && c <= 0x200F) || (c >= 0x202A && c <= 0x202E) || (c >= 0x2060 && c <= 0x2069) ||
            c == 0xFEFF) {
            continue;
        }
        if (iswspace(c)) {
            space = !r.empty();
            continue;
        }
        if (space) {
            r += L' ';
            space = false;
        }
        r += (wchar_t)towlower(c);
    }
    return r;
}

// Only letters and digits, lower case: for finding an app's name in another app's id ("claude" in "via claude.ai").
std::wstring DupeLetters(const std::wstring& s) {
    std::wstring r;
    for (wchar_t c : s) {
        if (iswalnum(c)) {
            r += (wchar_t)towlower(c);
        }
    }
    return r;
}

// Where the toast comes from, and its title and message as compared with its copy.
void SetDupeFields(ToastInfo& info, const std::string& payload) {
    std::vector<std::wstring> texts;
    std::wstring attribution;
    for (auto& [tag, content] : Elements(payload, "text")) {
        std::wstring text = FromUtf8(XmlUnescape(content));
        if (Attribute(tag, "placement") == "attribution") {
            attribution += L" " + text;
        } else {
            texts.push_back(text);  // empty ones too: Phone Link's lines are counted
        }
    }
    auto join = [&](size_t from) {
        std::wstring r;
        for (size_t i = from; i < texts.size(); i++) {
            r += (r.empty() ? L"" : L" ") + texts[i];
        }
        return DupeNormal(r);
    };
    if (info.aumid.rfind(kPhoneLinkPrefix, 0) == 0) {
        info.source = kPhoneLink;
        size_t marker = info.aumid.find(kPhoneAppMarker);
        if (marker == std::wstring::npos || texts.size() < 2) {
            return;  // SMS, calls, the phone's battery: never paired
        }
        info.package = info.aumid.substr(marker + wcslen(kPhoneAppMarker));
        std::wstring app = DupeNormal(texts[0]);
        info.dupTitle = DupeNormal(texts[1]);
        std::wstring suffix = L": " + app;
        if (!app.empty() && info.dupTitle.size() > suffix.size() &&
            info.dupTitle.compare(info.dupTitle.size() - suffix.size(), suffix.size(), suffix) == 0) {
            info.dupTitle.resize(info.dupTitle.size() - suffix.size());
        }
        info.dupBody = join(2);
        info.dupApp = DupeLetters(texts[0]);
    } else {
        info.source = kNative;
        info.dupTitle = texts.empty() ? std::wstring() : DupeNormal(texts[0]);
        info.dupBody = join(1);
        info.dupApp = DupeLetters(info.aumid + L" " + info.app + L" " + attribution);
    }
}

// Can it be one of a pair: a phone app's or a PC app's toast with a message, not a reminder, alarm or call.
bool DupeCandidate(const ToastInfo& info) {
    return !info.priority && !info.dupBody.empty() && info.dupArrival &&
           (info.source == kNative || (info.source == kPhoneLink && !info.package.empty()));
}

// A banner toast continuing a stored one keeps what the worker knows about it as a duplicate.
void InheritDupe(ToastInfo& to, const ToastInfo& from) {
    to.source = from.source;
    to.package = from.package;
    to.dupTitle = from.dupTitle;
    to.dupBody = from.dupBody;
    to.dupApp = from.dupApp;
    to.dupArrival = from.dupArrival;
    to.serial = from.serial;
    to.twin = from.twin;
    if (to.aumid.empty()) {
        to.aumid = from.aumid;
    }
}

// The phone's copy and the PC's of one message? 0: no, 1: the same app (the phone app's name in the PC app's id or
// "via ..."), 2: the same sender (one title in the other). The text must be the same, or cut short with an ellipsis on
// one side. A short text ("ok") proves nothing without the sender: two people can write it at once in one app.
int MessageMatch(const ToastInfo& phone, const ToastInfo& pc) {
    const std::wstring &a = phone.dupBody, &b = pc.dupBody;
    if (a.empty() || b.empty()) {
        return 0;
    }
    // As whole words: "sam" is in "sam (#general)", "ann" isn't in "anna".
    auto within = [](const std::wstring& x, const std::wstring& y) {
        if (x == y) {
            return true;
        }
        for (size_t at = y.find(x); x.size() >= 3 && at != std::wstring::npos; at = y.find(x, at + 1)) {
            size_t end = at + x.size();
            if ((at == 0 || !iswalnum(y[at - 1])) && (end == y.size() || !iswalnum(y[end]))) {
                return true;
            }
        }
        return false;
    };
    bool sender = !phone.dupTitle.empty() && !pc.dupTitle.empty() &&
                  (within(phone.dupTitle, pc.dupTitle) || within(pc.dupTitle, phone.dupTitle));
    bool app = phone.dupApp.size() >= 3 && pc.dupApp.find(phone.dupApp) != std::wstring::npos;
    if (a == b) {
        return sender ? 2 : app && a.size() >= kDupeShort ? 1 : 0;
    }
    std::wstring shorter = a.size() < b.size() ? a : b;
    const std::wstring& longer = a.size() < b.size() ? b : a;
    bool cutShort = false;
    for (const wchar_t* cut : {L"…", L"..."}) {
        size_t n = wcslen(cut);
        if (!cutShort && shorter.size() > n && shorter.compare(shorter.size() - n, n, cut) == 0) {
            shorter.resize(shorter.size() - n);
            cutShort = true;
        }
    }
    while (!shorter.empty() && shorter.back() == L' ') {
        shorter.pop_back();
    }
    if (!cutShort || shorter.size() < kDupeCut || longer.compare(0, shorter.size(), shorter) != 0) {
        return 0;
    }
    return sender ? 2 : app ? 1 : 0;
}

// Finds the other copy of a toast among those that came before it. Each toast pairs at most once.
struct DupeFinder {
    struct Recent {
        ToastInfo info;
        ULONGLONG seenAt;
    };
    std::vector<Recent> recent;  // toasts without a copy so far, for kDupeKeepMs

    // The serial of the other copy (0: none yet; the toast then waits for it). The same sender beats the same app,
    // then the closer arrival wins.
    long long Twin(const ToastInfo& info, ULONGLONG now) {
        std::erase_if(recent, [&](const Recent& e) { return now - e.seenAt > kDupeKeepMs; });
        if (!DupeCandidate(info)) {
            return 0;
        }
        auto best = recent.end();
        int bestMatch = 0;
        long long bestGap = 0;
        for (auto it = recent.begin(); it != recent.end(); ++it) {
            const ToastInfo& e = it->info;
            long long gap = std::llabs(e.dupArrival - info.dupArrival);
            if (e.source == info.source || e.serial == info.serial || gap > kDupeWindow) {
                continue;
            }
            int match = info.source == kPhoneLink ? MessageMatch(info, e) : MessageMatch(e, info);
            if (match > bestMatch || (match && match == bestMatch && gap < bestGap)) {
                best = it;
                bestMatch = match;
                bestGap = gap;
            }
        }
        if (best == recent.end()) {
            recent.push_back({info, now});
            return 0;
        }
        long long twin = best->info.serial;
        recent.erase(best);
        return twin;
    }
};

std::string Column(sqlite3_stmt* stmt, int index) {
    auto data = (const char*)g_sqlite.column_blob(stmt, index);
    int size = g_sqlite.column_bytes(stmt, index);
    return data && size > 0 ? std::string(data, size) : std::string();
}

// Toasts that arrived after lastArrival (ArrivalTime, a FILETIME). Not [Order]: it is the row id, and when an app
// removes its newest toasts (Discord does once a message is read) the next ones get the same numbers again.
// Two toasts can arrive at the very same time (two apps at once), and the second can be written a moment after the
// first was read: so toasts at lastArrival are read again, and seenAtLast holds the [Id]s already read there (fork).
// The first call (lastArrival -1) only finds where to start: older toasts came before the mod.
std::vector<ToastInfo> NewStoredToasts(long long& lastArrival, std::vector<long long>& seenAtLast) {
    std::vector<ToastInfo> result;
    bool first = lastArrival < 0;
    bool read = false;  // the read went through: only then the first call sets where reading starts
    long long from = lastArrival;
    std::string sql = first ? "SELECT ArrivalTime, Id FROM Notification WHERE ArrivalTime = "
                              "(SELECT MAX(ArrivalTime) FROM Notification)"
                            : "SELECT n.ArrivalTime, n.Id, n.Payload, h.PrimaryId FROM Notification n JOIN "
                              "NotificationHandler h ON h.RecordId = n.HandlerId WHERE n.Type = 'toast' AND "
                              "n.ArrivalTime >= " + std::to_string(from) + " ORDER BY n.ArrivalTime, n.Id";
    if (sqlite3_stmt* stmt = Prepare(sql)) {
        int rc;
        while ((rc = g_sqlite.step(stmt)) == SQLITE_ROW) {
            read = true;
            long long arrival = atoll(Column(stmt, 0).c_str());
            long long dbId = atoll(Column(stmt, 1).c_str());
            if (arrival == from && std::find(seenAtLast.begin(), seenAtLast.end(), dbId) != seenAtLast.end()) {
                continue;  // read before
            }
            if (arrival > lastArrival) {
                lastArrival = arrival;
                seenAtLast.clear();
            }
            if (arrival == lastArrival) {
                seenAtLast.push_back(dbId);
            }
            if (first) {
                continue;
            }
            std::wstring aumid = FromUtf8(Column(stmt, 3));
            if (!BannerAllowed(aumid)) {
                continue;
            }
            std::string payload = Column(stmt, 2);
            ToastInfo info = ToastFromPayload(payload, aumid);
            if (info.title.empty() && info.text.empty()) {
                continue;
            }
            info.id = L"stored#" + std::to_wstring(arrival) + L"." + std::to_wstring(dbId);
            info.arrival = arrival;
            info.dbId = dbId;
            SetDupeFields(info, payload);
            info.dupArrival = arrival;
            result.push_back(info);
        }
        read = read || (first && rc == SQLITE_DONE);  // an empty database: every toast from now on is new
        g_sqlite.finalize(stmt);
    }
    // A failed first read (database busy or missing) tries again next time; starting from 0 would make a card of
    // every toast in the database.
    if (!first || read) {
        lastArrival = std::max(lastArrival, 0LL);
    }
    return result;
}

// Which of the stored toasts the apps took back: an app removes its toast once handled in the app
// (an answered call). One query for all of them; nothing counts as gone when the database can't be read.
// A toast counts as there while a row has both its [Id] and its ArrivalTime: two toasts can share a time, and an
// [Id] might come back on a later toast (fork). Takes and returns [Id]s.
std::vector<long long> StoredToastsGone(const std::vector<std::pair<long long, long long>>& toasts) {
    if (toasts.empty()) {
        return {};
    }
    std::string sql = "SELECT Id, ArrivalTime FROM Notification WHERE Id IN (";
    for (size_t i = 0; i < toasts.size(); i++) {
        sql += (i ? "," : "") + std::to_string(toasts[i].first);
    }
    sql += ")";
    sqlite3_stmt* stmt = Prepare(sql);
    if (!stmt) {
        return {};
    }
    std::vector<long long> gone;
    for (auto& [dbId, arrival] : toasts) {
        gone.push_back(dbId);
    }
    int rc;
    while ((rc = g_sqlite.step(stmt)) == SQLITE_ROW) {
        std::pair<long long, long long> row{atoll(Column(stmt, 0).c_str()), atoll(Column(stmt, 1).c_str())};
        if (std::find(toasts.begin(), toasts.end(), row) != toasts.end()) {
            std::erase(gone, row.first);
        }
    }
    g_sqlite.finalize(stmt);
    return rc == SQLITE_DONE ? gone : std::vector<long long>();  // a read cut short (busy) proves nothing
}

// Texts as compared between the database, the banner and the notification center: without the direction marks some
// apps (Discord) put around names, and only the start of the message (the banner may cut or rewrap it). Any run of
// white space is one space: the database keeps line breaks as \r\n, the banner shows them as \n.
std::wstring Plain(const std::wstring& s) {
    std::wstring r;
    bool space = false;
    for (wchar_t c : s) {
        if (c >= 0x2066 && c <= 0x2069) {
            continue;
        }
        if (iswspace(c)) {
            space = !r.empty();
            continue;
        }
        if (space) {
            r += L' ';
            space = false;
        }
        r += c;
    }
    return r;
}

bool SameToast(const ToastInfo& info, const std::wstring& title, const std::wstring& text) {
    if (Plain(info.title) != Plain(title)) {
        return false;
    }
    std::wstring a = Plain(info.text), b = Plain(text);
    size_t n = std::min({a.size(), b.size(), (size_t)24});
    return a.compare(0, n, b, 0, n) == 0;
}

// The same title and the whole text, not only its start.
bool ExactToast(const ToastInfo& info, const std::wstring& title, const std::wstring& text) {
    return Plain(info.title) == Plain(title) && Plain(info.text) == Plain(text);
}

enum class Action { Open, Dismiss, Button, Forget };  // Forget: the toast has no card (any more)

struct Command {
    ToastInfo info;  // the card's toast: found by id on the banner, by title and text in the notification center
    Action action;
    int index = 0;      // which button
    std::wstring reply;  // typed on the card: put into the toast's reply box before the button is pressed
};

std::mutex g_mutex;
std::vector<ToastInfo> g_snapshot;  // guarded by g_mutex
std::vector<Command> g_commands;    // guarded by g_mutex

HANDLE g_stopEvent = nullptr;
HANDLE g_wakeEvent = nullptr;  // set when the banner window shows or moves, or a card is clicked
HANDLE g_workerReady = nullptr;  // set once the worker can read toasts (UI Automation works)
HANDLE g_workerThread = nullptr;
HANDLE g_uiThread = nullptr;
std::atomic<HWND> g_window{nullptr};  // created by the card thread, posted to by the worker
// Cards don't run out under the mouse (the banner's own timer doesn't see the mouse on a card): until this tick
// (GetTickCount64), set by the card thread, the worker keeps every card. Max while hovering, a short grace after.
std::atomic<ULONGLONG> g_holdUntil{0};
// Fork: while the screen is off or the PC is locked (g_away), toasts are kept back instead of getting cards nobody sees.
// Once the user is back they all show together (stacked by app, one sound) a moment later, once the monitor has lit up,
// and stay a little longer than usual. After the screen was off Windows still plays its own queue on the hidden banner,
// one toast after another: those are matched to the cards already shown, for up to kLateMatchMs.
std::atomic<bool> g_keepMissed{true};  // setting: their cards stay until the user closes them
constexpr ULONGLONG kStays = ULLONG_MAX;  // the end of such a card's time
bool g_displayOff = false;  // card thread: the screen is off (WM_POWERBROADCAST)
constexpr ULONGLONG kWakeDelayMs = 1500, kWakeExtraMs = 5000, kLateMatchMs = 30 * 60 * 1000;
constexpr GUID kDisplayState = {0x6fe69556, 0x704a, 0x47a0, {0x8f, 0x24, 0xc2, 0x8d, 0x93, 0x6f, 0xda, 0x47}};
constexpr GUID kPowerSaving = {0xe00958c0, 0xc213, 0x4ace, {0xac, 0x77, 0xfe, 0xcc, 0xed, 0x2e, 0xee, 0xa5}};  // battery saver
constexpr ULONGLONG kHoverGraceMs = 2000;
std::atomic<DWORD> g_shellPid{0};  // ShellExperienceHost, whose window events wake the worker
HWINEVENTHOOK g_eventHook = nullptr;  // owned by the card thread

////////////////////////////////////////////////////////////////////////////////
// History (fork, off by default): every toast the mod sees and what it did with it, in a SQLite file (see
// HistoryFolder), through the SQLite that ships with Windows. The worker and the card thread only queue entries; a
// thread of its own writes them in batches, so a slow or locked file never holds up a card or unloading the mod.

std::atomic<int> g_historyDays{0};         // entries are kept this long; 0: no history
std::atomic<int> g_historyOffs{0};         // how often it was turned off: what was queued before isn't written
std::atomic<bool> g_historyUsed{false};    // this is the shell's explorer, the one that sees the toasts
std::atomic<bool> g_historyBroken{false};  // no SQLite: stop queueing
std::atomic<bool> g_dupes{true};           // one card for Phone Link duplicates (the setting)

struct HistoryEntry {
    enum Kind { Add, Enrich, Outcome } kind = Add;
    long long id = 0;
    long long seenAt = 0, arrival = 0, dbId = 0, partner = 0;
    int source = kUnknown;
    bool priority = false;
    bool ifNotShown = false;  // Outcome: only while the toast is still held or waiting
    std::wstring aumid, package, app, title, body, titleNorm, bodyNorm, outcome;
};
std::mutex g_historyMutex;
std::vector<HistoryEntry> g_historyQueue;  // guarded by g_historyMutex
HANDLE g_historyEvent = nullptr;  // set when there is an entry, or the setting changed
HANDLE g_historyStop = nullptr;   // set once the other threads have ended: write what is queued and end
HANDLE g_historyThread = nullptr;
constexpr size_t kHistoryQueueMax = 5000;  // the writer is stuck: drop instead of growing without end

long long UnixMs() {
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER t{{ft.dwLowDateTime, ft.dwHighDateTime}};
    return (long long)(t.QuadPart / 10000) - 11644473600000LL;
}

// ToastInfo::serial. Unique across restarts: the start time in ms, times 1000, counting up.
long long NewSerial() {
    static std::atomic<long long> next{UnixMs() * 1000};
    return next++;
}

const wchar_t* SourceName(int source) {
    return source == kNative ? L"native" : source == kPhoneLink ? L"phone-link" : L"unknown";
}

void QueueHistory(HistoryEntry&& entry) {
    if (!entry.id || g_historyDays <= 0 || g_historyBroken || !g_historyEvent) {
        return;
    }
    {
        std::lock_guard<std::mutex> lock(g_historyMutex);
        if (g_historyDays <= 0 || g_historyQueue.size() >= kHistoryQueueMax) {
            return;
        }
        g_historyQueue.push_back(std::move(entry));
    }
    SetEvent(g_historyEvent);
}

// A toast seen for the first time. outcome: held (g_away) or waiting (for the card thread).
void HistoryAdd(const ToastInfo& info, const wchar_t* outcome) {
    HistoryEntry e;
    e.kind = HistoryEntry::Add;
    e.id = info.serial;
    e.seenAt = UnixMs();
    e.arrival = info.dupArrival;
    e.dbId = info.dbId;
    e.source = info.source;
    e.priority = info.priority;
    e.aumid = info.aumid;
    e.package = info.package;
    e.app = info.app;
    e.title = info.title;
    e.body = info.text;
    e.titleNorm = info.dupTitle;
    e.bodyNorm = info.dupBody;
    e.outcome = outcome;
    QueueHistory(std::move(e));
}

// What the database row tells about a toast first seen on the banner.
void HistoryEnrich(long long id, const ToastInfo& row) {
    HistoryEntry e;
    e.kind = HistoryEntry::Enrich;
    e.id = id;
    e.arrival = row.dupArrival;
    e.dbId = row.dbId;
    e.source = row.source;
    e.aumid = row.aumid;
    e.package = row.package;
    e.titleNorm = row.dupTitle;
    e.bodyNorm = row.dupBody;
    QueueHistory(std::move(e));
}

// What became of it: shown, muted, duplicate (its copy has the card), replaced (its card went to the PC's copy) or
// withdrawn (the app took it back before it was shown). An empty outcome only notes the other copy.
void HistoryOutcome(long long id, const wchar_t* outcome, long long partner = 0, bool ifNotShown = false) {
    HistoryEntry e;
    e.kind = HistoryEntry::Outcome;
    e.id = id;
    e.partner = partner;
    e.ifNotShown = ifNotShown;
    e.outcome = outcome;
    QueueHistory(std::move(e));
}

// Where the history goes: a folder of its own for each Windows user, which only that user, SYSTEM and administrators can
// open (the files in it inherit that). The mod's storage folder itself is open to every account and to Store apps.
// Empty when that can't be made sure of. held: the open folder; it can't be moved or replaced until that is closed.
std::wstring HistoryFolder(HANDLE& held) {
    WCHAR storage[MAX_PATH] = L"";
    if (!Wh_GetModStoragePath(storage, ARRAYSIZE(storage))) {
        return {};
    }
    CreateDirectoryW(storage, nullptr);  // usually there already
    HANDLE token = nullptr;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        return {};
    }
    alignas(TOKEN_USER) BYTE buffer[sizeof(TOKEN_USER) + SECURITY_MAX_SID_SIZE];
    DWORD size = 0;
    bool haveUser = GetTokenInformation(token, TokenUser, buffer, sizeof(buffer), &size);
    CloseHandle(token);
    PSID user = haveUser ? ((TOKEN_USER*)buffer)->User.Sid : nullptr;
    LPWSTR sidText = nullptr;
    if (!user || !ConvertSidToStringSidW(user, &sidText)) {
        return {};
    }
    std::wstring sid = sidText;
    LocalFree(sidText);
    std::wstring folder = std::wstring(storage) + L"\\history-" + sid;
    std::wstring sddl = L"O:" + sid + L"D:P(A;OICI;FA;;;" + sid + L")(A;OICI;FA;;;SY)(A;OICI;FA;;;BA)";
    PSECURITY_DESCRIPTOR wanted = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &wanted, nullptr)) {
        return {};
    }
    SECURITY_ATTRIBUTES attributes{sizeof(attributes), wanted, FALSE};
    CreateDirectoryW(folder.c_str(), &attributes);
    // Anyone can make folders in the storage folder: only a real folder that belongs to this user will do. Without
    // FILE_SHARE_DELETE, and with an access right that counts for sharing (FILE_LIST_DIRECTORY).
    bool ok = false;
    held = CreateFileW(folder.c_str(), FILE_LIST_DIRECTORY | READ_CONTROL | WRITE_DAC, FILE_SHARE_READ | FILE_SHARE_WRITE,
                       nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OPEN_REPARSE_POINT, nullptr);
    if (held != INVALID_HANDLE_VALUE) {
        BY_HANDLE_FILE_INFORMATION file{};
        PSID owner = nullptr;
        PSECURITY_DESCRIPTOR current = nullptr;
        PACL acl = nullptr;
        BOOL present = FALSE, defaulted = FALSE;
        ok = GetFileInformationByHandle(held, &file) && (file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) &&
             !(file.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) &&
             GetSecurityInfo(held, SE_FILE_OBJECT, OWNER_SECURITY_INFORMATION, &owner, nullptr, nullptr, nullptr,
                             &current) == ERROR_SUCCESS &&
             owner && EqualSid(owner, user) && GetSecurityDescriptorDacl(wanted, &present, &acl, &defaulted) &&
             SetSecurityInfo(held, SE_FILE_OBJECT, DACL_SECURITY_INFORMATION | PROTECTED_DACL_SECURITY_INFORMATION,
                             nullptr, nullptr, acl, nullptr) == ERROR_SUCCESS;
        LocalFree(current);
        if (!ok) {
            CloseHandle(held);
            held = INVALID_HANDLE_VALUE;
        }
    }
    LocalFree(wanted);
    return ok ? folder : std::wstring();
}

// The history file. Used by the history thread only.
class HistoryDb {
public:
    HistoryDb() {
        module_ = LoadLibraryExW(L"winsqlite3.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!module_) {
            return;
        }
        loaded_ = Get(open_v2, "sqlite3_open_v2") && Get(exec, "sqlite3_exec") &&
                  Get(prepare_v2, "sqlite3_prepare_v2") && Get(bind_int64, "sqlite3_bind_int64") &&
                  Get(bind_text16, "sqlite3_bind_text16") && Get(bind_null, "sqlite3_bind_null") &&
                  Get(step, "sqlite3_step") && Get(reset, "sqlite3_reset") && Get(finalize, "sqlite3_finalize") &&
                  Get(close, "sqlite3_close") && Get(busy_timeout, "sqlite3_busy_timeout") &&
                  Get(errmsg, "sqlite3_errmsg");
    }
    ~HistoryDb() {
        Close();
        if (module_) {
            FreeLibrary(module_);
        }
    }
    HistoryDb(const HistoryDb&) = delete;
    HistoryDb& operator=(const HistoryDb&) = delete;

    bool Loaded() const { return loaded_; }
    bool IsOpen() const { return db_ != nullptr; }

    bool Open() {
        std::wstring folder = HistoryFolder(folder_);
        if (folder.empty()) {
            Failed(L"no private folder for it");
            return false;
        }
        std::wstring path = folder + L"\\notification-history.db";
        constexpr int kReadWrite = 0x2, kCreate = 0x4;
        // Times: seen_at in Unix ms (when the mod saw it), arrival as the notification database's ArrivalTime
        // (FILETIME). partner: the id of the other copy of a duplicate.
        bool ok = open_v2(ToUtf8(path).c_str(), &db_, kReadWrite | kCreate, nullptr) == kOk &&
                  busy_timeout(db_, kBusyMs) == kOk &&
                  Run("PRAGMA journal_mode=WAL; PRAGMA synchronous=NORMAL; PRAGMA secure_delete=ON;"
                      "CREATE TABLE IF NOT EXISTS toasts(id INTEGER PRIMARY KEY, seen_at INTEGER NOT NULL, "
                      "arrival INTEGER, notification_id INTEGER, aumid TEXT, source TEXT, package TEXT, app TEXT, "
                      "title TEXT, body TEXT, title_norm TEXT, body_norm TEXT, priority INTEGER, outcome TEXT, "
                      "partner INTEGER);"
                      "CREATE INDEX IF NOT EXISTS toasts_seen_at ON toasts(seen_at);"
                      "CREATE VIEW IF NOT EXISTS recent AS SELECT datetime(seen_at / 1000, 'unixepoch', "
                      "'localtime') AS time, source, coalesce(package, '') AS package, app, title, body, outcome, "
                      "partner, id FROM toasts ORDER BY seen_at DESC;") &&
                  Prepare(add_,
                          "INSERT OR REPLACE INTO toasts(id, seen_at, arrival, notification_id, aumid, source, "
                          "package, app, title, body, title_norm, body_norm, priority, outcome, partner) "
                          "VALUES(?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10, ?11, ?12, ?13, ?14, ?15)") &&
                  Prepare(enrich_,
                          "UPDATE toasts SET arrival = ?2, notification_id = ?3, aumid = ?4, source = ?5, "
                          "package = ?6, title_norm = ?7, body_norm = ?8 WHERE id = ?1") &&
                  Prepare(outcome_,
                          "UPDATE toasts SET outcome = coalesce(?2, outcome), partner = coalesce(?3, partner) "
                          "WHERE id = ?1 AND (?4 = 0 OR outcome IN ('held', 'waiting'))");
        if (!ok) {
            Failed(db_ ? FromUtf8(errmsg(db_)).c_str() : L"the file can't be opened");
            Close();
            return false;
        }
        if (!announced_) {
            Wh_Log(L"History: %s", path.c_str());
        }
        announced_ = true;
        return true;
    }

    void Close() {
        for (sqlite3_stmt** stmt : {&add_, &enrich_, &outcome_}) {
            if (*stmt) {
                finalize(*stmt);
                *stmt = nullptr;
            }
        }
        if (db_) {
            close(db_);
            db_ = nullptr;
        }
        if (folder_ != INVALID_HANDLE_VALUE) {
            CloseHandle(folder_);
            folder_ = INVALID_HANDLE_VALUE;
        }
    }

    // All of the entries or none. offs: g_historyOffs when they were read from the queue.
    bool Write(const std::vector<HistoryEntry>& entries, int offs) {
        // The write lock first: when another program holds it, this fails once instead of at every entry.
        bool begun = Run("BEGIN IMMEDIATE");
        bool ok = begun;
        for (size_t i = 0; ok && i < entries.size(); i++) {
            ok = WriteOne(entries[i]);
        }
        if (ok && g_historyOffs != offs) {  // turned off while waiting for the lock
            Run("ROLLBACK");
            return true;
        }
        ok = ok && Run("COMMIT");
        if (!ok) {
            Failed(FromUtf8(errmsg(db_)).c_str());
            if (begun) {
                Run("ROLLBACK");
            }
        } else {
            failing_ = false;
        }
        return ok;
    }

    bool Prune(int days) {
        return Run(("DELETE FROM toasts WHERE seen_at < " + std::to_string(UnixMs() - days * 86400000LL)).c_str());
    }

private:
    static constexpr int kOk = 0, kDone = 101;
    static constexpr int kBusyMs = 250;  // unloading the mod can wait for this

    template <typename T>
    bool Get(T& function, const char* name) {
        *(void**)&function = (void*)GetProcAddress(module_, name);
        return function != nullptr;
    }
    bool Run(const char* sql) { return exec(db_, sql, nullptr, nullptr, nullptr) == kOk; }
    bool Prepare(sqlite3_stmt*& stmt, const char* sql) { return prepare_v2(db_, sql, -1, &stmt, nullptr) == kOk; }
    void Failed(const wchar_t* why) {
        if (!failing_) {  // it is tried again and again: say it once
            Wh_Log(L"History can't be written, trying again later: %s", why);
        }
        failing_ = true;
    }
    void Text(sqlite3_stmt* stmt, int index, const std::wstring& value) {
        if (value.empty()) {
            bind_null(stmt, index);
        } else {
            bind_text16(stmt, index, value.c_str(), (int)(value.size() * sizeof(wchar_t)),
                        (void (*)(void*))-1);  // SQLITE_TRANSIENT: copied
        }
    }
    void Number(sqlite3_stmt* stmt, int index, long long value) {
        if (value) {
            bind_int64(stmt, index, value);
        } else {
            bind_null(stmt, index);
        }
    }
    bool WriteOne(const HistoryEntry& e) {
        sqlite3_stmt* stmt = e.kind == HistoryEntry::Add ? add_ : e.kind == HistoryEntry::Enrich ? enrich_ : outcome_;
        bind_int64(stmt, 1, e.id);
        if (e.kind == HistoryEntry::Add) {
            bind_int64(stmt, 2, e.seenAt);
            Number(stmt, 3, e.arrival);
            Number(stmt, 4, e.dbId);
            Text(stmt, 5, e.aumid);
            Text(stmt, 6, SourceName(e.source));
            Text(stmt, 7, e.package);
            Text(stmt, 8, e.app);
            Text(stmt, 9, e.title);
            Text(stmt, 10, e.body);
            Text(stmt, 11, e.titleNorm);
            Text(stmt, 12, e.bodyNorm);
            bind_int64(stmt, 13, e.priority ? 1 : 0);
            Text(stmt, 14, e.outcome);
            Number(stmt, 15, e.partner);
        } else if (e.kind == HistoryEntry::Enrich) {
            Number(stmt, 2, e.arrival);
            Number(stmt, 3, e.dbId);
            Text(stmt, 4, e.aumid);
            Text(stmt, 5, SourceName(e.source));
            Text(stmt, 6, e.package);
            Text(stmt, 7, e.titleNorm);
            Text(stmt, 8, e.bodyNorm);
        } else {
            Text(stmt, 2, e.outcome);
            Number(stmt, 3, e.partner);
            bind_int64(stmt, 4, e.ifNotShown ? 1 : 0);
        }
        bool ok = step(stmt) == kDone;
        reset(stmt);
        return ok;
    }

    HMODULE module_ = nullptr;
    bool loaded_ = false, failing_ = false, announced_ = false;
    HANDLE folder_ = INVALID_HANDLE_VALUE;  // see HistoryFolder
    sqlite3* db_ = nullptr;
    sqlite3_stmt *add_ = nullptr, *enrich_ = nullptr, *outcome_ = nullptr;

    int (*open_v2)(const char*, sqlite3**, int, const char*) = nullptr;
    int (*exec)(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**) = nullptr;
    int (*prepare_v2)(sqlite3*, const char*, int, sqlite3_stmt**, const char**) = nullptr;
    int (*bind_int64)(sqlite3_stmt*, int, long long) = nullptr;
    int (*bind_text16)(sqlite3_stmt*, int, const void*, int, void (*)(void*)) = nullptr;
    int (*bind_null)(sqlite3_stmt*, int) = nullptr;
    int (*step)(sqlite3_stmt*) = nullptr;
    int (*reset)(sqlite3_stmt*) = nullptr;
    int (*finalize)(sqlite3_stmt*) = nullptr;
    int (*close)(sqlite3*) = nullptr;
    int (*busy_timeout)(sqlite3*, int) = nullptr;
    const char* (*errmsg)(sqlite3*) = nullptr;
};

// Read on its own, not with the card window's settings: turning the history off must work without a card window too.
void LoadHistorySetting() {
    int days = std::clamp(Wh_GetIntSetting(L"history.days"), 0, 3650);
    if (days <= 0) {
        std::lock_guard<std::mutex> lock(g_historyMutex);
        g_historyOffs++;
        g_historyQueue.clear();
        g_historyDays = 0;
    } else {
        g_historyDays = days;
    }
    if (g_historyEvent) {
        SetEvent(g_historyEvent);  // turned on: open the file; turned off: close it
    }
}

DWORD WINAPI HistoryThread(LPVOID) {
    HistoryDb db;
    if (!db.Loaded()) {
        g_historyBroken = true;
        std::lock_guard<std::mutex> lock(g_historyMutex);
        g_historyQueue.clear();
        return 0;
    }
    constexpr ULONGLONG kRetryMs = 5000, kPruneMs = 60 * 60 * 1000;
    std::vector<HistoryEntry> batch;           // read from the queue, not written yet
    ULONGLONG retryAt = 0, pruneAt = 0;        // after a failure; the next removal of old entries
    int offs = g_historyOffs;                  // as of the entries in batch
    HANDLE waits[] = {g_historyStop, g_historyEvent};
    for (bool stopping = false; !stopping;) {
        ULONGLONG now = GetTickCount64(), next = std::max(retryAt, batch.empty() ? pruneAt : 0);
        DWORD wait = g_historyDays <= 0 || !g_historyUsed ? INFINITE : next > now ? (DWORD)(next - now) : 0;
        stopping = WaitForMultipleObjects(2, waits, FALSE, wait) == WAIT_OBJECT_0;
        {
            std::lock_guard<std::mutex> lock(g_historyMutex);
            if (offs != g_historyOffs) {
                offs = g_historyOffs;
                batch.clear();
            }
            batch.insert(batch.end(), std::make_move_iterator(g_historyQueue.begin()),
                         std::make_move_iterator(g_historyQueue.end()));
            g_historyQueue.clear();
        }
        int days = g_historyUsed ? g_historyDays.load() : 0;
        if (days <= 0) {
            // Off, or just turned off: nothing more is written, and the file is free to be deleted.
            batch.clear();
            db.Close();
            retryAt = pruneAt = 0;
            continue;
        }
        if (batch.size() > kHistoryQueueMax) {
            batch.erase(batch.begin(), batch.end() - kHistoryQueueMax);
        }
        now = GetTickCount64();
        if (stopping ? batch.empty() : now < retryAt) {
            continue;
        }
        if ((!db.IsOpen() && !db.Open()) || (!batch.empty() && !db.Write(batch, offs))) {
            db.Close();  // a fresh start the next time
            retryAt = now + kRetryMs;
            continue;
        }
        batch.clear();
        retryAt = 0;
        if (now >= pruneAt && !stopping) {
            pruneAt = now + (db.Prune(days) ? kPruneMs : kRetryMs);
        }
    }
    return 0;
}

constexpr UINT WM_APP_SNAPSHOT = WM_APP + 1;
constexpr UINT WM_APP_SETTINGS = WM_APP + 2;
constexpr UINT WM_APP_REHOOK = WM_APP + 3;  // ShellExperienceHost restarted: watch the new process
constexpr UINT WM_APP_GLASS = WM_APP + 5;   // the lens lost its picture of the screen
constexpr UINT WM_APP_CENTER = WM_APP + 4;  // wParam 1: the mod opens the notification center (keep it off the screen)
// While a banner or a stored toast's card is up, the worker passes every kBannerMs (removed toasts, new stored ones,
// cards running out). Showing, hiding and resizing the banner wake the worker at once through window events. With
// nothing up it sleeps and only checks every kIdleMs in case something was missed.
constexpr DWORD kBannerMs = 500, kIdleMs = 2000;

// The banner window: the persistent one (any size) or only while it shows a toast.
HWND FindBanner(bool showing) {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(HWND_DESKTOP, hwnd, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        if (!IsBannerWindow(hwnd)) {
            continue;
        }
        if (!showing) {
            return hwnd;
        }
        if (!IsWindowVisible(hwnd)) {
            continue;
        }
        // At rest the window shrinks to a sliver; a real banner is at least ~80 px tall.
        RECT rc;
        UINT dpi = GetDpiForWindow(hwnd);
        if (GetWindowRect(hwnd, &rc) && rc.bottom - rc.top >= MulDiv(80, dpi ? dpi : 96, 96)) {
            return hwnd;
        }
    }
    return nullptr;
}

HWND FindVisibleBanner() {
    return FindBanner(true);
}

DWORD BannerProcess() {
    DWORD pid = 0;
    if (HWND banner = FindBanner(false)) {
        GetWindowThreadProcessId(banner, &pid);
    }
    return pid;
}

void CALLBACK WinEventProc(HWINEVENTHOOK, DWORD, HWND hwnd, LONG idObject, LONG, DWORD, DWORD) {
    if (idObject == OBJID_WINDOW && hwnd && IsBannerWindow(hwnd)) {
        SetEvent(g_wakeEvent);
    }
}

// Window shown, hidden or moved/resized in ShellExperienceHost (the banner grows from a sliver when a toast comes).
HWINEVENTHOOK HookBannerEvents() {
    DWORD pid = BannerProcess();
    g_shellPid = pid;
    if (!pid) {
        return nullptr;  // not running yet: the worker's idle check hooks it later
    }
    return SetWinEventHook(EVENT_OBJECT_SHOW, EVENT_OBJECT_LOCATIONCHANGE, nullptr, WinEventProc, pid, 0,
                           WINEVENT_OUTOFCONTEXT);
}

bool Stopping() {
    return WaitForSingleObject(g_stopEvent, 0) == WAIT_OBJECT_0;
}

// The cards belong to the shell's explorer, the one that owns the desktop window. Others (folder windows in their
// own process, "Launch folder windows in a separate process") come and go, so they don't draw. At logon the
// desktop window may not exist yet. False: another process is the shell, or the mod is unloading.
bool IsShellProcess() {
    for (;;) {
        if (HWND shell = GetShellWindow()) {
            DWORD pid = 0;
            GetWindowThreadProcessId(shell, &pid);
            return pid == GetCurrentProcessId();
        }
        if (WaitForSingleObject(g_stopEvent, 500) == WAIT_OBJECT_0) {
            return false;
        }
    }
}

template <typename T>
struct Com {
    T* p = nullptr;
    Com() = default;
    Com(const Com&) = delete;
    Com& operator=(const Com&) = delete;
    ~Com() {
        if (p) {
            p->Release();
        }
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

std::wstring RuntimeId(IUIAutomationElement* element) {
    SAFEARRAY* array = nullptr;
    std::wstring id;
    if (SUCCEEDED(element->GetRuntimeId(&array)) && array) {
        LONG lo = 0, hi = -1;
        SafeArrayGetLBound(array, 1, &lo);
        SafeArrayGetUBound(array, 1, &hi);
        for (LONG i = lo; i <= hi; i++) {
            int value = 0;
            SafeArrayGetElement(array, &i, &value);
            id += std::to_wstring(value) + L".";
        }
        SafeArrayDestroy(array);
    }
    return id;
}

void NewIdCondition(IUIAutomation* uia, const wchar_t* automationId, Com<IUIAutomationCondition>& condition) {
    VARIANT v{};
    v.vt = VT_BSTR;
    v.bstrVal = SysAllocString(automationId);
    uia->CreatePropertyCondition(UIA_AutomationIdPropertyId, v, condition.put());
    VariantClear(&v);
}

std::wstring ChildName(IUIAutomationElement* toast, IUIAutomationCondition* condition) {
    Com<IUIAutomationElement> child;
    std::wstring result;
    if (condition && SUCCEEDED(toast->FindFirst(TreeScope_Descendants, condition, child.put())) && child) {
        BSTR name = nullptr;
        if (SUCCEEDED(child->get_CurrentName(&name)) && name) {
            result = name;
            SysFreeString(name);
        }
    }
    return result;
}


void InvokeElement(IUIAutomationElement* element) {
    Com<IUIAutomationInvokePattern> invoke;
    if (SUCCEEDED(element->GetCurrentPatternAs(UIA_InvokePatternId, __uuidof(IUIAutomationInvokePattern),
                                               reinterpret_cast<void**>(invoke.put()))) &&
        invoke) {
        invoke->Invoke();
    }
}

////////////////////////////////////////////////////////////////////////////////
// Notification center: a toast still waiting in the banner's queue has no banner to click, but it is already in the
// notification center, with the same buttons and reply box. The mod opens the center off the screen (Win+N; the
// ShellExperienceHost copy moves it away, see SetWindowPos_Hook), acts there and closes it.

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

// The center takes the foreground while it is open.
HWND ForegroundCenter() {
    HWND hwnd = GetForegroundWindow();
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    return hwnd && IsCoreWindowClass(hwnd) && !IsBannerTitle(hwnd) && ProcessIsShellExperienceHost(pid) ? hwnd
                                                                                                         : nullptr;
}

// Windows keeps the center where it last was and doesn't place it again when it opens, so the mod moves it back after
// using it. Where it belongs: its last on-screen spot, or the right edge of the taskbar's monitor.
int g_centerX = INT_MIN;

int CenterHomeX(HWND hwnd) {
    if (g_centerX != INT_MIN) {
        return g_centerX;
    }
    RECT rc{};
    GetWindowRect(hwnd, &rc);
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfo(MonitorFromWindow(FindWindowW(L"Shell_TrayWnd", nullptr), MONITOR_DEFAULTTOPRIMARY), &mi);
    return mi.rcWork.right - (rc.right - rc.left);
}

// Puts the center back on the screen if it was left off it (also at load, after a crash or an old version).
void RestoreCenter(HWND hwnd) {
    RECT rc;
    if (hwnd && GetWindowRect(hwnd, &rc) && rc.left >= OffscreenX() - 200) {
        // Async: a hung ShellExperienceHost must not block the worker (and with it the mod's unload).
        SetWindowPos(hwnd, nullptr, CenterHomeX(hwnd), rc.top, 0, 0,
                     SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
    }
}

// At load: a center left off the screen (Explorer crashed while the mod used it) goes back.
void RestoreLostCenter(DWORD shellPid) {
    HWND hwnd = nullptr;
    while ((hwnd = FindWindowExW(HWND_DESKTOP, hwnd, L"Windows.UI.Core.CoreWindow", nullptr)) != nullptr) {
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (pid == shellPid && !IsBannerTitle(hwnd)) {
            RestoreCenter(hwnd);
        }
    }
}

HWND OpenCenter() {
    if (HWND hwnd = ForegroundCenter()) {
        return hwnd;
    }
    SetCenterHidden(true);
    PressKeys({VK_LWIN, 'N'});
    for (int i = 0; i < 75 && !Stopping(); i++) {
        if (HWND hwnd = ForegroundCenter()) {
            RECT rc;
            if (GetWindowRect(hwnd, &rc) && rc.left < OffscreenX() - 200) {
                g_centerX = rc.left;
                SetWindowPos(hwnd, nullptr, OffscreenX(), rc.top, 0, 0,
                             SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_ASYNCWINDOWPOS);
            }
            return hwnd;
        }
        Sleep(20);
    }
    Wh_Log(L"The notification center didn't open");
    SetCenterHidden(false);
    RestoreLostCenter(BannerProcess());  // the hook may have moved it off the screen meanwhile
    return nullptr;
}

void CloseCenter(HWND hwnd) {
    // Opening an item closes the center by itself (and the app takes the foreground): Esc only for a center that is
    // still open after that, so it never reaches the app.
    for (int i = 0; i < 25 && ForegroundCenter() == hwnd; i++) {
        Sleep(20);
    }
    if (ForegroundCenter() == hwnd) {
        PressKeys({VK_ESCAPE});
        Sleep(300);  // closing animation, still off the screen
    }
    SetCenterHidden(false);
    RestoreCenter(hwnd);
}

DWORD WINAPI WorkerThread(LPVOID) {
    if (!IsShellProcess() || FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        return 0;
    }
    {
        Com<IUIAutomation> uia;
        if (FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr, CLSCTX_INPROC_SERVER, __uuidof(IUIAutomation),
                                    reinterpret_cast<void**>(uia.put())))) {
            Wh_Log(L"UI Automation unavailable");
            CoUninitialize();
            return 0;
        }
        // The banner's process can stall; without limits a call could hang and block unloading the mod.
        {
            Com<IUIAutomation2> uia2;
            if (SUCCEEDED(uia->QueryInterface(__uuidof(IUIAutomation2), reinterpret_cast<void**>(uia2.put())))) {
                uia2->put_ConnectionTimeout(1000);
                uia2->put_TransactionTimeout(1000);
            }
        }
        // Only now the card window may come (and with it the banner hiding): without a reader, banners stay.
        SetEvent(g_workerReady);
        g_historyUsed = true;
        if (g_historyEvent) {
            SetEvent(g_historyEvent);
        }
        auto classCondition = [&](const wchar_t* className, Com<IUIAutomationCondition>& condition) {
            VARIANT v{};
            v.vt = VT_BSTR;
            v.bstrVal = SysAllocString(className);
            uia->CreatePropertyCondition(UIA_ClassNamePropertyId, v, condition.put());
            VariantClear(&v);
        };
        Com<IUIAutomationCondition> toastCondition;
        classCondition(L"FlexibleToastView", toastCondition);
        // The notification center: a list item per toast under a header per app.
        Com<IUIAutomationCondition> itemCondition;
        classCondition(L"ListViewItem", itemCondition);
        Com<IUIAutomationCondition> headerCondition;
        classCondition(L"ListViewHeaderItem", headerCondition);
        Com<IUIAutomationCondition> contentCondition;
        NewIdCondition(uia.p, L"Content", contentCondition);
        Com<IUIAutomationCondition> moreCondition;
        NewIdCondition(uia.p, L"SeeMoreLessButton", moreCondition);
        Com<IUIAutomationCondition> expandCondition;
        NewIdCondition(uia.p, L"ExpandButton", expandCondition);
        Com<IUIAutomationCondition> senderCondition;
        NewIdCondition(uia.p, L"SenderName", senderCondition);
        Com<IUIAutomationCondition> titleCondition;
        NewIdCondition(uia.p, L"Title", titleCondition);
        Com<IUIAutomationCondition> textCondition;
        NewIdCondition(uia.p, L"MessageText", textCondition);
        Com<IUIAutomationCondition> dismissCondition;
        NewIdCondition(uia.p, L"DismissButton", dismissCondition);
        Com<IUIAutomationCondition> verbCondition;
        NewIdCondition(uia.p, L"VerbButton", verbCondition);
        Com<IUIAutomationCondition> editCondition;
        NewIdCondition(uia.p, L"Edit", editCondition);

        // Toasts on the banner. The element is needed to click, dismiss or type; runtimeId only saves re-reading
        // the texts while it stays the same.
        struct Known {
            ToastInfo info;
            std::wstring runtimeId;
            IUIAutomationElement* element;
            bool hidden = false;  // its stored card already came and went: the banner shows it late, no second card
            ULONGLONG until = 0;  // a stored toast's card time, kept when the banner takes it over (0: banner's time)
            bool locked = false;  // on the lock screen's banner, maybe without its text: no card, its row is kept back
        };
        std::vector<Known> known;
        std::vector<ToastInfo> lastSent;

        // Toasts from the database that the banner hasn't shown yet. Their cards last as long as a banner would;
        // a toast the banner shows meanwhile continues the card and lives on with the banner.
        struct Pending {
            ToastInfo info;
            ULONGLONG until;
            bool held = false;  // it came while the user was away (g_away): no card until they are back
        };
        std::vector<Pending> pending;
        bool wasOff = false;
        ULONGLONG releaseAt = 0;  // when the held toasts show, shortly after the user is back
        // Cards are up (or about to be): while the user is away nothing shows, so the worker idles.
        // Cards that stay only need to go when the app takes its toast back, which can wait for the next idle pass.
        auto active = [&] {
            return !g_away && std::any_of(pending.begin(), pending.end(), [](const Pending& p) { return p.until != kStays; });
        };
        std::vector<std::pair<ToastInfo, ULONGLONG>> expired;  // card gone, banner not seen yet (and when)
        long long lastArrival = -1;
        std::vector<long long> seenAtLast;  // [Id]s already read at lastArrival (see NewStoredToasts)

        // Phone Link duplicates (fork). The worker only finds out which toasts are copies of one message; the card
        // thread, which knows what has shown, decides which copy gets the card (see PairCards).
        DupeFinder dupes;
        auto setTwin = [&](long long serial, long long twin) {
            auto set = [&](ToastInfo& info) {
                if (info.serial == serial) {
                    info.twin = twin;
                }
            };
            for (auto& p : pending) {
                set(p.info);
            }
            for (auto& k : known) {
                set(k.info);
            }
            for (auto& e : expired) {
                set(e.first);
            }
            HistoryOutcome(serial, L"", twin);
        };
        auto pairDuplicate = [&](const ToastInfo& info, ULONGLONG now) {
            long long serial = info.serial;
            if (long long twin = g_dupes ? dupes.Twin(info, now) : 0) {
                setTwin(serial, twin);
                setTwin(twin, serial);
                Wh_Log(L"Duplicate found: Phone Link and an app on this PC");
            }
        };
        NewStoredToasts(lastArrival, seenAtLast);
        ULONGLONG lastDbRead = GetTickCount64();
        auto cardMs = [] {
            UINT seconds = 5;
            SystemParametersInfoW(SPI_GETMESSAGEDURATION, 0, &seconds, 0);
            return (ULONGLONG)seconds * 1000 + 1500;
        };
        // The database changes when a toast comes: that wakes the worker at once.
        HANDLE dbChange = FindFirstChangeNotificationW(NotificationFolder().c_str(), FALSE,
                                                       FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_SIZE);
        auto findChildren = [](IUIAutomationElement* toast, IUIAutomationCondition* condition) {
            std::vector<IUIAutomationElement*> result;
            Com<IUIAutomationElementArray> array;
            if (condition && SUCCEEDED(toast->FindAll(TreeScope_Descendants, condition, array.put())) && array) {
                int count = 0;
                array->get_Length(&count);
                for (int i = 0; i < count; i++) {
                    IUIAutomationElement* element = nullptr;
                    if (SUCCEEDED(array->GetElement(i, &element)) && element) {
                        result.push_back(element);
                    }
                }
            }
            return result;
        };
        auto release = [](std::vector<IUIAutomationElement*>& elements) {
            for (auto element : elements) {
                element->Release();
            }
        };

        // The toast's item in the open notification center (AddRef'd), or nullptr.
        auto centerItem = [&](IUIAutomationElement* root, const ToastInfo& info) {
            IUIAutomationElement* found = nullptr;
            auto items = findChildren(root, itemCondition.p);
            for (auto item : items) {
                if (!found && SameToast(info, ChildName(item, titleCondition.p), ChildName(item, contentCondition.p))) {
                    found = item;
                    found->AddRef();
                }
            }
            release(items);
            return found;
        };
        // Older toasts of an app are folded under its newest one ("Notifications (+3)").
        auto unfold = [&](IUIAutomationElement* root, const std::wstring& app) {
            auto headers = findChildren(root, headerCondition.p);
            for (auto header : headers) {
                if (Plain(ChildName(header, titleCondition.p)) == Plain(app)) {
                    auto more = findChildren(header, moreCondition.p);
                    for (auto button : more) {
                        InvokeElement(button);
                    }
                    release(more);
                }
            }
            release(headers);
        };
        // Presses a button of a toast (banner or notification center), first putting the reply typed on the card
        // into the toast's reply box.
        auto pressButton = [&](IUIAutomationElement* toast, const Command& command) {
            if (!command.reply.empty()) {
                auto edits = findChildren(toast, editCondition.p);
                Com<IUIAutomationValuePattern> value;
                bool filled = false;
                if (!edits.empty() &&
                    SUCCEEDED(edits[0]->GetCurrentPatternAs(UIA_ValuePatternId, __uuidof(IUIAutomationValuePattern),
                                                            reinterpret_cast<void**>(value.put()))) &&
                    value) {
                    BSTR text = SysAllocString(command.reply.c_str());
                    value->SetValue(text);
                    SysFreeString(text);
                    BSTR now = nullptr;
                    filled = SUCCEEDED(value->get_CurrentValue(&now)) && now && command.reply == now;
                    SysFreeString(now);
                }
                Wh_Log(L"Reply %s", filled ? L"put into the toast's reply box" : L"NOT put into the reply box");
                release(edits);
            }
            auto buttons = findChildren(toast, verbCondition.p);
            bool done = command.index < (int)buttons.size();
            if (done) {
                InvokeElement(buttons[command.index]);
            }
            release(buttons);
            return done;
        };
        // Does the card's action in the notification center. False if the toast wasn't found there.
        auto centerCommand = [&](const ToastInfo& info, const Command& command) {
            HWND hwnd = OpenCenter();
            if (!hwnd) {
                return false;
            }
            bool done = false;
            Com<IUIAutomationElement> root;
            if (SUCCEEDED(uia->ElementFromHandle(hwnd, root.put())) && root) {
                IUIAutomationElement* item = nullptr;
                // The list fills in a moment after opening.
                for (int attempt = 0; attempt < 8 && !item && !Stopping(); attempt++) {
                    if (attempt) {
                        Sleep(150);
                    }
                    if (attempt == 3) {
                        unfold(root.p, info.app);
                        Sleep(250);
                    }
                    item = centerItem(root.p, info);
                }
                if (item && command.action == Action::Open) {
                    InvokeElement(item);
                    done = true;
                } else if (item && command.action == Action::Dismiss) {
                    auto targets = findChildren(item, dismissCondition.p);
                    if (!targets.empty()) {
                        InvokeElement(targets[0]);
                        done = true;
                    }
                    release(targets);
                } else if (item) {
                    // Buttons and the reply box show only when the item is expanded, which builds it anew.
                    auto verbs = findChildren(item, verbCondition.p);
                    if (verbs.empty()) {
                        auto expand = findChildren(item, expandCondition.p);
                        if (!expand.empty()) {
                            InvokeElement(expand[0]);
                            Sleep(300);
                            if (IUIAutomationElement* fresh = centerItem(root.p, info)) {
                                item->Release();
                                item = fresh;
                            }
                        }
                        release(expand);
                    }
                    release(verbs);
                    done = pressButton(item, command);
                }
                if (item) {
                    item->Release();
                }
            }
            Wh_Log(L"Center %s %d: %s", done ? L"did" : L"didn't find", (int)command.action, info.title.c_str());
            CloseCenter(hwnd);
            return done;
        };

        bool busy = true;  // a banner was up on the last pass (or this is the first pass)
        bool centerChecked = false;
        HANDLE waits[] = {g_stopEvent, g_wakeEvent, dbChange};
        DWORD waitCount = dbChange != INVALID_HANDLE_VALUE ? 3 : 2;
        DWORD woke;
        while ((woke = WaitForMultipleObjects(waitCount, waits, FALSE,
                                              busy || active() ? kBannerMs : kIdleMs)) != WAIT_OBJECT_0) {
            if (woke == WAIT_OBJECT_0 + 2) {
                FindNextChangeNotification(dbChange);
            }
            if (!centerChecked && g_shellPid) {
                RestoreLostCenter(g_shellPid);
                centerChecked = true;
            }
            if (!busy) {
                // ShellExperienceHost restarts (or starts late): its window events need a new hook.
                DWORD pid = BannerProcess();
                HWND window = g_window;
                if (pid && pid != g_shellPid && window) {
                    PostMessage(window, WM_APP_REHOOK, 0, 0);
                }
            }
            std::vector<Command> commands;
            {
                std::lock_guard<std::mutex> lock(g_mutex);
                commands.swap(g_commands);
            }
            for (auto& command : commands) {
                if (Stopping()) {
                    break;
                }
                const std::wstring& id = command.info.id;
                auto onBanner = std::find_if(known.begin(), known.end(), [&](const Known& k) { return k.info.id == id; });
                if (onBanner != known.end()) {
                    onBanner->until = 0;  // handled: its card goes with the banner
                    if (command.action == Action::Forget) {
                        // nothing to do on the banner
                    } else if (command.action == Action::Button) {
                        pressButton(onBanner->element, command);
                    } else if (command.action == Action::Dismiss) {
                        auto targets = findChildren(onBanner->element, dismissCondition.p);
                        if (!targets.empty()) {
                            InvokeElement(targets[0]);
                        }
                        release(targets);
                    } else {
                        InvokeElement(onBanner->element);
                    }
                } else if (command.action != Action::Dismiss && command.action != Action::Forget) {
                    // Not on the banner (still queued, or the banner already let it go): through the notification
                    // center. × only closes the card, the toast stays there (as for banner toasts).
                    centerCommand(command.info, command);
                }
                auto waiting = std::find_if(pending.begin(), pending.end(),
                                            [&](const Pending& p) { return p.info.id == id; });
                if (waiting != pending.end()) {
                    expired.push_back({waiting->info, GetTickCount64()});
                    pending.erase(waiting);
                }
            }

            // New stored toasts (the same pass reads the banner after this, so a toast shown at once is matched).
            // The folder change notification comes late or not at all for the database's writes, so it is read on
            // every pass while toasts are on the screen (every kBannerMs), and otherwise when something woke the
            // worker (a banner showing, the folder changing) or every kIdleMs.
            ULONGLONG now = GetTickCount64();
            std::vector<ToastInfo> stored;
            if (woke != WAIT_TIMEOUT || busy || active() || now - lastDbRead >= kIdleMs) {
                stored = NewStoredToasts(lastArrival, seenAtLast);
                lastDbRead = now;
            }
            for (auto& info : stored) {
                // A banner toast that has its row already is another toast, unless the app sent the very same again.
                auto onBanner = std::find_if(known.begin(), known.end(), [&](const Known& k) {
                    if (k.locked) {
                        return false;
                    }
                    if (ExactToast(info, k.info.title, k.info.text)) {
                        return !k.info.dupArrival || k.info.aumid == info.aumid;
                    }
                    // Only alike at the start: not when another new row is the exact one.
                    return !k.info.dupArrival && SameToast(info, k.info.title, k.info.text) &&
                           std::none_of(stored.begin(), stored.end(), [&](const ToastInfo& other) {
                               return ExactToast(other, k.info.title, k.info.text);
                           });
                });
                bool shown = onBanner != known.end();
                bool off = g_away;
                Wh_Log(L"Stored toast %s: %s (%zu chars)%s", info.app.c_str(), info.title.c_str(), info.text.size(),
                       shown ? L" (already on the banner)" : off ? L" (away: kept back)" : L"");
                if (shown) {
                    // The banner came first: its toast learns where it comes from (fork).
                    ToastInfo& k = onBanner->info;
                    if (!k.dupArrival) {
                        k.source = info.source;
                        k.package = info.package;
                        k.dupTitle = info.dupTitle;
                        k.dupBody = info.dupBody;
                        k.dupApp = info.dupApp;
                        k.dupArrival = info.dupArrival;
                        if (k.aumid.empty()) {
                            k.aumid = info.aumid;
                        }
                        HistoryEnrich(k.serial, info);
                        pairDuplicate(k, now);
                    }
                } else {
                    info.serial = NewSerial();
                    pending.push_back({info, off ? 0 : now + cardMs(), off});
                    HistoryAdd(info, off ? L"held" : L"waiting");
                    pairDuplicate(info, now);
                }
            }
            bool off = g_away;
            if (off) {
                wasOff = true;
            } else if (wasOff) {
                wasOff = false;
                releaseAt = now + kWakeDelayMs;
            }
            bool showHeld = !off && now >= releaseAt;
            int released = 0;
            std::vector<std::pair<long long, long long>> storedIds;
            for (auto& p : pending) {
                if (p.info.dbId) {
                    storedIds.push_back({p.info.dbId, p.info.arrival});
                }
            }
            std::vector<long long> taken = StoredToastsGone(storedIds);
            for (auto it = pending.begin(); it != pending.end();) {
                // The app took its toast back (a call answered or declined in the app, a message read): no card.
                if (it->info.dbId && std::find(taken.begin(), taken.end(), it->info.dbId) != taken.end()) {
                    Wh_Log(L"Stored toast removed by the app: %s", it->info.title.c_str());
                    HistoryOutcome(it->info.serial, L"withdrawn", 0, true);
                    it = pending.erase(it);
                    continue;
                }
                if (it->held) {
                    if (showHeld) {
                        it->held = false;
                        it->info.late = true;
                        it->info.stays = g_keepMissed && !it->info.priority;  // those wait for the user anyway
                        it->until = it->info.stays ? kStays : now + cardMs() + kWakeExtraMs;
                        released++;
                    }
                    ++it;
                    continue;
                }
                // Priority toasts (reminders, calls) wait for the banner, which keeps them until handled.
                if (now < it->until || now < g_holdUntil || (it->info.priority && now < it->until + 10 * 60 * 1000)) {
                    ++it;
                    continue;
                }
                expired.push_back({it->info, now});
                it = pending.erase(it);
            }
            if (released) {
                Wh_Log(L"Back: %d kept toasts shown together", released);
            }
            // Windows plays a long queue for minutes after the screen came on.
            std::erase_if(expired, [&](const auto& e) {
                return now - e.second > (e.first.late ? kLateMatchMs : 2 * 60 * 1000);
            });

            std::vector<Known> current;
            HWND banner = FindVisibleBanner();
            busy = banner != nullptr;
            if (banner) {
                Com<IUIAutomationElement> root;
                Com<IUIAutomationElementArray> toasts;
                if (SUCCEEDED(uia->ElementFromHandle(banner, root.put())) && root &&
                    SUCCEEDED(root->FindAll(TreeScope_Descendants, toastCondition.p, toasts.put())) && toasts) {
                    int count = 0;
                    toasts->get_Length(&count);
                    // Each UIA call can take up to its timeout when the banner's process hangs, so unloading
                    // the mod doesn't wait for the whole pass.
                    for (int i = 0; i < count && !Stopping(); i++) {
                        IUIAutomationElement* element = nullptr;
                        if (FAILED(toasts->GetElement(i, &element)) || !element) {
                            continue;
                        }
                        std::wstring runtimeId = RuntimeId(element);
                        auto same = std::find_if(known.begin(), known.end(),
                                                 [&](const Known& k) { return k.runtimeId == runtimeId; });
                        ToastInfo info;
                        // An app can update a toast in place (Discord does for messages sent in a row): the
                        // element and its runtimeId stay, only the texts change, so they are compared every pass.
                        std::wstring title = ChildName(element, titleCondition.p);
                        std::wstring text = ChildName(element, textCondition.p);
                        bool hidden = false;
                        ULONGLONG until = 0;
                        // After the unlock it is matched again: the banner may show its text now.
                        bool locked = same != known.end() && same->locked;
                        if (same != known.end() && same->info.title == title && same->info.text == text &&
                            (!locked || g_locked)) {
                            info = same->info;
                            hidden = same->hidden;
                            until = same->until;
                        } else {
                            locked = locked || (g_away && g_locked);
                            info.app = same != known.end() ? same->info.app : ChildName(element, senderCondition.p);
                            info.title = title;
                            info.text = text;
                            if (Stopping()) {
                                element->Release();  // a new toast takes many UIA calls; don't make unloading wait
                                break;
                            }
                            std::wstring key = info.app + L"\n" + info.title + L"\n" + info.text + L"#";
                            int n = (int)std::count_if(current.begin(), current.end(), [&](const Known& k) {
                                return k.info.id.rfind(key, 0) == 0;
                            });
                            info.id = key + std::to_wstring(n);
                            // A stored toast reaching the banner: the card it already has goes on (or, if that card
                            // is gone, none comes back).
                            std::wstring image;
                            bool imageIsIcon = false;
                            bool continues = false;  // it takes over the card of a waiting toast
                            // The whole text first: two messages can start alike.
                            auto waiting = std::find_if(pending.begin(), pending.end(), [&](const Pending& p) {
                                return ExactToast(p.info, title, text);
                            });
                            auto gone = std::find_if(expired.begin(), expired.end(), [&](const auto& e) {
                                return ExactToast(e.first, title, text);
                            });
                            if (waiting == pending.end() && gone == expired.end()) {
                                waiting = std::find_if(pending.begin(), pending.end(), [&](const Pending& p) {
                                    return SameToast(p.info, title, text);
                                });
                                gone = std::find_if(expired.begin(), expired.end(), [&](const auto& e) {
                                    return SameToast(e.first, title, text);
                                });
                            }
                            if (waiting != pending.end() && waiting->held) {
                                // The banner shows it while the user is away: no card now, it waits with the others.
                                info.id = waiting->info.id;
                                info.arrival = waiting->info.arrival;
                                info.dbId = waiting->info.dbId;
                                InheritDupe(info, waiting->info);
                                hidden = true;
                            } else if (waiting != pending.end()) {
                                continues = true;
                                info.id = waiting->info.id;
                                info.arrival = waiting->info.arrival;
                                info.dbId = waiting->info.dbId;
                                image = waiting->info.image;
                                imageIsIcon = waiting->info.imageIsIcon;
                                info.aumid = waiting->info.aumid;
                                info.silent = waiting->info.silent;
                                info.sound = waiting->info.sound;
                                info.appSound = waiting->info.appSound;
                                info.stays = waiting->info.stays;
                                InheritDupe(info, waiting->info);
                                until = waiting->until;
                                pending.erase(waiting);
                            } else if (gone != expired.end()) {
                                info.id = gone->first.id;
                                info.arrival = gone->first.arrival;
                                info.dbId = gone->first.dbId;
                                InheritDupe(info, gone->first);
                                hidden = true;
                                expired.erase(gone);
                            } else if (locked) {
                                hidden = true;
                            }
                            locked = locked && !info.dbId;
                            auto old = std::find_if(known.begin(), known.end(),
                                                    [&](const Known& k) { return k.info.id == info.id; });
                            if (old != known.end()) {
                                // The same toast in a new element. Its old one was hidden while the user was away,
                                // but by now its card shows.
                                info = old->info;
                                hidden = old->hidden && !continues;
                                until = continues ? until : old->until;
                            } else {
                                info.image = !image.empty() ? image : FindAvatar(info.title, info.text, &info);
                                info.imageIsIcon = !image.empty() && imageIsIcon;
                                if (info.image.empty()) {
                                    SetAppIcon(info);  // FindAvatar gave the app's id if it found the toast
                                }
                                BSTR automationId = nullptr;
                                element->get_CurrentAutomationId(&automationId);
                                info.priority = automationId && wcsncmp(automationId, L"PriorityToastView", 17) == 0;
                                SysFreeString(automationId);
                                auto buttons = findChildren(element, verbCondition.p);
                                for (auto button : buttons) {
                                    BSTR name = nullptr;
                                    button->get_CurrentName(&name);
                                    info.buttons.push_back(name ? name : L"");
                                    SysFreeString(name);
                                }
                                release(buttons);
                                auto edits = findChildren(element, editCondition.p);
                                info.hasInput = !edits.empty();
                                release(edits);
                                info.placeholder = ChildName(element, editCondition.p);
                                if (!info.serial) {
                                    // Only on the banner so far: where it comes from is known once its database
                                    // row comes (see the stored toasts above).
                                    info.serial = NewSerial();
                                    if (!locked) {
                                        HistoryAdd(info, L"waiting");
                                    }
                                }
                                Wh_Log(L"Toast %s: %s (%zu chars) [%s] %d buttons%s%s", info.app.c_str(), info.title.c_str(),
                                       info.text.size(), info.image.c_str(), (int)info.buttons.size(),
                                       info.hasInput ? L", reply box" : L"",
                                       locked                              ? L" (on the lock screen)"
                                       : hidden                            ? L" (its card already went)"
                                       : info.id.rfind(L"stored#", 0) == 0 ? L" (continues its card)"
                                                                           : L"");
                            }
                        }
                        // Its card ends on time unless it waits to be handled (the card keeps itself while the user
                        // types in it).
                        if (until && GetTickCount64() > until && GetTickCount64() >= g_holdUntil && !info.priority) {
                            hidden = true;
                        }
                        current.push_back({info, runtimeId, element, hidden, until, locked});
                    }
                }
            }
            for (auto& k : known) {
                // The banner drops a toast before its card's time is up when the notification center opens (the
                // mod's own Win+N too): the card stays, now acting through the center.
                bool kept = std::any_of(current.begin(), current.end(),
                                        [&](const Known& c) { return c.info.id == k.info.id; });
                // Also when its time ran out under the mouse: the card waits for the mouse to leave.
                ULONGLONG tick = GetTickCount64();
                if (!kept && !k.hidden && ((k.until && tick < k.until) || (tick < g_holdUntil && !k.info.priority))) {
                    pending.push_back({k.info, k.until});
                }
                k.element->Release();
            }
            known.swap(current);
            if (Stopping()) {
                break;  // the pass may be incomplete
            }

            std::vector<ToastInfo> infos;
            for (auto& k : known) {
                if (!k.hidden) {
                    infos.push_back(k.info);
                }
            }
            for (auto& p : pending) {
                if (!p.held) {
                    infos.push_back(p.info);
                }
            }
            bool changed = infos.size() != lastSent.size() ||
                           !std::equal(infos.begin(), infos.end(), lastSent.begin(),
                                       [](const ToastInfo& a, const ToastInfo& b) {
                                           return a.id == b.id && a.twin == b.twin;
                                       });
            if (changed) {
                {
                    std::lock_guard<std::mutex> lock(g_mutex);
                    g_snapshot = infos;
                }
                lastSent = infos;
                if (HWND window = g_window) {
                    PostMessage(window, WM_APP_SNAPSHOT, 0, 0);
                }
            }
        }
        for (auto& k : known) {
            k.element->Release();
        }
        if (dbChange != INVALID_HANDLE_VALUE) {
            FindCloseChangeNotification(dbChange);
        }
        CloseNotificationDb();
    }
    CoUninitialize();
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// Drawing: one layered, never-activated window in a bottom corner with a stack of cards:
// newest at the bottom, slides in from the right, fades out. Buttons and the reply box sit under the text.

constexpr float kPad = 8;  // room around the stack (shadow) and gap between cards
constexpr float kCardPadX = 12, kCardPadY = 10, kAvatar = 40, kGap = 10;
constexpr float kRowGap = 8, kButtonGap = 6;
constexpr DWORD kInMs = 280, kOutMs = 400;
constexpr DWORD kPressMs = 380;  // playful: a pressed button bounces
// Playful cards move on springs (see DrawMoving). In glass they leave faster than they come: up (kDropOutMs) or into the
// corner (kGrowOutMs), or sink into a stack. A Material card covers the one it replaces, and its text comes in early.
constexpr DWORD kDropOutMs = 150, kGrowOutMs = 170, kSinkMs = 340;
constexpr DWORD kMaterialOutMs = 250, kTextFromMs = 40, kTextMs = 140;
// The replaced card's text is gone before the new card slides over it: two texts, or half a picture, are no good to see.
constexpr DWORD kOldTextMs = 70, kCoverFromMs = 50, kCoverMs = 200, kNewTextMs = 110;
// Stacks: the edges of the cards folded behind a stack's top card peek out this far on the side away from the screen
// edge, each one narrower on both sides; at most two. The count ("+3") is small text in the top right corner. Material
// has no edges, and a pill with the total instead (kPillWidth is its least width).
constexpr float kPeek = 6, kPeekInset = 10;
constexpr int kMaxPeeks = 2;
constexpr float kBadgeGap = 8;
constexpr float kPillWidth = 26, kPillHeight = 18;
// A card that went because the app replaced its toast (Discord does for messages sent in a row) still takes the next
// card onto its stack for this long.
constexpr ULONGLONG kVanishedMs = 1500;

// Mod settings (WindhawkModSettings). Sizes are in CSS pixels; "size" scales all of them.
enum class ThemeChoice { Auto, Dark, Light };
enum class AvatarShape { Circle, Rounded, Square };
enum class Style { Glass, Material };
enum class Material { Solid, Blur, Lens };  // see Glass
constexpr UINT32 kNoColor = 0xFFFFFFFF;

struct AppRule {
    std::wstring app;
    bool mute = false;
    bool buttons = true, replyBox = true, avatar = true;
};

struct Settings {
    Style style = Style::Glass;
    ThemeChoice theme = ThemeChoice::Auto;
    float zoom = 1.3f;
    float maxLines = 4;  // longer messages make the card taller up to this; the rest is cut with an ellipsis
    float width = 360;   // window width; cards are width - 2 * kPad wide
    float radius = 20;
    float opacity = 1;   // solid cards only
    Material material = Material::Lens;
    float tint = 0.5f, blur = 14, bend = 34;  // glass
    UINT32 cardColor = kNoColor, textColor = kNoColor;
    bool accentTint = false;  // Material
    float margin = 0;
    bool showAvatars = true;
    AvatarShape avatarShape = AvatarShape::Circle;
    bool appName = false;
    DWORD inMs = kInMs, outMs = kOutMs;  // 0 without animation
    bool playful = true;                 // never with animation off
    float speed = 1;                     // of the springs; the times below have it in them already
    DWORD pressMs = kPressMs;
    int maxCards = 5;
    bool cursorMonitor = true;
    bool top = false, left = false;  // corner
    bool center = false;             // top or bottom middle of the screen (left is false then)
    int stackMode = 1;               // 0 off, 1 same app, 2 any app
    ULONGLONG stackWindowMs = 10000;  // a new card stacks onto one shown at most this long before
    bool showActions = true;
    bool highlightPriority = true;
    bool copyCodes = true;
    bool copyInSystemLanguage = true;
    bool markdown = true;
    int soundMode = 0;  // 0 when the card shows, 1 as Windows plays it, 2 none
    Chime chime = Chime::None;  // instead of the Windows sound
    std::wstring soundFile;     // instead of both
    bool holdScreenOff = true;  // toasts wait while the user is away (see g_away)
    bool soundCooldown = true;  // quieter repeats from the same app (see CooldownVolume)
    UINT32 priorityColor = 0xF0A020;  // reminders, alarms, calls
    std::vector<AppRule> rules;
} g_settings;

// Sizes that depend on the style. Sizes in Android's dp are taken as the mod's pixels at 100% size.
struct StyleLook {
    float font, line, badgeFont;
    float fieldHeight, fieldRadius;  // buttons and the reply box
    float minHeight;                 // of a card without buttons and a reply box
    float padX, padY;                // between a card's edge and what is in it
    float fieldPad;                  // the same for the text in the reply box
};
constexpr StyleLook kGlassLook{13, 13 * 1.35f, 11, 28, 7, 0, kCardPadX, kCardPadY, 10};
constexpr StyleLook kMaterialLook{14, 20, 12, 36, 18, 72, 16, 16, 16};
constexpr float kMaterialRadius = 28;

bool IsMaterial() {
    return g_settings.style == Style::Material;
}

const StyleLook& Look() {
    return IsMaterial() ? kMaterialLook : kGlassLook;
}

float Radius() {
    return IsMaterial() ? kMaterialRadius : g_settings.radius;
}

// The sound mode for CreateFileW_Hook, which runs on ShellExperienceHost's threads while settings load on another.
std::atomic<int> g_soundMode{0};

std::wstring StringSetting(const wchar_t* name) {
    return WindhawkUtils::StringSetting(Wh_GetStringSetting(name)).get();
}

// "#RRGGBB" or "RRGGBB"; kNoColor when empty or invalid.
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

// The rule for an app, or the default one (everything on).
AppRule RuleFor(const std::wstring& app) {
    for (const AppRule& rule : g_settings.rules) {
        if (_wcsicmp(rule.app.c_str(), app.c_str()) == 0) {
            return rule;
        }
    }
    return {};
}

void LoadMutedForever();

void LoadSettings() {
    Settings s;
    std::wstring theme = StringSetting(L"appearance.theme");
    s.theme = theme == L"dark" ? ThemeChoice::Dark : theme == L"light" ? ThemeChoice::Light : ThemeChoice::Auto;
    if (int size = Wh_GetIntSetting(L"appearance.size")) {
        s.zoom = std::clamp(size, 80, 200) / 100.0f;
    }
    if (int lines = Wh_GetIntSetting(L"appearance.maxLines")) {
        s.maxLines = (float)std::clamp(lines, 1, 10);
    }
    s.cursorMonitor = StringSetting(L"position.monitor") != L"primary";
    std::wstring corner = StringSetting(L"position.corner");
    s.top = corner.rfind(L"top", 0) == 0;
    s.left = corner.find(L"Left") != std::wstring::npos;
    s.center = corner.find(L"Center") != std::wstring::npos;
    std::wstring stackMode = StringSetting(L"stacking.mode");
    s.stackMode = stackMode == L"off" ? 0 : stackMode == L"all" ? 2 : 1;
    if (int window = Wh_GetIntSetting(L"stacking.window")) {
        s.stackWindowMs = std::clamp(window, 1, 60) * 1000ULL;
    }
    s.showActions = Wh_GetIntSetting(L"behavior.showActions") != 0;
    s.highlightPriority = Wh_GetIntSetting(L"behavior.highlightPriority") != 0;
    s.copyCodes = Wh_GetIntSetting(L"behavior.copyCodes") != 0;
    s.copyInSystemLanguage = Wh_GetIntSetting(L"behavior.copyInSystemLanguage") != 0;
    s.markdown = Wh_GetIntSetting(L"behavior.markdown") != 0;
    std::wstring soundMode = StringSetting(L"sound.mode");
    s.soundMode = soundMode == L"windows" ? 1 : soundMode == L"off" ? 2 : 0;
    g_soundMode = s.soundMode;
    s.holdScreenOff = Wh_GetIntSetting(L"stacking.screenOff") != 0;
    g_keepMissed = Wh_GetIntSetting(L"stacking.keepMissed") != 0;
    s.soundCooldown = Wh_GetIntSetting(L"sound.cooldown") != 0;
    g_dupes = Wh_GetIntSetting(L"behavior.phoneLinkDuplicates") != 0;
    std::wstring chime = StringSetting(L"sound.chime");
    s.chime = chime == L"soft" ? Chime::Soft : chime == L"bright" ? Chime::Bright : Chime::None;
    s.soundFile = StringSetting(L"sound.file");
    if (s.soundFile.size() >= 2 && s.soundFile.front() == L'"' && s.soundFile.back() == L'"') {
        s.soundFile = s.soundFile.substr(1, s.soundFile.size() - 2);  // "Copy as path" adds quotes
    }
    if (UINT32 color = ColorSetting(L"behavior.priorityColor"); color != kNoColor) {
        s.priorityColor = color;
    }
    // A missing number reads as 0, so only values in range replace the defaults.
    int width = Wh_GetIntSetting(L"appearance.width");
    if (width) {
        s.width = (float)std::clamp(width, 280, 600);
    }
    s.accentTint = Wh_GetIntSetting(L"appearance.accentTint") != 0;
    s.radius = (float)std::clamp(Wh_GetIntSetting(L"appearance.cornerRadius"), 0, 24);
    if (int opacity = Wh_GetIntSetting(L"appearance.opacity")) {
        s.opacity = std::clamp(opacity, 30, 100) / 100.0f;
    }
    std::wstring material = StringSetting(L"glass.material");
    s.material = material == L"solid" ? Material::Solid : material == L"blur" ? Material::Blur : Material::Lens;
    if (StringSetting(L"appearance.style") == L"material") {
        s.style = Style::Material;
        s.material = Material::Solid;
        s.opacity = 1;
    }
    if (int tint = Wh_GetIntSetting(L"glass.tint")) {
        s.tint = std::clamp(tint, 10, 95) / 100.0f;
    }
    s.blur = (float)std::clamp(Wh_GetIntSetting(L"glass.blur"), 0, 50);
    s.bend = (float)std::clamp(Wh_GetIntSetting(L"glass.bend"), 0, 80);
    s.cardColor = ColorSetting(L"appearance.cardColor");
    s.textColor = ColorSetting(L"appearance.textColor");
    s.margin = (float)std::clamp(Wh_GetIntSetting(L"appearance.margin"), 0, 200);
    s.showAvatars = Wh_GetIntSetting(L"avatars.show") != 0;
    std::wstring shape = StringSetting(L"avatars.shape");
    s.avatarShape = shape == L"rounded" ? AvatarShape::Rounded : shape == L"square" ? AvatarShape::Square
                                                                                   : AvatarShape::Circle;
    s.appName = Wh_GetIntSetting(L"avatars.appName") != 0;
    if (!Wh_GetIntSetting(L"animation.enabled")) {
        s.inMs = s.outMs = 0;
        s.playful = false;
    } else {
        s.playful = Wh_GetIntSetting(L"animation.playful") != 0;
        if (int speed = Wh_GetIntSetting(L"animation.speed")) {
            speed = std::clamp(speed, 25, 400);
            s.speed = speed / 100.0f;
            s.inMs = kInMs * 100 / speed;
            s.outMs = kOutMs * 100 / speed;
            s.pressMs = kPressMs * 100 / speed;
        }
    }
    if (int maxCards = Wh_GetIntSetting(L"animation.maxCards")) {
        s.maxCards = std::clamp(maxCards, 1, 10);
    }
    for (int i = 0; i < 100; i++) {
        AppRule rule;
        rule.app = WindhawkUtils::StringSetting(Wh_GetStringSetting(L"appRules[%d].app", i)).get();
        if (rule.app.empty()) {
            break;
        }
        rule.mute = std::wstring(WindhawkUtils::StringSetting(Wh_GetStringSetting(L"appRules[%d].show", i)).get()) ==
                    L"mute";
        rule.buttons = Wh_GetIntSetting(L"appRules[%d].buttons", i) != 0;
        rule.replyBox = Wh_GetIntSetting(L"appRules[%d].replyBox", i) != 0;
        rule.avatar = Wh_GetIntSetting(L"appRules[%d].avatar", i) != 0;
        s.rules.push_back(rule);
    }
    g_settings = s;
    if (g_explorer) {  // only the shell's Explorer draws cards; the other process needs no list
        LoadMutedForever();
    }
    Wh_Log(L"Settings: theme %d, size %d%%, %d lines, width %d, %s monitor, corner %s%s, stack %d within %llu s, "
           L"actions %d, priority %d #%06X, %d rules",
           (int)s.theme, (int)(s.zoom * 100 + 0.5f), (int)s.maxLines, (int)s.width,
           s.cursorMonitor ? L"cursor" : L"primary", s.top ? L"top" : L"bottom",
           s.center ? L"Center" : s.left ? L"Left" : L"Right", s.stackMode, s.stackWindowMs / 1000,
           s.showActions, s.highlightPriority, s.priorityColor, (int)s.rules.size());
}

// Whether the settings just saved picked another sound for the cards. It then plays once, since Windhawk's settings page
// can't play one: also with the notification sounds turned off in Windows, but not when the cards have no sound.
bool PickedSound(const Settings& before) {
    return g_settings.soundMode == 0 && (before.soundMode != 0 || g_settings.chime != before.chime ||
                                         g_settings.soundFile != before.soundFile);
}

// Black cards in dark mode, white ones in light mode.
struct Theme {
    UINT32 card, cardHover, border, ink, field, fieldHover;
    float borderAlpha;
    UINT32 focus = 0x0866ff;  // outline of the reply box while it has the keyboard
    // Material only. Quiet is the message and hints (Glass uses see-through ink). Fill is the first button and mark is a
    // stack's count and the circle behind an app's letter, both in the app's color. Button is the other buttons.
    UINT32 quiet = 0, fill = 0, fillHover = 0, fillInk = 0, mark = 0, button = 0, buttonHover = 0;
};
constexpr Theme kDark{0x000000, 0x121212, 0x3a3b3c, 0xe4e6eb, 0x1c1c1d, 0x2a2b2c, 0.9f};
constexpr Theme kLight{0xffffff, 0xf2f2f2, 0x808080, 0x050505, 0xf0f2f5, 0xe4e6eb, 0.25f};

// a + (b - a) * t per channel.
UINT32 Mix(UINT32 a, UINT32 b, float t) {
    UINT32 result = 0;
    for (int shift = 0; shift <= 16; shift += 8) {
        float x = (float)((a >> shift) & 0xff), y = (float)((b >> shift) & 0xff);
        result |= (UINT32)(x + (y - x) * t + 0.5f) << shift;
    }
    return result;
}

// The theme with the colors from the settings; hover and field shades are derived from the card color.
Theme CustomTheme(Theme theme) {
    if (g_settings.textColor != kNoColor) {
        theme.ink = g_settings.textColor;
    }
    if (g_settings.cardColor != kNoColor) {
        theme.card = g_settings.cardColor;
        theme.cardHover = Mix(theme.card, theme.ink, 0.07f);
        theme.field = Mix(theme.card, theme.ink, 0.11f);
        theme.fieldHover = Mix(theme.card, theme.ink, 0.17f);
    }
    return theme;
}

float Luminance(UINT32 rgb) {
    return (0.2126f * ((rgb >> 16) & 0xff) + 0.7152f * ((rgb >> 8) & 0xff) + 0.0722f * (rgb & 0xff)) / 255;
}

bool SystemUsesLightTheme() {
    DWORD value = 0, size = sizeof(value);
    return RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                        L"SystemUsesLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size) == ERROR_SUCCESS &&
           value != 0;
}

// A color as lightness and two color axes (OKLab). Unlike in RGB, shades with the same lightness look equally light in
// every hue, so one set of numbers does for all accent colors.
struct Lab {
    float l, a, b;
};

// A color's red, green and blue as amounts of light.
std::array<float, 3> ToLight(UINT32 rgb) {
    std::array<float, 3> light;
    for (int i = 0; i < 3; i++) {
        float c = ((rgb >> (16 - 8 * i)) & 0xff) / 255.0f;
        light[i] = c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
    }
    return light;
}

Lab ToLab(UINT32 rgb) {
    auto [r, g, b] = ToLight(rgb);
    float l = std::cbrt(0.4122215f * r + 0.5363325f * g + 0.0514460f * b);
    float m = std::cbrt(0.2119035f * r + 0.6806995f * g + 0.1073970f * b);
    float s = std::cbrt(0.0883025f * r + 0.2817188f * g + 0.6299787f * b);
    return {0.2104543f * l + 0.7936178f * m - 0.0040720f * s, 1.9779985f * l - 2.4285922f * m + 0.4505937f * s,
            0.0259040f * l + 0.7827718f * m - 0.8086758f * s};
}

// The color, paler where a screen can't show it that strong: its lightness and hue stay.
UINT32 FromLab(Lab c) {
    std::array<float, 3> light;
    for (int tries = 0;; tries++) {
        float l = c.l + 0.3963378f * c.a + 0.2158038f * c.b, m = c.l - 0.1055613f * c.a - 0.0638542f * c.b,
              s = c.l - 0.0894842f * c.a - 1.2914855f * c.b;
        l *= l * l, m *= m * m, s *= s * s;
        light = {4.0767417f * l - 3.3077116f * m + 0.2309699f * s, -1.2684380f * l + 2.6097574f * m - 0.3413194f * s,
                 -0.0041961f * l - 0.7034186f * m + 1.7076147f * s};
        if (tries == 40 || std::all_of(light.begin(), light.end(), [](float v) { return v > -0.001f && v < 1.001f; })) {
            break;
        }
        c.a *= 0.92f, c.b *= 0.92f;
    }
    UINT32 rgb = 0;
    for (float v : light) {
        v = std::clamp(v, 0.0f, 1.0f);
        v = v <= 0.0031308f ? v * 12.92f : 1.055f * std::pow(v, 1 / 2.4f) - 0.055f;
        rgb = rgb << 8 | (UINT32)(v * 255 + 0.5f);
    }
    return rgb;
}

// Contrast of two colors as accessibility guidelines count it, from 1 to 21. Text needs 4.5.
float Contrast(UINT32 one, UINT32 other) {
    auto amount = [](UINT32 rgb) {
        auto [r, g, b] = ToLight(rgb);
        return 0.2126f * r + 0.7152f * g + 0.0722f * b + 0.05f;
    };
    float x = amount(one), y = amount(other);
    return std::max(x, y) / std::min(x, y);
}
constexpr float kReadable = 4.5f;

// The accent color from Windows' settings, kNoColor without one.
UINT32 AccentColor() {
    DWORD abgr = 0, size = sizeof(abgr);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\DWM", L"AccentColor", RRF_RT_REG_DWORD, nullptr,
                     &abgr, &size) != ERROR_SUCCESS) {
        return kNoColor;
    }
    return (abgr & 0xff) << 16 | (abgr & 0xff00) | ((abgr >> 16) & 0xff);
}

// Which way from gray a color lies, and how far: 1 for a clear color, little for a gray, which has next to no hue. Those,
// and no color at all, give the cool gray that Android's plain colors have.
struct Hue {
    float a, b;
};

Hue HueOf(UINT32 rgb) {
    constexpr Hue kPlain{0.04f, -0.25f};
    Lab c = rgb != kNoColor ? ToLab(rgb) : Lab{};
    float vivid = std::hypot(c.a, c.b);
    if (vivid < 0.001f) {
        return kPlain;
    }
    float clear = std::min(vivid / 0.05f, 1.0f);
    return {c.a / vivid * clear + kPlain.a * (1 - clear), c.b / vivid * clear + kPlain.b * (1 - clear)};
}

UINT32 Shade(Hue hue, float lightness, float color) {
    return FromLab({std::clamp(lightness, 0.0f, 1.0f), hue.a * color, hue.b * color});
}

// Material's colors for a card. The card is neutral, or tinted with the Windows accent color or the card color from the
// settings. The app's color (else the accent) is for the first button, the count and such. Only their hues are used: how
// light and how strong the shades are is the same for all of them, so all text stays readable, unless the settings have a
// text color that isn't.
Theme MaterialTheme(bool light, UINT32 app) {
    Theme theme = light ? kLight : kDark;
    UINT32 accent = AccentColor();
    // Without a tint, the colors Android has when it takes none from the wallpaper.
    UINT32 card = g_settings.cardColor != kNoColor ? g_settings.cardColor : g_settings.accentTint ? kNoColor : light ? 0xEDEDF6 : 0x17191F;
    bool ownCard = card != kNoColor;
    Hue tint = HueOf(ownCard ? card : accent);
    Hue color = HueOf(app != kNoColor ? app : accent);
    float base = ownCard ? ToLab(card).l : light ? 0.925f : 0.27f;
    theme.card = ownCard ? card : Shade(tint, base, light ? 0.04f : 0.06f);
    if (g_settings.textColor != kNoColor) {
        theme.ink = g_settings.textColor;
    } else {
        bool white = Contrast(0xffffff, theme.card) > Contrast(0, theme.card);
        float l = white ? 0.93f : 0.28f;
        theme.ink = Shade(tint, l, 0.02f);
        while (Contrast(theme.ink, theme.card) < kReadable + 1 && l > 0 && l < 1) {
            l += white ? 0.02f : -0.02f;
            theme.ink = Shade(tint, l, 0.02f);
        }
    }
    // Shades go toward the ink, as on Android, or away from it where that would leave the text too faint.
    bool lighter = ToLab(theme.ink).l > base;
    float from = lighter ? std::max(base, 0.16f) : base;  // steps from pure black would hardly show
    auto step = [&](Hue hue, float by, float strong) {
        UINT32 toward = Shade(hue, lighter ? from + by : from - by, strong);
        return Contrast(theme.ink, toward) >= kReadable ? toward : Shade(hue, lighter ? base - by : base + by, strong);
    };
    theme.cardHover = step(tint, lighter ? 0.03f : 0.02f, lighter ? 0.06f : 0.045f);
    theme.field = step(tint, lighter ? 0.06f : 0.04f, lighter ? 0.06f : 0.05f);
    theme.fieldHover = step(tint, lighter ? 0.095f : 0.065f, 0.055f);
    theme.button = step(tint, lighter ? 0.17f : 0.095f, 0.085f);
    theme.buttonHover = step(tint, lighter ? 0.23f : 0.14f, 0.1f);
    theme.mark = step(color, lighter ? 0.17f : 0.095f, 0.085f);
    auto least = [&](UINT32 c) {  // on what the message and the reply box's hint are written on
        return std::min({Contrast(c, theme.card), Contrast(c, theme.cardHover), Contrast(c, theme.field), Contrast(c, theme.fieldHover)});
    };
    theme.quiet = theme.ink;
    for (float dim = 0.25f; dim > 0.01f; dim -= 0.05f) {
        if (UINT32 c = Mix(theme.ink, theme.card, dim); least(c) >= kReadable) {
            theme.quiet = c;
            break;
        }
    }
    // The first button: a light fill with dark text on dark cards, the other way round on light ones.
    float fill = lighter ? 0.77f : 0.50f, strong = lighter ? 0.13f : 0.15f, away = lighter ? 0.02f : -0.02f;
    theme.fillInk = Shade(color, lighter ? 0.24f : 0.99f, lighter ? 0.05f : 0.01f);
    while (Contrast(theme.fillInk, Shade(color, fill, strong)) < kReadable && fill > 0 && fill < 1) {
        fill += away;
    }
    theme.fill = Shade(color, fill, strong);
    theme.fillHover = Shade(color, fill + 2 * away, strong);
    while (least(theme.focus = Shade(color, fill, strong)) < 3 && fill > 0 && fill < 1) {  // 3 is enough for an outline
        fill += away;
    }
    return theme;
}

// The app's color is for Material, where every card has its own colors (Card::theme).
Theme CurrentTheme(UINT32 app = kNoColor) {
    bool light = g_settings.theme == ThemeChoice::Light ||
                 (g_settings.theme == ThemeChoice::Auto && SystemUsesLightTheme());
    return IsMaterial() ? MaterialTheme(light, app) : CustomTheme(light ? kLight : kDark);
}

enum class Part { None, Body, Close, Mute, MuteChoice, Button, Input, Beside, ClearAll };  // Beside: next to a card, where its buttons are

// The moon button's list of times (an in-card list: a popup menu in explorer.exe comes up empty).
struct MuteTime {
    const wchar_t* label;
    ULONGLONG minutes;
};
constexpr ULONGLONG kMuteForever = 0;  // minutes of the last choice (∞): kept in the mod's storage
constexpr MuteTime kMuteTimes[] = {
    {L"15 min", 15}, {L"1 h", 60}, {L"8 h", 8 * 60}, {L"24 h", 24 * 60}, {L"∞", kMuteForever}};
constexpr int kMuteTimeCount = (int)(sizeof(kMuteTimes) / sizeof(kMuteTimes[0]));
constexpr float kMuteLabelLeft = 14, kMuteLabelWidth = 70;

// Apps muted from a card's moon button for a while, until a tick count (GetTickCount64). Only in memory: a restart
// clears it.
std::vector<std::pair<std::wstring, ULONGLONG>> g_muted;
// Apps muted for good (∞), saved in the mod's storage as one value per app (mutedForever0, 1, ...) and a count: the
// portable version keeps storage in an INI file, which can't hold line breaks. Flipping the "unmuteAll" setting
// (either way) empties the list: its last seen value is stored too, and LoadSettings compares them.
std::vector<std::wstring> g_mutedForever;
constexpr wchar_t kMutedForeverCountKey[] = L"mutedForeverCount";
constexpr wchar_t kUnmuteSeenKey[] = L"unmuteAllSeen";

void SaveMutedForever() {
    int count = 0;
    for (const std::wstring& app : g_mutedForever) {
        WCHAR name[32];
        swprintf_s(name, L"mutedForever%d", count++);
        Wh_SetStringValue(name, app.c_str());
    }
    Wh_SetIntValue(kMutedForeverCountKey, count);
}

void LoadMutedForever() {
    g_mutedForever.clear();
    int unmuteAll = Wh_GetIntSetting(L"behavior.unmuteAll") != 0;
    if (Wh_GetIntValue(kUnmuteSeenKey, 0) != unmuteAll) {
        Wh_SetIntValue(kUnmuteSeenKey, unmuteAll);
        Wh_SetIntValue(kMutedForeverCountKey, 0);
        Wh_Log(L"Unmuted all apps muted for good");
        return;
    }
    int count = Wh_GetIntValue(kMutedForeverCountKey, 0);
    for (int i = 0; i < count; i++) {
        WCHAR name[32], app[512] = L"";
        swprintf_s(name, L"mutedForever%d", i);
        if (Wh_GetStringValue(name, app, ARRAYSIZE(app)) && *app) {
            g_mutedForever.push_back(app);
        }
    }
}

bool AppMuted(const std::wstring& app) {
    auto same = [&](const std::wstring& other) { return _wcsicmp(other.c_str(), app.c_str()) == 0; };
    if (std::any_of(g_mutedForever.begin(), g_mutedForever.end(), same)) {
        return true;
    }
    ULONGLONG now = GetTickCount64();
    std::erase_if(g_muted, [&](const auto& m) { return m.second <= now; });
    return std::any_of(g_muted.begin(), g_muted.end(), [&](const auto& m) { return same(m.first); });
}

bool PolishUI() {
    return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_POLISH;
}

struct Hit {
    int card = -1;
    Part part = Part::None;
    int index = 0;
    bool operator==(const Hit&) const = default;
};

// A spring of unit mass: how stiff it is, and its damping (1 stops without passing the target).
struct Spring {
    float stiffness, damping;
};

struct Motion {
    float at, speed;  // the place, and units per second
};

// Where something on a spring is some seconds after it was at from with a speed, on its way to a target. Worked out
// from the time alone, so frames can come at any rate.
Motion SpringAt(Spring spring, Motion from, float target, float seconds) {
    float w = std::sqrt(spring.stiffness), z = spring.damping, x = from.at - target, v = from.speed;
    if (seconds <= 0) {
        return from;
    }
    if (z < 0.999f) {
        float d = w * std::sqrt(1 - z * z), b = (v + z * w * x) / d, fade = std::exp(-z * w * seconds);
        float c = std::cos(d * seconds), s = std::sin(d * seconds);
        return {target + fade * (x * c + b * s), fade * ((b * d - z * w * x) * c - (x * d + z * w * b) * s)};
    }
    float b = v + w * x, fade = std::exp(-w * seconds);
    return {target + fade * (x + b * seconds), fade * (b - w * (x + b * seconds))};
}

// A value that follows a target on a spring. A new target takes over from where the value is, at the speed it has.
struct Sprung {
    Motion from{};
    float target = 0;
    ULONGLONG since = 0;

    Motion Now(Spring spring, ULONGLONG now) const {
        Motion m = SpringAt(spring, from, target, now > since ? (now - since) * g_settings.speed / 1000 : 0.0f);
        m.speed *= g_settings.speed;
        return m;
    }
    void To(Spring spring, float place, ULONGLONG now) {
        from = Now(spring, now);
        from.speed /= g_settings.speed;
        target = place;
        since = now;
    }
    void Set(float place) {
        from = {place, 0};
        target = place;
        since = 0;
    }
    // Still moving, as far as anyone can see (in the mod's pixels). A spring creeps on for long: those frames only cost.
    bool Moving(Spring spring, ULONGLONG now) const {
        Motion m = Now(spring, now);
        return std::abs(m.at - target) > 0.5f || std::abs(m.speed) > 8;
    }
};

// Inspired by phones. Glass: a response of 0.52 s, fitted to recordings of iOS banners. Material: the spring in Android's
// source for notifications.
constexpr Spring kGlassSpring{146, 0.78f}, kMaterialSpring{380, 0.68f};

constexpr float kDropSize = 0.45f, kSliverWidth = 0.1f, kSliverHeight = 10;  // what glass cards start as

const Spring& StyleSpring() {
    return IsMaterial() ? kMaterialSpring : kGlassSpring;
}

struct Card {
    ToastInfo info;
    Theme theme;  // Material: with the app's color
    IDWriteTextLayout* title = nullptr;
    IDWriteTextLayout* text = nullptr;
    ID2D1Bitmap* avatar = nullptr;
    bool showAvatar = true;   // the avatars setting and the app's rule
    bool waitsForUser = false;  // a reminder, alarm or call (with or without the highlight setting)
    float contentHeight = 0;  // avatar and texts, without buttons and the reply box
    float height = 0;
    ULONGLONG shownAt = 0;
    ULONGLONG goneAt = 0;  // 0 while the system banner still has the toast
    float top = 0;
    D2D1_RECT_F drawn{};   // where it was drawn last, for hit testing
    std::wstring code;     // one-time code found in the text, copied by the mod's own last button
    int copyButton = -1;   // its index in info.buttons (after the app's buttons), -1 if none
    ULONGLONG copiedAt = 0;  // the copy button was pressed: it reads "Copied" for a moment, then the card goes
    // Playful style: distance of the card's top from the corner's edge.
    Sprung place;
    bool placed = false;
    // Playful style: its height now. It starts with the one of the card it replaces.
    Sprung tall;
    float leaveMs = 0;    // Material, on its way out: place goes to its target in this time (see PlaceAt)
    bool covers = false;  // came over a card it replaces
    bool whole = false;   // came as a stack, with no card on the screen to stack onto: its edges come with it
    // How a replaced card or the one replacing it is drawn now: height (its own when negative), how much of the replaced card it covers, how much of
    // its text has come in, and how dim it is.
    float shown = -1, cover = 1, ink = 1, dim = 0;
    int pressedButton = -1;  // bounces for a moment after a press
    ULONGLONG pressedAt = 0;
    bool muteOpen = false;  // the moon button's list of times covers the card
    ULONGLONG mutedAt = 0;  // a time was picked: the card says until when for a moment, then goes
    std::wstring mutedNote;
    // Stacks: how many notifications came in a row (this one and the ones folded behind it).
    int burst = 1;
    float badgeWidth = 0;    // the count (CountText) in the top right corner, 0 without one
    bool vanished = false;   // went because its toast left the snapshot (not closed on the card)
    ULONGLONG foldedAt = 0;  // folded behind a newer card: drawn sinking into that card's stack, then gone
    std::wstring foldedInto;  // the newer card's id
};

// How many folded cards peek out behind a stack's top card, and the room they take.
int StackDepth(const Card& card) {
    return card.foldedAt || IsMaterial() ? 0 : std::min(card.burst - 1, kMaxPeeks);
}

float PeekHeight(const Card& card) {
    return StackDepth(card) * kPeek;
}

// A stack's count: how many are behind the top card, in Material how many there are.
std::wstring CountText(const Card& card) {
    if (!IsMaterial()) {
        return L"+" + std::to_wstring(card.burst - 1);
    }
    return card.burst > 99 ? L"99+" : std::to_wstring(card.burst);
}

constexpr ULONGLONG kMutedMs = 1800;

// The open mute list's label, in card coordinates: before the times, in Material above them, as its larger text and
// round ends need more room.
constexpr float kMuteChipHeight = 30, kMuteChipGap = 4;  // Material

D2D1_RECT_F MuteLabelRect(const Card& card, float cardWidth) {
    if (IsMaterial()) {
        float top = (card.height - Look().line - kMuteChipGap - kMuteChipHeight) / 2;
        return {Look().padX, top, cardWidth - Look().padX, top + Look().line};
    }
    return {kMuteLabelLeft, 0, kMuteLabelLeft + kMuteLabelWidth, card.height};
}

// A time in it: one row, in Glass beside the label.
D2D1_RECT_F MuteChoiceRect(const Card& card, int index, float cardWidth) {
    if (IsMaterial()) {
        float width = (cardWidth - 2 * Look().padX - kButtonGap * (kMuteTimeCount - 1)) / kMuteTimeCount;
        float x = Look().padX + index * (width + kButtonGap), y = MuteLabelRect(card, cardWidth).bottom + kMuteChipGap;
        return {x, y, x + width, y + kMuteChipHeight};
    }
    float left = kMuteLabelLeft + kMuteLabelWidth, right = cardWidth - Look().padX;
    constexpr float kFirst = 1.35f;  // "15 min" is longer than the others
    float width = (right - left - kButtonGap * (kMuteTimeCount - 1)) / (kMuteTimeCount - 1 + kFirst);
    float x = left + index * (width + kButtonGap) + (index ? (kFirst - 1) * width : 0), y = card.height / 2 - Look().fieldHeight / 2;
    return {x, y, x + (index ? 1 : kFirst) * width, y + Look().fieldHeight};
}

constexpr ULONGLONG kCopiedMs = 900;
constexpr UINT_PTR kLensTimer = 2;  // time to try the lens again (see PrepareGlass)
constexpr UINT_PTR kNoteTimer = 1;  // the note on a card (kCopiedMs, kMutedMs) is over

std::vector<Card> g_cards;
std::vector<std::wstring> g_skipped;  // ids of toasts shown without a card (see ApplySnapshot)
std::vector<long long> g_hadCard;     // serials of the toasts that got a card, the newest last (see PairCards)
Hit g_hover;
Theme g_theme = kDark;
HMONITOR g_monitor = nullptr;  // where the current stack is shown

// The round buttons outside the cards: close and mute beside the one under the mouse, and one for all cards at the end of
// the stack (see DrawRoundButton).
constexpr float kRoundButton = 34;

// The room beside the cards for the first two, in pixels. In the middle of the screen one is on each side; in a corner
// both are on the side away from the screen's edge.
struct SideRoom {
    LONG left, right;
};
SideRoom BesideCards();
float g_cardsAt = 0;  // where the cards' own part of the window starts, in the mod's pixels: BesideCards().left

extern "C" IMAGE_DOS_HEADER __ImageBase;

ID2D1Factory* g_d2d = nullptr;
IDWriteFactory* g_dwrite = nullptr;
IWICImagingFactory* g_wic = nullptr;
IDWriteTextFormat* g_titleFormat = nullptr;
IDWriteTextFormat* g_textFormat = nullptr;
IDWriteTextFormat* g_letterFormat = nullptr;
IDWriteTextFormat* g_buttonFormat = nullptr;  // centered, one line
IDWriteTextFormat* g_iconFormat = nullptr;    // Segoe Fluent Icons (MDL2 Assets on older systems), centered
IDWriteTextFormat* g_bigIconFormat = nullptr; // the same, avatar-sized
IDWriteTextFormat* g_fieldFormat = nullptr;   // reply box: left, vertically centered, one line
IDWriteTextFormat* g_badgeFormat = nullptr;   // a stack's count ("+3"): small, right-aligned, one line
ID2D1DCRenderTarget* g_target = nullptr;
ID2D1Bitmap* g_shadow = nullptr;  // Material's, for g_shadowScale (see SoftShadow)
float g_shadowScale = 0;
HDC g_memDC = nullptr;
HBITMAP g_bitmap = nullptr;
SIZE g_bitmapSize{};
void* g_bits = nullptr;  // g_bitmap's pixels
HDC g_hitDC = nullptr;   // glass: the shape of the cards that takes the mouse (see DrawHitShape)
HBITMAP g_hitBitmap = nullptr;
SIZE g_hitSize{};
bool g_closing = false;    // the card thread is ending: nothing is drawn any more
bool g_animating = false;  // while cards move or fade, the card thread draws a frame per screen refresh (see UiThread)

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

// Where the card window goes on the screen, at a size in pixels.
SideRoom BesideCards() {
    LONG one = (LONG)((kRoundButton + kPad) * Scale() + 0.5f);
    return g_settings.center ? SideRoom{one, one} : g_settings.left ? SideRoom{0, 2 * one} : SideRoom{2 * one, 0};
}

// How wide the window is, in pixels.
LONG WindowWidth() {
    SideRoom beside = BesideCards();
    return beside.left + (LONG)(g_settings.width * Scale() + 0.5f) + beside.right;
}

// Places what is drawn next. Everything is measured from the cards' own part of the window.
void SetPose(const D2D1::Matrix3x2F& pose = D2D1::Matrix3x2F::Identity()) {
    g_target->SetTransform(pose * D2D1::Matrix3x2F::Translation(g_cardsAt, 0));
}

POINT WindowPlace(SIZE size) {
    RECT work = WorkArea();
    LONG margin = (LONG)(g_settings.margin * Scale() / g_settings.zoom + 0.5f);  // screen pixels, not zoomed
    return {g_settings.center ? work.left + (work.right - work.left - size.cx) / 2
            : g_settings.left ? work.left + margin
                              : work.right - size.cx - margin,
            g_settings.top ? work.top + margin : work.bottom - size.cy - margin};
}

// Milliseconds for animations. GetTickCount64 only moves every ~15.6 ms, so on a 144 Hz screen several frames in a
// row would draw the same step.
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

// How far an animation of ms milliseconds is after elapsed ones, 0 to 1 (done at once when ms is 0).
float Progress(ULONGLONG elapsed, DWORD ms) {
    return ms ? std::clamp(elapsed / (float)ms, 0.0f, 1.0f) : 1.0f;
}

float EaseOut(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return 1 - (1 - t) * (1 - t) * (1 - t);
}

// A value through keyframes {time 0..1, value}, smoothed within each segment.
float Keyframes(float t, std::initializer_list<std::pair<float, float>> keys) {
    auto prev = *keys.begin();
    for (auto key : keys) {
        if (t <= key.first) {
            if (key.first <= prev.first) {
                return key.second;
            }
            float u = (t - prev.first) / (key.first - prev.first);
            u = u * u * (3 - 2 * u);
            return prev.second + (key.second - prev.second) * u;
        }
        prev = key;
    }
    return prev.second;
}

// Windows' own animation effects (checked at most once a second).
bool SystemAnimates() {
    static ULONGLONG checkedAt = 0;
    static BOOL systemOn = TRUE;
    ULONGLONG now = NowMs();
    if (!checkedAt || now - checkedAt > 1000) {
        checkedAt = now;
        if (!SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &systemOn, 0)) {
            systemOn = TRUE;
        }
    }
    return systemOn;
}

bool Playful() {
    return g_settings.playful && SystemAnimates();
}

DWORD AtSpeed(float ms) {
    return (DWORD)(ms / g_settings.speed);
}

// How long this card takes to go. Everything that waits for a card's end asks here.
DWORD OutMs(const Card& card) {
    if (!Playful()) {
        return g_settings.outMs;
    }
    if (!IsMaterial()) {
        return AtSpeed(card.foldedAt ? kSinkMs : g_settings.center ? kDropOutMs : kGrowOutMs);
    }
    if (card.foldedAt) {
        return AtSpeed(kCoverFromMs + kCoverMs);
    }
    // Closed while still coming in, it has less far to go.
    return AtSpeed(kMaterialOutMs * (card.covers ? 1 : Progress(card.goneAt - card.shownAt, AtSpeed(kMaterialOutMs))));
}

Motion At(const Sprung& value, ULONGLONG now) {
    return value.Moving(StyleSpring(), now) ? value.Now(StyleSpring(), now) : Motion{value.target, 0};
}

// Where a card is: on its spring, or on the way out, which goes on from there at the speed it has and gets faster, but
// without the spring's jerk.
Motion PlaceAt(const Card& card, ULONGLONG now) {
    if (!card.leaveMs) {
        return At(card.place, now);
    }
    const Sprung& p = card.place;
    float t = Progress(now - p.since, (DWORD)card.leaveMs), way = p.from.at - p.target;
    return {p.target + way * (1 + t * t * (0.5f * t - 1.5f)) + p.from.speed * card.leaveMs / 1000 * t * (1 - t) * (1 - t), 0};
}

// Puts a card where another one is, moving as it does. On the screen, the side at the screen's edge stays.
void TakeOver(Card& card, const Card& from, ULONGLONG now) {
    Motion place = PlaceAt(from, now), tall = At(from.tall, now);
    if (IsMaterial() && !g_settings.top) {
        place.at += card.height - from.height;
    }
    card.place = {{place.at, place.speed / g_settings.speed}, place.at, now};
    card.tall = {{tall.at, tall.speed / g_settings.speed}, tall.at, now};
    card.placed = from.placed;
}

// Material: how much of the text has come in.
float Ink(const Card& card, ULONGLONG when) {
    float ms = (when - card.shownAt) * g_settings.speed;
    return std::clamp((ms - (card.covers ? kCoverFromMs : kTextFromMs)) / (card.covers ? kNewTextMs : kTextMs), 0.0f, 1.0f);
}

void ReleaseCard(Card& card) {
    for (IUnknown* object : std::initializer_list<IUnknown*>{card.title, card.text, card.avatar}) {
        if (object) {
            object->Release();
        }
    }
}

// Apps' Start menu icons by "shell:AppsFolder\<id>|<pixels>" (null when the shell has none), so a stack of cards
// from one app asks the shell once. Icon files by path, only for their color. Card thread; released with the other resources.
struct AppIconEntry {
    std::wstring key;
    IWICBitmap* icon;
    UINT32 color;  // kNoColor without a clear one
};
std::vector<AppIconEntry> g_iconCache;

// The color an icon is remembered by: the hue most of its colored pixels have, stronger ones counting more. The dark or
// white plate behind a logo doesn't count. kNoColor when hardly anything is colored.
UINT32 IconColor(IWICBitmapSource* icon) {
    UINT width = 0, height = 0;
    IWICFormatConverter* converter = nullptr;
    std::vector<UINT32> pixels;
    if (SUCCEEDED(icon->GetSize(&width, &height)) && SUCCEEDED(g_wic->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(icon, GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                        WICBitmapPaletteTypeMedianCut))) {
        pixels.resize((size_t)width * height);
        if (FAILED(converter->CopyPixels(nullptr, width * 4, (UINT)pixels.size() * 4, (BYTE*)pixels.data()))) {
            pixels.clear();
        }
    }
    if (converter) {
        converter->Release();
    }
    constexpr int kHues = 24;
    struct Sum {
        float weight, l, a, b;
    } hues[kHues]{};
    int seen = 0, colored = 0;
    for (UINT32 pixel : pixels) {
        if (pixel >> 24 < 128) {
            continue;
        }
        seen++;
        Lab c = ToLab(pixel & 0xffffff);
        float strong = std::hypot(c.a, c.b);
        if (strong < 0.05f || c.l < 0.25f || c.l > 0.97f) {
            continue;
        }
        colored++;
        Sum& sum = hues[(int)((std::atan2(c.b, c.a) / 6.2831853f + 1) * kHues) % kHues];
        sum.weight += strong, sum.l += c.l * strong, sum.a += c.a * strong, sum.b += c.b * strong;
    }
    if (colored < std::max(seen / 33, 1)) {
        return kNoColor;
    }
    // Each with its neighbors, so that a color on the border of two isn't split.
    Sum best{};
    for (int i = 0; i < kHues; i++) {
        Sum sum{};
        for (int by : {kHues - 1, 0, 1}) {
            const Sum& h = hues[(i + by) % kHues];
            sum.weight += h.weight, sum.l += h.l, sum.a += h.a, sum.b += h.b;
        }
        if (sum.weight > best.weight) {
            best = sum;
        }
    }
    return FromLab({best.l / best.weight, best.a / best.weight, best.b / best.weight});
}

// An app's icon as the Start menu shows it (see SetAppIcon), at the avatar's size in screen pixels, and its color.
const AppIconEntry& ShellIcon(const std::wstring& path) {
    UINT side = (UINT)(kAvatar * Scale() + 1);
    std::wstring key = path + L"|" + std::to_wstring(side);
    auto cached = std::find_if(g_iconCache.begin(), g_iconCache.end(), [&](const auto& c) { return c.key == key; });
    if (cached != g_iconCache.end()) {
        return *cached;
    }
    IWICBitmap* source = nullptr;
    IShellItemImageFactory* factory = nullptr;
    HBITMAP hbitmap = nullptr;
    if (SUCCEEDED(SHCreateItemFromParsingName(path.c_str(), nullptr, IID_PPV_ARGS(&factory)))) {
        if (FAILED(factory->GetImage(SIZE{(LONG)side, (LONG)side}, SIIGBF_ICONONLY, &hbitmap))) {
            hbitmap = nullptr;
        }
        factory->Release();
    }
    if (hbitmap) {
        g_wic->CreateBitmapFromHBITMAP(hbitmap, nullptr, WICBitmapUseAlpha, &source);
        DeleteObject(hbitmap);
    }
    if (!source) {
        Wh_Log(L"No Start menu icon: %s", path.c_str());
    }
    g_iconCache.push_back({key, source, source ? IconColor(source) : kNoColor});
    return g_iconCache.back();
}

ID2D1Bitmap* LoadShellIcon(const std::wstring& path) {
    IWICBitmap* source = ShellIcon(path).icon;
    ID2D1Bitmap* bitmap = nullptr;
    IWICFormatConverter* converter = nullptr;
    if (source && SUCCEEDED(g_wic->CreateFormatConverter(&converter)) &&
        SUCCEEDED(converter->Initialize(source, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                        WICBitmapPaletteTypeMedianCut))) {
        g_target->CreateBitmapFromWicBitmap(converter, nullptr, &bitmap);
    }
    if (converter) {
        converter->Release();
    }
    return bitmap;
}

// Decodes an image file into a bitmap for the render target (premultiplied BGRA, as Direct2D wants it). Also gives its
// color if asked (see IconColor).
ID2D1Bitmap* LoadBitmap(const std::wstring& path, UINT32* color = nullptr) {
    if (path.empty() || !g_wic) {
        return nullptr;
    }
    if (path.rfind(kShellAppIcon, 0) == 0) {
        return LoadShellIcon(path);
    }
    ID2D1Bitmap* bitmap = nullptr;
    IWICBitmapDecoder* decoder = nullptr;
    IWICBitmapFrameDecode* frame = nullptr;
    IWICBitmapScaler* scaler = nullptr;
    IWICFormatConverter* converter = nullptr;
    if (SUCCEEDED(g_wic->CreateDecoderFromFilename(path.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnLoad,
                                                   &decoder)) &&
        SUCCEEDED(decoder->GetFrame(0, &frame))) {
        // Only the avatar's size is kept (a screenshot would take tens of MB for a 40 px circle): the shorter side
        // is scaled down to the avatar's size in screen pixels, as the image fills the avatar (cover).
        IWICBitmapSource* source = frame;
        UINT width = 0, height = 0;
        UINT side = (UINT)(kAvatar * Scale() + 1);
        if (SUCCEEDED(frame->GetSize(&width, &height)) && width && height && std::min(width, height) > side &&
            SUCCEEDED(g_wic->CreateBitmapScaler(&scaler))) {
            double fit = (double)side / std::min(width, height);
            UINT w = std::max(1u, (UINT)(width * fit + 0.5)), h = std::max(1u, (UINT)(height * fit + 0.5));
            if (SUCCEEDED(scaler->Initialize(frame, w, h, WICBitmapInterpolationModeFant))) {
                source = scaler;
            }
        }
        if (SUCCEEDED(g_wic->CreateFormatConverter(&converter)) &&
            SUCCEEDED(converter->Initialize(source, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0,
                                            WICBitmapPaletteTypeMedianCut))) {
            g_target->CreateBitmapFromWicBitmap(converter, nullptr, &bitmap);
            if (color) {
                auto known = std::find_if(g_iconCache.begin(), g_iconCache.end(), [&](const auto& c) { return c.key == path; });
                *color = known != g_iconCache.end() ? known->color : IconColor(converter);
                if (known == g_iconCache.end()) {
                    g_iconCache.push_back({path, nullptr, *color});
                }
            }
        }
    }
    if (!bitmap) {
        Wh_Log(L"Loading the avatar failed: %s", path.c_str());
    }
    for (IUnknown* object : std::initializer_list<IUnknown*>{converter, scaler, frame, decoder}) {
        if (object) {
            object->Release();
        }
    }
    return bitmap;
}

// Room the avatar takes left of the texts.
float AvatarSpace(const Card& card) {
    return card.showAvatar ? kAvatar + kGap : 0;
}

// Simple Markdown as chat apps (Slack, Discord, Teams) leave it in toasts: **bold**, __underline__ (as Discord
// shows it), *italic*, ~~strike~~, `code`. Marks are removed; each pair becomes a styled range. An unpaired mark stays
// as text. The "Format chat text" setting turns it off.
struct MarkRange {
    UINT32 start, length;
    int style;  // 0 bold, 1 italic, 2 strike, 3 code, 4 underline
};

std::wstring StripMarkdown(const std::wstring& in, std::vector<MarkRange>& ranges) {
    static const struct { const wchar_t* mark; int style; } kMarks[] = {
        {L"**", 0}, {L"__", 4}, {L"~~", 2}, {L"`", 3}, {L"*", 1}};
    std::wstring out;
    size_t i = 0;
    while (i < in.size()) {
        bool matched = false;
        for (auto& m : kMarks) {
            size_t len = wcslen(m.mark);
            if (in.compare(i, len, m.mark) != 0) continue;
            size_t close = in.find(m.mark, i + len);
            // "***" closing "**...*x***": the inner mark closes first, the outer one is the last two.
            while (close != std::wstring::npos && close + len < in.size() && in[close + len] == m.mark[0]) close++;
            // Content must be non-empty and not start with a space ("2 * 3 * 4" stays as is).
            if (close == std::wstring::npos || close == i + len || iswspace(in[i + len]) ||
                iswspace(in[close - 1])) {
                continue;
            }
            std::vector<MarkRange> inner;
            std::wstring content = m.style == 3 ? in.substr(i + len, close - i - len)
                                                : StripMarkdown(in.substr(i + len, close - i - len), inner);
            UINT32 base = (UINT32)out.size();
            for (auto& r : inner) ranges.push_back({base + r.start, r.length, r.style});
            ranges.push_back({base, (UINT32)content.size(), m.style});
            out += content;
            i = close + len;
            matched = true;
            break;
        }
        if (!matched) out += in[i++];
    }
    return out;
}

void LayoutCard(Card& card) {
    float textWidth = g_settings.width - 2 * kPad - 2 * Look().padX - AvatarSpace(card);
    std::wstring title = card.info.title.empty() ? card.info.app : card.info.title;
    if (g_settings.appName && !card.info.app.empty() && title != card.info.app) {
        title = card.info.app + L" · " + title;
    }
    // A stack's count ("+3") sits in the top right corner, at the end of the sender's line, which gets shorter
    // (with "…") to leave it room.
    card.badgeWidth = 0;
    if (card.burst > 1 && g_badgeFormat) {
        std::wstring badge = CountText(card);
        IDWriteTextLayout* layout = nullptr;
        if (SUCCEEDED(g_dwrite->CreateTextLayout(badge.c_str(), (UINT32)badge.size(), g_badgeFormat, 1000, Look().line,
                                                 &layout))) {
            DWRITE_TEXT_METRICS m{};
            layout->GetMetrics(&m);
            card.badgeWidth = IsMaterial() ? std::max(std::ceil(m.width) + 12, kPillWidth) : std::ceil(m.width) + 1;
            layout->Release();
        }
    }
    // Material's close button is solid and further in, so a long name always stops before it.
    float besides = card.badgeWidth ? card.badgeWidth + kBadgeGap : IsMaterial() ? 16 : 0;
    float titleWidth = std::max(textWidth - besides, Look().line);
    g_dwrite->CreateTextLayout(title.c_str(), (UINT32)title.size(), g_titleFormat, titleWidth, Look().line, &card.title);
    std::vector<MarkRange> ranges;
    std::wstring text = g_settings.markdown ? StripMarkdown(card.info.text, ranges) : card.info.text;
    // Keep one-letter words and numbers with the next word ("za 1 h", "w domu"): a no-break space after them.
    for (size_t i = 1; i < text.size(); i++) {
        if (text[i] != L' ') continue;
        size_t start = i;
        while (start > 0 && !iswspace(text[start - 1])) start--;
        bool number = start < i && std::all_of(text.begin() + start, text.begin() + i, iswdigit);
        if (i - start == 1 || number) text[i] = 0x00A0;
    }
    g_dwrite->CreateTextLayout(text.c_str(), (UINT32)text.size(), g_textFormat, textWidth,
                               g_settings.maxLines * Look().line, &card.text);
    if (card.text) {
        for (auto& r : ranges) {
            DWRITE_TEXT_RANGE range{r.start, r.length};
            if (r.style == 0) card.text->SetFontWeight(DWRITE_FONT_WEIGHT_BOLD, range);
            if (r.style == 1) card.text->SetFontStyle(DWRITE_FONT_STYLE_ITALIC, range);
            if (r.style == 2) card.text->SetStrikethrough(TRUE, range);
            if (r.style == 3) card.text->SetFontFamilyName(L"Consolas", range);
            if (r.style == 4) card.text->SetUnderline(TRUE, range);
        }
    }
    DWRITE_TEXT_METRICS metrics{};
    float textHeight = 0;
    if (card.text && SUCCEEDED(card.text->GetMetrics(&metrics))) {
        textHeight = std::min(metrics.height, g_settings.maxLines * Look().line);
    }
    card.contentHeight = std::max(card.showAvatar ? kAvatar : 0, Look().line + textHeight);
    card.contentHeight = std::max(card.contentHeight, Look().minHeight - 2 * Look().padY);
    card.height = card.contentHeight + 2 * Look().padY;
    if (card.info.hasInput) {
        card.height += kRowGap + Look().fieldHeight;
    }
    if (!card.info.buttons.empty()) {
        card.height += kRowGap + Look().fieldHeight;
    }
    // Material takes the app's color from its Start menu icon, also when the card shows a picture of the sender. Without
    // one, from the icon the app registered for its notifications, if that is what the card shows.
    UINT32 color = IsMaterial() && g_wic && !card.info.aumid.empty() ? ShellIcon(kShellAppIcon + card.info.aumid).color : kNoColor;
    bool ask = IsMaterial() && color == kNoColor && card.info.imageIsIcon && card.info.image.rfind(kShellAppIcon, 0) != 0;
    card.avatar = card.showAvatar ? LoadBitmap(card.info.image, ask ? &color : nullptr) : nullptr;
    if (IsMaterial()) {
        card.theme = CurrentTheme(color);
    }
}

// Rows under the text, in card coordinates (left edge 0): the reply box, then the buttons side by side.
D2D1_RECT_F InputRect(const Card& card) {
    float top = Look().padY + card.contentHeight + kRowGap;
    return {Look().padX, top, g_settings.width - 2 * kPad - Look().padX, top + Look().fieldHeight};
}

D2D1_RECT_F ButtonRect(const Card& card, int index) {
    float top = Look().padY + card.contentHeight + kRowGap + (card.info.hasInput ? Look().fieldHeight + kRowGap : 0);
    int count = (int)card.info.buttons.size();
    float width = (g_settings.width - 2 * kPad - 2 * Look().padX - (count - 1) * kButtonGap) / count;
    float left = Look().padX + index * (width + kButtonGap);
    return {left, top, left + width, top + Look().fieldHeight};
}

// A one-time code in a notification: 4-8 digits (groups like "123 456" or "123-456" are joined), only when the
// texts mention a code, so phone numbers, amounts and dates in ordinary messages don't count. The digits nearest
// after the keyword win.
std::wstring FindCode(const std::wstring& title, const std::wstring& body) {
    std::wstring all = title + L"\n" + body;
    std::wstring lower = all;
    for (auto& c : lower) {
        c = towlower(c);
    }
    static const wchar_t* keywords[] = {L"code", L"kod", L"otp", L"pin", L"passcode", L"password", L"hasło",
                                        L"haslo", L"verif", L"weryfik", L"blik", L"2fa", L"token", L"código", L"sign in", L"sign-in",
                                        L"log in", L"login", L"security", L"logowa", L"zaloguj"};
    size_t keyword = std::wstring::npos;
    for (auto k : keywords) {
        keyword = std::min(keyword, lower.find(k));
    }
    if (keyword == std::wstring::npos) {
        return L"";
    }
    auto digit = [&](size_t i) { return i < all.size() && all[i] >= L'0' && all[i] <= L'9'; };
    auto word = [&](size_t i) { return i < all.size() && (iswalnum(all[i]) || all[i] == L'%'); };
    std::vector<std::pair<size_t, std::wstring>> found;
    size_t i = 0;
    while (i < all.size()) {
        // A number starts after a non-word character that isn't part of another number (+48, 12.50, 1,5).
        bool starts = digit(i) && (i == 0 || !(word(i - 1) || all[i - 1] == L'+' ||
                                               ((all[i - 1] == L'.' || all[i - 1] == L',') && digit(i - 2))));
        if (!starts) {
            i++;
            continue;
        }
        size_t start = i;
        std::wstring digits;
        while (true) {
            size_t group = i;
            while (digit(i)) {
                digits += all[i++];
            }
            // Groups of three are joined: "123 456", "123-456".
            if (i - group == 3 && (all[i] == L' ' || all[i] == L'-') && digit(i + 1) && digit(i + 3) && !digit(i + 4)) {
                i++;
                continue;
            }
            break;
        }
        // Ends at a non-word character, not in the middle of 12.50, 10:30 or 25%.
        bool ends = !word(i) && !((all[i] == L'.' || all[i] == L',' || all[i] == L':') && digit(i + 1));
        if (ends && digits.size() >= 4 && digits.size() <= 8) {
            found.push_back({start, digits});
        }
    }
    for (auto& [at, digits] : found) {
        if (at > keyword) return digits;
    }
    return found.size() == 1 ? found[0].second : L"";
}

// "Copy" in the Windows display language: the Copy item of the standard edit-box context menu
// (user32.dll menu 1, item id WM_COPY), without the '&' and the "\tCtrl+C". English if not found.
const std::wstring& SystemCopyWord() {
    static const std::wstring word = [] {
        std::wstring result = L"Copy";
        if (HMENU menu = LoadMenuW(GetModuleHandleW(L"user32.dll"), MAKEINTRESOURCEW(1))) {
            wchar_t buf[64] = {};
            HMENU sub = GetSubMenu(menu, 0);
            if (sub && GetMenuStringW(sub, WM_COPY, buf, ARRAYSIZE(buf), MF_BYCOMMAND) > 0) {
                std::wstring text;
                for (auto c : std::wstring(buf)) {
                    if (c == L'\t') break;
                    if (c != L'&') text += c;
                }
                while (!text.empty() && iswspace(text.back())) text.pop_back();
                if (!text.empty()) result = text;
            }
            DestroyMenu(menu);
        }
        return result;
    }();
    return word;
}

std::wstring CopyWord() {
    return g_settings.copyInSystemLanguage ? SystemCopyWord() : L"Copy";
}

// The app's own copy button (Phone Link has one for codes): then the mod adds none.
bool HasCopyButton(const std::vector<std::wstring>& buttons, const std::wstring& code) {
    for (auto name : buttons) {
        for (auto& c : name) c = towlower(c);
        std::wstring digits;
        for (auto c : name) if (iswdigit(c)) digits += c;
        std::wstring word = SystemCopyWord();
        for (auto& c : word) c = towlower(c);
        if (name.find(L"cop") != std::wstring::npos || name.find(L"kopi") != std::wstring::npos ||
            name.find(word) != std::wstring::npos ||
            (!code.empty() && digits.find(code) != std::wstring::npos)) {
            return true;
        }
    }
    return false;
}

bool CopyText(HWND hwnd, const std::wstring& text) {
    if (!OpenClipboard(hwnd)) return false;
    EmptyClipboard();
    bool ok = false;
    if (HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, (text.size() + 1) * sizeof(wchar_t))) {
        memcpy(GlobalLock(memory), text.c_str(), (text.size() + 1) * sizeof(wchar_t));
        GlobalUnlock(memory);
        ok = SetClipboardData(CF_UNICODETEXT, memory) != nullptr;
        if (!ok) GlobalFree(memory);
    }
    CloseClipboard();
    return ok;
}

// Notification cooldown, inspired by Android's: an app's first notification sounds at full volume, the next one within
// a minute at 30%, and then those less than 10 seconds apart not at all. Only notifications that may sound count
// (MaySound), also when another card's sound was played. Reminders, alarms and calls are never quieted.
struct Cooldown {
    std::wstring app;
    ULONGLONG lastAt;  // its last notification that counted
    float volume;      // and what that one got: 1, kQuietVolume or 0
    bool answered = false;  // its card was used since: the next one is at full volume again
};
std::vector<Cooldown> g_cooldowns;  // card thread; an app without one is at full volume
constexpr ULONGLONG kCooldownMs = 60 * 1000;
constexpr ULONGLONG kBurstMs = 10 * 1000;
constexpr ULONGLONG kSoundGapMs = 1000;
constexpr float kQuietVolume = 0.3f;

// The volume of an app's next notification (0 silent).
float NextVolume(Cooldown& app, ULONGLONG now) {
    ULONGLONG since = now - app.lastAt;
    if (since < kSoundGapMs) {
        return 0;  // one sound a second at most, and this one doesn't count
    }
    app.volume = since >= kCooldownMs || app.answered ? 1 : since < kBurstMs && app.volume < 1 ? 0 : kQuietVolume;
    app.lastAt = now;
    app.answered = false;
    return app.volume;
}

float CooldownVolume(const Card& card, ULONGLONG now) {
    if (!g_settings.soundCooldown || card.waitsForUser) {
        return 1;
    }
    std::erase_if(g_cooldowns, [&](const Cooldown& c) { return now - c.lastAt >= kCooldownMs; });
    for (Cooldown& c : g_cooldowns) {
        if (_wcsicmp(c.app.c_str(), card.info.app.c_str()) == 0) {
            return NextVolume(c, now);
        }
    }
    g_cooldowns.push_back({card.info.app, now, 1});
    return 1;
}

// Opening a card, pressing its button or replying: the user is on it, so the app's next one is at full volume.
void EndCooldown(const Card& card) {
    for (Cooldown& c : g_cooldowns) {
        c.answered |= _wcsicmp(c.app.c_str(), card.info.app.c_str()) == 0;
    }
}

// The card a new one stacks onto: the newest card of the same app (of any app with "From any app") if it came within
// the stacking time and still shows, or went just now because the app replaced its toast (Discord updates a toast in
// place for messages sent in a row). Like a phone's banner, the newest message takes the place and the timer starts
// over. Reminders, alarms and calls never stack; a card being typed into, with its mute list open or with a code to
// copy keeps its place, and the new card starts a stack of its own.
Card* StackFront(const Card& card, ULONGLONG now) {
    if (!g_settings.stackMode || card.waitsForUser) {
        return nullptr;
    }
    for (auto it = g_cards.rbegin(); it != g_cards.rend(); ++it) {
        Card& c = *it;
        bool showing = !c.goneAt || (c.vanished && now - c.goneAt < kVanishedMs);
        // Cards that stay and cards that leave by themselves don't mix: the first would leave with the second.
        if (c.foldedAt || !showing || c.waitsForUser || c.info.stays != card.info.stays ||
            (g_settings.stackMode == 1 && _wcsicmp(c.info.app.c_str(), card.info.app.c_str()) != 0)) {
            continue;
        }
        bool busy = c.info.inputFocused || c.muteOpen || c.mutedAt || c.copiedAt || !c.code.empty();
        return (c.info.stays || now - c.shownAt <= g_settings.stackWindowMs) && !busy ? &c : nullptr;
    }
    return nullptr;
}

// Cards that went with their toast, for a moment longer than they can be seen: when an app replaces its toast slowly, the
// new card still counts on from the old one.
struct WentWithToast {
    std::wstring app;
    int burst;
    ULONGLONG shownAt, goneAt;
};
std::vector<WentWithToast> g_wentWithToast;  // card thread

// How many notifications in a row a new card follows when the card before it is gone already, 0 for none.
int BurstBefore(const Card& card, ULONGLONG now) {
    auto sameStack = [&](const std::wstring& app) { return g_settings.stackMode == 2 || _wcsicmp(app.c_str(), card.info.app.c_str()) == 0; };
    std::erase_if(g_wentWithToast, [&](const WentWithToast& w) { return now - w.goneAt >= kVanishedMs; });
    if (!g_settings.stackMode || card.waitsForUser ||
        std::any_of(g_cards.begin(), g_cards.end(), [&](const Card& c) { return !c.goneAt && !c.waitsForUser && c.info.stays == card.info.stays && sameStack(c.info.app); })) {
        return 0;
    }
    auto it = std::find_if(g_wentWithToast.rbegin(), g_wentWithToast.rend(),
                           [&](const WentWithToast& w) { return sameStack(w.app) && now - w.shownAt <= g_settings.stackWindowMs; });
    if (it == g_wentWithToast.rend()) {
        return 0;
    }
    int burst = it->burst;
    g_wentWithToast.erase(std::next(it).base());
    return burst;
}

// A card for a toast, with the settings and the app's rule applied (not laid out yet).
Card NewCard(const ToastInfo& info) {
    AppRule rule = RuleFor(info.app);
    Card card;
    card.info = info;
    if (!g_settings.showActions || !rule.buttons) {
        card.info.buttons.clear();
    }
    if (!g_settings.showActions || !rule.replyBox) {
        card.info.hasInput = false;
    }
    if (g_settings.showActions && rule.buttons && g_settings.copyCodes) {
        std::wstring code = FindCode(info.title, info.text);
        if (!code.empty() && !HasCopyButton(card.info.buttons, code)) {
            card.code = code;
            card.copyButton = (int)card.info.buttons.size();
            card.info.buttons.push_back(CopyWord() + L" " + code);
            Wh_Log(L"Code found: copy button");
        }
    }
    card.showAvatar = g_settings.showAvatars && rule.avatar;
    card.waitsForUser = card.info.priority;
    card.info.priority = card.info.priority && g_settings.highlightPriority;  // drawn with the outline
    return card;
}

bool Skipped(const std::wstring& id) {
    return std::find(g_skipped.begin(), g_skipped.end(), id) != g_skipped.end();
}

// The app's rule or a mute from a card's moon button: its toasts get no cards.
bool NoCards(const std::wstring& app) {
    return RuleFor(app).mute || AppMuted(app);
}

bool HadCard(long long serial) {
    return std::find(g_hadCard.begin(), g_hadCard.end(), serial) != g_hadCard.end();
}

void GotCard(const ToastInfo& info) {
    if (g_hadCard.size() >= 2000) {
        g_hadCard.erase(g_hadCard.begin(), g_hadCard.begin() + 1000);
    }
    g_hadCard.push_back(info.serial);
    HistoryOutcome(info.serial, L"shown", info.twin);
}

// Phone Link duplicates (fork): one card for the two copies of a message (ToastInfo::twin). A copy goes without a card
// only when the other one had a card or gets it now, so a muted, withdrawn or held copy never takes the message with
// it.
//
// The phone's copy: does the PC's have the card, or get it with this snapshot?
bool PcCopyShows(const ToastInfo& phone, const std::vector<ToastInfo>& snapshot) {
    if (phone.source != kPhoneLink || !phone.twin) {
        return false;
    }
    return HadCard(phone.twin) || std::any_of(snapshot.begin(), snapshot.end(), [&](const ToastInfo& t) {
               return t.serial == phone.twin && !Skipped(t.id) && !NoCards(t.app);
           });
}

// The PC's copy, when the phone's had a card first: it takes that card over in place: same spot, same stack count, no
// sound and no cooldown step, but its own text, buttons and reply box, so clicks and replies go to the app on this PC.
// Not a card that is gone or in use (typed into, mute list open, a code copied, folded into a newer one): the PC's copy
// then gets none, as the message was shown.
void PairCards(const std::vector<ToastInfo>& snapshot, ULONGLONG now) {
    for (auto& info : snapshot) {
        if (info.source != kNative || !info.twin || !HadCard(info.twin)) {
            continue;
        }
        auto phone = std::find_if(g_cards.begin(), g_cards.end(), [&](const Card& c) {
            return c.info.serial == info.twin;
        });
        bool usable = phone != g_cards.end() && !phone->goneAt && !phone->foldedAt && !phone->info.inputFocused &&
                      phone->info.inputValue.empty() && !phone->muteOpen && !phone->mutedAt && !phone->copiedAt &&
                      !phone->waitsForUser;
        if (HadCard(info.serial)) {
            // Both got a card before the PC's copy was in the database: the phone's goes.
            if (usable) {
                phone->goneAt = now;
                g_skipped.push_back(phone->info.id);
                HistoryOutcome(info.twin, L"replaced", info.serial);
            }
            continue;
        }
        if (Skipped(info.id) || NoCards(info.app)) {
            continue;  // muted: the phone's card stays (see ApplySnapshot)
        }
        if (!usable) {
            g_skipped.push_back(info.id);
            HistoryOutcome(info.serial, L"duplicate", info.twin);
            continue;
        }
        Card card = NewCard(info);
        card.shownAt = phone->shownAt;
        card.top = phone->top;
        card.burst = phone->burst;
        for (auto& c : g_cards) {
            if (c.foldedInto == phone->info.id) {
                c.foldedInto = info.id;  // the cards folded behind it stay behind it
            }
        }
        g_skipped.push_back(phone->info.id);
        HistoryOutcome(info.twin, L"replaced", info.serial);
        GotCard(info);
        LayoutCard(card);
        TakeOver(card, *phone, now);
        ReleaseCard(*phone);
        *phone = std::move(card);
        Wh_Log(L"Duplicate: %s took over the Phone Link card", info.app.c_str());
    }
}

void SendCommand(const ToastInfo& info, Action action, int index = 0) {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_commands.push_back({info, action, index, action == Action::Button ? info.inputValue : L""});
    SetEvent(g_wakeEvent);
}

void ApplySnapshot() {
    std::vector<ToastInfo> snapshot;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        snapshot = g_snapshot;
    }
    ULONGLONG now = NowMs();
    PairCards(snapshot, now);
    for (auto& card : g_cards) {
        // A card being typed into stays until the typing ends (EndTyping applies the snapshot again).
        // A just-muted card keeps its note for kMutedMs (Render closes it).
        bool live = card.info.inputFocused || card.mutedAt ||
                    std::any_of(snapshot.begin(), snapshot.end(), [&](const ToastInfo& t) { return t.id == card.info.id; });
        if (!live && !card.goneAt) {
            card.goneAt = now;
            card.vanished = true;
        }
    }
    // Toasts that get no card (muted apps, cards pushed out by "Most cards at once") are remembered while the
    // banner still has them, so they don't come back on the next snapshot.
    std::erase_if(g_skipped, [&](const std::wstring& id) {
        return std::none_of(snapshot.begin(), snapshot.end(), [&](const ToastInfo& t) { return t.id == id; });
    });
    std::vector<std::pair<const ToastInfo*, float>> sounds;  // new cards' toasts that may sound, their cooldown volume
    for (auto& info : snapshot) {
        bool have = std::any_of(g_cards.begin(), g_cards.end(), [&](const Card& c) { return c.info.id == info.id; });
        if (have || Skipped(info.id)) {
            continue;
        }
        if (NoCards(info.app)) {
            g_skipped.push_back(info.id);
            HistoryOutcome(info.serial, L"muted");
            continue;
        }
        if (PcCopyShows(info, snapshot)) {
            g_skipped.push_back(info.id);
            HistoryOutcome(info.serial, L"duplicate", info.twin);
            continue;
        }
        // A new stack follows the cursor's monitor and the current theme; a growing one stays where it is.
        if (std::all_of(g_cards.begin(), g_cards.end(), [](const Card& c) { return c.goneAt; })) {
            POINT cursor{};
            GetCursorPos(&cursor);
            g_monitor = g_settings.cursorMonitor ? MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY) : nullptr;
            g_theme = CurrentTheme();
        }
        Card card = NewCard(info);
        card.shownAt = now;
        GotCard(info);
        if (Card* front = StackFront(card, now)) {
            // The older card folds behind the new one (it stays in the notification center, and the banner may
            // still list it: no card of its own again).
            card.burst = front->burst + 1;
            if (!front->goneAt) {
                g_skipped.push_back(front->info.id);
            }
            front->goneAt = now;  // removed once it has sunk in (also one whose toast the app just replaced)
            front->foldedAt = now;
            front->foldedInto = card.info.id;
            Wh_Log(L"Stacked %s: %d in a row", card.info.app.c_str(), card.burst);
        } else {
            card.burst += BurstBefore(card, now);
        }
        LayoutCard(card);
        g_cards.push_back(card);
        if (g_settings.soundMode == 0 && MaySound(info)) {
            sounds.push_back({&info, CooldownVolume(card, now)});
        }
    }
    // One sound for cards that come together: the loudest the cooldown allows (one that fails turns to the next).
    std::stable_sort(sounds.begin(), sounds.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    for (auto& [info, volume] : sounds) {
        if (volume <= 0) {
            Wh_Log(L"Card sound skipped (cooldown)");
            break;
        }
        if (PlayCardSound(*info, g_settings.soundFile, g_settings.chime, volume)) {
            break;
        }
    }
    // Over the limit, the oldest cards still showing fade out. Not reminders, alarms and calls: their banner is hidden
    // too, so they would vanish while still waiting to be handled.
    int showing = (int)std::count_if(g_cards.begin(), g_cards.end(), [](const Card& c) { return !c.goneAt; });
    for (auto& card : g_cards) {
        if (showing <= g_settings.maxCards) {
            break;
        }
        if (!card.goneAt && !card.waitsForUser) {
            card.goneAt = now;
            g_skipped.push_back(card.info.id);
            showing--;
        }
    }
    // The worker would keep these for good: folded behind another card, over the limit, or without a card from the start.
    for (auto& info : snapshot) {
        if (info.stays && Skipped(info.id)) {
            SendCommand(info, Action::Forget);
        }
    }
}

ID2D1SolidColorBrush* Brush(UINT32 rgb, float alpha) {
    ID2D1SolidColorBrush* brush = nullptr;
    D2D1_COLOR_F color{((rgb >> 16) & 0xff) / 255.0f, ((rgb >> 8) & 0xff) / 255.0f, (rgb & 0xff) / 255.0f, alpha};
    g_target->CreateSolidColorBrush(&color, nullptr, &brush);
    return brush;
}

// Corners that stay round on a card that is narrowed more than flattened, or smaller than they are.
D2D1_ROUNDED_RECT Rounded(D2D1_RECT_F rect, float radius) {
    D2D1_MATRIX_3X2_F m;
    g_target->GetTransform(&m);
    float seen = std::min({radius * std::max(m._11, m._22), (rect.right - rect.left) / 2 * m._11, (rect.bottom - rect.top) / 2 * m._22});
    return {rect, seen / m._11, seen / m._22};
}

void FillRounded(D2D1_RECT_F rect, float radius, UINT32 rgb, float alpha) {
    if (ID2D1SolidColorBrush* brush = Brush(rgb, alpha)) {
        D2D1_ROUNDED_RECT rounded = Rounded(rect, radius);
        g_target->FillRoundedRectangle(&rounded, brush);
        brush->Release();
    }
}

void StrokeRounded(D2D1_RECT_F rect, float radius, UINT32 rgb, float alpha, float width) {
    if (ID2D1SolidColorBrush* brush = Brush(rgb, alpha)) {
        D2D1_RECT_F inner{rect.left + width / 2, rect.top + width / 2, rect.right - width / 2, rect.bottom - width / 2};
        D2D1_ROUNDED_RECT rounded = Rounded(inner, radius);
        g_target->DrawRoundedRectangle(&rounded, brush, width);
        brush->Release();
    }
}

void DrawString(const std::wstring& text, IDWriteTextFormat* format, D2D1_RECT_F box, UINT32 rgb, float alpha) {
    if (ID2D1SolidColorBrush* ink = Brush(rgb, alpha)) {
        g_target->DrawText(text.c_str(), (UINT32)text.size(), format, &box, ink, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        ink->Release();
    }
}

D2D1_RECT_F Offset(D2D1_RECT_F rect, float x, float y) {
    return {rect.left + x, rect.top + y, rect.right + x, rect.bottom + y};
}

void GlassFrame();
void HideGlass();
RECT GlassPlace();

////////////////////////////////////////////////////////////////////////////////
// Glass (fork): what the cards are made of. The card window keeps handling the mouse and the keyboard, but in glass it
// is only a shape nobody can see (DrawHitShape); what it would have shown is a texture in a second, click-through
// window right under it, over a sheet of glass for every card:
//
// * Lens: the screen behind the cards (Desktop Duplication), blurred, tinted and bent at the edges by a shader.
//   The glass window is kept out of screen captures, or it would see itself; so it isn't in screenshots either.
// * Blur: Windows' own blurred backdrop (HostBackdropBrush, Windows 11), clipped to each card, with the same tint and
//   rim on top. Used when the screen can't be captured, or when chosen.
//
// Not Windows.Graphics.Capture for the lens: as of Windows 11 26H2 every capture leaves some 30 MB of video memory
// behind in the process (a 4K monitor's picture), and it can put a yellow frame around the screen.
//
// Neither when Windows' transparency effects are off, with high contrast or on battery saver, or when anything here
// fails: then the cards are solid, drawn as before. Everything runs on the card thread, and the screen is only captured
// while cards show.

namespace wf = winrt::Windows::Foundation;
namespace wuc = winrt::Windows::UI::Composition;
namespace wge = winrt::Windows::Graphics::Effects;

// Interop interfaces that Windhawk's headers don't have.
MIDL_INTERFACE("29E691FA-4567-4DCA-B319-D0F207EB6807")
IGlassDesktopInterop : public IUnknown {  // ICompositorDesktopInterop
    virtual HRESULT STDMETHODCALLTYPE CreateDesktopWindowTarget(HWND hwnd, BOOL topmost, void** result) = 0;
    virtual HRESULT STDMETHODCALLTYPE EnsureOnThread(DWORD threadId) = 0;
};
__CRT_UUID_DECL(IGlassDesktopInterop, 0x29E691FA, 0x4567, 0x4DCA, 0xB3, 0x19, 0xD0, 0xF2, 0x07, 0xEB, 0x68, 0x07)

MIDL_INTERFACE("2FC57384-A068-44D7-A331-30982FCF7177")
IGlassEffectInterop : public IUnknown {  // IGraphicsEffectD2D1Interop
    virtual HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR name, UINT* index, int* mapping) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) = 0;
};
__CRT_UUID_DECL(IGlassEffectInterop, 0x2FC57384, 0xA068, 0x44D7, 0xA3, 0x31, 0x30, 0x98, 0x2F, 0xCF, 0x71, 0x77)

// Direct2D's saturation effect, described to the compositor: Windows' blur alone looks washed out under the tint.
struct SaturationEffect
    : winrt::implements<SaturationEffect, wge::IGraphicsEffect, wge::IGraphicsEffectSource, IGlassEffectInterop> {
    SaturationEffect(wge::IGraphicsEffectSource source, float amount) : source_(std::move(source)), amount_(amount) {}
    winrt::hstring Name() const { return name_; }
    void Name(winrt::hstring const& name) { name_ = name; }
    HRESULT STDMETHODCALLTYPE GetEffectId(GUID* id) noexcept override {
        *id = {0x5cb2d9cf, 0x327d, 0x459f, {0xa0, 0xce, 0x40, 0xc0, 0xb2, 0x08, 0x6b, 0xf7}};  // CLSID_D2D1Saturation
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetNamedPropertyMapping(LPCWSTR, UINT*, int*) noexcept override { return E_INVALIDARG; }
    HRESULT STDMETHODCALLTYPE GetPropertyCount(UINT* count) noexcept override {
        *count = 1;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetProperty(UINT index, void** value) noexcept override {
        if (index) {
            return E_BOUNDS;
        }
        try {
            *value = winrt::detach_abi(wf::PropertyValue::CreateSingle(amount_).as<wf::IPropertyValue>());
            return S_OK;
        } catch (...) {
            return winrt::to_hresult();
        }
    }
    HRESULT STDMETHODCALLTYPE GetSource(UINT index, void** source) noexcept override {
        if (index) {
            return E_BOUNDS;
        }
        winrt::copy_to_abi(source_, *source);
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetSourceCount(UINT* count) noexcept override {
        *count = 1;
        return S_OK;
    }

   private:
    winrt::hstring name_ = L"Saturate";
    wge::IGraphicsEffectSource source_;
    float amount_;
};

constexpr wchar_t kGlassClass[] = L"NotificationStacksGlass";
constexpr int kMaxShapes = 48;            // sheets of glass at once: ten cards, the edges behind them, cards folding
constexpr float kGlassMargin = 24;        // room for the shadow around the card window, in card units
constexpr float kGlassPad = 48;           // how far beside the glass window the lens sees, in card units
constexpr DWORD kFirstFrameMs = 150;      // how long new cards wait for the first picture of the screen

const char kGlassShader[] = R"(
cbuffer P : register(b0) {
    float2 win, texSize;          // glass window; the captured part of the screen
    float2 org, step_;            // the window's place in that; blur direction in texture units
    float2 contentOrg, contentSize;
    float scale, lens, tint, bend;
    float sigma, light, count, unused;
    float4 color;                 // tint color
    float4 shapes[144];           // each: center, half size | scale, radius, hover, alpha | darker, clip top, bottom, behind
};
Texture2D screen : register(t0);
Texture2D blurred : register(t1);
Texture2D content : register(t2);
SamplerState smp : register(s0);

struct V { float4 pos : SV_Position; float2 uv : TEXCOORD; };
V VS(uint id : SV_VertexID) {
    V v; v.uv = float2((id << 1) & 2, id & 2);
    v.pos = float4(v.uv * float2(2, -2) + float2(-1, 1), 0, 1);
    return v;
}
// A picture of the screen comes as the monitor's panel has it: turned, if the monitor is. Here org is the part's place on
// the monitor, win the monitor's size and count how it is turned (DXGI_MODE_ROTATION).
float4 Turn(V v) : SV_Target {
    int2 at = int2(v.pos.xy) + int2(org), last = int2(win) - 1;
    int turn = (int)count;
    at = turn == 2 ? int2(at.y, last.x - at.x) : turn == 3 ? last - at : turn == 4 ? int2(last.y - at.y, at.x) : at;
    return float4(screen.Load(int3(at, 0)).rgb, 1);
}
// The captured screen at a quarter of its size.
float4 Shrink(V v) : SV_Target {
    float2 px = 1 / texSize;
    float3 c = screen.SampleLevel(smp, v.uv + px * float2(-1, -1), 0).rgb + screen.SampleLevel(smp, v.uv + px * float2(1, -1), 0).rgb
             + screen.SampleLevel(smp, v.uv + px * float2(-1, 1), 0).rgb + screen.SampleLevel(smp, v.uv + px * float2(1, 1), 0).rgb;
    return float4(c / 4, 1);
}
float4 Blur(V v) : SV_Target {
    float3 sum = 0; float total = 0;
    int n = min((int)ceil(sigma * 2.6), 48);
    for (int i = -n; i <= n; i++) {
        float w = exp(-0.5 * i * i / (sigma * sigma));
        sum += blurred.SampleLevel(smp, v.uv + step_ * i, 0).rgb * w; total += w;
    }
    return float4(sum / total, 1);
}
// Draws only where the new picture of the screen differs from the last one, to count those pixels.
float4 Differs(V v) : SV_Target {
    int3 at = int3(v.pos.xy, 0);
    if (all(abs(screen.Load(at).rgb - blurred.Load(at).rgb) < 0.002)) discard;
    return 1;
}
float Sd(float2 p, float2 h, float rad) {
    rad = min(rad, min(h.x, h.y));
    float2 q = abs(p) - h + rad;
    return length(max(q, 0)) + min(max(q.x, q.y), 0) - rad;
}
// Which way is out. From a rounder rectangle than the drawn one, so that there is no seam in the corners.
float2 Out(float2 p, float2 h, float rad) {
    float2 s = p < 0 ? -1 : 1;
    rad = clamp(rad, 0, min(h.x, h.y) - 1);
    float2 q = abs(p) - h + rad;
    if (q.x > 0 && q.y > 0) return s * normalize(q);
    return q.x > q.y ? float2(s.x, 0) : float2(0, s.y);
}
float3 Lin(float3 c) { return pow(max(c, 0), 2.2); }
float3 Gam(float3 c) { return pow(max(c, 0), 1 / 2.2); }
float Luma(float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }
float3 Sharp(float2 p) { return screen.SampleLevel(smp, (p + org) / texSize, 0).rgb; }
float3 Soft(float2 p) { return blurred.SampleLevel(smp, (p + org) / texSize, 0).rgb; }

float4 Main(V v) : SV_Target {
    float2 p = v.pos.xy;
    float4 o = 0;  // premultiplied
    int n = (int)count;
    [loop] for (int s = 0; s < n; s++) {
        float4 a = shapes[s * 3], b = shapes[s * 3 + 1], c = shapes[s * 3 + 2];
        if (c.w > 0) continue;  // folded edges cast none
        float2 q = p - a.xy - float2(0, 4 * scale);
        if (any(abs(q) > a.zw + 23 * scale)) continue;
        float at = p.y - 4 * scale, d = max(Sd(q, a.zw, b.y), max(c.y - at, at - c.z));  // of the part that shows
        o.a = max(o.a, 0.34 * b.w * exp(-max(d, 0) / (7 * scale)) * saturate(3.2 - d / (7 * scale)));
    }
    [loop] for (int i = 0; i < n; i++) {
        float4 a = shapes[i * 3], b = shapes[i * 3 + 1], sh = shapes[i * 3 + 2];
        float2 q = p - a.xy;
        if (any(abs(q) > a.zw + 1)) continue;
        float rad = b.y, sc = scale * b.x;
        float d = Sd(q, a.zw, rad);
        float mask = saturate(0.5 - d) * b.w * step(sh.y, p.y) * step(p.y, sh.z);
        if (mask <= 0) continue;
        float bezel = 16 * sc;
        float2 nrm = Out(q, a.zw, max(rad, bezel));
        float t = saturate(-d / bezel), edge = 1 - t;  // t: 0 at the edge, 1 where the glass is flat
        // Lit from the top left, and on the far side; a thin bright line just inside the edge.
        float lit = pow(abs(dot(nrm, normalize(float2(0.55, 0.84)))), 2.5);
        float hair = saturate(1.35 * sc - abs(d + 0.75 * sc)) * 0.9;
        float glow = exp(d / (5 * sc)) * (0.35 + 0.65 * lit);
        float rim = 0.7 * (hair * (0.16 + 0.84 * lit) + glow * 0.16);
        float4 c;
        if (lens > 0.5) {
            // A rounded glass edge: the closer to the rim, the further in the light comes from. Red bends less than blue.
            float off = bend * b.x * (1 - sqrt(saturate(1 - edge * edge)));
            float3 clear = float3(Sharp(p - nrm * off * 0.9).r, Sharp(p - nrm * off).g, Sharp(p - nrm * off * 1.1).b);
            float3 x = lerp(clear, Soft(p - nrm * off), smoothstep(0, 0.75, t));
            x = max(lerp(Luma(x).xxx, x, lerp(1.12, 1.5, smoothstep(0, 0.8, t))), 0);
            x = lerp(x, color.rgb, saturate(tint * lerp(0.45, 1, smoothstep(0, 0.7, t)) + sh.x));
            // What is behind is held to where the text stays readable: dark enough for light text, light enough for dark.
            float3 l = Lin(x);
            float y = Luma(l), flat_ = smoothstep(0.1, 0.6, t);
            if (light < 0.5) {
                float cap = lerp(0.35, 0.08, flat_), knee = cap * 0.45;
                if (y > knee) l *= (knee + (cap - knee) * (1 - exp(-(y - knee) / (cap - knee)))) / y;
            } else {
                float least = lerp(0.12, 0.34, flat_), knee = least * 1.6;
                if (y < knee) l = lerp(l, 1, (least + y / knee * (knee - least) - y) / (1 - y));
            }
            x = Gam(l);
            float3 tone = lerp(1, saturate(Soft(p - nrm * bend) * 1.6 + 0.25), 0.45);  // the rim takes the colors behind
            c = float4(saturate(x + tone * rim), 1);
        } else {
            float k = saturate(tint + sh.x);
            c = float4(color.rgb * k, k) * (1 - saturate(rim)) + saturate(rim);
        }
        c = lerp(c, light > 0.5 ? float4(0, 0, 0, 1) : 1, 0.06 * b.z);                                // under the mouse
        if (light > 0.5) c = lerp(c, float4(0, 0, 0, 1), 0.16 * saturate(1.2 - abs(d + 0.4)));  // white on white needs an edge
        o = lerp(o, c, mask);
    }
    float2 at = p - contentOrg;
    float4 text = all(at >= 0) && all(at < contentSize) ? content.Load(int3(at, 0)) : 0;
    return text + o * (1 - text.a);
}
)";

struct GlassParams {
    float win[2], texSize[2];
    float org[2], step[2];
    float contentOrg[2], contentSize[2];
    float scale, lens, tint, bend;
    float sigma, light, count, unused;
    float color[4];
    float shapes[kMaxShapes * 3][4];
};
static_assert(sizeof(GlassParams) % 16 == 0);

// A sheet of glass, in pixels of the card window's picture.
struct GlassShape {
    float x, y, halfWidth, halfHeight;
    float scale, radius, hover, alpha;
    float darker, clipTop, clipBottom, behind;  // behind: an edge of a folded card, only seen outside the top one
};
constexpr float kNoClip = 1e6f;

struct GlassTexture {
    winrt::com_ptr<ID3D11Texture2D> texture;
    winrt::com_ptr<ID3D11ShaderResourceView> view;
    winrt::com_ptr<ID3D11RenderTargetView> target;
    UINT width = 0, height = 0;

    void Make(ID3D11Device* device, UINT w, UINT h, DXGI_FORMAT format = DXGI_FORMAT_B8G8R8A8_UNORM) {
        if (texture && width == w && height == h) {
            return;
        }
        *this = {};
        D3D11_TEXTURE2D_DESC desc{w, h, 1, 1, format, {1, 0}, D3D11_USAGE_DEFAULT,
                                  D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET, 0, 0};
        winrt::check_hresult(device->CreateTexture2D(&desc, nullptr, texture.put()));
        winrt::check_hresult(device->CreateShaderResourceView(texture.get(), nullptr, view.put()));
        winrt::check_hresult(device->CreateRenderTargetView(texture.get(), nullptr, target.put()));
        width = w;
        height = h;
    }
};

// Windows.UI.Composition needs a dispatcher queue on its thread; it runs off the card thread's message
// loop. One for as long as the thread runs, however often the glass is made anew: a thread can't have two, and ending
// one means handling messages until it is done, which mustn't happen in the middle of drawing. Neither this nor the
// glass is destroyed when Explorer exits without unloading the mod: their thread is gone by then.
[[clang::no_destroy]] winrt::Windows::System::DispatcherQueueController g_glassQueue{nullptr};

void StartGlassQueue() {
    if (g_glassQueue) {
        return;
    }
    using CreateQueue = HRESULT(WINAPI*)(DispatcherQueueOptions, void**);
    static const auto create = [] {
        HMODULE messaging = LoadLibraryExW(L"CoreMessaging.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        return messaging ? (CreateQueue)(void*)GetProcAddress(messaging, "CreateDispatcherQueueController") : nullptr;
    }();
    winrt::check_pointer(create);
    winrt::check_hresult(create({sizeof(DispatcherQueueOptions), DQTYPE_THREAD_CURRENT, DQTAT_COM_NONE}, winrt::put_abi(g_glassQueue)));
}

// At the end of the card thread, once its windows are gone.
void EndGlassQueue() {
    if (!g_glassQueue) {
        return;
    }
    try {
        auto done = g_glassQueue.ShutdownQueueAsync();
        while (done.Status() == wf::AsyncStatus::Started) {  // it may still run the mod's code until then
            MsgWaitForMultipleObjects(0, nullptr, FALSE, 50, QS_ALLINPUT);
            MSG msg;
            while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
                DispatchMessage(&msg);
            }
        }
    } catch (...) {
        Wh_Log(L"Ending the glass queue: %08X", (unsigned)winrt::to_hresult());
    }
    g_glassQueue = nullptr;
}

// Owned by the card thread, which waits on it (see UiThread).
HANDLE g_lookTimer = nullptr;  // when to look for a new picture: ordinary timeouts are 16 ms steps, too coarse for 60 a second

// Everything the glass needs. Made on the card thread; its functions throw.
struct Glass {
    winrt::com_ptr<ID3D11Device> device;
    winrt::com_ptr<ID3D11DeviceContext> context;
    winrt::com_ptr<ID3D11VertexShader> vertexShader;
    winrt::com_ptr<ID3D11PixelShader> turn, shrink, blur, main, differs;
    winrt::com_ptr<ID3D11SamplerState> sampler;
    winrt::com_ptr<ID3D11RasterizerState> scissor;
    winrt::com_ptr<ID3D11Buffer> constants;
    winrt::com_ptr<IDXGISwapChain1> swapChain;
    GlassTexture content, screen, fresh, scratch, small[2];  // the last two pictures of the screen, and working space
    winrt::com_ptr<ID3D11Query> anyPixel;
    // A picture being compared with the one shown (see CompareFrame).
    HANDLE compared = nullptr;     // set when the graphics card is done; the card thread waits on it (see UiThread)
    RECT comparedPart{};
    bool comparing = false;       // not another one until then
    bool comparisonHolds = false;  // false when the pictures were replaced meanwhile
    ULONGLONG comparingSince = 0, settledAt = 0;  // settledAt: since when the cards don't move (NowMs)

    HWND window = nullptr;
    bool ready = false;  // the device and the window are complete
    wuc::Compositor compositor{nullptr};
    wuc::Desktop::DesktopWindowTarget target{nullptr};
    wuc::ContainerVisual root{nullptr}, backdrops{nullptr};
    wuc::SpriteVisual picture{nullptr};
    wuc::CompositionBrush backdropBrush{nullptr};
    struct Backdrop {
        wuc::ContainerVisual clipBox{nullptr};
        wuc::InsetClip clip{nullptr};
        wuc::SpriteVisual sprite{nullptr};
        wuc::CompositionRoundedRectangleGeometry shape{nullptr};
    };
    std::vector<Backdrop> sheets;

    winrt::com_ptr<IDXGIOutputDuplication> duplication;  // the monitor's pictures, only while cards show
    DXGI_MODE_ROTATION rotation = DXGI_MODE_ROTATION_IDENTITY;
    ULONGLONG lookedAt = 0;  // when a new picture was last asked for (NowMs)

    Material material = Material::Solid;  // what it is set up for (see Prepare)
    HMONITOR monitor = nullptr;
    RECT place{};                        // what it was set up for
    RECT monitorRect{}, rect{}, seen{};  // the monitor, the glass window, the captured part; on the virtual screen
    std::vector<GlassShape> shapes;      // what is drawn now, back to front
    POINT contentAt{};                   // the card window's picture in the glass window
    SIZE contentSize{};

    ~Glass();
    void Create(HMONITOR onMonitor);
    bool Drives(HMONITOR onMonitor);
    void CreateDevice(HMONITOR onMonitor);
    void CreateGlassWindow();
    void Resize(UINT width, UINT height);
    void Prepare(Material wanted, HMONITOR onMonitor, RECT onScreen);
    void StartCapture();
    void StopCapture() noexcept;
    bool TakeFrame(const RECT* only = nullptr);
    RECT Reach() const;
    void CompareFrame();
    void Compared();
    DWORD LookAgainIn() const;
    RECT Bounds() const;
    void Pass(ID3D11PixelShader* shader, ID3D11RenderTargetView* to, UINT width, UINT height, RECT part, GlassParams& p,
              std::initializer_list<ID3D11ShaderResourceView*> textures);
    void Draw();
    void PlaceBackdrops();
    void Hide();
};
[[clang::no_destroy]] std::unique_ptr<Glass> g_glass;
ULONGLONG g_glassRetryAt = 0;        // it couldn't be made: not again before this tick (GetTickCount64)
constexpr ULONGLONG kGlassRetryMs = 60 * 1000;
int g_lensFails = 0;                 // how often the capture broke while these cards show
constexpr int kLensTries = 8;        // then Windows' blur for them
bool g_glassLost = false;            // it broke while these cards show: they go on solid
bool g_prepareGlass = false;         // the settings changed: set it up again
Material g_material = Material::Solid;  // what the cards are drawn as now

// Handles no messages, so nothing else can run in between.
Glass::~Glass() {
    StopCapture();
    try {
        if (target) {
            target.Root(nullptr);
            target.Close();
        }
    } catch (...) {
        Wh_Log(L"Closing the glass: %08X", (unsigned)winrt::to_hresult());
    }
    try {
        if (compositor) {
            compositor.Close();
        }
    } catch (...) {
        Wh_Log(L"Closing the compositor: %08X", (unsigned)winrt::to_hresult());
    }
    if (window) {
        DestroyWindow(window);
    }
    if (context) {
        context->ClearState();
        context->Flush();
    }
    if (compared) {
        if (comparing) {
            WaitForSingleObject(compared, 200);  // the graphics card still sets it
        }
        CloseHandle(compared);
    }
}

// The adapter and output a monitor is connected to; none for one that isn't there any more.
std::pair<winrt::com_ptr<IDXGIAdapter1>, winrt::com_ptr<IDXGIOutput1>> FindOutput(HMONITOR monitor) {
    winrt::com_ptr<IDXGIFactory1> factory;
    winrt::check_hresult(CreateDXGIFactory1(__uuidof(IDXGIFactory1), factory.put_void()));
    winrt::com_ptr<IDXGIAdapter1> adapter;
    for (UINT a = 0; factory->EnumAdapters1(a, adapter.put()) == S_OK; a++, adapter = nullptr) {
        winrt::com_ptr<IDXGIOutput> output;
        for (UINT o = 0; adapter->EnumOutputs(o, output.put()) == S_OK; o++, output = nullptr) {
            DXGI_OUTPUT_DESC desc;
            if (SUCCEEDED(output->GetDesc(&desc)) && desc.Monitor == monitor) {
                return {adapter, output.try_as<IDXGIOutput1>()};
            }
        }
    }
    return {};
}

// Only the graphics card a monitor is connected to can capture it (a laptop has two).
bool Glass::Drives(HMONITOR onMonitor) {
    auto adapter = FindOutput(onMonitor).first;
    winrt::com_ptr<IDXGIAdapter> own;
    DXGI_ADAPTER_DESC a{}, b{};
    return !adapter || (SUCCEEDED(device.as<IDXGIDevice>()->GetAdapter(own.put())) && SUCCEEDED(own->GetDesc(&a)) &&
                        SUCCEEDED(adapter->GetDesc(&b)) && a.AdapterLuid.LowPart == b.AdapterLuid.LowPart &&
                        a.AdapterLuid.HighPart == b.AdapterLuid.HighPart);
}

void Glass::Create(HMONITOR onMonitor) {
    if (!ready) {
        CreateDevice(onMonitor);
        CreateGlassWindow();
        ready = true;
    }
}

void Glass::CreateDevice(HMONITOR onMonitor) {
    auto adapter = FindOutput(onMonitor).first;
    winrt::check_hresult(D3D11CreateDevice(adapter.get(), adapter ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr,
                                           0, D3D11_SDK_VERSION, device.put(), nullptr, context.put()));
    // Loaded only here: the mod also runs in processes that never draw a card.
    static const auto compile = [] {
        HMODULE compiler = LoadLibraryExW(L"d3dcompiler_47.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        return compiler ? (pD3DCompile)(void*)GetProcAddress(compiler, "D3DCompile") : nullptr;
    }();
    winrt::check_pointer(compile);
    auto build = [&](const char* entry, const char* model) {
        winrt::com_ptr<ID3DBlob> code, errors;
        HRESULT hr = compile(kGlassShader, sizeof(kGlassShader) - 1, "glass", nullptr, nullptr, entry, model,
                             D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, code.put(), errors.put());
        if (FAILED(hr) && errors) {
            Wh_Log(L"Shader %S: %S", entry, (const char*)errors->GetBufferPointer());
        }
        winrt::check_hresult(hr);
        return code;
    };
    auto vs = build("VS", "vs_5_0");
    winrt::check_hresult(device->CreateVertexShader(vs->GetBufferPointer(), vs->GetBufferSize(), nullptr, vertexShader.put()));
    for (auto [entry, shader] : {std::pair{"Turn", &turn}, std::pair{"Shrink", &shrink}, std::pair{"Blur", &blur}, std::pair{"Main", &main}, std::pair{"Differs", &differs}}) {
        auto ps = build(entry, "ps_5_0");
        winrt::check_hresult(device->CreatePixelShader(ps->GetBufferPointer(), ps->GetBufferSize(), nullptr, shader->put()));
    }
    D3D11_SAMPLER_DESC sampling{};
    sampling.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampling.AddressU = sampling.AddressV = sampling.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampling.MaxLOD = D3D11_FLOAT32_MAX;
    winrt::check_hresult(device->CreateSamplerState(&sampling, sampler.put()));
    D3D11_RASTERIZER_DESC raster{};
    raster.FillMode = D3D11_FILL_SOLID;
    raster.CullMode = D3D11_CULL_NONE;
    raster.ScissorEnable = TRUE;
    winrt::check_hresult(device->CreateRasterizerState(&raster, scissor.put()));
    D3D11_BUFFER_DESC buffer{sizeof(GlassParams), D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
    winrt::check_hresult(device->CreateBuffer(&buffer, nullptr, constants.put()));
    D3D11_QUERY_DESC query{D3D11_QUERY_OCCLUSION, 0};
    winrt::check_hresult(device->CreateQuery(&query, anyPixel.put()));
    compared = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    winrt::check_pointer(compared);
    winrt::check_pointer(g_lookTimer);
}

void Glass::CreateGlassWindow() {
    StartGlassQueue();
    compositor = wuc::Compositor();
    // Layered and transparent: clicks beside the cards go to whatever is there.
    window = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW |
                                 WS_EX_NOACTIVATE,
                             kGlassClass, L"", WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, (HINSTANCE)&__ImageBase, nullptr);
    if (!window) {
        winrt::throw_last_error();
    }
    SetLayeredWindowAttributes(window, 0, 255, LWA_ALPHA);
    winrt::check_hresult(compositor.as<IGlassDesktopInterop>()->CreateDesktopWindowTarget(window, TRUE, winrt::put_abi(target)));
    root = compositor.CreateContainerVisual();
    backdrops = compositor.CreateContainerVisual();
    picture = compositor.CreateSpriteVisual();
    root.Children().InsertAtTop(backdrops);
    root.Children().InsertAtTop(picture);
    target.Root(root);
}

void Glass::Resize(UINT width, UINT height) {
    winrt::com_ptr<IDXGIAdapter> adapter;
    winrt::com_ptr<IDXGIFactory2> factory;
    winrt::check_hresult(device.as<IDXGIDevice>()->GetAdapter(adapter.put()));
    winrt::check_hresult(adapter->GetParent(__uuidof(IDXGIFactory2), factory.put_void()));
    DXGI_SWAP_CHAIN_DESC1 desc{};
    desc.Width = width;
    desc.Height = height;
    desc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
    desc.SampleDesc.Count = 1;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.BufferCount = 2;
    desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
    desc.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
    swapChain = nullptr;  // set again once it is on the window
    winrt::com_ptr<IDXGISwapChain1> made;
    winrt::check_hresult(factory->CreateSwapChainForComposition(device.get(), &desc, nullptr, made.put()));
    wuc::ICompositionSurface surface{nullptr};
    winrt::check_hresult(
        compositor.as<ABI::Windows::UI::Composition::ICompositorInterop>()->CreateCompositionSurfaceForSwapChain(
            made.get(), reinterpret_cast<ABI::Windows::UI::Composition::ICompositionSurface**>(winrt::put_abi(surface))));
    auto brush = compositor.CreateSurfaceBrush(surface);
    brush.Stretch(wuc::CompositionStretch::None);
    picture.Brush(brush);
    for (wuc::Visual visual : {wuc::Visual(root), wuc::Visual(backdrops), wuc::Visual(picture)}) {
        visual.Size({(float)width, (float)height});
    }
    swapChain = made;
}

// Sets the glass up for a place on the screen. The window covers the whole height the cards can take, so it neither
// moves nor changes size while they do.
void Glass::Prepare(Material wanted, HMONITOR onMonitor, RECT onScreen) {
    Create(onMonitor);
    shapes.reserve(128);  // AddSheet can't fail
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(onMonitor, &mi)) {
        winrt::throw_last_error();
    }
    StopCapture();
    material = wanted;
    monitor = onMonitor;
    place = onScreen;
    monitorRect = mi.rcMonitor;
    IntersectRect(&rect, &place, &monitorRect);
    if (IsRectEmpty(&rect)) {
        winrt::throw_hresult(E_BOUNDS);
    }
    UINT width = rect.right - rect.left, height = rect.bottom - rect.top;
    DXGI_SWAP_CHAIN_DESC1 now{};
    if (!swapChain || FAILED(swapChain->GetDesc1(&now)) || now.Width != width || now.Height != height) {
        Resize(width, height);
    }
    SetWindowPos(window, g_window, rect.left, rect.top, width, height, SWP_NOACTIVATE);
    bool lens = material == Material::Lens;
    if (!SetWindowDisplayAffinity(window, lens ? 0x11 /* WDA_EXCLUDEFROMCAPTURE */ : WDA_NONE)) {
        winrt::throw_last_error();
    }
    backdrops.IsVisible(!lens);
    if (lens) {
        StartCapture();
    } else if (!backdropBrush) {
        BOOL on = TRUE;
        winrt::check_hresult(DwmSetWindowAttribute(window, 17 /* DWMWA_USE_HOSTBACKDROPBRUSH */, &on, sizeof(on)));
        auto host = compositor.CreateHostBackdropBrush();
        auto effect = winrt::make<SaturationEffect>(wuc::CompositionEffectSourceParameter(L"backdrop"), 1.5f);
        auto brush = compositor.CreateEffectFactory(effect).CreateBrush();
        brush.SetSourceParameter(L"backdrop", host);
        backdropBrush = brush;
    }
}

void Glass::StartCapture() {
    int pad = (int)(kGlassPad * Scale());
    seen = {rect.left - pad, rect.top - pad, rect.right + pad, rect.bottom + pad};
    IntersectRect(&seen, &seen, &monitorRect);
    screen = fresh = scratch = {};
    auto output = FindOutput(monitor).second;
    winrt::check_pointer(output.get());
    winrt::check_hresult(output->DuplicateOutput(device.get(), duplication.put()));
    DXGI_OUTDUPL_DESC desc;
    duplication->GetDesc(&desc);
    rotation = desc.Rotation;
    settledAt = 0;
    // New cards wait for the first picture, so that they don't come in dark and then turn to glass.
    for (ULONGLONG end = GetTickCount64() + kFirstFrameMs; !screen.texture;) {
        if (TakeFrame()) {
            std::swap(screen, fresh);
        }
        if (!screen.texture) {
            if (GetTickCount64() > end) {
                winrt::throw_hresult(HRESULT_FROM_WIN32(ERROR_TIMEOUT));
            }
            Sleep(1);
        }
    }
}

void Glass::StopCapture() noexcept {
    duplication = nullptr;
    comparisonHolds = false;
}

// Copies the newest picture of the screen into fresh, if there is one: all of what the lens can see, or only a part.
bool Glass::TakeFrame(const RECT* only) {
    winrt::com_ptr<ID3D11Texture2D> picture;
    struct Release {
        IDXGIOutputDuplication* from = nullptr;
        ~Release() {
            if (from) {
                from->ReleaseFrame();
            }
        }
    } release;
    lookedAt = NowMs();
    winrt::com_ptr<IDXGIResource> resource;
    DXGI_OUTDUPL_FRAME_INFO info{};
    HRESULT hr = duplication->AcquireNextFrame(0, &info, resource.put());
    if (hr == DXGI_ERROR_WAIT_TIMEOUT) {
        return false;
    }
    winrt::check_hresult(hr);  // also when the resolution changed or a full-screen program took over: set up anew
    release.from = duplication.get();
    if (!info.LastPresentTime.QuadPart) {
        return false;  // only the mouse pointer moved
    }
    picture = resource.as<ID3D11Texture2D>();
    D3D11_TEXTURE2D_DESC desc;
    picture->GetDesc(&desc);
    LONG width = monitorRect.right - monitorRect.left, height = monitorRect.bottom - monitorRect.top;
    bool sideways = rotation == DXGI_MODE_ROTATION_ROTATE90 || rotation == DXGI_MODE_ROTATION_ROTATE270;
    if ((LONG)desc.Width != (sideways ? height : width) || (LONG)desc.Height != (sideways ? width : height)) {
        winrt::throw_hresult(DXGI_ERROR_MODE_CHANGE_IN_PROGRESS);
    }
    winrt::com_ptr<ID3D11ShaderResourceView> view;
    winrt::check_hresult(device->CreateShaderResourceView(picture.get(), nullptr, view.put()));
    fresh.Make(device.get(), seen.right - seen.left, seen.bottom - seen.top);
    RECT part = only ? *only : RECT{0, 0, (LONG)fresh.width, (LONG)fresh.height};
    GlassParams p{};
    p.win[0] = (float)width;
    p.win[1] = (float)height;
    p.org[0] = (float)(seen.left - monitorRect.left);
    p.org[1] = (float)(seen.top - monitorRect.top);
    p.count = (float)rotation;
    Pass(turn.get(), fresh.target.get(), fresh.width, fresh.height, part, p, {view.get()});
    ID3D11ShaderResourceView* nothing = nullptr;
    context->PSSetShaderResources(0, 1, &nothing);
    return true;
}

// The part of the captured picture that can be seen in the cards: as far as the edges bend and the blur reaches.
RECT Glass::Reach() const {
    RECT part = Bounds();
    if (IsRectEmpty(&part)) {
        return {};
    }
    OffsetRect(&part, rect.left - seen.left, rect.top - seen.top);
    int reach = (int)((g_settings.bend * 1.1f + g_settings.blur * 2.6f + 8) * Scale());
    InflateRect(&part, reach, reach);
    RECT all{0, 0, seen.right - seen.left, seen.bottom - seen.top};
    IntersectRect(&part, &part, &all);
    return part;
}

// While the cards rest, a new picture is drawn only if it differs from the one shown. Windows sends a picture whenever
// anything is drawn, also for the glass window itself, though it isn't in the picture: drawing for every one would go on
// forever over a still screen. The graphics card compares them, and the card thread doesn't wait for it: with a game on
// it that can take a while. Compared goes on when it is done.
void Glass::CompareFrame() {
    if (comparing) {
        Compared();
    }
    if (comparing) {
        // The next picture waits for this one. If it takes very long, the graphics driver may have restarted.
        if (NowMs() - comparingSince > 1000) {
            winrt::check_hresult(device->GetDeviceRemovedReason());
        }
        return;
    }
    RECT part = Reach();
    if (IsRectEmpty(&part) || !TakeFrame(&part)) {
        return;
    }
    GlassParams p{};
    scratch.Make(device.get(), fresh.width, fresh.height, DXGI_FORMAT_R8_UNORM);
    context->Begin(anyPixel.get());
    Pass(differs.get(), scratch.target.get(), fresh.width, fresh.height, part, p, {fresh.view.get(), screen.view.get()});
    context->End(anyPixel.get());
    winrt::check_hresult(device.as<IDXGIDevice2>()->EnqueueSetEvent(compared));
    comparing = comparisonHolds = true;
    comparedPart = part;
    comparingSince = NowMs();
}

void Glass::Compared() {
    if (!comparing) {
        return;
    }
    UINT64 pixels = 0;
    HRESULT hr = context->GetData(anyPixel.get(), &pixels, sizeof(pixels), D3D11_ASYNC_GETDATA_DONOTFLUSH);
    winrt::check_hresult(hr);
    if (hr != S_OK) {
        return;  // not yet: CompareFrame asks again
    }
    comparing = false;
    if (comparisonHolds && duplication && screen.texture && fresh.texture) {
        // Only this part of the new picture was copied: the rest of the one shown stays, for when the cards need more room.
        const RECT& c = comparedPart;
        D3D11_BOX box{(UINT)c.left, (UINT)c.top, 0, (UINT)c.right, (UINT)c.bottom, 1};
        context->CopySubresourceRegion(screen.texture.get(), 0, c.left, c.top, 0, fresh.texture.get(), 0, &box);
        if (pixels) {
            Draw();
        }
    }
}

// How long until the next look for a new picture: 60 times a second, 30 for cards that stay long (a reminder over a video).
DWORD Glass::LookAgainIn() const {
    ULONGLONG now = NowMs(), every = settledAt && now - settledAt > 10000 ? 33 : 16;
    return now - lookedAt >= every ? 0 : (DWORD)(every - (now - lookedAt));
}

// The part of the glass window that shows something, with the shadows and what the edges bend in.
RECT Glass::Bounds() const {
    float left = kNoClip, top = kNoClip, right = -kNoClip, bottom = -kNoClip, room = (kGlassMargin + 4) * Scale();
    for (auto& s : shapes) {
        left = std::min(left, s.x - s.halfWidth);
        right = std::max(right, s.x + s.halfWidth);
        top = std::min(top, s.y - s.halfHeight);
        bottom = std::max(bottom, s.y + s.halfHeight);
    }
    if (left > right) {
        return {};
    }
    RECT all{0, 0, rect.right - rect.left, rect.bottom - rect.top};
    RECT part{(LONG)std::floor(left - room) + contentAt.x, (LONG)std::floor(top - room) + contentAt.y,
              (LONG)std::ceil(right + room) + contentAt.x, (LONG)std::ceil(bottom + room) + contentAt.y};
    IntersectRect(&part, &part, &all);
    return part;
}

void Glass::Pass(ID3D11PixelShader* shader, ID3D11RenderTargetView* to, UINT width, UINT height, RECT part, GlassParams& p,
                 std::initializer_list<ID3D11ShaderResourceView*> textures) {
    ID3D11ShaderResourceView* none[3]{};
    context->PSSetShaderResources(0, 3, none);
    context->UpdateSubresource(constants.get(), 0, nullptr, &p, 0, 0);
    context->OMSetRenderTargets(1, &to, nullptr);
    D3D11_VIEWPORT viewport{0, 0, (float)width, (float)height, 0, 1};
    context->RSSetViewports(1, &viewport);
    context->RSSetScissorRects(1, &part);
    context->RSSetState(scissor.get());
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->VSSetShader(vertexShader.get(), nullptr, 0);
    context->PSSetShader(shader, nullptr, 0);
    ID3D11Buffer* buffer = constants.get();
    context->PSSetConstantBuffers(0, 1, &buffer);
    ID3D11SamplerState* state = sampler.get();
    context->PSSetSamplers(0, 1, &state);
    context->PSSetShaderResources(0, (UINT)textures.size(), textures.begin());
    context->Draw(3, 0);
    ID3D11RenderTargetView* nothing = nullptr;
    context->OMSetRenderTargets(1, &nothing, nullptr);
}

void Glass::Draw() {
    if (!swapChain) {
        return;
    }
    bool lens = material == Material::Lens;
    float scale = Scale();
    UINT width = rect.right - rect.left, height = rect.bottom - rect.top;
    GlassParams p{};
    p.win[0] = (float)width;
    p.win[1] = (float)height;
    p.contentOrg[0] = (float)contentAt.x;
    p.contentOrg[1] = (float)contentAt.y;
    p.contentSize[0] = (float)contentSize.cx;
    p.contentSize[1] = (float)contentSize.cy;
    p.scale = scale;
    p.lens = lens;
    // Windows' blur can't hold a bright background down, so it needs a heavier tint for the same readable text.
    p.tint = lens ? g_settings.tint : std::min(g_settings.tint + 0.26f, 0.95f);
    p.bend = g_settings.bend * scale;
    p.light = Luminance(g_theme.ink) < 0.4f;
    UINT32 tone = g_settings.cardColor != kNoColor ? g_settings.cardColor : p.light > 0 ? 0xFAFAFC : 0x0E0E11;
    p.color[0] = ((tone >> 16) & 0xff) / 255.0f;
    p.color[1] = ((tone >> 8) & 0xff) / 255.0f;
    p.color[2] = (tone & 0xff) / 255.0f;
    // Over the limit, the ones at the back go: they are under the others or the oldest.
    size_t skip = shapes.size() > kMaxShapes ? shapes.size() - kMaxShapes : 0;
    p.count = (float)(shapes.size() - skip);
    static_assert(sizeof(GlassShape) == sizeof(float) * 12);
    for (size_t i = skip; i < shapes.size(); i++) {
        GlassShape s = shapes[i];
        s.x += contentAt.x;
        s.y += contentAt.y;
        s.clipTop += contentAt.y;
        s.clipBottom += contentAt.y;
        memcpy(p.shapes[(i - skip) * 3], &s, sizeof(s));
    }
    RECT bounds = Bounds();
    if (lens) {
        if (!screen.texture) {
            return;
        }
        p.texSize[0] = (float)screen.width;
        p.texSize[1] = (float)screen.height;
        p.org[0] = (float)(rect.left - seen.left);
        p.org[1] = (float)(rect.top - seen.top);
        p.sigma = g_settings.blur * scale / 4;
        // A quarter of the size is plenty for a blurred picture. Only the part around the cards.
        UINT w = std::max(1u, screen.width / 4), h = std::max(1u, screen.height / 4);
        small[0].Make(device.get(), w, h);
        small[1].Make(device.get(), w, h);
        int reach = (int)(g_settings.bend * scale / 4 + 4), wide = reach + (int)(p.sigma * 2.6f) + 2;
        auto part = [&](int by) {
            return RECT{std::max(0L, (bounds.left + (LONG)p.org[0]) / 4 - by), std::max(0L, (bounds.top + (LONG)p.org[1]) / 4 - by),
                        std::min((LONG)w, (bounds.right + (LONG)p.org[0]) / 4 + by), std::min((LONG)h, (bounds.bottom + (LONG)p.org[1]) / 4 + by)};
        };
        Pass(shrink.get(), small[0].target.get(), w, h, part(wide), p, {screen.view.get()});
        if (p.sigma >= 0.3f) {
            p.step[0] = 1.0f / w;
            Pass(blur.get(), small[1].target.get(), w, h, part(wide), p, {nullptr, small[0].view.get()});
            p.step[0] = 0;
            p.step[1] = 1.0f / h;
            Pass(blur.get(), small[0].target.get(), w, h, part(reach), p, {nullptr, small[1].view.get()});
        }
    } else {
        PlaceBackdrops();
    }
    winrt::com_ptr<ID3D11Texture2D> back;
    winrt::com_ptr<ID3D11RenderTargetView> view;
    winrt::check_hresult(swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), back.put_void()));
    winrt::check_hresult(device->CreateRenderTargetView(back.get(), nullptr, view.put()));
    const float nothing[4]{};
    context->ClearRenderTargetView(view.get(), nothing);
    if (!IsRectEmpty(&bounds)) {
        Pass(main.get(), view.get(), width, height, bounds, p, {screen.view.get(), small[0].view.get(), content.view.get()});
    }
    winrt::check_hresult(swapChain->Present(0, 0));  // fails when the graphics driver restarted
}

// Windows' blur behind every sheet, in its shape.
void Glass::PlaceBackdrops() {
    while (sheets.size() < shapes.size()) {
        Backdrop b;
        b.clipBox = compositor.CreateContainerVisual();
        b.clip = compositor.CreateInsetClip();
        b.clipBox.Clip(b.clip);
        b.shape = compositor.CreateRoundedRectangleGeometry();
        b.sprite = compositor.CreateSpriteVisual();
        b.sprite.Brush(backdropBrush);
        b.sprite.Clip(compositor.CreateGeometricClip(b.shape));
        b.clipBox.Children().InsertAtTop(b.sprite);
        backdrops.Children().InsertAtTop(b.clipBox);
        sheets.push_back(b);
    }
    float height = (float)(rect.bottom - rect.top);
    for (size_t i = 0; i < sheets.size(); i++) {
        auto& b = sheets[i];
        b.clipBox.IsVisible(i < shapes.size());
        if (i >= shapes.size()) {
            continue;
        }
        const GlassShape& s = shapes[i];
        b.clipBox.Size({(float)(rect.right - rect.left), height});
        b.clip.TopInset(std::max(s.clipTop + contentAt.y, 0.0f));
        b.clip.BottomInset(std::max(height - s.clipBottom - contentAt.y, 0.0f));
        wf::Numerics::float2 size{s.halfWidth * 2, s.halfHeight * 2};
        b.sprite.Size(size);
        b.sprite.Offset({s.x + contentAt.x - s.halfWidth, s.y + contentAt.y - s.halfHeight, 0});
        b.sprite.Opacity(std::clamp(s.alpha, 0.0f, 1.0f));
        b.shape.Size(size);
        b.shape.CornerRadius({s.radius, s.radius});
    }
}

// No cards: gives back what only they need, most of all the pictures. The device and the window stay for the next ones.
void Glass::Hide() {
    ShowWindow(window, SW_HIDE);
    StopCapture();
    shapes.clear();
    contentSize = {};
    content = screen = fresh = scratch = small[0] = small[1] = {};
    swapChain = nullptr;
    picture.Brush(nullptr);
    context->ClearState();
    context->Flush();
    if (auto dxgi = device.try_as<IDXGIDevice3>()) {
        dxgi->Trim();
    }
}

// Windows 11: before it, there is no blur to fall back to, and early versions of Windows 10 show a window that is kept out
// of captures as a black area.
bool GlassSupported() {
    static const bool supported = [] {
        using GetVersion = LONG(WINAPI*)(OSVERSIONINFOW*);
        auto get = (GetVersion)(void*)GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "RtlGetVersion");
        OSVERSIONINFOW version{sizeof(version)};
        return get && get(&version) == 0 && version.dwBuildNumber >= 22000;
    }();
    return supported;
}

// The material the settings and Windows allow now.
Material AllowedMaterial() {
    if (!GlassSupported() || GetTickCount64() < g_glassRetryAt || g_settings.material == Material::Solid) {
        return Material::Solid;
    }
    HIGHCONTRASTW contrast{sizeof(contrast)};
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) && (contrast.dwFlags & HCF_HIGHCONTRASTON)) {
        return Material::Solid;
    }
    DWORD transparency = 1, size = sizeof(transparency);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize", L"EnableTransparency",
                 RRF_RT_REG_DWORD, nullptr, &transparency, &size);
    SYSTEM_POWER_STATUS power{};
    if (!transparency || (GetSystemPowerStatus(&power) && power.SystemStatusFlag == 1)) {  // 1: battery saver
        return Material::Solid;
    }
    // No capture while nobody can see it.
    return g_lensFails >= kLensTries || g_displayOff || GetSystemMetrics(SM_REMOTESESSION) ? Material::Blur : g_settings.material;
}

// Makes what takes longest (the graphics device and the shaders, some 0.2 s) before the first card needs it.
void WarmGlass() {
    if (AllowedMaterial() == Material::Solid) {
        return;
    }
    try {
        g_glass = std::make_unique<Glass>();
        g_glass->Create(Monitor());
    } catch (...) {
        Wh_Log(L"No glass yet: %08X", (unsigned)winrt::to_hresult());
        g_glass.reset();
    }
}

// Sets up the glass for the cards about to show, or the next best thing. The card window's place on the screen decides
// where the glass window goes.
void PrepareGlass() {
    g_prepareGlass = false;
    Material wanted = AllowedMaterial();
    bool remade = false;
    while (wanted != Material::Solid) {
        try {
            if (g_glass && g_glass->ready && !g_glass->Drives(Monitor())) {
                g_glass.reset();
            }
            if (!g_glass) {
                g_glass = std::make_unique<Glass>();
            }
            g_glass->Prepare(wanted, Monitor(), GlassPlace());
            break;
        } catch (...) {
            Wh_Log(L"%s unavailable: %08X", wanted == Material::Lens ? L"Lens" : L"Blur", (unsigned)winrt::to_hresult());
            bool lost = g_glass && g_glass->device && FAILED(g_glass->device->GetDeviceRemovedReason());
            if (lost || !g_glass || !g_glass->ready) {
                g_glass.reset();
                if (lost && !remade) {
                    remade = true;  // the graphics driver restarted since the last cards: once more with a new device
                    continue;
                }
                g_glassRetryAt = GetTickCount64() + kGlassRetryMs;
                wanted = Material::Solid;
            } else {
                if (wanted == Material::Lens && ++g_lensFails < kLensTries) {
                    // Not while the lock screen or an administrator prompt has the screen, for example: Windows' blur for now,
                    // and the lens again in 2, 4, 8... seconds, at most a minute, if the cards are still there.
                    SetTimer(g_window, kLensTimer, std::min(1000u << g_lensFails, 60000u), nullptr);
                }
                wanted = wanted == Material::Lens ? Material::Blur : Material::Solid;
            }
        }
    }
    if (wanted == Material::Solid && g_glass) {
        HideGlass();
        if (g_settings.material == Material::Solid) {
            g_glass.reset();
        }
    }
    if (wanted != g_material) {
        Wh_Log(L"Cards are %s", wanted == Material::Lens ? L"a lens" : wanted == Material::Blur ? L"Windows' blur" : L"solid");
    }
    g_material = wanted;
}

// The glass broke while it showed (the graphics driver restarted, the monitor went): it is made anew for the next cards,
// and these go on solid.
void DropGlass(HRESULT hr) {
    Wh_Log(L"Glass lost: %08X", (unsigned)hr);
    g_glass.reset();
    g_material = Material::Solid;
    g_glassLost = true;
}

// The capture ended: a full-screen program, the lock screen or a new resolution does that. Set up again, but not forever.
void GlassBroke(HRESULT hr) {
    Wh_Log(L"Capture failed: %08X", (unsigned)hr);
    g_lensFails++;
    g_glass->StopCapture();
    PostMessage(g_window, WM_APP_GLASS, 1, 0);
}

// Whether the screen has to be watched for changes behind the cards.
bool GlassLooks() {
    return g_glass && g_glass->duplication && g_material == Material::Lens && !g_animating;
}

// Resting cards: looks for a new picture of the screen when it is time to (see UiThread). While cards move, every frame
// takes the newest.
void GlassFrame() {
    if (!GlassLooks() || g_glass->LookAgainIn()) {
        return;
    }
    try {
        g_glass->CompareFrame();
        g_glass->lookedAt = NowMs();
    } catch (...) {
        GlassBroke(winrt::to_hresult());
    }
}

// The graphics card is done comparing.
void GlassCompared() {
    if (!g_glass) {
        return;
    }
    try {
        g_glass->Compared();
    } catch (...) {
        g_glass->comparing = false;
        GlassBroke(winrt::to_hresult());
    }
}

void HideGlass() {
    if (!g_glass) {
        return;
    }
    try {
        g_glass->Hide();
    } catch (...) {
        DropGlass(winrt::to_hresult());
    }
}

// Shows the glass with the card window's picture on it, for the card window at a place on the screen.
bool ShowGlass(POINT at, SIZE size, const void* bits, LONG rowPixels, LONG rows) {
    try {
        Glass& glass = *g_glass;
        winrt::check_pointer(bits);
        if (glass.content.width < (UINT)rowPixels || glass.content.height < (UINT)rows) {
            glass.content.Make(glass.device.get(), rowPixels, std::max<UINT>(rows, glass.content.height));
        }
        D3D11_BOX box{0, 0, 0, (UINT)size.cx, (UINT)size.cy, 1};
        glass.context->UpdateSubresource(glass.content.texture.get(), 0, &box, bits, rowPixels * 4, 0);
        glass.contentAt = {at.x - glass.rect.left, at.y - glass.rect.top};
        glass.contentSize = size;
        if (glass.duplication) {
            glass.settledAt = NowMs();
            if (glass.TakeFrame()) {
                std::swap(glass.screen, glass.fresh);
                glass.comparisonHolds = false;
            }
        }
        glass.Draw();
        if (!IsWindowVisible(glass.window)) {
            ShowWindow(glass.window, SW_SHOWNOACTIVATE);
        }
        return true;
    } catch (...) {
        HRESULT hr = winrt::to_hresult();
        if (g_glass->material == Material::Lens && g_lensFails < kLensTries && SUCCEEDED(g_glass->device->GetDeviceRemovedReason())) {
            Wh_Log(L"Lens lost: %08X", (unsigned)hr);
            g_lensFails++;
            g_prepareGlass = true;
        } else {
            DropGlass(hr);
        }
        return false;
    }
}

// A sheet of glass where a card would be filled, with the transform the card is drawn with.
void AddSheet(D2D1_RECT_F rect, float alpha, float darker, bool hovered, const D2D1_RECT_F* clip, float radius = Radius()) {
    D2D1_MATRIX_3X2_F m;
    g_target->GetTransform(&m);
    float scale = Scale();
    if (std::min(m._11, m._22) < 0.02f || alpha < 0.004f) {
        return;
    }
    float halfWidth = (rect.right - rect.left) / 2 * m._11 * scale, halfHeight = (rect.bottom - rect.top) / 2 * m._22 * scale;
    // Playful cards come from under the screen's edge, where the card window ends: over a taskbar there is no glass.
    bool edge = !clip && Playful();
    GlassShape sheet{((rect.left + rect.right) / 2 * m._11 + m._31) * scale, ((rect.top + rect.bottom) / 2 * m._22 + m._32) * scale,
                     halfWidth, halfHeight, std::min(m._11, m._22),
                     std::min({radius * scale * std::max(m._11, m._22), halfWidth, halfHeight}), hovered ? 1.0f : 0.0f, std::min(alpha, 1.0f),
                     darker, clip ? (clip->top * m._22 + m._32) * scale : edge && g_settings.top ? 0 : -kNoClip,
                     clip ? (clip->bottom * m._22 + m._32) * scale : edge && !g_settings.top ? (float)g_bitmapSize.cy : kNoClip, clip ? 1.0f : 0.0f};
    // The edges of folded cards go under all cards: while the others make room, a stack's edges can reach over the next.
    auto& shapes = g_glass->shapes;
    if (shapes.size() >= shapes.capacity()) {
        return;
    }
    auto at = clip ? std::find_if(shapes.begin(), shapes.end(), [](const GlassShape& s) { return !s.behind; }) : shapes.end();
    shapes.insert(at, sheet);
}

// Whether the cards are drawn in glass now (either kind).
bool InGlass() {
    return g_material != Material::Solid && g_glass;
}

// The part of the screen the cards can take, with room for their shadows.
RECT GlassPlace() {
    float scale = Scale();
    SIZE size{WindowWidth(), 0};
    POINT at = WindowPlace(size);
    RECT work = WorkArea();
    LONG room = (LONG)(kGlassMargin * scale);
    return {at.x - room, work.top - room, at.x + size.cx + room, work.bottom + room};
}

// Clears a card's shape down to the glass, so that nothing drawn before shows through it.
void ClearRounded(D2D1_RECT_F rect, float radius) {
    ID2D1DeviceContext* context = nullptr;
    if (SUCCEEDED(g_target->QueryInterface(__uuidof(ID2D1DeviceContext), (void**)&context))) {
        context->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_COPY);
        FillRounded(rect, radius, 0, 0);
        context->SetPrimitiveBlend(D2D1_PRIMITIVE_BLEND_SOURCE_OVER);
        context->Release();
    }
}

// Buttons and the reply box: on glass a little more of the text's color, else the theme's shades.
void FillField(D2D1_RECT_F rect, bool over, float alpha, const Theme& theme) {
    if (InGlass()) {
        FillRounded(rect, Look().fieldRadius, g_theme.ink, (over ? 0.24f : 0.14f) * alpha);
    } else {
        FillRounded(rect, Look().fieldRadius, over ? theme.fieldHover : theme.field, alpha);
    }
}

// The buttons and the mute list's times. In Material the main one stands out.
void FillButton(D2D1_RECT_F rect, bool main, bool over, float alpha, const Theme& theme) {
    if (!IsMaterial()) {
        FillField(rect, over, alpha, theme);
    } else if (main) {
        FillRounded(rect, Look().fieldRadius, over ? theme.fillHover : theme.fill, alpha);
    } else {
        FillRounded(rect, Look().fieldRadius, over ? theme.buttonHover : theme.button, alpha);
    }
}

// Material's shadow: a small picture of a rounded square's, made once for a size of the cards. Its corners go around the
// card, and its middle row and column are stretched between them. It ends where the next card starts (kPad): on that one
// it would show, as there is no outline between them.
void SoftShadow(D2D1_RECT_F rect, float alpha) {
    constexpr float kDown = 2, kReach = kPad - kDown;
    float scale = Scale(), round = (Radius() + kReach) * scale;  // in pixels, from the picture's edge
    int corner = (int)std::ceil(round), side = 2 * corner + 1;
    if (!g_shadow || g_shadowScale != scale) {
        if (g_shadow) {
            g_shadow->Release();
            g_shadow = nullptr;
        }
        std::vector<UINT32> pixels((size_t)side * side);
        for (int y = 0; y < side; y++) {
            for (int x = 0; x < side; x++) {
                float inX = std::max(round - std::min(x, side - 1 - x) - 0.5f, 0.0f);
                float inY = std::max(round - std::min(y, side - 1 - y) - 0.5f, 0.0f);
                float dark = (round - std::hypot(inX, inY)) / (kPad * scale);  // 0 outside to 1 under the card's edge
                if (dark > 0 && dark < 1) {
                    pixels[(size_t)y * side + x] = (UINT32)(0.3f * dark * dark * 255 + 0.5f) << 24;
                }
            }
        }
        D2D1_BITMAP_PROPERTIES props{{DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED}, 96, 96};
        if (FAILED(g_target->CreateBitmap({(UINT32)side, (UINT32)side}, pixels.data(), side * 4, &props, &g_shadow))) {
            g_shadow = nullptr;
            return;
        }
        g_shadowScale = scale;
    }
    float in = corner / scale, from[4]{0, (float)corner, corner + 1.0f, (float)side};
    float x[4]{rect.left - kReach, rect.left - kReach + in, rect.right + kReach - in, rect.right + kReach};
    float y[4]{rect.top - kReach + kDown, rect.top - kReach + kDown + in, rect.bottom + kReach + kDown - in,
               rect.bottom + kReach + kDown};
    // Without smoothed edges the parts meet exactly.
    g_target->SetAntialiasMode(D2D1_ANTIALIAS_MODE_ALIASED);
    for (int i = 0; i < 9; i++) {
        int column = i % 3, row = i / 3;
        if (i != 4) {  // the middle is under the card
            D2D1_RECT_F to{x[column], y[row], x[column + 1], y[row + 1]};
            D2D1_RECT_F part{from[column], from[row], from[column + 1], from[row + 1]};
            g_target->DrawBitmap(g_shadow, &to, alpha, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &part);
        }
    }
    g_target->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
}

// Covers a card's content with an empty card.
void CoverCard(D2D1_RECT_F rect, float alpha, const Theme& theme) {
    if (InGlass()) {
        ClearRounded(rect, Radius());
    } else {
        FillRounded(rect, Radius(), theme.card, alpha);
    }
}

// Cuts what is drawn next to a rounded rectangle, until PopLayer.
bool PushRounded(D2D1_RECT_F rect, float radius) {
    ID2D1RoundedRectangleGeometry* shape = nullptr;
    D2D1_ROUNDED_RECT rounded = Rounded(rect, radius);
    if (FAILED(g_d2d->CreateRoundedRectangleGeometry(&rounded, &shape))) {
        return false;
    }
    D2D1_LAYER_PARAMETERS layer = D2D1::LayerParameters(D2D1::InfiniteRect(), shape);
    g_target->PushLayer(&layer, nullptr);
    shape->Release();
    return true;
}

// The part of a card that shows, from the screen edge's side (all of it, but while one replaces another).
D2D1_RECT_F ShownPart(const Card& card, D2D1_RECT_F rect) {
    if (card.shown >= 0) {
        (g_settings.top ? rect.bottom : rect.top) = g_settings.top ? rect.top + card.shown : rect.bottom - card.shown;
    }
    return rect;
}

void DrawCard(Card& card, int index, float x, float alpha) {
    const Theme& theme = IsMaterial() ? card.theme : g_theme;
    bool glass = InGlass();
    float cardWidth = g_settings.width - 2 * kPad;
    D2D1_RECT_F rect{x, card.top, x + cardWidth, card.top + card.height};
    bool live = !card.goneAt;
    bool hovered = live && !card.mutedAt && g_hover.card == index;
    const StyleLook& look = Look();
    bool tonal = IsMaterial();
    // Quieter text: see-through ink, in Material a color of its own that is still readable.
    UINT32 quiet = tonal ? theme.quiet : theme.ink;
    auto dim = [&](float value) { return tonal ? alpha : value * alpha; };
    // What moves is drawn as a surface first (rect is the part that shows), then the text on it, cut to that part.
    D2D1_RECT_F whole = rect;
    D2D1_MATRIX_3X2_F m;
    g_target->GetTransform(&m);
    card.drawn = {rect.left * m._11 + m._31, rect.top * m._22 + m._32, rect.right * m._11 + m._31, rect.bottom * m._22 + m._32};
    rect = ShownPart(card, rect);
    int layers = 0;
    if (card.cover < 1) {
        // Slides over the card it replaces, within that one's outline.
        layers += PushRounded(rect, Radius());
        if (g_settings.top) {
            rect = {rect.left, rect.top - 2 * Radius(), rect.right, rect.top + (rect.bottom - rect.top) * card.cover};
        } else {
            rect = {rect.left, rect.bottom - (rect.bottom - rect.top) * card.cover, rect.right, rect.bottom + 2 * Radius()};
        }
    }

    // Soft shadow: a few widening, fading layers (box-shadow: 0 4px 14px rgba(0,0,0,.35)).
    if (tonal) {
        SoftShadow(rect, alpha);
    }
    for (int layer = glass || tonal ? 0 : 4; layer >= 1; layer--) {
        float grow = layer * 2.0f;
        FillRounded(D2D1_RECT_F{rect.left - grow, rect.top - grow + 4, rect.right + grow, rect.bottom + grow + 4},
                    Radius() + grow, 0x000000, 0.06f * g_settings.opacity * alpha);
    }
    if (glass) {
        AddSheet(rect, alpha, 0, hovered && g_hover.part == Part::Body, nullptr);
        if (live) {
            ClearRounded(rect, Radius());
        }
    } else {
        FillRounded(rect, Radius(), hovered && g_hover.part == Part::Body ? theme.cardHover : theme.card,
                    g_settings.opacity * alpha);
    }
    if (card.info.priority) {
        // Reminders, alarms and calls: accent outline and a bar along the left edge.
        StrokeRounded(rect, Radius(), g_settings.priorityColor, alpha, 1.5f);
        // In Material a bit further in, where it can be longer without coming near the rounder corners.
        float in = tonal ? 6 : 4, ends = tonal ? 20 : Radius();
        FillRounded(D2D1_RECT_F{rect.left + in, rect.top + ends, rect.left + in + 3, rect.bottom - ends}, 1.5f,
                    g_settings.priorityColor, alpha);
    } else if (!glass && !tonal) {
        StrokeRounded(rect, Radius(), theme.border, theme.borderAlpha * alpha, 1);
    }
    // The text isn't cut by the edge that slides over the replaced card: it comes in whole, in its place.
    if (card.shown >= 0) {
        if (!layers) {
            layers += PushRounded(rect, Radius());
        }
        rect = whole;
    }
    alpha *= card.ink;

    // Avatar: the toast's image cropped to the avatar shape (object-fit: cover), otherwise the app's first letter.
    float cx = rect.left + look.padX + kAvatar / 2, cy = rect.top + look.padY + card.contentHeight / 2;
    auto fillAvatar = [&](ID2D1Brush* brush) {
        if (g_settings.avatarShape == AvatarShape::Circle) {
            D2D1_ELLIPSE circle{{cx, cy}, kAvatar / 2, kAvatar / 2};
            g_target->FillEllipse(&circle, brush);
        } else {
            float r = g_settings.avatarShape == AvatarShape::Rounded ? kAvatar * 0.22f : 0;
            D2D1_ROUNDED_RECT square{{cx - kAvatar / 2, cy - kAvatar / 2, cx + kAvatar / 2, cy + kAvatar / 2}, r, r};
            g_target->FillRoundedRectangle(&square, brush);
        }
    };
    // An app's own icon is drawn whole in the avatar's place (as a phone shows app icons), not cropped to its shape.
    bool wholeIcon = card.showAvatar && card.avatar && card.info.imageIsIcon;
    ID2D1BitmapBrush* avatarBrush = nullptr;
    if (card.showAvatar && card.avatar && !wholeIcon) {
        D2D1_SIZE_F size = card.avatar->GetSize();
        float fit = kAvatar / std::min(size.width, size.height);
        D2D1_BITMAP_BRUSH_PROPERTIES brushProps{D2D1_EXTEND_MODE_CLAMP, D2D1_EXTEND_MODE_CLAMP,
                                                D2D1_BITMAP_INTERPOLATION_MODE_LINEAR};
        D2D1_BRUSH_PROPERTIES common{alpha, D2D1::Matrix3x2F::Scale(fit, fit) *
                                                D2D1::Matrix3x2F::Translation(cx - size.width * fit / 2,
                                                                              cy - size.height * fit / 2)};
        g_target->CreateBitmapBrush(card.avatar, &brushProps, &common, &avatarBrush);
    }
    if (wholeIcon) {
        D2D1_SIZE_F size = card.avatar->GetSize();
        float fit = kAvatar / std::max({size.width, size.height, 1.0f});
        float w = size.width * fit, h = size.height * fit;
        D2D1_RECT_F dest{cx - w / 2, cy - h / 2, cx + w / 2, cy + h / 2};
        g_target->DrawBitmap(card.avatar, &dest, alpha, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, nullptr);
    } else if (avatarBrush) {
        fillAvatar(avatarBrush);
        avatarBrush->Release();
    } else if (card.showAvatar) {
        bool shaded = tonal && !card.info.priority;
        if (ID2D1SolidColorBrush* fill = Brush(card.info.priority ? g_settings.priorityColor : shaded ? theme.mark : 0x808080,
                                               shaded ? alpha : 0.3f * alpha)) {
            fillAvatar(fill);
            fill->Release();
        }
        std::wstring source = card.info.app.empty() ? card.info.title : card.info.app;
        if (!source.empty()) {
            std::wstring letter(1, (wchar_t)towupper(source[0]));
            DrawString(letter, g_letterFormat, {cx - kAvatar / 2, cy - kAvatar / 2, cx + kAvatar / 2, cy + kAvatar / 2},
                       theme.ink, alpha);
        }
    }

    float textLeft = rect.left + look.padX + AvatarSpace(card);
    DWRITE_TEXT_METRICS metrics{};
    float textHeight = card.text && SUCCEEDED(card.text->GetMetrics(&metrics)) ? std::min(metrics.height, g_settings.maxLines * Look().line) : 0;
    float textTop = rect.top + look.padY + (card.contentHeight - Look().line - textHeight) / 2;
    if (ID2D1SolidColorBrush* ink = Brush(theme.ink, alpha)) {
        if (card.title) {
            g_target->DrawTextLayout(D2D1_POINT_2F{textLeft, textTop}, card.title, ink, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        ink->Release();
    }
    // A stack's count: small, dim text in the top right corner, on the sender's line (like a chat app's time).
    if (card.badgeWidth) {
        D2D1_RECT_F box{rect.right - look.padX - card.badgeWidth - (tonal ? 0 : kBadgeGap), textTop, rect.right - look.padX,
                        textTop + look.line};
        if (tonal) {
            box.top += (look.line - kPillHeight) / 2;
            box.bottom = box.top + kPillHeight;
            FillRounded(box, kPillHeight / 2, theme.mark, alpha);
        }
        DrawString(CountText(card), g_badgeFormat, box, theme.ink, dim(0.55f));
    }
    if (ID2D1SolidColorBrush* ink = Brush(quiet, dim(glass ? 0.86f : 0.8f))) {
        if (card.text) {
            g_target->DrawTextLayout(D2D1_POINT_2F{textLeft, textTop + Look().line}, card.text, ink, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        }
        ink->Release();
    }

    // Reply box: what is typed on the card, with a caret while it has the keyboard.
    if (card.info.hasInput) {
        D2D1_RECT_F box = Offset(InputRect(card), rect.left, rect.top);
        bool over = hovered && g_hover.part == Part::Input;
        FillField(box, over || card.info.inputFocused, alpha, theme);
        if (card.info.inputFocused) {
            StrokeRounded(box, Look().fieldRadius, card.info.priority ? g_settings.priorityColor : theme.focus, alpha, 1.5f);
        }
        D2D1_RECT_F textBox{box.left + look.fieldPad, box.top, box.right - look.fieldPad, box.bottom};
        bool empty = card.info.inputValue.empty();
        DrawString(empty ? card.info.placeholder : card.info.inputValue, g_fieldFormat, textBox, empty ? quiet : theme.ink,
                   empty ? dim(0.5f) : alpha);
        if (card.info.inputFocused) {
            float caretX = textBox.left;
            IDWriteTextLayout* layout = nullptr;
            if (!empty && SUCCEEDED(g_dwrite->CreateTextLayout(card.info.inputValue.c_str(),
                                                              (UINT32)card.info.inputValue.size(), g_fieldFormat,
                                                              10000, Look().fieldHeight, &layout))) {
                DWRITE_TEXT_METRICS m{};
                layout->GetMetrics(&m);
                caretX = std::min(textBox.left + m.widthIncludingTrailingWhitespace + 1, textBox.right);
                layout->Release();
            }
            if (ID2D1SolidColorBrush* ink = Brush(theme.ink, alpha)) {
                g_target->DrawLine({caretX, box.top + look.fieldHeight / 4}, {caretX, box.bottom - look.fieldHeight / 4}, ink, 1);
                ink->Release();
            }
        }
    }

    for (int i = 0; i < (int)card.info.buttons.size(); i++) {
        D2D1_RECT_F button = Offset(ButtonRect(card, i), rect.left, rect.top);
        bool over = hovered && g_hover.part == Part::Button && g_hover.index == i;
        // A pressed button squeezes and springs back (playful style).
        D2D1_MATRIX_3X2_F before;
        g_target->GetTransform(&before);
        bool bounce = i == card.pressedButton && card.pressedAt && Playful();
        if (bounce) {
            float t = Progress(NowMs() - card.pressedAt, g_settings.pressMs);
            float s = Keyframes(t, {{0, 1}, {0.3f, 0.92f}, {0.65f, 1.06f}, {1, 1}});
            D2D1_POINT_2F center{(button.left + button.right) / 2, (button.top + button.bottom) / 2};
            g_target->SetTransform(D2D1::Matrix3x2F::Scale(s, s, center) * before);
        }
        FillButton(button, i == 0, over, alpha, theme);
        if (tonal) {
            button.left += 8;  // a long label stays out of the round ends
            button.right -= 8;
        }
        DrawString(card.info.buttons[i], g_buttonFormat, button, tonal && i == 0 ? theme.fillInk : theme.ink, alpha);
        if (bounce) {
            g_target->SetTransform(before);
        }
    }

    // Just muted: a moon in the avatar's place and until when, over the card's content.
    if (card.mutedAt) {
        CoverCard(rect, alpha, theme);
        float cx = rect.left + look.padX + kAvatar / 2, cy = rect.top + card.height / 2;
        FillRounded({cx - kAvatar / 2, cy - kAvatar / 2, cx + kAvatar / 2, cy + kAvatar / 2}, kAvatar / 2,
                    glass ? theme.ink : tonal ? theme.button : theme.field, glass ? 0.14f * alpha : alpha);
        if (g_bigIconFormat) {
            DrawString(L"\xE708", g_bigIconFormat, {cx - kAvatar / 2, cy - kAvatar / 2, cx + kAvatar / 2, cy + kAvatar / 2},
                       theme.ink, alpha);
        }
        float textLeft = rect.left + look.padX + kAvatar + kGap;
        DrawString(card.mutedNote, g_fieldFormat, {textLeft, rect.top, rect.right - look.padX, rect.bottom}, theme.ink,
                   alpha);
    }

    // The open mute list covers the card's content.
    if (hovered && card.muteOpen) {
        CoverCard(rect, alpha, theme);
        DrawString(PolishUI() ? L"Wycisz na" : L"Mute for", g_fieldFormat,
                   Offset(MuteLabelRect(card, cardWidth), rect.left, rect.top), theme.ink, alpha);
        for (int i = 0; i < kMuteTimeCount; i++) {
            D2D1_RECT_F chip = Offset(MuteChoiceRect(card, i, cardWidth), rect.left, rect.top);
            bool over = g_hover.part == Part::MuteChoice && g_hover.index == i;
            FillButton(chip, false, over, alpha, theme);
            DrawString(kMuteTimes[i].label, g_buttonFormat, chip, theme.ink, alpha);
        }
    }

    if (card.dim > 0) {
        FillRounded(ShownPart(card, whole), 0, 0x000000, card.dim);
    }
    while (layers--) {
        g_target->PopLayer();
    }
}

// Whether the other cards make room for this one. They close up behind a Material card while it is still on its way out,
// late enough not to catch up with it.
bool TakesRoom(const Card& card, ULONGLONG now, bool playful) {
    return !card.foldedAt && !(card.goneAt && playful && IsMaterial() && now - card.goneAt >= 0.4f * OutMs(card));
}

// How a glass card is drawn on its way: 0 is where it comes from, 1 its place.
D2D1::Matrix3x2F GlassPose(const Card& card, float p, float heightDip) {
    float cardWidth = g_settings.width - 2 * kPad;
    float side = g_settings.top ? card.top : card.top + card.height, away, wide, high;
    if (g_settings.center) {
        // Drops from beyond the screen's edge, small, and grows evenly on the way.
        wide = high = 1 - (1 - kDropSize) * (1 - p);
        away = (g_settings.top ? side : heightDip - side) + card.height * kDropSize;
    } else {
        // Grows out of a sliver at the screen's corner. The height is ahead of the width, which narrows the content.
        wide = 1 - (1 - kSliverWidth) * (1 - p);
        high = 1 - (1 - kSliverHeight / card.height) * (1 - p) * (1 - p);
        away = kPad * 0.75f;
        if (p > 1) {
            wide = 1 + (wide - 1) * std::min(1.0f, 390 / cardWidth);  // wide cards would swing out of the window
        }
    }
    away *= (1 - p) * (g_settings.top ? -1 : 1);
    D2D1_POINT_2F origin{g_settings.center ? kPad + cardWidth / 2 : g_settings.left ? kPad : kPad + cardWidth, side};
    return D2D1::Matrix3x2F::Scale(wide, high, origin) * D2D1::Matrix3x2F::Translation(0, away);
}

// Behind a stack's top card: the edges of the cards folded under it, on the side away from the screen edge, each a bit
// narrower and darker, and a card that was just folded sinking into them. The edges that already showed behind the
// replaced card stay; a new one fades in with the card. Material has no edges: the folded card stays under the new one,
// with its height, until that has covered it. Returns whether this is still animating.
bool DrawStackBehind(const Card& front, ULONGLONG now, bool playful, float heightDip) {
    int depth = StackDepth(front);
    const Theme& theme = g_theme;
    float cardWidth = g_settings.width - 2 * kPad;
    float outT = front.goneAt ? Progress(now - front.goneAt, OutMs(front)) : 0, out = 1 - outT;
    auto pose = D2D1::Matrix3x2F::Identity();
    if (playful && !IsMaterial() && front.goneAt) {
        // They leave with the card, as it does from its place.
        out = 1 - outT * outT;
        pose = GlassPose(front, out, heightDip);
    }
    float inT = Progress(now - front.shownAt, playful ? AtSpeed(kSinkMs) : g_settings.inMs);
    float in = EaseOut(inT);
    if (playful && !IsMaterial() && front.whole && !front.goneAt) {
        Sprung grow{{0, 0}, cardWidth, front.shownAt};  // as the card, see DrawMoving
        float p = grow.Moving(kGlassSpring, now) ? grow.Now(kGlassSpring, now).at / cardWidth : 1;
        pose = GlassPose(front, p, heightDip);
        out = std::clamp(p / 0.35f, 0.0f, 1.0f);
        in = 1;
    }
    int before = std::min(front.burst - 2, kMaxPeeks);
    bool animating = depth && inT < 1;
    float tall = std::min(front.height, 2 * Radius() + 2 * kMaxPeeks * kPeek);
    // Only the strip outside the top card: with see-through cards the edges mustn't show through it.
    // When the top card has another height than the one it replaced, they follow on its spring.
    float height = playful ? At(front.tall, now).at : front.height;
    float frontEdge = g_settings.top ? front.top + height : front.top + front.height - height;
    float stripEnd = frontEdge + (depth * kPeek + 4) * (g_settings.top ? 1 : -1);
    D2D1_RECT_F strip{0, std::min(frontEdge, stripEnd) - (g_settings.top ? 0.5f : 0.0f), g_settings.width,
                      std::max(frontEdge, stripEnd) + (g_settings.top ? 0.0f : 0.5f)};
    SetPose(pose);
    g_target->PushAxisAlignedClip(&strip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    for (int k = depth; k >= 1; k--) {
        float alpha = out * (k > before ? in : 1.0f);
        float inset = k * kPeekInset;
        float outer = frontEdge + k * kPeek * (g_settings.top ? 1 : -1);
        D2D1_RECT_F rect{kPad + inset, g_settings.top ? outer - tall : outer, kPad + cardWidth - inset,
                         g_settings.top ? outer : outer + tall};
        if (InGlass()) {
            AddSheet(rect, alpha, 0.12f * k, false, &strip);
            continue;
        }
        FillRounded(Offset(rect, 0, 2), Radius(), 0x000000, 0.12f * g_settings.opacity * alpha);
        FillRounded(rect, Radius(), Mix(theme.card, theme.fieldHover, 0.45f * k), g_settings.opacity * alpha);
        StrokeRounded(rect, Radius(), theme.border, theme.borderAlpha * alpha, 1);
    }
    g_target->PopAxisAlignedClip();
    SetPose();
    for (size_t j = 0; j < g_cards.size(); j++) {
        Card& folded = g_cards[j];
        // Cards that came and folded in the same pass were never seen: they don't sink in.
        if (!folded.foldedAt || folded.foldedInto != front.info.id || folded.foldedAt == folded.shownAt) {
            continue;
        }
        float t = Progress(now - folded.foldedAt, OutMs(folded));
        animating |= t < 1;
        if (playful && IsMaterial()) {
            folded.top = g_settings.top ? front.top : front.top + front.height - folded.height;
            folded.shown = front.shown;
            folded.cover = 1;  // also when it had only begun to cover one itself
            folded.ink = Ink(folded, folded.foldedAt) * (1 - Progress(now - folded.foldedAt, AtSpeed(kOldTextMs)));
            folded.dim = 0.2f * t;
            DrawCard(folded, (int)j, kPad, 1 - outT * outT);
            continue;
        }
        if (!SystemAnimates()) {
            folded.top = g_settings.top ? front.top : front.top + front.height - folded.height;
            DrawCard(folded, (int)j, kPad, (1 - t) * out);
            continue;
        }
        float gone = t;
        if (playful) {
            // Its text goes before the new card's comes. The card itself stays until that is nearly in its place, and
            // keeps to the edges behind it.
            folded.shown = height;
            folded.ink = 1 - Progress(now - folded.foldedAt, AtSpeed(kNewTextMs));
        }
        t = EaseOut(t);
        // Lined up with the top card on the screen edge's side, it shrinks to the first edge's width and sinks into it.
        folded.top = g_settings.top ? front.top : front.top + front.height - folded.height;
        float s = 1 - t * 2 * kPeekInset / cardWidth;
        D2D1_POINT_2F origin{kPad + cardWidth / 2, playful ? frontEdge : g_settings.top ? folded.top + folded.height : folded.top};
        float sink = t * kPeek * (g_settings.top ? 1 : -1);
        SetPose(D2D1::Matrix3x2F::Scale(s, s, origin) * D2D1::Matrix3x2F::Translation(0, sink) * pose);
        DrawCard(folded, (int)j, kPad, (1 - (playful ? gone * gone : t)) * out);
        SetPose();
    }
    return animating;
}

// The close and mute buttons beside the card under the mouse. Places are in the window.
constexpr DWORD kBesideInMs = 160, kBesideOutMs = 110;

struct BesideButtons {
    std::wstring card;  // its toast's id
    bool shown = false;
    ULONGLONG since = 0;  // when they came or went
    D2D1_POINT_2F close{}, mute{};
    D2D1_RECT_F way{};  // takes the mouse for the card while they show
};
BesideButtons g_beside;

// In glass, the card window itself shows nothing (ShowGlass does); it only has to be there for the mouse. Windows sends
// clicks to a layered window where its picture isn't fully transparent, so the cards are drawn in a black nobody can see.
HDC DrawHitShape(SIZE size) {
    if (!g_hitDC) {
        g_hitDC = CreateCompatibleDC(nullptr);
    }
    if (size.cx != g_hitSize.cx || size.cy != g_hitSize.cy) {
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), size.cx, -size.cy, 1, 32, BI_RGB};
        void* bits = nullptr;
        HBITMAP bitmap = CreateDIBSection(g_hitDC, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        if (!bitmap || !SelectObject(g_hitDC, bitmap)) {
            if (bitmap) {
                DeleteObject(bitmap);
            }
            return nullptr;
        }
        if (g_hitBitmap) {
            DeleteObject(g_hitBitmap);
        }
        g_hitBitmap = bitmap;
        g_hitSize = size;
    }
    RECT all{0, 0, size.cx, size.cy};
    g_target->BindDC(g_hitDC, &all);
    g_target->SetDpi(96, 96);  // the sheets are in pixels
    g_target->SetTransform(D2D1::Matrix3x2F::Identity());
    g_target->BeginDraw();
    D2D1_COLOR_F transparent{0, 0, 0, 0};
    g_target->Clear(&transparent);
    for (auto& s : g_glass->shapes) {
        if (!s.behind && s.alpha > 0.05f) {  // where the cards are now, also while they come in
            FillRounded({s.x - s.halfWidth, s.y - s.halfHeight, s.x + s.halfWidth, s.y + s.halfHeight}, s.radius, 0, 2 / 255.0f);
        }
    }
    float scale = Scale();
    const D2D1_RECT_F& way = g_beside.way;
    FillRounded({way.left * scale, way.top * scale, way.right * scale, way.bottom * scale}, 0, 0, 2 / 255.0f);
    g_target->EndDraw();
    return g_hitDC;
}

// Draws a card on its way in or out, or at rest. Returns whether it is still coming in.
bool DrawMoving(Card& card, int index, ULONGLONG now, bool playful, float heightDip) {
    float cardWidth = g_settings.width - 2 * kPad;
    ULONGLONG until = card.goneAt ? card.goneAt : now;
    if (!playful && g_settings.inMs && !SystemAnimates()) {
        // Windows' animation effects are off: only a fade.
        float in = Progress(until - card.shownAt, g_settings.inMs);
        DrawCard(card, index, kPad, card.goneAt ? in * (1 - Progress(now - card.goneAt, g_settings.outMs)) : in);
        return in < 1;
    }
    if (!playful) {
        float in = EaseOut(Progress(now - card.shownAt, g_settings.inMs));
        float alpha = card.goneAt ? 1 - Progress(now - card.goneAt, g_settings.outMs) : 1.0f;
        bool moving = in < 1;
        if (g_settings.center) {
            // Middle of the screen: slide in from the top or bottom edge instead of the side.
            float drop = (1 - in) * (g_settings.top ? card.top + card.height : heightDip - card.top);
            SetPose(D2D1::Matrix3x2F::Translation(0, g_settings.top ? -drop : drop));
            DrawCard(card, index, kPad, alpha);
            SetPose();
            return moving;
        }
        float slide = (1 - in) * cardWidth * 1.1f;
        DrawCard(card, index, kPad + (g_settings.left ? -slide : slide), alpha);
        return moving;
    }
    if (IsMaterial()) {
        // Its place and height come from Render. On the way out it fades as one piece.
        float out = card.goneAt ? Progress(now - card.goneAt, OutMs(card)) : 0;
        card.ink = Ink(card, until);
        DrawCard(card, index, kPad, 1 - out * out);
        return card.ink < 1 || card.cover < 1;
    }
    // Glass: 0 is where the card comes from, 1 its place. In pixels of its width, so that it ends when nobody can see it move.
    Sprung grow{{0, 0}, cardWidth, card.shownAt};
    bool moving = grow.Moving(kGlassSpring, until);
    Motion at = moving ? grow.Now(kGlassSpring, until) : Motion{cardWidth, 0};
    float p = at.at / cardWidth, alpha = std::clamp(p / 0.35f, 0.0f, 1.0f);
    if (card.goneAt) {
        // On from where it is and as fast as it moves, then ever faster back.
        float ms = (float)OutMs(card), t = Progress(now - card.goneAt, (DWORD)ms);
        p = p * (1 - t * t) + at.speed / cardWidth * ms / 1000 * t * (1 - t) * (1 - t);
        alpha *= 1 - t * t;
        moving = false;
    }
    SetPose(GlassPose(card, p, heightDip));
    DrawCard(card, index, kPad, alpha);
    SetPose();
    return moving;
}

// The card a new one was just stacked onto, if it was seen.
const Card* Replaced(const Card& card) {
    auto old = std::find_if(g_cards.begin(), g_cards.end(), [&](const Card& c) { return c.placed && c.foldedInto == card.info.id; });
    return old == g_cards.end() ? nullptr : &*old;
}

// Material: a card comes out from under the screen's edge, or over the card it replaces, and leaves under the edge. One
// further in leaves under its neighbor.
void PlaceMaterial(size_t i, ULONGLONG now, float margin) {
    Card& card = g_cards[i];
    if (card.placed && (!card.goneAt || card.leaveMs)) {
        return;
    }
    if (!card.placed) {
        if (const Card* old = Replaced(card)) {
            card.covers = true;
            TakeOver(card, *old, now);
            return;
        }
    }
    float line = -margin;
    if (card.goneAt) {
        for (size_t j = i + 1; j < g_cards.size(); j++) {
            const Card& next = g_cards[j];
            if (TakesRoom(next, now, true)) {
                line = next.place.target + (g_settings.top ? next.height : 0);
                break;
            }
        }
    }
    float hidden = line - (g_settings.top ? card.height : 0);
    if (!card.goneAt) {
        card.place.Set(hidden);
        card.tall.Set(card.height);
        return;
    }
    Motion place = PlaceAt(card, card.goneAt);
    card.leaveMs = std::max((float)OutMs(card), 1.0f);
    card.place = {place, hidden, card.goneAt};
}

// A round button at the end of the stack closes all cards, when some of them would stay (g_keepMissed). A single card has
// its own close button. Reminders, alarms and calls wait to be handled one by one.
constexpr DWORD kClearAfterMs = 180, kClearInMs = 200, kClearOutMs = 130;

struct ClearButton {
    bool shown = false;
    ULONGLONG since = 0;  // when it came (a moment after the cards) or went, 0 before the first time
    Sprung place;         // the distance of its near side from the corner's edge
    D2D1_POINT_2F at{};   // its middle in the window
};
ClearButton g_clearButton;

bool Clearable(const Card& card) {
    return !card.goneAt && !card.waitsForUser;
}

void ClearAll() {
    ULONGLONG now = NowMs();
    for (auto& card : g_cards) {
        if (Clearable(card)) {
            SendCommand(card.info, Action::Dismiss);
            card.info.inputFocused = false;
            card.goneAt = now;
            g_skipped.push_back(card.info.id);
        }
    }
}

// Where the button is and how much of it shows, for cards that take up to end. Returns whether it still moves.
bool PlaceClearButton(float end, ULONGLONG now, bool playful, float& shows) {
    ClearButton& b = g_clearButton;
    bool wanted = std::count_if(g_cards.begin(), g_cards.end(), Clearable) > 1 &&
                  std::any_of(g_cards.begin(), g_cards.end(), [](const Card& c) { return Clearable(c) && c.info.stays; });
    if (wanted != b.shown) {
        b.shown = wanted;
        b.since = now + (wanted && g_settings.inMs ? AtSpeed(kClearAfterMs) : 0);
        if (wanted) {
            b.place.Set(end);
        }
    }
    float t = Progress(now > b.since ? now - b.since : 0, g_settings.inMs ? AtSpeed(b.shown ? kClearInMs : kClearOutMs) : 0);
    shows = !b.since ? 0 : b.shown ? EaseOut(t) : 1 - t;
    if (b.shown && end != b.place.target) {
        if (playful) {
            b.place.To(StyleSpring(), end, now);
        } else {
            b.place.Set(end);
        }
    }
    return b.since && (t < 1 || (playful && b.place.Moving(StyleSpring(), now)));
}

// A round button in the cards' look, with a cross or a moon (the Do not disturb icon). In the window's coordinates.
void DrawRoundButton(D2D1_POINT_2F at, float alpha, bool over, bool moon) {
    constexpr float r = kRoundButton / 2;
    D2D1_RECT_F rect{at.x - r, at.y - r, at.x + r, at.y + r};
    const Theme& theme = g_theme;
    bool glass = InGlass(), tonal = IsMaterial();
    auto pose = Playful() ? D2D1::Matrix3x2F::Scale(0.6f + 0.4f * alpha, 0.6f + 0.4f * alpha, at) : D2D1::Matrix3x2F::Identity();
    g_target->SetTransform(pose);
    for (int layer = glass ? 0 : 3; layer >= 1; layer--) {
        float grow = layer * 1.5f;
        FillRounded({rect.left - grow, rect.top - grow + 2, rect.right + grow, rect.bottom + grow + 2}, r + grow, 0x000000,
                    0.06f * g_settings.opacity * alpha);
    }
    if (glass) {
        AddSheet(rect, alpha, 0, over, nullptr, r);
        ClearRounded(rect, r);
    } else {
        FillRounded(rect, r, over ? tonal ? theme.button : theme.cardHover : theme.card, g_settings.opacity * alpha);
        if (!tonal) {
            StrokeRounded(rect, r, theme.border, theme.borderAlpha * alpha, 1);
        }
    }
    float strong = alpha * (over || tonal ? 1 : 0.85f);
    if (moon) {
        if (g_iconFormat) {
            g_target->SetTransform(D2D1::Matrix3x2F::Scale(1.3f, 1.3f, at) * pose);
            DrawString(L"\xE708", g_iconFormat, {at.x - 10, at.y - 10, at.x + 10, at.y + 10}, theme.ink, strong);
        }
    } else if (ID2D1SolidColorBrush* ink = Brush(theme.ink, strong)) {
        g_target->DrawLine({at.x - 5.5f, at.y - 5.5f}, {at.x + 5.5f, at.y + 5.5f}, ink, 1.6f);
        g_target->DrawLine({at.x + 5.5f, at.y - 5.5f}, {at.x - 5.5f, at.y + 5.5f}, ink, 1.6f);
        ink->Release();
    }
    SetPose();
}

void DrawClearButton(float top, float alpha) {
    D2D1_POINT_2F at{g_cardsAt + g_settings.width / 2, top + kRoundButton / 2};
    g_clearButton.at = at;
    DrawRoundButton(at, alpha, g_hover.part == Part::ClearAll, false);
}

// The buttons beside the card under the mouse come out from behind it and go back. Returns whether they still move.
bool DrawBesideButtons(ULONGLONG now) {
    BesideButtons& b = g_beside;
    b.way = {};
    const Card* under = g_hover.card >= 0 && g_hover.card < (int)g_cards.size() ? &g_cards[g_hover.card] : nullptr;
    if (under && (under->goneAt || under->mutedAt)) {
        under = nullptr;
    }
    if (under && (!b.shown || b.card != under->info.id)) {
        b = {under->info.id, true, now};
    } else if (!under && b.shown) {
        b.shown = false;
        b.since = now;
    }
    auto card = std::find_if(g_cards.begin(), g_cards.end(), [&](const Card& c) { return c.info.id == b.card; });
    float t = Progress(now - b.since, g_settings.inMs ? AtSpeed(b.shown ? kBesideInMs : kBesideOutMs) : 0);
    if (card == g_cards.end() || (!b.shown && t >= 1)) {
        b = {};
        return false;
    }
    float shows = b.shown ? EaseOut(t) : 1 - t;
    const D2D1_RECT_F& at = card->drawn;
    float y = (at.top + at.bottom) / 2, first = kPad + kRoundButton / 2 - (1 - shows) * kRoundButton / 2, second = first + kRoundButton + kPad;
    if (g_settings.center) {
        b.mute = {at.left - first, y};
        b.close = {at.right + first, y};
    } else {
        b.close = {g_settings.left ? at.right + first : at.left - first, y};
        b.mute = {g_settings.left ? at.right + second : at.left - second, y};
    }
    if (b.shown) {
        // The mouse can cross from the card to them: the way there belongs to the card, too.
        SideRoom room = BesideCards();
        b.way = {room.left ? 0 : at.left, at.top, room.right ? g_bitmapSize.cx / Scale() : at.right, at.bottom};
        if (!InGlass()) {
            g_target->SetTransform(D2D1::Matrix3x2F::Identity());
            FillRounded({b.way.left, b.way.top, at.left, b.way.bottom}, 0, 0, 2 / 255.0f);
            FillRounded({at.right, b.way.top, b.way.right, b.way.bottom}, 0, 0, 2 / 255.0f);
        }
    }
    DrawRoundButton(b.mute, shows, b.shown && g_hover.part == Part::Mute, true);
    DrawRoundButton(b.close, shows, b.shown && g_hover.part == Part::Close, false);
    return t < 1;
}

// Returns whether anything is still animating.
bool Render() {
    if (!g_cards.empty()) {
        // The glass is set up when cards come and stays until they are gone, unless they go to another place.
        bool hidden = !IsWindowVisible(g_window);
        RECT place = GlassPlace();
        if (!g_glassLost && (hidden || g_prepareGlass || (InGlass() && (g_glass->monitor != Monitor() || !EqualRect(&g_glass->place, &place))))) {
            ULONGLONG start = NowMs();
            if (InSendMessage()) {  // Windows refuses calls to other apartments from here: right after it, then
                PostMessage(g_window, WM_APP_GLASS, 0, 0);
            } else {
                PrepareGlass();
            }
            // The time it took (the lens waits for its first picture) isn't taken from the cards' way in.
            for (ULONGLONG took = hidden ? NowMs() - start : 0; Card& card : g_cards) {
                for (ULONGLONG* at : {&card.shownAt, &card.goneAt, &card.foldedAt}) {
                    *at += *at ? took : 0;
                }
            }
        }
    }
    ULONGLONG now = NowMs();
    for (auto& c : g_cards) {
        if (c.copiedAt && !c.goneAt && now - c.copiedAt >= kCopiedMs) {
            c.goneAt = now;
        }
        if (c.mutedAt && !c.goneAt && now - c.mutedAt >= kMutedMs) {
            c.goneAt = now;
        }
    }
    g_cards.erase(std::remove_if(g_cards.begin(), g_cards.end(),
                                 [&](Card& c) {
                                     bool done = c.goneAt && now - c.goneAt >= OutMs(c);
                                     if (done) {
                                         if (c.vanished && !c.foldedAt && !c.waitsForUser && c.code.empty()) {
                                             g_wentWithToast.push_back({c.info.app, c.burst, c.shownAt, c.goneAt});
                                         }
                                         ReleaseCard(c);
                                     }
                                     return done;
                                 }),
                  g_cards.end());
    if (g_cards.empty()) {
        HideGlass();
        g_glassLost = false;  // the next cards try again
        g_lensFails = 0;
        KillTimer(g_window, kLensTimer);
        ShowWindow(g_window, SW_HIDE);
        g_hover = {};
        g_clearButton = {};
        g_beside = {};
        // The window hid under the mouse: no WM_MOUSELEAVE may come, and the next cards mustn't wait for one.
        if (g_holdUntil == ULLONG_MAX) {
            g_holdUntil = GetTickCount64() + kHoverGraceMs;
        }
        return false;
    }

    float scale = Scale();
    bool playful = Playful();
    // A stack takes the room of its top card plus the edges peeking out behind it; a folded card takes none (it sinks
    // into the stack of the card that replaced it).
    float layoutHeight = kPad;
    for (auto& card : g_cards) {
        if (TakesRoom(card, now, playful)) {
            layoutHeight += card.height + PeekHeight(card) + kPad;
        }
    }
    // Newest card next to the screen edge: at the bottom in bottom corners, at the top in top corners. Positions are
    // kept as the distance of a card's top from that edge, so a card that changes place (playful style) glides there
    // while the window grows or shrinks under it.
    std::vector<float> edges(g_cards.size());
    // Playful cards come from beyond the screen's edge, so the window reaches there, margin and all.
    LONG marginPixels = playful ? (LONG)(g_settings.margin * scale / g_settings.zoom + 0.5f) : 0;
    float margin = marginPixels / scale;
    float heightDip = layoutHeight;
    float y = kPad;
    bool animating = false;
    for (size_t n = 0; n < g_cards.size(); n++) {
        size_t i = g_settings.top ? g_cards.size() - 1 - n : n;
        Card& card = g_cards[i];
        if (card.foldedAt) {
            continue;
        }
        float footprint = card.height + PeekHeight(card);
        float target = g_settings.top ? y : layoutHeight - y;
        if (TakesRoom(card, now, playful)) {
            y += footprint + kPad;
        }
        float edge = target;
        float tall = card.height;
        card.shown = -1;
        card.ink = card.cover = 1;
        if (!playful) {
            card.place.Set(target);
            card.tall.Set(card.height);
        } else {
            if (IsMaterial()) {
                PlaceMaterial(i, now, margin);
            } else if (!card.placed) {
                if (const Card* old = Replaced(card)) {
                    TakeOver(card, *old, now);
                } else {
                    card.tall.Set(card.height);
                    card.whole = true;
                }
                card.place.Set(target);
            }
            if (!card.leaveMs && target != card.place.target) {
                card.place.To(StyleSpring(), target, now);
            }
            if (card.height != card.tall.target) {
                card.tall.To(StyleSpring(), card.height, now);
            }
            edge = PlaceAt(card, now).at;
            animating |= card.place.Moving(StyleSpring(), now) || card.tall.Moving(StyleSpring(), now);
            tall = At(card.tall, now).at;
            if (IsMaterial()) {
                ULONGLONG from = card.shownAt + AtSpeed(kCoverFromMs);
                card.cover = card.covers ? EaseOut(Progress(now > from ? now - from : 0, AtSpeed(kCoverMs))) : 1;
                card.shown = tall == card.height && card.cover == 1 ? -1 : tall;
            }
        }
        card.placed = true;
        edges[i] = edge;
        heightDip = std::max(heightDip, (g_settings.top ? edge + footprint : edge) + tall - card.height + kPad);
    }
    float clearShows;
    animating |= PlaceClearButton(layoutHeight, now, playful, clearShows);
    float clearAt = playful ? At(g_clearButton.place, now).at : g_clearButton.place.target;
    if (clearShows > 0 || g_clearButton.shown) {
        heightDip = std::max(heightDip, clearAt + kRoundButton + kPad);
    }
    heightDip += margin;
    SIZE size{WindowWidth(), (LONG)(heightDip * scale + 0.5f)};
    g_cardsAt = BesideCards().left / scale;
    if (size.cx != g_bitmapSize.cx || size.cy != g_bitmapSize.cy) {
        if (g_bitmap) {
            DeleteObject(g_bitmap);
        }
        BITMAPINFO bi{};
        bi.bmiHeader = {sizeof(BITMAPINFOHEADER), size.cx, -size.cy, 1, 32, BI_RGB};
        g_bitmap = CreateDIBSection(g_memDC, &bi, DIB_RGB_COLORS, &g_bits, nullptr, 0);
        SelectObject(g_memDC, g_bitmap);
        g_bitmapSize = g_bits ? size : SIZE{};
    }
    RECT bindRect{0, 0, size.cx, size.cy};
    g_target->BindDC(g_memDC, &bindRect);
    g_target->SetDpi(96 * scale, 96 * scale);
    g_target->BeginDraw();
    D2D1_COLOR_F transparent{0, 0, 0, 0};
    g_target->Clear(&transparent);
    SetPose();
    if (InGlass()) {
        g_glass->shapes.clear();
    }
    ULONGLONG noteEnds = ULLONG_MAX;  // when the first note on a card is over

    for (size_t i = 0; i < g_cards.size(); i++) {
        Card& card = g_cards[i];
        if (card.foldedAt) {
            animating = true;  // drawn sinking into its stack (DrawStackBehind) until it is removed
            continue;
        }
        // In bottom corners the folded cards peek out above the card, so it sits lower in its room.
        card.top = g_settings.top ? margin + edges[i] : heightDip - margin - edges[i] + PeekHeight(card);
        animating |= card.goneAt || (card.pressedAt && now - card.pressedAt < g_settings.pressMs);
        if (!card.goneAt && (card.copiedAt || card.mutedAt)) {  // "Copied" and "Muted until" stand still until they go
            noteEnds = std::min(noteEnds, card.copiedAt ? card.copiedAt + kCopiedMs : card.mutedAt + kMutedMs);
        }
        animating |= DrawStackBehind(card, now, playful, heightDip);
        animating |= DrawMoving(card, (int)i, now, playful, heightDip);
    }
    if (clearShows > 0) {
        DrawClearButton(g_settings.top ? margin + clearAt : heightDip - margin - clearAt - kRoundButton, clearShows);
    }
    animating |= DrawBesideButtons(now);
    g_target->EndDraw();
    if (noteEnds != ULLONG_MAX && !SetTimer(g_window, kNoteTimer, noteEnds > now ? (UINT)(noteEnds - now) + 1 : 1, nullptr)) {
        animating = true;
    }

    POINT dst = WindowPlace(size);
    dst.y += g_settings.top ? -marginPixels : marginPixels;
    HDC picture = g_memDC;
    if (InGlass()) {
        GdiFlush();
        if (!ShowGlass(dst, size, g_bits, size.cx, size.cy)) {
            return Render();  // the next best thing
        }
        picture = DrawHitShape(size);
        if (!picture) {
            DropGlass(E_OUTOFMEMORY);
            return Render();
        }
    }
    POINT src{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(g_window, nullptr, &dst, &size, picture, &src, 0, &blend, ULW_ALPHA);
    if (!IsWindowVisible(g_window)) {
        ShowWindow(g_window, SW_SHOWNOACTIVATE);
    }
    SetWindowPos(g_window, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    if (InGlass()) {
        SetWindowPos(g_glass->window, g_window, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
    return animating;
}

void Redraw() {
    if (g_closing) {
        return;
    }
    g_animating = Render();
}

bool Inside(D2D1_RECT_F rect, float x, float y) {
    return x >= rect.left && x < rect.right && y >= rect.top && y < rect.bottom;
}

// What is under a point in window pixels.
Hit HitTest(POINT pt) {
    float scale = Scale();
    float x = pt.x / scale, y = pt.y / scale, cardWidth = g_settings.width - 2 * kPad;
    for (size_t i = g_cards.size(); i-- > 0;) {  // the newest first: it is drawn on top while cards pass each other
        const Card& card = g_cards[i];
        const D2D1_RECT_F& at = card.drawn;  // a card on its way in can be smaller
        float cardX = (x - at.left) / (at.right - at.left) * cardWidth, cardY = (y - at.top) / (at.bottom - at.top) * card.height;
        if (card.goneAt || card.mutedAt || !Inside(ShownPart(card, {0, 0, cardWidth, card.height}), cardX, cardY)) {
            continue;
        }
        if (card.muteOpen) {  // the list covers the buttons and the reply box
            for (int t = 0; t < kMuteTimeCount; t++) {
                if (Inside(MuteChoiceRect(card, t, g_settings.width - 2 * kPad), cardX, cardY)) {
                    return {(int)i, Part::MuteChoice, t};
                }
            }
            return {(int)i, Part::Body};
        }
        if (card.info.hasInput && Inside(InputRect(card), cardX, cardY)) {
            return {(int)i, Part::Input};
        }
        for (int b = 0; b < (int)card.info.buttons.size(); b++) {
            if (Inside(ButtonRect(card, b), cardX, cardY)) {
                return {(int)i, Part::Button, b};
            }
        }
        return {(int)i, Part::Body};
    }
    auto on = [&](D2D1_POINT_2F at) { return std::hypot(x - at.x, y - at.y) <= kRoundButton / 2 + 1; };
    if (g_beside.shown) {
        for (size_t i = 0; i < g_cards.size(); i++) {
            if (g_cards[i].info.id == g_beside.card && !g_cards[i].goneAt) {
                if (on(g_beside.close)) {
                    return {(int)i, Part::Close};
                }
                if (on(g_beside.mute)) {
                    return {(int)i, Part::Mute};
                }
                if (Inside(g_beside.way, x, y)) {
                    return {(int)i, Part::Beside};
                }
            }
        }
    }
    if (g_clearButton.shown && on(g_clearButton.at)) {
        return {-1, Part::ClearAll};
    }
    return {};
}

void CloseMuteLists() {
    for (auto& card : g_cards) {
        card.muteOpen = false;
    }
}

void MutedUntilNote(Card& clicked, ULONGLONG minutes);

// Mutes an app for a while (only in memory) or for good (kMuteForever, saved): its cards go (the notifications stay
// in the notification center) and its next toasts get none until the time is up.
// The clicked card says until when for a moment (kMutedMs), then goes; the app's other cards go at once.
void MuteApp(Card& clicked, ULONGLONG minutes) {
    std::wstring app = clicked.info.app;
    std::erase_if(g_muted, [&](const auto& m) { return _wcsicmp(m.first.c_str(), app.c_str()) == 0; });
    ULONGLONG now = NowMs();
    if (minutes == kMuteForever) {
        g_mutedForever.push_back(app);
        SaveMutedForever();
        Wh_Log(L"Muted %s for good", app.c_str());
        clicked.mutedNote = PolishUI() ? L"Wyciszono na stałe" : L"Muted for good";
    } else {
        g_muted.push_back({app, GetTickCount64() + minutes * 60 * 1000});
        Wh_Log(L"Muted %s for %llu min", app.c_str(), minutes);
        MutedUntilNote(clicked, minutes);
    }
    clicked.mutedAt = now;
    clicked.muteOpen = false;
    clicked.info.inputFocused = false;
    g_skipped.push_back(clicked.info.id);
    for (auto& card : g_cards) {
        if (!card.goneAt && !card.mutedAt && _wcsicmp(card.info.app.c_str(), app.c_str()) == 0) {
            card.info.inputFocused = false;
            card.muteOpen = false;
            card.goneAt = now;
            g_skipped.push_back(card.info.id);
        }
    }
}

// "Muted until 13:45" (in the user's clock format), with "tomorrow" for a day.
void MutedUntilNote(Card& clicked, ULONGLONG minutes) {
    // The end time in the user's clock format (13:45 or 1:45 PM).
    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);
    ULARGE_INTEGER t{{ft.dwLowDateTime, ft.dwHighDateTime}};
    t.QuadPart += minutes * 60 * 10000000ULL;
    ft = {t.LowPart, t.HighPart};
    FILETIME localFt;
    SYSTEMTIME local{};
    wchar_t clock[32] = L"";
    if (FileTimeToLocalFileTime(&ft, &localFt) && FileTimeToSystemTime(&localFt, &local)) {
        GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT, TIME_NOSECONDS, &local, nullptr, clock, ARRAYSIZE(clock));
    }
    clicked.mutedNote = (PolishUI() ? L"Wyciszono do " : L"Muted until ") + std::wstring(clock);
    if (minutes >= 24 * 60) {
        clicked.mutedNote += PolishUI() ? L" jutro" : L" tomorrow";
    }
}

// The reply is typed on the card itself: the card window takes the keyboard while its reply box is focused, and the
// text goes to the toast only with the button (see Command::reply). So typing is instant and needs no hidden window.
Card* TypingCard() {
    auto it = std::find_if(g_cards.begin(), g_cards.end(), [](const Card& c) { return c.info.inputFocused && !c.goneAt; });
    return it == g_cards.end() ? nullptr : &*it;
}

void EndTyping() {
    bool was = false;
    for (auto& card : g_cards) {
        was = was || card.info.inputFocused;
        card.info.inputFocused = false;
    }
    if (was) {
        ApplySnapshot();  // a card whose toast went meanwhile goes now
        Redraw();
    }
}

void StartTyping(HWND hwnd, Card& card) {
    for (auto& other : g_cards) {
        other.info.inputFocused = false;
    }
    card.info.inputFocused = true;
    // Never activated by a click (WM_MOUSEACTIVATE): only now, for the keyboard. Clicking elsewhere ends it.
    SetForegroundWindow(hwnd);
    SetFocus(hwnd);
}

// A pressed button goes at once; the worker presses it on the banner or in the notification center meanwhile.
// Skipped, so the toast doesn't get a card again while Windows still has it (e.g. after Snooze).
void SendReply(Card& card, int button) {
    EndCooldown(card);
    if (!card.copiedAt) {
        card.pressedButton = button;
        card.pressedAt = NowMs();
    }
    if (button == card.copyButton) {
        // The mod's own button: the code goes to the clipboard, the button says so for a moment, then the card
        // closes (Render); the toast stays in the center.
        if (card.copiedAt) {
            return;
        }
        bool ok = CopyText(g_window, card.code);
        card.info.buttons[button] = ok ? std::wstring(L"✓") : std::wstring(L"✗");
        card.info.inputFocused = false;
        card.copiedAt = NowMs();
        EndTyping();
        return;
    }
    SendCommand(card.info, Action::Button, button);
    card.info.inputValue.clear();
    card.info.inputFocused = false;
    card.goneAt = NowMs();
    g_skipped.push_back(card.info.id);
    EndTyping();
}

bool CreateFormats();

void UpdateAway() {
    g_away = (g_displayOff || g_locked) && g_settings.holdScreenOff;
    SetEvent(g_wakeEvent);
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP_SNAPSHOT:
            ApplySnapshot();
            Redraw();
            return 0;
        case WM_APP_GLASS:  // the capture ended, or the screen or Windows' settings changed: set the glass up again
            if (!g_cards.empty()) {
                if (!wParam) {  // not for the lens' own failure (GlassBroke)
                    g_glassLost = false;
                    g_lensFails = 0;
                }
                g_prepareGlass = true;
                Redraw();
            }
            return 0;
        case WM_TIMER:
            if (wParam == kNoteTimer) {
                KillTimer(hwnd, kNoteTimer);
                Redraw();
            } else if (wParam == kLensTimer) {
                KillTimer(hwnd, kLensTimer);
                PostMessage(hwnd, WM_APP_GLASS, 1, 0);
            }
            return 0;
        case WM_DISPLAYCHANGE:
            if (MONITORINFO mi{sizeof(mi)}; g_monitor && !GetMonitorInfoW(g_monitor, &mi)) {
                g_monitor = nullptr;  // it is gone: the primary one, then
            }
            PostMessage(hwnd, WM_APP_GLASS, 0, 0);
            return 0;
        case WM_SETTINGCHANGE:  // transparency effects or high contrast may have been turned on or off
            if ((AllowedMaterial() == Material::Solid) != (g_material == Material::Solid)) {
                PostMessage(hwnd, WM_APP_GLASS, 0, 0);
            }
            break;
        case WM_APP_CENTER:
            SetWindowTextW(hwnd, wParam ? kCenterTitle : kCardTitle);
            return 0;
        case WM_POWERBROADCAST:
            if (wParam == PBT_APMRESUMEAUTOMATIC ||
                ((wParam == PBT_APMPOWERSTATUSCHANGE || wParam == PBT_POWERSETTINGCHANGE) && (AllowedMaterial() == Material::Solid) != (g_material == Material::Solid))) {
                PostMessage(hwnd, WM_APP_GLASS, 0, 0);  // battery saver, or a capture that slept
            }
            if (wParam == PBT_POWERSETTINGCHANGE) {
                auto setting = (const POWERBROADCAST_SETTING*)lParam;
                if (IsEqualGUID(setting->PowerSetting, kDisplayState) && setting->DataLength >= sizeof(DWORD)) {
                    bool off = *(const DWORD*)setting->Data == 0;  // 1 on, 2 dimmed
                    if (g_displayOff != off) {
                        Wh_Log(L"Screen %s", off ? L"off" : L"on");
                        PostMessage(hwnd, WM_APP_GLASS, 0, 0);  // no lens while it is off
                    }
                    g_displayOff = off;
                    UpdateAway();
                }
            }
            return TRUE;
        case WM_WTSSESSION_CHANGE:
            if (wParam == WTS_SESSION_LOCK || wParam == WTS_SESSION_UNLOCK) {
                g_locked = wParam == WTS_SESSION_LOCK;
                Wh_Log(L"PC %s", wParam == WTS_SESSION_LOCK ? L"locked" : L"unlocked");
                PostMessage(hwnd, WM_APP_GLASS, 0, 0);  // the lock screen ends the capture
                UpdateAway();
            }
            return 0;
        case WM_APP_REHOOK:
            if (g_eventHook) {
                UnhookWinEvent(g_eventHook);
            }
            g_eventHook = HookBannerEvents();
            Wh_Log(L"Watching ShellExperienceHost %lu", g_shellPid.load());
            return 0;
        case WM_APP_SETTINGS: {
            // Size, lines, colors and avatars change the cards already shown.
            const Settings before = g_settings;
            LoadSettings();
            g_prepareGlass = true;
            g_glassLost = false;
            g_lensFails = 0;
            g_glassRetryAt = 0;
            UpdateAway();
            g_theme = CurrentTheme();
            CreateFormats();
            for (auto& card : g_cards) {
                card.showAvatar = g_settings.showAvatars && RuleFor(card.info.app).avatar;
                ReleaseCard(card);
                card.title = card.text = nullptr;
                card.avatar = nullptr;
                LayoutCard(card);
            }
            Redraw();
            if (PickedSound(before)) {  // as a card with the default sound, at full volume and outside the cooldown
                PlayCardSound({}, g_settings.soundFile, g_settings.chime, 1);
            }
            return 0;
        }
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_MOUSEMOVE: {
            Hit hit = HitTest(POINT{(short)LOWORD(lParam), (short)HIWORD(lParam)});
            g_holdUntil = hit.part != Part::None ? ULLONG_MAX : GetTickCount64() + kHoverGraceMs;
            if (!(hit == g_hover)) {
                if (hit.card != g_hover.card) {
                    CloseMuteLists();
                }
                g_hover = hit;
                TRACKMOUSEEVENT tme{sizeof(tme), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&tme);
                Redraw();
            }
            return 0;
        }
        case WM_MOUSELEAVE:
            g_holdUntil = GetTickCount64() + kHoverGraceMs;
            g_hover = {};
            CloseMuteLists();
            Redraw();
            return 0;
        case WM_LBUTTONUP: {
            Hit hit = HitTest(POINT{(short)LOWORD(lParam), (short)HIWORD(lParam)});
            if (hit.part == Part::ClearAll) {
                ClearAll();
                Redraw();
            }
            if (hit.card < 0) {
                return 0;
            }
            Card& card = g_cards[hit.card];
            switch (hit.part) {
                case Part::Body:
                    if (card.muteOpen) {  // a click beside the list's times only closes it
                        card.muteOpen = false;
                        break;
                    }
                    [[fallthrough]];
                case Part::Close:
                    if (hit.part == Part::Body) {
                        EndCooldown(card);
                    }
                    SendCommand(card.info, hit.part == Part::Body ? Action::Open : Action::Dismiss);
                    card.info.inputFocused = false;
                    card.goneAt = NowMs();
                    g_skipped.push_back(card.info.id);  // the banner may still list it: no new card for it
                    break;
                case Part::Mute:
                    card.muteOpen = !card.muteOpen;
                    break;
                case Part::MuteChoice:
                    MuteApp(card, kMuteTimes[hit.index].minutes);
                    break;
                case Part::Button:
                    SendReply(card, hit.index);
                    break;
                case Part::Input:
                    StartTyping(hwnd, card);
                    break;
                case Part::Beside:
                case Part::ClearAll:
                case Part::None:
                    break;
            }
            Redraw();
            return 0;
        }
        case WM_KILLFOCUS:
            if (!g_closing) {  // also sent while the window is destroyed
                EndTyping();
            }
            return 0;
        case WM_CHAR: {
            Card* card = TypingCard();
            if (!card) {
                return 0;
            }
            std::wstring& text = card->info.inputValue;
            wchar_t c = (wchar_t)wParam;
            if (c == L'\r') {
                if (!card->info.buttons.empty() && card->copyButton != 0) {
                    SendReply(*card, 0);  // Enter sends with the first button, like the toast's reply box
                }
            } else if (c == 27) {
                EndTyping();
            } else if (c == L'\b') {
                if (!text.empty()) {
                    text.pop_back();
                    if (!text.empty() && IS_HIGH_SURROGATE(text.back())) {
                        text.pop_back();
                    }
                }
            } else if (c == 0x7F) {  // Ctrl+Backspace: the last word
                while (!text.empty() && iswspace(text.back())) text.pop_back();
                while (!text.empty() && !iswspace(text.back())) text.pop_back();
            } else if (c == 0x16) {  // Ctrl+V
                if (OpenClipboard(hwnd)) {
                    if (HANDLE data = GetClipboardData(CF_UNICODETEXT)) {
                        if (auto clip = (const wchar_t*)GlobalLock(data)) {
                            for (const wchar_t* p = clip; *p; p++) {
                                text += *p == L'\r' || *p == L'\n' || *p == L'\t' ? L' ' : *p;
                            }
                            GlobalUnlock(data);
                        }
                    }
                    CloseClipboard();
                }
            } else if (c >= 0x20) {
                text += c;
            }
            Redraw();
            return 0;
        }
        case WM_SETCURSOR: {
            POINT pt;
            GetCursorPos(&pt);
            ScreenToClient(hwnd, &pt);
            SetCursor(LoadCursor(nullptr, HitTest(pt).part == Part::Input ? IDC_IBEAM : IDC_HAND));
            return TRUE;
        }
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// The text formats, in the sizes of the style.
bool CreateFormats() {
    for (IDWriteTextFormat** f : {&g_titleFormat, &g_textFormat, &g_letterFormat, &g_buttonFormat, &g_fieldFormat, &g_badgeFormat}) {
        if (*f) {
            (*f)->Release();
            *f = nullptr;
        }
    }
    auto format = [](DWRITE_FONT_WEIGHT weight, float size, IDWriteTextFormat** out) {
        g_dwrite->CreateTextFormat(L"Segoe UI", nullptr, weight, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                   size, L"", out);
    };
    format(DWRITE_FONT_WEIGHT_SEMI_BOLD, Look().font, &g_titleFormat);
    format(DWRITE_FONT_WEIGHT_NORMAL, Look().font, &g_textFormat);
    format(DWRITE_FONT_WEIGHT_SEMI_BOLD, 17, &g_letterFormat);
    format(DWRITE_FONT_WEIGHT_SEMI_BOLD, Look().font, &g_buttonFormat);
    format(DWRITE_FONT_WEIGHT_NORMAL, Look().font, &g_fieldFormat);
    format(DWRITE_FONT_WEIGHT_NORMAL, Look().badgeFont, &g_badgeFormat);  // without it stacks just show no count
    if (g_badgeFormat) {
        g_badgeFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        g_badgeFormat->SetTextAlignment(IsMaterial() ? DWRITE_TEXT_ALIGNMENT_CENTER : DWRITE_TEXT_ALIGNMENT_TRAILING);
        g_badgeFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    }
    if (!g_titleFormat || !g_textFormat || !g_letterFormat || !g_buttonFormat || !g_fieldFormat) {
        return false;
    }
    // Name on one line, text on at most maxLines lines, both cut with an ellipsis (text-overflow, -webkit-line-clamp).
    DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
    for (IDWriteTextFormat* f : {g_titleFormat, g_textFormat, g_buttonFormat, g_fieldFormat}) {
        IDWriteInlineObject* ellipsis = nullptr;
        g_dwrite->CreateEllipsisTrimmingSign(f, &ellipsis);
        f->SetTrimming(&trimming, ellipsis);
        if (ellipsis) {
            ellipsis->Release();
        }
    }
    for (IDWriteTextFormat* f : {g_titleFormat, g_textFormat}) {
        f->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, Look().line, Look().line * 0.8f);
    }
    g_titleFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
    g_textFormat->SetWordWrapping(DWRITE_WORD_WRAPPING_EMERGENCY_BREAK);
    for (IDWriteTextFormat* f : {g_buttonFormat, g_fieldFormat}) {
        f->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP);
        f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    }
    g_buttonFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    g_letterFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
    g_letterFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
    return true;
}

bool CreateResources() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, __uuidof(ID2D1Factory), nullptr,
                                 reinterpret_cast<void**>(&g_d2d))) ||
        FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(&g_dwrite)))) {
        return false;
    }
    // Without WIC the cards just show letters instead of avatars.
    CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&g_wic));
    if (!CreateFormats()) {
        return false;
    }
    // Icon font for the mute button; without one the button is an empty circle.
    IDWriteFontCollection* fonts = nullptr;
    if (SUCCEEDED(g_dwrite->GetSystemFontCollection(&fonts, FALSE))) {
        for (const wchar_t* family : {L"Segoe Fluent Icons", L"Segoe MDL2 Assets"}) {
            UINT32 at = 0;
            BOOL exists = FALSE;
            if (SUCCEEDED(fonts->FindFamilyName(family, &at, &exists)) && exists) {
                g_dwrite->CreateTextFormat(family, nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                                           DWRITE_FONT_STRETCH_NORMAL, 11, L"", &g_iconFormat);
                g_dwrite->CreateTextFormat(family, nullptr, DWRITE_FONT_WEIGHT_NORMAL, DWRITE_FONT_STYLE_NORMAL,
                                           DWRITE_FONT_STRETCH_NORMAL, 18, L"", &g_bigIconFormat);
                break;
            }
        }
        fonts->Release();
    }
    for (IDWriteTextFormat* f : {g_iconFormat, g_bigIconFormat}) {
        if (f) {
            f->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
            f->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }
    }

    D2D1_RENDER_TARGET_PROPERTIES props{D2D1_RENDER_TARGET_TYPE_DEFAULT,
                                        {DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED},
                                        0,
                                        0,
                                        D2D1_RENDER_TARGET_USAGE_NONE,
                                        D2D1_FEATURE_LEVEL_DEFAULT};
    if (FAILED(g_d2d->CreateDCRenderTarget(&props, &g_target))) {
        return false;
    }
    g_target->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    g_memDC = CreateCompatibleDC(nullptr);
    return true;
}

void ReleaseResources() {
    for (auto& card : g_cards) {
        ReleaseCard(card);
    }
    g_cards.clear();
    for (auto& entry : g_iconCache) {
        if (entry.icon) {
            entry.icon->Release();
        }
    }
    g_iconCache.clear();
    if (g_bitmap) {
        DeleteObject(g_bitmap);
    }
    if (g_memDC) {
        DeleteDC(g_memDC);
    }
    if (g_hitDC) {
        DeleteDC(g_hitDC);
    }
    if (g_hitBitmap) {
        DeleteObject(g_hitBitmap);
    }
    for (IUnknown* object : std::initializer_list<IUnknown*>{g_shadow, g_target, g_badgeFormat, g_iconFormat, g_bigIconFormat, g_fieldFormat, g_buttonFormat, g_letterFormat,
                                                             g_textFormat, g_titleFormat, g_dwrite, g_wic, g_d2d}) {
        if (object) {
            object->Release();
        }
    }
}

DWORD WINAPI UiThread(LPVOID) {
    if (!IsShellProcess()) {
        return 0;
    }
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    WNDCLASSW wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = (HINSTANCE)&__ImageBase;
    wc.lpszClassName = kWindowClass;
    // The card window hides the banners (SetWindowPos_Hook), so it comes only once the worker can read toasts; if the
    // worker ends first (no UI Automation), the normal banners stay.
    HANDLE waits[] = {g_stopEvent, g_workerReady, g_workerThread};
    bool workerReady = WaitForMultipleObjects(3, waits, FALSE, INFINITE) == WAIT_OBJECT_0 + 1;
    if (!workerReady) {
        Wh_Log(L"No card window: the worker didn't start");
    } else if (!CreateResources()) {
        Wh_Log(L"Direct2D/DirectWrite unavailable");
    } else if (!RegisterClassW(&wc)) {
        Wh_Log(L"Registering the window class failed (%lu)", GetLastError());
    } else {
        WNDCLASSW glassClass{};
        glassClass.lpfnWndProc = DefWindowProcW;
        glassClass.hInstance = wc.hInstance;
        glassClass.lpszClassName = kGlassClass;
        RegisterClassW(&glassClass);  // without it the cards are solid
        g_window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE, kWindowClass,
                                   kCardTitle, WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
        Wh_Log(L"Card window %p (error %lu)", g_window.load(), g_window ? 0 : GetLastError());
        g_lookTimer = CreateWaitableTimerExW(nullptr, nullptr, 0x2 /* CREATE_WAITABLE_TIMER_HIGH_RESOLUTION */, TIMER_ALL_ACCESS);
        if (!g_lookTimer) {
            g_lookTimer = CreateWaitableTimerW(nullptr, FALSE, nullptr);
        }
        WarmGlass();
        // Out-of-context window events arrive through this thread's message loop.
        g_eventHook = HookBannerEvents();
        // Tells when the screen goes off and on (and its state now, right away).
        HPOWERNOTIFY power = g_window ? RegisterPowerSettingNotification(g_window, &kDisplayState,
                                                                         DEVICE_NOTIFY_WINDOW_HANDLE)
                                      : nullptr;
        HPOWERNOTIFY saving = g_window ? RegisterPowerSettingNotification(g_window, &kPowerSaving, DEVICE_NOTIFY_WINDOW_HANDLE)
                                       : nullptr;
        // Tells when the PC is locked and unlocked.
        bool session = g_window && WTSRegisterSessionNotification(g_window, NOTIFY_FOR_THIS_SESSION);
        // Waiting on the stop event directly: a WM_QUIT posted before this thread had a message queue would be lost.
        // While animating it doesn't wait: after the messages, DwmFlush waits for the next screen refresh and a frame
        // is drawn, so animations run at the monitor's rate (60, 144 Hz...) instead of a ~64 Hz timer.
        for (;;) {
            HANDLE events[3] = {g_stopEvent};
            DWORD count = 1;
            if (g_glass && g_glass->compared) {
                events[count++] = g_glass->compared;
            }
            if (g_lookTimer) {
                events[count++] = g_lookTimer;
            }
            if (GlassLooks() && g_lookTimer) {
                LARGE_INTEGER due;
                due.QuadPart = -10000LL * std::max<DWORD>(g_glass->LookAgainIn(), 1);
                SetWaitableTimer(g_lookTimer, &due, 0, nullptr, nullptr, FALSE);
            }
            DWORD woke = MsgWaitForMultipleObjects(count, events, FALSE, g_animating ? 0 : INFINITE, QS_ALLINPUT);
            if (woke == WAIT_OBJECT_0 || woke == WAIT_FAILED) {
                break;
            }
            if (g_glass && woke == WAIT_OBJECT_0 + 1 && events[1] == g_glass->compared) {
                GlassCompared();
            }
            GlassFrame();
            MSG msg;
            while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
                TranslateMessage(&msg);  // keys to WM_CHAR for the reply typed on a card
                DispatchMessage(&msg);
            }
            if (g_animating) {
                if (FAILED(DwmFlush())) {
                    Sleep(8);
                }
                Redraw();
            }
        }
        if (g_eventHook) {
            UnhookWinEvent(g_eventHook);
            g_eventHook = nullptr;
        }
        if (power) {
            UnregisterPowerSettingNotification(power);
        }
        if (saving) {
            UnregisterPowerSettingNotification(saving);
        }
        if (session) {
            WTSUnRegisterSessionNotification(g_window);
        }
        g_closing = true;
        g_glass.reset();
        g_material = Material::Solid;
        HWND window = g_window.exchange(nullptr);
        DestroyWindow(window);
        EndGlassQueue();
        if (g_lookTimer) {
            CloseHandle(g_lookTimer);
            g_lookTimer = nullptr;
        }
        UnregisterClassW(kGlassClass, wc.hInstance);
        UnregisterClassW(kWindowClass, wc.hInstance);
    }
    if (!g_softSound.empty()) {
        PlaySoundW(nullptr, nullptr, 0);  // stop a quieter sound or a chime before g_softSound is freed
    }
    ReleaseResources();
    // Not winrt::clear_factory_cache(): it crashes when built with Windhawk's compiler (a misaligned 16-byte exchange).
    // What stays cached are a few of Windows' own factories.
    CoUninitialize();
    return 0;
}

bool StartCards() {
    g_stopEvent = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_wakeEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    g_workerReady = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent || !g_wakeEvent || !g_workerReady) {
        return false;
    }
    // History (fork): its own thread, started first so the others can queue from the start; the cards work
    // without it.
    g_historyStop = CreateEvent(nullptr, TRUE, FALSE, nullptr);
    g_historyEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);
    if (g_historyStop && g_historyEvent) {
        g_historyThread = CreateThread(nullptr, 0, HistoryThread, nullptr, 0, nullptr);
    }
    // The worker first: the card thread waits for it (see UiThread).
    g_workerThread = CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    if (!g_workerThread) {
        return false;
    }
    g_uiThread = CreateThread(nullptr, 0, UiThread, nullptr, 0, nullptr);
    return g_uiThread != nullptr;
}

// Both threads end soon after the stop event: the card thread waits on it, the worker checks it between toasts
// and while reading a new one.
// Neither sends messages to the thread unloading the mod, so waiting without a timeout can't deadlock, and the mod's
// code is never freed while one of them still runs.
void StopCards() {
    if (g_stopEvent) {
        SetEvent(g_stopEvent);
    }
    for (HANDLE thread : {g_uiThread, g_workerThread}) {
        if (thread) {
            WaitForSingleObject(thread, INFINITE);
        }
    }
    // Last, so that it can write what they queued while ending. It tries a locked file only for a moment.
    if (g_historyThread) {
        SetEvent(g_historyStop);
        WaitForSingleObject(g_historyThread, INFINITE);
    }
    for (HANDLE* handle : {&g_uiThread, &g_workerThread, &g_historyThread, &g_historyEvent, &g_historyStop, &g_wakeEvent,
                           &g_workerReady, &g_stopEvent}) {
        if (*handle) {
            CloseHandle(*handle);
            *handle = nullptr;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Process roles: ShellExperienceHost only hides the banner; explorer hides it too (some builds move it from there),
// and the shell's explorer also reads the toasts and draws the cards (IsShellProcess). Windhawk's separate "tool mod"
// process didn't survive reloads, and explorer is always running anyway.

// Sound: ShellExperienceHost plays a toast's sound by opening its .wav when the banner comes up, and banners come one
// at a time (about 7 s each), so with the cards the sounds would keep coming after the cards are gone. While the card
// window exists, opening a sound from %WINDIR%\Media fails there, and the card thread plays one sound per new batch
// of cards (PlayCardSound). Looping alarm and call sounds (Alarm*, Ring*) stay with Windows: those toasts wait for
// their banner anyway.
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
            Wh_Log(L"Banner sound muted");
            SetLastError(ERROR_FILE_NOT_FOUND);
            return INVALID_HANDLE_VALUE;
        }
    }
    return CreateFileW_Original(name, access, share, sa, disposition, flags, templateFile);
}

BOOL Wh_ModInit() {
    WCHAR path[MAX_PATH];
    if (!GetModuleFileName(nullptr, path, ARRAYSIZE(path))) {
        return FALSE;
    }
    const WCHAR* base = wcsrchr(path, L'\\');
    base = base ? base + 1 : path;
    bool explorer = _wcsicmp(base, L"explorer.exe") == 0;
    if (!explorer && _wcsicmp(base, L"ShellExperienceHost.exe") != 0) {
        return FALSE;
    }
    WindhawkUtils::SetFunctionHook(SetWindowPos, SetWindowPos_Hook, &SetWindowPos_Original);
    if (!explorer) {
        // kernelbase's export: kernel32's CreateFileW is only a stub, and most Windows DLLs call kernelbase directly.
        if (auto createFile = (CreateFileW_t)(void*)GetProcAddress(GetModuleHandleW(L"kernelbase.dll"), "CreateFileW")) {
            WindhawkUtils::SetFunctionHook(createFile, CreateFileW_Hook, &CreateFileW_Original);
        }
    }
    g_explorer = explorer;
    Wh_Log(L"Loaded in %s", base);
    return TRUE;
}

void Wh_ModAfterInit() {
    HideExistingBanner();
    LoadSettings();
    if (g_explorer) {
        LoadHistorySetting();
    }
    if (g_explorer && !StartCards()) {
        Wh_Log(L"Starting the cards failed");
    }
}

void Wh_ModSettingsChanged() {
    if (g_explorer) {
        LoadHistorySetting();
    }
    if (!g_explorer) {
        LoadSettings();  // ShellExperienceHost: only the sound mode matters here (see g_soundMode)
    } else if (HWND window = g_window) {
        PostMessage(window, WM_APP_SETTINGS, 0, 0);
    }
}

void Wh_ModBeforeUninit() {
    // A banner that stays up (a reminder, an alarm) would otherwise stay off the screen until Windows moves it.
    RestoreBanner();
}

void Wh_ModUninit() {
    if (g_explorer) {
        StopCards();
    }
}

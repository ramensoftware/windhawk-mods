// ==WindhawkMod==
// @id              taskbar-pets
// @name            Taskbar Pets
// @description     Lively animated pets that roam your taskbar, plus one switch to clear the tray area. Eight pets, moods, hats, games and more
// @version         1.0
// @license         GPL-3.0-or-later
// @author          devKAI
// @github          https://github.com/kai-lab527
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lversion -lgdi32 -lwinmm
// ==/WindhawkMod==

// License: GPL v3. The taskbar access and hooking code is taken from
// "Taskbar tray system icon tweaks" by m417z (ramensoftware/windhawk-mods).

// ==WindhawkModReadme==
/*
# Taskbar Pets

![Taskbar Pets banner](https://i.imgur.com/6N2md2H.png)

Swap your Windows 11 tray clutter for lively pets that walk on top of the
taskbar.

## Features

- **Eight pets:** Sprout, Cat, Ghost, Chick, Frog, Bunny, Dragon and Robot. Use
  any mix. Each faces the way it moves and has its own habits.
- **Hats:** Santa, party or crown, or automatic Santa hats until December 26.
- **Moods:** pets get hungry and bored over time and remember it between
  sessions.
- **Pet only mode (optional, off by default):** one switch hides the arrow,
  app tray icons, volume, network, battery, bell, time and date. Your taskbar
  apps stay.

## Things to try

- **Point at a pet** to pet it and see its name and mood.
- **Drag** a pet and let go to fling it.
- **Ctrl + Alt + F** drops a snack at the mouse. The winner grows for a while.
- Leave the PC alone and the pets go to bed in their **house**.
- Now and then one pet grows **huge**, scares the others, picks up a copy of a
  taskbar icon and throws it. The icon bounces and whoever it hits is stunned.
  Your real icons are never moved: it is only a drawing.
- Pick two pets as a **couple** in Settings and one follows the other around.
- Pets chase each other, play ball and cuddle. They react to low battery, a
  busy processor, the charger, and notifications (English Windows).
- Optional **sound effects**, off by default.

## Good to know

- Windows 11, standard horizontal taskbar. Pets hide while an app is full
  screen, while a menu or the Start menu is open, or when the taskbar is
  tucked away.
- In Pet only mode, press **Win + N** to open the calendar and notifications.
- Turn off Pet only mode or disable the mod to bring everything back.
- Settings are grouped: Taskbar, Pets, Names, Behavior, Fun and Sound.

## Credits

Created by **devKAI**. Taskbar access and hooking code is based on
*Taskbar tray system icon tweaks* by **m417z**, licensed under GPL v3.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Taskbar:
  - petOnly: false
    $name: Pet only mode
    $description: Hides everything in the tray area except the pets
  - position: top
    $name: Where pets walk
    $options:
    - top: On top of the taskbar
    - inside: Inside the taskbar
- Pets:
  - sprout: true
    $name: "Sprout"
    $description: Strolls around and stops to look
  - cat: false
    $name: "Cat"
    $description: Naps, then suddenly dashes
  - ghost: false
    $name: "Ghost"
    $description: Floats and drifts
  - chick: false
    $name: "Chick"
    $description: Scurries and hops
  - frog: false
    $name: "Frog"
    $description: Sits still, then leaps
  - bunny: false
    $name: "Bunny"
    $description: Hops about all day
  - dragon: false
    $name: "Dragon"
    $description: Stomps around proudly
  - robot: false
    $name: "Robot"
    $description: Walks stiffly, never rushes
  - hat: auto
    $name: Hat
    $description: Auto gives everyone a Santa hat until December 26
    $options:
    - auto: Auto (seasonal)
    - none: No hat
    - santa: Santa hat
    - party: Party hat
    - crown: Crown
- Names:
  - sproutName: Sprout
    $name: "Sprout's name"
  - catName: Cat
    $name: "Cat's name"
  - ghostName: Ghost
    $name: "Ghost's name"
  - chickName: Chick
    $name: "Chick's name"
  - frogName: Frog
    $name: "Frog's name"
  - bunnyName: Bunny
    $name: "Bunny's name"
  - dragonName: Dragon
    $name: "Dragon's name"
  - robotName: Robot
    $name: "Robot's name"
- Behavior:
  - quiet: false
    $name: Quiet mode
    $description: Calm pets only, with no giants, games, running or jumping
  - speed: normal
    $name: Speed
    $options:
    - slow: Slow
    - normal: Normal
    - fast: Fast
  - petting: true
    $name: Petting
    $description: Point at a pet to give it a heart and see its name and mood
  - drag: true
    $name: Drag and fling pets
  - feeding: true
    $name: Snacks (Ctrl + Alt + F)
  - moods: true
    $name: Moods
    $description: Pets get hungry and bored over time, and remember it
  - sleepMinutes: 3
    $name: Sleep after (minutes away)
    $description: Pets go to bed when you stop using the PC. 0 turns this off.
  - house: right
    $name: Pet house
    $options:
    - right: Right end
    - left: Left end
    - none: No house
  - play: true
    $name: Playing together
    $description: Chase, ball games and cuddles
  - reactions: true
    $name: React to the PC
    $description: Low battery, busy processor and plugging in the charger
  - notifications: true
    $name: React to notifications
    $description: Pets run to the corner when a notification pops up (English Windows)
- Fun:
  - giant: true
    $name: Giant pet moments
    $description: A pet sometimes turns huge and throws an icon
  - giantEvery: normal
    $name: How often giants appear
    $options:
    - normal: Sometimes
    - often: Often
    - rare: Rarely
  - love1: none
    $name: Couple - first pet
    $description: Both pets must be switched on
    $options:
    - none: Nobody
    - sprout: Sprout
    - cat: Cat
    - ghost: Ghost
    - chick: Chick
    - frog: Frog
    - bunny: Bunny
    - dragon: Dragon
    - robot: Robot
  - love2: none
    $name: Couple - second pet
    $description: Follows the first pet around
    $options:
    - none: Nobody
    - sprout: Sprout
    - cat: Cat
    - ghost: Ghost
    - chick: Chick
    - frog: Frog
    - bunny: Bunny
    - dragon: Dragon
    - robot: Robot
- Sound:
  - enabled: false
    $name: Sound effects
    $description: Little squeaks, pops and thuds
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>
#include <mmsystem.h>

#include <atomic>
#include <algorithm>
#include <cmath>
#include <functional>
#include <list>
#include <optional>
#include <random>
#include <string>
#include <vector>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

using namespace winrt::Windows::UI::Xaml;

struct {
    bool petOnly;
    bool insideTaskbar;
    bool giant;
    bool petting;
    bool quiet;
    bool drag;
    bool feeding;
    int interval;  // Milliseconds per frame
    int giantMin, giantMax;  // Frames between giant moments
    int house;  // -1 left, 1 right, 0 none
    bool play;
    bool reactions;
    int sleepMinutes;
    std::wstring names[8];
    int love[2];  // Pet kinds, or -1
    bool pets[8];
    int hat;  // 0 auto, 1 none, 2 santa, 3 party, 4 crown
    bool moods;
    bool notifications;
    bool sound;
} g_settings;

std::atomic<bool> g_systemTrayModuleHooked;
std::atomic<bool> g_unloading;
std::atomic<bool> g_classRegistered;

using FrameworkElementLoadedEventRevoker = winrt::impl::event_revoker<
    IFrameworkElement,
    &winrt::impl::abi<IFrameworkElement>::type::remove_Loaded>;

[[clang::no_destroy]] std::optional<
    std::list<FrameworkElementLoadedEventRevoker>> g_autoRevokerList{
    std::in_place};

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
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

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

// ============================================================
// PET DATA: sprites, colors and personalities
// ============================================================

struct PetLook {
    const char* rows[7];
    const char* feet[2];  // Two animation frames
    winrt::Windows::UI::Color body;
    winrt::Windows::UI::Color accent;
    // Personality: chances (%) of resting, running or jumping, else walking
    int rest, run, jump;
    double walkSpeed, runSpeed, jumpHeight;
};

// Side views facing right. B = body, A = accent, K = eye
const PetLook kPets[] = {
    {{"......AA....", ".....A......", "...BBBBBB...", "..BBBBBBBB..",
      "..BBBBBKBB..", "..BBBBBBBB..", "..BBBBBBBB.."},
     {"...BB..BB...", "....BB.BB..."},
     {255, 45, 190, 175}, {255, 110, 200, 70}, 35, 5, 10, 1.0, 2.5, 10},
    {{"........B..B", "B.......BBBB", "B.......BBKB", "B.......BBBA",
      ".B.BBBBBBBB.", "..BBBBBBBB..", "..BBBBBBBB.."},
     {"..B.B..B.B..", "...B....B..."},
     {255, 120, 120, 135}, {255, 240, 130, 160}, 50, 18, 8, 0.8, 4.5, 16},
    {{"....BBBB....", "...BBBBBB...", "..BBBBBKBK..", "..BBBBBKBK..",
      "..BBBBBBBB..", ".BBBBBBBBB..", "BBBBBBBBBB.."},
     {"B..BB.BB.B..", ".BB..BB.BB.."},
     {255, 150, 120, 220}, {255, 80, 60, 130}, 15, 10, 0, 0.6, 1.8, 0},
    {{".....B......", "......BBB...", "......BKB...", "......BBBAA.",
      ".B..BBBBB...", ".BBBBBBBB...", "..BBBBBBB..."},
     {"....A..A....", ".....AA....."},
     {255, 240, 190, 30}, {255, 235, 110, 30}, 25, 30, 25, 1.6, 3.5, 8},
    {{"............", ".......BB...", "......BKKB..", "...BBBBBBBB.",
      "..BBBBBBBBBB", ".BBBBAAAAAA.", "BBBBBBAAAA.."},
     {"BB.....BB...", ".BB.....BB.."},
     {255, 70, 160, 60}, {255, 180, 220, 120}, 60, 0, 40, 0.8, 0.8, 22},
    // Bunny
    {{"........B.B.", "........B.B.", ".......BBBB.", ".......BBKB.",
      ".B.BBBBBBBBA", "..BBBBBBBB..", "..BBBBBBBB.."},
     {"..BB....BB..", "...BB..BB..."},
     {255, 230, 215, 240}, {255, 240, 130, 160}, 30, 15, 40, 1.0, 3.5, 14},
    // Dragon
    {{"........A.A.", "..A.....BBBB", ".AAA....BKBB", "..BBBBBBBBBB",
      "BBBBBBBBBBB.", ".BBBBBBBBBB.", "..BBBBBBBB.."},
     {"..BB....BB..", "...BB..BB..."},
     {255, 90, 180, 90}, {255, 240, 170, 40}, 35, 20, 15, 1.0, 3.0, 12},
    // Robot
    {{".....A......", ".....B......", "..BBBBBBBB..", "..BBBBBKKB..",
      "..BBBBBBBB..", ".BBBBAABBBB.", "..BBBBBBBB.."},
     {"..BB....BB..", "..B......B.."},
     {255, 150, 165, 185}, {255, 240, 200, 40}, 30, 5, 5, 0.9, 2.5, 8},
};

constexpr int kPetCount = 8;
const wchar_t* const kKinds[kPetCount] = {L"sprout", L"cat",   L"ghost",
                                          L"chick",  L"frog",  L"bunny",
                                          L"dragon", L"robot"};
constexpr double kCell = 2.5;  // Fixed medium size
constexpr double kPetWidth = 12 * kCell;
constexpr double kPetHeight = 8 * kCell;
constexpr double kStripHeight = 150;  // Room for the giant and its throw
constexpr double kGiantSize = 3;
constexpr UINT kIdleInterval = 500;  // Timer period while hidden or asleep
constexpr WCHAR kPetClass[] = L"Windhawk_TaskbarPets_" WH_MOD_ID;

// ============================================================
// PET STATE: what each pet and each window remembers
// ============================================================

enum class Mode { rest, walk, run, jump, look, sleep };
enum class Game { none, chase, ball, cuddle };

// Front views, used when a pet looks at you
const char* const kFront[kPetCount][8] = {
    {"......AA....", ".....A......", "...BBBBBB...", "..BBBBBBBB..",
     "..BKBBBBKB..", "..BBBBBBBB..", "..BBBBBBBB..", "...BB..BB..."},
    {"..B......B..", "..BB....BB..", "..BBBBBBBB..", "..BKBBBBKB..",
     "..BBBAABBB..", "...BBBBBB...", "...BBBBBB...", "...BB..BB..."},
    {"....BBBB....", "...BBBBBB...", "..BKKBBKKB..", "..BKKBBKKB..",
     "..BBBBBBBB..", ".BBBBAABBBB.", ".BBBBBBBBBB.", ".BB.BBBB.BB."},
    {".....B......", "....BBBB....", "...BBBBBB...", "...BKBBKB...",
     "...BBAABB...", ".BBBBBBBBBB.", "..BBBBBBBB..", "....A..A...."},
    {"............", "..BB....BB..", ".BKKB..BKKB.", ".BBBBBBBBBB.",
     "BBBBBBBBBBBB", "BBAAAAAAAABB", ".BBBBBBBBBB.", "BB........BB"},
    {"...B....B...", "...B....B...", "...BBBBBB...", "..BBKBBKBB..",
     "..BBBAABBB..", "..BBBBBBBB..", "..BBBBBBBB..", "...BB..BB..."},
    {"..A......A..", "..AA....AA..", "..BBBBBBBB..", "..BKBBBBKB..",
     "..BBBAABBB..", ".BBBBBBBBBB.", ".BBBBBBBBBB.", "..BB....BB.."},
    {".....A......", ".....B......", "..BBBBBBBB..", "..BKKBBKKB..",
     "..BBBBBBBB..", ".BBBAAAABBB.", "..BBBBBBBB..", "..BB....BB.."},
};

struct Walker {
    int kind;
    Mode mode = Mode::rest;
    double x = -1;  // Placed on the first tick
    double lift = 0;
    double size = 1;
    bool scared = false;
    bool petted = false;
    int startled = 0;  // Ticks left
    int stunned = 0;
    bool thrown = false;  // Flung with the mouse
    bool wasPetted = false;
    double speedX = 0, speedY = 0;
    int fed = 0;  // Stays bigger while above 0
    bool inside = false;  // In the house
    int dir = 1;
    int age = 0;
    int duration = 0;
};

enum class Event { none, grow, approach, grab, carry, toss, shrink };

// One see-through window per taskbar
struct PetWindow {
    HWND taskbar;
    std::vector<Walker> walkers;
    std::minstd_rand random{GetTickCount()};
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ oldBitmap = nullptr;
    DWORD* pixels = nullptr;
    int width = 0;
    int height = 0;

    // The name label font, kept between frames
    HFONT font = nullptr;
    int fontHeight = 0;

    // Timer rate: false = normal frame rate, true = slow idle polling
    bool slow = false;

    // The giant moment
    Event event = Event::none;
    int eventAge = 0;
    int countdown = 300;  // The first one comes after about 15 seconds
    int giant = 0;
    bool hasIcon = false;
    double iconX = 0, iconY = 0;  // Relative to the taskbar, unscaled
    std::vector<DWORD> icon;  // Full resolution, 0 = see-through
    int iconSide = 0;
    // The thrown icon, in unscaled units. Height is above the ground
    double flyX = 0, flyHeight = 0, flySpeedX = 0, flySpeedY = 0;
    DWORD iconBack = 0;

    // Games
    Game game = Game::none;
    int gameTicks = 0;
    int gameCountdown = 500;
    int first = 0, second = 0;  // The players
    double ballX = 0, ballLift = 0, ballSpeedX = 0, ballSpeedY = 0;

    // Drawing
    RECT drawn{INT_MAX, INT_MAX, INT_MIN, INT_MIN};  // This frame
    RECT last{INT_MAX, INT_MAX, INT_MIN, INT_MIN};   // Previous frame
    bool refresh = true;  // Needs a full update
    bool shown = false;
    bool inside = false;  // Pets walk inside the taskbar
    int hat = 0;  // 0 none, 1 santa, 2 party, 3 crown
    int alert = 0;  // A notification popped up
    bool toast = false;

    // The mouse
    int held = -1;  // The pet being dragged
    POINT cursor{};

    // A snack
    bool snack = false;
    double snackX = 0, snackHeight = 0;
    bool snackKeyDown = false;

    // The PC
    int ticks = 0;
    bool sleeping = false;
    bool tired = false;
    bool busy = false;
    int charger = -1;  // Unknown until the first check
    int celebrate = 0;
    ULONGLONG idleTime = 0, totalTime = 0;
};

std::vector<HWND> g_petWindows;  // Used on the taskbar thread only

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd);
XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd);

// ============================================================
// SOUND AND MOODS
// ============================================================

// ===== Sound =====

// Tiny generated sounds, so the mod needs no files. 0 squeak, 1 thud, 2 pop,
// 3 rumble
std::vector<BYTE>& Tone(int index) {
    static std::vector<BYTE> tones[4];
    static const double spec[4][4] = {{600, 1100, 120, 0},
                                      {140, 60, 150, 0},
                                      {500, 900, 70, 0},
                                      {90, 50, 260, 1}};
    auto& wav = tones[index];
    if (wav.empty()) {
        const int rate = 11025;
        int samples = static_cast<int>(rate * spec[index][2] / 1000);
        wav.resize(44 + samples);
        auto put = [&wav](int offset, const void* data, int size) {
            memcpy(wav.data() + offset, data, size);
        };
        DWORD riff = 36 + samples, fmtSize = 16, byteRate = rate,
              dataSize = samples, sampleRate = rate;
        WORD format = 1, channels = 1, align = 1, bits = 8;
        put(0, "RIFF", 4);
        put(4, &riff, 4);
        put(8, "WAVEfmt ", 8);
        put(16, &fmtSize, 4);
        put(20, &format, 2);
        put(22, &channels, 2);
        put(24, &sampleRate, 4);
        put(28, &byteRate, 4);
        put(32, &align, 2);
        put(34, &bits, 2);
        put(36, "data", 4);
        put(40, &dataSize, 4);

        double phase = 0;
        for (int i = 0; i < samples; i++) {
            double t = static_cast<double>(i) / samples;
            double frequency =
                spec[index][0] + (spec[index][1] - spec[index][0]) * t;
            phase += frequency / rate;
            double wave = spec[index][3] ? (std::fmod(phase, 1.0) < 0.5 ? 1 : -1)
                                         : std::sin(phase * 6.2831853);
            wav[44 + i] = static_cast<BYTE>(128 + 36 * wave * (1 - t));
        }
    }
    return wav;
}

void Sfx(int index) {
    static DWORD last = 0;
    DWORD now = GetTickCount();
    if (!g_settings.sound || now - last < 250) {
        return;
    }
    last = now;
    PlaySound(reinterpret_cast<LPCWSTR>(Tone(index).data()), nullptr,
              SND_MEMORY | SND_ASYNC | SND_NODEFAULT);
}

// ===== Moods =====

double g_hunger[kPetCount];  // 0 full, 100 starving
double g_happy[kPetCount];   // 0 bored, 100 happy
ULONGLONG g_moodTime = 0;
ULONGLONG g_moodSaved = 0;

void LoadMoods() {
    for (int i = 0; i < kPetCount; i++) {
        g_hunger[i] =
            Wh_GetIntValue((std::wstring(L"hunger_") + kKinds[i]).c_str(), 25);
        g_happy[i] =
            Wh_GetIntValue((std::wstring(L"happy_") + kKinds[i]).c_str(), 70);
    }
}

void SaveMoods() {
    for (int i = 0; i < kPetCount; i++) {
        Wh_SetIntValue((std::wstring(L"hunger_") + kKinds[i]).c_str(),
                       static_cast<int>(g_hunger[i]));
        Wh_SetIntValue((std::wstring(L"happy_") + kKinds[i]).c_str(),
                       static_cast<int>(g_happy[i]));
    }
    g_moodSaved = GetTickCount64();
}

void UpdateMoods() {
    ULONGLONG now = GetTickCount64();
    if (!g_moodTime) {
        g_moodTime = g_moodSaved = now;
    }
    double minutes = (now - g_moodTime) / 60000.0;
    g_moodTime = now;
    for (int i = 0; i < kPetCount; i++) {
        g_hunger[i] = std::min(100.0, g_hunger[i] + minutes * 1.5);
        g_happy[i] = std::max(0.0, g_happy[i] - minutes);
    }
    if (now - g_moodSaved > 60000) {
        SaveMoods();
    }
}

bool IsHungry(int kind) {
    return g_settings.moods && g_hunger[kind] > 70;
}

const wchar_t* MoodWord(int kind) {
    return g_hunger[kind] > 70   ? L"Hungry"
           : g_happy[kind] < 30  ? L"Bored"
           : g_happy[kind] > 70  ? L"Happy"
                                 : L"Okay";
}

int Roll(PetWindow& state, int low, int high) {
    return low + static_cast<int>(state.random() % (high - low + 1));
}

void CollectIcons(FrameworkElement element,
                  std::vector<winrt::Windows::Foundation::Point>& points) {
    EnumChildElements(element, [&points](FrameworkElement child) {
        if (winrt::get_class_name(child) == L"Taskbar.TaskListButton") {
            if (child.ActualWidth() > 0) {
                points.push_back(child.TransformToVisual(nullptr)
                                     .TransformPoint(
                                         {static_cast<float>(
                                              child.ActualWidth() / 2),
                                          static_cast<float>(
                                              child.ActualHeight() / 2)}));
            }
        } else {
            CollectIcons(child, points);
        }
        return false;
    });
}

// Clears the background from the edges inwards, so the icon's own light parts
// stay solid
void CutOutBackground(PetWindow& state) {
    int side = state.iconSide;
    std::vector<int> pending;
    for (int i = 0; i < side; i++) {
        pending.insert(pending.end(), {i, (side - 1) * side + i, i * side,
                                       i * side + side - 1});
    }
    for (auto& pixel : state.icon) {
        pixel |= 0xFF000000;
    }
    while (!pending.empty()) {
        int index = pending.back();
        pending.pop_back();
        if (index < 0 || index >= side * side || !state.icon[index]) {
            continue;
        }
        int difference = 0;
        for (int shift = 0; shift < 24; shift += 8) {
            difference += std::abs(
                static_cast<int>((state.icon[index] >> shift) & 0xFF) -
                static_cast<int>((state.iconBack >> shift) & 0xFF));
        }
        if (difference > 24) {
            continue;
        }
        state.icon[index] = 0;
        if (index % side > 0) {
            pending.push_back(index - 1);
        }
        if (index % side < side - 1) {
            pending.push_back(index + 1);
        }
        pending.push_back(index - side);
        pending.push_back(index + side);
    }
}

// Takes a snapshot of a random taskbar icon
void PickIcon(PetWindow& state, const RECT& bar, double scale) {
    state.hasIcon = false;
    std::vector<winrt::Windows::Foundation::Point> points;
    try {
        WCHAR name[32]{};
        GetClassName(state.taskbar, name, ARRAYSIZE(name));
        XamlRoot root = !_wcsicmp(name, L"Shell_TrayWnd")
                            ? GetTaskbarXamlRoot(state.taskbar)
                            : GetSecondaryTaskbarXamlRoot(state.taskbar);
        auto content =
            root ? root.Content().try_as<FrameworkElement>() : nullptr;
        if (content) {
            CollectIcons(content, points);
        }
    } catch (...) {
        Wh_Log(L"Error %08X", winrt::to_hresult());
    }
    if (points.empty()) {
        return;
    }

    auto point = points[Roll(state, 0, static_cast<int>(points.size()) - 1)];
    state.iconX = point.X;
    state.iconY = point.Y;

    int side = static_cast<int>(24 * scale);
    int left = bar.left + static_cast<int>(point.X * scale) - side / 2;
    int top = bar.top + static_cast<int>(point.Y * scale) - side / 2;

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = side;
    info.bmiHeader.biHeight = -side;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HDC screen = GetDC(nullptr);
    HDC memory = CreateCompatibleDC(screen);
    HBITMAP bitmap =
        CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (memory && bitmap) {
        HGDIOBJ old = SelectObject(memory, bitmap);
        if (BitBlt(memory, 0, 0, side, side, screen, left, top, SRCCOPY)) {
            GdiFlush();
            auto source = static_cast<const DWORD*>(bits);
            state.icon.assign(source, source + side * side);
            state.iconSide = side;
            COLORREF back = GetPixel(screen, left - side / 6, top);
            state.iconBack = 0xFF000000 | (GetRValue(back) << 16) |
                             (GetGValue(back) << 8) | GetBValue(back);
            CutOutBackground(state);
            state.hasIcon = true;
        }
        SelectObject(memory, old);
    }
    if (bitmap) {
        DeleteObject(bitmap);
    }
    if (memory) {
        DeleteDC(memory);
    }
    ReleaseDC(nullptr, screen);
}

void Wander(PetWindow& state, Walker& w, double right) {
    const PetLook& look = kPets[w.kind];

    // Choose what to do next
    if (++w.age >= w.duration) {
        w.age = 0;
        int choice = Roll(state, 0, 99);
        if (Roll(state, 0, 99) < 15) {
            w.mode = Mode::look;
            w.duration = Roll(state, 40, 80);
        } else if (choice < look.rest) {
            w.mode = Mode::rest;
            w.duration = Roll(state, 20, 100);
        } else {
            if (Roll(state, 0, 1)) {
                w.dir = -w.dir;
            }
            if (choice < look.rest + look.run) {
                w.mode = Mode::run;
                w.duration = Roll(state, 15, 45);
            } else if (choice < look.rest + look.run + look.jump) {
                w.mode = Mode::jump;
                w.duration = Roll(state, 12, 18);
            } else {
                w.mode = Mode::walk;
                w.duration = Roll(state, 30, 130);
            }
        }
    }

    double speed = w.mode == Mode::walk   ? look.walkSpeed
                   : w.mode == Mode::run  ? look.runSpeed
                   : w.mode == Mode::jump ? 3.0
                                          : 0;
    if (IsHungry(w.kind)) {
        speed *= 0.75;
    }
    if (state.tired || g_settings.quiet) {
        speed = std::min(speed, look.walkSpeed * 0.5);
        if (w.mode == Mode::jump) {
            w.mode = Mode::walk;
        }
    }
    w.x += speed * w.dir;
    if (w.x <= 0) {
        w.x = 0;
        w.dir = 1;
    } else if (w.x >= right) {
        w.x = right;
        w.dir = -1;
    }

    w.lift = 0;
    if (w.mode == Mode::jump) {
        double p = static_cast<double>(w.age) / w.duration;
        w.lift = look.jumpHeight * 4 * p * (1 - p);
    } else if (look.jumpHeight == 0) {
        // Only the ghost: hover up and down
        w.lift = 4 + 3 * std::sin(GetTickCount() / 300.0);
    }
}

void Flee(PetWindow& state, Walker& w, const Walker& giant, double right) {
    double distance = (w.x + kPetWidth / 2) -
                      (giant.x + kPetWidth * giant.size / 2);
    w.scared = std::abs(distance) < 280;
    if (!w.scared) {
        Wander(state, w, right);
        return;
    }
    w.mode = Mode::run;
    w.age++;
    w.dir = distance < 0 ? -1 : 1;
    w.x = std::clamp(w.x + w.dir * 5.0, 0.0, right);
    // Cornered pets shake with fear
    if (w.x <= 0 || w.x >= right) {
        w.x = std::clamp(w.x + (w.age % 2 ? 2.0 : -2.0), 0.0, right);
    }
    w.lift = 0;
}

void NextEvent(PetWindow& state, Event event) {
    state.event = event;
    state.eventAge = 0;
}

// Aims at another pet, leading it a little since it is running away
void Throw(PetWindow& state, Walker& giant, double width) {
    constexpr double kTime = 24;
    state.flyX = giant.x + kPetWidth * giant.size / 2;
    state.flyHeight = kPetHeight * giant.size + 18;
    double target = Roll(state, 20, static_cast<int>(width) - 20);
    int count = static_cast<int>(state.walkers.size());
    if (count > 1) {
        const Walker& victim =
            state.walkers[(state.giant + Roll(state, 1, count - 1)) % count];
        double middle = victim.x + kPetWidth / 2;
        double away = middle > state.flyX ? 1 : -1;
        target = std::clamp(middle + away * 5 * kTime, kPetWidth / 2,
                            width - kPetWidth / 2);
    }
    giant.dir = target > state.flyX ? 1 : -1;
    state.flySpeedX = std::clamp((target - state.flyX) / kTime, -30.0, 30.0);
    state.flySpeedY = (10 - state.flyHeight + 0.4 * kTime * kTime) / kTime;
}

void Bounce(PetWindow& state, double width) {
    state.flySpeedY -= 0.8;
    state.flyHeight += state.flySpeedY;
    state.flyX += state.flySpeedX;
    if (state.flyHeight < 12) {  // Hits the floor and bounces
        state.flyHeight = 12;
        state.flySpeedY = -state.flySpeedY * 0.7;
        state.flySpeedX *= 0.85;
    }
    if (state.flyX < 12 || state.flyX > width - 12) {
        state.flyX = std::clamp(state.flyX, 12.0, width - 12);
        state.flySpeedX = -state.flySpeedX;
    }

    if (std::abs(state.flySpeedX) + std::abs(state.flySpeedY) < 3) {
        return;  // Too slow to hurt
    }
    for (int i = 0; i < static_cast<int>(state.walkers.size()); i++) {
        Walker& w = state.walkers[i];
        if (i != state.giant && !w.stunned &&
            std::abs(state.flyX - (w.x + kPetWidth / 2)) < 24 &&
            state.flyHeight < kPetHeight + w.lift + 14) {
            w.stunned = 100;  // Five seconds
            Sfx(1);
            state.flySpeedX = -state.flySpeedX * 0.6;
            state.flySpeedY = 6;
        }
    }
}

void Rampage(PetWindow& state,
             Walker& w,
             double width,
             const RECT& bar,
             double scale) {
    int age = ++state.eventAge;
    double center = w.x + kPetWidth * w.size / 2;
    w.mode = Mode::walk;
    w.age++;
    w.lift = 0;
    w.scared = false;

    switch (state.event) {
        case Event::grow:
            w.size = 1 + (kGiantSize - 1) * std::min(age / 24.0, 1.0);
            w.mode = Mode::look;
            if (age >= 40) {
                PickIcon(state, bar, scale);
                NextEvent(state,
                          state.hasIcon ? Event::approach : Event::carry);
            }
            break;

        case Event::approach:
            w.dir = state.iconX > center ? 1 : -1;
            center += w.dir * std::min(4.0, std::abs(state.iconX - center));
            // Icons at the very edge are grabbed from as close as possible
            if (std::abs(state.iconX - center) < 1 || age > 300) {
                NextEvent(state, Event::grab);
            }
            break;

        case Event::grab:
            w.mode = Mode::rest;
            if (age >= 14) {
                NextEvent(state, Event::carry);
            }
            break;

        case Event::carry:
            if (center < kPetWidth * kGiantSize) {
                w.dir = 1;
            } else if (center > width - kPetWidth * kGiantSize) {
                w.dir = -1;
            }
            center += w.dir * 1.5;
            if (age >= 60) {
                NextEvent(state, Event::toss);
            }
            break;

        case Event::toss:
            w.mode = Mode::rest;
            if (age == 1 && state.hasIcon) {
                Throw(state, w, width);
            }
            if (state.hasIcon) {
                Bounce(state, width);
            }
            if (age >= 140) {
                state.hasIcon = false;  // It goes back home
                NextEvent(state, Event::shrink);
            }
            break;

        case Event::shrink:
            w.size = kGiantSize - (kGiantSize - 1) * std::min(age / 24.0, 1.0);
            w.mode = Mode::look;
            if (age >= 24) {
                w.size = 1;
                w.age = w.duration = 0;
                state.countdown =
                    Roll(state, g_settings.giantMin, g_settings.giantMax);
                NextEvent(state, Event::none);
            }
            break;

        case Event::none:
            break;
    }

    w.x = std::clamp(center - kPetWidth * w.size / 2, 0.0,
                     std::max(0.0, width - kPetWidth * w.size));
}

// ============================================================
// THE PC: idle time, battery, processor, notifications and games
// ============================================================

// Windows shows notifications in a window titled "New notification"
bool ToastVisible() {
    bool found = false;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            WCHAR name[40]{};
            if (!IsWindowVisible(hWnd) ||
                !GetClassName(hWnd, name, ARRAYSIZE(name)) ||
                wcscmp(name, L"Windows.UI.Core.CoreWindow")) {
                return TRUE;
            }
            WCHAR title[64]{};
            GetWindowText(hWnd, title, ARRAYSIZE(title));
            CharLowerBuff(title, ARRAYSIZE(title));
            if (wcsstr(title, L"new notification")) {
                *reinterpret_cast<bool*>(lParam) = true;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&found));
    return found;
}

void CheckComputer(PetWindow& state) {
    state.ticks++;

    if (g_settings.notifications && state.ticks % 20 == 5) {
        bool now = ToastVisible();
        if (now && !state.toast && !state.sleeping &&
            state.event == Event::none) {
            state.alert = 80;
            Sfx(2);
        }
        state.toast = now;
    }

    LASTINPUTINFO input{sizeof(input)};
    bool away = g_settings.sleepMinutes > 0 && GetLastInputInfo(&input) &&
                GetTickCount() - input.dwTime >
                    static_cast<DWORD>(g_settings.sleepMinutes) * 60000;
    if (state.sleeping && !away) {  // Wake up with a fright
        for (auto& w : state.walkers) {
            w.startled = 30;
        }
    }
    state.sleeping = away;
    if (g_settings.quiet) {
        state.celebrate = 0;
    }

    if (!g_settings.reactions) {
        state.tired = state.busy = false;
        state.celebrate = 0;
        return;
    }

    if (state.ticks % 20 == 1) {  // Every second
        SYSTEM_POWER_STATUS power{};
        if (GetSystemPowerStatus(&power) && power.ACLineStatus <= 1) {
            if (state.charger == 0 && power.ACLineStatus == 1) {
                state.celebrate = g_settings.quiet ? 0 : 80;
            }
            state.charger = power.ACLineStatus;
            state.tired = power.ACLineStatus == 0 &&
                          power.BatteryLifePercent <= 20;
        }
    }

    if (state.ticks % 40 == 1) {  // Every two seconds
        FILETIME idle, kernel, user;
        if (GetSystemTimes(&idle, &kernel, &user)) {
            auto value = [](FILETIME t) {
                return (static_cast<ULONGLONG>(t.dwHighDateTime) << 32) |
                       t.dwLowDateTime;
            };
            ULONGLONG idleNow = value(idle);
            ULONGLONG totalNow = value(kernel) + value(user);
            ULONGLONG total = totalNow - state.totalTime;
            if (state.totalTime && total) {
                state.busy = (total - (idleNow - state.idleTime)) * 100 /
                                 total >=
                             80;
            }
            state.idleTime = idleNow;
            state.totalTime = totalNow;
        }
    }
}

int FindPet(const PetWindow& state, int kind) {
    for (int i = 0; i < static_cast<int>(state.walkers.size()); i++) {
        if (state.walkers[i].kind == kind) {
            return i;
        }
    }
    return -1;
}

// The second pet of the couple, if both are around
int Follower(const PetWindow& state) {
    if (g_settings.love[0] == g_settings.love[1] ||
        FindPet(state, g_settings.love[0]) < 0) {
        return -1;
    }
    return FindPet(state, g_settings.love[1]);
}

void Follow(PetWindow& state, Walker& w, double right) {
    const Walker& partner =
        state.walkers[FindPet(state, g_settings.love[0])];
    double target = partner.x - partner.dir * (kPetWidth + 2);
    if (target < 0 || target > right) {
        target = partner.x + partner.dir * (kPetWidth + 2);
    }
    double distance = std::clamp(target, 0.0, right) - w.x;
    w.age++;
    w.duration = 0;
    w.lift = 0;
    if (std::abs(distance) > 3) {
        w.dir = distance > 0 ? 1 : -1;
        w.mode = std::abs(distance) > 80 ? Mode::run : Mode::walk;
        double speed = w.mode == Mode::run ? 4.5 : 2.5;
        w.x += w.dir * std::min(speed, std::abs(distance));
    } else {  // Side by side: do what the partner does
        w.dir = partner.x > w.x ? 1 : -1;
        w.mode = partner.mode == Mode::walk || partner.mode == Mode::run
                     ? Mode::rest
                     : partner.mode;
        w.lift = partner.lift;
    }
}

void UpdateGame(PetWindow& state, double width) {
    // The follower is busy with its partner and does not play
    std::vector<int> players;
    int follower = Follower(state);
    for (int i = 0; i < static_cast<int>(state.walkers.size()); i++) {
        if (i != follower) {
            players.push_back(i);
        }
    }
    int count = static_cast<int>(players.size());
    if (!g_settings.play || state.sleeping || state.event != Event::none) {
        state.game = Game::none;
        return;
    }

    if (state.game == Game::none) {
        if (--state.gameCountdown > 0) {
            return;
        }
        // Chasing and cuddling need two pets
        state.game = count < 2 ? Game::ball
                               : static_cast<Game>(Roll(state, 1, 3));
        state.gameTicks = state.game == Game::cuddle ? 320 : 240;
        int a = Roll(state, 0, count - 1);
        int b = count < 2 ? a : (a + Roll(state, 1, count - 1)) % count;
        state.first = players[a];
        state.second = players[b];
        state.ballX = Roll(state, 20, static_cast<int>(width) - 20);
        state.ballLift = 40;
        state.ballSpeedX = state.ballSpeedY = 0;
        return;
    }

    if (--state.gameTicks <= 0) {
        state.game = Game::none;
        state.gameCountdown = Roll(state, 500, 1200);
        return;
    }

    if (state.game == Game::ball) {
        state.ballSpeedY -= 0.8;
        state.ballLift += state.ballSpeedY;
        state.ballX += state.ballSpeedX;
        state.ballSpeedX *= 0.98;
        if (state.ballLift < 0) {
            state.ballLift = 0;
            state.ballSpeedY = -state.ballSpeedY * 0.7;
        }
        if (state.ballX < 5 || state.ballX > width - 5) {
            state.ballX = std::clamp(state.ballX, 5.0, width - 5);
            state.ballSpeedX = -state.ballSpeedX;
        }
    }
}

// Returns false if this pet has no part in the current game
bool Play(PetWindow& state, int index, double right) {
    if (state.game == Game::none ||
        (index != state.first && index != state.second)) {
        return false;
    }
    Walker& w = state.walkers[index];
    w.age++;
    w.duration = 0;  // Choose a new action when the game ends
    w.mode = Mode::run;
    w.lift = 0;

    if (state.game == Game::chase) {
        bool chaser = index == state.second;
        const Walker& other =
            state.walkers[chaser ? state.first : state.second];
        w.dir = (other.x > w.x) == chaser ? 1 : -1;
        w.x = std::clamp(w.x + w.dir * (chaser ? 3.2 : 3.5), 0.0, right);
        // Tag, or a corner: swap who chases whom
        if (chaser && std::abs(other.x - w.x) < 16 &&
            state.gameTicks % 20 == 0) {
            std::swap(state.first, state.second);
        }
    } else if (state.game == Game::ball) {
        double middle = w.x + kPetWidth / 2;
        w.dir = state.ballX > middle ? 1 : -1;
        w.x = std::clamp(w.x + w.dir * 3.0, 0.0, right);
        if (std::abs(state.ballX - middle) < 18 && state.ballLift < 18) {
            if (Roll(state, 0, 3) == 0) {
                w.dir = -w.dir;
            }
            state.ballSpeedX = w.dir * Roll(state, 4, 8);
            state.ballSpeedY = Roll(state, 4, 7);
        }
    } else {  // Cuddle
        const Walker& friendPet = state.walkers[state.first];
        double target = friendPet.x;
        if (index == state.second) {
            target = friendPet.x + kPetWidth <= right ? friendPet.x + kPetWidth
                                                      : friendPet.x - kPetWidth;
        }
        if (std::abs(target - w.x) > 2) {
            w.dir = target > w.x ? 1 : -1;
            w.mode = Mode::walk;
            w.x += w.dir * std::min(2.0, std::abs(target - w.x));
        } else {
            w.mode = Mode::sleep;
        }
    }
    return true;
}

// ============================================================
// MOUSE, SNACKS AND THE PET HOUSE
// ============================================================

constexpr double kHouseWidth = 44;

double HouseLeft(double width) {
    return g_settings.house < 0 ? 4 : width - kHouseWidth - 4;
}

// Which pet is under the mouse? The giant and sleepers indoors don't count
int PetAt(const PetWindow& state, POINT cursor, double scale) {
    double x = cursor.x / scale;
    double ground = state.inside ? state.height
                                             : kStripHeight * scale;
    double up = (ground - cursor.y) / scale;
    for (int i = static_cast<int>(state.walkers.size()) - 1; i >= 0; i--) {
        const Walker& w = state.walkers[i];
        if (!w.inside &&
            !(state.event != Event::none && i == state.giant) &&
            x >= w.x - 2 && x <= w.x + kPetWidth + 2 && up >= w.lift - 2 &&
            up <= w.lift + kPetHeight + 4) {
            return i;
        }
    }
    return -1;
}

void Carry(PetWindow& state, Walker& w, double right, double scale) {
    double ground = state.inside ? state.height
                                             : kStripHeight * scale;
    double x = std::clamp(state.cursor.x / scale - kPetWidth / 2, 0.0, right);
    double lift = std::clamp(
        (ground - state.cursor.y) / scale - kPetHeight / 2, 0.0, 120.0);
    // Remember the movement, to fling it with on release
    w.speedX = std::clamp((w.speedX + (x - w.x)) / 2, -25.0, 25.0);
    w.speedY = std::clamp((w.speedY + (lift - w.lift)) / 2, -15.0, 15.0);
    w.x = x;
    w.lift = lift;
    w.mode = Mode::jump;
    w.stunned = 0;
}

void Fly(Walker& w, double right) {
    w.speedY -= 0.9;
    w.lift = std::min(w.lift + w.speedY, 120.0);
    w.x += w.speedX;
    w.mode = Mode::jump;
    if (w.x <= 0 || w.x >= right) {
        w.x = std::clamp(w.x, 0.0, right);
        w.speedX = -w.speedX * 0.7;
    }
    if (w.lift <= 0) {
        w.lift = 0;
        if (w.speedY < -10) {
            w.stunned = 50;  // A hard landing
            Sfx(1);
        }
        w.speedY = -w.speedY * 0.45;
        w.speedX *= 0.7;
        if (w.speedY < 2) {
            w.thrown = false;
        }
    }
}

void CheckSnack(PetWindow& state, double width, double scale) {
    bool down = g_settings.feeding && (GetAsyncKeyState(VK_CONTROL) < 0) &&
                (GetAsyncKeyState(VK_MENU) < 0) &&
                (GetAsyncKeyState('F') < 0);
    double x = state.cursor.x / scale;
    // Only on the taskbar the mouse is on
    if (down && !state.snackKeyDown && x >= 0 && x <= width) {
        state.snack = true;
        state.snackX = std::clamp(x, 10.0, width - 10);
        state.snackHeight = 100;
    }
    state.snackKeyDown = down;
    state.snackHeight = std::max(0.0, state.snackHeight - 5);
}

void RunToSnack(PetWindow& state, Walker& w, double right) {
    double distance = state.snackX - (w.x + kPetWidth / 2);
    w.age++;
    w.duration = 0;
    w.lift = 0;
    w.mode = Mode::run;
    w.dir = distance > 0 ? 1 : -1;
    w.x = std::clamp(w.x + w.dir * std::min(4.0, std::abs(distance)), 0.0,
                     right);
    if (std::abs(state.snackX - (w.x + kPetWidth / 2)) < 10 &&
        state.snackHeight < 10) {
        state.snack = false;
        w.fed = 400;  // 20 seconds
        g_hunger[w.kind] = std::max(0.0, g_hunger[w.kind] - 60);
        g_happy[w.kind] = std::min(100.0, g_happy[w.kind] + 10);
        Sfx(2);
    }
}

void GoToBed(Walker& w, double width, double right) {
    double bed = std::clamp(
        HouseLeft(width) + (kHouseWidth - kPetWidth) / 2, 0.0, right);
    double distance = bed - w.x;
    w.age++;
    w.duration = 0;
    w.lift = 0;
    if (g_settings.house && std::abs(distance) > 2) {
        w.mode = Mode::walk;
        w.dir = distance > 0 ? 1 : -1;
        w.x += w.dir * std::min(3.0, std::abs(distance));
    } else {
        w.mode = Mode::sleep;
        w.inside = g_settings.house != 0;
    }
}

void Think(PetWindow& state,
           double width,
           const RECT& bar,
           double scale,
           POINT cursor) {
    double right = width - kPetWidth;
    for (auto& w : state.walkers) {
        if (w.x < 0) {
            w.x = Roll(state, 0, static_cast<int>(right));
        }
    }

    CheckComputer(state);
    if (g_settings.moods) {
        UpdateMoods();
    }
    int hat = g_settings.hat;
    if (hat == 0) {  // Auto: Santa hats until December 26
        SYSTEMTIME now;
        GetLocalTime(&now);
        hat = now.wMonth == 12 && now.wDay <= 26 ? 2 : 1;
    }
    state.hat = hat >= 2 ? hat - 1 : 0;
    state.cursor = cursor;
    CheckSnack(state, width, scale);

    if (state.event == Event::none && g_settings.giant && !state.sleeping &&
        --state.countdown <= 0) {
        state.giant =
            Roll(state, 0, static_cast<int>(state.walkers.size()) - 1);
        if (state.giant == state.held) {
            state.countdown = 100;
        } else {
            Walker& w = state.walkers[state.giant];
            w.fed = w.stunned = 0;
            Sfx(3);
            w.thrown = w.inside = false;
            NextEvent(state, Event::grow);
        }
    }

    bool active = state.event != Event::none;
    if (active) {
        Walker& giant = state.walkers[state.giant];
        giant.petted = false;
        giant.startled = 0;
        Rampage(state, giant, width, bar, scale);
    }

    UpdateGame(state, width);

    for (int i = 0; i < static_cast<int>(state.walkers.size()); i++) {
        Walker& w = state.walkers[i];
        if (active && i == state.giant) {
            continue;
        }
        w.scared = false;
        w.inside = false;
        w.size = w.fed > 0 ? 1.35 : 1;
        if (w.fed > 0) {
            w.fed--;
        }

        // Is the mouse on this pet? cursor is relative to the pet window
        double x = cursor.x / scale;
        double ground = state.inside
                            ? state.height
                            : kStripHeight * scale;
        double up = (ground - cursor.y) / scale - w.lift;
        w.petted = g_settings.petting && x >= w.x - 6 &&
                   x <= w.x + kPetWidth + 6 && up >= -4 &&
                   up <= kPetHeight + 8;
        if (w.petted && !w.wasPetted) {
            Sfx(0);
        }
        w.wasPetted = w.petted;
        if (w.petted && g_settings.moods) {
            g_happy[w.kind] = std::min(100.0, g_happy[w.kind] + 0.6);
        }

        if (i == state.held) {
            Carry(state, w, right, scale);
        } else if (w.thrown) {
            Fly(w, right);
        } else if (w.stunned > 0) {
            w.stunned--;
            w.mode = Mode::sleep;
            w.age++;
            w.duration = 0;
            w.lift = 0;
        } else if (active && state.event != Event::shrink) {
            Flee(state, w, state.walkers[state.giant], right);
        } else if (w.petted) {
            w.mode = Mode::look;
            w.age++;
            w.duration = 0;
            w.lift = 0;
        } else if (state.sleeping) {
            GoToBed(w, width, right);
        } else if (w.startled > 0) {
            w.startled--;
            w.mode = Mode::look;
            w.age++;
            w.duration = 0;
            w.lift = w.startled > 15 ? (30 - w.startled) % 15 : 0;
        } else if (state.alert > 0 && i != Follower(state)) {
            // Run to the corner where the notification appears
            double distance = right - i * 4.0 - w.x;
            w.age++;
            w.duration = 0;
            w.lift = 0;
            if (std::abs(distance) > 4) {
                w.mode = Mode::run;
                w.dir = distance > 0 ? 1 : -1;
                w.x += w.dir * std::min(4.0, std::abs(distance));
            } else {
                w.mode = Mode::look;
            }
        } else if (state.celebrate > 0) {
            w.mode = Mode::jump;
            w.age++;
            w.duration = 0;
            w.lift = 18 * std::abs(std::sin((w.age + i * 4) * 0.25));
        } else if (state.snack && i != Follower(state)) {
            RunToSnack(state, w, right);
        } else if (i == Follower(state)) {
            Follow(state, w, right);
        } else if (!Play(state, i, right)) {
            Wander(state, w, right);
        }
    }

    if (state.celebrate > 0) {
        state.celebrate--;
    }
    if (state.alert > 0) {
        state.alert--;
    }
}

// ============================================================
// DRAWING: everything is painted pixel by pixel into one see-through window
// ============================================================

void FillBlock(PetWindow& state,
               double left,
               double top,
               double width,
               double height,
               DWORD argb) {
    int x0 = std::max(static_cast<int>(left), 0);
    int y0 = std::max(static_cast<int>(top), 0);
    int x1 = std::min(static_cast<int>(left + width), state.width);
    int y1 = std::min(static_cast<int>(top + height), state.height);
    if (x1 > x0 && y1 > y0) {
        state.drawn.left = std::min<LONG>(state.drawn.left, x0);
        state.drawn.top = std::min<LONG>(state.drawn.top, y0);
        state.drawn.right = std::max<LONG>(state.drawn.right, x1);
        state.drawn.bottom = std::max<LONG>(state.drawn.bottom, y1);
    }
    for (int y = y0; y < y1; y++) {
        for (int x = x0; x < x1; x++) {
            state.pixels[y * state.width + x] = argb;
        }
    }
}

// 7 x 4 hats. R red, W white, Y gold, P pink, B blue
const char* const kHats[3][4] = {
    {"...WW..", "..RRR..", ".RRRRR.", "WWWWWWW"},
    {"...Y...", "...P...", "..PBP..", ".PBPBP."},
    {"Y..Y..Y", "YYYYYYY", "YRYYYRY", "YYYYYYY"},
};
// Where the top of each head is: column of its middle, and the row it starts
const double kHatColumn[kPetCount] = {5.5, 9.5, 5.5, 7, 7.5, 9.5, 9.5, 5.5};
const int kHatRow[kPetCount] = {2, 0, 0, 1, 1, 2, 1, 2};
const int kHatRowFront[kPetCount] = {2, 2, 0, 1, 1, 3, 2, 2};

void DrawHat(PetWindow& state,
             const Walker& w,
             double left,
             double top,
             double cell,
             bool front,
             bool mirrored) {
    if (!state.hat) {
        return;
    }
    double column = front ? 5.5
                          : mirrored ? 11 - kHatColumn[w.kind]
                                     : kHatColumn[w.kind];
    int row = front ? kHatRowFront[w.kind] : kHatRow[w.kind];
    double x0 = left + (column + 0.5 - 3.5) * cell;
    double bottom = top + row * cell;
    for (int y = 0; y < 4; y++) {
        for (int x = 0; x < 7; x++) {
            char c = kHats[state.hat - 1][y][x];
            if (c == '.') {
                continue;
            }
            DWORD color = c == 'R'   ? 0xFFD02828
                          : c == 'W' ? 0xFFFFFFFF
                          : c == 'Y' ? 0xFFF5C400
                          : c == 'P' ? 0xFFE050A0
                                     : 0xFF3A8AE0;
            FillBlock(state, x0 + x * cell, bottom - (4 - y) * cell, cell + 1,
                      cell + 1, color);
        }
    }
}

void DrawPet(PetWindow& state, const Walker& w, double scale, double ground) {
    const PetLook& look = kPets[w.kind];
    bool moving = w.mode == Mode::walk || w.mode == Mode::run;
    int pace = w.mode == Mode::run ? 2 : 5;
    bool second = w.mode == Mode::jump || (moving && (w.age / pace) % 2);
    bool asleep = w.mode == Mode::sleep;
    bool blink = asleep || ((w.mode == Mode::rest || w.mode == Mode::look) &&
                            w.age % 40 < 3);

    double cell = kCell * w.size * scale;
    double left = w.x * scale;
    // A sleeping pet tucks its feet in and lies down
    double top = ground - (asleep ? 7 : 8) * cell - w.lift * scale;

    for (int y = 0; y < (asleep ? 7 : 8); y++) {
        const char* row = w.mode == Mode::look ? kFront[w.kind][y]
                          : y < 7              ? look.rows[y]
                                  : look.feet[second ? 1 : 0];
        bool mirrored = w.mode != Mode::look && w.dir < 0;
        for (int col = 0; col < 12; col++) {
            char c = row[mirrored ? 11 - col : col];
            if (c == '.') {
                continue;
            }
            winrt::Windows::UI::Color color = look.body;
            if (c == 'A') {
                color = look.accent;
            } else if (c == 'K' && !blink) {
                color = {255, 20, 30, 40};
            }
            DWORD argb = 0xFF000000 | (color.R << 16) | (color.G << 8) |
                         color.B;
            // The extra pixel closes gaps between blocks
            FillBlock(state, left + col * cell, top + y * cell, cell + 1,
                      cell + 1, argb);
        }
    }

    DrawHat(state, w, left, top, cell, w.mode == Mode::look,
            w.mode != Mode::look && w.dir < 0);

    if (w.scared) {  // A red "!" over its head
        double middle = left + 5.5 * cell;
        FillBlock(state, middle, top - 12 * scale, 3 * scale, 6 * scale,
                  0xFFE03030);
        FillBlock(state, middle, top - 4 * scale, 3 * scale, 3 * scale,
                  0xFFE03030);
    }
}

// Drawn pixel for pixel, so it stays as sharp as the real one
void DrawIcon(PetWindow& state, double centerX, double centerY) {
    int side = state.iconSide;
    int left = static_cast<int>(centerX) - side / 2;
    int top = static_cast<int>(centerY) - side / 2;
    state.drawn.left = std::min<LONG>(state.drawn.left, std::max(left, 0));
    state.drawn.top = std::min<LONG>(state.drawn.top, std::max(top, 0));
    state.drawn.right =
        std::max<LONG>(state.drawn.right, std::min(left + side, state.width));
    state.drawn.bottom =
        std::max<LONG>(state.drawn.bottom, std::min(top + side, state.height));
    for (int y = 0; y < side; y++) {
        for (int x = 0; x < side; x++) {
            DWORD color = state.icon[y * side + x];
            int px = left + x, py = top + y;
            if (color && px >= 0 && py >= 0 && px < state.width &&
                py < state.height) {
                state.pixels[py * state.width + px] = color;
            }
        }
    }
}

// Small 5x5 pictures shown above a pet
const char* const kHeart[5] = {".X.X.", "XXXXX", "XXXXX", ".XXX.", "..X.."};
const char* const kZ[5] = {"XXXXX", "...X.", "..X..", ".X...", "XXXXX"};
const char* const kDrop[5] = {"..X..", "..X..", ".XXX.", "XXXXX", ".XXX."};
const char* const kBattery[5] = {".....", "XXXX.", "X..XX", "XXXX.", "....."};
const char* const kCookie[5] = {".XXX.", "XXXXX", "XXXXX", "XXXXX", ".XXX."};
const char* const kStar[5] = {"..X..", "..X..", "XXXXX", "..X..", "..X.."};

void DrawEmote(PetWindow& state,
               const char* const picture[5],
               double centerX,
               double top,
               double cell,
               DWORD color) {
    for (int y = 0; y < 5; y++) {
        for (int x = 0; x < 5; x++) {
            if (picture[y][x] == 'X') {
                FillBlock(state, centerX + (x - 2.5) * cell, top + y * cell,
                          cell + 0.5, cell + 0.5, color);
            }
        }
    }
}

// Position 0..1 within a repeating period. Driven by the clock instead of the
// tick count, so animations stay smooth at both the frame and idle timer rates
double Phase(DWORD periodMs) {
    return (GetTickCount() % periodMs) / static_cast<double>(periodMs);
}

void DrawEmotes(PetWindow& state,
                const Walker& w,
                double scale,
                double ground) {
    double middle = (w.x + kPetWidth * w.size / 2) * scale;
    double top = ground - (kPetHeight * w.size + w.lift + 14) * scale;
    double cell = 2 * scale;

    if (w.stunned > 0) {  // Stars circling its head
        for (int i = 0; i < 3; i++) {
            double angle = w.stunned * 0.3 + i * 2.1;
            DrawEmote(state, kStar, middle + std::cos(angle) * 14 * scale,
                      top + (4 + std::sin(angle) * 4) * scale, 1.4 * scale,
                      0xFFF5B800);
        }
    } else if (w.petted) {
        DrawEmote(state, kHeart, middle, top - (w.age % 10 / 3) * scale, cell,
                  0xFFE8406A);
    } else if (w.mode == Mode::sleep) {
        if (state.game == Game::cuddle && !state.sleeping &&
            (w.age / 30) % 2) {
            DrawEmote(state, kHeart, middle, top, cell, 0xFFE8406A);
        } else {
            double rise = Phase(2000);  // About 2 seconds per cycle
            DrawEmote(state, kZ, middle + rise * 8 * scale,
                      top + (4 - rise * 12) * scale, cell * (0.6 + rise / 2),
                      0xFF5A7DE0);
        }
    } else if (w.startled > 0 || state.alert > 0) {
        FillBlock(state, middle, top, 3 * scale, 6 * scale, 0xFFE03030);
        FillBlock(state, middle, top + 8 * scale, 3 * scale, 3 * scale,
                  0xFFE03030);
    } else if (w.fed > 340) {  // Just ate
        DrawEmote(state, kHeart, middle, top, cell, 0xFFE8406A);
    } else if (state.celebrate > 0) {
        DrawEmote(state, kStar, middle, top, cell, 0xFFF5B800);
    } else if (IsHungry(w.kind) && w.age % 120 < 50) {
        DrawEmote(state, kCookie, middle, top, cell, 0xFFC98A45);
    } else if (state.tired) {
        DrawEmote(state, kBattery, middle, top, cell, 0xFFE03030);
    } else if (state.busy) {
        DrawEmote(state, kDrop, middle + 10 * scale,
                  top + (w.age % 12) * scale, cell, 0xFF3AA0F0);
    }
}

// GDI text has no transparency of its own, so it gets a solid label
void DrawName(PetWindow& state,
              const Walker& w,
              double scale,
              double ground) {
    const std::wstring& name = g_settings.names[w.kind];
    if (name.empty()) {
        return;
    }
    std::wstring label =
        g_settings.moods ? name + L" - " + MoodWord(w.kind) : name;

    // One font per window, recreated only when the DPI changes
    int fontPixels = static_cast<int>(13 * scale);
    if (!state.font || state.fontHeight != fontPixels) {
        if (state.font) {
            DeleteObject(state.font);
        }
        state.font = CreateFont(-fontPixels, 0, 0, 0, FW_SEMIBOLD, FALSE,
                                FALSE, FALSE, DEFAULT_CHARSET,
                                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                ANTIALIASED_QUALITY, DEFAULT_PITCH,
                                L"Segoe UI");
        state.fontHeight = fontPixels;
    }
    HGDIOBJ old = SelectObject(state.dc, state.font);
    SIZE size{};
    GetTextExtentPoint32(state.dc, label.c_str(),
                         static_cast<int>(label.size()), &size);

    int boxWidth = size.cx + static_cast<int>(10 * scale);
    int x = static_cast<int>((w.x + kPetWidth / 2) * scale) - boxWidth / 2;
    x = std::max(0, std::min(x, state.width - boxWidth));
    int y = std::max(
        0, static_cast<int>(ground - (kPetHeight + 30) * scale - size.cy / 2));
    RECT box{x, y, x + boxWidth, y + size.cy};

    FillBlock(state, box.left, box.top, boxWidth, size.cy, 0xFF202430);
    SetBkMode(state.dc, TRANSPARENT);
    SetTextColor(state.dc, RGB(255, 255, 255));
    DrawText(state.dc, label.c_str(), -1, &box, DT_CENTER | DT_SINGLELINE);
    GdiFlush();
    // GDI clears the alpha of what it draws
    for (int py = box.top; py < std::min<int>(box.bottom, state.height);
         py++) {
        for (int px = box.left; px < std::min<int>(box.right, state.width);
             px++) {
            state.pixels[py * state.width + px] |= 0xFF000000;
        }
    }

    SelectObject(state.dc, old);
}

// 14 x 12 blocks: R = roof, W = wall, D = door
const char* const kHouse[12] = {
    "......RR......", ".....RRRR.....", "....RRRRRR....", "...RRRRRRRR...",
    "..RRRRRRRRRR..", ".RRRRRRRRRRRR.", "RRRRRRRRRRRRRR", ".WWWWWWWWWWWW.",
    ".WWWWDDDDWWWW.", ".WWWDDDDDDWWW.", ".WWWDDDDDDWWW.", ".WWWDDDDDDWWW.",
};

void DrawHouse(PetWindow& state, double scale, double ground) {
    if (!g_settings.house) {
        return;
    }
    double cell = kHouseWidth / 14 * scale;
    double left = HouseLeft(state.width / scale) * scale;
    for (int y = 0; y < 12; y++) {
        for (int x = 0; x < 14; x++) {
            char c = kHouse[y][x];
            if (c != '.') {
                FillBlock(state, left + x * cell, ground - (12 - y) * cell,
                          cell + 1, cell + 1,
                          c == 'R'   ? 0xFFC8493C
                          : c == 'W' ? 0xFFE0B878
                                     : 0xFF5A3A28);
            }
        }
    }
    for (const auto& w : state.walkers) {
        if (w.inside) {  // Snoring from indoors
            double rise = Phase(2000);
            DrawEmote(state, kZ, left + kHouseWidth * scale / 2,
                      ground - (kHouseWidth + 8 + rise * 14) * scale,
                      2 * scale, 0xFF5A7DE0);
            break;
        }
    }
}

void DrawScene(PetWindow& state,
               double scale,
               double ground,
               double barTop) {
    bool active = state.event != Event::none;
    bool taken = state.hasIcon &&
                 (state.event == Event::carry || state.event == Event::toss);
    double homeX = state.iconX * scale;
    double homeY = barTop + state.iconY * scale;

    DrawHouse(state, scale, ground);
    if (state.snack) {  // A cookie
        double x = state.snackX * scale;
        double y = ground - (state.snackHeight + 10) * scale;
        double u = 2 * scale;
        FillBlock(state, x - 1.5 * u, y, 3 * u, 5 * u, 0xFFC98A45);
        FillBlock(state, x - 2.5 * u, y + u, 5 * u, 3 * u, 0xFFC98A45);
        FillBlock(state, x - u, y + u, u, u, 0xFF5A3420);
        FillBlock(state, x + 0.5 * u, y + 3 * u, u, u, 0xFF5A3420);
    }

    if (taken) {  // Cover the real icon while it is "gone"
        FillBlock(state, homeX - 14 * scale, homeY - 14 * scale, 28 * scale,
                  28 * scale, state.iconBack);
    }

    for (int i = 0; i < static_cast<int>(state.walkers.size()); i++) {
        if ((!active || i != state.giant) && !state.walkers[i].inside) {
            DrawPet(state, state.walkers[i], scale, ground);
        }
    }
    if (state.game == Game::ball) {
        double x = state.ballX * scale;
        double y = ground - (state.ballLift + 10) * scale;
        double unit = 2 * scale;
        FillBlock(state, x - 1.5 * unit, y, 3 * unit, 5 * unit, 0xFFE8503A);
        FillBlock(state, x - 2.5 * unit, y + unit, 5 * unit, 3 * unit,
                  0xFFE8503A);
        FillBlock(state, x - 1.5 * unit, y + unit, unit, unit, 0xFFFFFFFF);
    }

    for (int i = 0; i < static_cast<int>(state.walkers.size()); i++) {
        const Walker& w = state.walkers[i];
        if ((!active || i != state.giant) && !w.inside) {
            DrawEmotes(state, w, scale, ground);
            if (w.petted) {
                DrawName(state, w, scale, ground);
            }
        }
    }
    int follower = Follower(state);
    if (follower >= 0 && !active && !state.sleeping && state.ticks % 100 < 30) {
        const Walker& a = state.walkers[FindPet(state, g_settings.love[0])];
        const Walker& b = state.walkers[follower];
        if (std::abs(a.x - b.x) < kPetWidth * 2) {
            double rise = state.ticks % 100;
            DrawEmote(state, kHeart, ((a.x + b.x + kPetWidth) / 2) * scale,
                      ground - (kPetHeight + 12 + rise / 3) * scale, 2 * scale,
                      0xFFE8406A);
        }
    }
    if (!active) {
        return;
    }

    const Walker& giant = state.walkers[state.giant];
    DrawPet(state, giant, scale, ground);

    double headX = (giant.x + kPetWidth * giant.size / 2) * scale;
    double headY = ground - (kPetHeight * giant.size + 18) * scale;

    if (state.event == Event::grab && state.hasIcon) {
        double p = state.eventAge / 14.0;  // Lifted up to its head
        DrawIcon(state, homeX + (headX - homeX) * p,
                 homeY + (headY - homeY) * p);
    } else if (taken && state.event == Event::carry) {
        DrawIcon(state, headX, headY);
    } else if (taken) {
        DrawIcon(state, state.flyX * scale, ground - state.flyHeight * scale);
    }
}

void FreeSurface(PetWindow& state) {
    if (state.dc) {
        SelectObject(state.dc, state.oldBitmap);
        DeleteDC(state.dc);
        state.dc = nullptr;
    }
    if (state.bitmap) {
        DeleteObject(state.bitmap);
        state.bitmap = nullptr;
    }
    state.pixels = nullptr;
    state.width = state.height = 0;
    state.refresh = true;
    state.last = state.drawn = {INT_MAX, INT_MAX, INT_MIN, INT_MIN};
}

// ============================================================
// THE PET WINDOW: placement, updates and mouse messages
// ============================================================

bool EnsureSurface(PetWindow& state, int width, int height) {
    if (state.pixels && state.width == width && state.height == height) {
        return true;
    }
    FreeSurface(state);

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;  // Top-down
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    state.bitmap = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits,
                                    nullptr, 0);
    state.dc = state.bitmap ? CreateCompatibleDC(nullptr) : nullptr;
    if (!state.dc) {
        FreeSurface(state);
        return false;
    }
    state.oldBitmap = SelectObject(state.dc, state.bitmap);
    state.pixels = static_cast<DWORD*>(bits);
    state.width = width;
    state.height = height;
    return true;
}

bool IsFullScreenAppOn(HMONITOR monitor, const RECT& screen) {
    HWND foreground = GetForegroundWindow();
    if (!foreground || foreground == GetShellWindow() ||
        MonitorFromWindow(foreground, MONITOR_DEFAULTTONEAREST) != monitor) {
        return false;
    }
    WCHAR name[32]{};
    GetClassName(foreground, name, ARRAYSIZE(name));
    if (!wcscmp(name, L"WorkerW") || !wcscmp(name, L"Progman")) {
        return false;
    }
    RECT r;
    return GetWindowRect(foreground, &r) && r.left <= screen.left &&
           r.top <= screen.top && r.right >= screen.right &&
           r.bottom >= screen.bottom;
}

// Menus and flyouts (Start, Search, right-click menus) come first
bool FlyoutOpen() {
    HWND menu = FindWindow(L"#32768", nullptr);
    if (menu && IsWindowVisible(menu)) {
        return true;
    }
    HWND foreground = GetForegroundWindow();
    WCHAR name[64]{};
    if (!foreground || !GetClassName(foreground, name, ARRAYSIZE(name))) {
        return false;
    }
    static const wchar_t* const kFlyouts[] = {
        L"Windows.UI.Core.CoreWindow", L"ControlCenterWindow",
        L"NotifyIconOverflowWindow", L"#32768"};
    for (auto flyout : kFlyouts) {
        if (!wcscmp(name, flyout)) {
            return true;
        }
    }
    return false;
}

// Switches between the normal frame rate and slow idle polling. A timer with
// the same id is replaced, so this is safe to call every frame.
void SetRate(HWND hWnd, PetWindow& state, bool slow) {
    if (state.slow == slow) {
        return;
    }
    state.slow = slow;
    SetTimer(hWnd, 1, slow ? kIdleInterval : g_settings.interval, nullptr);
}

void HidePets(HWND hWnd, PetWindow& state) {
    if (state.shown) {
        ShowWindow(hWnd, SW_HIDE);
        state.shown = false;
    }
    state.refresh = true;
    SetRate(hWnd, state, true);  // Hidden: only poll for the unhide
}

// Erases only the part that was drawn last frame
void ClearBounds(PetWindow& state, const RECT& area) {
    int left = std::max<LONG>(area.left, 0);
    int right = std::min<LONG>(area.right, state.width);
    for (int y = std::max<LONG>(area.top, 0);
         y < std::min<LONG>(area.bottom, state.height) && right > left; y++) {
        memset(state.pixels + y * state.width + left, 0,
               static_cast<size_t>(right - left) * 4);
    }
}

void UpdatePets(HWND hWnd, PetWindow& state) {
    RECT bar;
    MONITORINFO info{sizeof(info)};
    HMONITOR monitor =
        MonitorFromWindow(state.taskbar, MONITOR_DEFAULTTONEAREST);
    if (!GetWindowRect(state.taskbar, &bar) ||
        !GetMonitorInfo(monitor, &info)) {
        return;
    }

    // Hide while an auto-hide taskbar is tucked away, on a vertical taskbar,
    // in full screen, or while a menu or flyout is open
    int width = bar.right - bar.left;
    if (!IsWindowVisible(state.taskbar) ||
        bar.top >= info.rcMonitor.bottom - 8 || bar.bottom - bar.top > width ||
        IsFullScreenAppOn(monitor, info.rcMonitor) || FlyoutOpen()) {
        HidePets(hWnd, state);
        return;
    }

    double scale = GetDpiForWindow(state.taskbar) / 96.0;
    int strip = static_cast<int>(kStripHeight * scale);
    int height = strip + (bar.bottom - bar.top);
    double logicalWidth = width / scale;
    if (logicalWidth <= kPetWidth * kGiantSize ||
        !EnsureSurface(state, width, height)) {
        return;
    }

    // A taskbar at the top of the screen has no room above it
    state.inside = g_settings.insideTaskbar ||
                   bar.top - strip < info.rcMonitor.top;

    POINT cursor{-10000, -10000};
    if (GetCursorPos(&cursor)) {
        cursor.x -= bar.left;
        cursor.y -= bar.top - strip;
    }
    Think(state, logicalWidth, bar, scale, cursor);

    ClearBounds(state, state.last);
    state.drawn = {INT_MAX, INT_MAX, INT_MIN, INT_MIN};
    DrawScene(state, scale, state.inside ? height : strip, strip);

    // When every pet is asleep, there is nothing to animate quickly
    bool allAsleep = state.sleeping && state.event == Event::none &&
                     state.held < 0 && !state.walkers.empty();
    for (const auto& w : state.walkers) {
        if (w.mode != Mode::sleep) {
            allAsleep = false;
            break;
        }
    }
    SetRate(hWnd, state, allAsleep);

    bool grabbable =
        g_settings.drag &&
        (state.held >= 0 || PetAt(state, cursor, scale) >= 0);
    LONG_PTR style = GetWindowLongPtr(hWnd, GWL_EXSTYLE);
    LONG_PTR wanted = grabbable ? style & ~static_cast<LONG_PTR>(WS_EX_TRANSPARENT)
                                : style | WS_EX_TRANSPARENT;
    if (style != wanted) {
        SetWindowLongPtr(hWnd, GWL_EXSTYLE, wanted);
    }

    POINT position{bar.left, bar.top - strip};
    SIZE size{width, height};
    POINT source{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};

    // Only the changed area is sent to the screen
    RECT dirty{std::min(state.last.left, state.drawn.left),
               std::min(state.last.top, state.drawn.top),
               std::max(state.last.right, state.drawn.right),
               std::max(state.last.bottom, state.drawn.bottom)};
    dirty.left = std::max<LONG>(dirty.left, 0);
    dirty.top = std::max<LONG>(dirty.top, 0);
    dirty.right = std::min<LONG>(dirty.right, width);
    dirty.bottom = std::min<LONG>(dirty.bottom, height);
    bool everything = state.refresh || !state.shown;
    if (everything || (dirty.right > dirty.left && dirty.bottom > dirty.top)) {
        GdiFlush();
        UPDATELAYEREDWINDOWINFO update{sizeof(update)};
        update.pptDst = &position;
        update.psize = &size;
        update.hdcSrc = state.dc;
        update.pptSrc = &source;
        update.pblend = &blend;
        update.dwFlags = ULW_ALPHA;
        update.prcDirty = everything ? nullptr : &dirty;
        UpdateLayeredWindowIndirect(hWnd, &update);
    }
    state.last = state.drawn;
    state.refresh = false;

    if (!state.shown || state.ticks % 10 == 0) {  // Stay above the taskbar
        SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE |
                         SWP_SHOWWINDOW);
        state.shown = true;
    }
}

LRESULT CALLBACK PetWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto state =
        reinterpret_cast<PetWindow*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
    if (state && msg == WM_TIMER) {
        UpdatePets(hWnd, *state);
        return 0;
    }
    if (state && msg == WM_MOUSEACTIVATE) {
        return MA_NOACTIVATE;
    }
    if (state && msg == WM_LBUTTONDOWN && g_settings.drag) {
        POINT point{static_cast<short>(LOWORD(lParam)),
                    static_cast<short>(HIWORD(lParam))};
        state->held = PetAt(*state, point,
                            GetDpiForWindow(state->taskbar) / 96.0);
        if (state->held >= 0) {
            Walker& w = state->walkers[state->held];
            w.speedX = w.speedY = 0;
            w.thrown = false;
            SetCapture(hWnd);
        }
        return 0;
    }
    if (state && (msg == WM_LBUTTONUP || msg == WM_CAPTURECHANGED)) {
        if (state->held >= 0) {
            state->walkers[state->held].thrown = true;
            state->held = -1;
            if (msg == WM_LBUTTONUP) {
                ReleaseCapture();
            }
        }
        return 0;
    }
    if (state && msg == WM_NCDESTROY) {
        SetWindowLongPtr(hWnd, GWLP_USERDATA, 0);
        std::erase(g_petWindows, hWnd);
        FreeSurface(*state);
        if (state->font) {
            DeleteObject(state->font);
            state->font = nullptr;
        }
        delete state;
    }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

HINSTANCE ModInstance() {
    HMODULE module = nullptr;
    GetModuleHandleEx(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                      reinterpret_cast<LPCWSTR>(&PetWndProc), &module);
    return module;
}

// Window classes are per-process, so this runs once from Wh_ModInit
bool RegisterPetClass() {
    WNDCLASS wc{};
    wc.lpfnWndProc = PetWndProc;
    wc.hInstance = ModInstance();
    wc.hCursor = LoadCursor(nullptr, IDC_HAND);  // Hints that pets can be dragged
    wc.lpszClassName = kPetClass;
    // An already-registered class may be a leftover whose window procedure
    // points into an unloaded build, so any failure counts as a failure
    if (!RegisterClass(&wc)) {
        Wh_Log(L"RegisterClass failed: %u", GetLastError());
        return false;
    }
    return true;
}

void CreatePetWindow(HWND taskbar) {
    if (!g_classRegistered) {
        return;
    }

    for (HWND existing : g_petWindows) {
        auto state = reinterpret_cast<PetWindow*>(
            GetWindowLongPtr(existing, GWLP_USERDATA));
        if (state && state->taskbar == taskbar) {
            return;
        }
    }

    auto state = new PetWindow{taskbar};
    for (int i = 0; i < kPetCount; i++) {
        if (g_settings.pets[i]) {
            state->walkers.push_back({i});
        }
    }
    if (state->walkers.empty()) {
        delete state;
        return;
    }

    // Click-through, never focused, owned by the taskbar
    HWND hWnd = CreateWindowEx(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW |
            WS_EX_NOACTIVATE | WS_EX_TOPMOST,
        kPetClass, L"", WS_POPUP, 0, 0, 0, 0, taskbar, nullptr,
        ModInstance(), nullptr);
    if (!hWnd) {
        Wh_Log(L"CreateWindowEx failed: %u", GetLastError());
        delete state;
        return;
    }
    SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
    g_petWindows.push_back(hWnd);
    SetTimer(hWnd, 1, g_settings.interval, nullptr);
}

void EnsurePetWindows() {
    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM) -> BOOL {
            WCHAR name[32]{};
            GetClassName(hWnd, name, ARRAYSIZE(name));
            if (!_wcsicmp(name, L"Shell_TrayWnd") ||
                !_wcsicmp(name, L"Shell_SecondaryTrayWnd")) {
                CreatePetWindow(hWnd);
            }
            return TRUE;
        },
        0);
}

// The window class is unregistered separately, in Wh_ModUninit
void DestroyPetWindows() {
    auto windows = g_petWindows;  // The list changes while destroying
    for (HWND hWnd : windows) {
        DestroyWindow(hWnd);
    }
}

// Zero size instead of Visibility, which Windows may switch back on
void Shrink(FrameworkElement element, bool hide) {
    if (hide) {
        element.MinWidth(0);
        element.MaxWidth(0);
        element.Opacity(0);
        element.IsHitTestVisible(false);
    } else if (element.MaxWidth() == 0 && element.Opacity() == 0) {
        element.ClearValue(FrameworkElement::MinWidthProperty());
        element.ClearValue(FrameworkElement::MaxWidthProperty());
        element.ClearValue(UIElement::OpacityProperty());
        element.ClearValue(UIElement::IsHitTestVisibleProperty());
    }
}

// On newer builds, the XAML root content is the taskbar frame, and the tray
// frame is an item of its repeater.
FrameworkElement FindSystemTrayFrame(FrameworkElement xamlRootContent) {
    if (winrt::get_class_name(xamlRootContent) != L"Taskbar.TaskbarFrame") {
        return FindChildByClassName(xamlRootContent,
                                    L"SystemTray.SystemTrayFrame");
    }

    FrameworkElement child = xamlRootContent;
    if (!(child = FindChildByName(child, L"RootGrid")) ||
        !(child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return nullptr;
    }

    FrameworkElement systemTrayFrame = nullptr;
    EnumChildElements(child, [&systemTrayFrame](FrameworkElement item) {
        if (winrt::get_class_name(item) != L"Taskbar.TaskbarExtensionElement") {
            return false;
        }

        auto extensionElement = item.try_as<Controls::ContentControl>();
        auto content =
            extensionElement
                ? extensionElement.Content().try_as<FrameworkElement>()
                : nullptr;
        if (!content ||
            winrt::get_class_name(content) != L"SystemTray.SystemTrayFrame") {
            return false;
        }

        systemTrayFrame = content;
        return true;
    });

    return systemTrayFrame;
}

bool ApplyStyle(XamlRoot xamlRoot) {
    FrameworkElement child = xamlRoot.Content().try_as<FrameworkElement>();
    if (!child || !(child = FindSystemTrayFrame(child)) ||
        !(child = FindChildByName(child, L"SystemTrayFrameGrid"))) {
        return false;
    }

    // Everything in the tray except "Show desktop", including the whole clock
    // and date button
    EnumChildElements(child, [](FrameworkElement item) {
        if (item.Name() != L"ShowDesktopStack") {
            Shrink(item, !g_unloading && g_settings.petOnly);
        }
        return false;
    });

    return true;
}

using IconView_IconView_t = void*(WINAPI*)(void* pThis);
IconView_IconView_t IconView_IconView_Original;
void* WINAPI IconView_IconView_Hook(void* pThis) {
    void* ret = IconView_IconView_Original(pThis);
    if (g_unloading) {
        return ret;
    }

    FrameworkElement iconView = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(iconView));
    if (!iconView) {
        return ret;
    }

    g_autoRevokerList->emplace_back();
    auto it = std::prev(g_autoRevokerList->end());

    *it = iconView.Loaded(
        winrt::auto_revoke_t{},
        [it](winrt::Windows::Foundation::IInspectable const& sender,
             RoutedEventArgs const&) {
            g_autoRevokerList->erase(it);

            auto icon = sender.try_as<FrameworkElement>();
            if (icon && icon.XamlRoot()) {
                // Cover items that appear after the mod starts
                ApplyStyle(icon.XamlRoot());
                EnsurePetWindows();
            }
        });

    return ret;
}

void* CTaskBand_ITaskListWndSite_vftable;

void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr[0] && !taskbarHostSharedPtr[1]) {
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);

    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    HWND hTaskSwWnd =
        (HWND)FindWindowEx(hSecondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CSecondaryTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                               taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

// ============================================================
// SETTINGS
// ============================================================

void LoadSettings() {
    auto text = [](const std::wstring& key) {
        return std::wstring(
            WindhawkUtils::StringSetting::make(key.c_str()).get());
    };
    auto flag = [](const wchar_t* key) { return Wh_GetIntSetting(key) != 0; };
    // The index of the chosen option, or 0 when it is not recognised
    auto pick = [&text](const wchar_t* key,
                        std::initializer_list<const wchar_t*> options) {
        std::wstring value = text(key);
        int index = 0, result = 0;
        for (auto option : options) {
            if (value == option) {
                result = index;
            }
            index++;
        }
        return result;
    };

    g_settings.petOnly = flag(L"Taskbar.petOnly");
    g_settings.insideTaskbar = pick(L"Taskbar.position", {L"top", L"inside"});

    for (int i = 0; i < kPetCount; i++) {
        g_settings.pets[i] = flag((std::wstring(L"Pets.") + kKinds[i]).c_str());
        g_settings.names[i] =
            text(std::wstring(L"Names.") + kKinds[i] + L"Name");
    }
    g_settings.hat = pick(L"Pets.hat",
                          {L"auto", L"none", L"santa", L"party", L"crown"});

    g_settings.quiet = flag(L"Behavior.quiet");
    g_settings.petting = flag(L"Behavior.petting");
    g_settings.drag = flag(L"Behavior.drag");
    g_settings.feeding = flag(L"Behavior.feeding");
    g_settings.moods = flag(L"Behavior.moods");
    g_settings.sleepMinutes = Wh_GetIntSetting(L"Behavior.sleepMinutes");
    g_settings.play = flag(L"Behavior.play") && !g_settings.quiet;
    g_settings.reactions = flag(L"Behavior.reactions");
    g_settings.notifications = flag(L"Behavior.notifications");
    g_settings.giant = flag(L"Fun.giant") && !g_settings.quiet;
    g_settings.sound = flag(L"Sound.enabled");

    static const int kIntervals[] = {50, 75, 35};
    g_settings.interval =
        kIntervals[pick(L"Behavior.speed", {L"normal", L"slow", L"fast"})];

    int every = pick(L"Fun.giantEvery", {L"normal", L"often", L"rare"});
    static const int kGiantMin[] = {800, 400, 3600};
    static const int kGiantMax[] = {1800, 800, 7200};
    g_settings.giantMin = kGiantMin[every];
    g_settings.giantMax = kGiantMax[every];

    static const int kHouse[] = {1, -1, 0};
    g_settings.house = kHouse[pick(L"Behavior.house",
                                   {L"right", L"left", L"none"})];

    for (int i = 0; i < 2; i++) {
        std::wstring value = text(i == 0 ? L"Fun.love1" : L"Fun.love2");
        g_settings.love[i] = -1;
        for (int kind = 0; kind < kPetCount; kind++) {
            if (value == kKinds[kind]) {
                g_settings.love[i] = kind;
            }
        }
    }
}

// Flags for ApplySettings. LoadSettings and SaveMoods touch data that the pet
// timers use, so they must run on the taskbar thread, not Windhawk's.
enum ApplyFlags : UINT_PTR {
    kApplyReloadSettings = 1,
    kApplySaveMoods = 2,
};

void ApplySettings(UINT_PTR flags = 0) {
    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();

    auto work = [](void* param) {
        UINT_PTR flags = reinterpret_cast<UINT_PTR>(param);

        // The pet timers run on this thread, so nothing reads the settings or
        // writes the moods while this code runs
        if (flags & kApplySaveMoods) {
            SaveMoods();
        }
        if (flags & kApplyReloadSettings) {
            LoadSettings();
        }

        // Remove old pets so a new choice takes effect
        DestroyPetWindows();
        if (g_unloading) {
            g_autoRevokerList->clear();
        }

        // Secondary taskbars are on the primary taskbar's thread
        EnumThreadWindows(
            GetCurrentThreadId(),
            [](HWND hWnd, LPARAM) -> BOOL {
                WCHAR className[32];
                if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
                    return TRUE;
                }

                XamlRoot xamlRoot = nullptr;
                if (_wcsicmp(className, L"Shell_TrayWnd") == 0) {
                    xamlRoot = GetTaskbarXamlRoot(hWnd);
                } else if (_wcsicmp(className, L"Shell_SecondaryTrayWnd") ==
                           0) {
                    xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
                } else {
                    return TRUE;
                }

                if (!xamlRoot || !ApplyStyle(xamlRoot)) {
                    Wh_Log(L"Applying to taskbar failed");
                }
                return TRUE;
            },
            0);

        if (g_unloading) {
            g_autoRevokerList.reset();
        } else {
            EnsurePetWindows();
        }
    };

    if (!hTaskbarWnd ||
        !RunFromWindowThread(hTaskbarWnd, work,
                             reinterpret_cast<void*>(flags))) {
        // No taskbar thread to hop to, so no pet timers are running either
        if (flags & kApplySaveMoods) {
            SaveMoods();
        }
        if (flags & kApplyReloadSettings) {
            LoadSettings();
        }
    }
}

bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll, Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::SystemTray::implementation::IconView::IconView(void))"},
            &IconView_IconView_Original,
            IconView_IconView_Hook,
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
            // Starting with Taskbar.View.dll 2604.8002.200.6000, the SystemTray
            // types moved out of Taskbar.View.dll into SystemTray.dll, so don't
            // hook Taskbar.View.dll at this version and above.
            VS_FIXEDFILEINFO* fixedFileInfo =
                GetModuleVersionInfo(module, nullptr);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;
            if (!moduleMajor || moduleMajor >= 2604) {
                Wh_Log(L"Skipping Taskbar.View.dll version %d", moduleMajor);
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

void HandleLoadedModuleIfSystemTray(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookSystemTraySymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module) {
        HandleLoadedModuleIfSystemTray(module, lpLibFileName);
    }

    return module;
}

bool HookTaskbarDllSymbols() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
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

    return HookSymbols(module, taskbarDllHooks, ARRAYSIZE(taskbarDllHooks));
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    // Nothing else is running yet, so loading settings here is safe
    LoadSettings();
    LoadMoods();

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        g_systemTrayModuleHooked = true;
        if (!HookSystemTraySymbols(systemTrayModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"System tray module not loaded yet");

        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    if (!HookTaskbarDllSymbols()) {
        return FALSE;
    }

    // Last, so that no FALSE return above leaves the class registered. Window
    // classes are per-process, so one registration serves all taskbars. Pet
    // windows are only created after this returns.
    g_classRegistered = RegisterPetClass();

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    if (!g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
            if (!g_systemTrayModuleHooked.exchange(true)) {
                Wh_Log(L"Got system tray module");

                if (HookSystemTraySymbols(systemTrayModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    ApplySettings();
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");

    g_unloading = true;

    // Saves the moods on the taskbar thread, then destroys the pet windows
    ApplySettings(kApplySaveMoods);
}

void Wh_ModUninit() {
    Wh_Log(L">");

    // Async tones play from static buffers that are freed with the module
    PlaySound(nullptr, nullptr, 0);

    // The pet windows were destroyed in Wh_ModBeforeUninit
    if (g_classRegistered.exchange(false)) {
        UnregisterClass(kPetClass, ModInstance());
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    // Loads the settings on the taskbar thread, then rebuilds the pets
    ApplySettings(kApplyReloadSettings);
}

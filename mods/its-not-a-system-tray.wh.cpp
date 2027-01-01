// ==WindhawkMod==
// @id              its-not-a-system-tray
// @name            It's not  a System Tray
// @description     Open a grid of Windows 11 tray apps with large icons, labels and a button beside Start.
// @version         0.8.2
// @author          HairyOnion
// @github          https://github.com/HairyOnion
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -lshell32 -lgdi32 -ldwmapi -lgdiplus
// @license         MIT
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModReadme==
/*
# It's not a System Tray

Press **Ctrl + Win** to open a large, labelled grid of hidden and pinned tray apps at the bottom centre of your primary display. Hold Ctrl, tap the Windows key and release both. **Ctrl + Alt + T** also works by default.

![A grid of 21 tray apps with large icons and names](https://raw.githubusercontent.com/HairyOnion/its-not-a-system-tray/main/screenshots/tray-grid.png)

## Using the grid

- Click an icon for its usual tray action. Right-click for the app's menu where supported.
- Click inside the grid to dismiss an open menu. Click outside both to close everything. Esc dismisses the menu first.
- Scroll to see more rows. Select **Refresh** after apps start, exit or change status.

## Add a button beside Start

Turn on **Show button to the left of Start** in Settings. Click the nine-dot button to open the grid above it, or enable **Open on hover**.

![The optional launcher button to the left of Start](https://raw.githubusercontent.com/HairyOnion/its-not-a-system-tray/main/screenshots/taskbar-button.png)

The button hides if there's no room beside Start. Right-click it for temporary settings. Use Windhawk Settings to save your shortcut, icon size, labels, column count and popup position.

## System controls (experimental)

Off by default. Enable **Show system controls below the apps** to mirror visible network, sound, date and time controls. Windows may group these controls, and other taskbar mods can affect them.

## Things to know

- Windows 11 only. The grid reads the primary taskbar and caches icons in memory.
- The Windows tray popup can appear briefly during a scan or when activating a hidden icon. If an app doesn't respond, turn off **Try hidden icons without opening the Windows tray**.
- Some apps position their own menus. To see original tray badges, turn off **Prefer high resolution application icons** and refresh.

[Documentation and source](https://github.com/HairyOnion/its-not-a-system-tray) · [Report an issue](https://github.com/HairyOnion/its-not-a-system-tray/issues)

Adapted in part from [Tray hover expand](https://windhawk.net/mods/tray-hover-expand) v1.7.2 by wygodad and Windhawk contributors (MIT).
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showSystem: false
  $name: Show system controls below the apps (experimental)
  $description: "Mirrors visible network, sound and clock controls on the primary taskbar. Availability depends on Windows and other taskbar mods. Turn off to return to the apps-only grid."
- trayButton: false
  $name: Show button to the left of Start
  $description: "An optional floating button. Hides when there is no clear space. Right-click for quick settings."
- directTray: true
  $name: Try hidden icons without opening the Windows tray
  $description: "Use a cached tray button when Windows still exposes it. Turn off if an app stops responding. First scan and Refresh still require Windows to show hidden icons."
- alignMenus: true
  $name: Bring compatible tray menus near the clicked icon
  $description: "Only applies to newly opened standard Windows menus that match the app and appear by its native tray icon. Custom menus may stay in their original location."
- buttonPosition: button
  $name: Popup position when using the button
  $options:
  - button: Above the tray button
  - centre: Bottom centre
  - start: Above Start
  - pointer: At the mouse pointer
- buttonGap: 2
  $name: Gap before Start (0 to 40 pixels)
- hoverOpens: false
  $name: Open on hover
- hoverMs: 400
  $name: Hover delay in milliseconds (100 to 2000)
- allDisplays: false
  $name: Show on secondary taskbars too
- buttonIcon: ""
  $name: Custom button image
  $description: "Optional full local path to a square PNG or ICO. Leave blank for the nine-dot icon."
- shortcut: "Ctrl+Win"
  $name: Keyboard shortcut
  $description: "Examples include Ctrl+Win, Ctrl+Shift+T, Alt+Space and F8. Use a letter, digit, Space, Enter or F1 to F24 except F12. If unavailable, Ctrl+Win is used."
- largeIconSize: 72
  $name: Icon size (40 to 112 pixels before display scaling)
- preferAppIcons: true
  $name: Prefer high resolution application icons
  $description: "Use matching running apps for local artwork. Turn off for tray status badges. Refresh after changes."
- showNames: true
  $name: Show application names under icons
  $description: "Uses the first line of each tray button's accessible name."
- columns: 5
  $name: Columns (3 to 8)
- fallback: true
  $name: Also allow Ctrl+Alt+T when using Ctrl+Win
*/
// ==/WindhawkModSettings==
// clang-format on

// Copyright (c) 2027 HairyOnion
// Portions copyright wygodad, Tray hover expand 1.7.2 and Windhawk
// contributors. Permission is hereby granted, free of charge, to any person
// obtaining a copy of this software and associated documentation files (the
// "Software"), to deal in the Software without restriction, including without
// limitation the rights to use, copy, modify, merge, publish, distribute,
// sublicense, and/or sell copies of the Software, and to permit persons to whom
// the Software is furnished to do so, subject to the following conditions: The
// above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
#define NOMINMAX
#include <dwmapi.h>
#include <algorithm>

#include <shellapi.h>
#include <uiautomation.h>
#include <windows.h>
#include <atomic>
#include <string>
#include <string_view>
#include <vector>

struct Settings {
    bool autoClose = true;
    int pollInterval = 50;
    int hoverDelay = 0;
    int grace = 200;
    int pad = 4;
    bool hideTooltip = false;
    bool suppressInFullscreen = true;
    bool positionalFallback = false;
    std::wstring flyoutClass = L"TopLevelWindowForOverflowXamlIsland";
    std::wstring tooltipClass = L"Xaml_WindowedPopupClass";
    std::wstring trayIconAutomationId = L"SystemTrayIcon";
    std::wstring chevronClass = L"SystemTray.NormalButton";
    // Fragments of the chevron's name ("Show hidden icons") as Windows spells
    // it in the most common display languages. Each entry is a distinctive
    // part of the name rather than the whole string, so wording differences
    // between builds still match. Entries marked "unverified" have not been
    // confirmed against a Windows build in that language; they are kept
    // because a wrong fragment simply never matches.
    std::vector<std::wstring> keywords = {
        L"hidden icons",            // English
        L"ukryte ikony",            // Polish
        L"verborgen pictogrammen",  // Dutch
        L"ausgeblendete symbole",   // German
        L"icônes cachées",          // French
        L"iconos ocultos",          // Spanish
        L"icone nascoste",          // Italian
        L"ícones ocultos",          // Portuguese (Brazil)
        L"skryté ikony",            // Czech, Slovak (unverified)
        L"rejtett ikonok",          // Hungarian (unverified)
        L"pictograme ascunse",      // Romanian (unverified)
        L"dolda ikoner",            // Swedish (unverified)
        L"skjulte ikoner",          // Danish, Norwegian (unverified)
        L"piilotetut kuvakkeet",    // Finnish (unverified)
        L"gizli simgeleri",         // Turkish (unverified)
        L"скрытые значки",          // Russian
        L"приховані піктограми",    // Ukrainian (unverified)
        L"κρυφών εικονιδίων",       // Greek (unverified)
        L"隐藏的图标",              // Chinese (Simplified)
        L"隱藏的圖示",              // Chinese (Traditional)
        L"隠れている",              // Japanese
        L"숨겨진 아이콘"            // Korean
    };
    // Lowercased copy of `keywords`, built once in LoadSettings so that name
    // matching does not lowercase every keyword for every candidate element.
    std::vector<std::wstring> keywordsLower;
};

// UIA class names of tray elements all share this prefix, which is what makes
// it possible to exclude the rest of the taskbar from the search.
// Every tray element's class name starts with this; taskbar buttons do not.
static constexpr std::wstring_view TRAY_CLASS_PREFIX = L"SystemTray.";

// Some builds are reported to expose the chevron with this AutomationId instead
// of the configured one. Accepting both costs nothing, because the class name
// plus AutomationId pair is only used when exactly one element matches it.
// Deliberately fixed rather than exposed as a setting: the configurable value
// is the one a user would have to change on a future build, and this one only
// widens what already matches.
static constexpr std::wstring_view CHEVRON_AUTOMATION_ID_ALT = L"ChevronButton";

// g_settings is guarded by g_settingsLock; the worker thread keeps a private
// snapshot and refreshes it when g_settingsGeneration changes, so it never
// reads the strings while the settings thread reassigns them.
static Settings g_settings;
static SRWLOCK g_settingsLock = SRWLOCK_INIT;
static std::atomic<int> g_settingsGeneration{0};

static std::atomic<bool> g_running{false};
static HANDLE g_thread = nullptr;
static HANDLE g_stopEvent = nullptr;

// The chevron's tooltip as this Windows installation spells it, read once from
// the shell's own string table in the user's display language. Written before
// the worker thread starts and only read afterwards.
static std::wstring g_systemChevronName;

// Taskbar.dll holds the tray strings of the Windows 11 taskbar, and string 543
// is the chevron's "Show hidden icons" tooltip. Loading the module as a
// resource file makes Windows pick the translation for the current display
// language. The id is not a public contract and can move in another build, so
// the text is only used once IsKnownChevronName recognises it, it is only
// ever compared with a button's whole name, preferably among the buttons that
// carry the chevron's class name and AutomationId (see FindOverflowButton),
// and a match is accepted only when exactly one button has it.
static const UINT TASKBAR_CHEVRON_STRING_ID = 543;

static std::wstring LoadChevronStringFrom(const std::wstring& path) {
    HMODULE mod = LoadLibraryExW(
        path.c_str(), nullptr,
        LOAD_LIBRARY_AS_DATAFILE | LOAD_LIBRARY_AS_IMAGE_RESOURCE);
    if (!mod)
        return {};
    WCHAR buf[256];
    int n = LoadStringW(mod, TASKBAR_CHEVRON_STRING_ID, buf, ARRAYSIZE(buf));
    FreeLibrary(mod);
    return n > 0 ? std::wstring(buf, n) : std::wstring();
}

static std::wstring LoadSystemChevronName() {
    std::wstring result;

    // Windhawk 1.7.3 runs tool mods inside the 32-bit windhawk.exe. Under
    // WOW64 a System32 path is redirected to SysWOW64, which has no
    // Taskbar.dll at all, so read the native copy that Explorer loads through
    // Sysnative. Sysnative only exists while that redirection is active, so if
    // it fails, fall back to System32, which then reaches the native copy.
    BOOL wow64 = FALSE;
    if (IsWow64Process(GetCurrentProcess(), &wow64) && wow64) {
        WCHAR win[MAX_PATH];
        UINT len = GetSystemWindowsDirectoryW(win, ARRAYSIZE(win));
        if (len > 0 && len < ARRAYSIZE(win)) {
            result = LoadChevronStringFrom(std::wstring(win, len) +
                                           L"\\Sysnative\\Taskbar.dll");
        }
    }

    if (result.empty()) {
        WCHAR dir[MAX_PATH];
        UINT len = GetSystemDirectoryW(dir, ARRAYSIZE(dir));
        if (len > 0 && len < ARRAYSIZE(dir)) {
            result = LoadChevronStringFrom(std::wstring(dir, len) +
                                           L"\\Taskbar.dll");
        }
    }
    return result;
}

static Settings GetSettingsSnapshot() {
    AcquireSRWLockShared(&g_settingsLock);
    Settings s = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    return s;
}

// CharLowerBuffW is used instead of towlower because the latter follows the C
// locale and would leave non-ASCII letters (Cyrillic, Greek, ...) untouched,
// breaking case-insensitive matching for those locales.
static std::wstring ToLower(const std::wstring& s) {
    std::wstring r = s;
    if (!r.empty()) {
        CharLowerBuffW(&r[0], (DWORD)r.size());
    }
    return r;
}

static bool NameMatches(const std::wstring& name, const Settings& s) {
    std::wstring low = ToLower(name);
    for (const auto& k : s.keywordsLower) {
        if (!k.empty() && low.find(k) != std::wstring::npos)
            return true;
    }
    return false;
}

// The Taskbar.dll string id is not a public contract and has only been checked
// on some Windows builds, so the text read there is trusted only when it is
// recognisably the chevron's tooltip, i.e. when it contains one of the
// built-in keywords. The built-in list is used rather than the user's, which
// may be an outdated copy saved by an earlier version of the mod.
static bool IsKnownChevronName(const std::wstring& text) {
    std::wstring low = ToLower(text);
    for (const auto& k : Settings{}.keywords) {
        if (!k.empty() && low.find(ToLower(k)) != std::wstring::npos) {
            return true;
        }
    }
    return false;
}

// ---- UIA pattern helpers ----

static void DoExpand(IUIAutomationElement* e) {
    IUIAutomationExpandCollapsePattern* p = nullptr;
    if (SUCCEEDED(e->GetCurrentPatternAs(
            UIA_ExpandCollapsePatternId,
            __uuidof(IUIAutomationExpandCollapsePattern), (void**)&p)) &&
        p) {
        p->Expand();
        p->Release();
        return;
    }
    IUIAutomationInvokePattern* inv = nullptr;
    if (SUCCEEDED(e->GetCurrentPatternAs(UIA_InvokePatternId,
                                         __uuidof(IUIAutomationInvokePattern),
                                         (void**)&inv)) &&
        inv) {
        inv->Invoke();
        inv->Release();
    }
}

static void DoCollapse(IUIAutomationElement* e) {
    IUIAutomationExpandCollapsePattern* p = nullptr;
    if (SUCCEEDED(e->GetCurrentPatternAs(
            UIA_ExpandCollapsePatternId,
            __uuidof(IUIAutomationExpandCollapsePattern), (void**)&p)) &&
        p) {
        p->Collapse();
        p->Release();
        return;
    }
    // No ExpandCollapse support: a second Invoke toggles the flyout closed.
    IUIAutomationInvokePattern* inv = nullptr;
    if (SUCCEEDED(e->GetCurrentPatternAs(UIA_InvokePatternId,
                                         __uuidof(IUIAutomationInvokePattern),
                                         (void**)&inv)) &&
        inv) {
        inv->Invoke();
        inv->Release();
    }
}

// ---- Locating the chevron button ----

// logCandidates asks for a one-off diagnostic dump when identification fails;
// *logged reports whether one was actually emitted, so that the caller only
// counts a streak as reported when there was something to report. logWeakMatch
// is a separate opt-in for the "identified, but not by class name" lines, which
// the caller silences after the first one: on a build where the class match
// never works, they would otherwise be logged on every acquisition.
static IUIAutomationElement* FindOverflowButton(IUIAutomation* pAuto,
                                                const Settings& s,
                                                bool logCandidates,
                                                bool* logged,
                                                bool* logWeakMatch) {
    HWND hTaskbar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!hTaskbar)
        return nullptr;

    IUIAutomationElement* pRoot = nullptr;
    if (FAILED(pAuto->ElementFromHandle(hTaskbar, &pRoot)) || !pRoot)
        return nullptr;

    IUIAutomationCondition* pCond = nullptr;
    VARIANT v;
    VariantInit(&v);
    v.vt = VT_I4;
    v.lVal = UIA_ButtonControlTypeId;
    pAuto->CreatePropertyCondition(UIA_ControlTypePropertyId, v, &pCond);

    // Reading five properties per button one at a time is one cross-process
    // call each, i.e. a few hundred round trips per walk. A cache request
    // collapses them into the single FindAllBuildCache call. The default
    // element mode is Full, so the returned elements still support
    // GetCurrentPatternAs, which is what DoExpand and DoCollapse need.
    IUIAutomationCacheRequest* pCache = nullptr;
    if (SUCCEEDED(pAuto->CreateCacheRequest(&pCache)) && pCache) {
        pCache->AddProperty(UIA_ClassNamePropertyId);
        pCache->AddProperty(UIA_AutomationIdPropertyId);
        pCache->AddProperty(UIA_NamePropertyId);
        pCache->AddProperty(UIA_IsOffscreenPropertyId);
        pCache->AddProperty(UIA_BoundingRectanglePropertyId);
    }
    const bool cached = (pCache != nullptr);

    // The Shell_TrayWnd subtree contains every taskbar button: Start, Search,
    // the task list entries, and only then the tray. Candidates are therefore
    // restricted to tray elements first, so that neither a name keyword nor the
    // positional fallback can ever select an application button (whose name is
    // the window title and can contain anything).
    //
    // Detection, most reliable first:
    //  1) class name + AutomationId, which is language-independent, accepted
    //     only when exactly one tray element is a `chevronClass` button
    //     carrying `trayIconAutomationId` and its name agrees with the
    //     chevron's. The emoji panel, the touch keyboard and the input
    //     indicator carry the same pair when they are shown, so this step often
    //     finds several, or a single one of them while the chevron itself is
    //     not shown. Notification icons share the class but
    //     use a different AutomationId, and the clock, volume, network, battery
    //     and "show desktop" buttons share the AutomationId but use other
    //     classes.
    //  2) the chevron's tooltip text, read from Windows in the current display
    //     language and used only once a built-in keyword recognises it,
    //     whenever step 1 does not single out the chevron.
    //  3) the keyword list, when that text is unavailable or not recognised.
    //  4) nothing: when the chevron cannot be identified, no element is
    //     returned. Invoking an unidentified tray button would open whatever it
    //     happens to be, which is how the chevron was mistaken for Quick
    //     Settings in the field, so guessing is opt-in only.
    struct Candidate {
        IUIAutomationElement* el;
        std::wstring className;
        std::wstring automationId;
        std::wstring name;
        RECT rect;
    };
    std::vector<Candidate> cands;

    IUIAutomationElementArray* pArr = nullptr;
    HRESULT hrFind =
        pCond ? (cached ? pRoot->FindAllBuildCache(TreeScope_Subtree, pCond,
                                                   pCache, &pArr)
                        : pRoot->FindAll(TreeScope_Subtree, pCond, &pArr))
              : E_FAIL;
    if (SUCCEEDED(hrFind) && pArr) {
        int n = 0;
        pArr->get_Length(&n);
        for (int i = 0; i < n; i++) {
            IUIAutomationElement* e = nullptr;
            if (FAILED(pArr->GetElement(i, &e)) || !e)
                continue;

            BSTR cls = nullptr;
            if (cached)
                e->get_CachedClassName(&cls);
            else
                e->get_CurrentClassName(&cls);
            std::wstring className = cls ? cls : L"";
            if (cls)
                SysFreeString(cls);

            BSTR aid = nullptr;
            if (cached)
                e->get_CachedAutomationId(&aid);
            else
                e->get_CurrentAutomationId(&aid);
            std::wstring automationId = aid ? aid : L"";
            if (aid)
                SysFreeString(aid);

            // Only tray elements are eligible; everything else on the taskbar
            // is discarded before any name or position test is applied. Without
            // this, a task list button (named after its window title) could
            // match a keyword and then be invoked.
            bool isTrayElement = className.starts_with(TRAY_CLASS_PREFIX) ||
                                 automationId == s.trayIconAutomationId ||
                                 automationId == CHEVRON_AUTOMATION_ID_ALT;
            if (!isTrayElement) {
                e->Release();
                continue;
            }

            // Elements that are not rendered report an empty {0,0,0,0}
            // rectangle, which would otherwise pass every geometric test.
            BOOL offscreen = FALSE;
            RECT r{};
            HRESULT hrOff = cached ? e->get_CachedIsOffscreen(&offscreen)
                                   : e->get_CurrentIsOffscreen(&offscreen);
            HRESULT hrRect = cached ? e->get_CachedBoundingRectangle(&r)
                                    : e->get_CurrentBoundingRectangle(&r);
            if (FAILED(hrOff) || offscreen || FAILED(hrRect) ||
                r.right <= r.left || r.bottom <= r.top) {
                e->Release();
                continue;
            }

            BSTR nm = nullptr;
            if (cached)
                e->get_CachedName(&nm);
            else
                e->get_CurrentName(&nm);
            std::wstring name = nm ? nm : L"";
            if (nm)
                SysFreeString(nm);

            cands.push_back({e, className, automationId, name, r});
        }
        pArr->Release();
    }
    if (pCache)
        pCache->Release();
    if (pCond)
        pCond->Release();
    pRoot->Release();

    int chosen = -1;

    // 1) Language-independent identification, accepted only when it is
    // unambiguous. If a future build gives several tray elements this same
    // signature, picking one of them arbitrarily would be a guess.
    auto hasChevronAutomationId = [&](const Candidate& c) {
        return c.automationId == s.trayIconAutomationId ||
               c.automationId == CHEVRON_AUTOMATION_ID_ALT;
    };
    auto hasChevronPair = [&](const Candidate& c) {
        return c.className == s.chevronClass && hasChevronAutomationId(c);
    };

    int classMatches = 0, firstClassMatch = -1;
    for (size_t i = 0; i < cands.size(); i++) {
        if (hasChevronPair(cands[i])) {
            classMatches++;
            if (firstClassMatch < 0)
                firstClassMatch = (int)i;
        }
    }
    if (classMatches == 1) {
        // The emoji panel, the touch keyboard and the input indicator carry the
        // same pair, so a single match is one of them whenever the chevron is
        // not shown (no hidden icons, or right after sign-in). Accepting it
        // would also keep that button cached after the chevron appears. When
        // the chevron's tooltip text from Windows was read and recognised,
        // require the name to agree with it, with a saved keyword or with a
        // built-in one (the saved list may be an outdated copy); without that
        // text, keep accepting the pair on its own, as before it was used.
        const Candidate& c = cands[firstClassMatch];
        if (g_systemChevronName.empty() || c.name == g_systemChevronName ||
            NameMatches(c.name, s) || IsKnownChevronName(c.name)) {
            chosen = firstClassMatch;
        }
    } else if (classMatches > 1 && logWeakMatch) {
        *logWeakMatch = true;
        Wh_Log(
            L"%d tray elements share the chevron signature, falling back to "
            L"name",
            classMatches);
    }

    // 2) The chevron's tooltip as Windows itself spells it in the current
    //    display language, compared with whole names. When any tray element
    //    carries the class pair, only elements with the chevron's AutomationId
    //    are compared. That excludes notification icons, whose names are
    //    arbitrary application tooltips, but still lets through a chevron
    //    whose class alone was renamed in a future build. The clock, volume,
    //    network, battery and "show desktop" buttons share the AutomationId,
    //    but the text is only used once a built-in keyword recognises it, so
    //    it cannot equal one of their names. Accepted only when exactly one
    //    element has it.
    if (chosen < 0 && !g_systemChevronName.empty()) {
        int nameMatches = 0, firstNameMatch = -1;
        for (size_t i = 0; i < cands.size(); i++) {
            if (classMatches > 0 && !hasChevronAutomationId(cands[i]))
                continue;
            if (cands[i].name == g_systemChevronName) {
                nameMatches++;
                if (firstNameMatch < 0)
                    firstNameMatch = (int)i;
            }
        }
        if (nameMatches == 1) {
            chosen = firstNameMatch;
            if (logWeakMatch) {
                *logWeakMatch = true;
                Wh_Log(L"Chevron matched by the tooltip text from Windows: %s",
                       cands[chosen].name.c_str());
            }
        }
    }

    // 3) Keyword match, for when the tooltip text from Windows is unavailable
    //    or not recognised. Like step 2, when any element carries the class
    //    pair it only considers elements with the chevron's AutomationId, so a
    //    keyword cannot hit a notification icon, whose name is an arbitrary
    //    application tooltip, while a chevron with a renamed class still
    //    matches.
    if (chosen < 0) {
        for (size_t i = 0; i < cands.size(); i++) {
            if (classMatches > 0 && !hasChevronAutomationId(cands[i]))
                continue;
            if (NameMatches(cands[i].name, s)) {
                chosen = (int)i;
                if (logWeakMatch) {
                    *logWeakMatch = true;
                    Wh_Log(L"Chevron matched by name, not by class name");
                }
                break;
            }
        }
    }

    // 4) Optional positional guess, off by default.
    if (chosen < 0 && s.positionalFallback) {
        for (size_t i = 0; i < cands.size(); i++) {
            // Same admission test as isTrayElement, so a build exposing the
            // chevron under the alternate id still has candidates here.
            if (cands[i].automationId != s.trayIconAutomationId &&
                cands[i].automationId != CHEVRON_AUTOMATION_ID_ALT)
                continue;
            if (chosen < 0 || cands[i].rect.left < cands[chosen].rect.left) {
                chosen = (int)i;
            }
        }
        if (chosen >= 0 && logWeakMatch) {
            *logWeakMatch = true;
            Wh_Log(L"Chevron guessed by position: name=%s class=%s x=%d",
                   cands[chosen].name.c_str(), cands[chosen].className.c_str(),
                   (int)cands[chosen].rect.left);
        }
    }

    // Nothing identified: dump the candidates so that a single log makes the
    // next unsupported build actionable, and do not touch anything.
    // Logged once per failure streak: the retry runs every few seconds, and
    // repeating the whole table would bury the rest of the log. An empty table
    // just means nothing was rendered (a retracted taskbar), which needs no
    // diagnosis, so it is not worth a line.
    if (chosen < 0 && logCandidates && !cands.empty()) {
        if (logged)
            *logged = true;
        Wh_Log(L"Chevron not identified among %d tray candidates:",
               (int)cands.size());
        for (size_t i = 0; i < cands.size(); i++) {
            Wh_Log(L"  [%d] class=%s aid=%s x=%d name=%s", (int)i,
                   cands[i].className.c_str(), cands[i].automationId.c_str(),
                   (int)cands[i].rect.left, cands[i].name.c_str());
        }
    }

    IUIAutomationElement* result = nullptr;
    for (size_t i = 0; i < cands.size(); i++) {
        if ((int)i == chosen) {
            result = cands[i].el;
        } else {
            cands[i].el->Release();
        }
    }
    return result;
}

static HWND GetVisibleFlyout(const Settings& s, DWORD taskbarPid) {
    HWND h = nullptr;
    while ((h = FindWindowExW(nullptr, h, s.flyoutClass.c_str(), nullptr))) {
        if (!IsWindowVisible(h))
            continue;
        if (taskbarPid) {
            DWORD pid = 0;
            GetWindowThreadProcessId(h, &pid);
            if (pid != taskbarPid)
                continue;
        }
        return h;
    }
    return nullptr;
}
#include <wrl/client.h>
using Microsoft::WRL::ComPtr;
using Element = ComPtr<IUIAutomationElement>;
#include <tlhelp32.h>
#include <cwctype>
struct Tile {
    Element button;
    std::wstring name;
    HBITMAP image = nullptr;
    int side = 0;
    bool hidden = false;
    HICON hd = nullptr;
    std::wstring aid;
    RECT bounds{};
};
using List = std::vector<Tile>;
static List tiles, pending;
static ComPtr<IUIAutomation> automation;
static Element arrow;
static HWND panel;
static HANDLE worker;
static bool busy, quality, dirty = true;
static HWND scannedBar;
static int dpi = 96;
static RECT refreshBox;
static void dispose(List& list) {
    for (auto& t : list) {
        if (t.hd)
            DestroyIcon(t.hd);
        if (t.image)
            DeleteObject(t.image);
    }
    list.clear();
}
static int columns, rows, firstRow, cellW, cellH, margin, top, pixels,
    hover = -1;
static HFONT titleFont, labelFont;
static std::atomic<bool> reload;
static bool chordEnabled;
static bool showNames;
static bool parseShortcut(std::wstring s, UINT& mods, UINT& key) {
    mods = key = 0;
    s.erase(std::remove_if(s.begin(), s.end(),
                           [](wchar_t c) { return c == ' ' || c == '\t'; }),
            s.end());
    for (auto& c : s)
        if (c >= L'a' && c <= L'z')
            c -= 32;
    if (s.empty() || s.back() == L'+')
        return false;
    while (!s.empty()) {
        auto pos = s.find(L'+');
        auto t = s.substr(0, pos);
        UINT flag = 0;
        if (t == L"CTRL" || t == L"CONTROL")
            flag = MOD_CONTROL;
        else if (t == L"WIN" || t == L"WINDOWS")
            flag = MOD_WIN;
        else if (t == L"SHIFT")
            flag = MOD_SHIFT;
        else if (t == L"ALT")
            flag = MOD_ALT;
        else if (t.size() == 1 &&
                 ((t[0] >= 'A' && t[0] <= 'Z') || (t[0] >= '0' && t[0] <= '9')))
            key = t[0];
        else if (t == L"SPACE")
            key = VK_SPACE;
        else if (t == L"ENTER")
            key = VK_RETURN;
        else if (t.size() >= 2 && t.size() <= 3 && t[0] == 'F') {
            int n = _wtoi(t.c_str() + 1);
            if (n < 1 || n > 24 || n == 12 || std::to_wstring(n) != t.substr(1))
                return false;
            key = VK_F1 + n - 1;
        } else
            return false;
        if ((mods & flag) || (key && pos != std::wstring::npos))
            return false;
        mods |= flag;
        if (pos == std::wstring::npos)
            break;
        s.erase(0, pos + 1);
    }
    return key ? (mods != 0 || (key >= VK_F1 && key <= VK_F24))
               : mods == (MOD_CONTROL | MOD_WIN);
}
static void configureKeys() {
    UnregisterHotKey(panel, 23);
    auto raw = Wh_GetStringSetting(L"shortcut");
    std::wstring s = raw ? raw : L"";
    if (raw)
        Wh_FreeStringSetting(raw);
    UINT mods, key;
    bool valid = parseShortcut(s, mods, key);
    chordEnabled = !valid || !key;
    if (valid && key && !RegisterHotKey(panel, 23, mods | MOD_NOREPEAT, key)) {
        chordEnabled = true;
        valid = false;
    }
    if (!valid)
        Wh_Log(L"Unavailable or invalid shortcut. Using Ctrl+Win.");
    if (chordEnabled && Wh_GetIntSetting(L"fallback"))
        RegisterHotKey(panel, 23, MOD_CONTROL | MOD_ALT | MOD_NOREPEAT, 'T');
}

static int scale(int x) {
    return MulDiv(x, dpi, 96);
}
static bool down(int k) {
    return GetAsyncKeyState(k) < 0;
}
static HWND overflow() {
    DWORD pid = 0;
    GetWindowThreadProcessId(FindWindowW(L"Shell_TrayWnd", nullptr), &pid);
    return pid ? GetVisibleFlyout(g_settings, pid) : nullptr;
}
static HANDLE dispatchThread = nullptr;
static int activeIndex = -1;
static bool alignMenus = true, cancelled = false;
// The menu may belong to another process. The native menu loop normally
// consumes its dismissal click, sometimes forwarding only a button-up.
enum class TrayHit { Grid, Trigger, Menu, Outside };
enum class Dismiss { Ignore, MenuOnly, Everything };
static Dismiss decideDismiss(TrayHit hit, bool context, bool escape) {
    if (escape)
        return context ? Dismiss::MenuOnly : Dismiss::Everything;
    if (hit == TrayHit::Menu || hit == TrayHit::Trigger)
        return Dismiss::Ignore;
    if (hit == TrayHit::Outside)
        return Dismiss::Everything;
    return context ? Dismiss::MenuOnly : Dismiss::Ignore;
}
static bool menuGuard = false, pressedBefore = false, escBefore = false;
static UINT armedUp = 0;
static bool swallowPress = false;
static std::atomic<bool> abandon{false};
static bool directMode = true;
static HWND ownedPopup = nullptr;
static bool popupMenuVisible() {
    HWND h = nullptr;
    while ((h = FindWindowExW(nullptr, h, L"#32768", nullptr)))
        if (IsWindowVisible(h))
            return true;
    GUITHREADINFO info{sizeof(info)};
    return GetGUIThreadInfo(0, &info) &&
           (info.flags & (GUI_INMENUMODE | GUI_POPUPMENUMODE));
}
static void releasePopup();
static void clearPanel(bool) {
    menuGuard = false;
    armedUp = 0;
    cancelled = true;
    abandon = true;
    if (!dispatchThread)
        activeIndex = -1;
    ShowWindow(panel, SW_HIDE);
    releasePopup();
    if (titleFont)
        DeleteObject(titleFont);
    if (labelFont)
        DeleteObject(labelFont);
    titleFont = labelFont = nullptr;
}
static Element findArrow() {
    bool logged = false, weak = false;
    Element result;
    result.Attach(FindOverflowButton(automation.Get(), g_settings, false,
                                     &logged, &weak));
    return result;
}
static HWND expand(bool& owned) {
    owned = false;
    if (HWND h = overflow())
        return h;
    if (!arrow)
        arrow = findArrow();
    if (!arrow)
        return nullptr;
    DoExpand(arrow.Get());
    for (int i = 0; i < 65; ++i) {
        if (HWND h = overflow()) {
            owned = true;
            return h;
        }
        Sleep(8);
    }
    arrow.Reset();
    return nullptr;
}
static void collapse(HWND h, bool owned) {
    if (h && owned && arrow && overflow() == h)
        DoCollapse(arrow.Get());
}
static void releasePopup() {
    if (!ownedPopup || dispatchThread || busy)
        return;
    HWND h = ownedPopup;
    ownedPopup = nullptr;
    if (h == overflow())
        collapse(h, true);
}
static void collect(HWND host, bool hidden, List& out, bool capture) {
    Element root;
    if (!host || FAILED(automation->ElementFromHandle(host, &root)) || !root)
        return;
    VARIANT v{};
    v.vt = VT_I4;
    v.lVal = UIA_ButtonControlTypeId;
    ComPtr<IUIAutomationCondition> cond;
    ComPtr<IUIAutomationElementArray> arr;
    ComPtr<IUIAutomationCacheRequest> cache;
    if (FAILED(automation->CreateCacheRequest(&cache)) || !cache)
        return;
    for (auto id : {UIA_NamePropertyId, UIA_BoundingRectanglePropertyId,
                    UIA_AutomationIdPropertyId, UIA_ClassNamePropertyId})
        if (FAILED(cache->AddProperty(id)))
            return;
    if (FAILED(automation->CreatePropertyCondition(UIA_ControlTypePropertyId, v,
                                                   &cond)) ||
        FAILED(root->FindAllBuildCache(TreeScope_Descendants, cond.Get(),
                                       cache.Get(), &arr)) ||
        !arr)
        return;
    int n = 0;
    arr->get_Length(&n);
    struct Entry {
        Element el;
        RECT r;
        std::wstring name, id;
    };
    std::vector<Entry> entries;
    RECT bounds{};
    for (int k = 0; k < n; k++) {
        Element el;
        if (FAILED(arr->GetElement(k, &el)) || !el)
            continue;
        BSTR b = nullptr;
        el->get_CachedAutomationId(&b);
        std::wstring id = b ? b : L"";
        SysFreeString(b);
        if (!hidden) {
            b = nullptr;
            el->get_CachedClassName(&b);
            std::wstring cls = b ? b : L"";
            SysFreeString(b);
            if (cls != L"SystemTray.NormalButton" || id == L"SystemTrayIcon" ||
                id == CHEVRON_AUTOMATION_ID_ALT)
                continue;
        }
        RECT r{};
        if (FAILED(el->get_CachedBoundingRectangle(&r)) || IsRectEmpty(&r))
            continue;
        if (r.right - r.left > scale(180) || r.bottom - r.top > scale(180))
            continue;
        b = nullptr;
        el->get_CachedName(&b);
        std::wstring name = b ? b : L"";
        SysFreeString(b);
        name = name.substr(0, name.find_first_of(L"\r\n"));
        if (name.empty())
            name = L"Tray icon";
        UnionRect(&bounds, &bounds, &r);
        entries.push_back({el, r, name, id});
    }
    if (entries.empty())
        return;
    if (!capture) {
        for (auto& e : entries)
            out.push_back({e.el, e.name, nullptr, 0, hidden, nullptr, e.id});
        return;
    }
    // Keep accessibility entries independent of whether the screen image was
    // available.
    size_t first = out.size();
    for (auto& e : entries)
        out.push_back({e.el, e.name, nullptr, 0, hidden, nullptr, e.id, e.r});
    int w = bounds.right - bounds.left, h = bounds.bottom - bounds.top;
    if (w <= 0 || h <= 0 || w > 16384 || h > 16384 || 1LL * w * h > 16000000)
        return;
    HDC screen = GetDC(nullptr), src = CreateCompatibleDC(screen),
        dst = CreateCompatibleDC(screen);
    HBITMAP region = CreateCompatibleBitmap(screen, w, h);
    auto prev = SelectObject(src, region);
    if (region &&
        BitBlt(src, 0, 0, w, h, screen, bounds.left, bounds.top, SRCCOPY)) {
        for (size_t k = 0; k < entries.size(); ++k) {
            auto& e = entries[k];
            RECT r = e.r;
            POINT pt{(r.left + r.right) / 2, (r.top + r.bottom) / 2};
            HWND hit = WindowFromPoint(pt);
            if (GetAncestor(hit, GA_ROOT) != host && !IsChild(host, hit))
                continue;
            int side =
                std::min<int>({scale(18), r.right - r.left, r.bottom - r.top});
            if (side < 4)
                continue;
            HBITMAP image = CreateCompatibleBitmap(screen, side, side);
            if (!image)
                continue;
            auto old = SelectObject(dst, image);
            BOOL ok = BitBlt(dst, 0, 0, side, side, src,
                             pt.x - bounds.left - side / 2,
                             pt.y - bounds.top - side / 2, SRCCOPY);
            SelectObject(dst, old);
            if (ok) {
                out[first + k].image = image;
                out[first + k].side = side;
            } else
                DeleteObject(image);
        }
    }
    SelectObject(src, prev);
    DeleteObject(region);
    DeleteDC(dst);
    DeleteDC(src);
    ReleaseDC(nullptr, screen);
}
static std::wstring normalized(std::wstring s) {
    std::wstring key;
    for (auto c : s)
        if (iswalnum(c))
            key += towlower(c);
    return key;
}
// Use a running application's executable only for artwork, never to start an
// app.
static void improve(List& list) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE)
        return;
    PROCESSENTRY32W pe{sizeof(pe)};
    for (BOOL ok = Process32FirstW(snap, &pe); ok;
         ok = Process32NextW(snap, &pe)) {
        std::wstring file = pe.szExeFile;
        if (file.size() < 7 ||
            _wcsicmp(file.c_str() + file.size() - 4, L".exe"))
            continue;
        auto key = normalized(file.substr(0, file.size() - 4));
        if (key.size() < 3 || key == L"explorer" || key == L"svchost")
            continue;
        for (auto& t : list) {
            if (t.hd)
                continue;
            auto cut = t.name.find(L" - ");
            auto label = normalized(t.name.substr(0, cut));
            if (label != key && label != L"microsoft" + key &&
                label != L"google" + key)
                continue;
            HANDLE proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE,
                                      pe.th32ProcessID);
            if (!proc)
                continue;
            wchar_t path[2048];
            DWORD len = ARRAYSIZE(path);
            BOOL got = QueryFullProcessImageNameW(proc, 0, path, &len);
            CloseHandle(proc);
            if (!got || len < 4 || path[1] != L':' || path[2] != L'\\')
                continue;
            wchar_t drive[] = {path[0], L':', L'\\', 0};
            if (GetDriveTypeW(drive) != DRIVE_FIXED)
                continue;
            HICON icon = nullptr;
            if (PrivateExtractIconsW(path, 0, 128, 128, &icon, nullptr, 1, 0) ==
                    1 &&
                icon)
                t.hd = icon;
        }
    }
    CloseHandle(snap);
}
static bool warmup = false;
static DWORD WINAPI warmChevron(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED)))
        return 1;
    scannedBar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (scannedBar)
        arrow = findArrow();
    CoUninitialize();
    return 0;
}
static bool sameLayout(const List& a, const List& b) {
    if (a.empty() || a.size() != b.size())
        return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i].name != b[i].name || a[i].aid != b[i].aid ||
            !EqualRect(&a[i].bounds, &b[i].bounds))
            return false;
    }
    return true;
}
static size_t qualityScore(const List& items) {
    size_t score = items.size() * (items.size() + 1);
    for (auto& t : items)
        if (t.image)
            ++score;
    return score;
}
static void readPopup(HWND h, List& result) {
    // DwmFlush alone waits for a frame, not the end of a XAML transition.
    List previous;
    for (int pass = 0; pass < 5 && overflow() == h; pass++) {
        if (pass)
            Sleep(48);
        DwmFlush();
        List sample;
        collect(h, true, sample, true);
        bool steady = sameLayout(previous, sample);
        bool complete = !sample.empty() &&
                        std::all_of(sample.begin(), sample.end(),
                                    [](auto& t) { return t.image != nullptr; });
        if (steady && complete) {
            dispose(previous);
            dispose(result);
            result.swap(sample);
            return;
        }
        if (qualityScore(previous) >= qualityScore(result)) {
            dispose(result);
            result.swap(previous);
        }
        dispose(previous);
        previous.swap(sample);
    }
    if (qualityScore(previous) >= qualityScore(result)) {
        dispose(result);
        result.swap(previous);
    }
    dispose(previous);
}
static DWORD WINAPI scan(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED)))
        return 1;
    auto start = GetTickCount64();
    HWND bar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (scannedBar != bar)
        arrow.Reset();
    scannedBar = bar;
    bool owned = false;
    HWND h = expand(owned);
    auto revealed = GetTickCount64();
    List visible;
    collect(bar, false, visible, true);
    if (h) {
        BOOL animations = TRUE;
        SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0);
        auto elapsed = GetTickCount64() - revealed;
        if (animations && owned && elapsed < 225)
            Sleep((DWORD)(225 - elapsed));
        readPopup(h, pending);
        collapse(h, owned);
    }
    Wh_Log(L"Tray scan: %llu ms, %d hidden, %d pinned",
           GetTickCount64() - start, (int)pending.size(), (int)visible.size());
    for (auto& t : visible)
        pending.push_back(std::move(t));
    CoUninitialize();
    return 0;
}
static DWORD WINAPI artwork(LPVOID) {
    improve(pending);
    return 0;
}
static int panelDpi = 96;
static int viewScale(int n) {
    return MulDiv(n, panelDpi, 96);
}
static HFONT font(int h, int weight) {
    return CreateFontW(-viewScale(h), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET,
                       0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
}
// Optional floating trigger. No Explorer hooks or reparenting of shell windows.
#include <gdiplus.h>
#include <objidl.h>
struct Anchor {
    HWND bar{};
    RECT start{}, slot{}, task{};
};
struct Launcher {
    Anchor pos;
    HWND window{};
    bool hover = false, fired = false, lit = false;
    ULONGLONG since = 0;
};
static std::vector<Launcher> launchers;
static std::vector<Anchor> measured;
static SRWLOCK anchorLock = SRWLOCK_INIT;
static std::atomic<bool> wantButtons{false}, allDisplays{false};
static std::atomic<int> buttonGap{2};
static std::atomic<unsigned> revision{0};
static HANDLE tracker = nullptr;
static bool hoverOpens = false;
static int delayMs = 400, positionMode = 0;
static HWND anchorBar = nullptr;
static POINT anchorPoint{};
static int anchorMode = 0;
static HICON customImage = nullptr;
static ULONG_PTR gdip = 0;
static const wchar_t* buttonClass = L"WHTrayStartNeighbour05";
static bool makeSlot(RECT task, RECT start, int gap, int unit, RECT& slot) {
    int height = task.bottom - task.top;
    int side = std::min(unit, height - 4);
    if (side < 20 || height > task.right - task.left || IsRectEmpty(&start) ||
        start.left < task.left || start.right > task.right ||
        start.bottom <= task.top || start.top >= task.bottom ||
        start.right - start.left > unit * 3)
        return false;
    int x = start.left - gap - side, y = task.top + (height - side) / 2;
    slot = {x, y, x + side, y + side};
    return x >= task.left + 2;
}
static POINT
anchoredXY(RECT work, RECT task, int w, int h, int pad, int mode, POINT at) {
    int x = at.x - w / 2;
    int y = task.top - h - pad;
    if (mode == 3)
        y = at.y - h - pad;
    else if (task.top < work.top)
        y = task.bottom + pad;
    return {std::clamp<LONG>(x, work.left, std::max(work.left, work.right - w)),
            std::clamp<LONG>(y, work.top, std::max(work.top, work.bottom - h))};
}
struct Probe {
    HWND bar{};
    Element start;
    RECT last{};
    bool free = false;
    Anchor lastGood{};
    ULONGLONG goodAt = 0;
    ULONGLONG checked = 0;
};
static bool locate(Probe& p, Anchor& a) {
    a.bar = p.bar;
    if (!IsWindowVisible(p.bar) || !GetWindowRect(p.bar, &a.task))
        return false;
    MONITORINFO mi{sizeof(mi)};
    if (!GetMonitorInfoW(MonitorFromWindow(p.bar, MONITOR_DEFAULTTONULL), &mi))
        return false;
    RECT visible;
    if (!IntersectRect(&visible, &a.task, &mi.rcMonitor) ||
        visible.bottom - visible.top < a.task.bottom - a.task.top - 2)
        return false;
    if (!p.start) {
        Element root;
        ComPtr<IUIAutomationCondition> byId;
        VARIANT id{};
        id.vt = VT_BSTR;
        id.bstrVal = SysAllocString(L"StartButton");
        HRESULT hr = automation->CreatePropertyCondition(
            UIA_AutomationIdPropertyId, id, &byId);
        VariantClear(&id);
        if (FAILED(hr) || !byId ||
            FAILED(automation->ElementFromHandle(p.bar, &root)) || !root ||
            FAILED(
                root->FindFirst(TreeScope_Descendants, byId.Get(), &p.start)) ||
            !p.start)
            return false;
    }
    if (FAILED(p.start->get_CurrentBoundingRectangle(&a.start)) ||
        IsRectEmpty(&a.start)) {
        p.start.Reset();
        return false;
    }
    int d = GetDpiForWindow(p.bar);
    if (!makeSlot(a.task, a.start, MulDiv(buttonGap.load(), d, 96),
                  MulDiv(40, d, 96), a.slot))
        return false;
    // Recheck neighbouring controls on layout changes, without scanning on each
    // tick.
    auto now = GetTickCount64();
    if (!EqualRect(&p.last, &a.slot) || now - p.checked > 2500) {
        p.last = a.slot;
        p.checked = now;
        p.free = false;
        Element root;
        ComPtr<IUIAutomationCondition> actionable;
        ComPtr<IUIAutomationElementArray> arr;
        ComPtr<IUIAutomationCacheRequest> cache;
        VARIANT v{};
        v.vt = VT_BOOL;
        v.boolVal = VARIANT_TRUE;
        if (FAILED(automation->ElementFromHandle(p.bar, &root)) || !root ||
            FAILED(automation->CreatePropertyCondition(
                UIA_IsControlElementPropertyId, v, &actionable)) ||
            FAILED(automation->CreateCacheRequest(&cache)) || !cache ||
            FAILED(cache->AddProperty(UIA_BoundingRectanglePropertyId)) ||
            FAILED(cache->AddProperty(UIA_ControlTypePropertyId)) ||
            FAILED(root->FindAllBuildCache(
                TreeScope_Descendants, actionable.Get(), cache.Get(), &arr)) ||
            !arr)
            return false;
        int n = 0;
        arr->get_Length(&n);
        for (int i = 0; i < n; ++i) {
            Element el;
            CONTROLTYPEID kind = 0;
            RECT r{}, hit{};
            if (FAILED(arr->GetElement(i, &el)) || !el ||
                FAILED(el->get_CachedControlType(&kind)))
                continue;
            if (kind != UIA_ButtonControlTypeId &&
                kind != UIA_ListItemControlTypeId &&
                kind != UIA_HyperlinkControlTypeId &&
                kind != UIA_MenuItemControlTypeId &&
                kind != UIA_EditControlTypeId &&
                kind != UIA_CheckBoxControlTypeId)
                continue;
            if (SUCCEEDED(el->get_CachedBoundingRectangle(&r)) &&
                IntersectRect(&hit, &r, &a.slot) && hit.right - hit.left > 1 &&
                hit.bottom - hit.top > 1) {
                p.goodAt = 0;
                return false;
            }
        }
        p.free = true;
    }
    return p.free;
}
static DWORD WINAPI trackStart(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED)))
        return 1;
    std::vector<Probe> probes;
    unsigned seen = 0;
    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        if (wantButtons) {
            auto rev = revision.load();
            std::vector<HWND> bars;
            if (HWND h = FindWindowW(L"Shell_TrayWnd", nullptr))
                bars.push_back(h);
            if (allDisplays) {
                HWND h = nullptr;
                while ((h = FindWindowExW(nullptr, h, L"Shell_SecondaryTrayWnd",
                                          nullptr)))
                    bars.push_back(h);
            }
            if (seen != rev) {
                probes.clear();
                seen = rev;
            }
            std::vector<Probe> fresh;
            std::vector<Anchor> result;
            for (auto bar : bars) {
                Probe p{bar};
                for (auto& old : probes)
                    if (old.bar == bar)
                        p = old;
                Anchor a;
                if (locate(p, a)) {
                    p.goodAt = GetTickCount64();
                    p.lastGood = a;
                    result.push_back(a);
                } else if (p.goodAt && GetTickCount64() - p.goodAt < 850 &&
                           EqualRect(&p.lastGood.task, &a.task) &&
                           (IsRectEmpty(&a.start) ||
                            EqualRect(&a.start, &p.lastGood.start))) {
                    result.push_back(p.lastGood);
                    p.checked = 0;
                }
                fresh.push_back(std::move(p));
            }
            probes.swap(fresh);
            AcquireSRWLockExclusive(&anchorLock);
            if (rev == revision.load())
                measured.swap(result);
            ReleaseSRWLockExclusive(&anchorLock);
        } else
            probes.clear();
        if (WaitForSingleObject(g_stopEvent, wantButtons ? 250 : 700) !=
            WAIT_TIMEOUT)
            break;
    }
    probes.clear();
    CoUninitialize();
    return 0;
}
static void destroyButtons() {
    for (auto& b : launchers)
        DestroyWindow(b.window);
    launchers.clear();
    if (customImage) {
        DestroyIcon(customImage);
        customImage = nullptr;
    }
    anchorBar = nullptr;
}
static void loadButtons() {
    directMode = Wh_GetIntSetting(L"directTray") != 0;
    alignMenus = Wh_GetIntSetting(L"alignMenus") != 0;
    wantButtons = false;
    destroyButtons();
    hoverOpens = Wh_GetIntSetting(L"hoverOpens") != 0;
    delayMs = std::clamp(Wh_GetIntSetting(L"hoverMs"), 100, 2000);
    auto choice = Wh_GetStringSetting(L"buttonPosition");
    std::wstring mode = choice ? choice : L"";
    if (choice)
        Wh_FreeStringSetting(choice);
    positionMode = mode == L"centre"    ? 1
                   : mode == L"start"   ? 2
                   : mode == L"pointer" ? 3
                                        : 0;
    buttonGap = std::clamp(Wh_GetIntSetting(L"buttonGap"), 0, 40);
    allDisplays = Wh_GetIntSetting(L"allDisplays") != 0;
    AcquireSRWLockExclusive(&anchorLock);
    ++revision;
    measured.clear();
    ReleaseSRWLockExclusive(&anchorLock);
    if (!Wh_GetIntSetting(L"trayButton"))
        return;
    auto raw = Wh_GetStringSetting(L"buttonIcon");
    std::wstring path = raw ? raw : L"";
    if (raw)
        Wh_FreeStringSetting(raw);
    if (path.size() > 2 && path.front() == L'"' && path.back() == L'"')
        path = path.substr(1, path.size() - 2);
    if (path.size() > 6 && path[1] == L':') {
        if (!_wcsicmp(path.c_str() + path.size() - 4, L".ico"))
            customImage = (HICON)LoadImageW(nullptr, path.c_str(), IMAGE_ICON,
                                            64, 64, LR_LOADFROMFILE);
        if (!_wcsicmp(path.c_str() + path.size() - 4, L".png")) {
            Gdiplus::GdiplusStartupInput in;
            if (!gdip)
                Gdiplus::GdiplusStartup(&gdip, &in, nullptr);
            if (gdip) {
                Gdiplus::Bitmap img(path.c_str());
                if (img.GetLastStatus() == Gdiplus::Ok)
                    img.GetHICON(&customImage);
            }
        }
    }
    wantButtons = true;
    if (!tracker)
        tracker = CreateThread(nullptr, 0, trackStart, nullptr, 0, nullptr);
}
static HWND preferredBar() {
    return anchorBar && IsWindow(anchorBar)
               ? anchorBar
               : FindWindowW(L"Shell_TrayWnd", nullptr);
}
static bool overTrigger(POINT pt) {
    for (auto& b : launchers)
        if (IsWindowVisible(b.window) && PtInRect(&b.pos.slot, pt))
            return true;
    return false;
}

// Keep Windows' own grouping, clock format and live status glyphs.
// Only sample the visible part of the primary taskbar occupied by system
// controls.
struct SystemRow {
    List controls;
    RECT area{}, barRect{};
    HWND bar = nullptr;
    HBITMAP image = nullptr;
    bool valid = false;
    void reset() {
        if (image)
            DeleteObject(image);
        image = nullptr;
        controls.clear();
        area = {};
        barRect = {};
        bar = nullptr;
        valid = false;
    }
};
static SystemRow systemRow, nextSystem;
static HANDLE systemWorker = nullptr;
static Element scanChevron;
static ULONGLONG nextSystemRead = 0;
static bool showSystem = false;
static ULONGLONG systemUpdated = 0;
static int footer = 0;
static RECT strip{};
static bool includeSystem(const std::wstring& cls,
                          const std::wstring& id,
                          bool chevron,
                          bool offscreen) {
    if (offscreen || chevron || id == CHEVRON_AUTOMATION_ID_ALT ||
        cls.find(L"ShowDesktop") != std::wstring::npos ||
        id.find(L"ShowDesktop") != std::wstring::npos)
        return false;
    if (cls == L"SystemTray.NormalButton" && id != L"SystemTrayIcon")
        return false;
    return cls.starts_with(L"SystemTray.") || id == L"SystemTrayIcon" ||
           id == L"ControlCenterButton" || id == L"NotificationCenterButton" ||
           id == L"ClockButton";
}
static bool taskbarPixel(HWND bar, POINT p) {
    HWND h = WindowFromPoint(p);
    return h == bar || GetAncestor(h, GA_ROOT) == bar || IsChild(bar, h);
}
static bool snapshotRow(SystemRow& row) {
    RECT r = row.area, actual{};
    int w = r.right - r.left, h = r.bottom - r.top;
    if (!row.bar || !IsWindowVisible(row.bar) ||
        !GetWindowRect(row.bar, &actual) || !EqualRect(&actual, &row.barRect) ||
        w <= 0 || h <= 0 || w > 4096 || h > 512)
        return false;
    for (int x = r.left + 1; x < r.right; x += 12) {
        if (!taskbarPixel(row.bar, {x, r.top + h / 2}) ||
            !taskbarPixel(row.bar, {x, r.top + h / 4}) ||
            !taskbarPixel(row.bar, {x, r.bottom - 1 - h / 4}))
            return false;
    }
    HDC screen = GetDC(nullptr);
    if (!screen)
        return false;
    HDC buffer = CreateCompatibleDC(screen);
    HBITMAP bmp = CreateCompatibleBitmap(screen, w, h);
    auto old = SelectObject(buffer, bmp);
    BOOL ok = bmp && old &&
              BitBlt(buffer, 0, 0, w, h, screen, r.left, r.top, SRCCOPY);
    if (old)
        SelectObject(buffer, old);
    DeleteDC(buffer);
    ReleaseDC(nullptr, screen);
    if (!ok) {
        if (bmp)
            DeleteObject(bmp);
        return false;
    }
    if (row.image)
        DeleteObject(row.image);
    row.image = bmp;
    return true;
}
static void readSystemRow(SystemRow& row) {
    HWND bar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!bar || !IsWindowVisible(bar) || !GetWindowRect(bar, &row.barRect))
        return;
    row.bar = bar;
    int d = GetDpiForWindow(bar);
    RECT task = row.barRect;
    if (!d || task.bottom - task.top > task.right - task.left)
        return;
    Element root;
    ComPtr<IUIAutomationCondition> cond;
    ComPtr<IUIAutomationCacheRequest> cache;
    ComPtr<IUIAutomationElementArray> items;
    VARIANT v{};
    v.vt = VT_I4;
    v.lVal = UIA_ButtonControlTypeId;
    if (FAILED(automation->ElementFromHandle(bar, &root)) || !root ||
        FAILED(automation->CreatePropertyCondition(UIA_ControlTypePropertyId, v,
                                                   &cond)) ||
        !cond || FAILED(automation->CreateCacheRequest(&cache)) || !cache)
        return;
    for (auto prop : {UIA_ClassNamePropertyId, UIA_AutomationIdPropertyId,
                      UIA_BoundingRectanglePropertyId,
                      UIA_IsOffscreenPropertyId, UIA_NamePropertyId})
        if (FAILED(cache->AddProperty(prop)))
            return;
    if (FAILED(root->FindAllBuildCache(TreeScope_Descendants, cond.Get(),
                                       cache.Get(), &items)) ||
        !items)
        return;
    int n = 0;
    items->get_Length(&n);
    for (int i = 0; i < n; i++) {
        Element el;
        RECT r{}, clipped{};
        BOOL off = TRUE;
        if (FAILED(items->GetElement(i, &el)) || !el ||
            FAILED(el->get_CachedIsOffscreen(&off)) || off ||
            FAILED(el->get_CachedBoundingRectangle(&r)) ||
            !IntersectRect(&clipped, &task, &r) ||
            clipped.right - clipped.left < 3 ||
            clipped.bottom - clipped.top < 4 ||
            clipped.right - clipped.left > MulDiv(500, d, 96))
            continue;
        BSTR b = nullptr;
        el->get_CachedClassName(&b);
        std::wstring cls = b ? b : L"";
        SysFreeString(b);
        b = nullptr;
        el->get_CachedAutomationId(&b);
        std::wstring id = b ? b : L"";
        SysFreeString(b);
        if (!includeSystem(cls, id, false, off))
            continue;
        if (scanChevron && cls == L"SystemTray.NormalButton") {
            BOOL same = FALSE;
            if (SUCCEEDED(automation->CompareElements(scanChevron.Get(),
                                                      el.Get(), &same)) &&
                same)
                continue;
        }
        b = nullptr;
        el->get_CachedName(&b);
        std::wstring name = b ? b : L"";
        SysFreeString(b);
        if ((!g_systemChevronName.empty() && name == g_systemChevronName) ||
            IsKnownChevronName(name) || NameMatches(name, g_settings))
            continue;
        row.controls.push_back(
            {el, name, nullptr, 0, false, nullptr, id, clipped});
        UnionRect(&row.area, &row.area, &clipped);
    }
    row.valid = true;
    if (row.controls.empty())
        return;
    if (row.area.right - row.area.left > MulDiv(900, d, 96)) {
        row.valid = false;
        return;
    }
    row.valid = snapshotRow(row);
}
static DWORD WINAPI systemScan(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED)))
        return 1;
    readSystemRow(nextSystem);
    CoUninitialize();
    return 0;
}
static int systemAt(POINT p) {
    if (!showSystem || !footer || busy || !systemRow.image ||
        !PtInRect(&strip, p))
        return -1;
    RECT a = systemRow.area;
    POINT source{a.left + (p.x - strip.left) * (a.right - a.left) /
                              (strip.right - strip.left),
                 a.top + (p.y - strip.top) * (a.bottom - a.top) /
                             (strip.bottom - strip.top)};
    for (int j = 0; j < (int)systemRow.controls.size(); ++j)
        if (PtInRect(&systemRow.controls[j].bounds, source))
            return (int)tiles.size() + j;
    return -1;
}
static void drawSystem(HDC dc, HDC src, RECT client, HBRUSH brush) {
    strip = {};
    if (!footer || busy || !showSystem)
        return;
    int y = client.bottom - margin - footer + viewScale(9);
    RECT line{margin + 3, y, client.right - margin - 3, y + viewScale(1)};
    SetDCBrushColor(dc, RGB(59, 65, 78));
    FillRect(dc, &line, brush);
    RECT label{margin + viewScale(8), y, margin + viewScale(116),
               client.bottom - margin};
    SetTextColor(dc, RGB(179, 202, 231));
    RECT heading = label, tag = label;
    heading.bottom = tag.top = (label.top + label.bottom) / 2;
    DrawTextW(dc, L"System", -1, &heading,
              DT_SINGLELINE | DT_BOTTOM | DT_NOPREFIX);
    SetTextColor(dc, RGB(244, 194, 123));
    DrawTextW(dc, L"Experimental", -1, &tag,
              DT_SINGLELINE | DT_TOP | DT_NOPREFIX);
    SetTextColor(dc, RGB(179, 202, 231));
    RECT a = systemRow.area;
    int sw = a.right - a.left, sh = a.bottom - a.top;
    if (!systemRow.image || sw <= 0 || sh <= 0) {
        RECT msg{label.right, y, client.right - margin, client.bottom - margin};
        DrawTextW(dc,
                  systemRow.valid ? L"No visible controls"
                                  : L"Waiting for the taskbar...",
                  -1, &msg,
                  DT_SINGLELINE | DT_RIGHT | DT_VCENTER | DT_END_ELLIPSIS);
        return;
    }
    int right = client.right - margin - viewScale(6);
    int available = std::max(1, right - (int)label.right - viewScale(4));
    int h = viewScale(54), w = MulDiv(sw, h, sh);
    if (w > available) {
        w = available;
        h = std::max(1, MulDiv(sh, w, sw));
    }
    int y0 = (y + client.bottom - margin - h) / 2;
    strip = {right - w, y0, right, y0 + h};
    auto old = SelectObject(src, systemRow.image);
    StretchBlt(dc, strip.left, strip.top, w, h, src, 0, 0, sw, sh, SRCCOPY);
    SelectObject(src, old);
    int at = hover - (int)tiles.size();
    if (at >= 0 && at < (int)systemRow.controls.size()) {
        auto r = systemRow.controls[at].bounds;
        RECT mark{strip.left + MulDiv(r.left - a.left, w, sw), strip.bottom + 1,
                  strip.left + MulDiv(r.right - a.left, w, sw),
                  strip.bottom + 1 + viewScale(2)};
        SetDCBrushColor(dc, RGB(85, 195, 255));
        FillRect(dc, &mark, brush);
    }
}
static void updateSystem() {
    if (systemWorker && WaitForSingleObject(systemWorker, 0) == WAIT_OBJECT_0) {
        CloseHandle(systemWorker);
        systemWorker = nullptr;
        scanChevron.Reset();
        if (showSystem && nextSystem.valid && !busy && !dispatchThread &&
            !menuGuard && !armedUp) {
            std::swap(systemRow, nextSystem);
            systemUpdated = GetTickCount64();
            InvalidateRect(panel, nullptr, FALSE);
        }
        nextSystem.reset();
    }
    if (systemRow.image && GetTickCount64() - systemUpdated > 5000 &&
        !armedUp) {
        systemRow.reset();
        InvalidateRect(panel, nullptr, FALSE);
    }
    if (!showSystem || busy || warmup || systemWorker || dispatchThread ||
        menuGuard || !IsWindowVisible(panel))
        return;
    auto now = GetTickCount64();
    if (now < nextSystemRead)
        return;
    nextSystemRead = now + 2000;
    scanChevron = arrow;
    systemWorker = CreateThread(nullptr, 0, systemScan, nullptr, 0, nullptr);
}

static void showPanel() {
    HWND bar = preferredBar();
    panelDpi = bar ? GetDpiForWindow(bar) : 96;
    if (!panelDpi)
        panelDpi = 96;
    if (!bar)
        return;
    MONITORINFO mi{sizeof(mi)};
    GetMonitorInfoW(MonitorFromWindow(bar, MONITOR_DEFAULTTOPRIMARY), &mi);
    auto a = mi.rcWork;
    int width = a.right - a.left, height = a.bottom - a.top;
    margin = viewScale(16);
    top = viewScale(64);
    showNames = Wh_GetIntSetting(L"showNames") != 0;
    int icon = Wh_GetIntSetting(L"largeIconSize");
    pixels = viewScale(std::clamp(icon ? icon : 72, 40, 112));
    cellW = std::max(viewScale(144), pixels + viewScale(44));
    cellH = pixels + viewScale(showNames ? 68 : 28);
    columns = std::min(std::clamp(Wh_GetIntSetting(L"columns"), 3, 8),
                       std::max(1, (width - 3 * margin) / cellW));
    strip = {};
    footer = showSystem && !busy ? viewScale(80) : 0;
    nextSystemRead = 0;
    rows = std::min(((int)tiles.size() + columns - 1) / columns,
                    std::max(1, (height - top - 4 * margin - footer) / cellH));
    int w = cellW * columns + margin * 2, h = top + rows * cellH + margin;
    if (busy || tiles.empty()) {
        w = std::min(width, viewScale(396));
        h = viewScale(116);
    }
    h += footer;
    int x =
        mi.rcMonitor.left + (mi.rcMonitor.right - mi.rcMonitor.left - w) / 2;
    x = std::clamp(x, (int)a.left, std::max((int)a.left, (int)a.right - w));
    int y = a.bottom - h - viewScale(10);
    if (anchorBar && anchorBar == bar && anchorMode != 1) {
        RECT task;
        if (GetWindowRect(bar, &task)) {
            auto pos = anchoredXY(a, task, w, h, viewScale(10), anchorMode,
                                  anchorPoint);
            x = pos.x;
            y = pos.y;
        }
    }
    if (!titleFont)
        titleFont = font(21, 600);
    if (!labelFont)
        labelFont = font(15, 500);
    firstRow = 0;
    hover = -1;
    refreshBox = {w - margin - viewScale(88), viewScale(12), w - margin,
                  top - viewScale(12)};
    SetWindowPos(panel, HWND_TOPMOST, x, y, w, h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    InvalidateRect(panel, nullptr, FALSE);
    UpdateWindow(panel);
}
static void rescan() {
    if (worker || dispatchThread) {
        dirty = true;
        return;
    }
    activeIndex = -1;
    menuGuard = false;
    dpi = GetDpiForWindow(FindWindowW(L"Shell_TrayWnd", nullptr));
    if (!dpi)
        dpi = 96;
    busy = true;
    dirty = false;
    quality = Wh_GetIntSetting(L"preferAppIcons") != 0;
    showPanel();
    worker = CreateThread(nullptr, 0, scan, nullptr, 0, nullptr);
    if (!worker) {
        busy = false;
        dirty = true;
        showPanel();
    }
}
static void finishWork() {
    if (!worker || WaitForSingleObject(worker, 0) != WAIT_OBJECT_0)
        return;
    CloseHandle(worker);
    worker = nullptr;
    if (warmup) {
        warmup = false;
        if (IsWindowVisible(panel))
            rescan();
        else
            busy = false;
        return;
    }
    if (busy) {
        busy = false;
        dispose(tiles);
        tiles.swap(pending);
        if (IsWindowVisible(panel))
            showPanel();
        if (quality && !tiles.empty()) {
            for (auto& t : tiles)
                pending.push_back({{}, t.name});
            worker = CreateThread(nullptr, 0, artwork, nullptr, 0, nullptr);
            if (!worker)
                dispose(pending);
        }
    } else {
        if (tiles.size() == pending.size())
            for (size_t i = 0; i < tiles.size(); i++) {
                tiles[i].hd = pending[i].hd;
                pending[i].hd = nullptr;
            }
        dispose(pending);
        InvalidateRect(panel, nullptr, FALSE);
        if (dirty && IsWindowVisible(panel))
            rescan();
    }
}
static void toggle() {
    if (IsWindowVisible(panel)) {
        clearPanel(false);
        return;
    }
    HWND bar = FindWindowW(L"Shell_TrayWnd", nullptr);
    if (!bar)
        return;
    if (!dispatchThread && !worker &&
        (dirty || tiles.empty() || bar != scannedBar ||
         dpi != (int)GetDpiForWindow(bar)))
        rescan();
    else
        showPanel();
}
static void launchAt(const Anchor& a, bool refresh) {
    if (!refresh && IsWindowVisible(panel)) {
        clearPanel(false);
        return;
    }
    anchorBar = a.bar;
    anchorMode = positionMode;
    RECT target = positionMode == 2 ? a.start : a.slot;
    anchorPoint = {(target.left + target.right) / 2, target.top};
    if (positionMode == 3)
        GetCursorPos(&anchorPoint);
    if (refresh) {
        if (!worker)
            rescan();
        else
            dirty = true;
    } else
        toggle();
}
static void keyboardToggle() {
    if (!IsWindowVisible(panel)) {
        anchorBar = nullptr;
        anchorMode = 0;
    }
    toggle();
}
static Launcher* which(HWND w) {
    for (auto& b : launchers)
        if (b.window == w)
            return &b;
    return nullptr;
}
static LRESULT CALLBACK buttonProc(HWND w, UINT msg, WPARAM wp, LPARAM lp) {
    auto b = which(w);
    if (!b)
        return DefWindowProcW(w, msg, wp, lp);
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC dc = BeginPaint(w, &ps);
            RECT r;
            GetClientRect(w, &r);
            int s = r.right;
            auto br = (HBRUSH)GetStockObject(DC_BRUSH);
            SelectObject(dc, br);
            SelectObject(dc, GetStockObject(NULL_PEN));
            SetDCBrushColor(dc, b->hover ? RGB(57, 74, 94)
                                : b->lit ? RGB(36, 63, 87)
                                         : RGB(32, 39, 51));
            FillRect(dc, &r, br);
            if (customImage) {
                int size = 3 * s / 5;
                DrawIconEx(dc, (s - size) / 2, (s - size) / 2, customImage,
                           size, size, 0, nullptr, DI_NORMAL);
            } else {
                int step = std::max(4, s / 6), d = std::max(3, s / 9);
                for (int j = -1; j <= 1; j++)
                    for (int i = -1; i <= 1; i++) {
                        int x = s / 2 + i * step - d / 2,
                            y = s / 2 + j * step - d / 2;
                        SetDCBrushColor(dc, i == 0 && j == 0
                                                ? RGB(82, 195, 255)
                                                : RGB(229, 242, 255));
                        RoundRect(dc, x, y, x + d + 1, y + d + 1, d / 2 + 1,
                                  d / 2 + 1);
                    }
            }
            if (b->lit) {
                SetDCBrushColor(dc, RGB(85, 195, 255));
                RoundRect(dc, s / 3, s - s / 9, 2 * s / 3, s - 1, 4, 4);
            }
            EndPaint(w, &ps);
            return 0;
        }
        case WM_LBUTTONUP:
            b->fired = true;
            launchAt(b->pos, false);
            return 0;
        case WM_RBUTTONUP: {
            b->fired = true;
            Anchor a = b->pos;
            HMENU m = CreatePopupMenu();
            if (!m)
                return 0;
            AppendMenuW(m, MF_STRING, 1,
                        IsWindowVisible(panel) ? L"Close tray" : L"Open tray");
            AppendMenuW(m, MF_STRING, 2, L"Refresh tray icons");
            AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
            AppendMenuW(m, MF_GRAYED, 0, L"Quick settings (until reload)");
            AppendMenuW(m, MF_STRING | (hoverOpens ? MF_CHECKED : 0), 3,
                        L"Open on hover");
            const wchar_t* labels[] = {L"Above tray button", L"Bottom centre",
                                       L"Above Start", L"At pointer"};
            for (int i = 0; i < 4; i++)
                AppendMenuW(m, MF_STRING | (positionMode == i ? MF_CHECKED : 0),
                            10 + i, labels[i]);
            POINT p;
            GetCursorPos(&p);
            SetForegroundWindow(w);
            int cmd = TrackPopupMenu(
                m, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, p.x, p.y,
                0, w, nullptr);
            DestroyMenu(m);
            PostMessageW(w, WM_NULL, 0, 0);
            if (cmd == 1 || cmd == 2)
                launchAt(a, cmd == 2);
            else if (cmd == 3)
                hoverOpens = !hoverOpens;
            else if (cmd >= 10 && cmd <= 13)
                positionMode = cmd - 10;
            return 0;
        }
        case WM_CLOSE:
            return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}
static bool canShow(const Anchor& a) {
    RECT current{};
    if (!IsWindowVisible(a.bar) || !GetWindowRect(a.bar, &current) ||
        !EqualRect(&current, &a.task))
        return false;
    HWND f = GetForegroundWindow();
    RECT r;
    if (f && f != a.bar && f != panel && GetWindowRect(f, &r)) {
        MONITORINFO m{sizeof(m)};
        if (GetMonitorInfoW(MonitorFromWindow(a.bar, MONITOR_DEFAULTTONULL),
                            &m) &&
            r.left <= m.rcMonitor.left && r.right >= m.rcMonitor.right &&
            r.top <= m.rcMonitor.top && r.bottom >= m.rcMonitor.bottom) {
            wchar_t cls[128] = {};
            GetClassNameW(f, cls, 128);
            if (wcscmp(cls, L"Progman") && wcscmp(cls, L"WorkerW"))
                return false;
        }
    }
    return true;
}
static void updateButtons() {
    if (!wantButtons)
        return;
    static ULONGLONG next = 0;
    auto now = GetTickCount64();
    if (now < next)
        return;
    next = now + 45;
    std::vector<Anchor> list;
    AcquireSRWLockShared(&anchorLock);
    list = measured;
    ReleaseSRWLockShared(&anchorLock);
    while (launchers.size() > list.size()) {
        DestroyWindow(launchers.back().window);
        launchers.pop_back();
    }
    POINT p;
    GetCursorPos(&p);
    for (size_t i = 0; i < list.size(); ++i) {
        if (i >= launchers.size()) {
            HWND hw = CreateWindowExW(
                WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
                buttonClass, L"Tray apps", WS_POPUP, 0, 0, 0, 0, nullptr,
                nullptr, GetModuleHandleW(nullptr), nullptr);
            if (!hw)
                break;
            launchers.push_back({list[i], hw});
        }
        auto& b = launchers[i];
        auto& a = list[i];
        bool moved = !EqualRect(&b.pos.slot, &a.slot);
        b.pos = a;
        if (!canShow(a)) {
            if (IsWindowVisible(b.window))
                ShowWindow(b.window, SW_HIDE);
            b.fired = b.hover = false;
            continue;
        }
        if (!IsWindowVisible(b.window) || moved) {
            int s = a.slot.right - a.slot.left;
            HRGN region = CreateRoundRectRgn(0, 0, s + 1, s + 1, s / 3, s / 3);
            if (region && !SetWindowRgn(b.window, region, FALSE))
                DeleteObject(region);
            SetWindowPos(b.window, HWND_TOPMOST, a.slot.left, a.slot.top, s, s,
                         SWP_SHOWWINDOW | SWP_NOACTIVATE);
            InvalidateRect(b.window, nullptr, FALSE);
        }
        // Explorer can raise its taskbar over a still-visible floating window.
        // Raise only our own button and only when the bar itself obscures it.
        POINT mid{(a.slot.left + a.slot.right) / 2,
                  (a.slot.top + a.slot.bottom) / 2};
        HWND cover = WindowFromPoint(mid);
        if (cover != b.window && (cover == a.bar || IsChild(a.bar, cover) ||
                                  GetAncestor(cover, GA_ROOT) == a.bar)) {
            SetWindowPos(b.window, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
        bool over = PtInRect(&a.slot, p) && WindowFromPoint(p) == b.window;
        bool lit = IsWindowVisible(panel) && a.bar == preferredBar();
        if (over != b.hover || lit != b.lit) {
            if (over != b.hover) {
                b.since = now;
                b.fired = false;
            }
            b.hover = over;
            b.lit = lit;
            InvalidateRect(b.window, nullptr, FALSE);
        }
        if (over && hoverOpens && !b.fired &&
            now - b.since >= (ULONGLONG)delayMs && !IsWindowVisible(panel) &&
            !down(VK_LBUTTON) && !down(VK_RBUTTON)) {
            b.fired = true;
            launchAt(a, false);
        }
    }
}

static int indexAt(POINT p) {
    if (busy)
        return -1;
    if (footer && PtInRect(&strip, p))
        return systemAt(p);
    int x = p.x - margin, y = p.y - top;
    if (x < 0 || y < 0 || x >= columns * cellW || y >= rows * cellH)
        return -1;
    int i = (firstRow + y / cellH) * columns + x / cellW;
    return i < (int)tiles.size() ? i : -1;
}
static void paint() {
    PAINTSTRUCT ps;
    HDC dst = BeginPaint(panel, &ps);
    RECT r;
    GetClientRect(panel, &r);
    HDC dc = CreateCompatibleDC(dst), src = CreateCompatibleDC(dst);
    HBITMAP frame = CreateCompatibleBitmap(dst, r.right, r.bottom);
    auto old = SelectObject(dc, frame);
    SetBkMode(dc, TRANSPARENT);
    auto brush = (HBRUSH)GetStockObject(DC_BRUSH);
    SelectObject(dc, brush);
    SelectObject(dc, GetStockObject(NULL_PEN));
    SetDCBrushColor(dc, RGB(25, 28, 36));
    FillRect(dc, &r, brush);
    SetTextColor(dc, RGB(245, 248, 255));
    SelectObject(dc, titleFont);
    RECT head{margin + 8, 0, r.right - margin - 8, top};
    DrawTextW(dc, L"It's not  a System Tray", -1, &head,
              DT_SINGLELINE | DT_VCENTER);
    SelectObject(dc, labelFont);
    SetTextColor(dc, RGB(166, 208, 255));
    auto info =
        std::to_wstring(tiles.size()) + (rows * columns < (int)tiles.size()
                                             ? L" apps   /   Scroll for more"
                                             : L" apps");
    if (!busy) {
        if (r.right >= viewScale(590)) {
            RECT count = head;
            count.right = refreshBox.left - viewScale(18);
            DrawTextW(dc, info.c_str(), -1, &count,
                      DT_SINGLELINE | DT_RIGHT | DT_VCENTER);
        }
        SetDCBrushColor(dc, RGB(43, 62, 83));
        RoundRect(dc, refreshBox.left, refreshBox.top, refreshBox.right,
                  refreshBox.bottom, 14, 14);
        DrawTextW(dc, L"Refresh", -1, &refreshBox,
                  DT_CENTER | DT_SINGLELINE | DT_VCENTER);
    }
    if (busy || tiles.empty()) {
        RECT msg{margin + 8, top - 5, r.right - margin, r.bottom - footer - 8};
        DrawTextW(
            dc,
            busy ? L"Reading tray icons..." : L"No icons found. Try Refresh.",
            -1, &msg, DT_SINGLELINE | DT_VCENTER);
    }
    SetStretchBltMode(dc, HALFTONE);
    SetBrushOrgEx(dc, 0, 0, nullptr);
    for (int j = 0; !busy && j < rows * columns; j++) {
        int i = firstRow * columns + j;
        if (i >= (int)tiles.size())
            break;
        auto& t = tiles[i];
        int x = margin + j % columns * cellW, y = top + j / columns * cellH;
        SetDCBrushColor(dc, i == activeIndex ? RGB(41, 96, 125)
                            : i == hover     ? RGB(53, 81, 115)
                                             : RGB(36, 40, 51));
        RoundRect(dc, x + 3, y + 3, x + cellW - 3, y + cellH - 3, 16, 16);
        if (t.hd)
            DrawIconEx(dc, x + (cellW - pixels) / 2,
                       y + viewScale(showNames ? 11 : 14), t.hd, pixels, pixels,
                       0, nullptr, DI_NORMAL);
        else if (t.image) {
            auto prev = SelectObject(src, t.image);
            StretchBlt(dc, x + (cellW - pixels) / 2,
                       y + viewScale(showNames ? 11 : 14), pixels, pixels, src,
                       0, 0, t.side, t.side, SRCCOPY);
            SelectObject(src, prev);
        } else {
            RECT initial{x, y + viewScale(10), x + cellW,
                         y + viewScale(10) + pixels};
            SelectObject(dc, titleFont);
            SetTextColor(dc, RGB(166, 208, 255));
            DrawTextW(dc, t.name.c_str(), 1, &initial,
                      DT_CENTER | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
            SelectObject(dc, labelFont);
        }
        if (!showNames)
            continue;
        RECT label{x + 7, y + pixels + viewScale(17), x + cellW - 7,
                   y + cellH - 5};
        SetTextColor(dc, RGB(237, 241, 249));
        DrawTextW(dc, t.name.c_str(), -1, &label,
                  DT_CENTER | DT_NOPREFIX | DT_WORDBREAK | DT_END_ELLIPSIS |
                      DT_EDITCONTROL);
    }
    drawSystem(dc, src, r, brush);
    BitBlt(dst, 0, 0, r.right, r.bottom, dc, 0, 0, SRCCOPY);
    SelectObject(dc, old);
    DeleteObject(frame);
    DeleteDC(src);
    DeleteDC(dc);
    EndPaint(panel, &ps);
}
// Menu placement is best effort. Only newly shown native menus, from a
// matching process and near the original tray icon, are eligible.
struct Action {
    Element button;
    std::wstring name, aid;
    bool hidden = false, right = false, direct = false, unique = false,
         systemControl = false;
    POINT click{};
    HWND source = nullptr;
    RECT origin{};
    std::vector<HWND> oldMenus;
    ULONGLONG started = 0;
    bool moved = false, menuSeen = false;
    std::vector<HWND> ignored;
    HRESULT result = E_PENDING;
};
static Action action;

static std::atomic<ULONGLONG> issued{0};

static bool isSteam(const std::wstring& label) {
    return normalized(label) == L"steam";
}
static bool matchesProcess(const std::wstring& label,
                           const std::wstring& program) {
    auto key = normalized(program);
    auto text = normalized(label.substr(0, label.find(L" - ")));
    return key.size() >= 3 && key != L"explorer" && key != L"svchost" &&
           key != L"windhawk" &&
           (text == key || text == L"google" + key ||
            text == L"microsoft" + key ||
            (key == L"steamwebhelper" && isSteam(label)));
}
static bool fromClickedApp(HWND menu) {
    DWORD pid = 0;
    GetWindowThreadProcessId(menu, &pid);
    HANDLE p = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!p)
        return false;
    WCHAR path[2048];
    DWORD len = ARRAYSIZE(path);
    BOOL ok = QueryFullProcessImageNameW(p, 0, path, &len);
    CloseHandle(p);
    if (!ok)
        return false;
    std::wstring name = path;
    name = name.substr(name.find_last_of(L"\\/") + 1);
    if (name.size() < 5 || _wcsicmp(name.c_str() + name.size() - 4, L".exe"))
        return false;
    return matchesProcess(action.name, name.substr(0, name.size() - 4));
}
static bool menuDestination(RECT menu,
                            RECT origin,
                            POINT click,
                            RECT work,
                            int gap,
                            POINT& dest) {
    if (IsRectEmpty(&menu) || IsRectEmpty(&origin) || IsRectEmpty(&work))
        return false;
    RECT zone = origin, hit{};
    InflateRect(&zone, 4 * gap, 4 * gap);
    if (!IntersectRect(&hit, &zone, &menu))
        return false;
    RECT nearby = menu;
    InflateRect(&nearby, 2 * gap, 2 * gap);
    if (PtInRect(&nearby, click))
        return false;
    LONG w = menu.right - menu.left, h = menu.bottom - menu.top;
    if (w > work.right - work.left || h > work.bottom - work.top)
        return false;
    LONG x = click.x + gap, y = click.y - gap - h;
    if (x + w > work.right)
        x = click.x - gap - w;
    if (y < work.top)
        y = click.y + gap;
    dest = {std::clamp(x, work.left, work.right - w),
            std::clamp(y, work.top, work.bottom - h)};
    return true;
}
static void watchActionMenu() {
    auto sent = issued.load();
    if (!sent || action.moved || GetTickCount64() - sent > 1300 ||
        !IsWindowVisible(panel))
        return;
    HWND h = nullptr;
    while ((h = FindWindowExW(nullptr, h, L"#32768", nullptr))) {
        if (!IsWindowVisible(h) ||
            std::find(action.oldMenus.begin(), action.oldMenus.end(), h) !=
                action.oldMenus.end())
            continue;
        action.menuSeen = true;
        if (!alignMenus ||
            std::find(action.ignored.begin(), action.ignored.end(), h) !=
                action.ignored.end())
            continue;
        if (!fromClickedApp(h)) {
            action.ignored.push_back(h);
            continue;
        }
        RECT r;
        POINT dest;
        MONITORINFO mi{sizeof(mi)};
        if (GetWindowRect(h, &r) &&
            GetMonitorInfoW(
                MonitorFromPoint(action.click, MONITOR_DEFAULTTONEAREST),
                &mi) &&
            menuDestination(r, action.origin, action.click, mi.rcWork,
                            viewScale(8), dest)) {
            SetWindowPos(h, nullptr, dest.x, dest.y, 0, 0,
                         SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                             SWP_ASYNCWINDOWPOS);
        }
        action.moved = true;
        break;
    }
}
static Element resolveTarget(HWND host) {
    // Most UIA elements survive closing and reopening their flyout.
    // Verify identity and a live position before falling back to enumeration.
    auto& t = action;
    if (t.button) {
        BSTR name = nullptr;
        RECT rect{}, bounds{}, hit{};
        HRESULT hr = t.button->get_CurrentName(&name);
        std::wstring current = name ? name : L"";
        SysFreeString(name);
        current = current.substr(0, current.find_first_of(L"\r\n"));
        if (SUCCEEDED(hr) && !current.empty() && current == t.name &&
            SUCCEEDED(t.button->get_CurrentBoundingRectangle(&rect)) &&
            GetWindowRect(host, &bounds) && IntersectRect(&hit, &bounds, &rect))
            return t.button;
    }
    for (int round = 0; round < (t.hidden ? 3 : 1); round++) {
        if (round)
            Sleep(16);
        List live;
        collect(host, t.hidden, live, false);
        Element match;
        int count = 0;
        for (auto& candidate : live) {
            if (candidate.aid != t.aid || candidate.name != t.name)
                continue;
            BOOL same = FALSE;
            if (t.button &&
                SUCCEEDED(automation->CompareElements(candidate.button.Get(),
                                                      t.button.Get(), &same)) &&
                same)
                return candidate.button;
            match = candidate.button;
            count++;
        }
        if (count == 1 && t.name != L"Tray icon")
            return match;
    }
    return {};
}
static HRESULT performAction(const Element& e) {
    if (abandon.load())
        return E_ABORT;
    if (action.right) {
        ComPtr<IUIAutomationElement3> menu;
        if (FAILED(e.As(&menu)) || !menu)
            return E_NOINTERFACE;
        if (abandon.load())
            return E_ABORT;
        issued.store(GetTickCount64());
        return menu->ShowContextMenu();
    }
    ComPtr<IUIAutomationInvokePattern> act;
    if (FAILED(
            e->GetCurrentPatternAs(UIA_InvokePatternId, IID_PPV_ARGS(&act))) ||
        !act)
        return E_NOINTERFACE;
    if (abandon.load())
        return E_ABORT;
    issued.store(GetTickCount64());
    return act->Invoke();
}
static bool usableCached(const Action& t) {
    if (!t.button || t.name.empty() || t.name == L"Tray icon" || !t.unique)
        return false;
    BSTR name = nullptr, id = nullptr;
    HRESULT hr = t.button->get_CurrentName(&name);
    std::wstring label = name ? name : L"";
    SysFreeString(name);
    if (FAILED(hr) || label.substr(0, label.find_first_of(L"\r\n")) != t.name)
        return false;
    hr = t.button->get_CurrentAutomationId(&id);
    std::wstring aid = id ? id : L"";
    SysFreeString(id);
    return SUCCEEDED(hr) && aid == t.aid;
}
static void executeAction() {
    auto& t = action;
    if (abandon.load()) {
        t.result = E_ABORT;
        return;
    }
    if (t.systemControl) {
        RECT live{};
        BOOL off = TRUE;
        if (!t.button || FAILED(t.button->get_CurrentIsOffscreen(&off)) ||
            off || FAILED(t.button->get_CurrentBoundingRectangle(&live)) ||
            IsRectEmpty(&live)) {
            t.result = UIA_E_ELEMENTNOTAVAILABLE;
            return;
        }
        t.result = performAction(t.button);
        if (!t.right && t.result == E_NOINTERFACE && !abandon.load()) {
            ComPtr<IUIAutomationExpandCollapsePattern> pattern;
            if (SUCCEEDED(t.button->GetCurrentPatternAs(
                    UIA_ExpandCollapsePatternId, IID_PPV_ARGS(&pattern))) &&
                pattern) {
                issued.store(GetTickCount64());
                t.result = pattern->Expand();
            }
        }
        return;
    }
    if (t.direct && t.hidden && !overflow() && usableCached(t)) {
        t.result = performAction(t.button);
        if (SUCCEEDED(t.result) || abandon.load())
            return;
        // A provider which doesn't expose hidden controls can be retried
        // through the normal popup. Never replay a timeout or ambiguous
        // failure.
        if (t.result != UIA_E_ELEMENTNOTAVAILABLE &&
            t.result != UIA_E_ELEMENTNOTENABLED && t.result != E_NOINTERFACE &&
            t.result != UIA_E_NOTSUPPORTED &&
            t.result != UIA_E_INVALIDOPERATION && t.result != E_NOTIMPL)
            return;
    }
    if (abandon.load()) {
        t.result = E_ABORT;
        return;
    }
    bool owned = false;
    HWND host =
        t.hidden ? expand(owned) : FindWindowW(L"Shell_TrayWnd", nullptr);
    Element e;
    if (host && !abandon.load())
        e = resolveTarget(host);
    if (!e || abandon.load()) {
        collapse(host, owned);
        t.result = abandon.load() ? E_ABORT : UIA_E_ELEMENTNOTAVAILABLE;
        return;
    }
    t.source = owned ? host : nullptr;
    t.result = performAction(e);
    if (FAILED(t.result)) {
        collapse(host, owned);
        t.source = nullptr;
    }
}
static DWORD WINAPI sendAction(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED))) {
        action.result = E_FAIL;
        return 1;
    }
    executeAction();
    CoUninitialize();
    return 0;
}
static void activate(int i, bool right) {
    if (i < 0 || busy || dispatchThread)
        return;
    int sys = i - (int)tiles.size();
    if (sys >= 0 &&
        (!showSystem || !footer || sys >= (int)systemRow.controls.size()))
        return;
    auto& t = sys >= 0 ? systemRow.controls[sys] : tiles[i];
    cancelled = false;
    issued = 0;
    action = Action{};
    action.button = t.button;
    action.name = t.name;
    action.aid = t.aid;
    action.systemControl = sys >= 0;
    action.hidden = t.hidden;
    action.right = right;
    GetCursorPos(&action.click);
    action.started = GetTickCount64();
    action.origin = t.bounds;
    action.direct = directMode;
    action.unique =
        std::count_if(tiles.begin(), tiles.end(), [&](const Tile& item) {
            return item.hidden == t.hidden && item.aid == t.aid &&
                   item.name == t.name;
        }) == 1;
    HWND m = nullptr;
    while ((m = FindWindowExW(nullptr, m, L"#32768", nullptr)))
        if (IsWindowVisible(m))
            action.oldMenus.push_back(m);
    abandon = false;
    menuGuard = right || isSteam(t.name);
    activeIndex = i;
    InvalidateRect(panel, nullptr, FALSE);
    UpdateWindow(panel);
    dispatchThread = CreateThread(nullptr, 0, sendAction, nullptr, 0, nullptr);
    if (!dispatchThread) {
        activeIndex = -1;
        menuGuard = false;
        MessageBeep(MB_ICONINFORMATION);
    }
}
static bool keepGrid(bool right, const std::wstring& name, bool menu) {
    return right || isSteam(name) || menu;
}
static void finishAction() {
    if (activeIndex < 0)
        return;
    if (!cancelled && !action.systemControl)
        watchActionMenu();
    if (dispatchThread) {
        if (WaitForSingleObject(dispatchThread, 0) != WAIT_OBJECT_0)
            return;
        CloseHandle(dispatchThread);
        dispatchThread = nullptr;
        action.button.Reset();
        if (action.source)
            ownedPopup = action.source;
        if (cancelled) {
            releasePopup();
            activeIndex = -1;
            InvalidateRect(panel, nullptr, FALSE);
            return;
        }
        Wh_Log(L"Tray action returned in %llu ms, result %08X",
               GetTickCount64() - action.started, action.result);
        if (FAILED(action.result)) {
            if (action.systemControl)
                nextSystemRead = 0;
            else if (action.result == UIA_E_ELEMENTNOTAVAILABLE)
                dirty = true;
            activeIndex = -1;
            menuGuard = false;
            MessageBeep(MB_ICONINFORMATION);
            InvalidateRect(panel, nullptr, FALSE);
            return;
        }
    }
    if (cancelled || !IsWindowVisible(panel)) {
        activeIndex = -1;
        return;
    }
    if (action.systemControl && !action.right) {
        clearPanel(false);
        return;
    }
    if (popupMenuVisible())
        action.menuSeen = true;
    if (action.menuSeen)
        menuGuard = true;
    auto elapsed = GetTickCount64() - issued.load();
    bool retain = keepGrid(action.right, action.name, action.menuSeen);
    if (!retain && elapsed < 400)
        return;
    if (!retain) {
        clearPanel(false);
    } else if (elapsed < 1300)
        return;
    activeIndex = -1;
    InvalidateRect(panel, nullptr, FALSE);
}

static bool onAppMenu(POINT pt) {
    HWND h = GetAncestor(WindowFromPoint(pt), GA_ROOT);
    if (!h || h == panel)
        return false;
    WCHAR cls[128]{};
    GetClassNameW(h, cls, ARRAYSIZE(cls));
    if (!wcscmp(cls, L"#32768"))
        return true;
    if (!menuGuard || !(GetWindowLongPtrW(h, GWL_STYLE) & WS_POPUP))
        return false;
    if (GetWindowLongPtrW(h, GWL_STYLE) & WS_CAPTION)
        return false;
    return fromClickedApp(h);
}
static void dismissContext(bool focus) {
    menuGuard = false;
    armedUp = 0;
    cancelled = true;
    abandon = true;
    if (!dispatchThread)
        activeIndex = -1;
    // A real activation request on our own window lets an app's custom
    // context menu lose focus without synthesizing keystrokes or clicks.
    if (focus && IsWindowVisible(panel))
        SetForegroundWindow(panel);
    releasePopup();
    InvalidateRect(panel, nullptr, FALSE);
}
static void processDismissal() {
    bool pressed = down(VK_LBUTTON) || down(VK_RBUTTON) || down(VK_MBUTTON);
    bool esc = down(VK_ESCAPE);
    bool click = pressed && !pressedBefore, key = esc && !escBefore;
    if (!pressed)
        swallowPress = false;
    pressedBefore = pressed;
    escBefore = esc;
    if (!IsWindowVisible(panel) || (!click && !key))
        return;
    POINT pt;
    GetCursorPos(&pt);
    RECT r;
    GetWindowRect(panel, &r);
    TrayHit hit = onAppMenu(pt)      ? TrayHit::Menu
                  : overTrigger(pt)  ? TrayHit::Trigger
                  : PtInRect(&r, pt) ? TrayHit::Grid
                                     : TrayHit::Outside;
    auto what = decideDismiss(hit, menuGuard, key);
    if (what == Dismiss::Everything)
        clearPanel(false);
    else if (what == Dismiss::MenuOnly) {
        dismissContext(!key);
        if (click)
            swallowPress = true;
    }
}

static LRESULT CALLBACK windowProc(HWND h, UINT msg, WPARAM w, LPARAM l) {
    POINT p{(short)LOWORD(l), (short)HIWORD(l)};
    switch (msg) {
        case WM_MOUSEACTIVATE:
            return menuGuard ? MA_ACTIVATE : MA_NOACTIVATE;
        case WM_LBUTTONDOWN:
        case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN:
            armedUp = 0;
            if (menuGuard || swallowPress) {
                if (menuGuard)
                    dismissContext(true);
                swallowPress = false;
                return 0;
            }
            if (msg != WM_MBUTTONDOWN)
                armedUp = msg == WM_LBUTTONDOWN ? WM_LBUTTONUP : WM_RBUTTONUP;
            return 0;
        case WM_CANCELMODE:
        case WM_CAPTURECHANGED:
            armedUp = 0;
            return 0;
        case WM_PAINT:
            paint();
            return 0;
        case WM_ERASEBKGND:
            return 1;
        case WM_MOUSEWHEEL:
            firstRow = std::clamp(
                firstRow + (GET_WHEEL_DELTA_WPARAM(w) > 0 ? -1 : 1), 0,
                std::max(0,
                         ((int)tiles.size() + columns - 1) / columns - rows));
            hover = -1;
            InvalidateRect(h, nullptr, FALSE);
            return 0;
        case WM_MOUSEMOVE:
            if (hover != indexAt(p)) {
                hover = indexAt(p);
                InvalidateRect(h, nullptr, FALSE);
            }
            return 0;
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
            if (msg != armedUp || menuGuard) {
                if (menuGuard)
                    dismissContext(true);
                armedUp = 0;
                swallowPress = false;
                return 0;
            }
            armedUp = 0;
            if (!busy && PtInRect(&refreshBox, p)) {
                if (msg == WM_RBUTTONUP)
                    return 0;
                if (!worker)
                    rescan();
                else
                    dirty = true;
                return 0;
            }
            activate(indexAt(p), msg == WM_RBUTTONUP);
            return 0;
        case WM_CLOSE:
            clearPanel(true);
            return 0;
    }
    return DefWindowProcW(h, msg, w, l);
}
struct TrayChord {
    bool armed = false, cancel = false;
    bool step(bool ctrl, bool win, bool other) {
        if (!ctrl && !win) {
            bool fire = armed && !cancel && !other;
            armed = cancel = false;
            return fire;
        }
        if (ctrl && win)
            armed = true;
        if (other)
            cancel = true;
        return false;
    }
};
static DWORD WINAPI launch(LPVOID) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    if (FAILED(CoInitializeEx(nullptr, COINIT_MULTITHREADED)))
        return 1;
    if (FAILED(CoCreateInstance(__uuidof(CUIAutomation), nullptr,
                                CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&automation)))) {
        CoUninitialize();
        return 1;
    }
    WNDCLASSW wc{};
    wc.lpfnWndProc = windowProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"WHItsNotASystemTrayPanel";
    RegisterClassW(&wc);
    panel =
        CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TOPMOST,
                        wc.lpszClassName, L"It's not  a System Tray", WS_POPUP,
                        0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
    if (!panel) {
        automation.Reset();
        CoUninitialize();
        return 1;
    }
    DWORD corner = 2;
    DwmSetWindowAttribute(panel, 33, &corner, sizeof(corner));
    WNDCLASSW trigger{};
    trigger.hInstance = wc.hInstance;
    trigger.lpfnWndProc = buttonProc;
    trigger.lpszClassName = buttonClass;
    trigger.hCursor = LoadCursor(nullptr, IDC_HAND);
    RegisterClassW(&trigger);
    TrayChord chord;
    reload = true;
    dpi = GetDpiForWindow(FindWindowW(L"Shell_TrayWnd", nullptr));
    if (!dpi)
        dpi = 96;
    worker = CreateThread(nullptr, 0, warmChevron, nullptr, 0, nullptr);
    warmup = busy = worker != nullptr;
    while (WaitForSingleObject(g_stopEvent, 0) == WAIT_TIMEOUT) {
        finishAction();
        finishWork();
        if (reload.exchange(false)) {
            dirty = true;
            if (IsWindowVisible(panel))
                clearPanel(true);
            showSystem = Wh_GetIntSetting(L"showSystem") != 0;
            systemRow.reset();
            configureKeys();
            loadButtons();
            chord = {};
        }
        updateButtons();
        updateSystem();
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_HOTKEY && msg.wParam == 23) {
                chord.cancel = true;
                keyboardToggle();
            } else
                DispatchMessageW(&msg);
        }
        bool ctrl = down(VK_CONTROL), win = down(VK_LWIN) || down(VK_RWIN);
        if (chordEnabled) {
            bool other = false;
            if (ctrl || win || chord.armed) {
                for (int k = 1; k < 255; k++) {
                    if (k == VK_CONTROL || k == VK_LCONTROL ||
                        k == VK_RCONTROL || k == VK_LWIN || k == VK_RWIN)
                        continue;
                    if (down(k)) {
                        other = true;
                        break;
                    }
                }
            }
            if (chord.step(ctrl, win, other))
                keyboardToggle();
        }
        processDismissal();
        MsgWaitForMultipleObjects(
            1, &g_stopEvent, FALSE,
            IsWindowVisible(panel) ? 8 : (ctrl || win ? 15 : 32), QS_ALLINPUT);
    }
    UnregisterHotKey(panel, 23);
    clearPanel(true);
    if (worker) {
        WaitForSingleObject(worker, INFINITE);
        CloseHandle(worker);
    }
    if (dispatchThread) {
        WaitForSingleObject(dispatchThread, INFINITE);
        CloseHandle(dispatchThread);
    }
    if (dispatchThread && action.source)
        ownedPopup = action.source;
    dispatchThread = nullptr;
    busy = false;
    releasePopup();
    action.button.Reset();
    if (tracker) {
        WaitForSingleObject(tracker, INFINITE);
        CloseHandle(tracker);
    }
    destroyButtons();
    UnregisterClassW(buttonClass, wc.hInstance);
    if (gdip)
        Gdiplus::GdiplusShutdown(gdip);
    if (systemWorker) {
        WaitForSingleObject(systemWorker, INFINITE);
        CloseHandle(systemWorker);
    }
    scanChevron.Reset();
    systemRow.reset();
    nextSystem.reset();
    dispose(pending);
    dispose(tiles);
    arrow.Reset();
    DestroyWindow(panel);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);
    automation.Reset();
    CoUninitialize();
    return 0;
}
BOOL WhTool_ModInit() {
    auto name = LoadSystemChevronName();
    if (IsKnownChevronName(name))
        g_systemChevronName = name;
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stopEvent)
        return FALSE;
    g_thread = CreateThread(nullptr, 0, launch, nullptr, 0, nullptr);
    return g_thread != nullptr;
}
void WhTool_ModSettingsChanged() {
    reload = true;
}
void WhTool_ModUninit() {
    SetEvent(g_stopEvent);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    CloseHandle(g_stopEvent);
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

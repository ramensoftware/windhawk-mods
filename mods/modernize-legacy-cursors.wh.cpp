// ==WindhawkMod==
// @id              modernize-legacy-cursors
// @name            Modernize Legacy Cursors
// @description     Use your pointer scheme for legacy cursors such as OLE drag, supports custom mappings
// @version         1.0.0
// @author          alkali210
// @github          https://github.com/alkali210
// @include         *
// @compilerOptions -lgdi32
// ==/WindhawkMod==

// clang-format off
// ==WindhawkModReadme==
/*
# Modernize Legacy Cursors

Use your Windows pointer scheme for classic drag-and-drop cursors and other
cursor resources you choose. No system files or pointer settings are modified.

Future versions may include built-in replacements for cursors from other Windows system DLLs.

## Screenshot

![drag-actions](https://raw.githubusercontent.com/alkali210/my-windhawk-mods/main/modernize-legacy-cursors/screenshots/drag-actions.png)

## Drag and drop

Start a drag in an application that uses the default OLE cursors. Move shows
a right arrow, copy a plus sign and link a diagonal arrow. Disallowed drops
use Unavailable. Turn off action badges for a plain arrow or to preserve
animation. Badges use a static frame and are omitted for pointers with
inverted pixels. Disable an action to keep its original feedback.
These settings only affect what the pointer looks like.

## Custom cursor mappings

1. Enable Windhawk debug logging for this mod in the source application.
   Trigger the cursor and find its module and resource ID in the log.
   If the ID is zero, use the resource name instead. Logs may contain local paths.
2. Add a row under **Custom cursor mappings**. Enter the module file name
   or full path, the decimal group ID (1 to 65535) or name, and a replacement.
3. Save settings and trigger the cursor again. You can turn off debug logging.

For example, set **Module** to `ole32.dll`, **Cursor resource** to `3` and
**Replacement** to **Normal Select** to hide just the white copy badge.
Choose **Keep original** to restore the legacy cursor for that resource.

Matches ignore case. The first matching row wins, even if the corresponding
built-in action is disabled. Custom replacements never add badges. Blank rows
are ignored. Rules apply to all included processes. Use a full module path
to distinguish files with the same name.

Resource IDs can vary by Windows version. The mod only handles cursors passed
to SetCursor with identifiable resources. Custom drag images, software-rendered
pointers and cursors created at runtime may remain unchanged.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- showBadges: true
  $name: Show action badges for move, copy and link
- replaceNoDrop: true
  $name: Disallowed drop → Unavailable
- replaceMove: true
  $name: Move → Normal Select
- replaceCopy: true
  $name: Copy → Normal Select
- replaceLink: true
  $name: Create link → Normal Select
- customMappings:
    - - module: ""
        $name: Module
        $description: File name or full path as shown in the Windhawk log.
      - resource: ""
        $name: Cursor resource
        $description: Decimal group ID or resource name.
      - replacement: arrow
        $name: Replacement
        $options:
          - original: Keep original
          - arrow: Normal Select
          - help: Help Select
          - appStarting: Working in Background
          - wait: Busy
          - cross: Precision Select
          - ibeam: Text Select
          - pen: Handwriting
          - unavailable: Unavailable
          - sizeNS: Vertical Resize
          - sizeWE: Horizontal Resize
          - sizeNWSE: Diagonal Resize 1
          - sizeNESW: Diagonal Resize 2
          - move: Move
          - upArrow: Alternate Select
          - hand: Link Select
          - pin: Location Select
          - person: Person Select
  $name: Custom cursor mappings
  $description: The first matching rule overrides the built-in actions. Leave unused rows blank.
*/
// ==/WindhawkModSettings==
// clang-format on

#include <windows.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cwchar>
#include <iterator>
#include <string>
#include <vector>

namespace {
enum Option : unsigned { NoDrop = 1, Move = 2, Copy = 4, Link = 8, Badges = 16 };

struct Target {
    PCWSTR key;
    PCWSTR cursor;
};

const Target targets[] = {{L"original", nullptr},
                          {L"arrow", IDC_ARROW},
                          {L"help", IDC_HELP},
                          {L"appStarting", IDC_APPSTARTING},
                          {L"wait", IDC_WAIT},
                          {L"cross", IDC_CROSS},
                          {L"ibeam", IDC_IBEAM},
                          {L"pen", MAKEINTRESOURCEW(32631)},
                          {L"unavailable", IDC_NO},
                          {L"sizeNS", IDC_SIZENS},
                          {L"sizeWE", IDC_SIZEWE},
                          {L"sizeNWSE", IDC_SIZENWSE},
                          {L"sizeNESW", IDC_SIZENESW},
                          {L"move", IDC_SIZEALL},
                          {L"upArrow", IDC_UPARROW},
                          {L"hand", IDC_HAND},
                          {L"pin", MAKEINTRESOURCEW(32671)},
                          {L"person", MAKEINTRESOURCEW(32672)}};

struct Rule {
    std::wstring module;
    std::wstring name;
    WORD id{};
    PCWSTR target{};
};

struct Settings {
    unsigned options{};
    std::vector<Rule> rules;
};

Settings g_settings;
SRWLOCK g_settingsLock = SRWLOCK_INIT;
std::atomic<unsigned> g_generation{};
decltype(&SetCursor) g_setCursor;

std::wstring ReadField(int index, PCWSTR field) {
    std::wstring text = WindhawkUtils::StringSetting::make(
        L"customMappings[%d].%ls", index, field).get();
    const auto first = text.find_first_not_of(L" \t\r\n");
    if (first == std::wstring::npos)
        return {};
    return text.substr(first, text.find_last_not_of(L" \t\r\n") - first + 1);
}

bool ParseResource(Rule& rule, const std::wstring& text) {
    if (text.empty())
        return false;
    if (text.front() != L'#' &&
        text.find_first_not_of(L"0123456789") != std::wstring::npos) {
        rule.name = text;
        return true;
    }
    unsigned id = 0;
    for (size_t i = text.front() == L'#' ? 1 : 0; i < text.size(); ++i) {
        wchar_t ch = text[i];
        if (ch < L'0' || ch > L'9')
            return false;
        id = id * 10 + (ch - L'0');
        if (id > 65535)
            return false;
    }
    rule.id = static_cast<WORD>(id);
    return id != 0;
}

void LoadSettings() {
    Settings next;
    if (Wh_GetIntSetting(L"showBadges"))
        next.options |= Badges;
    if (Wh_GetIntSetting(L"replaceNoDrop"))
        next.options |= NoDrop;
    if (Wh_GetIntSetting(L"replaceMove"))
        next.options |= Move;
    if (Wh_GetIntSetting(L"replaceCopy"))
        next.options |= Copy;
    if (Wh_GetIntSetting(L"replaceLink"))
        next.options |= Link;

    for (int i = 0;; ++i) {
        // The dropdown distinguishes blank rows from the end of the array.
        auto replacement = ReadField(i, L"replacement");
        Rule rule;
        rule.module = ReadField(i, L"module");
        auto resource = ReadField(i, L"resource");
        if (rule.module.empty() && resource.empty()) {
            if (replacement.empty())
                break;
            continue;
        }
        const auto target =
            std::find_if(std::begin(targets), std::end(targets),
                         [&](const Target& t) { return replacement == t.key; });
        if (rule.module.empty() || !ParseResource(rule, resource) ||
            target == std::end(targets)) {
            Wh_Log(L"Ignoring invalid custom mapping %d", i + 1);
            continue;
        }
        rule.target = target->cursor;
        next.rules.push_back(std::move(rule));
    }
    AcquireSRWLockExclusive(&g_settingsLock);
    std::swap(g_settings, next);
    g_generation.fetch_add(1, std::memory_order_release);
    ReleaseSRWLockExclusive(&g_settingsLock);
}

struct Replacement {
    PCWSTR target{};
    unsigned badge{};
};

bool Equal(PCWSTR a, PCWSTR b) {
    return CompareStringOrdinal(a, -1, b, -1, TRUE) == CSTR_EQUAL;
}

Replacement Match(const ICONINFOEXW& info, const Settings& settings) {
    if (info.fIcon || !info.szModName[0])
        return {};
    const auto slash = wcsrchr(info.szModName, L'\\');
    const auto module = slash ? slash + 1 : info.szModName;
    for (const auto& rule : settings.rules) {
        if (rule.id != info.wResID ||
            (!rule.id && !Equal(rule.name.c_str(), info.szResName)))
            continue;
        if (Equal(rule.module.c_str(), module) ||
            Equal(rule.module.c_str(), info.szModName))
            return {rule.target, 0};
    }
    if (!Equal(module, L"ole32.dll") || info.wResID < 1 || info.wResID > 7)
        return {};
    // Group IDs 2-4 and 5-7 are the white and black variants.
    constexpr unsigned actions[] = {0, NoDrop, Move, Copy, Link, Move, Copy, Link};
    const auto action = actions[info.wResID];
    if (!(settings.options & action))
        return {};
    if (action == NoDrop)
        return {IDC_NO, 0};
    return {IDC_ARROW, settings.options & Badges ? action : 0};
}

Replacement IdentifyCursor(HCURSOR cursor) {
    // Cache only replacement IDs, never handles from the pointer scheme
    // or pointers into the settings vector. Bound reuse of recycled handles.
    struct Entry {
        HCURSOR cursor;
        ULONGLONG time;
        unsigned generation;
        Replacement replacement;
    };
    static thread_local Entry cache[16]{};
    auto& entry = cache[reinterpret_cast<UINT_PTR>(cursor) % 16];
    const auto now = GetTickCount64();
    const auto generation = g_generation.load(std::memory_order_acquire);
    if (entry.cursor == cursor && entry.generation == generation &&
        now - entry.time < 5000)
        return entry.replacement;

    ICONINFOEXW info{};
    info.cbSize = sizeof(info);
    if (!GetIconInfoExW(cursor, &info))
        return {};
    if (info.hbmMask)
        DeleteObject(info.hbmMask);
    if (info.hbmColor)
        DeleteObject(info.hbmColor);
    AcquireSRWLockShared(&g_settingsLock);
    const auto replacement = Match(info, g_settings);
    ReleaseSRWLockShared(&g_settingsLock);
    Wh_Log(L"Cursor %p module=%ls id=%u name=%ls target=%u", (void*)cursor,
           info.szModName, (unsigned)info.wResID, info.szResName,
           static_cast<unsigned>(reinterpret_cast<UINT_PTR>(replacement.target)));
    entry = {cursor, now, generation, replacement};
    return replacement;
}

// A 16-unit rounded tile, sampled at 4x4 subpixels per destination pixel.
// A straight arrow means move, a bent arrow means shortcut.
static bool Glyph(unsigned action, double x, double y) {
    if (action == Copy)
        return (fabs(x) <= 1 && fabs(y) <= 4.5) || (fabs(y) <= 1 && fabs(x) <= 4.5);
    if (action == Move)
        return (x >= -4.8 && x <= 3.5 && fabs(y) <= 1) ||
               (fabs(y) <= 4.5 && fabs(x + fabs(y) - 3.7) <= 1.35);
    return (x >= -1 && x <= 4.5 && y >= -4.5 && y <= -2.5) ||
           (x >= 2.5 && x <= 4.5 && y >= -4.5 && y <= 1) ||
           (x >= -3.5 && x <= 3.5 && fabs(x + y) <= 1.4) ||
           (x >= -4.5 && x <= -2.5 && y >= 3 && y <= 5);
}

static void PaintBadge(DWORD* pixels,
                       int stride,
                       int left,
                       int top,
                       int size,
                       unsigned action) {
    for (int j = 0; j < size; ++j) {
        for (int i = 0; i < size; ++i) {
            unsigned ink = 0, covered = 0;
            for (int sy = 0; sy < 4; ++sy) {
                for (int sx = 0; sx < 4; ++sx) {
                    double x = (4 * i + sx + 0.5) * 4 / size - 8;
                    double y = (4 * j + sy + 0.5) * 4 / size - 8;
                    double dx = (std::max)(fabs(x) - 4.5, 0.);
                    double dy = (std::max)(fabs(y) - 4.5, 0.);
                    double d2 = dx * dx + dy * dy;
                    if (d2 > 3.5 * 3.5)
                        continue;
                    ++covered;
                    ink += d2 > 2.3 * 2.3 || Glyph(action, x, y);
                }
            }
            DWORD& p = pixels[(top + j) * stride + left + i];
            unsigned gray = 255 * covered - 230 * ink;
            DWORD result = 0;
            for (int shift : {0, 8, 16, 24}) {
                unsigned v = shift == 24 ? 255 * covered : gray;
                v += ((p >> shift) & 255) * (16 - covered);
                result |= ((v + 8) / 16) << shift;
            }
            p = result;
        }
    }
}

struct ArrowImage {
    ICONINFO info{};
    HDC dc{};
    HBITMAP dib{};
    HGDIOBJ previous{};
    DWORD* pixels{};
    int w{}, h{}, left{}, top{}, size{};
    ULONGLONG hash{};

    ~ArrowImage() {
        if (previous)
            SelectObject(dc, previous);
        if (dc)
            DeleteDC(dc);
        if (dib)
            DeleteObject(dib);
        if (info.hbmColor)
            DeleteObject(info.hbmColor);
        if (info.hbmMask)
            DeleteObject(info.hbmMask);
    }

    bool Read(HCURSOR arrow) {
        BITMAP bm{};
        if (!GetIconInfo(arrow, &info) || !GetObjectW(info.hbmMask, sizeof(bm), &bm))
            return false;
        w = bm.bmWidth;
        h = bm.bmHeight / (info.hbmColor ? 1 : 2);
        if (w < 16 || h < 16 || w > 512 || h > 512)
            return false;

        // Draw over black and white to recover premultiplied BGRA, including
        // legacy monochrome cursors whose source bitmaps have no alpha.
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -2 * h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        dc = CreateCompatibleDC(nullptr);
        if (!dc)
            return false;
        dib = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&pixels, nullptr, 0);
        if (!dib || !(previous = SelectObject(dc, dib)))
            return false;
        int n = w * h;
        std::fill_n(pixels, n, 0u);
        std::fill_n(pixels + n, n, 0xffffffu);
        if (!DrawIconEx(dc, 0, 0, arrow, w, h, 0, nullptr, DI_NORMAL) ||
            !DrawIconEx(dc, 0, h, arrow, w, h, 0, nullptr, DI_NORMAL))
            return false;
        GdiFlush();
        int right = 0, bottom = 0;
        hash = (ULONGLONG(w) << 48) | (ULONGLONG(h) << 32) | (info.xHotspot << 16) |
               info.yHotspot;
        for (int i = 0; i < n; ++i) {
            int delta = int(pixels[i + n] & 255) - int(pixels[i] & 255);
            if (delta < 0)
                return false;  // Inverted pixels require the original mask.
            DWORD alpha = 255 - delta;
            pixels[i] = (pixels[i] & 0xffffff) | (alpha << 24);
            hash = (hash ^ pixels[i]) * 1099511628211ULL;
            if (alpha >= 128) {
                right = (std::max)(right, i % w + 1);
                bottom = (std::max)(bottom, i / w + 1);
            }
        }
        if (!right)
            return false;
        size = (std::max)(10, ((std::min)(w, h) * 12 + 16) / 32);
        left = std::clamp(right - size / 3, 0, w - size);
        top = std::clamp(bottom - size / 2, 0, h - size);
        return true;
    }

    HCURSOR Create(unsigned action) {
        PaintBadge(pixels, w, left, top, size, action);
        BITMAPINFO bi{};
        bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        bi.bmiHeader.biWidth = w;
        bi.bmiHeader.biHeight = -h;
        bi.bmiHeader.biPlanes = 1;
        bi.bmiHeader.biBitCount = 32;
        void* bits;
        ICONINFO ci{FALSE, info.xHotspot, info.yHotspot,
                    CreateBitmap(w, h, 1, 1, nullptr),
                    CreateDIBSection(dc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0)};
        HCURSOR cursor = nullptr;
        if (ci.hbmColor && ci.hbmMask) {
            // CreateIconIndirect expects straight alpha and premultiplies on import.
            for (int i = 0; i < w * h; ++i) {
                DWORD alpha = pixels[i] >> 24;
                DWORD color = alpha << 24;
                if (alpha) {
                    for (int shift : {0, 8, 16}) {
                        DWORD v = (pixels[i] >> shift) & 255;
                        color |= ((v * 255 + alpha - 1) / alpha) << shift;
                    }
                }
                static_cast<DWORD*>(bits)[i] = color;
            }
            cursor = CreateIconIndirect(&ci);
        }
        if (ci.hbmColor)
            DeleteObject(ci.hbmColor);
        if (ci.hbmMask)
            DeleteObject(ci.hbmMask);
        return cursor;
    }
};

// Never evict a cursor that another UI thread might still be using.
// The system may update IDC_ARROW in place when the pointer scheme changes.
struct BadgeEntry {
    unsigned action;
    HCURSOR cursor;
    ULONGLONG hash;
};
struct RecentBadge {
    HCURSOR arrow, result;
    ULONGLONG checked;
};
SRWLOCK g_lock = SRWLOCK_INIT;
BadgeEntry g_badges[24]{};
RecentBadge g_recent[3]{};

HCURSOR Badged(HCURSOR arrow, unsigned action) {
    AcquireSRWLockExclusive(&g_lock);
    // Cache failures as well as successes. Inverted schemes, for example,
    // should not trigger two bitmap renders on every mouse movement.
    auto& recent = g_recent[action == Move ? 0 : action == Copy ? 1 : 2];
    const auto now = GetTickCount64();
    if (recent.arrow == arrow && now - recent.checked < 2000) {
        auto result = recent.result;
        ReleaseSRWLockExclusive(&g_lock);
        return result;
    }

    HCURSOR result = nullptr;
    bool reportFull = false;
    ArrowImage image;
    if (image.Read(arrow) && (image.info.xHotspot < DWORD(image.left) ||
                              image.info.yHotspot < DWORD(image.top))) {
        for (auto& e : g_badges) {
            if (!e.cursor) {
                if ((result = image.Create(action))) {
                    e = {action, result, image.hash};
                    reportFull = &e == &g_badges[std::size(g_badges) - 1];
                }
                break;
            }
            if (e.action == action && e.hash == image.hash) {
                result = e.cursor;
                break;
            }
        }
    }
    if (!result)
        result = arrow;
    recent = {arrow, result, now};
    ReleaseSRWLockExclusive(&g_lock);
    if (reportFull)
        Wh_Log(L"Badge cache full. New pointer styles will use plain arrows until reload.");
    return result;
}

HCURSOR WINAPI SetCursorHook(HCURSOR cursor) {
    const DWORD error = GetLastError();
    static thread_local bool resolving;
    if (cursor && !resolving) {
        resolving = true;
        const auto match = IdentifyCursor(cursor);
        if (match.target) {
            if (auto replacement = LoadCursorW(nullptr, match.target)) {
                cursor = match.badge ? Badged(replacement, match.badge) : replacement;
            }
        }
        resolving = false;
    }
    SetLastError(error);
    return g_setCursor(cursor);
}
}  // namespace

BOOL Wh_ModInit() {
    LoadSettings();
    return WindhawkUtils::SetFunctionHook(SetCursor, SetCursorHook, &g_setCursor);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
}

void Wh_ModUninit() {
    AcquireSRWLockExclusive(&g_lock);
    for (auto& recent : g_recent)
        recent = {};
    for (auto& e : g_badges) {
        if (e.cursor)
            DestroyCursor(e.cursor);
        e = {};
    }
    ReleaseSRWLockExclusive(&g_lock);
}

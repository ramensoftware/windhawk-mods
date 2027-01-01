// ==WindhawkMod==
// @id              windhawk-quick-file-name
// @name            Quick File Name
// @description     Adds a split-button filename generator with customizable presets, visual block editor, and optional auto-renaming to the "Save As" dialog
// @version         1.0.0
// @author          Wapply
// @github          https://github.com/Wapply
// @include         zen.exe
// @include         firefox.exe
// @include         chrome.exe
// @include         msedge.exe
// @include         brave.exe
// @compilerOptions -lole32 -luuid -lcomctl32 -lmsimg32 -ldwmapi -luxtheme -lgdi32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Quick File Name

Adds a native split button with a dice icon and preset dropdown arrow right next to the **Save** button in the Windows "Save As" dialog, preserving the original file extension.

![Quick File Name demo](https://raw.githubusercontent.com/Wapply/windhawk-quick-file-name/0852984833415c502b8368077f0f69f1587e6a5e/test.gif)

## Supported Programs
By default, this mod applies to the following browsers:
- Zen Browser (`zen.exe`)
- Mozilla Firefox (`firefox.exe`)
- Google Chrome (`chrome.exe`)
- Microsoft Edge (`msedge.exe`)
- Brave (`brave.exe`)

To enable it in other applications (such as Opera, Vivaldi, LibreWolf, Notepad, etc.), add their executable names to the **Custom process inclusion list** in the mod's **Advanced** tab in Windhawk.

## Features
- **Split button next to Save:** Click the dice icon to generate a filename with the active preset, or click the dropdown arrow to switch presets or open the visual **Preset Editor**.
- **Visual horizontal block builder:** Click **Edit Presets...** in the dropdown menu to stack compact horizontal blocks (`YYYY`, `MM`, `DD`, `ss`, `ID:6`, `Orig`, separators, etc.), drag them to reorder, resize random blocks from the **Length** row (or with the mouse wheel), and preview the result live.
- **Customizable button width:** Adjust the width of the random split button directly from Settings.
- **Automatic mode:** Enable **Auto ID** in Settings to automatically rename files using the active preset as soon as the "Save As" dialog opens.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- autoMode: false
  $name: Auto ID
  $description: Automatically generate a filename using the active preset as soon as the "Save As" dialog opens
- buttonWidth: 72
  $name: Button width (px)
  $description: Total width of the random split button in pixels at 100% scaling (0 = compact)
- allowedSymbols: "-_!@#$%&()+=[];,"
  $name: Allowed Symbols
  $description: Symbols used by the Sym block (invalid Windows filename characters are ignored)
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <objbase.h>
#include <shobjidl.h>
#include <uxtheme.h>
#include <wchar.h>

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <ctime>
#include <mutex>
#include <random>
#include <string>
#include <vector>

namespace {

constexpr UINT kCtrlIdGenerate = 0x7A10;
constexpr UINT kMenuIdPresetBase = 0x7B00;
constexpr UINT kMenuIdEditPresets = 0x7BF0;
constexpr UINT_PTR kParentSubclassId = 0x7A20;
constexpr UINT_PTR kSaveBtnSubclassId = 0x7A21;
constexpr DWORD kDwmwaUseImmersiveDarkMode = 20;

constexpr wchar_t kEditorClassName[] = L"Windhawk_QFN_PresetEditor";
constexpr wchar_t kBlockStripClassName[] = L"Windhawk_QFN_BlockStrip";
constexpr wchar_t kActivePresetStorageKey[] = L"activePresetIndex";

constexpr UINT WM_APP_BLOCKS_CHANGED = WM_APP + 1;
constexpr UINT WM_APP_SELECTION_CHANGED = WM_APP + 2;

enum EditorCtrlId : int {
    kEdPresetCombo = 1001,
    kEdPresetName = 1002,
    kEdPresetNew = 1003,
    kEdPresetDel = 1004,
    kEdPreviewText = 1005,
    kEdPreviewRoll = 1006,
    kEdBlockStrip = 1007,
    kEdLenDec = 1008,
    kEdLenEdit = 1009,
    kEdLenInc = 1010,
    kEdClearBlocks = 1011,
    kEdCustomText = 1012,
    kEdAddCustomText = 1013,
    kEdSepDash = 1014,
    kEdSepUnderscore = 1015,
    kEdSepSpace = 1016,
    kEdSepDot = 1017,
    kEdReset = 1018,
    kEdCancel = 1019,
    kEdSave = 1020,
    kEdAddTokenBase = 1100,
    kEdLenQuickBase = 1200
};

constexpr int kQuickLengths[] = {2, 4, 6, 8, 12, 16};

enum class BlockCategory {
    Random,
    Date,
    Time,
    File,
    Text
};

struct BlockDef {
    const wchar_t* type;
    const wchar_t* token;
    const wchar_t* shortLabel;
    BlockCategory category;
    int defaultCount;
};

constexpr BlockDef kBlockDefs[] = {
    {L"alnum_upper", L"ID",     L"ID",    BlockCategory::Random, 6},
    {L"upper",       L"UPPER",  L"A-Z",   BlockCategory::Random, 4},
    {L"lower",       L"LOWER",  L"a-z",   BlockCategory::Random, 4},
    {L"letter",      L"LETTER", L"A-z",   BlockCategory::Random, 4},
    {L"number",      L"NUM",    L"0-9",   BlockCategory::Random, 4},
    {L"alnum",       L"ALNUM",  L"Alnum", BlockCategory::Random, 6},
    {L"hex_upper",   L"HEX",    L"Hex",   BlockCategory::Random, 6},
    {L"symbol",      L"SYM",    L"Sym",   BlockCategory::Random, 2},
    {L"year4",       L"YYYY",   L"YYYY",  BlockCategory::Date,   0},
    {L"year2",       L"YY",     L"YY",    BlockCategory::Date,   0},
    {L"month",       L"MM",     L"MM",    BlockCategory::Date,   0},
    {L"day",         L"DD",     L"DD",    BlockCategory::Date,   0},
    {L"hour24",      L"HH",     L"HH",    BlockCategory::Time,   0},
    {L"hour12",      L"hh",     L"hh",    BlockCategory::Time,   0},
    {L"ampm",        L"AMPM",   L"AM/PM", BlockCategory::Time,   0},
    {L"minute",      L"mm",     L"mm",    BlockCategory::Time,   0},
    {L"second",      L"ss",     L"ss",    BlockCategory::Time,   0},
    {L"ms",          L"ms",     L"ms",    BlockCategory::Time,   0},
    {L"timestamp",   L"TS",     L"Unix",  BlockCategory::Time,   0},
    {L"original",    L"ORIG",   L"Orig",  BlockCategory::File,   0},
};

struct FormatBlock {
    std::wstring type;
    std::wstring value;
};

struct NamePreset {
    std::wstring name;
    std::vector<FormatBlock> blocks;
};

UINT g_cleanupMsg = 0;
UINT g_updateLayoutMsg = 0;

std::mutex g_settingsMutex;
std::vector<NamePreset> g_presets;
std::wstring g_allowedSymbols = L"-_!@#$%&()+=[];,";
std::atomic<bool> g_autoMode{false};
std::atomic<int> g_buttonWidth{72};
std::atomic<int> g_activePresetIndex{0};

std::mutex g_dialogsMutex;
std::vector<HWND> g_activeDialogs;
std::vector<HWND> g_activeEditors;
std::atomic<int> g_dropdownDepth{0};
std::atomic<bool> g_uninitializing{false};

struct DialogState {
    IFileDialog* pfd = nullptr;
    DWORD adviseCookie = 0;
    HWND hwndParent = nullptr;
    HWND hwndSave = nullptr;
    HWND hwndDiceBtn = nullptr;
    HWND hwndTooltip = nullptr;
    std::wstring originalStem;
};

HINSTANCE GetCurrentModuleInstance() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetCurrentModuleInstance),
        &hMod);
    return hMod;
}

std::vector<NamePreset> GetDefaultPresets() {
    return {
        {
            L"Letters & Numbers",
            {
                {L"alnum_upper", L"6"},
            },
        },
        {
            L"Date & Time",
            {
                {L"year4", L""},
                {L"text", L"-"},
                {L"month", L""},
                {L"text", L"-"},
                {L"day", L""},
                {L"text", L"_"},
                {L"hour24", L""},
                {L"text", L"-"},
                {L"minute", L""},
                {L"text", L"-"},
                {L"second", L""},
            },
        },
        {
            L"Date + ID",
            {
                {L"year4", L""},
                {L"month", L""},
                {L"day", L""},
                {L"text", L"_"},
                {L"alnum_upper", L"6"},
            },
        },
        {
            L"Original + ID",
            {
                {L"original", L""},
                {L"text", L"_"},
                {L"alnum_upper", L"4"},
            },
        },
    };
}

const BlockDef* FindBlockDefByType(const std::wstring& type) {
    for (const auto& def : kBlockDefs) {
        if (type == def.type) return &def;
    }
    return nullptr;
}

const BlockDef* FindBlockDefByToken(const std::wstring& token) {
    for (const auto& def : kBlockDefs) {
        if (token == def.token) return &def;
    }
    return nullptr;
}

bool IsRandomBlockType(const std::wstring& type) {
    const BlockDef* def = FindBlockDefByType(type);
    return def && def->category == BlockCategory::Random;
}

void RegisterActiveDialog(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_dialogsMutex);
    if (std::find(g_activeDialogs.begin(), g_activeDialogs.end(), hwnd) == g_activeDialogs.end()) {
        g_activeDialogs.push_back(hwnd);
    }
}

void UnregisterActiveDialog(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_dialogsMutex);
    g_activeDialogs.erase(
        std::remove(g_activeDialogs.begin(), g_activeDialogs.end(), hwnd),
        g_activeDialogs.end());
}

void RegisterActiveEditor(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_dialogsMutex);
    if (std::find(g_activeEditors.begin(), g_activeEditors.end(), hwnd) == g_activeEditors.end()) {
        g_activeEditors.push_back(hwnd);
    }
}

void UnregisterActiveEditor(HWND hwnd) {
    std::lock_guard<std::mutex> lock(g_dialogsMutex);
    g_activeEditors.erase(
        std::remove(g_activeEditors.begin(), g_activeEditors.end(), hwnd),
        g_activeEditors.end());
}

bool IsValidWindowsFilenameChar(wchar_t ch) {
    if (ch < 32) return false;
    switch (ch) {
        case L'\\':
        case L'/':
        case L':':
        case L'*':
        case L'?':
        case L'"':
        case L'<':
        case L'>':
        case L'|':
            return false;
        default:
            return true;
    }
}

std::wstring SanitizeFilenamePart(const std::wstring& input) {
    std::wstring out;
    out.reserve(input.size());
    for (wchar_t ch : input) {
        if (IsValidWindowsFilenameChar(ch)) {
            out.push_back(ch);
        }
    }
    return out;
}

std::wstring SanitizeSingleLine(const std::wstring& input) {
    std::wstring out;
    out.reserve(input.size());
    for (wchar_t ch : input) {
        if (ch != L'\t' && ch != L'\r' && ch != L'\n') {
            out.push_back(ch);
        }
    }
    return out;
}

std::wstring ZeroPad(int val, int digits) {
    std::wstring s = std::to_wstring(val);
    if (static_cast<int>(s.size()) < digits) {
        s.insert(0, static_cast<size_t>(digits - static_cast<int>(s.size())), L'0');
    }
    return s;
}

int ParseRepeatCount(const std::wstring& value, int fallback = 1) {
    if (value.empty()) return fallback;
    wchar_t* endPtr = nullptr;
    long parsed = wcstol(value.c_str(), &endPtr, 10);
    if (endPtr == value.c_str() || parsed <= 0) return fallback;
    if (parsed > 64) return 64;
    return static_cast<int>(parsed);
}

std::vector<FormatBlock> ParsePatternToBlocks(const std::wstring& pattern) {
    std::vector<FormatBlock> blocks;
    std::wstring literal;

    auto flushLiteral = [&]() {
        if (!literal.empty()) {
            blocks.push_back({L"text", literal});
            literal.clear();
        }
    };

    size_t i = 0;
    while (i < pattern.size()) {
        if (pattern[i] == L'{') {
            size_t closePos = pattern.find(L'}', i + 1);
            if (closePos != std::wstring::npos && closePos > i + 1) {
                std::wstring inner = pattern.substr(i + 1, closePos - i - 1);
                std::wstring token = inner;
                std::wstring arg;
                size_t colonPos = inner.find(L':');
                if (colonPos != std::wstring::npos) {
                    token = inner.substr(0, colonPos);
                    arg = inner.substr(colonPos + 1);
                }

                if (const BlockDef* def = FindBlockDefByToken(token)) {
                    flushLiteral();
                    if (def->category == BlockCategory::Random) {
                        int count = ParseRepeatCount(arg, def->defaultCount);
                        blocks.push_back({def->type, std::to_wstring(count)});
                    } else {
                        blocks.push_back({def->type, L""});
                    }
                    i = closePos + 1;
                    continue;
                }
            }
        }

        literal.push_back(pattern[i]);
        ++i;
    }

    flushLiteral();
    return blocks;
}

std::wstring SerializeBlocksToPattern(const std::vector<FormatBlock>& blocks) {
    std::wstring out;
    for (const auto& block : blocks) {
        if (block.type == L"text") {
            out += SanitizeFilenamePart(block.value);
            continue;
        }
        if (const BlockDef* def = FindBlockDefByType(block.type)) {
            out += L"{";
            out += def->token;
            if (def->category == BlockCategory::Random) {
                int count = ParseRepeatCount(block.value, def->defaultCount);
                out += L":";
                out += std::to_wstring(count);
            }
            out += L"}";
        }
    }
    return out;
}

std::wstring ReadModStringValue(PCWSTR key) {
    std::vector<wchar_t> buf(4096, L'\0');
    size_t len = Wh_GetStringValue(key, buf.data(), buf.size());
    if (len == 0) return L"";
    if (len >= buf.size()) len = buf.size() - 1;
    return std::wstring(buf.data(), len);
}

void SavePresetsToStorage(const std::vector<NamePreset>& presets, int activeIdx) {
    int prevCount = Wh_GetIntValue(L"presetCount", 0);
    int newCount = static_cast<int>(presets.size());

    Wh_SetIntValue(L"presetCount", newCount);
    for (int i = 0; i < newCount; ++i) {
        std::wstring name = SanitizeSingleLine(presets[i].name);
        if (name.empty()) {
            name = L"Preset " + std::to_wstring(i + 1);
        }
        std::wstring pattern = SanitizeSingleLine(SerializeBlocksToPattern(presets[i].blocks));

        std::wstring nameKey = L"preset" + std::to_wstring(i) + L"Name";
        std::wstring patternKey = L"preset" + std::to_wstring(i) + L"Pattern";
        Wh_SetStringValue(nameKey.c_str(), name.c_str());
        Wh_SetStringValue(patternKey.c_str(), pattern.c_str());
    }

    for (int i = newCount; i < prevCount; ++i) {
        std::wstring nameKey = L"preset" + std::to_wstring(i) + L"Name";
        std::wstring patternKey = L"preset" + std::to_wstring(i) + L"Pattern";
        Wh_DeleteValue(nameKey.c_str());
        Wh_DeleteValue(patternKey.c_str());
    }

    Wh_SetIntValue(kActivePresetStorageKey, activeIdx);
}

void SyncPresetsFromStorage() {
    std::vector<NamePreset> loaded;
    int count = Wh_GetIntValue(L"presetCount", 0);
    if (count > 0 && count <= 100) {
        loaded.reserve(static_cast<size_t>(count));
        for (int i = 0; i < count; ++i) {
            std::wstring nameKey = L"preset" + std::to_wstring(i) + L"Name";
            std::wstring patternKey = L"preset" + std::to_wstring(i) + L"Pattern";
            std::wstring name = ReadModStringValue(nameKey.c_str());
            std::wstring pat = ReadModStringValue(patternKey.c_str());
            if (!name.empty() || !pat.empty()) {
                if (name.empty()) {
                    name = L"Preset " + std::to_wstring(loaded.size() + 1);
                }
                loaded.push_back({std::move(name), ParsePatternToBlocks(pat)});
            }
        }
    }
    if (loaded.empty()) {
        loaded = GetDefaultPresets();
    }

    int storedActive = Wh_GetIntValue(kActivePresetStorageKey, 0);
    if (storedActive < 0 || static_cast<size_t>(storedActive) >= loaded.size()) {
        storedActive = 0;
    }

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_presets = std::move(loaded);
    }
    g_activePresetIndex.store(storedActive);
}

std::wstring GenerateRandomChars(const std::wstring& charset, int length) {
    const std::wstring& pool = charset.empty() ? std::wstring(L"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789") : charset;
    thread_local std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> dist(0, pool.size() - 1);

    std::wstring result;
    result.reserve(static_cast<size_t>(length));
    for (int i = 0; i < length; ++i) {
        result.push_back(pool[dist(rng)]);
    }
    return result;
}

std::wstring GenerateNameFromBlocks(
    const std::vector<FormatBlock>& blocks,
    const std::wstring& originalStem,
    const std::wstring& symbols
) {
    if (blocks.empty()) {
        return GenerateRandomChars(L"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789", 6);
    }

    SYSTEMTIME st{};
    GetLocalTime(&st);

    std::wstring out;
    for (const auto& block : blocks) {
        const std::wstring& t = block.type;
        if (t == L"alnum_upper") {
            out += GenerateRandomChars(L"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789", ParseRepeatCount(block.value, 6));
        } else if (t == L"upper") {
            out += GenerateRandomChars(L"ABCDEFGHIJKLMNOPQRSTUVWXYZ", ParseRepeatCount(block.value, 4));
        } else if (t == L"lower") {
            out += GenerateRandomChars(L"abcdefghijklmnopqrstuvwxyz", ParseRepeatCount(block.value, 4));
        } else if (t == L"letter") {
            out += GenerateRandomChars(L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz", ParseRepeatCount(block.value, 4));
        } else if (t == L"number") {
            out += GenerateRandomChars(L"0123456789", ParseRepeatCount(block.value, 4));
        } else if (t == L"alnum") {
            out += GenerateRandomChars(L"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789", ParseRepeatCount(block.value, 6));
        } else if (t == L"hex_upper") {
            out += GenerateRandomChars(L"0123456789ABCDEF", ParseRepeatCount(block.value, 6));
        } else if (t == L"symbol") {
            out += GenerateRandomChars(symbols, ParseRepeatCount(block.value, 2));
        } else if (t == L"year4") {
            out += ZeroPad(st.wYear, 4);
        } else if (t == L"year2") {
            out += ZeroPad(st.wYear % 100, 2);
        } else if (t == L"month") {
            out += ZeroPad(st.wMonth, 2);
        } else if (t == L"day") {
            out += ZeroPad(st.wDay, 2);
        } else if (t == L"hour24") {
            out += ZeroPad(st.wHour, 2);
        } else if (t == L"hour12") {
            int h12 = st.wHour % 12;
            if (h12 == 0) h12 = 12;
            out += ZeroPad(h12, 2);
        } else if (t == L"ampm") {
            out += (st.wHour >= 12) ? L"PM" : L"AM";
        } else if (t == L"minute") {
            out += ZeroPad(st.wMinute, 2);
        } else if (t == L"second") {
            out += ZeroPad(st.wSecond, 2);
        } else if (t == L"ms") {
            out += ZeroPad(st.wMilliseconds, 3);
        } else if (t == L"timestamp") {
            out += std::to_wstring(static_cast<long long>(std::time(nullptr)));
        } else if (t == L"original") {
            out += SanitizeFilenamePart(originalStem.empty() ? L"file" : originalStem);
        } else if (t == L"text") {
            out += SanitizeFilenamePart(block.value);
        }
    }

    while (!out.empty() && (out.back() == L' ' || out.back() == L'.')) {
        out.pop_back();
    }

    if (out.empty()) {
        out = GenerateRandomChars(L"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789", 6);
    }

    return out;
}

int GetClampedActivePresetIndex(size_t presetCount) {
    if (presetCount == 0) return 0;
    int idx = g_activePresetIndex.load();
    if (idx < 0 || static_cast<size_t>(idx) >= presetCount) {
        return 0;
    }
    return idx;
}

std::wstring GetActivePresetName() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    if (g_presets.empty()) return L"Letters & Numbers";
    int idx = GetClampedActivePresetIndex(g_presets.size());
    return g_presets[static_cast<size_t>(idx)].name;
}

std::wstring SplitFilenameStemAndExt(const std::wstring& fullName, std::wstring& outExt) {
    outExt.clear();
    if (fullName.empty()) return L"";

    size_t slashPos = fullName.find_last_of(L"\\/");
    std::wstring base = (slashPos == std::wstring::npos) ? fullName : fullName.substr(slashPos + 1);

    size_t dotPos = base.find_last_of(L'.');
    if (dotPos != std::wstring::npos && dotPos > 0) {
        outExt = base.substr(dotPos);
        return base.substr(0, dotPos);
    }
    return base;
}

std::wstring ExtractCurrentStem(IFileDialog* pfd) {
    if (!pfd) return L"";
    PWSTR pszName = nullptr;
    if (FAILED(pfd->GetFileName(&pszName)) || !pszName) return L"";

    std::wstring current(pszName);
    CoTaskMemFree(pszName);

    std::wstring ext;
    return SplitFilenameStemAndExt(current, ext);
}

std::wstring GenerateNameFromActivePreset(const std::wstring& originalStem) {
    std::vector<FormatBlock> blocks;
    std::wstring symbols;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        symbols = g_allowedSymbols;
        if (!g_presets.empty()) {
            int idx = GetClampedActivePresetIndex(g_presets.size());
            blocks = g_presets[static_cast<size_t>(idx)].blocks;
        }
    }
    return GenerateNameFromBlocks(blocks, originalStem, symbols);
}

void ApplyRandomName(IFileDialog* pfd, std::wstring& cachedOriginalStem) {
    if (!pfd) return;

    SyncPresetsFromStorage();

    std::wstring ext;
    PWSTR pszName = nullptr;
    if (SUCCEEDED(pfd->GetFileName(&pszName)) && pszName) {
        std::wstring current(pszName);
        CoTaskMemFree(pszName);

        std::wstring stem = SplitFilenameStemAndExt(current, ext);
        if (cachedOriginalStem.empty() && !stem.empty()) {
            cachedOriginalStem = stem;
        }
    }

    std::wstring newName = GenerateNameFromActivePreset(cachedOriginalStem) + ext;
    pfd->SetFileName(newName.c_str());
}

UINT GetWindowDpiSafe(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = reinterpret_cast<GetDpiForWindow_t>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetDpiForWindow"));
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi > 0) return dpi;
    }
    HDC hdc = GetDC(hwnd);
    UINT dpi = hdc ? static_cast<UINT>(GetDeviceCaps(hdc, LOGPIXELSX)) : 96;
    if (hdc) ReleaseDC(hwnd, hdc);
    return dpi > 0 ? dpi : 96;
}

int ScaleDpi(int px, UINT dpi) {
    return MulDiv(px, static_cast<int>(dpi), 96);
}

int GetSplitAreaWidth(HWND hwndBtn, UINT dpi) {
    BUTTON_SPLITINFO bsi{};
    bsi.mask = BCSIF_SIZE;
    if (hwndBtn && SendMessageW(hwndBtn, BCM_GETSPLITINFO, 0, reinterpret_cast<LPARAM>(&bsi)) && bsi.size.cx > 0) {
        return bsi.size.cx;
    }
    return ScaleDpi(18, dpi);
}

bool IsWindowDarkMode(HWND hwnd) {
    BOOL isDark = FALSE;
    if (hwnd && SUCCEEDED(DwmGetWindowAttribute(hwnd, kDwmwaUseImmersiveDarkMode, &isDark, sizeof(isDark)))) {
        return isDark != FALSE;
    }
    return false;
}

bool IsPointInCircle(float x, float y, float cx, float cy, float r) {
    float dx = x - cx;
    float dy = y - cy;
    return (dx * dx + dy * dy) <= (r * r);
}

bool IsDiceInk(float x, float y) {
    constexpr float kL = 0.92f;
    constexpr float kDx = kL * 0.8660254f;
    constexpr float kDy = kL * 0.5f;
    constexpr float kInnerT = 0.085f;
    constexpr float kOuterT = 0.17f;
    constexpr float kSpan = 1.0f - kInnerT - kOuterT;
    constexpr float kEps = 1e-4f;

    // Top face (1 pip)
    {
        float u = 0.5f * (x / kDx - y / kDy);
        float v = 0.5f * (-x / kDx - y / kDy);
        if (u >= -kEps && u <= 1.0f + kEps && v >= -kEps && v <= 1.0f + kEps) {
            if (u < kInnerT || v < kInnerT || u > 1.0f - kOuterT || v > 1.0f - kOuterT) {
                return true;
            }
            float fu = (u - kInnerT) / kSpan;
            float fv = (v - kInnerT) / kSpan;
            return IsPointInCircle(fu, fv, 0.5f, 0.5f, 0.21f);
        }
    }

    // Left face (3 pips)
    {
        float u = -x / kDx;
        float v = (y + u * kDy) / kL;
        if (u >= -kEps && u <= 1.0f + kEps && v >= -kEps && v <= 1.0f + kEps) {
            if (u < kInnerT || v < kInnerT || u > 1.0f - kOuterT || v > 1.0f - kOuterT) {
                return true;
            }
            float fu = (u - kInnerT) / kSpan;
            float fv = (v - kInnerT) / kSpan;
            return IsPointInCircle(fu, fv, 0.24f, 0.24f, 0.135f) ||
                   IsPointInCircle(fu, fv, 0.50f, 0.50f, 0.135f) ||
                   IsPointInCircle(fu, fv, 0.76f, 0.76f, 0.135f);
        }
    }

    // Right face (2 pips)
    {
        float u = x / kDx;
        float v = (y + u * kDy) / kL;
        if (u >= -kEps && u <= 1.0f + kEps && v >= -kEps && v <= 1.0f + kEps) {
            if (u < kInnerT || v < kInnerT || u > 1.0f - kOuterT || v > 1.0f - kOuterT) {
                return true;
            }
            float fu = (u - kInnerT) / kSpan;
            float fv = (v - kInnerT) / kSpan;
            return IsPointInCircle(fu, fv, 0.30f, 0.70f, 0.145f) ||
                   IsPointInCircle(fu, fv, 0.70f, 0.30f, 0.145f);
        }
    }

    return false;
}

void DrawDiceIcon(HDC hdc, const RECT& rc, bool disabled) {
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;
    if (width <= 4 || height <= 4) return;

    int minDim = (std::min)(width, height);
    int iconSize = (std::max)(12, (minDim * 68) / 100);
    if (iconSize > minDim - 4) {
        iconSize = (std::max)(10, minDim - 4);
    }

    COLORREF fg = GetSysColor(COLOR_BTNTEXT);
    if (disabled) {
        fg = RGB(128, 128, 128);
    } else {
        COLORREF bg = GetPixel(hdc, (rc.left + rc.right) / 2, (rc.top + rc.bottom) / 2);
        if (bg != CLR_INVALID) {
            int lum = (GetRValue(bg) * 299 + GetGValue(bg) * 587 + GetBValue(bg) * 114) / 1000;
            fg = (lum < 128) ? RGB(240, 240, 240) : RGB(24, 24, 24);
        }
    }

    BITMAPINFO bmi{};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = iconSize;
    bmi.bmiHeader.biHeight = -iconSize;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    void* rawBits = nullptr;
    HDC memDc = CreateCompatibleDC(hdc);
    if (!memDc) return;

    HBITMAP hbm = CreateDIBSection(memDc, &bmi, DIB_RGB_COLORS, &rawBits, nullptr, 0);
    if (!hbm || !rawBits) {
        DeleteDC(memDc);
        return;
    }

    auto* bits = static_cast<uint32_t*>(rawBits);
    const uint32_t r = GetRValue(fg);
    const uint32_t g = GetGValue(fg);
    const uint32_t b = GetBValue(fg);

    constexpr int kSamples = 4;
    for (int py = 0; py < iconSize; ++py) {
        for (int px = 0; px < iconSize; ++px) {
            int hits = 0;
            for (int sy = 0; sy < kSamples; ++sy) {
                float ny = ((py + (sy + 0.5f) / kSamples) / iconSize) * 2.0f - 1.0f;
                for (int sx = 0; sx < kSamples; ++sx) {
                    float nx = ((px + (sx + 0.5f) / kSamples) / iconSize) * 2.0f - 1.0f;
                    if (IsDiceInk(nx, ny)) {
                        ++hits;
                    }
                }
            }

            if (hits == 0) {
                bits[py * iconSize + px] = 0;
            } else {
                uint32_t a = static_cast<uint32_t>((hits * 255 + 8) / (kSamples * kSamples));
                uint32_t pr = (r * a + 127) / 255;
                uint32_t pg = (g * a + 127) / 255;
                uint32_t pb = (b * a + 127) / 255;
                bits[py * iconSize + px] = (a << 24) | (pr << 16) | (pg << 8) | pb;
            }
        }
    }

    HGDIOBJ oldObj = SelectObject(memDc, hbm);
    int drawX = rc.left + (width - iconSize) / 2;
    int drawY = rc.top + (height - iconSize) / 2;

    BLENDFUNCTION bf{};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = 255;
    bf.AlphaFormat = AC_SRC_ALPHA;

    AlphaBlend(hdc, drawX, drawY, iconSize, iconSize, memDc, 0, 0, iconSize, iconSize, bf);

    SelectObject(memDc, oldObj);
    DeleteObject(hbm);
    DeleteDC(memDc);
}

// ============================================================================
// Horizontal Block Strip + Visual Preset Editor
// ============================================================================

struct BlockStripState {
    std::vector<FormatBlock>* blocks = nullptr;
    HFONT hFont = nullptr;
    UINT dpi = 96;
    bool darkMode = false;

    std::vector<RECT> chipRects;
    std::vector<RECT> closeRects;
    int selectedIdx = -1;
    int hoverIdx = -1;
    int hoverCloseIdx = -1;
    int draggingIdx = -1;
    int lastMouseX = 0;
    bool trackingMouse = false;
};

struct EditorState {
    HWND hwndOwner = nullptr;
    HWND hwndEditor = nullptr;
    HWND hwndCombo = nullptr;
    HWND hwndNameEdit = nullptr;
    HWND hwndDelBtn = nullptr;
    HWND hwndPreview = nullptr;
    HWND hwndStrip = nullptr;
    HWND hwndLenEdit = nullptr;
    HWND hwndCustomText = nullptr;

    HFONT hFont = nullptr;
    HFONT hFontSmall = nullptr;
    HBRUSH hBrBg = nullptr;
    HBRUSH hBrEdit = nullptr;

    UINT dpi = 96;
    bool darkMode = false;
    bool suppressEvents = false;
    bool saved = false;

    std::vector<NamePreset> presets;
    std::wstring allowedSymbols;
    std::wstring sampleStem;
    int currentPreset = 0;
    BlockStripState strip{};
};

std::wstring FormatChipLabel(const FormatBlock& block) {
    if (block.type == L"text") {
        if (block.value == L" ") return L"Space";
        if (block.value.size() > 14) return block.value.substr(0, 12) + L"...";
        return block.value;
    }
    if (const BlockDef* def = FindBlockDefByType(block.type)) {
        if (def->category == BlockCategory::Random) {
            int count = ParseRepeatCount(block.value, def->defaultCount);
            return std::wstring(def->shortLabel) + L":" + std::to_wstring(count);
        }
        return def->shortLabel;
    }
    return block.type;
}

COLORREF GetChipFillColor(const FormatBlock& block, bool darkMode, bool hovered) {
    BlockCategory cat = BlockCategory::Text;
    if (const BlockDef* def = FindBlockDefByType(block.type)) {
        cat = def->category;
    }

    if (darkMode) {
        switch (cat) {
            case BlockCategory::Random: return hovered ? RGB(52, 86, 134) : RGB(41, 68, 108);
            case BlockCategory::Date:   return hovered ? RGB(38, 102, 88) : RGB(30, 82, 71);
            case BlockCategory::Time:   return hovered ? RGB(44, 94, 108) : RGB(34, 75, 87);
            case BlockCategory::File:   return hovered ? RGB(104, 74, 126) : RGB(84, 58, 102);
            case BlockCategory::Text:   return hovered ? RGB(78, 78, 78) : RGB(62, 62, 62);
        }
    } else {
        switch (cat) {
            case BlockCategory::Random: return hovered ? RGB(204, 224, 250) : RGB(220, 235, 252);
            case BlockCategory::Date:   return hovered ? RGB(196, 236, 222) : RGB(214, 244, 233);
            case BlockCategory::Time:   return hovered ? RGB(198, 232, 240) : RGB(216, 241, 247);
            case BlockCategory::File:   return hovered ? RGB(228, 210, 246) : RGB(238, 225, 250);
            case BlockCategory::Text:   return hovered ? RGB(224, 224, 224) : RGB(236, 236, 236);
        }
    }
    return darkMode ? RGB(62, 62, 62) : RGB(236, 236, 236);
}

void LayoutBlockStrip(HWND hwnd, BlockStripState* st) {
    if (!st || !st->blocks) return;

    RECT rcClient{};
    GetClientRect(hwnd, &rcClient);

    st->chipRects.clear();
    st->closeRects.clear();

    HDC hdc = GetDC(hwnd);
    HGDIOBJ oldFont = (hdc && st->hFont) ? SelectObject(hdc, st->hFont) : nullptr;

    int padX = ScaleDpi(7, st->dpi);
    int padY = ScaleDpi(7, st->dpi);
    int gapX = ScaleDpi(5, st->dpi);
    int gapY = ScaleDpi(5, st->dpi);
    int chipH = ScaleDpi(24, st->dpi);
    int textPadL = ScaleDpi(8, st->dpi);
    int closeW = ScaleDpi(16, st->dpi);
    int closePadR = ScaleDpi(4, st->dpi);

    int x = padX;
    int y = padY;
    int maxX = (std::max)(padX + ScaleDpi(60, st->dpi), static_cast<int>(rcClient.right) - padX);

    for (const auto& block : *st->blocks) {
        std::wstring label = FormatChipLabel(block);
        SIZE sz{ScaleDpi(24, st->dpi), chipH};
        if (hdc) {
            GetTextExtentPoint32W(hdc, label.c_str(), static_cast<int>(label.size()), &sz);
        }

        int chipW = textPadL + sz.cx + ScaleDpi(4, st->dpi) + closeW + closePadR;
        if (x > padX && x + chipW > maxX) {
            x = padX;
            y += chipH + gapY;
        }

        RECT rcChip{x, y, x + chipW, y + chipH};
        RECT rcClose{rcChip.right - closeW - closePadR, rcChip.top + ScaleDpi(3, st->dpi),
                     rcChip.right - closePadR, rcChip.bottom - ScaleDpi(3, st->dpi)};

        st->chipRects.push_back(rcChip);
        st->closeRects.push_back(rcClose);

        x += chipW + gapX;
    }

    if (hdc && oldFont) {
        SelectObject(hdc, oldFont);
    }
    if (hdc) {
        ReleaseDC(hwnd, hdc);
    }
}

int HitTestChip(const BlockStripState* st, POINT pt) {
    if (!st) return -1;
    for (size_t i = 0; i < st->chipRects.size(); ++i) {
        if (PtInRect(&st->chipRects[i], pt)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int HitTestClose(const BlockStripState* st, POINT pt) {
    if (!st) return -1;
    for (size_t i = 0; i < st->closeRects.size(); ++i) {
        if (PtInRect(&st->closeRects[i], pt)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

LRESULT CALLBACK BlockStripWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    auto* st = reinterpret_cast<BlockStripState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (uMsg) {
        case WM_NCCREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
            return TRUE;
        }

        case WM_SIZE:
            LayoutBlockStrip(hwnd, st);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT ps{};
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc{};
            GetClientRect(hwnd, &rc);

            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;
            HDC memDc = CreateCompatibleDC(hdc);
            HBITMAP hbm = CreateCompatibleBitmap(hdc, (std::max)(1, w), (std::max)(1, h));
            HGDIOBJ oldBm = SelectObject(memDc, hbm);

            bool dark = st && st->darkMode;
            UINT dpi = st ? st->dpi : 96;

            HBRUSH hBg = CreateSolidBrush(dark ? RGB(26, 26, 26) : RGB(255, 255, 255));
            FillRect(memDc, &rc, hBg);
            DeleteObject(hBg);

            HPEN hBorder = CreatePen(PS_SOLID, 1, dark ? RGB(68, 68, 68) : RGB(196, 196, 196));
            HGDIOBJ oldPen = SelectObject(memDc, hBorder);
            HGDIOBJ oldBrush = SelectObject(memDc, GetStockObject(NULL_BRUSH));
            Rectangle(memDc, rc.left, rc.top, rc.right, rc.bottom);
            SelectObject(memDc, oldBrush);
            SelectObject(memDc, oldPen);
            DeleteObject(hBorder);

            HGDIOBJ oldFont = (st && st->hFont) ? SelectObject(memDc, st->hFont) : nullptr;
            SetBkMode(memDc, TRANSPARENT);

            if (st && st->blocks) {
                LayoutBlockStrip(hwnd, st);

                if (st->blocks->empty()) {
                    SetTextColor(memDc, dark ? RGB(136, 136, 136) : RGB(130, 130, 130));
                    RECT rcEmpty = rc;
                    InflateRect(&rcEmpty, -ScaleDpi(10, dpi), -ScaleDpi(6, dpi));
                    DrawTextW(memDc, L"Click any block below to start stacking...", -1, &rcEmpty,
                              DT_LEFT | DT_VCENTER | DT_SINGLELINE);
                } else {
                    int radius = ScaleDpi(8, dpi);
                    int textPadL = ScaleDpi(8, dpi);
                    int closeW = ScaleDpi(16, dpi);
                    int closePadR = ScaleDpi(4, dpi);

                    for (size_t i = 0; i < st->blocks->size() && i < st->chipRects.size(); ++i) {
                        int idx = static_cast<int>(i);
                        bool isDrag = (idx == st->draggingIdx);
                        bool isSel = (idx == st->selectedIdx);
                        bool isHov = (idx == st->hoverIdx);

                        RECT rcChip = st->chipRects[i];
                        COLORREF fill = GetChipFillColor((*st->blocks)[i], dark, isHov || isDrag);
                        COLORREF borderCol = (isDrag || isSel)
                                                 ? (dark ? RGB(120, 185, 255) : RGB(0, 103, 192))
                                                 : (dark ? RGB(92, 92, 92) : RGB(175, 185, 198));

                        HBRUSH hChipBr = CreateSolidBrush(fill);
                        HPEN hChipPen = CreatePen(PS_SOLID, (isDrag || isSel) ? 2 : 1, borderCol);
                        HGDIOBJ p0 = SelectObject(memDc, hChipPen);
                        HGDIOBJ b0 = SelectObject(memDc, hChipBr);

                        RoundRect(memDc, rcChip.left, rcChip.top, rcChip.right, rcChip.bottom, radius, radius);

                        SelectObject(memDc, b0);
                        SelectObject(memDc, p0);
                        DeleteObject(hChipBr);
                        DeleteObject(hChipPen);

                        std::wstring label = FormatChipLabel((*st->blocks)[i]);
                        RECT rcText{rcChip.left + textPadL, rcChip.top,
                                    rcChip.right - closeW - closePadR, rcChip.bottom};
                        SetTextColor(memDc, dark ? RGB(242, 242, 242) : RGB(24, 24, 24));
                        DrawTextW(memDc, label.c_str(), -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE);

                        RECT rcClose = st->closeRects[i];
                        bool hovX = (idx == st->hoverCloseIdx);
                        SetTextColor(memDc, hovX ? RGB(235, 95, 95) : (dark ? RGB(180, 180, 180) : RGB(115, 115, 115)));
                        DrawTextW(memDc, L"\u00D7", -1, &rcClose, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                    }
                }
            }

            if (oldFont) SelectObject(memDc, oldFont);

            BitBlt(hdc, 0, 0, w, h, memDc, 0, 0, SRCCOPY);
            SelectObject(memDc, oldBm);
            DeleteObject(hbm);
            DeleteDC(memDc);
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_LBUTTONDOWN: {
            if (!st || !st->blocks) return 0;
            SetFocus(hwnd);
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            LayoutBlockStrip(hwnd, st);

            int closeIdx = HitTestClose(st, pt);
            if (closeIdx >= 0 && static_cast<size_t>(closeIdx) < st->blocks->size()) {
                st->blocks->erase(st->blocks->begin() + closeIdx);
                if (st->selectedIdx == closeIdx) {
                    st->selectedIdx = -1;
                } else if (st->selectedIdx > closeIdx) {
                    --st->selectedIdx;
                }
                LayoutBlockStrip(hwnd, st);
                InvalidateRect(hwnd, nullptr, FALSE);
                SendMessageW(GetParent(hwnd), WM_APP_BLOCKS_CHANGED, 0, 0);
                SendMessageW(GetParent(hwnd), WM_APP_SELECTION_CHANGED, 0, 0);
                return 0;
            }

            int hit = HitTestChip(st, pt);
            st->selectedIdx = hit;
            if (hit >= 0) {
                st->draggingIdx = hit;
                st->lastMouseX = pt.x;
                SetCapture(hwnd);
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            SendMessageW(GetParent(hwnd), WM_APP_SELECTION_CHANGED, 0, 0);
            return 0;
        }

        case WM_MOUSEMOVE: {
            if (!st || !st->blocks) return 0;
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};

            if (!st->trackingMouse) {
                TRACKMOUSEEVENT tme{};
                tme.cbSize = sizeof(tme);
                tme.dwFlags = TME_LEAVE;
                tme.hwndTrack = hwnd;
                TrackMouseEvent(&tme);
                st->trackingMouse = true;
            }

            if (st->draggingIdx >= 0 && (wParam & MK_LBUTTON)) {
                int target = HitTestChip(st, pt);
                if (target >= 0 && target != st->draggingIdx &&
                    static_cast<size_t>(target) < st->blocks->size() &&
                    static_cast<size_t>(st->draggingIdx) < st->blocks->size()) {
                    bool movingRight = (target > st->draggingIdx) && (pt.x >= st->lastMouseX);
                    bool movingLeft = (target < st->draggingIdx) && (pt.x <= st->lastMouseX);
                    if (movingRight || movingLeft) {
                        FormatBlock moved = (*st->blocks)[static_cast<size_t>(st->draggingIdx)];
                        st->blocks->erase(st->blocks->begin() + st->draggingIdx);
                        st->blocks->insert(st->blocks->begin() + target, std::move(moved));
                        st->draggingIdx = target;
                        st->selectedIdx = target;
                        LayoutBlockStrip(hwnd, st);
                        InvalidateRect(hwnd, nullptr, FALSE);
                        SendMessageW(GetParent(hwnd), WM_APP_BLOCKS_CHANGED, 0, 0);
                    }
                }
                st->lastMouseX = pt.x;
                return 0;
            }

            int newHov = HitTestChip(st, pt);
            int newHovX = HitTestClose(st, pt);
            if (newHov != st->hoverIdx || newHovX != st->hoverCloseIdx) {
                st->hoverIdx = newHov;
                st->hoverCloseIdx = newHovX;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_LBUTTONUP:
        case WM_CAPTURECHANGED: {
            if (st && st->draggingIdx >= 0) {
                st->draggingIdx = -1;
                if (uMsg == WM_LBUTTONUP && GetCapture() == hwnd) {
                    ReleaseCapture();
                }
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            if (st) {
                st->trackingMouse = false;
                st->hoverIdx = -1;
                st->hoverCloseIdx = -1;
                InvalidateRect(hwnd, nullptr, FALSE);
            }
            return 0;

        case WM_RBUTTONUP: {
            if (!st || !st->blocks) return 0;
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            int hit = HitTestChip(st, pt);
            if (hit >= 0 && static_cast<size_t>(hit) < st->blocks->size()) {
                st->blocks->erase(st->blocks->begin() + hit);
                if (st->selectedIdx == hit) {
                    st->selectedIdx = -1;
                } else if (st->selectedIdx > hit) {
                    --st->selectedIdx;
                }
                LayoutBlockStrip(hwnd, st);
                InvalidateRect(hwnd, nullptr, FALSE);
                SendMessageW(GetParent(hwnd), WM_APP_BLOCKS_CHANGED, 0, 0);
                SendMessageW(GetParent(hwnd), WM_APP_SELECTION_CHANGED, 0, 0);
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            if (!st || !st->blocks) return 0;
            POINT pt{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hwnd, &pt);

            int idx = HitTestChip(st, pt);
            if (idx < 0) idx = st->selectedIdx;
            if (idx >= 0 && static_cast<size_t>(idx) < st->blocks->size()) {
                auto& blk = (*st->blocks)[static_cast<size_t>(idx)];
                if (IsRandomBlockType(blk.type)) {
                    int delta = (GET_WHEEL_DELTA_WPARAM(wParam) > 0) ? 1 : -1;
                    const BlockDef* def = FindBlockDefByType(blk.type);
                    int cur = ParseRepeatCount(blk.value, def ? def->defaultCount : 6);
                    int next = (std::max)(1, (std::min)(64, cur + delta));
                    if (next != cur) {
                        blk.value = std::to_wstring(next);
                        st->selectedIdx = idx;
                        LayoutBlockStrip(hwnd, st);
                        InvalidateRect(hwnd, nullptr, FALSE);
                        SendMessageW(GetParent(hwnd), WM_APP_BLOCKS_CHANGED, 0, 0);
                        SendMessageW(GetParent(hwnd), WM_APP_SELECTION_CHANGED, 0, 0);
                    }
                    return 0;
                }
            }
            return 0;
        }

        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT && st) {
                if (st->draggingIdx >= 0) {
                    SetCursor(LoadCursorW(nullptr, IDC_SIZEWE));
                    return TRUE;
                }
                if (st->hoverIdx >= 0) {
                    SetCursor(LoadCursorW(nullptr, IDC_HAND));
                    return TRUE;
                }
            }
            break;
    }

    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

void EditorUpdatePreview(EditorState* ed) {
    if (!ed || !ed->hwndPreview || ed->presets.empty()) return;
    int idx = (std::max)(0, (std::min)(ed->currentPreset, static_cast<int>(ed->presets.size()) - 1));
    std::wstring sample = GenerateNameFromBlocks(
        ed->presets[static_cast<size_t>(idx)].blocks,
        ed->sampleStem,
        ed->allowedSymbols);
    std::wstring text = L"Preview: " + sample + L".png";
    SetWindowTextW(ed->hwndPreview, text.c_str());
}

void EditorRefreshCombo(EditorState* ed) {
    if (!ed || !ed->hwndCombo) return;
    ed->suppressEvents = true;
    SendMessageW(ed->hwndCombo, CB_RESETCONTENT, 0, 0);
    for (const auto& p : ed->presets) {
        SendMessageW(ed->hwndCombo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(p.name.c_str()));
    }
    if (!ed->presets.empty()) {
        ed->currentPreset = (std::max)(0, (std::min)(ed->currentPreset, static_cast<int>(ed->presets.size()) - 1));
        SendMessageW(ed->hwndCombo, CB_SETCURSEL, static_cast<WPARAM>(ed->currentPreset), 0);
    }
    ed->suppressEvents = false;
}

void EditorSyncSelectedLengthBox(EditorState* ed) {
    if (!ed || !ed->hwndLenEdit || !ed->strip.blocks) return;
    int sel = ed->strip.selectedIdx;
    if (sel >= 0 && static_cast<size_t>(sel) < ed->strip.blocks->size()) {
        const auto& blk = (*ed->strip.blocks)[static_cast<size_t>(sel)];
        if (IsRandomBlockType(blk.type)) {
            const BlockDef* def = FindBlockDefByType(blk.type);
            int val = ParseRepeatCount(blk.value, def ? def->defaultCount : 6);
            ed->suppressEvents = true;
            SetWindowTextW(ed->hwndLenEdit, std::to_wstring(val).c_str());
            ed->suppressEvents = false;
        }
    }
}

void EditorSelectPreset(EditorState* ed, int index) {
    if (!ed || ed->presets.empty()) return;
    ed->currentPreset = (std::max)(0, (std::min)(index, static_cast<int>(ed->presets.size()) - 1));

    ed->suppressEvents = true;
    SendMessageW(ed->hwndCombo, CB_SETCURSEL, static_cast<WPARAM>(ed->currentPreset), 0);
    SetWindowTextW(ed->hwndNameEdit, ed->presets[static_cast<size_t>(ed->currentPreset)].name.c_str());
    ed->suppressEvents = false;

    EnableWindow(ed->hwndDelBtn, ed->presets.size() > 1 ? TRUE : FALSE);

    auto& blocks = ed->presets[static_cast<size_t>(ed->currentPreset)].blocks;
    ed->strip.blocks = &blocks;
    ed->strip.selectedIdx = -1;
    ed->strip.hoverIdx = -1;
    ed->strip.hoverCloseIdx = -1;
    ed->strip.draggingIdx = -1;

    // Sync the Length input with the first random block in the preset if present
    for (const auto& blk : blocks) {
        if (IsRandomBlockType(blk.type)) {
            const BlockDef* def = FindBlockDefByType(blk.type);
            int val = ParseRepeatCount(blk.value, def ? def->defaultCount : 6);
            ed->suppressEvents = true;
            SetWindowTextW(ed->hwndLenEdit, std::to_wstring(val).c_str());
            ed->suppressEvents = false;
            break;
        }
    }

    if (ed->hwndStrip) {
        LayoutBlockStrip(ed->hwndStrip, &ed->strip);
        InvalidateRect(ed->hwndStrip, nullptr, FALSE);
    }
    EditorUpdatePreview(ed);
}

int EditorGetLenInput(EditorState* ed, int fallback) {
    if (!ed || !ed->hwndLenEdit) return fallback;
    wchar_t buf[32]{};
    GetWindowTextW(ed->hwndLenEdit, buf, ARRAYSIZE(buf));
    return ParseRepeatCount(buf, fallback);
}

void EditorSetLength(EditorState* ed, int newLen) {
    if (!ed || !ed->hwndLenEdit) return;
    int clamped = (std::max)(1, (std::min)(64, newLen));
    ed->suppressEvents = true;
    SetWindowTextW(ed->hwndLenEdit, std::to_wstring(clamped).c_str());
    ed->suppressEvents = false;

    if (ed->strip.blocks && ed->strip.selectedIdx >= 0 &&
        static_cast<size_t>(ed->strip.selectedIdx) < ed->strip.blocks->size()) {
        auto& blk = (*ed->strip.blocks)[static_cast<size_t>(ed->strip.selectedIdx)];
        if (IsRandomBlockType(blk.type)) {
            blk.value = std::to_wstring(clamped);
            LayoutBlockStrip(ed->hwndStrip, &ed->strip);
            InvalidateRect(ed->hwndStrip, nullptr, FALSE);
            EditorUpdatePreview(ed);
        }
    }
}

void EditorAddBlock(EditorState* ed, const std::wstring& type, const std::wstring& value) {
    if (!ed || !ed->strip.blocks) return;
    ed->strip.blocks->push_back({type, value});
    ed->strip.selectedIdx = static_cast<int>(ed->strip.blocks->size()) - 1;
    LayoutBlockStrip(ed->hwndStrip, &ed->strip);
    InvalidateRect(ed->hwndStrip, nullptr, FALSE);
    EditorSyncSelectedLengthBox(ed);
    EditorUpdatePreview(ed);
}

HWND CreateEditorControl(
    EditorState* ed,
    const wchar_t* cls,
    const wchar_t* text,
    DWORD style,
    DWORD exStyle,
    int x,
    int y,
    int w,
    int h,
    int id,
    bool smallFont = false
) {
    HWND ctrl = CreateWindowExW(
        exStyle,
        cls,
        text,
        WS_CHILD | WS_VISIBLE | style,
        ScaleDpi(x, ed->dpi),
        ScaleDpi(y, ed->dpi),
        ScaleDpi(w, ed->dpi),
        ScaleDpi(h, ed->dpi),
        ed->hwndEditor,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        GetCurrentModuleInstance(),
        nullptr);
    if (!ctrl) return nullptr;

    SendMessageW(ctrl, WM_SETFONT, reinterpret_cast<WPARAM>(smallFont ? ed->hFontSmall : ed->hFont), FALSE);

    if (ed->darkMode) {
        if (_wcsicmp(cls, L"COMBOBOX") == 0) {
            SetWindowTheme(ctrl, L"DarkMode_CFD", nullptr);
        } else {
            SetWindowTheme(ctrl, L"DarkMode_Explorer", nullptr);
        }
    }
    return ctrl;
}

LRESULT CALLBACK EditorWndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    auto* ed = reinterpret_cast<EditorState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

    switch (uMsg) {
        case WM_NCCREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            auto* state = reinterpret_cast<EditorState*>(cs->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
            if (state) state->hwndEditor = hwnd;
            return TRUE;
        }

        case WM_CREATE: {
            if (!ed) return -1;

            if (ed->darkMode) {
                BOOL dark = TRUE;
                DwmSetWindowAttribute(hwnd, kDwmwaUseImmersiveDarkMode, &dark, sizeof(dark));
            }

            ed->hFont = CreateFontW(
                -MulDiv(9, static_cast<int>(ed->dpi), 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
            ed->hFontSmall = CreateFontW(
                -MulDiv(8, static_cast<int>(ed->dpi), 72), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");

            ed->hBrBg = CreateSolidBrush(ed->darkMode ? RGB(32, 32, 32) : RGB(243, 243, 243));
            ed->hBrEdit = CreateSolidBrush(ed->darkMode ? RGB(45, 45, 45) : RGB(255, 255, 255));

            // Row 1: Preset selector & name
            CreateEditorControl(ed, L"STATIC", L"Preset:", SS_CENTERIMAGE, 0, 12, 12, 54, 24, 0);
            ed->hwndCombo = CreateEditorControl(
                ed, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_VSCROLL | WS_TABSTOP, 0, 70, 12, 150, 220, kEdPresetCombo);
            ed->hwndNameEdit = CreateEditorControl(
                ed, L"EDIT", L"", ES_AUTOHSCROLL | WS_TABSTOP | WS_BORDER, 0, 226, 12, 186, 24, kEdPresetName);
            CreateEditorControl(ed, L"BUTTON", L"+ New", BS_PUSHBUTTON | WS_TABSTOP, 0, 418, 12, 62, 24, kEdPresetNew);
            ed->hwndDelBtn = CreateEditorControl(
                ed, L"BUTTON", L"Delete", BS_PUSHBUTTON | WS_TABSTOP, 0, 486, 12, 62, 24, kEdPresetDel);

            // Row 2: Live preview
            ed->hwndPreview = CreateEditorControl(
                ed, L"STATIC", L"Preview:", SS_CENTERIMAGE | SS_ENDELLIPSIS, 0, 12, 44, 484, 22, kEdPreviewText);
            CreateEditorControl(ed, L"BUTTON", L"Roll", BS_PUSHBUTTON | WS_TABSTOP, 0, 502, 44, 46, 22, kEdPreviewRoll, true);

            // Row 3: Hint + Horizontal Block Strip
            CreateEditorControl(
                ed, L"STATIC",
                L"Blocks (drag to reorder, scroll on random block to resize, click \u00D7 or right-click to remove):",
                SS_CENTERIMAGE, 0, 12, 72, 536, 18, 0, true);

            ed->strip.hFont = ed->hFontSmall;
            ed->strip.dpi = ed->dpi;
            ed->strip.darkMode = ed->darkMode;

            ed->hwndStrip = CreateWindowExW(
                0,
                kBlockStripClassName,
                L"",
                WS_CHILD | WS_VISIBLE | WS_TABSTOP,
                ScaleDpi(12, ed->dpi),
                ScaleDpi(92, ed->dpi),
                ScaleDpi(536, ed->dpi),
                ScaleDpi(86, ed->dpi),
                hwnd,
                reinterpret_cast<HMENU>(static_cast<INT_PTR>(kEdBlockStrip)),
                GetCurrentModuleInstance(),
                &ed->strip);

            // Row 4: Random blocks palette
            CreateEditorControl(ed, L"STATIC", L"Random:", SS_CENTERIMAGE, 0, 12, 188, 54, 24, 0, true);
            const int randWidths[] = {36, 38, 38, 38, 38, 50, 40, 40};
            int rx = 70;
            for (int i = 0; i < 8; ++i) {
                CreateEditorControl(
                    ed, L"BUTTON", kBlockDefs[i].shortLabel, BS_PUSHBUTTON | WS_TABSTOP, 0,
                    rx, 188, randWidths[i], 24, kEdAddTokenBase + i, true);
                rx += randWidths[i] + 4;
            }
            CreateEditorControl(ed, L"BUTTON", L"Clear", BS_PUSHBUTTON | WS_TABSTOP, 0, 488, 188, 60, 24, kEdClearBlocks, true);

            // Row 5: Dedicated Length row
            CreateEditorControl(ed, L"STATIC", L"Length:", SS_CENTERIMAGE, 0, 12, 218, 54, 24, 0, true);
            CreateEditorControl(ed, L"BUTTON", L"-", BS_PUSHBUTTON | WS_TABSTOP, 0, 70, 218, 26, 24, kEdLenDec, true);
            ed->hwndLenEdit = CreateEditorControl(
                ed, L"EDIT", L"6", ES_NUMBER | ES_CENTER | WS_TABSTOP | WS_BORDER, 0, 100, 218, 38, 24, kEdLenEdit, true);
            CreateEditorControl(ed, L"BUTTON", L"+", BS_PUSHBUTTON | WS_TABSTOP, 0, 142, 218, 26, 24, kEdLenInc, true);

            int lx = 178;
            for (int i = 0; i < static_cast<int>(ARRAYSIZE(kQuickLengths)); ++i) {
                std::wstring lbl = std::to_wstring(kQuickLengths[i]);
                int w = (kQuickLengths[i] >= 10) ? 32 : 28;
                CreateEditorControl(
                    ed, L"BUTTON", lbl.c_str(), BS_PUSHBUTTON | WS_TABSTOP, 0,
                    lx, 218, w, 24, kEdLenQuickBase + i, true);
                lx += w + 4;
            }

            // Row 6: Date / Time / File palette
            CreateEditorControl(ed, L"STATIC", L"Date/File:", SS_CENTERIMAGE, 0, 12, 248, 54, 24, 0, true);
            const int dateWidths[] = {42, 28, 32, 30, 30, 28, 50, 32, 28, 30, 38, 38};
            int dx = 70;
            for (int i = 8; i < 20; ++i) {
                CreateEditorControl(
                    ed, L"BUTTON", kBlockDefs[i].shortLabel, BS_PUSHBUTTON | WS_TABSTOP, 0,
                    dx, 248, dateWidths[i - 8], 24, kEdAddTokenBase + i, true);
                dx += dateWidths[i - 8] + 3;
            }

            // Row 7: Separators & custom text
            CreateEditorControl(ed, L"STATIC", L"Text:", SS_CENTERIMAGE, 0, 12, 278, 54, 24, 0, true);
            CreateEditorControl(ed, L"BUTTON", L"-", BS_PUSHBUTTON | WS_TABSTOP, 0, 70, 278, 28, 24, kEdSepDash, true);
            CreateEditorControl(ed, L"BUTTON", L"_", BS_PUSHBUTTON | WS_TABSTOP, 0, 101, 278, 28, 24, kEdSepUnderscore, true);
            CreateEditorControl(ed, L"BUTTON", L"Space", BS_PUSHBUTTON | WS_TABSTOP, 0, 132, 278, 48, 24, kEdSepSpace, true);
            CreateEditorControl(ed, L"BUTTON", L".", BS_PUSHBUTTON | WS_TABSTOP, 0, 183, 278, 28, 24, kEdSepDot, true);
            ed->hwndCustomText = CreateEditorControl(
                ed, L"EDIT", L"", ES_AUTOHSCROLL | WS_TABSTOP | WS_BORDER, 0, 217, 278, 251, 24, kEdCustomText, true);
            CreateEditorControl(
                ed, L"BUTTON", L"+ Add Text", BS_PUSHBUTTON | WS_TABSTOP, 0, 472, 278, 76, 24, kEdAddCustomText, true);

            // Row 8: Footer buttons
            CreateEditorControl(ed, L"BUTTON", L"Reset", BS_PUSHBUTTON | WS_TABSTOP, 0, 12, 320, 74, 28, kEdReset);
            CreateEditorControl(ed, L"BUTTON", L"Cancel", BS_PUSHBUTTON | WS_TABSTOP, 0, 392, 320, 74, 28, kEdCancel);
            CreateEditorControl(ed, L"BUTTON", L"Save", BS_DEFPUSHBUTTON | WS_TABSTOP, 0, 474, 320, 74, 28, kEdSave);

            EditorRefreshCombo(ed);
            EditorSelectPreset(ed, ed->currentPreset);
            return 0;
        }

        case WM_ERASEBKGND:
            if (ed && ed->hBrBg) {
                RECT rc{};
                GetClientRect(hwnd, &rc);
                FillRect(reinterpret_cast<HDC>(wParam), &rc, ed->hBrBg);
                return 1;
            }
            break;

        case WM_CTLCOLORSTATIC:
        case WM_CTLCOLORBTN:
            if (ed && ed->hBrBg) {
                HDC hdc = reinterpret_cast<HDC>(wParam);
                SetTextColor(hdc, ed->darkMode ? RGB(238, 238, 238) : RGB(24, 24, 24));
                SetBkColor(hdc, ed->darkMode ? RGB(32, 32, 32) : RGB(243, 243, 243));
                return reinterpret_cast<LRESULT>(ed->hBrBg);
            }
            break;

        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
            if (ed && ed->hBrEdit) {
                HDC hdc = reinterpret_cast<HDC>(wParam);
                SetTextColor(hdc, ed->darkMode ? RGB(242, 242, 242) : RGB(20, 20, 20));
                SetBkColor(hdc, ed->darkMode ? RGB(45, 45, 45) : RGB(255, 255, 255));
                return reinterpret_cast<LRESULT>(ed->hBrEdit);
            }
            break;

        case WM_APP_BLOCKS_CHANGED:
            EditorUpdatePreview(ed);
            return 0;

        case WM_APP_SELECTION_CHANGED:
            EditorSyncSelectedLengthBox(ed);
            return 0;

        case WM_COMMAND: {
            if (!ed) break;
            int id = LOWORD(wParam);
            int code = HIWORD(wParam);

            if (id == kEdPresetCombo && code == CBN_SELCHANGE && !ed->suppressEvents) {
                int sel = static_cast<int>(SendMessageW(ed->hwndCombo, CB_GETCURSEL, 0, 0));
                if (sel != CB_ERR) {
                    EditorSelectPreset(ed, sel);
                }
                return 0;
            }

            if (id == kEdPresetName && code == EN_CHANGE && !ed->suppressEvents) {
                if (!ed->presets.empty()) {
                    wchar_t buf[128]{};
                    GetWindowTextW(ed->hwndNameEdit, buf, ARRAYSIZE(buf));
                    std::wstring name = SanitizeSingleLine(buf);
                    ed->presets[static_cast<size_t>(ed->currentPreset)].name = name.empty() ? L"Preset" : name;
                }
                return 0;
            }

            if (id == kEdPresetName && code == EN_KILLFOCUS && !ed->suppressEvents) {
                EditorRefreshCombo(ed);
                return 0;
            }

            if (id == kEdLenEdit && code == EN_CHANGE && !ed->suppressEvents) {
                if (ed->strip.blocks && ed->strip.selectedIdx >= 0 &&
                    static_cast<size_t>(ed->strip.selectedIdx) < ed->strip.blocks->size()) {
                    auto& blk = (*ed->strip.blocks)[static_cast<size_t>(ed->strip.selectedIdx)];
                    if (IsRandomBlockType(blk.type)) {
                        int val = EditorGetLenInput(ed, 6);
                        blk.value = std::to_wstring(val);
                        LayoutBlockStrip(ed->hwndStrip, &ed->strip);
                        InvalidateRect(ed->hwndStrip, nullptr, FALSE);
                        EditorUpdatePreview(ed);
                    }
                }
                return 0;
            }

            if (code == BN_CLICKED) {
                if (id == kEdPresetNew) {
                    std::wstring newName = L"Preset " + std::to_wstring(ed->presets.size() + 1);
                    ed->presets.push_back({newName, {{L"alnum_upper", L"6"}}});
                    ed->currentPreset = static_cast<int>(ed->presets.size()) - 1;
                    EditorRefreshCombo(ed);
                    EditorSelectPreset(ed, ed->currentPreset);
                    SetFocus(ed->hwndNameEdit);
                    SendMessageW(ed->hwndNameEdit, EM_SETSEL, 0, -1);
                    return 0;
                }

                if (id == kEdPresetDel) {
                    if (ed->presets.size() > 1) {
                        ed->presets.erase(ed->presets.begin() + ed->currentPreset);
                        if (ed->currentPreset >= static_cast<int>(ed->presets.size())) {
                            ed->currentPreset = static_cast<int>(ed->presets.size()) - 1;
                        }
                        EditorRefreshCombo(ed);
                        EditorSelectPreset(ed, ed->currentPreset);
                    }
                    return 0;
                }

                if (id == kEdPreviewRoll) {
                    EditorUpdatePreview(ed);
                    return 0;
                }

                if (id == kEdLenDec) {
                    EditorSetLength(ed, EditorGetLenInput(ed, 6) - 1);
                    return 0;
                }

                if (id == kEdLenInc) {
                    EditorSetLength(ed, EditorGetLenInput(ed, 6) + 1);
                    return 0;
                }

                if (id >= kEdLenQuickBase && id < kEdLenQuickBase + static_cast<int>(ARRAYSIZE(kQuickLengths))) {
                    EditorSetLength(ed, kQuickLengths[id - kEdLenQuickBase]);
                    return 0;
                }

                if (id == kEdClearBlocks) {
                    if (ed->strip.blocks) {
                        ed->strip.blocks->clear();
                        ed->strip.selectedIdx = -1;
                        LayoutBlockStrip(ed->hwndStrip, &ed->strip);
                        InvalidateRect(ed->hwndStrip, nullptr, FALSE);
                        EditorUpdatePreview(ed);
                    }
                    return 0;
                }

                if (id >= kEdAddTokenBase && id < kEdAddTokenBase + static_cast<int>(ARRAYSIZE(kBlockDefs))) {
                    const auto& def = kBlockDefs[id - kEdAddTokenBase];
                    if (def.category == BlockCategory::Random) {
                        int count = EditorGetLenInput(ed, def.defaultCount);
                        EditorAddBlock(ed, def.type, std::to_wstring(count));
                    } else {
                        EditorAddBlock(ed, def.type, L"");
                    }
                    return 0;
                }

                if (id == kEdSepDash) {
                    EditorAddBlock(ed, L"text", L"-");
                    return 0;
                }
                if (id == kEdSepUnderscore) {
                    EditorAddBlock(ed, L"text", L"_");
                    return 0;
                }
                if (id == kEdSepSpace) {
                    EditorAddBlock(ed, L"text", L" ");
                    return 0;
                }
                if (id == kEdSepDot) {
                    EditorAddBlock(ed, L"text", L".");
                    return 0;
                }

                if (id == kEdAddCustomText) {
                    wchar_t buf[128]{};
                    GetWindowTextW(ed->hwndCustomText, buf, ARRAYSIZE(buf));
                    std::wstring txt = SanitizeFilenamePart(buf);
                    if (!txt.empty()) {
                        EditorAddBlock(ed, L"text", txt);
                        SetWindowTextW(ed->hwndCustomText, L"");
                    }
                    return 0;
                }

                if (id == kEdReset) {
                    ed->presets = GetDefaultPresets();
                    ed->currentPreset = 0;
                    EditorRefreshCombo(ed);
                    EditorSelectPreset(ed, 0);
                    return 0;
                }

                if (id == kEdSave || id == IDOK) {
                    ed->saved = true;
                    DestroyWindow(hwnd);
                    return 0;
                }

                if (id == kEdCancel || id == IDCANCEL) {
                    ed->saved = false;
                    DestroyWindow(hwnd);
                    return 0;
                }
            }
            break;
        }

        case DM_GETDEFID:
            return MAKELRESULT(kEdSave, DC_HASDEFID);

        case WM_CLOSE:
            if (ed) ed->saved = false;
            DestroyWindow(hwnd);
            return 0;

        case WM_DESTROY:
            if (ed) ed->hwndEditor = nullptr;
            return 0;
    }

    return DefWindowProcW(hwnd, uMsg, wParam, lParam);
}

bool RegisterEditorClasses() {
    HINSTANCE hInst = GetCurrentModuleInstance();

    WNDCLASSEXW wcStrip{};
    wcStrip.cbSize = sizeof(wcStrip);
    wcStrip.style = CS_HREDRAW | CS_VREDRAW;
    wcStrip.lpfnWndProc = BlockStripWndProc;
    wcStrip.hInstance = hInst;
    wcStrip.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcStrip.lpszClassName = kBlockStripClassName;
    if (!RegisterClassExW(&wcStrip)) {
        return false;
    }

    WNDCLASSEXW wcEd{};
    wcEd.cbSize = sizeof(wcEd);
    wcEd.style = CS_HREDRAW | CS_VREDRAW;
    wcEd.lpfnWndProc = EditorWndProc;
    wcEd.hInstance = hInst;
    wcEd.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wcEd.lpszClassName = kEditorClassName;
    if (!RegisterClassExW(&wcEd)) {
        UnregisterClassW(kBlockStripClassName, hInst);
        return false;
    }

    return true;
}

void NotifyOpenDialogsLayoutChanged();

bool OpenPresetEditor(HWND hwndOwner, DialogState* dlgState) {
    if (g_uninitializing.load()) return false;

    SyncPresetsFromStorage();

    HWND hwndTopOwner = GetAncestor(hwndOwner, GA_ROOT);
    if (!hwndTopOwner) hwndTopOwner = hwndOwner;

    EditorState ed{};
    ed.hwndOwner = hwndTopOwner;
    ed.dpi = GetWindowDpiSafe(hwndTopOwner);
    ed.darkMode = IsWindowDarkMode(hwndTopOwner);
    ed.sampleStem = (dlgState && !dlgState->originalStem.empty()) ? dlgState->originalStem : L"photo";

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        ed.presets = g_presets;
        ed.allowedSymbols = g_allowedSymbols;
        ed.currentPreset = GetClampedActivePresetIndex(ed.presets.size());
    }

    if (ed.presets.empty()) {
        ed.presets = GetDefaultPresets();
        ed.currentPreset = 0;
    }

    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN;
    DWORD exStyle = WS_EX_DLGMODALFRAME;

    RECT rcWin{0, 0, ScaleDpi(560, ed.dpi), ScaleDpi(360, ed.dpi)};
    AdjustWindowRectEx(&rcWin, style, FALSE, exStyle);
    int winW = rcWin.right - rcWin.left;
    int winH = rcWin.bottom - rcWin.top;

    RECT rcOwner{};
    GetWindowRect(hwndTopOwner, &rcOwner);
    int x = rcOwner.left + ((rcOwner.right - rcOwner.left) - winW) / 2;
    int y = rcOwner.top + ((rcOwner.bottom - rcOwner.top) - winH) / 2;

    HMONITOR hMon = MonitorFromWindow(hwndTopOwner, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    if (hMon && GetMonitorInfoW(hMon, &mi)) {
        const RECT& wa = mi.rcWork;
        x = (std::max)(static_cast<int>(wa.left), (std::min)(x, static_cast<int>(wa.right) - winW));
        y = (std::max)(static_cast<int>(wa.top), (std::min)(y, static_cast<int>(wa.bottom) - winH));
    }

    HWND hwndEd = CreateWindowExW(
        exStyle,
        kEditorClassName,
        L"Quick File Name - Preset Editor",
        style,
        x,
        y,
        winW,
        winH,
        hwndTopOwner,
        nullptr,
        GetCurrentModuleInstance(),
        &ed);
    if (!hwndEd) return false;

    RegisterActiveEditor(hwndEd);
    EnableWindow(hwndTopOwner, FALSE);
    ShowWindow(hwndEd, SW_SHOW);
    UpdateWindow(hwndEd);

    MSG msg{};
    BOOL gmRet = 1;
    while (ed.hwndEditor && IsWindow(ed.hwndEditor) &&
           (gmRet = GetMessageW(&msg, nullptr, 0, 0)) > 0) {
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
            PostMessageW(ed.hwndEditor, WM_CLOSE, 0, 0);
            continue;
        }
        if (!IsDialogMessageW(ed.hwndEditor, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    if (ed.hwndEditor && IsWindow(ed.hwndEditor)) {
        ed.saved = false;
        DestroyWindow(ed.hwndEditor);
    }
    if (gmRet == 0) {
        PostQuitMessage(static_cast<int>(msg.wParam));
    }

    UnregisterActiveEditor(hwndEd);
    if (IsWindow(hwndTopOwner)) {
        EnableWindow(hwndTopOwner, TRUE);
        SetForegroundWindow(hwndTopOwner);
    }

    if (ed.hFont) DeleteObject(ed.hFont);
    if (ed.hFontSmall) DeleteObject(ed.hFontSmall);
    if (ed.hBrBg) DeleteObject(ed.hBrBg);
    if (ed.hBrEdit) DeleteObject(ed.hBrEdit);

    if (ed.saved && !ed.presets.empty()) {
        {
            std::lock_guard<std::mutex> lock(g_settingsMutex);
            g_presets = ed.presets;
        }

        int newActive = (std::max)(0, (std::min)(ed.currentPreset, static_cast<int>(ed.presets.size()) - 1));
        g_activePresetIndex.store(newActive);

        SavePresetsToStorage(ed.presets, newActive);

        NotifyOpenDialogsLayoutChanged();
        return true;
    }

    return false;
}

// ============================================================================
// Save As Dialog Split Button & Events
// ============================================================================

std::wstring EscapeMenuText(const std::wstring& text) {
    std::wstring out;
    out.reserve(text.size() + 4);
    for (wchar_t ch : text) {
        if (ch == L'&') {
            out += L"&&";
        } else {
            out.push_back(ch);
        }
    }
    return out;
}

void UpdateDiceTooltip(DialogState* state) {
    if (!state || !state->hwndTooltip || !state->hwndParent || !state->hwndDiceBtn) return;
    if (!IsWindow(state->hwndTooltip)) return;

    std::wstring tipText = L"Generate file name (" + GetActivePresetName() + L")";
    TOOLINFOW ti{};
    ti.cbSize = sizeof(TOOLINFOW);
    ti.hwnd = state->hwndParent;
    ti.uId = reinterpret_cast<UINT_PTR>(state->hwndDiceBtn);
    ti.lpszText = const_cast<LPWSTR>(tipText.c_str());

    SendMessageW(state->hwndTooltip, TTM_UPDATETIPTEXTW, 0, reinterpret_cast<LPARAM>(&ti));
}

void ShowPresetMenu(HWND hwndOwner, DialogState* state) {
    if (!state || !state->hwndDiceBtn || !state->pfd) return;

    SyncPresetsFromStorage();

    std::vector<std::wstring> presetNames;
    int activeIdx = 0;
    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        activeIdx = GetClampedActivePresetIndex(g_presets.size());
        presetNames.reserve(g_presets.size());
        for (const auto& p : g_presets) {
            presetNames.push_back(p.name);
        }
    }

    if (presetNames.empty()) return;

    HMENU hMenu = CreatePopupMenu();
    if (!hMenu) return;

    for (size_t i = 0; i < presetNames.size(); ++i) {
        std::wstring label = EscapeMenuText(presetNames[i]);
        AppendMenuW(hMenu, MF_STRING, kMenuIdPresetBase + static_cast<UINT>(i), label.c_str());
    }

    CheckMenuRadioItem(
        hMenu,
        kMenuIdPresetBase,
        kMenuIdPresetBase + static_cast<UINT>(presetNames.size() - 1),
        kMenuIdPresetBase + static_cast<UINT>(activeIdx),
        MF_BYCOMMAND);

    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING, kMenuIdEditPresets, L"Edit Presets...");

    RECT rcBtn{};
    GetWindowRect(state->hwndDiceBtn, &rcBtn);

    TPMPARAMS tpm{};
    tpm.cbSize = sizeof(tpm);
    tpm.rcExclude = rcBtn;

    UINT cmd = static_cast<UINT>(TrackPopupMenuEx(
        hMenu,
        TPM_LEFTALIGN | TPM_TOPALIGN | TPM_RETURNCMD | TPM_RIGHTBUTTON,
        rcBtn.left,
        rcBtn.bottom,
        hwndOwner,
        &tpm));

    DestroyMenu(hMenu);

    if (cmd == kMenuIdEditPresets) {
        if (OpenPresetEditor(hwndOwner, state)) {
            UpdateDiceTooltip(state);
            ApplyRandomName(state->pfd, state->originalStem);
        }
        return;
    }

    if (cmd >= kMenuIdPresetBase && cmd < kMenuIdPresetBase + static_cast<UINT>(presetNames.size())) {
        int selectedIdx = static_cast<int>(cmd - kMenuIdPresetBase);
        g_activePresetIndex.store(selectedIdx);
        Wh_SetIntValue(kActivePresetStorageKey, selectedIdx);
        UpdateDiceTooltip(state);
        ApplyRandomName(state->pfd, state->originalStem);
    }
}

void PositionDiceButton(DialogState* state) {
    if (!state || !state->hwndParent || !state->hwndSave || !state->hwndDiceBtn) return;
    if (!IsWindow(state->hwndSave) || !IsWindow(state->hwndDiceBtn)) return;

    RECT rcSave{};
    if (!GetWindowRect(state->hwndSave, &rcSave)) return;
    MapWindowPoints(HWND_DESKTOP, state->hwndParent, reinterpret_cast<LPPOINT>(&rcSave), 2);

    int btnH = rcSave.bottom - rcSave.top;
    if (btnH <= 0) return;

    UINT dpi = GetWindowDpiSafe(state->hwndParent);
    int splitW = GetSplitAreaWidth(state->hwndDiceBtn, dpi);
    int minBtnW = btnH + splitW;
    int configuredW = g_buttonWidth.load();
    int btnW = (configuredW > 0)
                   ? (std::max)(minBtnW, ScaleDpi(configuredW, dpi))
                   : minBtnW;

    int gap = ScaleDpi(8, dpi);
    HWND hwndCancel = GetDlgItem(state->hwndParent, IDCANCEL);
    if (hwndCancel && IsWindow(hwndCancel)) {
        RECT rcCancel{};
        if (GetWindowRect(hwndCancel, &rcCancel)) {
            MapWindowPoints(HWND_DESKTOP, state->hwndParent, reinterpret_cast<LPPOINT>(&rcCancel), 2);
            int measuredGap = rcCancel.left - rcSave.right;
            if (measuredGap > 0 && measuredGap < btnH * 2) {
                gap = measuredGap;
            }
        }
    }

    int x = rcSave.left - gap - btnW;
    int y = rcSave.top;

    HWND insertAfter = GetWindow(state->hwndSave, GW_HWNDPREV);
    if (!insertAfter || insertAfter == state->hwndDiceBtn) {
        insertAfter = HWND_TOP;
    }

    SetWindowPos(
        state->hwndDiceBtn,
        insertAfter,
        x,
        y,
        btnW,
        btnH,
        SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

LRESULT CALLBACK SaveBtnSubclassProc(
    HWND hwnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam,
    UINT_PTR uIdSubclass,
    DWORD_PTR dwRefData
) {
    auto* state = reinterpret_cast<DialogState*>(dwRefData);

    if (uMsg == WM_WINDOWPOSCHANGED) {
        LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
        PositionDiceButton(state);
        return res;
    }

    if (uMsg == WM_NCDESTROY) {
        if (state) {
            state->hwndSave = nullptr;
        }
        RemoveWindowSubclass(hwnd, SaveBtnSubclassProc, uIdSubclass);
    }

    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

void CleanupDialogState(DialogState* state, bool destroyControls) {
    if (!state) return;

    UnregisterActiveDialog(state->hwndParent);

    if (state->hwndSave && IsWindow(state->hwndSave)) {
        RemoveWindowSubclass(state->hwndSave, SaveBtnSubclassProc, kSaveBtnSubclassId);
    }

    if (destroyControls) {
        if (state->hwndTooltip && IsWindow(state->hwndTooltip)) {
            DestroyWindow(state->hwndTooltip);
        }
        if (state->hwndDiceBtn && IsWindow(state->hwndDiceBtn)) {
            DestroyWindow(state->hwndDiceBtn);
        }
    }

    if (state->pfd && state->adviseCookie != 0) {
        state->pfd->Unadvise(state->adviseCookie);
        state->adviseCookie = 0;
    }

    if (state->pfd) {
        state->pfd->Release();
        state->pfd = nullptr;
    }

    delete state;
}

LRESULT CALLBACK ParentSubclassProc(
    HWND hwnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam,
    UINT_PTR uIdSubclass,
    DWORD_PTR dwRefData
) {
    auto* state = reinterpret_cast<DialogState*>(dwRefData);

    if (g_cleanupMsg != 0 && uMsg == g_cleanupMsg) {
        RemoveWindowSubclass(hwnd, ParentSubclassProc, uIdSubclass);
        CleanupDialogState(state, true);
        return 0;
    }

    if (g_updateLayoutMsg != 0 && uMsg == g_updateLayoutMsg) {
        PositionDiceButton(state);
        UpdateDiceTooltip(state);
        if (state && state->hwndDiceBtn && IsWindow(state->hwndDiceBtn)) {
            InvalidateRect(state->hwndDiceBtn, nullptr, TRUE);
        }
        return 0;
    }

    switch (uMsg) {
        case WM_COMMAND:
            if (LOWORD(wParam) == kCtrlIdGenerate && HIWORD(wParam) == BN_CLICKED && state && state->pfd) {
                ApplyRandomName(state->pfd, state->originalStem);
                return 0;
            }
            break;

        case WM_NOTIFY: {
            auto* nmhdr = reinterpret_cast<NMHDR*>(lParam);
            if (state && nmhdr && nmhdr->hwndFrom == state->hwndDiceBtn) {
                if (nmhdr->code == BCN_DROPDOWN) {
                    if (g_uninitializing.load()) {
                        return 0;
                    }
                    ++g_dropdownDepth;
                    ShowPresetMenu(hwnd, state);
                    --g_dropdownDepth;
                    return 0;
                }
                if (nmhdr->code == NM_CUSTOMDRAW) {
                    auto* cd = reinterpret_cast<NMCUSTOMDRAW*>(lParam);
                    if (cd->dwDrawStage == CDDS_PREPAINT) {
                        return CDRF_NOTIFYPOSTPAINT;
                    }
                    if (cd->dwDrawStage == CDDS_POSTPAINT) {
                        RECT rcIcon = cd->rc;
                        UINT dpi = GetWindowDpiSafe(state->hwndDiceBtn);
                        int splitW = GetSplitAreaWidth(state->hwndDiceBtn, dpi);
                        if (rcIcon.right - rcIcon.left > splitW + 8) {
                            rcIcon.right -= splitW;
                        }
                        DrawDiceIcon(cd->hdc, rcIcon, (cd->uItemState & CDIS_DISABLED) != 0);
                        return CDRF_DODEFAULT;
                    }
                }
            }
            break;
        }

        case WM_SIZE:
        case WM_SHOWWINDOW:
        case WM_DPICHANGED: {
            LRESULT res = DefSubclassProc(hwnd, uMsg, wParam, lParam);
            PositionDiceButton(state);
            return res;
        }

        case WM_NCDESTROY: {
            RemoveWindowSubclass(hwnd, ParentSubclassProc, uIdSubclass);
            CleanupDialogState(state, false);
            return DefSubclassProc(hwnd, uMsg, wParam, lParam);
        }
    }

    return DefSubclassProc(hwnd, uMsg, wParam, lParam);
}

BOOL CALLBACK FindSaveButtonEnumProc(HWND child, LPARAM lp) {
    if (GetDlgCtrlID(child) == IDOK) {
        wchar_t cls[32]{};
        if (GetClassNameW(child, cls, ARRAYSIZE(cls)) && _wcsicmp(cls, L"Button") == 0) {
            *reinterpret_cast<HWND*>(lp) = child;
            return FALSE;
        }
    }
    return TRUE;
}

HWND FindSaveButton(HWND hwndDlg) {
    HWND hwndSave = GetDlgItem(hwndDlg, IDOK);
    if (hwndSave) return hwndSave;

    HWND found = nullptr;
    EnumChildWindows(hwndDlg, FindSaveButtonEnumProc, reinterpret_cast<LPARAM>(&found));
    return found;
}

HWND CreateDiceTooltip(HWND hwndParent, HWND hwndBtn) {
    HWND hwndTip = CreateWindowExW(
        WS_EX_TOPMOST,
        TOOLTIPS_CLASSW,
        nullptr,
        WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        hwndParent,
        nullptr,
        nullptr,
        nullptr);
    if (!hwndTip) return nullptr;

    std::wstring tipText = L"Generate file name (" + GetActivePresetName() + L")";

    TOOLINFOW ti{};
    ti.cbSize = sizeof(TOOLINFOW);
    ti.uFlags = TTF_IDISHWND | TTF_SUBCLASS;
    ti.hwnd = hwndParent;
    ti.uId = reinterpret_cast<UINT_PTR>(hwndBtn);
    ti.lpszText = const_cast<LPWSTR>(tipText.c_str());

    if (!SendMessageW(hwndTip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti))) {
        ti.cbSize = TTTOOLINFOW_V1_SIZE;
        SendMessageW(hwndTip, TTM_ADDTOOLW, 0, reinterpret_cast<LPARAM>(&ti));
    }

    return hwndTip;
}

bool AttachDiceButton(IFileDialog* pfd, DWORD adviseCookie, const std::wstring& originalStem) {
    if (!pfd) return false;

    IOleWindow* pOleWin = nullptr;
    if (FAILED(pfd->QueryInterface(IID_PPV_ARGS(&pOleWin))) || !pOleWin) return false;

    HWND hwndDlg = nullptr;
    HRESULT hr = pOleWin->GetWindow(&hwndDlg);
    pOleWin->Release();
    if (FAILED(hr) || !hwndDlg || !IsWindow(hwndDlg)) return false;

    HWND hwndSave = FindSaveButton(hwndDlg);
    if (!hwndSave) return false;

    HWND hwndParent = GetParent(hwndSave);
    if (!hwndParent) hwndParent = hwndDlg;

    if (GetDlgItem(hwndParent, static_cast<int>(kCtrlIdGenerate))) {
        return false;
    }

    HWND hwndBtn = CreateWindowExW(
        0,
        L"BUTTON",
        L"",
        WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_SPLITBUTTON,
        0,
        0,
        72,
        24,
        hwndParent,
        reinterpret_cast<HMENU>(static_cast<UINT_PTR>(kCtrlIdGenerate)),
        nullptr,
        nullptr);
    if (!hwndBtn) return false;

    if (HFONT hFont = reinterpret_cast<HFONT>(SendMessageW(hwndSave, WM_GETFONT, 0, 0))) {
        SendMessageW(hwndBtn, WM_SETFONT, reinterpret_cast<WPARAM>(hFont), FALSE);
    }

    if (IsWindowDarkMode(hwndDlg)) {
        SetWindowTheme(hwndBtn, L"DarkMode_Explorer", nullptr);
    }

    auto* state = new DialogState();
    state->pfd = pfd;
    state->pfd->AddRef();
    state->adviseCookie = adviseCookie;
    state->hwndParent = hwndParent;
    state->hwndSave = hwndSave;
    state->hwndDiceBtn = hwndBtn;
    state->hwndTooltip = CreateDiceTooltip(hwndParent, hwndBtn);
    state->originalStem = originalStem;

    if (!SetWindowSubclass(hwndParent, ParentSubclassProc, kParentSubclassId, reinterpret_cast<DWORD_PTR>(state))) {
        CleanupDialogState(state, true);
        return false;
    }

    SetWindowSubclass(hwndSave, SaveBtnSubclassProc, kSaveBtnSubclassId, reinterpret_cast<DWORD_PTR>(state));
    RegisterActiveDialog(hwndParent);
    PositionDiceButton(state);
    return true;
}

class QuickSaveEventHandler final : public IFileDialogEvents {
public:
    QuickSaveEventHandler()
        : m_refCount(1),
          m_adviseCookie(0),
          m_capturedOriginal(false),
          m_buttonAttached(false),
          m_autoApplied(false) {}

    void SetAdviseCookie(DWORD cookie) {
        m_adviseCookie = cookie;
    }

    // IUnknown
    STDMETHODIMP QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (IsEqualIID(riid, IID_IUnknown) || IsEqualIID(riid, IID_IFileDialogEvents)) {
            *ppv = static_cast<IFileDialogEvents*>(this);
            AddRef();
            return S_OK;
        }
        *ppv = nullptr;
        return E_NOINTERFACE;
    }

    STDMETHODIMP_(ULONG) AddRef() override {
        return InterlockedIncrement(&m_refCount);
    }

    STDMETHODIMP_(ULONG) Release() override {
        ULONG count = InterlockedDecrement(&m_refCount);
        if (count == 0) {
            delete this;
        }
        return count;
    }

    // IFileDialogEvents
    STDMETHODIMP OnFileOk(IFileDialog*) override { return E_NOTIMPL; }
    STDMETHODIMP OnFolderChanging(IFileDialog*, IShellItem*) override { return E_NOTIMPL; }
    STDMETHODIMP OnSelectionChange(IFileDialog*) override { return E_NOTIMPL; }
    STDMETHODIMP OnShareViolation(IFileDialog*, IShellItem*, FDE_SHAREVIOLATION_RESPONSE*) override { return E_NOTIMPL; }
    STDMETHODIMP OnTypeChange(IFileDialog*) override { return E_NOTIMPL; }
    STDMETHODIMP OnOverwrite(IFileDialog*, IShellItem*, FDE_OVERWRITE_RESPONSE*) override { return E_NOTIMPL; }

    STDMETHODIMP OnFolderChange(IFileDialog* pfd) override {
        AddRef();
        if (!m_capturedOriginal) {
            m_capturedOriginal = true;
            SyncPresetsFromStorage();
            m_originalStem = ExtractCurrentStem(pfd);
        }
        if (!m_buttonAttached) {
            m_buttonAttached = true;
            if (!AttachDiceButton(pfd, m_adviseCookie, m_originalStem)) {
                if (m_adviseCookie != 0) {
                    DWORD cookie = m_adviseCookie;
                    m_adviseCookie = 0;
                    pfd->Unadvise(cookie);
                }
            }
        }
        if (!m_autoApplied && g_autoMode.load()) {
            m_autoApplied = true;
            ApplyRandomName(pfd, m_originalStem);
        }
        Release();
        return S_OK;
    }

private:
    ~QuickSaveEventHandler() = default;
    LONG m_refCount;
    DWORD m_adviseCookie;
    bool m_capturedOriginal;
    bool m_buttonAttached;
    bool m_autoApplied;
    std::wstring m_originalStem;
};

using CoCreateInstance_t = decltype(&CoCreateInstance);
CoCreateInstance_t CoCreateInstance_Original = nullptr;

HRESULT WINAPI CoCreateInstance_Hook(
    REFCLSID rclsid,
    LPUNKNOWN pUnkOuter,
    DWORD dwClsContext,
    REFIID riid,
    LPVOID* ppv
) {
    HRESULT hr = CoCreateInstance_Original(rclsid, pUnkOuter, dwClsContext, riid, ppv);
    if (!g_uninitializing.load() && SUCCEEDED(hr) && ppv && *ppv && IsEqualCLSID(rclsid, CLSID_FileSaveDialog)) {
        IFileDialog* pfd = nullptr;
        if (SUCCEEDED(static_cast<IUnknown*>(*ppv)->QueryInterface(IID_PPV_ARGS(&pfd)))) {
            auto* handler = new QuickSaveEventHandler();
            DWORD cookie = 0;
            if (SUCCEEDED(pfd->Advise(handler, &cookie))) {
                handler->SetAdviseCookie(cookie);
            }
            handler->Release();
            pfd->Release();
        }
    }
    return hr;
}

void LoadSettings() {
    g_autoMode.store(Wh_GetIntSetting(L"autoMode") != 0);

    int width = Wh_GetIntSetting(L"buttonWidth");
    g_buttonWidth.store((width >= 0 && width <= 400) ? width : 72);

    WindhawkUtils::StringSetting rawSymbols = WindhawkUtils::StringSetting::make(L"allowedSymbols");
    std::wstring symbols = SanitizeFilenamePart(rawSymbols.get());

    {
        std::lock_guard<std::mutex> lock(g_settingsMutex);
        g_allowedSymbols = symbols.empty() ? L"-_!@#$%&()+=[];," : std::move(symbols);
    }

    SyncPresetsFromStorage();
}

void NotifyOpenDialogsLayoutChanged() {
    std::vector<HWND> dialogs;
    {
        std::lock_guard<std::mutex> lock(g_dialogsMutex);
        dialogs = g_activeDialogs;
    }

    for (HWND hwnd : dialogs) {
        if (IsWindow(hwnd)) {
            PostMessageW(hwnd, g_updateLayoutMsg, 0, 0);
        }
    }
}

void UnregisterEditorClasses() {
    HINSTANCE hInst = GetCurrentModuleInstance();
    UnregisterClassW(kEditorClassName, hInst);
    UnregisterClassW(kBlockStripClassName, hInst);
}

}  // namespace

BOOL Wh_ModInit() {
    g_cleanupMsg = RegisterWindowMessageW(L"Windhawk_QuickFileName_Cleanup");
    g_updateLayoutMsg = RegisterWindowMessageW(L"Windhawk_QuickFileName_UpdateLayout");

    if (!RegisterEditorClasses()) {
        return FALSE;
    }

    LoadSettings();

    HMODULE combase = GetModuleHandleW(L"combase.dll");
    auto pCoCreateInstance = combase
        ? reinterpret_cast<CoCreateInstance_t>(GetProcAddress(combase, "CoCreateInstance"))
        : nullptr;
    if (!pCoCreateInstance ||
        !WindhawkUtils::SetFunctionHook(
            pCoCreateInstance,
            CoCreateInstance_Hook,
            &CoCreateInstance_Original)) {
        UnregisterEditorClasses();
        return FALSE;
    }

    return TRUE;
}

void Wh_ModUninit() {
    g_uninitializing.store(true);

    std::vector<HWND> dialogs;
    std::vector<HWND> editors;
    {
        std::lock_guard<std::mutex> lock(g_dialogsMutex);
        dialogs = g_activeDialogs;
        editors = g_activeEditors;
    }

    for (HWND hwnd : dialogs) {
        if (IsWindow(hwnd)) {
            SendMessageW(hwnd, WM_CANCELMODE, 0, 0);
        }
    }

    auto closeEditors = [](const std::vector<HWND>& list) {
        for (HWND hwndEd : list) {
            if (IsWindow(hwndEd)) {
                HWND hwndOwner = GetWindow(hwndEd, GW_OWNER);
                SendMessageW(hwndEd, WM_CLOSE, 0, 0);
                if (hwndOwner && IsWindow(hwndOwner)) {
                    PostMessageW(hwndOwner, WM_NULL, 0, 0);
                }
            }
        }
    };

    closeEditors(editors);

    while (g_dropdownDepth.load() > 0) {
        std::vector<HWND> remainingEditors;
        {
            std::lock_guard<std::mutex> lock(g_dialogsMutex);
            remainingEditors = g_activeEditors;
        }
        if (!remainingEditors.empty()) {
            closeEditors(remainingEditors);
        }
        Sleep(10);
    }

    {
        std::lock_guard<std::mutex> lock(g_dialogsMutex);
        dialogs = g_activeDialogs;
    }

    for (HWND hwnd : dialogs) {
        if (IsWindow(hwnd)) {
            SendMessageW(hwnd, g_cleanupMsg, 0, 0);
        }
    }

    UnregisterEditorClasses();
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    NotifyOpenDialogsLayoutChanged();
}
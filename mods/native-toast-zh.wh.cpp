// ==WindhawkMod==
// @id              native-toast-zh
// @name            Chinese verification codes in Windows notifications
// @name:zh-CN      原生通知中文验证码
// @description     Recognize common Chinese verification messages using the built-in Windows copy button on supported Windows 11 x64 builds
// @description:zh-CN 为本机 Windows 通知的内置复制按钮补充中文语序。按钮、通知和复制动作均由系统提供。
// @version         1.2.0
// @author          TIANLI0
// @github          https://github.com/TIANLI0
// @homepage        https://github.com/TIANLI0/WinNotice
// @license         GPL-3.0
// @architecture    amd64
// @include         ShellExperienceHost.exe
// @compilerOptions -lcrypt32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Chinese verification codes in Windows notifications

Add common Chinese phrases to the Windows notification classifier so that Windows can offer its own copy button. The title, body and app actions stay intact. Windows copies the digits only when you press the button. The mod does not access the clipboard or notification history.

![Windows copy action with a synthetic Chinese message](https://raw.githubusercontent.com/TIANLI0/WinNotice/3b91e4265ba4423074a3842d8ba58e423507fc18/docs/media/native-copy.png)

**Limited compatibility.** Supports only the verified x64 NotificationIntelligencePlatform.dll version 10.0.26100.10280. Other builds are intentionally rejected, including updates where the internal layout changed. Check [compatibility](https://github.com/TIANLI0/WinNotice/blob/main/docs/testing.md) before installing. This works with Windows banners, not popups drawn inside chat apps.

Single runs of 4–8 digits are supported in phrases such as 您的验证码是 045690. Multiple numbers may be ambiguous. Check the source and the digits before copying. With **Test messages only** enabled, include 本机模拟 in the message.

## 原生通知中文验证码

只为 Windows 内置的通知识别器转换中文关键词，其他文本由系统按原路径处理。不改通知内容或样式，不发送替代通知，不访问历史记录，不操作剪贴板。请自行核对要复制的数字。

仅支持本机已验证的 Windows x64 组件。系统更新导致组件变化时，扩展自动停止加载。没有按钮时请先检查是否为 Windows 系统通知，以及同应用英文验证码是否能显示复制按钮。应用自绘的消息窗口不在此范围内。关闭此模组即可恢复原来的系统识别规则。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- language:
  - testOnly: false
    $name: Test messages only
    $name:zh-CN: 仅测试
    $description: Only adapt Chinese messages containing 本机模拟.
    $description:zh-CN: 开启时，仅为含有“本机模拟”字样的通知启用中文句式。
  $name: Chinese messages
  $name:zh-CN: 中文识别
*/
// ==/WindhawkModSettings==

#include <wincrypt.h>
#include <windows.h>
#include <atomic>
#include <cstdint>
#include <string_view>

// No database, clipboard, telemetry, network, UI or payload hooks. Only adapt
// the classifier's vocabulary lookup and two grammar predicates. The
// original classifier owns its output; this module never inspects that value.
namespace ZhToast {
using View = std::wstring_view;
constexpr size_t kMax = 4096;
static bool numeric(wchar_t c) {
    return (c >= L'0' && c <= L'9') || (c >= L'０' && c <= L'９');
}
static bool word(wchar_t c) {
    return (c >= L'a' && c <= L'z') || (c >= L'A' && c <= L'Z');
}
static bool space(wchar_t c) {
    return c == L' ' || c == L'\t' || c == L'\n' || c == L'\r' || c == 0xa0 ||
           c == 0x3000;
}
static bool in(wchar_t c, View set) {
    return set.find(c) != View::npos;
}
struct Scratch {
    wchar_t line[kMax + 80];
    size_t length = 0;
    ~Scratch() {
        if (length)
            SecureZeroMemory(line, (length + 1) * sizeof(wchar_t));
    }
    void add(View s) {
        for (auto c : s) {
            if (c >= L'０' && c <= L'９')
                c -= 0xfee0;
            if (c == L'。')
                c = L'.';
            if (c == L'，')
                c = L',';
            line[length++] = c;
        }
        line[length] = 0;
    }
};

// Keep all digits in their original order. A four-to-eight-digit numeric
// boundary check rules out common dates, monetary amounts and phone numbers.
static bool translate(View s,
                      bool post,
                      bool testOnly,
                      Scratch& adapted,
                      size_t* termIndex = nullptr) {
    if (s.empty() || s.size() > kMax ||
        (testOnly && s.find(L"本机模拟") == View::npos))
        return false;
    constexpr View terms[] = {
        L"验证码",   L"驗證碼",  L"动态口令",   L"動態口令",   L"动态码",
        L"動態碼",   L"校验码",  L"校驗碼",     L"认证码",     L"認證碼",
        L"登录码",   L"登入碼",  L"一次性密码", L"一次性密碼", L"一次性口令",
        L"验证代码", L"驗證代碼"};
    size_t start = View::npos, end = 0;
    for (auto t : terms) {
        auto i = s.find(t);
        if (i == View::npos)
            continue;
        if (start != View::npos || s.find(t, i + t.size()) != View::npos)
            return false;
        start = i;
        end = i + t.size();
    }
    if (start == View::npos || s.find(L"code") != View::npos ||
        s.find(L"otp") != View::npos)
        return false;
    size_t first = 0, last = 0;
    if (!post) {
        size_t i = end;
        while (i < s.size() && space(s[i]))
            ++i;
        if (i < s.size() && in(s[i], L"是为為"))
            ++i;
        while (i < s.size() && space(s[i]))
            ++i;
        if (i < s.size() && in(s[i], L":："))
            ++i;
        while (i < s.size() && (space(s[i]) || in(s[i], L"【[「『（(")))
            ++i;
        first = i;
        while (i < s.size() && numeric(s[i]))
            ++i;
        last = i;
    } else {
        size_t i = start;
        while (i && space(s[i - 1]))
            --i;
        constexpr View suffixes[] = {L"是您的", L"是你的", L"为您的", L"為您的",
                                     L"是",     L"为",     L"為"};
        bool found = false;
        for (auto t : suffixes)
            if (i >= t.size() && s.substr(i - t.size(), t.size()) == t) {
                i -= t.size();
                found = true;
                break;
            }
        if (!found)
            return false;
        while (i && space(s[i - 1]))
            --i;
        last = i;
        while (i && numeric(s[i - 1]))
            --i;
        first = i;
    }
    if (last - first < 4 || last - first > 8)
        return false;
    if (first && (word(s[first - 1]) || in(s[first - 1], L"+.-/")))
        return false;
    if (last < s.size() &&
        (word(s[last]) || in(s[last], L"元年月日分秒点%％块時时折")))
        return false;
    if (last + 1 < s.size() && in(s[last], L"./-:") && numeric(s[last + 1]))
        return false;
    // If there is another candidate-shaped number, decline the adaptation.
    for (size_t i = 0; i < s.size();) {
        if (!numeric(s[i])) {
            ++i;
            continue;
        }
        size_t p = i;
        while (i < s.size() && numeric(s[i]))
            ++i;
        if (p != first && i - p >= 4)
            return false;
    }
    if (termIndex)
        *termIndex = start;
    if (post) {
        adapted.add(s.substr(0, last));
        adapted.add(L" is your verification code");
        adapted.add(s.substr(end));
    } else {
        adapted.add(s.substr(0, start));
        adapted.add(start ? L" your verification code is "
                          : L"your verification code is ");
        adapted.add(s.substr(first));
    }
    return true;
}

#ifndef ZH_PREDICATE_TEST
// This verified x64 Windows component uses the MSVC release wstring ABI.
// The temporary input is borrowed for one synchronous call. Never destroy,
// retain, write to, or substitute the classifier's return buffer.
struct NativeSentence {
    union {
        const wchar_t* data;
        wchar_t small[8];
    };
    size_t size;
    size_t capacity;
};
static_assert(sizeof(NativeSentence) == 32);
using Predicate = void* (*)(void*, const NativeSentence*);
static Predicate prefix = nullptr, postfix = nullptr;
static std::atomic<bool> test{true};
static HMODULE component = nullptr;

// Only this component's single English vocabulary lookup is localized.
// All unrelated substring searches, including other callers in the same
// module, always delegate without reading either string.
using Search =
    size_t (*)(const wchar_t*, size_t, size_t, const wchar_t*, size_t);
static Search originalSearch = nullptr;
// Only match the "verification" entry from the vocabulary owned by this
// exact system component. MSVC folded the unused offset parameter to a constant
// in that call site. Its register has no defined value and must not be tested.
static const wchar_t* verificationWord = nullptr;
static const wchar_t* vocabulary(HMODULE h) {
    auto bounds =
        reinterpret_cast<const NativeSentence* const*>((BYTE*)h + 0x33110);
    if (!bounds[0] || !bounds[1] || bounds[1] - bounds[0] != 5)
        return nullptr;
    const auto& w = bounds[0][1];
    if (w.size != 12 || w.capacity < w.size || !w.data ||
        View(w.data, 12) != L"verification")
        return nullptr;
    return w.data;
}
static size_t lookup(const wchar_t* data,
                     size_t n,
                     size_t start,
                     const wchar_t* needle,
                     size_t len) {
    auto result = originalSearch(data, n, start, needle, len);
    if (needle != verificationWord || result != View::npos || !data ||
        n > kMax || !needle || len != 12 ||
        View(needle, len) != L"verification")
        return result;
    Scratch translated;
    size_t position = View::npos;
    const View s(data, n);
    bool gate = test.load();
    if (translate(s, false, gate, translated, &position) ||
        translate(s, true, gate, translated, &position))
        return position;
    return result;
}
template <bool Post>
static void* bridge(void* result, const NativeSentence* arg) {
    Predicate original = Post ? postfix : prefix;
    if (!arg || arg->size > kMax || arg->size > arg->capacity || arg->size < 6)
        return original(result, arg);
    auto* str = arg->capacity < 8 ? arg->small : arg->data;
    if (!str)
        return original(result, arg);
    Scratch scratch;
    if (!translate(View(str, arg->size), Post, test.load(), scratch))
        return original(result, arg);
    NativeSentence view{};
    view.data = scratch.line;
    view.size = scratch.length;
    view.capacity = ARRAYSIZE(scratch.line) - 1;
    return original(result, &view);
}
static bool isSupported(HMODULE h, const wchar_t* expected) {
    WCHAR file[MAX_PATH]{};
    if (!GetModuleFileNameW(h, file, ARRAYSIZE(file)) ||
        _wcsicmp(file, expected))
        return false;
    HANDLE input =
        CreateFileW(file, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE,
                    nullptr, OPEN_EXISTING, 0, nullptr);
    if (input == INVALID_HANDLE_VALUE)
        return false;
    bool matched = false;
    if (GetFileSize(input, nullptr) == 229376) {
        HANDLE mapping =
            CreateFileMappingW(input, nullptr, PAGE_READONLY, 0, 0, nullptr);
        if (mapping) {
            auto raw =
                (const BYTE*)MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0);
            if (raw) {
                BYTE digest[32]{};
                DWORD n = sizeof digest;
                static const BYTE expectedHash[] = {
                    0x24, 0xCB, 0x4B, 0xCD, 0x79, 0xE1, 0xCD, 0xD4,
                    0x46, 0x44, 0x34, 0x3B, 0xDB, 0xBF, 0x45, 0x33,
                    0x09, 0x84, 0x98, 0xAF, 0xCC, 0x59, 0xBB, 0xB7,
                    0xA6, 0x78, 0x76, 0xD0, 0x47, 0x66, 0xFE, 0xE5};
                matched = CryptHashCertificate2(L"SHA256", 0, nullptr, raw,
                                                229376, digest, &n) &&
                          n == sizeof expectedHash &&
                          memcmp(digest, expectedHash, n) == 0;
                UnmapViewOfFile(raw);
            }
            CloseHandle(mapping);
        }
    }
    CloseHandle(input);
    if (!matched)
        return false;
    auto base = (BYTE*)h;
    auto nt = (IMAGE_NT_HEADERS64*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    if (nt->FileHeader.Machine != IMAGE_FILE_MACHINE_AMD64 ||
        nt->FileHeader.TimeDateStamp != 0x09C077F0 ||
        nt->OptionalHeader.SizeOfImage != 233472)
        return false;
    // Check loaded PDB identity too (important while servicing Windows).
    auto dd = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_DEBUG];
    if (!dd.VirtualAddress || dd.VirtualAddress + dd.Size > 233472)
        return false;
    auto entries = (IMAGE_DEBUG_DIRECTORY*)(base + dd.VirtualAddress);
    constexpr GUID guid = {0x70347E4F,
                           0xA8C5,
                           0x9338,
                           {0xB8, 0x19, 0x4D, 0x9D, 0xF3, 0x60, 0xB3, 0x11}};
    for (DWORD i = 0; i < dd.Size / sizeof(*entries); ++i) {
        auto& it = entries[i];
        if (it.Type != IMAGE_DEBUG_TYPE_CODEVIEW || it.SizeOfData < 24 ||
            it.AddressOfRawData > 233472 - 24)
            continue;
        auto cv = base + it.AddressOfRawData;
        if (!memcmp(cv, "RSDS", 4) && !memcmp(cv + 4, &guid, 16))
            return true;
    }
    return false;
}
#endif
}  // namespace ZhToast

#ifndef ZH_PREDICATE_TEST
void Wh_ModSettingsChanged() {
    ZhToast::test.store(Wh_GetIntSetting(L"language.testOnly") != 0);
}
BOOL Wh_ModInit() {
    using namespace ZhToast;
    WCHAR process[MAX_PATH]{}, file[MAX_PATH]{};
    if (!GetModuleFileNameW(nullptr, process, ARRAYSIZE(process)))
        return FALSE;
    auto name = wcsrchr(process, L'\\');
    if (!name || _wcsicmp(name + 1, L"ShellExperienceHost.exe"))
        return FALSE;
    auto n = GetSystemDirectoryW(file, ARRAYSIZE(file));
    if (!n || n >= ARRAYSIZE(file) - 40)
        return FALSE;
    wcscat_s(file, L"\\NotificationIntelligencePlatform.dll");
    component = LoadLibraryExW(file, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!component)
        return FALSE;
    if (!isSupported(component, file)) {
        FreeLibrary(component);
        component = nullptr;
        return FALSE;
    }
    Wh_ModSettingsChanged();
    // Exact symbols from the matching Microsoft PDB for this component only.
    // EvaluateIsPrefix and EvaluateIsPostfix. No guesses on any other version.
    verificationWord = vocabulary(component);
    if (!verificationWord) {
        FreeLibrary(component);
        component = nullptr;
        return FALSE;
    }
    if (!Wh_SetFunctionHook((BYTE*)component + 129116, (void*)lookup,
                            (void**)&originalSearch) ||
        !Wh_SetFunctionHook((BYTE*)component + 134140, (void*)bridge<false>,
                            (void**)&prefix) ||
        !Wh_SetFunctionHook((BYTE*)component + 133464, (void*)bridge<true>,
                            (void**)&postfix)) {
        FreeLibrary(component);
        component = nullptr;
        return FALSE;
    }
    return TRUE;
}
void Wh_ModUninit() {
    if (ZhToast::component)
        FreeLibrary(ZhToast::component);
}
#endif

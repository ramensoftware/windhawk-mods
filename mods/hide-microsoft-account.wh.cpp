// ==WindhawkMod==
// @id              hide-microsoft-account
// @name            Hide Microsoft Account
// @description     Settings and Start look like a local account: your name shows as "user", your email is hidden and your picture is the blank default one
// @version         1.0
// @author          akilluminati47
// @github          https://github.com/akilluminati47
// @include         SystemSettings.exe
// @include         StartMenuExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshcore -lshlwapi -lnetapi32 -lsecur32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Hide Microsoft Account

When you sign in to Windows with a Microsoft account, the Settings app and the
Start menu show your name, your email address and your account picture. This
mod makes them look like a plain local account instead:

- your name shows as **user**
- your email shows as **Local Account**
- your picture is the blank default Windows user picture

![Settings with the mod on](https://raw.githubusercontent.com/akilluminati47/hide-microsoft-account/main/screenshot.png)

All three can be changed in the mod's settings: type any name, any text for
the email line (or nothing), and pick any picture file.

Your Microsoft account name and email are found by the mod itself, so there's
nothing to fill in. If your real name or your Windows user name shows up
somewhere too, add it under **Also hide**.

Nothing about your account changes. The mod only changes what Settings and
Start draw on screen, and turning it off puts everything back.

## Where it works

- Settings (Win+I): the account card at the top of the side bar, the Home
  and Accounts pages, Your info, Email & accounts and any other page that
  shows your name, email or picture.
- Start menu: your name, picture and email in the account button and its
  menu.

The sign-in screen, the top bar of Windows Search and apps such as Microsoft
Store or Xbox draw your account themselves and aren't changed. To keep the
email off the sign-in screen, turn off "Show account details such as my email
address on the sign-in screen" in Settings > Accounts > Sign-in options.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- userName: user
  $name: Name
  $description: Shown in place of your account name
- emailText: Local Account
  $name: Email line
  $description: Shown in place of your Microsoft account email. Leave empty to show nothing
- picturePath: ""
  $name: Picture
  $description: >-
    Full path of a picture file (PNG, JPG, BMP or GIF), for example
    C:\Users\Public\Pictures\me.png. Leave empty for the blank default user
    picture
- alsoHide: [""]
  $name: Also hide
  $description: >-
    More text to show as the name, such as your real name or your Windows user
    name. Text with an @ in it is shown as the email line instead. Your
    Microsoft account name and email are found automatically
*/
// ==/WindhawkModSettings==

#include <lm.h>
#include <shcore.h>
#include <shlwapi.h>
#define SECURITY_WIN32
#include <security.h>

#include <algorithm>
#include <atomic>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include <windhawk_utils.h>

#undef GetCurrentTime

#include <winrt/base.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Xaml.Controls.Primitives.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Documents.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>

namespace wf = winrt::Windows::Foundation;
namespace wux = winrt::Windows::UI::Xaml;
using wux::DependencyObject;
using wux::DependencyProperty;

////////////////////////////////////////////////////////////////////////////////
// Who the account is: found once per process, on a worker thread.

struct Identity {
    std::vector<std::wstring> emails;  // replaced wherever they appear
    std::vector<std::wstring> names;   // replaced as whole words
    // The Windows user name: only replaced when it's all of a text (Your
    // info shows it alone, in capitals), as it can be an everyday word.
    std::vector<std::wstring> loginNames;
};

Identity g_identity;  // written by the identity thread before the event is set
HANDLE g_identityReady;
HANDLE g_identityThread;

std::wstring Trim(std::wstring_view s) {
    size_t begin = 0, end = s.size();
    while (begin < end && (iswspace(s[begin]) || s[begin] == L'"')) {
        begin++;
    }
    while (end > begin && (iswspace(s[end - 1]) || s[end - 1] == L'"')) {
        end--;
    }
    return std::wstring(s.substr(begin, end - begin));
}

bool IEquals(std::wstring_view a, std::wstring_view b) {
    return a.size() == b.size() &&
           CompareStringOrdinal(a.data(), (int)a.size(), b.data(),
                                (int)b.size(), TRUE) == CSTR_EQUAL;
}

void AddUnique(std::vector<std::wstring>& list, std::wstring_view value) {
    std::wstring s = Trim(value);
    if (s.empty()) {
        return;
    }
    for (const auto& existing : list) {
        if (IEquals(existing, s)) {
            return;
        }
    }
    list.push_back(std::move(s));
}

// "an***@gmail.com": enough to tell values apart in the log.
std::wstring Masked(std::wstring_view s) {
    size_t at = s.find(L'@');
    std::wstring out(s.substr(0, std::min<size_t>(2, s.size())));
    out += L"***";
    if (at != s.npos) {
        out += s.substr(at);
    }
    return out;
}

void ReadWindowsUser(Identity& id) {
    using namespace winrt::Windows::System;
    auto users = User::FindAllAsync().get();
    for (const auto& user : users) {
        auto prop = [&](const winrt::hstring& key) {
            auto value = user.GetPropertyAsync(key).get();
            return std::wstring(
                winrt::unbox_value_or<winrt::hstring>(value, winrt::hstring{}));
        };
        std::wstring display = prop(KnownUserProperties::DisplayName());
        std::wstring first = prop(KnownUserProperties::FirstName());
        std::wstring last = prop(KnownUserProperties::LastName());
        std::wstring account = prop(KnownUserProperties::AccountName());
        std::wstring principal = prop(KnownUserProperties::PrincipalName());

        AddUnique(id.names, display);
        if (!first.empty() && !last.empty()) {
            AddUnique(id.names, first + L" " + last);
            AddUnique(id.names, last + L" " + first);
        }
        // For a local account this is "PC\user", which isn't shown anywhere
        // worth hiding; only an email is.
        if (account.find(L'@') != account.npos) {
            AddUnique(id.emails, account);
        }
        if (principal.find(L'@') != principal.npos) {
            AddUnique(id.emails, principal);
        }
    }
}

// Microsoft accounts added for apps (Store, Xbox, Office) are listed here
// even when Windows itself signs in with a local account.
void ReadStoredIdentities(Identity& id) {
    static const PCWSTR kKeys[] = {
        L"Software\\Microsoft\\IdentityCRL\\StoredIdentities",
        L"Software\\Microsoft\\IdentityCRL\\UserExtendedProperties",
    };
    for (PCWSTR path : kKeys) {
        HKEY key;
        if (RegOpenKeyExW(HKEY_CURRENT_USER, path, 0, KEY_ENUMERATE_SUB_KEYS,
                          &key) != ERROR_SUCCESS) {
            continue;
        }
        for (DWORD i = 0;; i++) {
            WCHAR name[256];
            DWORD len = ARRAYSIZE(name);
            if (RegEnumKeyExW(key, i, name, &len, nullptr, nullptr, nullptr,
                              nullptr) != ERROR_SUCCESS) {
                break;
            }
            if (wcschr(name, L'@')) {
                AddUnique(id.emails, name);
            }
        }
        RegCloseKey(key);
    }
}

void ReadLocalUser(Identity& id) {
    WCHAR display[256];
    ULONG len = ARRAYSIZE(display);
    if (GetUserNameExW(NameDisplay, display, &len)) {
        AddUnique(id.names, display);
    }

    WCHAR user[UNLEN + 1];
    DWORD userLen = ARRAYSIZE(user);
    if (!GetUserNameW(user, &userLen)) {
        return;
    }
    AddUnique(id.loginNames, user);
    USER_INFO_10* info = nullptr;
    if (NetUserGetInfo(nullptr, user, 10, (BYTE**)&info) == NERR_Success &&
        info) {
        if (info->usri10_full_name) {
            AddUnique(id.names, info->usri10_full_name);
        }
        NetApiBufferFree(info);
    }
}

DWORD WINAPI IdentityThread(LPVOID) {
    Identity id;
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        try {
            ReadWindowsUser(id);
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Windows user: error %08X", e.code().value);
        }
        winrt::uninit_apartment();
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Apartment: error %08X", e.code().value);
    }
    ReadStoredIdentities(id);
    ReadLocalUser(id);

    for (const auto& e : id.emails) {
        Wh_Log(L"Found email %s", Masked(e).c_str());
    }
    for (const auto& n : id.names) {
        Wh_Log(L"Found name %s", Masked(n).c_str());
    }

    g_identity = std::move(id);
    SetEvent(g_identityReady);
    return 0;
}

////////////////////////////////////////////////////////////////////////////////
// What to show instead. Everything below this point runs on the UI thread.

struct Rules {
    std::vector<std::wstring> emails;  // longest first
    std::vector<std::wstring> names;   // longest first
    std::vector<std::wstring> loginNames;
    std::wstring nameText;
    std::wstring emailText;
    std::wstring picturePath;
};

Rules g_rules;
std::atomic<DWORD> g_targetThreadId = 0;

std::wstring GetStringSetting(PCWSTR name) {
    return WindhawkUtils::StringSetting::make(name).get();
}

bool IsWordChar(WCHAR c) {
    return IsCharAlphaNumericW(c) || c == L'_';
}

bool MatchAt(std::wstring_view text,
             size_t pos,
             std::wstring_view what,
             bool ignoreCase) {
    if (pos + what.size() > text.size()) {
        return false;
    }
    if (!ignoreCase) {
        return text.compare(pos, what.size(), what) == 0;
    }
    return CompareStringOrdinal(text.data() + pos, (int)what.size(),
                                what.data(), (int)what.size(),
                                TRUE) == CSTR_EQUAL;
}

// Emails anywhere, case ignored; names as whole words, case kept (a name like
// "Will" mustn't take the word "will" with it).
bool ReplaceAll(std::wstring& text,
                std::wstring_view what,
                std::wstring_view with,
                bool asName) {
    if (what.empty() || text.size() < what.size()) {
        return false;
    }
    std::wstring out;
    bool changed = false;
    size_t i = 0;
    while (i < text.size()) {
        bool match = MatchAt(text, i, what, !asName);
        if (match && asName) {
            size_t end = i + what.size();
            match = (i == 0 || !IsWordChar(text[i - 1])) &&
                    (end == text.size() || !IsWordChar(text[end]));
        }
        if (match) {
            if (!changed) {
                out.assign(text, 0, i);
                changed = true;
            }
            out += with;
            i += what.size();
        } else {
            if (changed) {
                out += text[i];
            }
            i++;
        }
    }
    if (changed) {
        text = std::move(out);
    }
    return changed;
}

std::optional<std::wstring> Scrub(std::wstring_view text) {
    if (text.empty()) {
        return std::nullopt;
    }
    std::wstring s(text);
    bool changed = false;
    for (const auto& email : g_rules.emails) {
        changed |= ReplaceAll(s, email, g_rules.emailText, false);
    }
    for (const auto& name : g_rules.names) {
        changed |= ReplaceAll(s, name, g_rules.nameText, true);
    }
    std::wstring whole = Trim(s);
    for (const auto& login : g_rules.loginNames) {
        if (IEquals(whole, login)) {
            s = g_rules.nameText;
            changed = true;
            break;
        }
    }
    if (!changed || s == text) {
        return std::nullopt;
    }
    return s;
}

void LoadRules() {
    Rules r;
    r.nameText = Trim(GetStringSetting(L"userName"));
    if (r.nameText.empty()) {
        r.nameText = L"user";
    }
    r.emailText = GetStringSetting(L"emailText");
    r.picturePath = Trim(GetStringSetting(L"picturePath"));

    if (WaitForSingleObject(g_identityReady, 5000) != WAIT_OBJECT_0) {
        Wh_Log(L"Account details took too long, only Also hide is used");
    } else {
        r.emails = g_identity.emails;
        r.names = g_identity.names;
        for (const auto& login : g_identity.loginNames) {
            if (!IEquals(login, r.nameText)) {
                r.loginNames.push_back(login);
            }
        }
    }

    for (int i = 0; i < 100; i++) {
        std::wstring s =
            Trim(WindhawkUtils::StringSetting::make(L"alsoHide[%d]", i).get());
        if (s.empty()) {
            break;
        }
        AddUnique(s.find(L'@') != s.npos ? r.emails : r.names, s);
    }

    // Never hide what's shown instead (a name of "user" when the real one is
    // "user" too), and skip one-letter names, which would take every lone
    // letter on the page with them.
    std::erase_if(r.emails, [&](const std::wstring& e) {
        std::wstring shown = r.emailText;
        return ReplaceAll(shown, e, L"", false);
    });
    std::erase_if(r.names, [&](const std::wstring& n) {
        std::wstring shown = r.nameText;
        return n.size() < 2 || ReplaceAll(shown, n, L"", true);
    });

    auto longestFirst = [](const std::wstring& a, const std::wstring& b) {
        return a.size() > b.size();
    };
    std::sort(r.emails.begin(), r.emails.end(), longestFirst);
    std::sort(r.names.begin(), r.names.end(), longestFirst);

    Wh_Log(L"Hiding %zu emails, %zu names and %zu user names",
           r.emails.size(), r.names.size(), r.loginNames.size());
    g_rules = std::move(r);
}

////////////////////////////////////////////////////////////////////////////////
// The picture.

// The state that holds XAML objects is made and released on the UI thread
// (InitializeOnUiThread, UninitializeOnUiThread), as XAML objects can only be
// released on their own thread. no_destroy: never released at process exit,
// on whatever thread that is.
struct PictureState {
    wux::Media::ImageSource source{nullptr};
    winrt::Windows::Storage::Streams::IRandomAccessStream stream{nullptr};
    bool tried = false;
};
[[clang::no_destroy]] std::optional<PictureState> g_picture;

std::wstring DefaultPicturePath() {
    WCHAR path[MAX_PATH];
    DWORD n = ExpandEnvironmentStringsW(
        L"%ProgramData%\\Microsoft\\User Account Pictures\\user.png", path,
        ARRAYSIZE(path));
    if (!n || n > ARRAYSIZE(path)) {
        return L"C:\\ProgramData\\Microsoft\\User Account Pictures\\user.png";
    }
    return path;
}

bool ReadFileBytes(const std::wstring& path, std::vector<BYTE>& bytes) {
    HANDLE file = CreateFileW(path.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
                              OPEN_EXISTING, 0, nullptr);
    if (file == INVALID_HANDLE_VALUE) {
        return false;
    }
    LARGE_INTEGER size{};
    bool ok = GetFileSizeEx(file, &size) && size.QuadPart > 0 &&
              size.QuadPart < 64 * 1024 * 1024;
    if (ok) {
        bytes.resize((size_t)size.QuadPart);
        DWORD read = 0;
        ok = ReadFile(file, bytes.data(), (DWORD)bytes.size(), &read,
                      nullptr) &&
             read == bytes.size();
    }
    CloseHandle(file);
    return ok;
}

bool LoadPicture(const std::wstring& path) {
    std::vector<BYTE> bytes;
    if (!ReadFileBytes(path, bytes)) {
        Wh_Log(L"Can't read picture %s (%u)", path.c_str(), GetLastError());
        return false;
    }
    winrt::com_ptr<IStream> memory;
    memory.attach(SHCreateMemStream(bytes.data(), (UINT)bytes.size()));
    if (!memory) {
        return false;
    }
    winrt::Windows::Storage::Streams::IRandomAccessStream stream;
    HRESULT hr = CreateRandomAccessStreamOverStream(
        memory.get(), BSOS_DEFAULT,
        winrt::guid_of<winrt::Windows::Storage::Streams::IRandomAccessStream>(),
        winrt::put_abi(stream));
    if (FAILED(hr)) {
        Wh_Log(L"Picture stream: error %08X", hr);
        return false;
    }
    wux::Media::Imaging::BitmapImage bitmap;
    // Big enough for the largest account picture (Accounts page on a 4K
    // screen); a huge photo isn't kept at full size.
    bitmap.DecodePixelType(wux::Media::Imaging::DecodePixelType::Physical);
    bitmap.DecodePixelWidth(448);
    bitmap.SetSource(stream);
    g_picture->source = bitmap;
    g_picture->stream = stream;
    return true;
}

wux::Media::ImageSource GetPicture() {
    if (!g_picture->tried) {
        g_picture->tried = true;
        bool loaded = false;
        try {
            if (!g_rules.picturePath.empty()) {
                WCHAR expanded[MAX_PATH];
                std::wstring path = g_rules.picturePath;
                DWORD n = ExpandEnvironmentStringsW(path.c_str(), expanded,
                                                    ARRAYSIZE(expanded));
                if (n && n <= ARRAYSIZE(expanded)) {
                    path = expanded;
                }
                loaded = LoadPicture(path);
            }
            if (!loaded) {
                loaded = LoadPicture(DefaultPicturePath());
            }
        } catch (const winrt::hresult_error& e) {
            Wh_Log(L"Picture: error %08X", e.code().value);
        }
    }
    return g_picture->source;
}

////////////////////////////////////////////////////////////////////////////////
// Elements: every value the mod changed is kept with what it replaced, so it
// can be put back when the mod is turned off or its settings change.

struct Change {
    DependencyProperty property{nullptr};
    bool isText = false;
    winrt::hstring originalText, appliedText;
    wf::IInspectable originalValue, appliedValue;
};

struct Tracked {
    winrt::weak_ref<DependencyObject> object;
    std::vector<std::pair<DependencyProperty, int64_t>> callbacks;
    std::vector<Change> changes;
};

using TrackedMap = std::unordered_map<void*, Tracked>;
[[clang::no_destroy]] std::optional<TrackedMap> g_tracked;  // see g_picture
bool g_applying;

void* IdentityOf(const wf::IInspectable& object) {
    return winrt::get_abi(object.as<wf::IUnknown>());
}

Tracked& Track(const DependencyObject& object) {
    void* key = IdentityOf(object);
    auto it = g_tracked->find(key);
    if (it != g_tracked->end()) {
        if (it->second.object.get()) {
            return it->second;
        }
        // Died, and something new was made at the same address.
        g_tracked->erase(it);
    }
    Tracked& tracked = (*g_tracked)[key];
    tracked.object = winrt::make_weak(object);
    return tracked;
}

void Prune() {
    std::erase_if(*g_tracked,
                  [](const auto& entry) { return !entry.second.object.get(); });
}

Change* FindChange(Tracked& tracked, const DependencyProperty& property) {
    for (auto& change : tracked.changes) {
        if (change.property == property) {
            return &change;
        }
    }
    return nullptr;
}

void ForgetChange(Tracked& tracked, const DependencyProperty& property) {
    std::erase_if(tracked.changes, [&](const Change& change) {
        return change.property == property;
    });
}

using PropertyHandler = void (*)(const DependencyObject&,
                                 const DependencyProperty&);

void Watch(Tracked& tracked,
           const DependencyObject& object,
           const DependencyProperty& property,
           PropertyHandler handler) {
    for (const auto& [watched, token] : tracked.callbacks) {
        if (watched == property) {
            return;
        }
    }
    int64_t token = object.RegisterPropertyChangedCallback(
        property, [handler](const DependencyObject& sender,
                            const DependencyProperty& changed) {
            if (g_applying) {
                return;
            }
            try {
                handler(sender, changed);
            } catch (const winrt::hresult_error& e) {
                Wh_Log(L"Callback: error %08X", e.code().value);
            }
        });
    tracked.callbacks.emplace_back(property, token);
}

winrt::hstring ReadText(const DependencyObject& object,
                        const DependencyProperty& property) {
    // A text block's Text also covers text set through its runs.
    if (property == wux::Controls::TextBlock::TextProperty()) {
        if (auto textBlock = object.try_as<wux::Controls::TextBlock>()) {
            return textBlock.Text();
        }
    }
    return winrt::unbox_value_or<winrt::hstring>(object.GetValue(property),
                                                 winrt::hstring{});
}

void SetQuietly(const DependencyObject& object,
                const DependencyProperty& property,
                const wf::IInspectable& value) {
    g_applying = true;
    try {
        if (value) {
            object.SetValue(property, value);
        } else {
            object.ClearValue(property);
        }
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Set: error %08X", e.code().value);
    }
    g_applying = false;
}

void OnTextChanged(const DependencyObject& object,
                   const DependencyProperty& property) {
    Tracked& tracked = Track(object);
    winrt::hstring current = ReadText(object, property);
    Change* change = FindChange(tracked, property);
    if (change && current == change->appliedText) {
        return;  // still ours
    }
    auto scrubbed = Scrub(current);
    if (!scrubbed) {
        if (change) {
            ForgetChange(tracked, property);  // the app moved on
        }
        return;
    }

    if (!change) {
        tracked.changes.push_back({.property = property, .isText = true});
        change = &tracked.changes.back();
    }
    change->originalText = current;
    change->appliedText = winrt::hstring(*scrubbed);
    SetQuietly(object, property, winrt::box_value(change->appliedText));
}

// The picture last set, rather than the one in effect: a new picture only
// takes effect once it has loaded, so for a moment after Settings sets its
// own, the value in effect (and in the change callback) is still ours. When
// it's unset, bound or templated, the value in effect is read instead.
wf::IInspectable ReadPicture(const DependencyObject& object,
                             const DependencyProperty& property) {
    auto local = object.ReadLocalValue(property);
    if (local && !local.try_as<wux::Media::ImageSource>()) {
        return object.GetValue(property);
    }
    return local;
}

void OnPictureChanged(const DependencyObject& object,
                      const DependencyProperty& property) {
    auto picture = GetPicture();
    if (!picture) {
        return;
    }
    auto current = ReadPicture(object, property);
    if (current && IdentityOf(current) == IdentityOf(picture)) {
        return;
    }
    Tracked& tracked = Track(object);
    Change* change = FindChange(tracked, property);
    if (!change) {
        tracked.changes.push_back({.property = property});
        change = &tracked.changes.back();
    }
    change->originalValue = current;
    change->appliedValue = picture;
    SetQuietly(object, property, picture);
}

void RestoreAll() {
    for (auto& [key, tracked] : *g_tracked) {
        auto object = tracked.object.get();
        if (!object) {
            continue;
        }
        for (const auto& [property, token] : tracked.callbacks) {
            try {
                object.UnregisterPropertyChangedCallback(property, token);
            } catch (...) {
            }
        }
        for (const auto& change : tracked.changes) {
            try {
                bool ours;
                if (change.isText) {
                    ours = ReadText(object, change.property) ==
                           change.appliedText;
                } else {
                    auto current = ReadPicture(object, change.property);
                    ours = current && IdentityOf(current) ==
                                          IdentityOf(change.appliedValue);
                }
                if (ours) {
                    SetQuietly(object, change.property,
                               change.isText
                                   ? wf::IInspectable(
                                         winrt::box_value(change.originalText))
                                   : change.originalValue);
                }
            } catch (...) {
            }
        }
    }
    g_tracked->clear();
}

////////////////////////////////////////////////////////////////////////////////
// Element types.

// Text made of runs is read whole through Text, so it's covered when the
// block is added and whenever its Text is set.
void HandleTextBlock(const wux::Controls::TextBlock& textBlock) {
    auto property = wux::Controls::TextBlock::TextProperty();
    Watch(Track(textBlock), textBlock, property, &OnTextChanged);
    OnTextChanged(textBlock, property);
}

struct PersonPictureProperties {
    DependencyProperty picture{nullptr};
    DependencyProperty displayName{nullptr};
};

using PersonPictureMap =
    std::unordered_map<std::wstring, PersonPictureProperties>;
[[clang::no_destroy]] std::optional<PersonPictureMap>
    g_personPictureProperties;  // see g_picture

// Settings uses WinUI 2's PersonPicture, which C++/WinRT here has no
// projection for: its properties are found through a style instead.
const PersonPictureProperties& GetPersonPictureProperties(
    std::wstring_view type) {
    std::wstring key(type);
    auto it = g_personPictureProperties->find(key);
    if (it != g_personPictureProperties->end()) {
        return it->second;
    }
    PersonPictureProperties properties;
    try {
        if (type == L"Windows.UI.Xaml.Controls.PersonPicture") {
            properties.picture =
                wux::Controls::PersonPicture::ProfilePictureProperty();
            properties.displayName =
                wux::Controls::PersonPicture::DisplayNameProperty();
        } else if (size_t dot = type.rfind(L'.'); dot != type.npos) {
            std::wstring xaml =
                L"<ResourceDictionary "
                L"xmlns=\"http://schemas.microsoft.com/winfx/2006/xaml/"
                L"presentation\" "
                L"xmlns:x=\"http://schemas.microsoft.com/winfx/2006/xaml\" "
                L"xmlns:t=\"using:";
            xaml += type.substr(0, dot);
            xaml += L"\"><Style x:Key=\"s\" TargetType=\"t:";
            xaml += type.substr(dot + 1);
            xaml +=
                L"\"><Setter Property=\"ProfilePicture\" Value=\"{x:Null}\"/>"
                L"<Setter Property=\"DisplayName\" Value=\"\"/>"
                L"</Style></ResourceDictionary>";
            auto dictionary = wux::Markup::XamlReader::Load(xaml)
                                  .as<wux::ResourceDictionary>();
            auto style =
                dictionary.Lookup(winrt::box_value(L"s")).as<wux::Style>();
            properties.picture =
                style.Setters().GetAt(0).as<wux::Setter>().Property();
            properties.displayName =
                style.Setters().GetAt(1).as<wux::Setter>().Property();
        }
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"%s properties: error %08X", key.c_str(), e.code().value);
    }
    return (*g_personPictureProperties)[key] = properties;
}

void HandlePersonPicture(const DependencyObject& object,
                         std::wstring_view type) {
    const auto& properties = GetPersonPictureProperties(type);
    if (properties.displayName) {
        Watch(Track(object), object, properties.displayName, &OnTextChanged);
        OnTextChanged(object, properties.displayName);
    }
    if (properties.picture) {
        Watch(Track(object), object, properties.picture, &OnPictureChanged);
        OnPictureChanged(object, properties.picture);
    }
}

// Plain images and image-filled circles are account pictures when they or a
// close parent are named for one: Settings' UserImageGrid and
// ProfileImageEllipse, Start's UserTileIcon. Checked by name, as Windows
// gives these pictures no type of their own.
bool HasPictureWord(std::wstring_view s) {
    static const std::wstring_view kWords[] = {
        L"UserTile",      L"UserImage",      L"UserPicture",
        L"UserProfile",   L"ProfileImage",   L"ProfilePicture",
        L"AccountImage",  L"AccountPicture", L"Avatar",
    };
    for (auto word : kWords) {
        for (size_t i = 0; i + word.size() <= s.size(); i++) {
            if (MatchAt(s, i, word, true)) {
                return true;
            }
        }
    }
    return false;
}

bool IsAccountPicture(DependencyObject object) {
    for (int i = 0; object && i < 5; i++) {
        if (auto element = object.try_as<wux::FrameworkElement>()) {
            if (HasPictureWord(element.Name())) {
                return true;
            }
        }
        if (HasPictureWord(winrt::get_class_name(object))) {
            return true;
        }
        object = wux::Media::VisualTreeHelper::GetParent(object);
    }
    return false;
}

void HandleImage(const wux::Controls::Image& image) {
    if (!IsAccountPicture(image)) {
        return;
    }
    auto property = wux::Controls::Image::SourceProperty();
    Watch(Track(image), image, property, &OnPictureChanged);
    OnPictureChanged(image, property);
}

// The circle's brush can be swapped for a new one: follow Fill.
void OnShapeFillChanged(const DependencyObject& object,
                        const DependencyProperty&) {
    auto fill = object.as<wux::Shapes::Shape>().Fill();
    auto brush = fill.try_as<wux::Media::ImageBrush>();
    if (!brush) {
        return;
    }
    auto property = wux::Media::ImageBrush::ImageSourceProperty();
    Watch(Track(brush), brush, property, &OnPictureChanged);
    OnPictureChanged(brush, property);
}

// In Settings every picture in a circle is a person's: the Your info header,
// the Accounts link on that page, and lists of accounts. Start also has app
// and contact pictures, so there the names decide.
bool g_isSettings;

void HandleShape(const wux::Shapes::Shape& shape) {
    bool isCircle = g_isSettings && shape.try_as<wux::Shapes::Ellipse>();
    if (!isCircle && !IsAccountPicture(shape)) {
        return;
    }
    auto property = wux::Shapes::Shape::FillProperty();
    Watch(Track(shape), shape, property, &OnShapeFillChanged);
    OnShapeFillChanged(shape, property);
}

// An element seen for the first time. Every element of the types below is
// tracked from then on, so the next walks pass it by.
void HandleElement(const DependencyObject& object) {
    auto className = winrt::get_class_name(object);
    std::wstring_view type = className;
    bool known = type == L"Windows.UI.Xaml.Controls.TextBlock" ||
                 type == L"Windows.UI.Xaml.Controls.Image" ||
                 type == L"Windows.UI.Xaml.Shapes.Ellipse" ||
                 type == L"Windows.UI.Xaml.Shapes.Rectangle" ||
                 type.ends_with(L".PersonPicture");
    if (!known) {
        return;
    }
    auto it = g_tracked->find(IdentityOf(object));
    if (it != g_tracked->end() && it->second.object.get()) {
        return;
    }
    Track(object);
    try {
        if (type == L"Windows.UI.Xaml.Controls.TextBlock") {
            HandleTextBlock(object.as<wux::Controls::TextBlock>());
        } else if (type == L"Windows.UI.Xaml.Controls.Image") {
            HandleImage(object.as<wux::Controls::Image>());
        } else if (type.ends_with(L".PersonPicture")) {
            HandlePersonPicture(object, type);
        } else {
            HandleShape(object.as<wux::Shapes::Shape>());
        }
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"%s: error %08X", className.c_str(), e.code().value);
    }
}

////////////////////////////////////////////////////////////////////////////////
// Finding elements: after each layout pass, the window's content and its open
// popups (menus, flyouts) are walked for elements not seen yet. A new element
// is laid out before it's first drawn, and what changes in that pass is laid
// out again before drawing too, so it never shows the account. From then on,
// the element's own change callbacks follow it.

struct WatchState {
    wux::FrameworkElement root{nullptr};  // the window's content
    winrt::event_token layoutToken{};
};
[[clang::no_destroy]] std::optional<WatchState> g_watch;  // see g_picture
bool g_walking;
int g_walksSincePrune;

void Walk(const DependencyObject& object, int depth) {
    HandleElement(object);
    if (depth >= 200) {
        return;
    }
    int count = wux::Media::VisualTreeHelper::GetChildrenCount(object);
    for (int i = 0; i < count; i++) {
        Walk(wux::Media::VisualTreeHelper::GetChild(object, i), depth + 1);
    }
}

void WalkWindow() {
    if (g_walking) {
        return;
    }
    g_walking = true;
    try {
        auto window = wux::Window::Current();
        if (auto content = window.Content()) {
            Walk(content, 0);
        }
        for (const auto& popup :
             wux::Media::VisualTreeHelper::GetOpenPopups(window)) {
            if (auto child = popup.Child()) {
                Walk(child, 0);
            }
        }
    } catch (const winrt::hresult_error& e) {
        Wh_Log(L"Walk: error %08X", e.code().value);
    }
    g_walking = false;
    if (++g_walksSincePrune >= 64) {
        g_walksSincePrune = 0;
        Prune();
    }
}

void OnLayoutUpdated(const wf::IInspectable&, const wf::IInspectable&) {
    WalkWindow();
}

// False until the app has given the window its content.
bool TryAttach() {
    if (g_watch->root) {
        return true;
    }
    wux::FrameworkElement content{nullptr};
    try {
        if (auto window = wux::Window::Current()) {
            content = window.Content().try_as<wux::FrameworkElement>();
        }
    } catch (...) {
        // No XAML on this thread yet.
    }
    if (!content) {
        return false;
    }
    g_watch->root = content;
    g_watch->layoutToken = content.LayoutUpdated(&OnLayoutUpdated);
    Wh_Log(L"Watching %s", winrt::get_class_name(content).c_str());
    WalkWindow();
    return true;
}

// Settings and Start create their window before its content: until there's
// content, messages on the thread check again (every 50 ms at most).
HHOOK g_waitHook;
ULONGLONG g_lastTry;

LRESULT CALLBACK WaitHook(int code, WPARAM wParam, LPARAM lParam) {
    if (code == HC_ACTION && wParam == PM_REMOVE && g_waitHook &&
        GetTickCount64() - g_lastTry >= 50) {
        g_lastTry = GetTickCount64();
        if (TryAttach()) {
            UnhookWindowsHookEx(g_waitHook);
            g_waitHook = nullptr;
        }
    }
    return CallNextHookEx(nullptr, code, wParam, lParam);
}

void AttachWhenReady(bool tryNow) {
    if ((tryNow && TryAttach()) || g_waitHook) {
        return;
    }
    g_waitHook = SetWindowsHookExW(WH_GETMESSAGE, WaitHook, nullptr,
                                   GetCurrentThreadId());
    if (!g_waitHook) {
        Wh_Log(L"Wait: error %u", GetLastError());
    }
}

void Detach() {
    if (g_waitHook) {
        UnhookWindowsHookEx(g_waitHook);
        g_waitHook = nullptr;
    }
    if (g_watch->root) {
        try {
            g_watch->root.LayoutUpdated(g_watch->layoutToken);
        } catch (...) {
        }
        g_watch->root = nullptr;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Start and stop, on the UI thread.

// tryNow: false while the window is still being created.
void InitializeOnUiThread(bool tryNow) {
    DWORD none = 0;
    if (!g_targetThreadId.compare_exchange_strong(none,
                                                  GetCurrentThreadId())) {
        return;
    }
    g_picture.emplace();
    g_tracked.emplace();
    g_personPictureProperties.emplace();
    g_watch.emplace();
    try {
        LoadRules();
    } catch (...) {
        Wh_Log(L"Rules: error %08X", winrt::to_hresult().value);
    }
    AttachWhenReady(tryNow);
}

void UninitializeOnUiThread() {
    if (g_targetThreadId != GetCurrentThreadId()) {
        return;
    }
    Detach();
    try {
        RestoreAll();
    } catch (...) {
    }
    g_picture.reset();
    g_tracked.reset();
    g_personPictureProperties.reset();
    g_watch.reset();
    g_targetThreadId = 0;
}

using RunFromWindowThreadProc_t = void(WINAPI*)(PVOID parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         PVOID procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessageW(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        PVOID procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }
    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookExW(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    auto* param = (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }
            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param{proc, procParam};
    SendMessageW(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);
    UnhookWindowsHookEx(hook);
    return true;
}

// Start: a top-level CoreWindow. Settings: a CoreWindow inside the
// ApplicationFrameWindow, which another process owns. Once the mod has
// started on a thread, only that thread's.
HWND GetCoreWnd() {
    HWND found = nullptr;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            WCHAR className[64];
            if (!GetClassNameW(hWnd, className, ARRAYSIZE(className))) {
                return TRUE;
            }
            HWND candidate = nullptr;
            if (_wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
                candidate = hWnd;
            } else if (_wcsicmp(className, L"ApplicationFrameWindow") == 0) {
                candidate = FindWindowExW(hWnd, nullptr,
                                          L"Windows.UI.Core.CoreWindow",
                                          nullptr);
            }
            DWORD processId = 0;
            DWORD threadId =
                candidate ? GetWindowThreadProcessId(candidate, &processId)
                          : 0;
            DWORD target = g_targetThreadId;
            if (threadId && processId == GetCurrentProcessId() &&
                (!target || threadId == target)) {
                *(HWND*)lParam = candidate;
                return FALSE;
            }
            return TRUE;
        },
        (LPARAM)&found);
    return found;
}

void OnWindowCreated(HWND hWnd, LPCWSTR className) {
    if (((ULONG_PTR)className & ~(ULONG_PTR)0xFFFF) != 0 &&
        _wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
        Wh_Log(L"Core window created");
        InitializeOnUiThread(false);
    }
}

using CreateWindowInBand_t = HWND(WINAPI*)(DWORD dwExStyle,
                                           LPCWSTR lpClassName,
                                           LPCWSTR lpWindowName,
                                           DWORD dwStyle,
                                           int X,
                                           int Y,
                                           int nWidth,
                                           int nHeight,
                                           HWND hWndParent,
                                           HMENU hMenu,
                                           HINSTANCE hInstance,
                                           PVOID lpParam,
                                           DWORD dwBand);
CreateWindowInBand_t CreateWindowInBand_Original;
HWND WINAPI CreateWindowInBand_Hook(DWORD dwExStyle,
                                    LPCWSTR lpClassName,
                                    LPCWSTR lpWindowName,
                                    DWORD dwStyle,
                                    int X,
                                    int Y,
                                    int nWidth,
                                    int nHeight,
                                    HWND hWndParent,
                                    HMENU hMenu,
                                    HINSTANCE hInstance,
                                    PVOID lpParam,
                                    DWORD dwBand) {
    HWND hWnd = CreateWindowInBand_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand);
    if (hWnd) {
        OnWindowCreated(hWnd, lpClassName);
    }
    return hWnd;
}

using CreateWindowInBandEx_t = HWND(WINAPI*)(DWORD dwExStyle,
                                             LPCWSTR lpClassName,
                                             LPCWSTR lpWindowName,
                                             DWORD dwStyle,
                                             int X,
                                             int Y,
                                             int nWidth,
                                             int nHeight,
                                             HWND hWndParent,
                                             HMENU hMenu,
                                             HINSTANCE hInstance,
                                             PVOID lpParam,
                                             DWORD dwBand,
                                             DWORD dwTypeFlags);
CreateWindowInBandEx_t CreateWindowInBandEx_Original;
HWND WINAPI CreateWindowInBandEx_Hook(DWORD dwExStyle,
                                      LPCWSTR lpClassName,
                                      LPCWSTR lpWindowName,
                                      DWORD dwStyle,
                                      int X,
                                      int Y,
                                      int nWidth,
                                      int nHeight,
                                      HWND hWndParent,
                                      HMENU hMenu,
                                      HINSTANCE hInstance,
                                      PVOID lpParam,
                                      DWORD dwBand,
                                      DWORD dwTypeFlags) {
    HWND hWnd = CreateWindowInBandEx_Original(
        dwExStyle, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
        hWndParent, hMenu, hInstance, lpParam, dwBand, dwTypeFlags);
    if (hWnd) {
        OnWindowCreated(hWnd, lpClassName);
    }
    return hWnd;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    WCHAR exe[MAX_PATH];
    if (GetModuleFileNameW(nullptr, exe, ARRAYSIZE(exe))) {
        PCWSTR name = wcsrchr(exe, L'\\');
        g_isSettings =
            _wcsicmp(name ? name + 1 : exe, L"SystemSettings.exe") == 0;
    }

    g_identityReady = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_identityThread =
        CreateThread(nullptr, 0, IdentityThread, nullptr, 0, nullptr);
    if (!g_identityThread) {
        SetEvent(g_identityReady);
    }

    if (HMODULE user32 = GetModuleHandleW(L"user32.dll")) {
        if (auto p = (CreateWindowInBand_t)GetProcAddress(
                user32, "CreateWindowInBand")) {
            WindhawkUtils::SetFunctionHook(p, CreateWindowInBand_Hook,
                                           &CreateWindowInBand_Original);
        }
        if (auto p = (CreateWindowInBandEx_t)GetProcAddress(
                user32, "CreateWindowInBandEx")) {
            WindhawkUtils::SetFunctionHook(p, CreateWindowInBandEx_Hook,
                                           &CreateWindowInBandEx_Original);
        }
    }
    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");
    if (HWND coreWnd = GetCoreWnd()) {
        Wh_Log(L"Core window found");
        RunFromWindowThread(
            coreWnd, [](PVOID) { InitializeOnUiThread(true); }, nullptr);
    }
}

void Wh_ModBeforeUninit() {
    Wh_Log(L">");
}

void Wh_ModUninit() {
    Wh_Log(L">");
    if (HWND coreWnd = GetCoreWnd()) {
        RunFromWindowThread(
            coreWnd, [](PVOID) { UninitializeOnUiThread(); }, nullptr);
    }
    // Its window is gone: the hook can't stay behind the mod.
    if (g_waitHook) {
        UnhookWindowsHookEx(g_waitHook);
        g_waitHook = nullptr;
    }
    // It runs code of this module, so the mod can't unload before it ends.
    // Its calls all return in time; none can be cancelled.
    if (g_identityThread) {
        WaitForSingleObject(g_identityThread, INFINITE);
        CloseHandle(g_identityThread);
        g_identityThread = nullptr;
    }
    if (g_identityReady) {
        CloseHandle(g_identityReady);
        g_identityReady = nullptr;
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");
    if (HWND coreWnd = GetCoreWnd()) {
        RunFromWindowThread(
            coreWnd,
            [](PVOID) {
                UninitializeOnUiThread();
                InitializeOnUiThread(true);
            },
            nullptr);
    }
}

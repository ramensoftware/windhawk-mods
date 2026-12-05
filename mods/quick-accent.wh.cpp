// ==WindhawkMod==
// @id                  quick-accent
// @name                Quick Accent
// @description         Type accents and special characters by holding a key and selecting an alternative.
// @version             1.2
// @author              RoccoZero
// @github              https://github.com/RoccoZero
// @include             windhawk.exe
// @compilerOptions     -lshell32 -lshcore -lgdi32 -lgdiplus -ladvapi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Quick Accent

Hold a letter and press **Space**. While holding the letter, use Space or the
arrow keys to select a character, then release the letter to insert it.
For example, hold **G**, press Space and release **G** to type **ğ**.
In hold-only mode, press Space or an arrow after the picker appears to make a selection.
For **Custom hotkey**, hold the base key for the input delay, then press your
chosen key or combination. Press it again or use the arrows to change the selection.

## Demo

![Quick Accent demo showing how to choose and insert î](https://raw.githubusercontent.com/RoccoZero/Windhawk/main/docs/quick-accent/quick-accent-demo.gif)

[Watch the MP4](https://raw.githubusercontent.com/RoccoZero/Windhawk/main/docs/quick-accent/quick-accent-demo.mp4) · [Selection screenshot](https://raw.githubusercontent.com/RoccoZero/Windhawk/main/docs/quick-accent/choose-character.png) · [Insertion screenshot](https://raw.githubusercontent.com/RoccoZero/Windhawk/main/docs/quick-accent/insert-character.png)

## Settings

Turkish is enabled by default. To enable more sets, open Settings, click
**Add new item** under **Character sets**, and choose a set in the new row.
Under **Input languages**, choose which Windows input languages can open the
picker. To allow English only, select **English**. Add more rows to allow
multiple languages, or choose **Any language** to allow all layouts.
Choose **All character sets** to enable every set. The default entry uses
your previous selection when upgrading from a version with a text field or
checkboxes. To use Turkish only, select **Turkish** explicitly.

The picker keeps focus in the active application.

The built-in character mappings come from
[Microsoft PowerToys Quick Accent](https://github.com/microsoft/PowerToys/tree/7060cd09a87bc9b9ace904987ab21771bb7d9d27/src/modules/poweraccent),
which builds on Damien Leroy's PowerAccent. The picker is native Win32.

*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Activation: space
  $name: Activation key
  $options:
    - space: Space
    - arrows: Left or Right arrow
    - either: Space or arrow keys
    - hold: Hold the base key
    - custom: Custom hotkey
- CustomHotkey: ""
  $name: Custom hotkey
  $description: "Leave blank to use F8, or enter a key name or shortcut such as Ctrl+Space or Ctrl+Shift+K."
  #! $format: hotkey
  #! $showIf: {Activation: custom}
- HoldDuration: 500
  $name: Hold duration (ms)
  $description: Delay when the base key itself opens the picker.
- SelectedCharacterSets: [default]
  $name: Character sets
  $description: Add a row and choose a set from the list. Use the arrow beside a row to remove it.
  $options:
    - "": Choose a language or special character set
    - "default": Turkish by default / previously saved sets
    - "all": All character sets
    - "BE": Belarusian
    - "BE_CYRL": Belarusian Cyrillic
    - "BG": Bulgarian
    - "CA": Catalan
    - "CRH": Crimean Tatar
    - "HR": Croatian
    - "CUR": Currency
    - "CZ": Czech
    - "DK": Danish
    - "NL": Dutch
    - "EPO": Esperanto
    - "EST": Estonian
    - "FI": Finnish
    - "FR": French
    - "DE": German
    - "EL": Greek
    - "GRC": Greek (polytonic)
    - "HE": Hebrew
    - "HU": Hungarian
    - "IS": Icelandic
    - "IPA": International Phonetic Alphabet (IPA)
    - "GA": Irish
    - "IT": Italian
    - "KU": Kurdish
    - "LT": Lithuanian
    - "MK": Macedonian
    - "MT": Maltese
    - "MI": Māori
    - "NO": Norwegian
    - "PI": Pinyin
    - "PJT": Pitjantjatjara / Yankunytjatjara
    - "PL": Polish
    - "PT": Portuguese
    - "PIE": Proto-Indo-European
    - "RO": Romanian
    - "ROM": Romanization
    - "GD": Scottish Gaelic
    - "SR_CYRL": Serbian Cyrillic
    - "SR": Serbian Latin
    - "SK": Slovak
    - "SL": Slovenian
    - "SP": Spanish
    - "SPECIAL": Special characters
    - "SV": Swedish
    - "TK": Turkish
    - "VI": Vietnamese
    - "CY": Welsh
- InputLanguages: [""]
  $name: Input languages
  $description: Choose which Windows input languages can open the picker. Add a row for each language.
  #! $dynamicSelect: true
  $options:
    - "": Choose an input language to allow
    - "any": Any language
    - "ar": Arabic
    - "be": Belarusian
    - "bg": Bulgarian
    - "zh": Chinese
    - "hr": Croatian
    - "cs": Czech
    - "da": Danish
    - "nl": Dutch
    - "en": English
    - "et": Estonian
    - "fi": Finnish
    - "fr": French
    - "de": German
    - "el": Greek
    - "he": Hebrew
    - "hu": Hungarian
    - "is": Icelandic
    - "it": Italian
    - "ja": Japanese
    - "ko": Korean
    - "lt": Lithuanian
    - "lv": Latvian
    - "nb": Norwegian (Bokmål)
    - "nn": Norwegian (Nynorsk)
    - "pl": Polish
    - "pt": Portuguese
    - "ro": Romanian
    - "ru": Russian
    - "sr": Serbian
    - "sk": Slovak
    - "sl": Slovenian
    - "es": Spanish
    - "sv": Swedish
    - "tr": Turkish
    - "uk": Ukrainian
    - "vi": Vietnamese
- InputDelay: 100
  $name: Input delay (ms)
  $description: Minimum base-key hold for activation with Space or an arrow.
- Position: center
  $name: Picker position
  $options:
    - topLeft: Top left
    - top: Top center
    - topRight: Top right
    - left: Middle left
    - center: Center
    - right: Middle right
    - bottomLeft: Bottom left
    - bottom: Bottom center
    - bottomRight: Bottom right
- SkipGames: true
  $name: Skip full-screen games
- ShowUnicode: false
  $name: Show Unicode code and name
- SortByUsage: false
  $name: Sort by usage frequency
- StartFromLeft: false
  $name: Start selection from the left
- ExcludedApplications: [""]
  $name: Excluded applications
  $description: "Enter one executable name or partial name per row, for example: notepad.exe. Use Add new item to add another row."
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <shellscalingapi.h>
#include <gdiplus.h>

#include <algorithm>
#include <array>
#include <climits>
#include <cwctype>
#include <memory>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

struct Mapping {
    UINT key;
    std::initializer_list<std::wstring_view> characters;
};

struct CharacterSet {
    std::wstring_view name;
    std::wstring_view code;
    std::initializer_list<Mapping> mappings;
};


// PowerToys character mappings. The MIT notice is at the end of this file.
constexpr CharacterSet kCharacterSets[] = {
    {L"Belarusian", L"BE", {
        {'C', {L"ć", L"č"}},
        {'L', {L"ł"}},
        {'N', {L"ń"}},
        {'S', {L"ś", L"š"}},
        {'U', {L"ŭ"}},
        {'Z', {L"ź", L"ž"}},
        {VK_OEM_COMMA, {L"„", L"“", L"«", L"»"}},
    }},
    {L"Belarusian Cyrillic", L"BE_CYRL", {
        {'E', {L"ё"}},
        {'G', {L"ґ"}},
        {'I', {L"і"}},
        {'U', {L"ў"}},
        {VK_OEM_COMMA, {L"’", L"„", L"“", L"«", L"»"}},
    }},
    {L"Bulgarian", L"BG", {
        {'E', {L"€"}},
        {'I', {L"ѝ"}},
        {VK_OEM_COMMA, {L"„", L"“", L"«", L"»"}},
    }},
    {L"Catalan", L"CA", {
        {'1', {L"¡"}},
        {'A', {L"à", L"á"}},
        {'C', {L"ç"}},
        {'E', {L"è", L"é", L"€"}},
        {'I', {L"ì", L"í", L"ï"}},
        {'N', {L"ñ"}},
        {'O', {L"ò", L"ó"}},
        {'U', {L"ù", L"ú", L"ü"}},
        {'L', {L"·"}},
        {VK_OEM_COMMA, {L"¿", L"?", L"¡", L"!", L"«", L"»", L"“", L"”", L"‘", L"’"}},
        {VK_OEM_2, {L"¿"}},
    }},
    {L"Crimean Tatar", L"CRH", {
        {'A', {L"â"}},
        {'C', {L"ç"}},
        {'E', {L"€"}},
        {'G', {L"ğ"}},
        {'H', {L"₴"}},
        {'I', {L"ı", L"İ"}},
        {'N', {L"ñ"}},
        {'O', {L"ö"}},
        {'S', {L"ş"}},
        {'T', {L"₺"}},
        {'U', {L"ü"}},
    }},
    {L"Welsh", L"CY", {
        {'A', {L"â", L"ä", L"à", L"á"}},
        {'E', {L"ê", L"ë", L"è", L"é"}},
        {'I', {L"î", L"ï", L"ì", L"í"}},
        {'O', {L"ô", L"ö", L"ò", L"ó"}},
        {'P', {L"£"}},
        {'U', {L"û", L"ü", L"ù", L"ú"}},
        {'Y', {L"ŷ", L"ÿ", L"ỳ", L"ý"}},
        {'W', {L"ŵ", L"ẅ", L"ẁ", L"ẃ"}},
        {VK_OEM_COMMA, {L"‘", L"’", L"“", L"”"}},
    }},
    {L"Czech", L"CZ", {
        {'A', {L"á"}},
        {'C', {L"č"}},
        {'D', {L"ď"}},
        {'E', {L"ě", L"é"}},
        {'I', {L"í"}},
        {'N', {L"ň"}},
        {'O', {L"ó"}},
        {'R', {L"ř"}},
        {'S', {L"š"}},
        {'T', {L"ť"}},
        {'U', {L"ů", L"ú"}},
        {'Y', {L"ý"}},
        {'Z', {L"ž"}},
        {VK_OEM_COMMA, {L"„", L"“", L"‚", L"‘", L"»", L"«", L"›", L"‹"}},
    }},
    {L"German", L"DE", {
        {'A', {L"ä"}},
        {'E', {L"€"}},
        {'O', {L"ö"}},
        {'S', {L"ß"}},
        {'U', {L"ü"}},
        {VK_OEM_COMMA, {L"„", L"“", L"‚", L"‘", L"»", L"«", L"›", L"‹"}},
    }},
    {L"Danish", L"DK", {
        {'A', {L"å", L"æ"}},
        {'E', {L"€"}},
        {'O', {L"ø"}},
        {VK_OEM_COMMA, {L"»", L"«", L"“", L"”", L"›", L"‹", L"‘", L"’"}},
    }},
    {L"Greek", L"EL", {
        {'A', {L"α", L"ά"}},
        {'B', {L"β"}},
        {'C', {L"χ"}},
        {'D', {L"δ"}},
        {'E', {L"ε", L"έ", L"η", L"ή", L"€"}},
        {'F', {L"φ"}},
        {'G', {L"γ"}},
        {'I', {L"ι", L"ί"}},
        {'K', {L"κ"}},
        {'L', {L"λ"}},
        {'M', {L"μ"}},
        {'N', {L"ν"}},
        {'O', {L"ο", L"ό", L"ω", L"ώ"}},
        {'P', {L"π", L"φ", L"ψ"}},
        {'R', {L"ρ"}},
        {'S', {L"σ", L"ς"}},
        {'T', {L"τ", L"θ", L"ϑ"}},
        {'U', {L"υ", L"ύ"}},
        {'X', {L"ξ"}},
        {'Y', {L"υ"}},
        {'Z', {L"ζ"}},
        {VK_OEM_COMMA, {L"“", L"”", L"«", L"»"}},
    }},
    {L"Esperanto", L"EPO", {
        {'C', {L"ĉ"}},
        {'G', {L"ĝ"}},
        {'H', {L"ĥ"}},
        {'J', {L"ĵ"}},
        {'S', {L"ŝ"}},
        {'U', {L"ŭ"}},
    }},
    {L"Estonian", L"EST", {
        {'A', {L"ä"}},
        {'E', {L"€"}},
        {'O', {L"ö", L"õ"}},
        {'U', {L"ü"}},
        {'Z', {L"ž"}},
        {'S', {L"š"}},
        {VK_OEM_COMMA, {L"„", L"“", L"«", L"»"}},
    }},
    {L"Finnish", L"FI", {
        {'A', {L"ä", L"å"}},
        {'E', {L"€"}},
        {'O', {L"ö"}},
        {VK_OEM_COMMA, {L"”", L"’", L"»"}},
    }},
    {L"French", L"FR", {
        {'A', {L"à", L"â", L"á", L"ä", L"ã", L"æ"}},
        {'C', {L"ç"}},
        {'E', {L"é", L"è", L"ê", L"ë", L"€"}},
        {'I', {L"î", L"ï", L"í", L"ì"}},
        {'O', {L"ô", L"ö", L"ó", L"ò", L"õ", L"œ"}},
        {'U', {L"û", L"ù", L"ü", L"ú"}},
        {'Y', {L"ÿ", L"ý"}},
        {VK_OEM_COMMA, {L"«", L"»", L"‹", L"›", L"“", L"”", L"‘", L"’"}},
    }},
    {L"Irish", L"GA", {
        {'A', {L"á"}},
        {'E', {L"é", L"€"}},
        {'I', {L"í"}},
        {'O', {L"ó"}},
        {'U', {L"ú"}},
        {VK_OEM_COMMA, {L"“", L"”", L"‘", L"’"}},
    }},
    {L"Scottish Gaelic", L"GD", {
        {'A', {L"à"}},
        {'E', {L"è"}},
        {'I', {L"ì"}},
        {'O', {L"ò"}},
        {'P', {L"£"}},
        {'U', {L"ù"}},
        {VK_OEM_COMMA, {L"“", L"”", L"‘", L"’"}},
    }},
    {L"Hebrew", L"HE", {
        {'A', {L"שׂ", L"שׁ", L"\u05b0"}},
        {'B', {L"׆"}},
        {'E', {L"\u05b8", L"\u05b3", L"\u05bb"}},
        {'G', {L"ױ"}},
        {'H', {L"ײ", L"ײַ", L"ׯ", L"\u05b4"}},
        {'M', {L"\u05b5"}},
        {'N', {L"₪"}},
        {'P', {L"\u05b7", L"\u05b2"}},
        {'S', {L"\u05bc"}},
        {'T', {L"ﭏ"}},
        {'U', {L"וֹ", L"וּ", L"װ", L"\u05b9"}},
        {'X', {L"\u05b6", L"\u05b1"}},
        {'Y', {L"ױ"}},
        {VK_OEM_COMMA, {L"”", L"’", L"'", L"״", L"׳"}},
        {VK_OEM_PERIOD, {L"\u05ab", L"\u05bd", L"\u05bf"}},
        {VK_OEM_MINUS, {L"־"}},
    }},
    {L"Croatian", L"HR", {
        {'C', {L"ć", L"č"}},
        {'D', {L"đ"}},
        {'E', {L"€"}},
        {'S', {L"š"}},
        {'Z', {L"ž"}},
        {VK_OEM_COMMA, {L"„", L"“", L"»", L"«"}},
    }},
    {L"Hungarian", L"HU", {
        {'A', {L"á"}},
        {'E', {L"é"}},
        {'I', {L"í"}},
        {'O', {L"ó", L"ő", L"ö"}},
        {'U', {L"ú", L"ű", L"ü"}},
        {'Y', {L"ÿ", L"ý"}},
        {VK_OEM_COMMA, {L"„", L"”", L"»", L"«"}},
    }},
    {L"Icelandic", L"IS", {
        {'A', {L"á", L"æ"}},
        {'D', {L"ð"}},
        {'E', {L"é"}},
        {'I', {L"í"}},
        {'O', {L"ó", L"ö"}},
        {'U', {L"ú"}},
        {'Y', {L"ý"}},
        {'T', {L"þ"}},
        {VK_OEM_COMMA, {L"„", L"“", L"‚", L"‘"}},
    }},
    {L"Italian", L"IT", {
        {'A', {L"à"}},
        {'E', {L"è", L"é", L"ə", L"€"}},
        {'I', {L"ì", L"í"}},
        {'O', {L"ò", L"ó"}},
        {'U', {L"ù", L"ú"}},
        {VK_OEM_COMMA, {L"«", L"»", L"“", L"”", L"‘", L"’"}},
    }},
    {L"Kurdish", L"KU", {
        {'C', {L"ç"}},
        {'E', {L"ê", L"€"}},
        {'I', {L"î"}},
        {'O', {L"ö", L"ô"}},
        {'L', {L"ł"}},
        {'N', {L"ň"}},
        {'R', {L"ř"}},
        {'S', {L"ş"}},
        {'U', {L"û", L"ü"}},
        {VK_OEM_COMMA, {L"«", L"»", L"“", L"”"}},
    }},
    {L"Lithuanian", L"LT", {
        {'A', {L"ą"}},
        {'C', {L"č"}},
        {'E', {L"ę", L"ė", L"€"}},
        {'I', {L"į"}},
        {'S', {L"š"}},
        {'U', {L"ų", L"ū"}},
        {'Z', {L"ž"}},
        {VK_OEM_COMMA, {L"„", L"“", L"‚", L"‘"}},
    }},
    {L"Māori", L"MI", {
        {'A', {L"ā"}},
        {'E', {L"ē"}},
        {'I', {L"ī"}},
        {'O', {L"ō"}},
        {'S', {L"$"}},
        {'U', {L"ū"}},
        {VK_OEM_COMMA, {L"“", L"”", L"‘", L"’"}},
    }},
    {L"Macedonian", L"MK", {
        {'E', {L"ѐ"}},
        {'I', {L"ѝ"}},
        {VK_OEM_COMMA, {L"„", L"“", L"’", L"‘"}},
    }},
    {L"Maltese", L"MT", {
        {'A', {L"à"}},
        {'C', {L"ċ"}},
        {'E', {L"è", L"€"}},
        {'G', {L"ġ"}},
        {'H', {L"ħ"}},
        {'I', {L"ì"}},
        {'O', {L"ò"}},
        {'U', {L"ù"}},
        {'Z', {L"ż"}},
    }},
    {L"Dutch", L"NL", {
        {'A', {L"á", L"à", L"ä"}},
        {'C', {L"ç"}},
        {'E', {L"é", L"è", L"ë", L"ê", L"€"}},
        {'I', {L"í", L"ï", L"î"}},
        {'N', {L"ñ"}},
        {'O', {L"ó", L"ö", L"ô"}},
        {'U', {L"ú", L"ü", L"û"}},
        {VK_OEM_COMMA, {L"“", L"„", L"”", L"‘", L",", L"’"}},
    }},
    {L"Norwegian", L"NO", {
        {'A', {L"å", L"æ"}},
        {'E', {L"€", L"é"}},
        {'O', {L"ø"}},
        {'S', {L"$"}},
        {VK_OEM_COMMA, {L"«", L"»", L",", L"‘", L"’", L"„", L"“"}},
    }},
    {L"Pinyin", L"PI", {
        {'1', {L"\u0304", L"ˉ"}},
        {'2', {L"\u0301", L"ˊ"}},
        {'3', {L"\u030c", L"ˇ"}},
        {'4', {L"\u0300", L"ˋ"}},
        {'5', {L"·"}},
        {'A', {L"ā", L"á", L"ǎ", L"à", L"ɑ", L"ɑ\u0304", L"ɑ\u0301", L"ɑ\u030c", L"ɑ\u0300"}},
        {'C', {L"ĉ"}},
        {'E', {L"ē", L"é", L"ě", L"è", L"ê", L"ê\u0304", L"ế", L"ê\u030c", L"ề"}},
        {'I', {L"ī", L"í", L"ǐ", L"ì"}},
        {'M', {L"m\u0304", L"ḿ", L"m\u030c", L"m\u0300"}},
        {'N', {L"n\u0304", L"ń", L"ň", L"ǹ", L"ŋ", L"ŋ\u0304", L"ŋ\u0301", L"ŋ\u030c", L"ŋ\u0300"}},
        {'O', {L"ō", L"ó", L"ǒ", L"ò"}},
        {'S', {L"ŝ"}},
        {'U', {L"ū", L"ú", L"ǔ", L"ù", L"ü", L"ǖ", L"ǘ", L"ǚ", L"ǜ"}},
        {'V', {L"ü", L"ǖ", L"ǘ", L"ǚ", L"ǜ"}},
        {'Y', {L"¥"}},
        {'Z', {L"ẑ"}},
        {VK_OEM_COMMA, {L"“", L"”", L"‘", L"’", L"「", L"」", L"『", L"』"}},
    }},
    {L"Pitjantjatjara", L"PJT", {
        {'L', {L"ḻ"}},
        {'N', {L"ṉ"}},
        {'R', {L"ṟ"}},
        {'T', {L"ṯ"}},
    }},
    {L"Polish", L"PL", {
        {'A', {L"ą"}},
        {'C', {L"ć"}},
        {'E', {L"ę", L"€"}},
        {'L', {L"ł"}},
        {'N', {L"ń"}},
        {'O', {L"ó"}},
        {'S', {L"ś"}},
        {'Z', {L"ż", L"ź"}},
        {VK_OEM_COMMA, {L"„", L"”", L"‘", L"’", L"»", L"«"}},
    }},
    {L"Portuguese", L"PT", {
        {'A', {L"á", L"à", L"â", L"ã", L"ª"}},
        {'C', {L"ç"}},
        {'E', {L"é", L"ê", L"€"}},
        {'I', {L"í"}},
        {'O', {L"ô", L"ó", L"õ", L"º"}},
        {'S', {L"$"}},
        {'U', {L"ú"}},
        {VK_OEM_COMMA, {L"“", L"”", L"‘", L"’", L"«", L"»"}},
    }},
    {L"Romanian", L"RO", {
        {'A', {L"ă", L"â"}},
        {'I', {L"î"}},
        {'S', {L"ș"}},
        {'T', {L"ț"}},
        {VK_OEM_COMMA, {L"„", L"”", L"«", L"»"}},
    }},
    {L"Slovak", L"SK", {
        {'A', {L"á", L"ä"}},
        {'C', {L"č"}},
        {'D', {L"ď"}},
        {'E', {L"é", L"€"}},
        {'I', {L"í"}},
        {'L', {L"ľ", L"ĺ"}},
        {'N', {L"ň"}},
        {'O', {L"ó", L"ô"}},
        {'R', {L"ŕ"}},
        {'S', {L"š"}},
        {'T', {L"ť"}},
        {'U', {L"ú"}},
        {'Y', {L"ý"}},
        {'Z', {L"ž"}},
        {VK_OEM_COMMA, {L"„", L"“", L"‚", L"‘", L"»", L"«", L"›", L"‹"}},
    }},
    {L"Slovenian", L"SL", {
        {'C', {L"č", L"ć"}},
        {'E', {L"€"}},
        {'S', {L"š"}},
        {'Z', {L"ž"}},
        {VK_OEM_COMMA, {L"„", L"“", L"»", L"«"}},
    }},
    {L"Spanish", L"SP", {
        {'1', {L"¡"}},
        {'A', {L"á"}},
        {'E', {L"é", L"€"}},
        {'H', {L"ḥ"}},
        {'I', {L"í"}},
        {'L', {L"ḷ"}},
        {'N', {L"ñ"}},
        {'O', {L"ó"}},
        {'U', {L"ú", L"ü"}},
        {VK_OEM_COMMA, {L"¿", L"?", L"¡", L"!", L"«", L"»", L"“", L"”", L"‘", L"’"}},
        {VK_OEM_2, {L"¿"}},
    }},
    {L"Serbian Latin", L"SR", {
        {'C', {L"ć", L"č"}},
        {'D', {L"đ"}},
        {'S', {L"š"}},
        {'Z', {L"ž"}},
        {VK_OEM_COMMA, {L"„", L"“", L"‚", L"’", L"»", L"«", L"›", L"‹"}},
    }},
    {L"Serbian Cyrillic", L"SR_CYRL", {
        {'D', {L"ђ", L"џ"}},
        {'L', {L"љ"}},
        {'N', {L"њ"}},
        {'C', {L"ћ"}},
    }},
    {L"Swedish", L"SV", {
        {'A', {L"å", L"ä"}},
        {'E', {L"é"}},
        {'O', {L"ö"}},
        {VK_OEM_COMMA, {L"”", L"’", L"»", L"«"}},
    }},
    {L"Turkish", L"TK", {
        {'A', {L"â"}},
        {'C', {L"ç"}},
        {'E', {L"ë", L"€"}},
        {'G', {L"ğ"}},
        {'I', {L"ı", L"İ", L"î"}},
        {'O', {L"ö", L"ô"}},
        {'S', {L"ş"}},
        {'T', {L"₺"}},
        {'U', {L"ü", L"û"}},
        {VK_OEM_COMMA, {L"“", L"”", L"‘", L"’", L"«", L"»", L"‹", L"›"}},
    }},
    {L"Vietnamese", L"VI", {
        {'A', {L"à", L"ả", L"ã", L"á", L"ạ", L"ă", L"ằ", L"ẳ", L"ẵ", L"ắ", L"ặ", L"â", L"ầ", L"ẩ", L"ẫ", L"ấ", L"ậ"}},
        {'D', {L"đ", L"₫"}},
        {'E', {L"è", L"ẻ", L"ẽ", L"é", L"ẹ", L"ê", L"ề", L"ể", L"ễ", L"ế", L"ệ"}},
        {'I', {L"ì", L"ỉ", L"ĩ", L"í", L"ị"}},
        {'O', {L"ò", L"ỏ", L"õ", L"ó", L"ọ", L"ô", L"ồ", L"ổ", L"ỗ", L"ố", L"ộ", L"ơ", L"ờ", L"ở", L"ỡ", L"ớ", L"ợ"}},
        {'U', {L"ù", L"ủ", L"ũ", L"ú", L"ụ", L"ư", L"ừ", L"ử", L"ữ", L"ứ", L"ự"}},
        {'Y', {L"ỳ", L"ỷ", L"ỹ", L"ý", L"ỵ"}},
    }},
    {L"Currency", L"CUR", {
        {'B', {L"฿", L"в"}},
        {'C', {L"¢", L"₡", L"č"}},
        {'D', {L"₫"}},
        {'E', {L"€"}},
        {'F', {L"ƒ"}},
        {'H', {L"₴"}},
        {'K', {L"₭"}},
        {'L', {L"ł"}},
        {'N', {L"л"}},
        {'M', {L"₼"}},
        {'P', {L"£", L"₽", L"₱"}},
        {'R', {L"₹", L"៛", L"﷼"}},
        {'S', {L"$", L"₪"}},
        {'T', {L"₮", L"₺", L"₸"}},
        {'W', {L"₩"}},
        {'Y', {L"¥"}},
    }},
    {L"Greek Polytonic", L"GRC", {
        {'A', {L"α", L"ἀ", L"ἁ", L"ὰ", L"ά", L"ᾶ", L"ᾱ", L"ᾰ", L"ἂ", L"ἃ", L"ἄ", L"ἅ", L"ἆ", L"ἇ", L"ᾳ", L"ᾀ", L"ᾁ", L"ᾴ", L"ᾲ", L"ᾷ", L"ᾄ", L"ᾅ", L"ᾂ", L"ᾃ", L"ᾆ", L"ᾇ"}},
        {'B', {L"β"}},
        {'C', {L"χ", L"ϲ"}},
        {'D', {L"δ"}},
        {'E', {L"ε", L"ἐ", L"ἑ", L"ὲ", L"έ", L"ἒ", L"ἓ", L"ἔ", L"ἕ"}},
        {'F', {L"φ", L"ϝ"}},
        {'G', {L"γ"}},
        {'H', {L"η", L"ἠ", L"ἡ", L"ὴ", L"ή", L"ῆ", L"ἢ", L"ἣ", L"ἤ", L"ἥ", L"ἦ", L"ἧ", L"ῃ", L"ᾐ", L"ᾑ", L"ῄ", L"ῂ", L"ῇ", L"ᾔ", L"ᾕ", L"ᾒ", L"ᾓ", L"ᾖ", L"ᾗ"}},
        {'I', {L"ι", L"ἰ", L"ἱ", L"ὶ", L"ί", L"ῖ", L"ῑ", L"ῐ", L"ἲ", L"ἳ", L"ἴ", L"ἵ", L"ἶ", L"ἷ", L"ϊ", L"ΐ", L"ῒ", L"ῗ"}},
        {'K', {L"κ"}},
        {'L', {L"λ"}},
        {'M', {L"μ"}},
        {'N', {L"ν"}},
        {'O', {L"ο", L"ὀ", L"ὁ", L"ὸ", L"ό", L"ὂ", L"ὃ", L"ὄ", L"ὅ"}},
        {'P', {L"π", L"φ", L"ψ", L"ρ"}},
        {'Q', {L"ϙ", L"ϟ"}},
        {'R', {L"ρ", L"ῤ", L"ῥ"}},
        {'S', {L"σ", L"ς", L"ϛ", L"ϲ", L"ϡ"}},
        {'T', {L"τ", L"θ", L"ϑ"}},
        {'U', {L"υ", L"ὐ", L"ὑ", L"ὺ", L"ύ", L"ῦ", L"ῡ", L"ῠ", L"ὒ", L"ὓ", L"ὔ", L"ὕ", L"ὖ", L"ὗ", L"ϋ", L"ΰ", L"ῢ", L"ῧ"}},
        {'V', {L"β", L"ϝ"}},
        {'W', {L"ω", L"ὠ", L"ὡ", L"ὼ", L"ώ", L"ῶ", L"ὢ", L"ὣ", L"ὤ", L"ὥ", L"ὦ", L"ὧ", L"ῳ", L"ᾠ", L"ᾡ", L"ῴ", L"ῲ", L"ῷ", L"ᾤ", L"ᾥ", L"ᾢ", L"ᾣ", L"ᾦ", L"ᾧ"}},
        {'X', {L"ξ", L"χ"}},
        {'Y', {L"υ", L"ὐ", L"ὑ", L"ὺ", L"ύ", L"ῦ", L"ῡ", L"ῠ", L"ὒ", L"ὓ", L"ὔ", L"ὕ", L"ὖ", L"ὗ", L"ϋ", L"ΰ", L"ῢ", L"ῧ"}},
        {'Z', {L"ζ"}},
        {VK_OEM_COMMA, {L"“", L"”", L"‘", L"’", L";", L"`", L"´"}},
        {VK_OEM_PERIOD, {L"·"}},
    }},
    {L"IPA", L"IPA", {
        {'A', {L"ɑ", L"æ", L"ɒ", L"ɐ"}},
        {'B', {L"β", L"ʙ", L"ɓ", L"ʘ"}},
        {'C', {L"ç", L"χ", L"ǂ"}},
        {'D', {L"ð", L"ɗ", L"ɖ", L"ǀ"}},
        {'E', {L"ə", L"ɛ", L"ɚ", L"ɘ", L"ɜ", L"ɵ", L"ɞ", L"æ", L"œ"}},
        {'F', {L"ɸ"}},
        {'G', {L"ɡ", L"ɣ", L"ɢ", L"ɠ", L"ʛ"}},
        {'H', {L"ɦ", L"ħ", L"ɥ", L"ʜ", L"ɧ", L"ʱ"}},
        {'I', {L"ɪ", L"ɨ"}},
        {'J', {L"ɟ", L"ʝ", L"ʄ"}},
        {'L', {L"ɫ", L"ʎ", L"ɬ", L"ɮ", L"ɭ", L"ʟ", L"ɺ", L"ꞎ", L"ǁ"}},
        {'M', {L"ɱ"}},
        {'N', {L"ŋ", L"ɲ", L"ɳ", L"ɴ"}},
        {'O', {L"ɔ", L"ø", L"œ", L"ɤ", L"ɶ", L"ʘ"}},
        {'R', {L"ɹ", L"ɾ", L"ʁ", L"ʀ", L"ɻ", L"ɽ"}},
        {'S', {L"ʃ", L"ɕ", L"ʂ"}},
        {'T', {L"θ", L"ʈ", L"ǃ"}},
        {'U', {L"ʊ", L"ʉ"}},
        {'V', {L"ʌ", L"ʋ", L"ⱱ"}},
        {'W', {L"ʍ", L"ɯ", L"ɰ"}},
        {'X', {L"χ"}},
        {'Y', {L"ʎ", L"ʏ"}},
        {'Z', {L"ʒ", L"ʐ", L"ʑ"}},
        {VK_OEM_COMMA, {L"ʔ", L"ʕ", L"ʡ", L"ʢ"}},
        {VK_OEM_PERIOD, {L"ˈ", L"ˌ", L"ː", L"ʼ", L"\u031D", L"\u0325", L"\u031A", L"\u0361", L"\u035C"}},
        {VK_OEM_2, {L"ʔ"}},
    }},
    {L"Proto Indo European", L"PIE", {
        {'A', {L"ā"}},
        {'E', {L"ē"}},
        {'O', {L"ō"}},
        {'K', {L"ḱ"}},
        {'G', {L"ǵ"}},
        {'R', {L"r̥"}},
        {'L', {L"l̥"}},
        {'M', {L"m̥"}},
        {'N', {L"n̥"}},
    }},
    {L"Romanization", L"ROM", {
        {'A', {L"á", L"â", L"ă", L"ā"}},
        {'B', {L"ḇ"}},
        {'C', {L"č", L"ç"}},
        {'D', {L"ḑ", L"ḍ", L"ḏ", L"ḏ\u0323"}},
        {'E', {L"ê", L"ě", L"ĕ", L"ē", L"é", L"ə"}},
        {'G', {L"ġ", L"ǧ", L"ğ", L"ḡ", L"g\u0303", L"g\u0331"}},
        {'H', {L"ḧ", L"ḩ", L"ḥ", L"ḫ", L"h\u0331"}},
        {'I', {L"í", L"ı", L"î", L"ī", L"ı\u0307\u0304"}},
        {'J', {L"ǰ", L"j\u0331"}},
        {'K', {L"ḳ", L"ḵ"}},
        {'L', {L"ł"}},
        {'N', {L"ⁿ", L"ñ"}},
        {'O', {L"ó", L"ô", L"ö", L"ŏ", L"ō", L"ȫ"}},
        {'P', {L"p\u0304"}},
        {'R', {L"ṙ", L"ṛ"}},
        {'S', {L"ś", L"š", L"ş", L"ṣ", L"s\u0331", L"ṣ\u0304"}},
        {'T', {L"ẗ", L"ţ", L"ṭ", L"ṯ"}},
        {'U', {L"ú", L"û", L"ü", L"ū", L"ǖ"}},
        {'V', {L"v\u0307", L"ṿ", L"ᵛ"}},
        {'Y', {L"̀y"}},
        {'Z', {L"ż", L"ž", L"z\u0304", L"z\u0327", L"ẓ", L"z\u0324", L"ẕ"}},
        {VK_OEM_PERIOD, {L"’", L"ʾ", L"ʿ", L"′", L"…"}},
    }},
    {L"Special", L"SPECIAL", {
        {'0', {L"₀", L"⁰", L"°", L"↉", L"₎", L"⁾"}},
        {'1', {L"₁", L"¹", L"½", L"⅓", L"¼", L"⅕", L"⅙", L"⅐", L"⅛", L"⅑", L"⅒"}},
        {'2', {L"₂", L"²", L"⅔", L"⅖"}},
        {'3', {L"₃", L"³", L"¾", L"⅗", L"⅜"}},
        {'4', {L"₄", L"⁴", L"⅘"}},
        {'5', {L"₅", L"⁵", L"⅚", L"⅝"}},
        {'6', {L"₆", L"⁶"}},
        {'7', {L"₇", L"⁷", L"⅞"}},
        {'8', {L"₈", L"⁸", L"∞"}},
        {'9', {L"₉", L"⁹", L"₍", L"⁽"}},
        {'A', {L"ȧ", L"ǽ", L"∀", L"ᵃ", L"ₐ"}},
        {'B', {L"ḃ", L"ᵇ"}},
        {'C', {L"ċ", L"°C", L"©", L"ℂ", L"∁", L"ᶜ"}},
        {'D', {L"ḍ", L"ḋ", L"∂", L"ᵈ"}},
        {'E', {L"∈", L"∃", L"∄", L"∉", L"ĕ", L"ᵉ", L"ₑ"}},
        {'F', {L"ḟ", L"°F", L"ᶠ"}},
        {'G', {L"ģ", L"ǧ", L"ġ", L"ĝ", L"ǥ", L"ᵍ"}},
        {'H', {L"ḣ", L"ĥ", L"ħ", L"ʰ", L"ₕ"}},
        {'I', {L"ⁱ", L"ᵢ"}},
        {'J', {L"ĵ", L"ʲ", L"ⱼ"}},
        {'K', {L"ķ", L"ǩ", L"ᵏ", L"ₖ"}},
        {'L', {L"ļ", L"₺", L"ˡ", L"ₗ"}},
        {'M', {L"ṁ", L"ᵐ", L"ₘ"}},
        {'N', {L"ņ", L"ṅ", L"ⁿ", L"ℕ", L"№", L"ₙ"}},
        {'O', {L"ȯ", L"∅", L"⌀", L"ᵒ", L"ₒ"}},
        {'P', {L"ṗ", L"℗", L"∏", L"¶", L"ᵖ", L"ₚ", L"‰", L"‱"}},
        {'Q', {L"ℚ", L"𐞥"}},
        {'R', {L"ṙ", L"®", L"ℝ", L"ʳ", L"ᵣ"}},
        {'S', {L"ṡ", L"§", L"∑", L"∫", L"ˢ", L"ₛ"}},
        {'T', {L"ţ", L"ṫ", L"ŧ", L"™", L"ᵗ", L"ₜ"}},
        {'U', {L"ŭ", L"ᵘ", L"ᵤ"}},
        {'V', {L"V̇", L"ᵛ", L"ᵥ"}},
        {'W', {L"ẇ", L"ʷ"}},
        {'X', {L"ẋ", L"×", L"ˣ", L"ₓ"}},
        {'Y', {L"ẏ", L"ꝡ", L"ʸ"}},
        {'Z', {L"ʒ", L"ǯ", L"ℤ", L"ᶻ"}},
        {VK_OEM_COMMA, {L"∙", L"₋", L"⁻", L"–", L"√", L"‟", L"⟪", L"⟫", L"‛", L"⟨", L"⟩", L"″", L"‴", L"⁗"}},
        {VK_OEM_PERIOD, {L"…", L"⁝", L"\u0300", L"\u0301", L"\u0302", L"\u0303", L"\u0304", L"\u0308", L"\u030B", L"\u030C"}},
        {VK_OEM_MINUS, {L"~", L"‐", L"‑", L"‒", L"–", L"—", L"―", L"⁓", L"−", L"⸺", L"⸻", L"∓", L"₋", L"⁻"}},
        {VK_OEM_2, {L"÷", L"√", L"‽", L"⸘"}},
        {VK_DIVIDE, {L"÷", L"√"}},
        {VK_MULTIPLY, {L"×", L"⋅", L"ˣ", L"ₓ"}},
        {VK_OEM_PLUS, {L"≤", L"≥", L"≠", L"≈", L"≙", L"⊕", L"⊗", L"±", L"≅", L"≡", L"₊", L"⁺", L"₌", L"⁼"}},
        {VK_OEM_5, {L"`", L"~"}},
    }},
};


enum class Activation { Space, Arrows, Either, Hold, Custom };
enum class Position { TopLeft, Top, TopRight, Left, Center, Right, BottomLeft, Bottom, BottomRight };

struct Hotkey {
    UINT key = 0;
    UINT modifiers = 0;
};

struct Settings {
    Activation activation = Activation::Space;
    Hotkey customHotkey;
    Position position = Position::Center;
    int delay = 100;
    int holdDuration = 500;
    std::vector<std::wstring> inputLanguages;
    bool skipGames = true;
    bool showUnicode = false;
    bool sortByUsage = false;
    bool startFromLeft = false;
    std::vector<std::wstring> excludedApps;
    std::array<std::vector<std::wstring>, 256> lower;
    std::array<std::vector<std::wstring>, 256> upper;
};

struct Target {
    HWND window{};
    HWND focus{};
    HKL layout{};
    bool operator==(const Target&) const = default;
};

struct Usage {
    int count;
    unsigned lastUsed;
};

constexpr wchar_t kWindowClass[] = L"WindhawkQuickAccentPicker";
constexpr UINT kUpdatePicker = WM_APP + 1;
constexpr UINT kReloadSettings = WM_APP + 2;
constexpr UINT kSaveUsage = WM_APP + 3;
constexpr UINT_PTR kPickerTimer = 1;

Settings g_settings;
std::unordered_map<std::wstring, Usage> g_usage;
unsigned g_usageSequence;
HANDLE g_thread;
HANDLE g_stop;
DWORD g_threadId;
HWND g_picker;
Target g_target;
std::array<bool, 256> g_keyDown;
std::array<bool, 256> g_swallowed;
UINT g_owner;
UINT g_firstTrigger;
bool g_ownerUppercase;
std::array<bool, 2> g_navigationShift;
ULONGLONG g_pressedAt;
ULONGLONG g_showAt;
std::vector<std::wstring> g_candidates;
int g_selection;
int g_cellWidth;
int g_cellHeight;
int g_padding;
int g_pageSize;
bool g_layoutDirty;
HMODULE g_icu;

std::wstring ReadStringSetting(PCWSTR name) {
    PCWSTR value = Wh_GetStringSetting(name);
    std::wstring result(value);
    Wh_FreeStringSetting(value);
    return result;
}

std::vector<std::wstring> Split(std::wstring_view text) {
    std::vector<std::wstring> result;
    while (!text.empty()) {
        size_t end = text.find_first_of(L",;\r\n");
        auto value = text.substr(0, end);
        size_t start = value.find_first_not_of(L" \t");
        if (start != std::wstring_view::npos) {
            result.emplace_back(value.substr(start, value.find_last_not_of(L" \t") + 1 - start));
        }
        if (end == std::wstring_view::npos) {
            break;
        }
        text.remove_prefix(end + 1);
    }
    return result;
}

bool Equal(std::wstring_view left, std::wstring_view right) {
    return CompareStringOrdinal(left.data(), static_cast<int>(left.size()),
                                right.data(), static_cast<int>(right.size()), TRUE) == CSTR_EQUAL;
}

std::wstring ToUpper(std::wstring value) {
    if (value == L"ß") return L"ẞ";
    if (value == L"ǰ") return L"J\u030c";
    if (value == L"ı\u0307\u0304") return L"İ\u0304";
    if (value == L"ı") return L"İ";
    if (value == L"ᵛ") return L"ⱽ";
    if (value == L"ⁿ") return L"ᴺ";
    if (value == L"ϑ") return {};
    CharUpperBuffW(value.data(), static_cast<DWORD>(value.size()));
    return value;
}

std::vector<std::wstring> ReadSettingRows(PCWSTR format) {
    std::vector<std::wstring> selected;
    // Windhawk returns the same value for an empty row and a missing row.
    // Keep reading because a later row can still contain a value.
    constexpr int maxRows = 256;
    for (int index = 0; index < maxRows; ++index) {
        PCWSTR setting = Wh_GetStringSetting(format, index);
        if (*setting) selected.emplace_back(setting);
        Wh_FreeStringSetting(setting);
    }
    return selected;
}

std::vector<std::wstring> ReadPreviousCharacterSets() {
    if (Wh_GetIntSetting(L"AllCharacterSets")) return {L"All"};

    constexpr std::wstring_view specialSets[] = {L"CUR", L"GRC", L"IPA", L"PIE", L"ROM", L"SPECIAL"};
    std::vector<std::wstring> checked;
    for (const auto& set : kCharacterSets) {
        const bool special = std::find(std::begin(specialSets), std::end(specialSets), set.code) != std::end(specialSets);
        if (Wh_GetIntSetting(special ? L"SpecialCharacterSets.%ls" : L"LanguageCharacterSets.%ls", set.code.data())) {
            checked.emplace_back(set.code);
        }
    }

    const bool preserveText = Wh_GetIntSetting(L"PreservePreviousCharacterSets");
    if (preserveText && checked.empty()) return checked;
    if (!checked.empty() && (!preserveText || checked.size() != 1 || checked.front() != L"TK")) return checked;

    auto text = Split(ReadStringSetting(L"CharacterSets"));
    if (!text.empty()) return text;
    return {L"TK"};
}

UINT ModifierForKey(UINT key) {
    switch (key) {
        case VK_CONTROL:
        case VK_LCONTROL:
        case VK_RCONTROL:
            return MOD_CONTROL;
        case VK_MENU:
        case VK_LMENU:
        case VK_RMENU:
            return MOD_ALT;
        case VK_SHIFT:
        case VK_LSHIFT:
        case VK_RSHIFT:
            return MOD_SHIFT;
        case VK_LWIN:
        case VK_RWIN:
            return MOD_WIN;
    }
    return 0;
}

UINT ParseHotkeyKey(const std::wstring& text) {
    if (text.size() == 1) {
        const wchar_t ch = towupper(text.front());
        if (ch >= L'A' && ch <= L'Z') return ch;
    }

    auto number = [](const wchar_t* start) -> UINT {
        if (*start < L'0' || *start > L'9') return 0;
        wchar_t* end;
        const auto result = wcstoul(start, &end, 10);
        return *end == L'\0' && result < 256 ? static_cast<UINT>(result) : 0;
    };
    if (text.size() > 1 && (text.front() == L'F' || text.front() == L'f')) {
        UINT function = number(text.c_str() + 1);
        if (function >= 1 && function <= 24) return VK_F1 + function - 1;
    }

    constexpr std::pair<std::wstring_view, UINT> keys[] = {
        {L"Space", VK_SPACE}, {L"Tab", VK_TAB}, {L"Enter", VK_RETURN}, {L"Escape", VK_ESCAPE},
        {L"Left", VK_LEFT}, {L"Right", VK_RIGHT}, {L"Up", VK_UP}, {L"Down", VK_DOWN},
        {L"Home", VK_HOME}, {L"End", VK_END}, {L"PageUp", VK_PRIOR}, {L"PageDown", VK_NEXT},
        {L"Insert", VK_INSERT}, {L"Delete", VK_DELETE}, {L"Backspace", VK_BACK},
    };
    for (const auto& [name, key] : keys) {
        if (Equal(text, name)) return key;
    }

    return number(text.c_str());
}

Hotkey ParseHotkey(std::wstring_view text) {
    Hotkey hotkey;
    while (!text.empty()) {
        size_t separator = text.find(L'+');
        auto part = text.substr(0, separator);
        const size_t start = part.find_first_not_of(L" \t");
        if (start == part.npos) return {};
        part = part.substr(start, part.find_last_not_of(L" \t") - start + 1);

        if (separator == text.npos) {
            hotkey.key = ParseHotkeyKey(std::wstring(part));
            if (hotkey.key < VK_BACK || ModifierForKey(hotkey.key) || hotkey.key == VK_PACKET || hotkey.key == VK_PROCESSKEY) {
                return {};
            }
            return hotkey;
        }

        UINT modifier;
        if (Equal(part, L"Ctrl")) modifier = MOD_CONTROL;
        else if (Equal(part, L"Alt")) modifier = MOD_ALT;
        else if (Equal(part, L"Shift")) modifier = MOD_SHIFT;
        else if (Equal(part, L"Win")) modifier = MOD_WIN;
        else return {};
        if (hotkey.modifiers & modifier) return {};
        hotkey.modifiers |= modifier;
        text.remove_prefix(separator + 1);
    }
    return {};
}

void LoadSettings() {
    auto settings = std::make_unique<Settings>();
    auto activation = ReadStringSetting(L"Activation");
    if (activation == L"arrows") settings->activation = Activation::Arrows;
    if (activation == L"either") settings->activation = Activation::Either;
    if (activation == L"hold") settings->activation = Activation::Hold;
    if (activation == L"custom") {
        settings->activation = Activation::Custom;
        auto hotkey = ReadStringSetting(L"CustomHotkey");
        settings->customHotkey = hotkey.empty() ? Hotkey{VK_F8} : ParseHotkey(hotkey);
    }

    constexpr std::wstring_view positions[] = {
        L"topLeft", L"top", L"topRight", L"left", L"center", L"right",
        L"bottomLeft", L"bottom", L"bottomRight",
    };
    auto position = ReadStringSetting(L"Position");
    auto match = std::find(std::begin(positions), std::end(positions), position);
    if (match != std::end(positions)) settings->position = static_cast<Position>(match - positions);

    settings->delay = std::clamp(Wh_GetIntSetting(L"InputDelay"), 0, 2000);
    settings->holdDuration = std::clamp(Wh_GetIntSetting(L"HoldDuration"), 100, 5000);
    settings->inputLanguages = ReadSettingRows(L"InputLanguages[%d]");
    if (std::find(settings->inputLanguages.begin(), settings->inputLanguages.end(), L"any") != settings->inputLanguages.end()) {
        settings->inputLanguages.clear();
    } else if (settings->inputLanguages.empty() && ReadStringSetting(L"KeyboardLayout") == L"english") {
        settings->inputLanguages.emplace_back(L"en");
    }
    settings->skipGames = Wh_GetIntSetting(L"SkipGames");
    settings->showUnicode = Wh_GetIntSetting(L"ShowUnicode");
    settings->sortByUsage = Wh_GetIntSetting(L"SortByUsage");
    settings->startFromLeft = Wh_GetIntSetting(L"StartFromLeft");
    for (const auto& row : ReadSettingRows(L"ExcludedApplications[%d]")) {
        const auto names = Split(row);
        settings->excludedApps.insert(settings->excludedApps.end(), names.begin(), names.end());
    }

    const auto selected = ReadSettingRows(L"SelectedCharacterSets[%d]");
    const bool selectAll = std::find(selected.begin(), selected.end(), L"all") != selected.end();
    const bool usePrevious = !selectAll && std::find(selected.begin(), selected.end(), L"default") != selected.end();
    const auto previous = usePrevious ? ReadPreviousCharacterSets() : std::vector<std::wstring>{};
    const bool previousAll = std::any_of(previous.begin(), previous.end(), [](const auto& name) { return Equal(name, L"All"); });

    for (const auto& set : kCharacterSets) {
        const bool enabled = std::find(selected.begin(), selected.end(), set.code) != selected.end();
        const bool previouslyEnabled = std::any_of(previous.begin(), previous.end(), [&](const auto& name) {
            return Equal(name, set.name) || Equal(name, set.code);
        });
        if (!selectAll && !previousAll && !enabled && !previouslyEnabled) continue;
        for (const auto& mapping : set.mappings) {
            auto& lower = settings->lower[mapping.key];
            auto& upper = settings->upper[mapping.key];
            for (auto character : mapping.characters) {
                if (std::find(lower.begin(), lower.end(), character) == lower.end()) {
                    lower.emplace_back(character);
                    auto capital = ToUpper(std::wstring(character));
                    if (!capital.empty() &&
                        (!settings->sortByUsage || std::find(upper.begin(), upper.end(), capital) == upper.end())) {
                        upper.push_back(std::move(capital));
                    }
                }
            }
        }
    }
    if (g_settings.showUnicode != settings->showUnicode && !settings->showUnicode && g_icu) {
        FreeLibrary(g_icu);
        g_icu = nullptr;
    }
    g_settings = std::move(*settings);
}

void LoadUsage() {
    std::vector<wchar_t> saved(32768);
    if (!Wh_GetStringValue(L"Usage", saved.data(), saved.size())) return;
    std::wstring_view remaining(saved.data());
    while (!remaining.empty()) {
        size_t end = remaining.find(L'\n');
        auto row = remaining.substr(0, end);
        size_t first = row.find(L'\t');
        size_t second = row.find(L'\t', first == row.npos ? 0 : first + 1);
        if (first != row.npos && second != row.npos) {
            int count = _wtoi(std::wstring(row.substr(first + 1, second - first - 1)).c_str());
            unsigned order = wcstoul(std::wstring(row.substr(second + 1)).c_str(), nullptr, 10);
            if (count > 0) {
                g_usage.emplace(std::wstring(row.substr(0, first)), Usage{count, order});
                g_usageSequence = std::max(g_usageSequence, order);
            }
        }
        if (end == remaining.npos) break;
        remaining.remove_prefix(end + 1);
    }
}

void SaveUsage() {
    std::wstring saved;
    for (const auto& [character, usage] : g_usage) {
        saved += character + L'\t' + std::to_wstring(usage.count) + L'\t' + std::to_wstring(usage.lastUsed) + L'\n';
    }
    Wh_SetStringValue(L"Usage", saved.c_str());
}

bool GetLayoutLanguageInfo(HKL layout, LCTYPE field, PWSTR value, int length) {
    if (!layout) return false;
    const LANGID language = LOWORD(reinterpret_cast<ULONG_PTR>(layout));
    return GetLocaleInfoW(MAKELCID(language, SORT_DEFAULT), field, value, length) != 0;
}

void UpdateInputLanguageOptions() {
    const int count = GetKeyboardLayoutList(0, nullptr);
    if (count <= 0) return;
    std::vector<HKL> layouts(count);
    const int copied = GetKeyboardLayoutList(count, layouts.data());
    if (copied <= 0) return;

    constexpr wchar_t indexKey[] = L"InputLanguageOptions";
    constexpr wchar_t optionPrefix[] = L"::wh_select_option::InputLanguages::";
    std::vector<std::wstring> published;

    for (int i = 0; i < copied; ++i) {
        wchar_t code[16];
        wchar_t label[LOCALE_NAME_MAX_LENGTH];
        if (!GetLayoutLanguageInfo(layouts[i], LOCALE_SISO639LANGNAME, code, ARRAYSIZE(code)) ||
            std::find(published.begin(), published.end(), code) != published.end() ||
            !GetLayoutLanguageInfo(layouts[i], LOCALE_SENGLANGUAGE, label, ARRAYSIZE(label))) {
            continue;
        }
        std::wstring key = std::wstring(optionPrefix) + code;
        if (Wh_SetStringValue(key.c_str(), label)) published.emplace_back(code);
    }

    // Windhawk 2.0 reads dynamic dropdown options from mod storage.
    wchar_t previous[2048]{};
    Wh_GetStringValue(indexKey, previous, ARRAYSIZE(previous));
    for (const auto& code : Split(previous)) {
        if (std::find(published.begin(), published.end(), code) == published.end()) {
            Wh_DeleteValue((std::wstring(optionPrefix) + code).c_str());
        }
    }
    std::wstring index;
    for (const auto& code : published) {
        index += code;
        index += L',';
    }
    Wh_SetStringValue(indexKey, index.c_str());
}

Target CurrentTarget() {
    Target target{GetForegroundWindow()};
    if (target.window) {
        DWORD thread = GetWindowThreadProcessId(target.window, nullptr);
        if (thread) {
            GUITHREADINFO info{sizeof(info)};
            if (GetGUIThreadInfo(thread, &info)) target.focus = info.hwndFocus;
            if (!g_settings.inputLanguages.empty()) target.layout = GetKeyboardLayout(thread);
        }
    }
    return target;
}

bool AllowActivation(HWND window) {
    if (g_settings.skipGames) {
        QUERY_USER_NOTIFICATION_STATE state;
        if (SUCCEEDED(SHQueryUserNotificationState(&state)) && state == QUNS_RUNNING_D3D_FULL_SCREEN) return false;
    }
    if (g_settings.excludedApps.empty()) return true;

    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    HANDLE process = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!process) return true;
    wchar_t path[32768];
    DWORD length = ARRAYSIZE(path);
    BOOL found = QueryFullProcessImageNameW(process, 0, path, &length);
    CloseHandle(process);
    if (!found) return true;

    std::wstring_view name(path, length);
    auto slash = name.find_last_of(L"\\/");
    if (slash != name.npos) name.remove_prefix(slash + 1);
    for (const auto& excluded : g_settings.excludedApps) {
        if (std::search(name.begin(), name.end(), excluded.begin(), excluded.end(),
                        [](wchar_t a, wchar_t b) { return towlower(a) == towlower(b); }) != name.end()) {
            return false;
        }
    }
    return true;
}

bool Down(int key) {
    return (GetAsyncKeyState(key) & 0x8000) != 0;
}

UINT ActiveModifiers() {
    UINT modifiers = 0;
    if (Down(VK_CONTROL)) modifiers |= MOD_CONTROL;
    if (Down(VK_MENU)) modifiers |= MOD_ALT;
    if (Down(VK_SHIFT)) modifiers |= MOD_SHIFT;
    if (Down(VK_LWIN) || Down(VK_RWIN)) modifiers |= MOD_WIN;
    return modifiers;
}

INPUT KeyEvent(WORD key, WORD scan, DWORD flags) {
    INPUT input{};
    input.type = INPUT_KEYBOARD;
    input.ki.wVk = key;
    input.ki.wScan = scan;
    input.ki.dwFlags = flags;
    return input;
}

void AppendKey(std::vector<INPUT>& inputs, WORD key, WORD scan = 0, DWORD flags = 0) {
    inputs.push_back(KeyEvent(key, scan, flags));
    inputs.push_back(KeyEvent(key, scan, flags | KEYEVENTF_KEYUP));
}

bool Insert(UINT trigger, std::wstring_view character, bool releaseModifiers = false) {
    std::vector<INPUT> inputs;
    if (trigger) {
        AppendKey(inputs, static_cast<WORD>(trigger), 0, trigger == VK_SPACE ? 0 : KEYEVENTF_EXTENDEDKEY);
    } else {
        const Target target = CurrentTarget();
        std::vector<INPUT> restore;
        if (releaseModifiers) {
            constexpr std::pair<WORD, DWORD> keys[] = {
                {VK_LSHIFT, 0}, {VK_RSHIFT, 0}, {VK_LCONTROL, 0}, {VK_RCONTROL, KEYEVENTF_EXTENDEDKEY},
                {VK_LMENU, 0}, {VK_RMENU, KEYEVENTF_EXTENDEDKEY}, {VK_LWIN, KEYEVENTF_EXTENDEDKEY}, {VK_RWIN, KEYEVENTF_EXTENDEDKEY},
            };
            for (const auto& [key, flags] : keys) {
                if (Down(key)) {
                    inputs.push_back(KeyEvent(key, 0, flags | KEYEVENTF_KEYUP));
                    restore.push_back(KeyEvent(key, 0, flags));
                }
            }
        }

        AppendKey(inputs, VK_BACK);
        const UINT backCount = static_cast<UINT>(inputs.size());
        const UINT sent = SendInput(backCount, inputs.data(), sizeof(INPUT));
        inputs.clear();
        // Windows Terminal needs the Backspace and Unicode events in separate batches.
        if (sent == backCount) Sleep(1);
        const bool replace = sent == backCount && CurrentTarget() == target;
        if (replace) {
            for (wchar_t codeUnit : character) AppendKey(inputs, 0, codeUnit, KEYEVENTF_UNICODE);
        }
        if (sent < restore.size()) restore.resize(sent);
        inputs.insert(inputs.end(), restore.rbegin(), restore.rend());
        const UINT count = static_cast<UINT>(inputs.size());
        if (count == 0) return false;
        return SendInput(count, inputs.data(), sizeof(INPUT)) == count && replace;
    }
    const UINT count = static_cast<UINT>(inputs.size());
    return SendInput(count, inputs.data(), sizeof(INPUT)) == count;
}

void QueuePicker() {
    PostMessageW(g_picker, kUpdatePicker, 0, 0);
}

void ResetGesture(bool replay = false) {
    UINT trigger = g_firstTrigger;
    bool restore = replay && trigger && g_settings.activation != Activation::Custom && CurrentTarget() == g_target;
    g_owner = 0;
    g_firstTrigger = 0;
    g_target = {};
    if (g_candidates.empty()) return;
    g_candidates.clear();
    QueuePicker();
    if (restore) Insert(trigger, {});
}

void Commit() {
    if (CurrentTarget() != g_target) {
        ResetGesture();
        return;
    }
    if (GetTickCount64() < g_showAt) {
        ResetGesture(true);
        return;
    }

    if (g_selection < 0) {
        ResetGesture();
        return;
    }

    auto character = g_candidates[g_selection];
    ResetGesture();
    if (Insert(0, character, g_settings.activation == Activation::Custom) && g_settings.sortByUsage) {
        auto& usage = g_usage[character];
        if (usage.count < INT_MAX) ++usage.count;
        usage.lastUsed = ++g_usageSequence;
        PostMessageW(g_picker, kSaveUsage, 0, 0);
    }
}

bool StartGesture(UINT trigger) {
    Target target = CurrentTarget();
    if (!g_settings.inputLanguages.empty()) {
        wchar_t code[16];
        if (!GetLayoutLanguageInfo(target.layout, LOCALE_SISO639LANGNAME, code, ARRAYSIZE(code)) ||
            std::find(g_settings.inputLanguages.begin(), g_settings.inputLanguages.end(), code) == g_settings.inputLanguages.end()) {
            return false;
        }
    }
    const bool custom = g_settings.activation == Activation::Custom;
    if (!target.window || target != g_target || (!custom && (ActiveModifiers() & (MOD_CONTROL | MOD_ALT | MOD_WIN))) ||
        !AllowActivation(target.window)) {
        return false;
    }

    bool upper = custom ? g_ownerUppercase : (Down(VK_SHIFT) || (GetKeyState(VK_CAPITAL) & 1));
    g_candidates = (upper ? g_settings.upper : g_settings.lower)[g_owner];
    if (g_candidates.empty()) return false;

    if (g_settings.sortByUsage) {
        auto rank = [](const std::wstring& candidate) {
            auto it = g_usage.find(candidate);
            return it == g_usage.end() ? std::pair{0, 0u} : std::pair{it->second.count, it->second.lastUsed};
        };
        std::stable_sort(g_candidates.begin(), g_candidates.end(), [&](const auto& a, const auto& b) {
            return rank(a) > rank(b);
        });
    }

    g_firstTrigger = trigger;
    g_navigationShift = {};
    g_layoutDirty = true;
    int count = static_cast<int>(g_candidates.size());
    g_selection = trigger ? 0 : -1;
    if (!g_settings.startFromLeft) {
        if (trigger == VK_LEFT) g_selection = std::max(0, count / 2 - 1);
        if (trigger == VK_RIGHT) g_selection = count / 2;
    }
    g_showAt = g_pressedAt + (trigger ? g_settings.delay : g_settings.holdDuration);
    QueuePicker();
    return true;
}

bool HandleKey(UINT key, bool up) {
    bool repeat = g_keyDown[key];
    g_keyDown[key] = !up;
    if (up) {
        bool swallowed = std::exchange(g_swallowed[key], false);
        if (key == VK_LSHIFT || key == VK_RSHIFT) {
            g_navigationShift[key == VK_RSHIFT] = false;
        }
        if (key == g_owner) {
            if (g_candidates.empty()) ResetGesture();
            else Commit();
        }
        return swallowed;
    }

    const auto activation = g_settings.activation;
    const bool custom = activation == Activation::Custom;
    const UINT modifier = ModifierForKey(key);
    const bool customModifier = custom && (modifier & g_settings.customHotkey.modifiers);
    const bool customTrigger = custom && key == g_settings.customHotkey.key && ActiveModifiers() == g_settings.customHotkey.modifiers;
    const bool navigation = key == VK_SPACE || key == VK_LEFT || key == VK_RIGHT;
    if (!g_candidates.empty()) {
        if (CurrentTarget() != g_target) {
            ResetGesture();
        } else if (key == g_owner) {
            return true;
        } else if (key == VK_LSHIFT || key == VK_RSHIFT) {
            if (!repeat) g_navigationShift[key == VK_RSHIFT] = true;
            return false;
        } else if (customModifier) {
            return false;
        } else if ((navigation || customTrigger) && (g_firstTrigger || GetTickCount64() >= g_showAt)) {
            int count = static_cast<int>(g_candidates.size());
            bool reverse = key == VK_SPACE && (g_navigationShift[0] || g_navigationShift[1]);
            if (g_selection >= 0) {
                int direction = key == VK_LEFT || reverse ? -1 : 1;
                g_selection = (g_selection + direction + count) % count;
            } else if (key == VK_SPACE) {
                g_selection = reverse ? count - 1 : 0;
            } else if (g_settings.startFromLeft) {
                g_selection = 0;
            } else {
                g_selection = key == VK_LEFT ? std::max(0, count / 2 - 1) : count / 2;
            }
            QueuePicker();
            return g_swallowed[key] = true;
        } else if (key == VK_ESCAPE && GetTickCount64() >= g_showAt) {
            ResetGesture();
            return g_swallowed[key] = true;
        } else {
            ResetGesture(true);
        }
    }

    if (g_swallowed[key]) return true;
    if (customTrigger && g_owner) {
        if (!repeat && GetTickCount64() >= g_pressedAt + g_settings.delay && StartGesture(key)) {
            return g_swallowed[key] = true;
        }
        return false;
    }
    const bool builtInTrigger = navigation && (activation == Activation::Either ||
                               (key == VK_SPACE ? activation == Activation::Space : activation == Activation::Arrows));
    if (builtInTrigger && !repeat && g_owner && StartGesture(key)) return g_swallowed[key] = true;

    if (modifier && modifier != MOD_SHIFT) {
        if (!customModifier) ResetGesture();
    } else if (!navigation && modifier != MOD_SHIFT && (!repeat || key != g_owner)) {
        ResetGesture();
        if (!repeat && !g_settings.lower[key].empty() && !(ActiveModifiers() & (MOD_CONTROL | MOD_ALT | MOD_WIN))) {
            g_owner = key;
            g_pressedAt = GetTickCount64();
            g_target = CurrentTarget();
            if (custom) g_ownerUppercase = Down(VK_SHIFT) || (GetKeyState(VK_CAPITAL) & 1);
            if (activation == Activation::Hold) StartGesture(0);
        }
    }
    return false;
}

LRESULT CALLBACK KeyboardProc(int code, WPARAM message, LPARAM data) {
    if (code == HC_ACTION) {
        const auto& key = *reinterpret_cast<const KBDLLHOOKSTRUCT*>(data);
        if (key.vkCode < g_keyDown.size() && !(key.flags & LLKHF_INJECTED) &&
            HandleKey(key.vkCode, message == WM_KEYUP || message == WM_SYSKEYUP)) {
            return 1;
        }
    }
    return CallNextHookEx(nullptr, code, message, data);
}

std::wstring UnicodeDetails(std::wstring_view text) {
    using CharName = int(__cdecl*)(int, int, char*, int, int*);
    if (!g_icu) g_icu = LoadLibraryExW(L"icu.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto charName = g_icu ? reinterpret_cast<CharName>(GetProcAddress(g_icu, "u_charName")) : nullptr;

    std::wstring result;
    for (size_t i = 0; i < text.size(); ++i) {
        unsigned point = text[i];
        if (IS_HIGH_SURROGATE(point) && i + 1 < text.size() && IS_LOW_SURROGATE(text[i + 1])) {
            point = 0x10000 + ((point - 0xD800) << 10) + (text[++i] - 0xDC00);
        }
        wchar_t code[16];
        swprintf_s(code, L"U+%04X", point);
        if (!result.empty()) result += L"  ·  ";
        result += code;
        if (charName) {
            char name[128]{};
            int error = 0;
            int length = charName(point, 0, name, ARRAYSIZE(name), &error);
            if (error <= 0 && length > 0 && length < static_cast<int>(ARRAYSIZE(name))) {
                result += L' ';
                result.append(name, name + length);
            }
        }
    }
    return result;
}


struct PickerPalette {
    Gdiplus::Color surface;
    Gdiplus::Color border;
    Gdiplus::Color text;
    Gdiplus::Color detail;
    Gdiplus::Color selection;
    Gdiplus::Color indicator;
};

constexpr UINT_PTR kAnimationTimer = 2;
constexpr UINT kAnimationInterval = 15;
constexpr float kShowDuration = 150;
constexpr float kHideDuration = 110;
constexpr float kSelectDuration = 125;

RECT g_pickerBounds;
int g_pickerDpi;
int g_viewOffset;
int g_paintedSelection = -1;
float g_visibility;
float g_visibilityFrom;
float g_visibilityTo;
float g_selectionFrom;
float g_selectionPosition;
ULONGLONG g_visibilityStart;
ULONGLONG g_selectionStart;
bool g_animatePicker;
bool g_paintedDetails;
PickerPalette g_palette;
std::vector<std::wstring> g_paintedCandidates;
std::wstring g_pickerDetails;

int Scale(int value) {
    return MulDiv(value, g_pickerDpi, USER_DEFAULT_SCREEN_DPI);
}

PickerPalette ReadPickerPalette() {
    HIGHCONTRASTW contrast{sizeof(contrast)};
    if (SystemParametersInfoW(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) &&
        (contrast.dwFlags & HCF_HIGHCONTRASTON)) {
        auto systemColor = [](int id) {
            COLORREF color = GetSysColor(id);
            return Gdiplus::Color(GetRValue(color), GetGValue(color), GetBValue(color));
        };
        return {systemColor(COLOR_WINDOW), systemColor(COLOR_WINDOWTEXT), systemColor(COLOR_WINDOWTEXT),
                systemColor(COLOR_WINDOWTEXT), systemColor(COLOR_BTNFACE), systemColor(COLOR_HIGHLIGHT)};
    }

    DWORD light = 1;
    DWORD size = sizeof(light);
    RegGetValueW(HKEY_CURRENT_USER, L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
                 L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &light, &size);
    if (light) {
        return {{249, 250, 252}, {207, 215, 227}, {29, 39, 57}, {79, 95, 119}, {219, 231, 250}, {48, 94, 166}};
    }
    return {{34, 40, 52}, {71, 84, 105}, {244, 247, 253}, {177, 192, 216}, {61, 81, 115}, {159, 196, 250}};
}

void RoundedBox(Gdiplus::Graphics& graphics, const Gdiplus::RectF& bounds, float radius,
                Gdiplus::Color color, const Gdiplus::Color* border = nullptr) {
    const float diameter = radius * 2;
    Gdiplus::GraphicsPath path;
    path.AddArc(bounds.X, bounds.Y, diameter, diameter, 180, 90);
    path.AddArc(bounds.GetRight() - diameter, bounds.Y, diameter, diameter, 270, 90);
    path.AddArc(bounds.GetRight() - diameter, bounds.GetBottom() - diameter, diameter, diameter, 0, 90);
    path.AddArc(bounds.X, bounds.GetBottom() - diameter, diameter, diameter, 90, 90);
    path.CloseFigure();
    Gdiplus::SolidBrush brush(color);
    graphics.FillPath(&brush, &path);
    if (border) {
        Gdiplus::Pen pen(*border);
        graphics.DrawPath(&pen, &path);
    }
}

float AnimationProgress(ULONGLONG now, ULONGLONG start, float duration) {
    const float elapsed = static_cast<float>(now - start);
    const float remaining = 1.0f - std::min(1.0f, elapsed / duration);
    return 1.0f - remaining * remaining * remaining;
}

void RenderPicker() {
    const int width = g_pickerBounds.right - g_pickerBounds.left;
    const int height = g_pickerBounds.bottom - g_pickerBounds.top;
    HDC dc = CreateCompatibleDC(nullptr);
    if (!dc) return;

    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    void* pixels = nullptr;
    HBITMAP buffer = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &pixels, nullptr, 0);
    if (!buffer) {
        DeleteDC(dc);
        return;
    }

    const auto oldBuffer = SelectObject(dc, buffer);
    {
        Gdiplus::Bitmap bitmap(width, height, width * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(pixels));
        Gdiplus::Graphics graphics(&bitmap);
        graphics.Clear(Gdiplus::Color(0, 0, 0, 0));
        graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
        graphics.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);

        const float edge = static_cast<float>(Scale(4));
        for (int spread = Scale(3); spread > 0; --spread) {
            const float offset = static_cast<float>(spread);
            RoundedBox(graphics, {edge - offset, edge - offset + 1, width - 2 * edge + 2 * offset,
                       height - 2 * edge + 2 * offset}, static_cast<float>(Scale(10)) + offset,
                       Gdiplus::Color(13, 6, 12, 24));
        }
        RoundedBox(graphics, {edge, edge, width - 2 * edge, height - 2 * edge},
                   static_cast<float>(Scale(10)), g_palette.surface, &g_palette.border);

        const int pageCount = std::min(g_pageSize, static_cast<int>(g_paintedCandidates.size()) - g_viewOffset);
        const float rowX = static_cast<float>((width - pageCount * g_cellWidth) / 2);
        const float rowY = edge + g_padding;
        if (g_paintedSelection >= 0) {
            const float x = rowX + g_selectionPosition * g_cellWidth;
            const float inset = static_cast<float>(Scale(2));
            const float selectedWidth = g_cellWidth - 2 * inset;
            RoundedBox(graphics, {x + inset, rowY, selectedWidth, static_cast<float>(g_cellHeight)},
                       static_cast<float>(Scale(6)), g_palette.selection);
            const float indicator = static_cast<float>(Scale(12));
            RoundedBox(graphics, {x + (g_cellWidth - indicator) / 2, rowY + g_cellHeight - Scale(5),
                       indicator, static_cast<float>(Scale(2))}, static_cast<float>(Scale(1)), g_palette.indicator);
        }

        Gdiplus::Font glyphFont(L"Segoe UI", static_cast<float>(Scale(22)), Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
        Gdiplus::SolidBrush textBrush(g_palette.text);
        Gdiplus::StringFormat format;
        format.SetAlignment(Gdiplus::StringAlignmentCenter);
        format.SetLineAlignment(Gdiplus::StringAlignmentCenter);
        format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap);
        format.SetTrimming(Gdiplus::StringTrimmingEllipsisCharacter);
        for (int index = 0; index < pageCount; ++index) {
            std::wstring glyph = g_paintedCandidates[g_viewOffset + index];
            WORD type = 0;
            // Windows can mark precomposed letters such as î as both alphabetic and nonspacing.
            if (glyph.size() == 1 && GetStringTypeW(CT_CTYPE3, glyph.data(), 1, &type) &&
                (type & (C3_NONSPACING | C3_ALPHA)) == C3_NONSPACING) {
                glyph.insert(glyph.begin(), L'◌');
            }
            graphics.DrawString(glyph.data(), static_cast<int>(glyph.size()), &glyphFont,
                                {rowX + index * g_cellWidth, rowY - Scale(1), static_cast<float>(g_cellWidth),
                                 static_cast<float>(g_cellHeight)}, &format, &textBrush);
        }

        if (g_paintedDetails) {
            Gdiplus::Font detailFont(L"Segoe UI", static_cast<float>(Scale(11)),
                                     Gdiplus::FontStyleRegular, Gdiplus::UnitPixel);
            Gdiplus::SolidBrush detailBrush(g_palette.detail);
            graphics.DrawString(g_pickerDetails.data(), static_cast<int>(g_pickerDetails.size()), &detailFont,
                                {edge + g_padding, rowY + g_cellHeight, width - 2 * (edge + g_padding),
                                 static_cast<float>(Scale(18))}, &format, &detailBrush);
        }
        graphics.Flush(Gdiplus::FlushIntentionSync);
    }

    POINT destination{g_pickerBounds.left,
                      g_pickerBounds.top + static_cast<LONG>((1.0f - g_visibility) * Scale(7))};
    POINT source{};
    SIZE size{width, height};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, static_cast<BYTE>(g_visibility * 255), AC_SRC_ALPHA};
    UpdateLayeredWindow(g_picker, nullptr, &destination, &size, dc, &source, 0, &blend, ULW_ALPHA);
    SelectObject(dc, oldBuffer);
    DeleteObject(buffer);
    DeleteDC(dc);
}

void AnimatePicker() {
    const auto now = GetTickCount64();
    bool pending = false;
    if (g_visibility != g_visibilityTo) {
        const float duration = g_visibilityTo > 0 ? kShowDuration : kHideDuration;
        const float progress = g_animatePicker ? AnimationProgress(now, g_visibilityStart, duration) : 1.0f;
        g_visibility = progress < 1.0f ? g_visibilityFrom + (g_visibilityTo - g_visibilityFrom) * progress : g_visibilityTo;
        pending = g_visibility != g_visibilityTo;
    }

    if (g_visibilityTo == 0 && !pending) {
        ShowWindow(g_picker, SW_HIDE);
        g_paintedCandidates.clear();
        g_paintedSelection = -1;
    } else {
        const float target = static_cast<float>(std::max(0, g_paintedSelection - g_viewOffset));
        if (g_selectionPosition != target) {
            const float progress = g_animatePicker ? AnimationProgress(now, g_selectionStart, kSelectDuration) : 1.0f;
            g_selectionPosition = progress < 1.0f ? g_selectionFrom + (target - g_selectionFrom) * progress : target;
            pending = pending || g_selectionPosition != target;
        }
        RenderPicker();
        if (!IsWindowVisible(g_picker)) ShowWindow(g_picker, SW_SHOWNOACTIVATE);
    }
    if (pending) SetTimer(g_picker, kAnimationTimer, kAnimationInterval, nullptr);
    else KillTimer(g_picker, kAnimationTimer);
}

void FadePicker(float target) {
    if (target != g_visibilityTo) {
        g_visibilityFrom = g_visibility;
        g_visibilityTo = target;
        g_visibilityStart = GetTickCount64();
    }
    AnimatePicker();
}

bool LayoutPicker() {
    MONITORINFO monitor{sizeof(monitor)};
    HMONITOR display = MonitorFromWindow(g_target.window, MONITOR_DEFAULTTONEAREST);
    if (!GetMonitorInfoW(display, &monitor)) return false;

    UINT dpi = USER_DEFAULT_SCREEN_DPI;
    UINT dpiY;
    if (FAILED(GetDpiForMonitor(display, MDT_EFFECTIVE_DPI, &dpi, &dpiY))) dpi = USER_DEFAULT_SCREEN_DPI;
    g_pickerDpi = static_cast<int>(dpi);
    const RECT work = monitor.rcWork;
    const int workWidth = work.right - work.left;
    const int workHeight = work.bottom - work.top;
    const int count = static_cast<int>(g_candidates.size());
    g_cellWidth = Scale(37);
    g_cellHeight = Scale(39);
    g_padding = Scale(5);
    const int edge = Scale(4);
    const int inset = 2 * (edge + g_padding);
    g_pageSize = std::min({count, 16, std::max(1, (workWidth - inset) / g_cellWidth)});
    g_paintedDetails = g_settings.showUnicode || count > g_pageSize;
    const int minimum = Scale(g_settings.showUnicode ? 325 : 74);
    const int width = std::min(workWidth, std::max(g_pageSize * g_cellWidth + inset, minimum));
    const int height = g_cellHeight + inset + (g_paintedDetails ? Scale(18) : 0);

    const int position = static_cast<int>(g_settings.position);
    const int gap = Scale(15);
    int x = (workWidth - width) / 2;
    int y = (workHeight - height) / 2;
    if (position % 3 == 0) x = gap;
    if (position % 3 == 2) x = workWidth - width - gap;
    if (position / 3 == 0) y = gap;
    if (position / 3 == 2) y = workHeight - height - gap;
    x = work.left + std::clamp(x, 0, std::max(0, workWidth - width));
    y = work.top + std::clamp(y, 0, std::max(0, workHeight - height));
    g_pickerBounds = {x, y, x + width, y + height};
    g_palette = ReadPickerPalette();
    BOOL enabled = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &enabled, 0);
    g_animatePicker = enabled;
    return true;
}

void UpdatePicker() {
    KillTimer(g_picker, kPickerTimer);
    if (g_candidates.empty()) {
        FadePicker(0);
        return;
    }
    if (CurrentTarget() != g_target) {
        ResetGesture();
        FadePicker(0);
        return;
    }

    const auto now = GetTickCount64();
    if (now < g_showAt) {
        FadePicker(0);
        SetTimer(g_picker, kPickerTimer, static_cast<UINT>(g_showAt - now), nullptr);
        return;
    }

    if (g_layoutDirty) {
        if (!LayoutPicker()) return;
        g_paintedCandidates = g_candidates;
    }

    const int count = static_cast<int>(g_paintedCandidates.size());
    const int page = (std::max(0, g_selection) / g_pageSize) * g_pageSize;
    const bool selectionChanged = g_layoutDirty || g_paintedSelection != g_selection;
    if (selectionChanged) {
        const float target = static_cast<float>(std::max(0, g_selection - page));
        if (g_layoutDirty || g_viewOffset != page || g_paintedSelection < 0 || !g_animatePicker) {
            g_selectionPosition = target;
        }
        g_selectionFrom = g_selectionPosition;
        g_selectionStart = now;
        g_paintedSelection = g_selection;
        g_viewOffset = page;
        g_pickerDetails.clear();
        if (count > g_pageSize && g_selection >= 0) {
            g_pickerDetails = std::to_wstring(g_selection + 1) + L" / " + std::to_wstring(count);
        }
        if (g_settings.showUnicode && g_selection >= 0) {
            if (!g_pickerDetails.empty()) g_pickerDetails += L"  ·  ";
            g_pickerDetails += UnicodeDetails(g_paintedCandidates[g_selection]);
        }
    }
    g_layoutDirty = false;
    FadePicker(1);
}


LRESULT CALLBACK PickerProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_MOUSEACTIVATE:
            return MA_NOACTIVATE;
        case kUpdatePicker:
            UpdatePicker();
            return 0;
        case WM_TIMER:
            if (wParam == kAnimationTimer) AnimatePicker();
            if (wParam == kPickerTimer) UpdatePicker();
            return 0;
        case kSaveUsage:
            SaveUsage();
            return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

void CALLBACK ForegroundChanged(HWINEVENTHOOK, DWORD, HWND window, LONG, LONG, DWORD, DWORD) {
    if (!g_candidates.empty() && window == GetForegroundWindow() && window != g_target.window) ResetGesture();
}

DWORD WINAPI PickerThread(void*) {
    auto oldDpi = SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    HMODULE module;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<PCWSTR>(PickerThread), &module)) {
        Wh_Log(L"Could not get the Quick Accent module handle (%lu)", GetLastError());
        return 1;
    }

    WNDCLASSW windowClass{};
    windowClass.lpfnWndProc = PickerProc;
    windowClass.hInstance = module;
    windowClass.lpszClassName = kWindowClass;
    if (!RegisterClassW(&windowClass)) {
        Wh_Log(L"Could not register the accent picker (%lu)", GetLastError());
        return 1;
    }

    g_picker = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW | WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT,
                               kWindowClass, L"Quick Accent", WS_POPUP, 0, 0, 0, 0,
                               nullptr, nullptr, module, nullptr);
    if (!g_picker) {
        Wh_Log(L"Could not create the accent picker (%lu)", GetLastError());
        UnregisterClassW(kWindowClass, module);
        return 1;
    }

    ULONG_PTR graphicsToken;
    Gdiplus::GdiplusStartupInput graphicsOptions;
    if (Gdiplus::GdiplusStartup(&graphicsToken, &graphicsOptions, nullptr) != Gdiplus::Ok) {
        Wh_Log(L"Could not initialize graphics for the accent picker");
        DestroyWindow(g_picker);
        UnregisterClassW(kWindowClass, module);
        return 1;
    }

    LoadSettings();
    UpdateInputLanguageOptions();
    LoadUsage();

    HWINEVENTHOOK foreground = SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND, nullptr,
                                               ForegroundChanged, 0, 0, WINEVENT_OUTOFCONTEXT | WINEVENT_SKIPOWNPROCESS);
    HHOOK keyboard = SetWindowsHookExW(WH_KEYBOARD_LL, KeyboardProc, module, 0);
    if (keyboard) {
        bool quit = false;
        while (!quit && MsgWaitForMultipleObjects(1, &g_stop, FALSE, INFINITE, QS_ALLINPUT) == WAIT_OBJECT_0 + 1) {
            MSG message;
            while (!quit && PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                if (WaitForSingleObject(g_stop, 0) == WAIT_OBJECT_0 || message.message == WM_QUIT) {
                    quit = true;
                } else if (message.message == kReloadSettings) {
                    ResetGesture(true);
                    LoadSettings();
                    UpdateInputLanguageOptions();
                } else {
                    DispatchMessageW(&message);
                }
            }
        }
        UnhookWindowsHookEx(keyboard);
        ResetGesture(GetTickCount64() < g_showAt);
    } else {
        Wh_Log(L"Could not install the low-level keyboard hook (%lu)", GetLastError());
    }

    if (foreground) UnhookWinEvent(foreground);
    if (g_usageSequence) SaveUsage();
    DestroyWindow(g_picker);
    UnregisterClassW(kWindowClass, module);
    Gdiplus::GdiplusShutdown(graphicsToken);
    if (g_icu) FreeLibrary(g_icu);
    if (oldDpi) SetThreadDpiAwarenessContext(oldDpi);
    return keyboard ? 0 : 1;
}

}  // namespace

BOOL WhTool_ModInit() {
    g_stop = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_stop) return FALSE;
    g_thread = CreateThread(nullptr, 0, PickerThread, nullptr, 0, &g_threadId);
    if (!g_thread) {
        CloseHandle(g_stop);
        return FALSE;
    }
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    PostThreadMessageW(g_threadId, kReloadSettings, 0, 0);
}

void WhTool_ModUninit() {
    SetEvent(g_stop);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    CloseHandle(g_stop);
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

        if (!Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr)) {
            Wh_Log(L"Could not hook the tool process entry point");
            ExitProcess(1);
        }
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

/*
PowerToys character mapping license:

The MIT License

Copyright (c) Microsoft Corporation. All rights reserved.

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.


*/

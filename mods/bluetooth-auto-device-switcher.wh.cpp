// ==WindhawkMod==
// @id              bluetooth-auto-device-switcher
// @name            Bluetooth Auto-Device Switcher
// @description     Automatically switches audio output and/or input when Bluetooth devices connect or disconnect, pauses playback on confirmed disconnects, and displays customizable semantic notifications
// @version         1.0.0
// @author          Baalgarthem
// @github          https://github.com/Baalgarthem
// @include         windhawk.exe
// @compilerOptions -lole32 -loleaut32 -lruntimeobject -lshell32 -lpropsys -lgdi32 -ldwmapi -lgdiplus
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Bluetooth Auto-Device Switcher

Bluetooth Auto-Device Switcher automatically detects audio-device connections
and disconnections and changes Windows default audio endpoints according to
your settings. It is designed for headphones, headsets, speakers, microphones,
TWS earbuds, multipoint devices, and optionally wired audio devices.

## Main features

### Automatic detection and switching

The mod listens to both Bluetooth connection events and Windows Core Audio
endpoint events. It waits for audio profiles to become ready, prefers a stereo
profile over hands-free when both are available, and switches the configured
output and/or input endpoints automatically.

### Three audio switching modes

- **Output and input:** switch both the speakers/headphones and microphone.
- **Output only:** switch the playback device while preserving the current
  microphone.
- **Input only:** switch the microphone while preserving the current playback
  device.

### Automatic language detection for messages

The first time a connection is successfully handled, the mod detects the
Windows system language, not the keyboard language, and stores the result in
Windhawk's persistent storage. Supported message languages are Spanish,
English, Korean, Russian, and Chinese, including their regional variants.
The detected language is reported once and then reused. Users can override it
or delete the override to trigger a fresh detection.

### Optional on-screen notifications

Notifications can be enabled or disabled globally. When enabled, semantic
notifications are available with clear colors:

- **Green:** successful connection and switch.
- **Red:** disconnection and return to the previous device.
- **Red:** a confirmed switching or restoration error.
- **Orange:** the managed-device limit was exceeded.
- **Yellow:** playback was automatically paused after a confirmed restoration.

The notification queue preserves message order so connection, disconnection,
error, and pause messages are not lost during rapid multipoint transitions.

### Smart return to the previous device

When Bluetooth disconnects, the mod restores the endpoint used immediately
before the automatic switch. It maintains a bounded precedence history so
several connected devices can be handled in the correct order.

### Intelligent multipoint precedence

The state machine understands forward and backward precedence. If device A is
followed by device B and then B disconnects, the mod returns to A. If A
disconnects while B is still active, it does not perform an unnecessary switch.
It also checks the Bluetooth container and active audio endpoints to support
multipoint headsets and TWS earbuds where one earbud may disconnect while the
other remains active.

### Custom notification messages

The default messages can be replaced in the settings. Custom messages support
the `{device}` placeholder, which is replaced with the real endpoint name.
The custom text is preserved while the built-in system messages remain
available in all supported languages.

### Device filtering

Bluetooth device filters can allow or ignore devices by name or keyword. This
supports both whitelist-style and blacklist-style workflows while keeping the
automatic switching rules separate from the return-device history.

### Experimental wired-device support

An optional experimental setting allows active wired audio endpoints to trigger
automatic switching as well. It is disabled by default because Windows can
report transient endpoint changes for wired hardware. Enable it only when this
behavior is appropriate for your setup.
*/
// ==/WindhawkModReadme==

// clang-format off
// ==WindhawkModSettings==
/*
- switchMode: both
  $name: "On connect: what to switch"
  $description: "Choose which audio flows change when a Bluetooth device connects. Both switches output and input; output only preserves the current microphone; input only preserves the current speakers or headphones."
  $options:
  - both: Output and input
  - outputOnly: Output only (preserve microphone)
  - inputOnly: Input only (preserve speakers)

- disconnectBehavior: rememberLast
  $name: "On disconnect: where to return"
  $description: "Choose what happens when the Bluetooth device disconnects. Remember previous returns to the device used before the automatic switch; disabled leaves the current device unchanged."
  $options:
  - rememberLast: Return to previous device
  - disabled: Do not switch

- pauseOnDisconnect: true
  $name: Pause playback on disconnect
  $description: "Pause active music or media when Bluetooth disconnects. If playback is paused, a yellow message appears after the disconnect message."

- showNotification: true
  $name: Show switch notifications
  $description: "Show a notification near the bottom of the screen whenever the mod changes the audio device."

- messageLanguage: auto
  $name: Message language
  $description: "Language used for notifications. Auto is selected by default and detects the Windows system language, including regional variants such as es-MX, en-US, or zh-CN. Select a language from the list to override detection manually. Select Auto again to clear the manual override and detect the system language again."
  $options:
  - auto: Automatic (system language)
  - es: Spanish
  - en: English
  - ko: Korean
  - ru: Russian
  - zh: Chinese

- includeWiredDevices: false
  $name: Include wired devices (experimental)
  $description: "Experimental: allow wired audio devices to trigger automatic switching. Enable only if you understand that Windows may report transient wired endpoint changes."

- semanticNotifications: true
  $name: Use semantic notifications
  $description: "Use distinct messages and colors: green for connection, red for disconnection, and yellow when playback is paused. When disabled, all changes use a neutral generic message."
  #! $showIf: {showNotification: true}

- notificationMessageConnect: "Connected: switched to {device}"
  $name: Custom connection message (green)
  $description: "Message shown in green when a Bluetooth device connects. Use {device} where the real device name should appear."
  #! $showIf: {showNotification: true, semanticNotifications: true}

- notificationMessageDisconnect: "Disconnected: switched to {device}"
  $name: Custom disconnection message (red)
  $description: "Message shown in red when Bluetooth disconnects and the previous device is restored. Use {device} for the real device name."
  #! $showIf: {showNotification: true, semanticNotifications: true}

- notificationMessagePause: "Audio paused automatically"
  $name: Custom auto-pause message (yellow)
  $description: "Message shown in yellow after the disconnection message when PC audio is paused automatically."
  #! $showIf: {showNotification: true, semanticNotifications: true, pauseOnDisconnect: true}

- notificationMessage: "Automatic switch: {device}"
  $name: Generic notification message (non-semantic mode)
  $description: "Used when semantic notifications are disabled. Use {device} to insert the real device name without specifying connection or disconnection."
  #! $showIf: {showNotification: true, semanticNotifications: false}

- notificationDurationMs: 2500
  $name: Notification duration (ms)
  $description: "How long each notification remains visible. 2500 equals 2.5 seconds; the effective minimum is 500 ms."
  #! $min: 500
  #! $max: 10000
  #! $showIf: {showNotification: true}

- ignoredDeviceKeywords: ""
  $name: Ignored Bluetooth device keywords
  $description: "Optional. Enter device names or keywords to ignore, separated by commas. Example: JBL Charge, keyboard, or Sony. Matching devices will never trigger an automatic switch."

- maxManagedDevices: 6
  $name: Managed device limit
  $description: "Maximum number of Bluetooth devices tracked in the precedence history. If exceeded, switching is skipped and an orange notification is shown. Recommended value: 6."
  #! $min: 1
  #! $max: 32

- connectionDelayMs: 500
  $name: Connection delay before switching (ms)
  $description: "Delay after connection detection, allowing Windows to activate audio profiles. A value between 500 and 1200 ms is usually suitable."
  #! $min: 0
  #! $max: 10000
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <gdiplus.h>
#include <mmdeviceapi.h>
#include <audiopolicy.h>
#include <propsys.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cstring>
#include <cwctype>
#include <deque>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Media.Control.h>
// clang-format on

using namespace winrt;
using namespace winrt::Windows::Devices::Enumeration;
using namespace winrt::Windows::Devices::Bluetooth;
using namespace winrt::Windows::Media::Control;

// ============================================================================
// Constants, Property Keys & PolicyConfig Interfaces
// ============================================================================

#ifndef DWMWA_USE_IMMERSIVE_DARK_MODE
#define DWMWA_USE_IMMERSIVE_DARK_MODE 20
#endif

#ifndef DWMWA_WINDOW_CORNER_PREFERENCE
#define DWMWA_WINDOW_CORNER_PREFERENCE 33
#endif

#ifndef DWMWCP_ROUND
#define DWMWCP_ROUND 2
#endif

#ifndef APPCOMMAND_MEDIA_PAUSE
#define APPCOMMAND_MEDIA_PAUSE 47
#endif

static const PROPERTYKEY kPkeyDeviceFriendlyName = {
    {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
    14};

static const PROPERTYKEY kPkeyDeviceEnumeratorName = {
    {0xa45c254e, 0xdf1c, 0x4efd, {0x80, 0x20, 0x67, 0xd1, 0x46, 0xa8, 0x50, 0xe0}},
    24};

static const PROPERTYKEY kPkeyDeviceContainerId = {
    {0x8c7ed206, 0x3f8a, 0x4827, {0xb3, 0xab, 0xae, 0x9e, 0x1f, 0xae, 0xfc, 0x6c}},
    2};

static const PROPERTYKEY kPkeyDeviceInterfaceFriendlyName = {
    {0x026e516e, 0xb814, 0x414b, {0x83, 0xcd, 0x85, 0x6d, 0x6f, 0xef, 0x48, 0x22}},
    2};

static const PROPERTYKEY kPkeyAudioEndpointFormFactor = {
    {0x1da5d803, 0xd492, 0x4edd, {0x8c, 0x23, 0xe0, 0xc0, 0xff, 0xee, 0x7f, 0x0e}},
    0};

MIDL_INTERFACE("f8679f50-850a-41cf-9c72-430f290290c8")
IPolicyConfig : public IUnknown {
   public:
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, WAVEFORMATEX*, WAVEFORMATEX*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, PINT64, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, struct DeviceShareMode*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, struct DeviceShareMode*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR wszDeviceId, ERole eRole) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

MIDL_INTERFACE("568b9108-44bf-40b4-9006-86afe5b5a620")
IPolicyConfigVista : public IUnknown {
   public:
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, WAVEFORMATEX**) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, WAVEFORMATEX*, WAVEFORMATEX*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, PINT64, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, PINT64) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, struct DeviceShareMode*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, struct DeviceShareMode*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR wszDeviceId, ERole eRole) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

static const CLSID kClsidPolicyConfigClient = {
    0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}};

static const IID kIidPolicyConfig = {
    0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}};

static const IID kIidPolicyConfigVista = {
    0x568b9108, 0x44bf, 0x40b4, {0x90, 0x06, 0x86, 0xaf, 0xe5, 0xb5, 0xa6, 0x20}};

// ===== BEGIN 01_settings.hpp =====
// ============================================================================
// Module 01 — AJUSTES: tipos, carga y reglas de configuración
// ============================================================================

enum class SwitchMode { Both, OutputOnly, InputOnly };
enum class DisconnectBehavior { RememberLast, Disabled };
enum class PopupTone { Neutral, ConnectGreen, ErrorRed, LimitOrange, PauseYellow };
enum class MessageLanguage { Spanish, English, Korean, Russian, Chinese };

static bool IsSwitchModeSatisfied(SwitchMode mode, bool hasOutput, bool hasInput) {
    switch (mode) {
        case SwitchMode::OutputOnly:
            return hasOutput;
        case SwitchMode::InputOnly:
            return hasInput;
        case SwitchMode::Both:
        default:
            return hasOutput && hasInput;
    }
}

struct DeviceFilterRule {
    std::wstring originalName;
    std::wstring nameLower;
    std::vector<std::wstring> tokens;
    bool enabled = true;
};

struct Settings {
    SwitchMode switchMode = SwitchMode::Both;
    DisconnectBehavior disconnectBehavior = DisconnectBehavior::RememberLast;
    bool pauseOnDisconnect = true;
    bool includeWiredDevices = false;
    bool showNotification = true;
    bool semanticNotifications = true;
    MessageLanguage messageLanguage = MessageLanguage::English;
    std::wstring notificationMessageConnect = L"Connected: switched to {device}";
    std::wstring notificationMessageDisconnect = L"Disconnected: switched to {device}";
    std::wstring notificationMessagePause = L"Audio paused automatically";
    std::wstring notificationMessage = L"Automatic switch: {device}";
    int notificationDurationMs = 2500;
    std::vector<DeviceFilterRule> targetDeviceRules;
    int maxManagedDevices = 6;
    int connectionDelayMs = 500;
};

static Settings g_settings;
static SRWLOCK g_settingsLock = SRWLOCK_INIT;

static HANDLE g_hWorkerThread = nullptr;
static HANDLE g_hStopEvent = nullptr;
static HANDLE g_hWakeEvent = nullptr;

static std::wstring TrimWhitespace(const std::wstring& str) {
    size_t first = 0;
    while (first < str.size() && iswspace((wint_t)str[first])) {
        ++first;
    }
    size_t last = str.size();
    while (last > first && iswspace((wint_t)str[last - 1])) {
        --last;
    }
    return str.substr(first, last - first);
}

static std::wstring ToLower(const std::wstring& str) {
    if (str.empty()) {
        return {};
    }
    int len = LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE, str.data(),
                            (int)str.size(), nullptr, 0, nullptr, nullptr, 0);
    if (len <= 0) {
        std::wstring result = str;
        for (wchar_t& c : result) {
            c = (wchar_t)towlower((wint_t)c);
        }
        return result;
    }
    std::wstring result(len, L'\0');
    LCMapStringEx(LOCALE_NAME_INVARIANT, LCMAP_LOWERCASE, str.data(),
                  (int)str.size(), result.data(), len, nullptr, nullptr, 0);
    return result;
}

static std::wstring ReadStoredStringValue(PCWSTR key);

struct LocalizedMessages {
    std::wstring connectTemplate;
    std::wstring disconnectTemplate;
    std::wstring pauseTemplate;
    std::wstring genericTemplate;
    std::wstring outputOnly;
    std::wstring inputOnly;
    std::wstring bothFlows;
    std::wstring alreadyActive;
    std::wstring previousDevice;
    std::wstring audioOutput;
    std::wstring microphone;
    std::wstring noSwitch;
    std::wstring restoreError;
    std::wstring previousUnavailable;
    std::wstring pauseFallback;
    std::wstring limitTitle;
    std::wstring limitDescription;
    std::wstring connectionError;
    std::wstring connectionErrorDescription;
    std::wstring languageDetected;

    static LocalizedMessages For(MessageLanguage language) {
        switch (language) {
            case MessageLanguage::English:
                return {L"Connected: switched to {device}", L"Disconnected: switched to {device}",
                        L"Audio paused automatically", L"Automatic switch: {device}",
                        L"Audio output (microphone preserved)", L"Microphone (audio output preserved)",
                        L"Output and input", L"Device already active; no switch was needed",
                        L"Previous device", L"Audio output", L"Microphone", L"No device switch",
                        L"Error: could not restore the previous device",
                        L"The previous device is unavailable", L"Audio paused automatically",
                        L"Bluetooth device limit exceeded",
                        L"Increase the limit in settings to allow this switch",
                        L"Error: could not switch to the Bluetooth device",
                        L"The audio profile was available, but Windows rejected the switch",
                        L"Language detected and saved: English"};
            case MessageLanguage::Korean:
                return {L"연결됨: {device}(으)로 전환", L"연결 해제됨: {device}(으)로 전환",
                        L"오디오가 자동으로 일시 중지됨", L"자동 전환: {device}",
                        L"오디오 출력 (마이크 유지)", L"마이크 (오디오 출력 유지)",
                        L"출력 및 입력", L"이미 활성화된 장치입니다. 전환하지 않았습니다",
                        L"이전 장치", L"오디오 출력", L"마이크", L"장치 전환 없음",
                        L"오류: 이전 장치를 복원할 수 없습니다", L"이전 장치를 사용할 수 없습니다",
                        L"오디오가 자동으로 일시 중지됨", L"Bluetooth 장치 한도 초과",
                        L"이 전환을 허용하려면 설정에서 한도를 늘리세요",
                        L"오류: Bluetooth 장치로 전환할 수 없습니다",
                        L"오디오 프로필은 사용할 수 있었지만 Windows에서 전환을 거부했습니다",
                        L"언어가 감지되고 저장되었습니다: 한국어"};
            case MessageLanguage::Russian:
                return {L"Подключено: выполнено переключение на {device}", L"Отключено: выполнено переключение на {device}",
                        L"Воспроизведение приостановлено автоматически", L"Автоматическое переключение: {device}",
                        L"Аудиовыход (микрофон сохранён)", L"Микрофон (аудиовыход сохранён)",
                        L"Выход и вход", L"Устройство уже активно, переключение не требуется",
                        L"Предыдущее устройство", L"Аудиовыход", L"Микрофон", L"Переключение не выполнено",
                        L"Ошибка: не удалось восстановить предыдущее устройство",
                        L"Предыдущее устройство недоступно", L"Воспроизведение приостановлено автоматически",
                        L"Превышен лимит Bluetooth-устройств",
                        L"Увеличьте лимит в настройках, чтобы разрешить переключение",
                        L"Ошибка: не удалось переключиться на Bluetooth-устройство",
                        L"Аудиопрофиль доступен, но Windows отклонила переключение",
                        L"Язык определён и сохранён: русский"};
            case MessageLanguage::Chinese:
                return {L"已连接：已切换到 {device}", L"已断开：已切换到 {device}",
                        L"音频已自动暂停", L"自动切换：{device}",
                        L"音频输出（保留麦克风）", L"麦克风（保留音频输出）",
                        L"输出和输入", L"设备已处于活动状态，无需切换",
                        L"上一个设备", L"音频输出", L"麦克风", L"未切换设备",
                        L"错误：无法恢复上一个设备", L"上一个设备不可用",
                        L"音频已自动暂停", L"已超过蓝牙设备限制",
                        L"请在设置中增加限制以允许此次切换",
                        L"错误：无法切换到蓝牙设备",
                        L"音频配置可用，但 Windows 拒绝了切换",
                        L"已检测并保存语言：中文"};
            case MessageLanguage::Spanish:
            default:
                return {L"Conectado: cambiado a {device}", L"Desconectado: cambiado a {device}",
                        L"Audio pausado automáticamente", L"Cambio automático: {device}",
                        L"Salida de audio (micrófono conservado)", L"Micrófono (salida de audio conservada)",
                        L"Salida y entrada", L"Dispositivo ya activo; no fue necesario cambiarlo",
                        L"Dispositivo anterior", L"Salida de audio", L"Micrófono", L"Sin cambio de dispositivo",
                        L"Error: no se pudo restaurar el dispositivo anterior",
                        L"El dispositivo anterior no está disponible", L"Audio pausado automáticamente",
                        L"Límite de dispositivos Bluetooth superado",
                        L"Aumenta el límite en los ajustes para permitir este cambio",
                        L"Error: no se pudo cambiar al dispositivo Bluetooth",
                        L"El perfil de audio estaba disponible, pero Windows rechazó el cambio",
                        L"Idioma detectado y guardado: Español"};
        }
    }
};

static MessageLanguage ParseMessageLanguage(const std::wstring& value,
                                            bool* wasSpecified = nullptr) {
    std::wstring language = ToLower(TrimWhitespace(value));
    if (wasSpecified) *wasSpecified = !language.empty() && language != L"auto";
    if (language.empty() || language == L"auto") return MessageLanguage::English;
    if (language.rfind(L"es", 0) == 0 || language == L"spanish") return MessageLanguage::Spanish;
    if (language.rfind(L"en", 0) == 0 || language == L"english") return MessageLanguage::English;
    if (language.rfind(L"ko", 0) == 0 || language == L"korean") return MessageLanguage::Korean;
    if (language.rfind(L"ru", 0) == 0 || language == L"russian") return MessageLanguage::Russian;
    if (language.rfind(L"zh", 0) == 0 || language == L"chinese") return MessageLanguage::Chinese;
    return MessageLanguage::English;
}

static const wchar_t* MessageLanguageCode(MessageLanguage language) {
    switch (language) {
        case MessageLanguage::English: return L"en";
        case MessageLanguage::Korean: return L"ko";
        case MessageLanguage::Russian: return L"ru";
        case MessageLanguage::Chinese: return L"zh";
        case MessageLanguage::Spanish:
        default: return L"es";
    }
}

static MessageLanguage DetectSystemMessageLanguage() {
    WCHAR localeName[LOCALE_NAME_MAX_LENGTH]{};
    ULONG languageCount = 0;
    ULONG bufferLength = 0;
    if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &languageCount,
                                    nullptr, &bufferLength) &&
        bufferLength > 0) {
        std::vector<wchar_t> languages(bufferLength);
        if (GetUserPreferredUILanguages(MUI_LANGUAGE_NAME, &languageCount,
                                        languages.data(), &bufferLength)) {
            wcsncpy_s(localeName, ARRAYSIZE(localeName), languages.data(),
                      _TRUNCATE);
        }
    }
    if (localeName[0] == L'\0' &&
        GetUserDefaultLocaleName(localeName, ARRAYSIZE(localeName)) <= 0 &&
        GetSystemDefaultLocaleName(localeName, ARRAYSIZE(localeName)) <= 0) {
        return MessageLanguage::English;
    }
    std::wstring locale = ToLower(localeName);
    if (locale.rfind(L"es", 0) == 0) return MessageLanguage::Spanish;
    if (locale.rfind(L"en", 0) == 0) return MessageLanguage::English;
    if (locale.rfind(L"ko", 0) == 0) return MessageLanguage::Korean;
    if (locale.rfind(L"ru", 0) == 0) return MessageLanguage::Russian;
    if (locale.rfind(L"zh", 0) == 0) return MessageLanguage::Chinese;
    return MessageLanguage::English;
}

static MessageLanguage ResolveMessageLanguage(const std::wstring& overrideValue) {
    static constexpr PCWSTR kDetectedLanguage = L"detectedMessageLanguage";
    static constexpr PCWSTR kOverrideMarker = L"detectedMessageLanguageOverride";
    static constexpr PCWSTR kLastSetting = L"messageLanguageLastSetting";
    std::wstring normalized = ToLower(TrimWhitespace(overrideValue));
    std::wstring lastSetting = ToLower(TrimWhitespace(ReadStoredStringValue(kLastSetting)));

    if (normalized.empty()) {
        Wh_DeleteValue(kDetectedLanguage);
        Wh_DeleteValue(kOverrideMarker);
        Wh_DeleteValue(kLastSetting);
        MessageLanguage detected = DetectSystemMessageLanguage();
        if (!Wh_SetStringValue(kDetectedLanguage, MessageLanguageCode(detected))) {
            Wh_Log(L"Unable to persist the detected message language after reset.");
        }
        return detected;
    }

    bool isInitialEnglish = normalized == L"english" && lastSetting.empty();
    bool settingChanged = !lastSetting.empty() && normalized != lastSetting;
    if (settingChanged && normalized != L"auto") {
        MessageLanguage manualLanguage = ParseMessageLanguage(normalized);
        Wh_SetStringValue(kOverrideMarker, normalized.c_str());
        Wh_SetStringValue(kDetectedLanguage, MessageLanguageCode(manualLanguage));
        Wh_SetStringValue(kLastSetting, normalized.c_str());
        return manualLanguage;
    }

    if (normalized == L"auto") {
        // Switching from a manual language back to Auto must discard the
        // manual result before reading the persistent detection value.
        if (!lastSetting.empty() && lastSetting != L"auto") {
            Wh_DeleteValue(kDetectedLanguage);
            Wh_DeleteValue(kOverrideMarker);
        }
        if (!Wh_SetStringValue(kOverrideMarker, L"auto")) {
            Wh_Log(L"Unable to persist automatic message language mode.");
        }
        if (!Wh_SetStringValue(kLastSetting, L"auto")) {
            Wh_Log(L"Unable to persist automatic message language selection.");
        }
        std::wstring stored = ReadStoredStringValue(kDetectedLanguage);
        if (!stored.empty()) return ParseMessageLanguage(stored);

        MessageLanguage detected = DetectSystemMessageLanguage();
        if (!Wh_SetStringValue(kDetectedLanguage, MessageLanguageCode(detected))) {
            Wh_Log(L"Unable to persist the detected message language.");
        }
        return detected;
    }

    if (isInitialEnglish) {
        Wh_SetStringValue(kLastSetting, normalized.c_str());
        std::wstring stored = ReadStoredStringValue(kDetectedLanguage);
        if (!stored.empty()) return ParseMessageLanguage(stored);
        MessageLanguage detected = DetectSystemMessageLanguage();
        Wh_SetStringValue(kDetectedLanguage, MessageLanguageCode(detected));
        return detected;
    }

    bool specified = false;
    MessageLanguage overrideLanguage = ParseMessageLanguage(normalized, &specified);

    if (specified) {
        if (!Wh_SetStringValue(kOverrideMarker, overrideValue.c_str())) {
            Wh_Log(L"Unable to persist the message language override.");
        }
        if (!Wh_SetStringValue(kDetectedLanguage, MessageLanguageCode(overrideLanguage))) {
            Wh_Log(L"Unable to persist the selected message language.");
        }
        Wh_SetStringValue(kLastSetting, normalized.c_str());
        return overrideLanguage;
    }

    // An empty override after a previous explicit value means reset detection.
    if (!ReadStoredStringValue(kOverrideMarker).empty()) {
        Wh_DeleteValue(kOverrideMarker);
        Wh_DeleteValue(kDetectedLanguage);
    }

    std::wstring stored = ReadStoredStringValue(kDetectedLanguage);
    if (!stored.empty()) {
        return ParseMessageLanguage(stored);
    }

    MessageLanguage detected = DetectSystemMessageLanguage();
    if (!Wh_SetStringValue(kDetectedLanguage, MessageLanguageCode(detected))) {
        Wh_Log(L"Unable to persist the detected message language.");
    }
    return detected;
}

static bool IsLanguageDetectionNoticePending() {
    static bool shownThisProcess = false;
    static constexpr PCWSTR kNoticeShown = L"messageLanguageNoticeShown";
    if (shownThisProcess || !ReadStoredStringValue(kNoticeShown).empty()) {
        shownThisProcess = true;
        return false;
    }
    return true;
}

static void MarkLanguageDetectionNoticeShown() {
    static bool shownThisProcess = false;
    static constexpr PCWSTR kNoticeShown = L"messageLanguageNoticeShown";
    if (shownThisProcess) return;
    if (!Wh_SetStringValue(kNoticeShown, L"1")) {
        Wh_Log(L"Unable to persist the language detection notice state.");
    }
    shownThisProcess = true;
}

static std::vector<std::wstring> GetTokens(const std::wstring& strLower) {
    std::vector<std::wstring> tokens;
    tokens.reserve(8);
    std::wstring cur;
    cur.reserve(16);
    bool hasDigit = false;
    auto flushToken = [&]() {
        if (!cur.empty()) {
            if (cur.length() >= 2 || hasDigit) {
                tokens.push_back(cur);
            }
            cur.clear();
            hasDigit = false;
        }
    };
    for (wchar_t ch : strLower) {
        if (iswalnum((wint_t)ch)) {
            if (iswdigit((wint_t)ch)) {
                hasDigit = true;
            }
            cur += ch;
        } else {
            flushToken();
        }
    }
    flushToken();
    return tokens;
}

static DeviceFilterRule BuildFilterRule(const std::wstring& pattern, bool enabled) {
    DeviceFilterRule rule;
    rule.originalName = TrimWhitespace(pattern);
    rule.nameLower = ToLower(rule.originalName);
    rule.tokens = GetTokens(rule.nameLower);
    rule.enabled = enabled;
    return rule;
}

static bool CheckDeviceMatch(const std::wstring& candidateLower,
                             const std::vector<std::wstring>& devTokens,
                             const DeviceFilterRule& rule) {
    if (candidateLower.empty() || rule.nameLower.empty()) {
        return false;
    }
    if (candidateLower.find(rule.nameLower) != std::wstring::npos) {
        return true;
    }
    if (rule.tokens.empty() || devTokens.empty()) {
        return false;
    }
    for (const auto& rt : rule.tokens) {
        bool tokenMatched = false;
        for (const auto& dt : devTokens) {
            if (dt == rt || (rt.length() >= 3 && dt.find(rt) != std::wstring::npos)) {
                tokenMatched = true;
                break;
            }
        }
        if (!tokenMatched) {
            return false;
        }
    }
    return true;
}

static bool MatchesAnyRule(const std::vector<std::wstring>& candidateNames,
                           const DeviceFilterRule& rule) {
    for (const auto& candidate : candidateNames) {
        if (candidate.empty()) continue;
        std::wstring lower = ToLower(candidate);
        std::vector<std::wstring> tokens = GetTokens(lower);
        if (CheckDeviceMatch(lower, tokens, rule)) {
            return true;
        }
    }
    return false;
}

static bool ShouldBluetoothDeviceSwitch(const std::wstring& deviceName,
                                        const Settings& cfg,
                                        bool* outMatchedRule = nullptr,
                                        std::wstring* outRuleName = nullptr) {
    if (outMatchedRule) *outMatchedRule = false;
    if (outRuleName) outRuleName->clear();

    if (!deviceName.empty()) {
        std::wstring candidateLower = ToLower(deviceName);
        std::vector<std::wstring> devTokens = GetTokens(candidateLower);
        for (const auto& rule : cfg.targetDeviceRules) {
            if (CheckDeviceMatch(candidateLower, devTokens, rule)) {
                if (outMatchedRule) *outMatchedRule = true;
                if (outRuleName) *outRuleName = rule.originalName;
                return rule.enabled;
            }
        }
    }
    return true;
}

static bool IsNullGuid(const GUID& g) {
    static const GUID kEmpty{};
    return memcmp(&g, &kEmpty, sizeof(GUID)) == 0;
}

static bool AreGuidsEqual(const GUID& a, const GUID& b) {
    return memcmp(&a, &b, sizeof(GUID)) == 0;
}

static bool SameContainerId(const GUID& first, const GUID& second) {
    return !IsNullGuid(first) && !IsNullGuid(second) && AreGuidsEqual(first, second);
}

static std::wstring GuidToString(const GUID& g) {
    wchar_t buf[64]{};
    swprintf_s(buf,
               L"{%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X}",
               g.Data1, g.Data2, g.Data3,
               g.Data4[0], g.Data4[1], g.Data4[2], g.Data4[3],
               g.Data4[4], g.Data4[5], g.Data4[6], g.Data4[7]);
    return buf;
}

static std::wstring FormatNotificationMessage(const std::wstring& customTemplate,
                                              const std::wstring& deviceName,
                                              const std::wstring& fallbackTemplate =
                                                  L"Cambio automático: {device}") {
    std::wstring tmpl = TrimWhitespace(customTemplate);
    if (tmpl.empty()) {
        tmpl = fallbackTemplate;
    }
    if (deviceName.empty()) {
        return tmpl;
    }

    const std::wstring placeholder = L"{device}";
    size_t pos = tmpl.find(placeholder);
    if (pos == std::wstring::npos) {
        return tmpl + L" " + deviceName;
    }

    std::wstring result = tmpl;
    while ((pos = result.find(placeholder, pos)) != std::wstring::npos) {
        result.replace(pos, placeholder.size(), deviceName);
        pos += deviceName.size();
    }
    return result;
}

static std::wstring ReadStoredStringValue(PCWSTR key) {
    WCHAR buf[512]{};
    if (Wh_GetStringValue(key, buf, ARRAYSIZE(buf)) > 0) {
        return buf;
    }
    return {};
}

static std::wstring ReadStringSettingValue(PCWSTR key) {
    WindhawkUtils::StringSetting setting = WindhawkUtils::StringSetting::make(key);
    return setting.get() ? TrimWhitespace(setting.get()) : L"";
}

static std::wstring ReadStringSettingOrDefault(PCWSTR key, const std::wstring& fallback) {
    WindhawkUtils::StringSetting s = WindhawkUtils::StringSetting::make(key);
    std::wstring trimmed = s.get() ? TrimWhitespace(s.get()) : L"";
    return trimmed.empty() ? fallback : trimmed;
}

static bool ReadBoolSettingOrDefault(PCWSTR key, bool fallback) {
    WindhawkUtils::StringSetting setting = WindhawkUtils::StringSetting::make(key);
    if (!setting.get()) return fallback;
    std::wstring value = ToLower(TrimWhitespace(setting.get()));
    if (value == L"0" || value == L"false" || value == L"no") return false;
    if (value == L"1" || value == L"true" || value == L"yes") return true;
    return fallback;
}

static void LoadSettings() {
    Settings next;

    WindhawkUtils::StringSetting switchModeStr =
        WindhawkUtils::StringSetting::make(L"switchMode");
    if (switchModeStr.get() && wcscmp(switchModeStr, L"outputOnly") == 0) {
        next.switchMode = SwitchMode::OutputOnly;
    } else if (switchModeStr.get() && wcscmp(switchModeStr, L"inputOnly") == 0) {
        next.switchMode = SwitchMode::InputOnly;
    } else {
        next.switchMode = SwitchMode::Both;
    }

    WindhawkUtils::StringSetting disconnectStr =
        WindhawkUtils::StringSetting::make(L"disconnectBehavior");
    if (disconnectStr.get() && wcscmp(disconnectStr, L"disabled") == 0) {
        next.disconnectBehavior = DisconnectBehavior::Disabled;
    } else {
        next.disconnectBehavior = DisconnectBehavior::RememberLast;
    }

    next.pauseOnDisconnect = ReadBoolSettingOrDefault(L"pauseOnDisconnect", true);
    next.includeWiredDevices = ReadBoolSettingOrDefault(L"includeWiredDevices", false);
    next.showNotification = ReadBoolSettingOrDefault(L"showNotification", true);
    next.messageLanguage = ResolveMessageLanguage(
        ReadStringSettingOrDefault(L"messageLanguage", L""));
    // Semantic mode and all message fields are subordinate to the master
    // notification switch. This keeps hidden/stale values from reactivating
    // notification behavior unexpectedly.
    next.semanticNotifications =
        next.showNotification && ReadBoolSettingOrDefault(L"semanticNotifications", true);
    LocalizedMessages localized = LocalizedMessages::For(next.messageLanguage);
    auto readLocalizedTemplate = [&](PCWSTR key, const std::wstring& legacyDefault,
                                     const std::wstring& localizedDefault) {
        std::wstring value = ReadStringSettingValue(key);
        static const std::wstring englishConnect = L"Connected: switched to {device}";
        static const std::wstring englishDisconnect = L"Disconnected: switched to {device}";
        static const std::wstring englishPause = L"Audio paused automatically";
        static const std::wstring englishGeneric = L"Automatic switch: {device}";
        bool isEnglishDefault =
            (key == std::wstring(L"notificationMessageConnect") && value == englishConnect) ||
            (key == std::wstring(L"notificationMessageDisconnect") && value == englishDisconnect) ||
            (key == std::wstring(L"notificationMessagePause") && value == englishPause) ||
            (key == std::wstring(L"notificationMessage") && value == englishGeneric);
        return value.empty() || value == legacyDefault || isEnglishDefault ? localizedDefault : value;
    };
    next.notificationMessageConnect = readLocalizedTemplate(
        L"notificationMessageConnect", L"Connected: switched to {device}", localized.connectTemplate);
    next.notificationMessageDisconnect = readLocalizedTemplate(
        L"notificationMessageDisconnect", L"Disconnected: switched to {device}", localized.disconnectTemplate);
    next.notificationMessagePause = readLocalizedTemplate(
        L"notificationMessagePause", L"Audio paused automatically", localized.pauseTemplate);
    next.notificationMessage = readLocalizedTemplate(
        L"notificationMessage", L"Automatic switch: {device}", localized.genericTemplate);

    int dur = Wh_GetIntSetting(L"notificationDurationMs");
    next.notificationDurationMs = (dur <= 0) ? 2500 : std::clamp(dur, 500, 10000);

    next.maxManagedDevices = std::clamp(Wh_GetIntSetting(L"maxManagedDevices"), 1, 32);

    std::wstring ignoredKeywords = ReadStringSettingValue(L"ignoredDeviceKeywords");
    size_t start = 0;
    while (start <= ignoredKeywords.size()) {
        size_t end = ignoredKeywords.find_first_of(L",;\n", start);
        std::wstring keyword = TrimWhitespace(
            ignoredKeywords.substr(start, end == std::wstring::npos ? end : end - start));
        if (!keyword.empty()) {
            next.targetDeviceRules.push_back(BuildFilterRule(keyword, false));
        }
        if (end == std::wstring::npos) break;
        start = end + 1;
    }

    next.connectionDelayMs = std::clamp(Wh_GetIntSetting(L"connectionDelayMs"), 0, 10000);

    Wh_Log(L"Notification settings: enabled=%d semantic=%d duration=%d",
           next.showNotification ? 1 : 0,
           next.semanticNotifications ? 1 : 0,
           next.notificationDurationMs);

    AcquireSRWLockExclusive(&g_settingsLock);
    g_settings = std::move(next);
    ReleaseSRWLockExclusive(&g_settingsLock);
}

static Settings GetSettingsSnapshot() {
    AcquireSRWLockShared(&g_settingsLock);
    Settings copy = g_settings;
    ReleaseSRWLockShared(&g_settingsLock);
    return copy;
}

static size_t GetMaxManagedDevicesSetting() {
    AcquireSRWLockShared(&g_settingsLock);
    size_t value = (size_t)std::clamp(g_settings.maxManagedDevices, 1, 32);
    ReleaseSRWLockShared(&g_settingsLock);
    return value;
}
// ===== END 01_settings.hpp =====

// ===== BEGIN 02_popup_ui.hpp =====
// ============================================================================
// Module 02 — MENSAJES: popup semántico y canal visual
// ============================================================================

namespace PopupUI {

struct PopupPayload {
    std::wstring primaryText;
    std::wstring secondaryText;
    int durationMs = 2500;
    PopupTone tone = PopupTone::Neutral;
};

struct TonePalette {
    COLORREF cardFill;
    COLORREF cardBorder;
    COLORREF badgeFill;
    COLORREF badgeBorder;
    COLORREF glyphColor;
    COLORREF primaryText;
    COLORREF secondaryText;
};

static TonePalette GetTonePalette(PopupTone tone) {
    switch (tone) {
        case PopupTone::ConnectGreen:
            return {
                RGB(26, 40, 31),   // cardFill
                RGB(58, 160, 86),  // cardBorder
                RGB(24, 68, 39),   // badgeFill
                RGB(76, 217, 100), // badgeBorder
                RGB(110, 235, 130),// glyphColor
                RGB(140, 248, 158),// primaryText (green)
                RGB(195, 226, 204) // secondaryText
            };
        case PopupTone::ErrorRed:
            return {
                RGB(44, 26, 29),
                RGB(190, 68, 72),
                RGB(78, 28, 32),
                RGB(255, 95, 95),
                RGB(255, 130, 130),
                RGB(255, 135, 135),
                RGB(232, 198, 200)
            };
        case PopupTone::LimitOrange:
            return {
                RGB(52, 37, 22),
                RGB(224, 135, 45),
                RGB(92, 55, 20),
                RGB(255, 175, 65),
                RGB(255, 196, 100),
                RGB(255, 190, 90),
                RGB(242, 220, 190)
            };
        case PopupTone::PauseYellow:
            return {
                RGB(44, 39, 24),   // cardFill
                RGB(205, 165, 45), // cardBorder
                RGB(74, 60, 18),   // badgeFill
                RGB(255, 210, 65), // badgeBorder
                RGB(255, 224, 96), // glyphColor
                RGB(255, 220, 92), // primaryText (yellow)
                RGB(236, 224, 182) // secondaryText
            };
        case PopupTone::Neutral:
        default:
            return {
                RGB(38, 38, 40),
                RGB(68, 68, 72),
                RGB(22, 68, 108),
                RGB(54, 142, 219),
                RGB(120, 200, 255),
                RGB(255, 255, 255),
                RGB(195, 200, 208)
            };
    }
}

static const wchar_t* kPopupClassName = L"BtAutoSwitcherPopup_WH";
static const wchar_t* kControlClassName = L"BtAutoSwitcherControl_WH";

static constexpr UINT WM_APP_SHOW_POPUP = WM_APP + 101;
static constexpr UINT WM_APP_QUIT = WM_APP + 102;

static constexpr UINT_PTR TIMER_FADE_IN = 1;
static constexpr UINT_PTR TIMER_HOLD = 2;
static constexpr UINT_PTR TIMER_FADE_OUT = 3;
static constexpr UINT FADE_TICK_MS = 16;
static constexpr int FADE_STEP_ALPHA = 34;
static constexpr int TARGET_ALPHA = 240;
static constexpr size_t kMaxVisiblePopupQueue = 16;

static HANDLE g_hThread = nullptr;
static HANDLE g_hReadyEvent = nullptr;
static ULONG_PTR g_gdiplusToken = 0;
static HWND g_hControlWnd = nullptr;
static HWND g_hPopupWnd = nullptr;
static std::wstring g_primaryText;
static std::wstring g_secondaryText;
static int g_holdDurationMs = 2500;
static PopupTone g_currentTone = PopupTone::Neutral;
static int g_alpha = 0;
static std::deque<PopupPayload> g_queue;
static SRWLOCK g_pendingLock = SRWLOCK_INIT;
static std::deque<PopupPayload> g_pendingBeforeReady;

static void QueuePendingBeforeReady(PopupPayload&& payload) {
    AcquireSRWLockExclusive(&g_pendingLock);
    if (g_pendingBeforeReady.size() >= 8) g_pendingBeforeReady.pop_front();
    g_pendingBeforeReady.push_back(std::move(payload));
    ReleaseSRWLockExclusive(&g_pendingLock);
}

static HINSTANCE GetCurrentModuleHandle() {
    HINSTANCE hInst = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
            GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetCurrentModuleHandle), &hInst);
    return hInst ? hInst : GetModuleHandleW(nullptr);
}

static int ScaleDpi(int px, UINT dpi) {
    return MulDiv(px, (int)dpi, 96);
}

static UINT GetWindowDpiSafe(HWND hwnd) {
    using GetDpiForWindow_t = UINT(WINAPI*)(HWND);
    static auto pGetDpiForWindow = (GetDpiForWindow_t)GetProcAddress(
        GetModuleHandleW(L"user32.dll"), "GetDpiForWindow");
    if (pGetDpiForWindow && hwnd) {
        UINT dpi = pGetDpiForWindow(hwnd);
        if (dpi >= 96) return dpi;
    }
    HDC hdc = GetDC(hwnd);
    UINT dpi = hdc ? (UINT)GetDeviceCaps(hdc, LOGPIXELSY) : 96;
    if (hdc) ReleaseDC(hwnd, hdc);
    return dpi >= 96 ? dpi : 96;
}

static HFONT CreateUiFont(int heightPx, int weight) {
    return CreateFontW(-heightPx, 0, 0, 0, weight, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
}

static void DrawRoundedCard(HDC hdc, const RECT& rc, int radius, COLORREF fill, COLORREF border) {
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, radius * 2, radius * 2);
    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

static void DrawToneBadgeGlyph(HDC hdc, int cx, int cy, int size, PopupTone tone, const TonePalette& pal) {
    using namespace Gdiplus;
    Graphics graphics(hdc);
    graphics.SetSmoothingMode(SmoothingModeAntiAlias);
    graphics.SetPixelOffsetMode(PixelOffsetModeHighQuality);
    graphics.SetCompositingQuality(CompositingQualityHighQuality);

    const int r = size / 2;
    const Color fill(255, GetRValue(pal.badgeFill), GetGValue(pal.badgeFill), GetBValue(pal.badgeFill));
    const Color border(255, GetRValue(pal.badgeBorder), GetGValue(pal.badgeBorder), GetBValue(pal.badgeBorder));
    const Color glyph(255, GetRValue(pal.glyphColor), GetGValue(pal.glyphColor), GetBValue(pal.glyphColor));
    SolidBrush badgeBrush(fill);
    Pen badgePen(border, std::max(1.0f, size / 20.0f));
    RectF badgeRect((REAL)(cx - r), (REAL)(cy - r), (REAL)size, (REAL)size);
    graphics.FillEllipse(&badgeBrush, badgeRect);
    graphics.DrawEllipse(&badgePen, badgeRect);

    if (tone == PopupTone::PauseYellow) {
        Pen pausePen(glyph, std::max(2.0f, size / 7.0f));
        pausePen.SetStartCap(LineCapRound);
        pausePen.SetEndCap(LineCapRound);
        const REAL barH = r * 0.72f;
        const REAL gap = std::max(3.0f, size / 7.0f);
        graphics.DrawLine(&pausePen, PointF(cx - gap, cy - barH / 2.0f),
                          PointF(cx - gap, cy + barH / 2.0f));
        graphics.DrawLine(&pausePen, PointF(cx + gap, cy - barH / 2.0f),
                          PointF(cx + gap, cy + barH / 2.0f));
        return;
    }

    Pen runePen(glyph, std::max(1.5f, size / 14.0f));
    runePen.SetStartCap(LineCapRound);
    runePen.SetEndCap(LineCapRound);
    runePen.SetLineJoin(LineJoinRound);
    const REAL h = r * 0.58f;
    const REAL w = r * 0.34f;
    PointF points[] = {
        PointF(cx - w, cy - h / 2.0f), PointF(cx + w, cy + h / 2.0f),
        PointF(cx, cy + h), PointF(cx, cy - h),
        PointF(cx + w, cy - h / 2.0f), PointF(cx - w, cy + h / 2.0f)};
    graphics.DrawLines(&runePen, points, ARRAYSIZE(points));
}

static void ComputePopupLayout(HWND refWnd,
                               const std::wstring& primary,
                               const std::wstring& secondary,
                               int& outWidth,
                               int& outHeight) {
    UINT dpi = GetWindowDpiSafe(refWnd);
    RECT workArea{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    int maxWorkWidth = (workArea.right - workArea.left) - ScaleDpi(48, dpi);
    int maxPopupWidth = std::min(ScaleDpi(640, dpi), std::max(ScaleDpi(320, dpi), maxWorkWidth));
    int minPopupWidth = ScaleDpi(300, dpi);

    int padX = ScaleDpi(18, dpi);
    int padY = ScaleDpi(14, dpi);
    int iconSize = ScaleDpi(28, dpi);
    int iconGap = ScaleDpi(14, dpi);
    int textLeftOffset = padX + iconSize + iconGap;
    int maxTextWidth = std::max(ScaleDpi(160, dpi), maxPopupWidth - textLeftOffset - padX);

    HDC hdc = GetDC(refWnd);
    HFONT primaryFont = CreateUiFont(ScaleDpi(17, dpi), FW_SEMIBOLD);
    HFONT secondaryFont = CreateUiFont(ScaleDpi(13, dpi), FW_NORMAL);

    RECT rPrimary{0, 0, maxTextWidth, 0};
    HFONT oldFont = (HFONT)SelectObject(hdc, primaryFont);
    DrawTextW(hdc, primary.c_str(), -1, &rPrimary,
              DT_CALCRECT | DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);

    RECT rSecondary{0, 0, maxTextWidth, 0};
    int secondaryGap = 0;
    if (!secondary.empty()) {
        SelectObject(hdc, secondaryFont);
        DrawTextW(hdc, secondary.c_str(), -1, &rSecondary,
                  DT_CALCRECT | DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
        secondaryGap = ScaleDpi(4, dpi);
    }

    SelectObject(hdc, oldFont);
    DeleteObject(primaryFont);
    DeleteObject(secondaryFont);
    ReleaseDC(refWnd, hdc);

    int neededTextWidth = std::max(rPrimary.right, rSecondary.right);
    int neededTextHeight = rPrimary.bottom + secondaryGap + (secondary.empty() ? 0 : rSecondary.bottom);

    outWidth = std::clamp((int)(textLeftOffset + neededTextWidth + padX),
                          minPopupWidth, maxPopupWidth);
    outHeight = std::max(ScaleDpi(54, dpi), (int)(padY * 2 + neededTextHeight));
}

static void ShowPopupOnUiThread(const PopupPayload& payload);

static LRESULT CALLBACK PopupWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            DWORD corner = DWMWCP_ROUND;
            DwmSetWindowAttribute(hwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &corner, sizeof(corner));
            BOOL darkMode = TRUE;
            DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &darkMode, sizeof(darkMode));
            return 0;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT rc{};
            GetClientRect(hwnd, &rc);
            UINT dpi = GetWindowDpiSafe(hwnd);
            TonePalette pal = GetTonePalette(g_currentTone);

            HDC memDC = CreateCompatibleDC(hdc);
            HBITMAP memBmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
            HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, memBmp);

            HBRUSH bgBrush = CreateSolidBrush(RGB(22, 22, 24));
            FillRect(memDC, &rc, bgBrush);
            DeleteObject(bgBrush);

            RECT cardRc{1, 1, rc.right - 1, rc.bottom - 1};
            DrawRoundedCard(memDC, cardRc, ScaleDpi(10, dpi), pal.cardFill, pal.cardBorder);

            // Left semantic accent stripe
            int stripeW = std::max(3, ScaleDpi(4, dpi));
            int stripePadY = ScaleDpi(10, dpi);
            HBRUSH stripeBrush = CreateSolidBrush(pal.badgeBorder);
            RECT stripeRc{ScaleDpi(4, dpi), stripePadY, ScaleDpi(4, dpi) + stripeW, rc.bottom - stripePadY};
            FillRect(memDC, &stripeRc, stripeBrush);
            DeleteObject(stripeBrush);

            int padX = ScaleDpi(18, dpi);
            int padY = ScaleDpi(14, dpi);
            int iconSize = ScaleDpi(28, dpi);
            int iconGap = ScaleDpi(14, dpi);

            DrawToneBadgeGlyph(memDC, padX + iconSize / 2, rc.bottom / 2,
                               iconSize, g_currentTone, pal);

            SetBkMode(memDC, TRANSPARENT);
            int textLeft = padX + iconSize + iconGap;
            int textWidth = std::max(10, (int)rc.right - textLeft - padX);

            HFONT primaryFont = CreateUiFont(ScaleDpi(17, dpi), FW_SEMIBOLD);
            HFONT secondaryFont = CreateUiFont(ScaleDpi(13, dpi), FW_NORMAL);

            RECT rPrimary{0, 0, textWidth, 0};
            HFONT oldFont = (HFONT)SelectObject(memDC, primaryFont);
            DrawTextW(memDC, g_primaryText.c_str(), -1, &rPrimary,
                      DT_CALCRECT | DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);

            RECT rSecondary{0, 0, textWidth, 0};
            int secondaryGap = 0;
            if (!g_secondaryText.empty()) {
                SelectObject(memDC, secondaryFont);
                DrawTextW(memDC, g_secondaryText.c_str(), -1, &rSecondary,
                          DT_CALCRECT | DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
                secondaryGap = ScaleDpi(4, dpi);
            }

            int totalTextHeight =
                rPrimary.bottom + secondaryGap + (g_secondaryText.empty() ? 0 : rSecondary.bottom);
            int startY = std::max(padY, ((int)rc.bottom - totalTextHeight) / 2);

            SetTextColor(memDC, pal.primaryText);
            SelectObject(memDC, primaryFont);
            RECT drawPrimary{textLeft, startY, textLeft + textWidth, startY + rPrimary.bottom};
            DrawTextW(memDC, g_primaryText.c_str(), -1, &drawPrimary,
                      DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);

            if (!g_secondaryText.empty()) {
                SetTextColor(memDC, pal.secondaryText);
                SelectObject(memDC, secondaryFont);
                int secY = drawPrimary.bottom + secondaryGap;
                RECT drawSecondary{textLeft, secY, textLeft + textWidth, secY + rSecondary.bottom};
                DrawTextW(memDC, g_secondaryText.c_str(), -1, &drawSecondary,
                          DT_LEFT | DT_WORDBREAK | DT_NOPREFIX);
            }

            SelectObject(memDC, oldFont);
            DeleteObject(primaryFont);
            DeleteObject(secondaryFont);

            BitBlt(hdc, 0, 0, rc.right, rc.bottom, memDC, 0, 0, SRCCOPY);
            SelectObject(memDC, oldBmp);
            DeleteObject(memBmp);
            DeleteDC(memDC);

            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_TIMER:
            switch (wParam) {
                case TIMER_FADE_IN:
                    g_alpha += FADE_STEP_ALPHA;
                    if (g_alpha >= TARGET_ALPHA) {
                        g_alpha = TARGET_ALPHA;
                        SetLayeredWindowAttributes(hwnd, 0, (BYTE)g_alpha, LWA_ALPHA);
                        KillTimer(hwnd, TIMER_FADE_IN);
                        SetTimer(hwnd, TIMER_HOLD, (UINT)g_holdDurationMs, nullptr);
                    } else {
                        SetLayeredWindowAttributes(hwnd, 0, (BYTE)g_alpha, LWA_ALPHA);
                    }
                    return 0;
                case TIMER_HOLD:
                    KillTimer(hwnd, TIMER_HOLD);
                    SetTimer(hwnd, TIMER_FADE_OUT, FADE_TICK_MS, nullptr);
                    return 0;
                case TIMER_FADE_OUT:
                    g_alpha -= FADE_STEP_ALPHA;
                    if (g_alpha <= 0) {
                        KillTimer(hwnd, TIMER_FADE_OUT);
                        DestroyWindow(hwnd);
                    } else {
                        SetLayeredWindowAttributes(hwnd, 0, (BYTE)g_alpha, LWA_ALPHA);
                    }
                    return 0;
            }
            break;

        case WM_DESTROY:
            if (g_hPopupWnd == hwnd) {
                g_hPopupWnd = nullptr;
                if (!g_queue.empty()) {
                    PopupPayload next = std::move(g_queue.front());
                    g_queue.pop_front();
                    ShowPopupOnUiThread(next);
                }
            }
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static void ShowPopupOnUiThread(const PopupPayload& payload) {
    if (g_hPopupWnd) {
        HWND oldWnd = g_hPopupWnd;
        g_hPopupWnd = nullptr;  // Prevent WM_DESTROY from popping queue recursively
        DestroyWindow(oldWnd);
    }

    g_primaryText = payload.primaryText;
    g_secondaryText = payload.secondaryText;
    g_holdDurationMs = std::max(payload.durationMs, 500);
    g_currentTone = payload.tone;
    g_alpha = 40;

    int popupW = 360;
    int popupH = 60;
    ComputePopupLayout(g_hControlWnd, g_primaryText, g_secondaryText, popupW, popupH);

    RECT workArea{};
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);
    UINT dpi = GetWindowDpiSafe(g_hControlWnd);
    int bottomMargin = ScaleDpi(36, dpi);

    int x = workArea.left + ((workArea.right - workArea.left) - popupW) / 2;
    int y = workArea.bottom - popupH - bottomMargin;

    g_hPopupWnd = CreateWindowExW(
        WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
        kPopupClassName, L"", WS_POPUP,
        x, y, popupW, popupH,
        nullptr, nullptr, GetCurrentModuleHandle(), nullptr);

    if (g_hPopupWnd) {
        SetLayeredWindowAttributes(g_hPopupWnd, 0, (BYTE)g_alpha, LWA_ALPHA);
        ShowWindow(g_hPopupWnd, SW_SHOWNOACTIVATE);
        UpdateWindow(g_hPopupWnd);
        SetTimer(g_hPopupWnd, TIMER_FADE_IN, FADE_TICK_MS, nullptr);
        Wh_Log(L"PopupUI shown: %s (tone=%d)", g_primaryText.c_str(), (int)g_currentTone);
    } else {
        Wh_Log(L"PopupUI CreateWindowExW failed: %u", GetLastError());
    }
}

static LRESULT CALLBACK ControlWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_APP_SHOW_POPUP: {
            std::unique_ptr<PopupPayload> payload(reinterpret_cast<PopupPayload*>(lParam));
            if (payload) {
                // Notifications are FIFO. Replacing the current popup made
                // connection, disconnection and pause messages disappear
                // when Windows delivered several endpoint events together.
                if (g_hPopupWnd || !g_queue.empty()) {
                    if (g_queue.size() >= kMaxVisiblePopupQueue) {
                        g_queue.pop_front();
                    }
                    g_queue.push_back(std::move(*payload));
                } else {
                    ShowPopupOnUiThread(*payload);
                }
            }
            return 0;
        }
        case WM_APP_QUIT:
            g_queue.clear();
            if (g_hPopupWnd) {
                HWND oldWnd = g_hPopupWnd;
                g_hPopupWnd = nullptr;
                DestroyWindow(oldWnd);
            }
            DestroyWindow(hwnd);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

static DWORD WINAPI PopupThreadProc(LPVOID) {
    HINSTANCE hInst = GetCurrentModuleHandle();

    Gdiplus::GdiplusStartupInput gdiplusInput;
    if (Gdiplus::GdiplusStartup(&g_gdiplusToken, &gdiplusInput, nullptr) != Gdiplus::Ok) {
        g_gdiplusToken = 0;
        Wh_Log(L"PopupUI: GDI+ initialization failed; using fallback rendering.");
    }

    WNDCLASSEXW ctrlWc{};
    ctrlWc.cbSize = sizeof(ctrlWc);
    ctrlWc.lpfnWndProc = ControlWndProc;
    ctrlWc.hInstance = hInst;
    ctrlWc.lpszClassName = kControlClassName;
    RegisterClassExW(&ctrlWc);

    WNDCLASSEXW popupWc{};
    popupWc.cbSize = sizeof(popupWc);
    popupWc.lpfnWndProc = PopupWndProc;
    popupWc.hInstance = hInst;
    popupWc.lpszClassName = kPopupClassName;
    popupWc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    RegisterClassExW(&popupWc);

    g_hControlWnd = CreateWindowExW(
        0, kControlClassName, L"", 0,
        0, 0, 0, 0, HWND_MESSAGE, nullptr, hInst, nullptr);

    if (g_hControlWnd) {
        std::deque<PopupPayload> pending;
        AcquireSRWLockExclusive(&g_pendingLock);
        pending.swap(g_pendingBeforeReady);
        ReleaseSRWLockExclusive(&g_pendingLock);
        for (auto& payload : pending) {
            auto* queued = new PopupPayload(std::move(payload));
            if (!IsWindow(g_hControlWnd)) {
                QueuePendingBeforeReady(std::move(*queued));
                delete queued;
                continue;
            }
            if (!PostMessageW(g_hControlWnd, WM_APP_SHOW_POPUP, 0,
                              reinterpret_cast<LPARAM>(queued))) {
                QueuePendingBeforeReady(std::move(*queued));
                delete queued;
            }
        }
    }

    if (g_hReadyEvent) SetEvent(g_hReadyEvent);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    g_queue.clear();
    if (g_hPopupWnd) {
        DestroyWindow(g_hPopupWnd);
        g_hPopupWnd = nullptr;
    }
    g_hControlWnd = nullptr;
    UnregisterClassW(kPopupClassName, hInst);
    UnregisterClassW(kControlClassName, hInst);
    if (g_gdiplusToken) {
        Gdiplus::GdiplusShutdown(g_gdiplusToken);
        g_gdiplusToken = 0;
    }
    return 0;
}

static void Start() {
    g_hReadyEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hThread = CreateThread(nullptr, 0, PopupThreadProc, nullptr, 0, nullptr);
    if (g_hThread && g_hReadyEvent) {
        WaitForSingleObject(g_hReadyEvent, 3000);
    }
    if (g_hReadyEvent) {
        CloseHandle(g_hReadyEvent);
        g_hReadyEvent = nullptr;
    }
    if (!g_hThread || !g_hControlWnd) {
        Wh_Log(L"PopupUI failed to initialize its message window.");
    } else {
        Wh_Log(L"PopupUI notification channel ready.");
    }
}

static void Stop() {
    if (g_hControlWnd) {
        PostMessageW(g_hControlWnd, WM_APP_QUIT, 0, 0);
    }
    if (g_hThread) {
        WaitForSingleObject(g_hThread, INFINITE);
        CloseHandle(g_hThread);
        g_hThread = nullptr;
    }

    // A restarted mod must never display notifications from its previous
    // lifecycle.
    AcquireSRWLockExclusive(&g_pendingLock);
    g_pendingBeforeReady.clear();
    ReleaseSRWLockExclusive(&g_pendingLock);
}

static bool Show(const std::wstring& primaryText,
                 const std::wstring& secondaryText,
                 int durationMs,
                 PopupTone tone = PopupTone::Neutral) {
    if (primaryText.empty()) {
        return false;
    }
    if (!g_hControlWnd || !IsWindow(g_hControlWnd)) {
        QueuePendingBeforeReady(
            {primaryText, secondaryText, durationMs, tone});
        Wh_Log(L"PopupUI notification queued while the UI channel starts.");
        return true;
    }
    auto* payload = new PopupPayload{primaryText, secondaryText, durationMs, tone};
    if (!IsWindow(g_hControlWnd)) {
        QueuePendingBeforeReady(std::move(*payload));
        delete payload;
        return true;
    }
    if (!PostMessageW(g_hControlWnd, WM_APP_SHOW_POPUP, 0,
                      reinterpret_cast<LPARAM>(payload))) {
        DWORD error = GetLastError();
        Wh_Log(L"PopupUI PostMessageW failed: %u; preserving notification.",
               error);
        if (IsWindow(g_hControlWnd)) {
            SendMessageW(g_hControlWnd, WM_APP_SHOW_POPUP, 0,
                         reinterpret_cast<LPARAM>(payload));
        } else {
            QueuePendingBeforeReady(std::move(*payload));
            delete payload;
        }
    }
    return true;
}

}  // namespace PopupUI
// ===== END 02_popup_ui.hpp =====

// ===== BEGIN 03_audio_core.hpp =====
// ============================================================================
// Module 03 — FUNCIONES: audio, cambio de endpoints y auto-pausa
// ============================================================================

struct AudioEndpointInfo {
    std::wstring id;
    std::wstring friendlyName;
    std::wstring interfaceName;
    std::wstring enumeratorName;
    GUID containerId{};
    EDataFlow dataFlow = eRender;
    DWORD state = 0;
    EndpointFormFactor formFactor = UnknownFormFactor;
    bool isBluetooth = false;
    bool isHandsFree = false;
};

static std::wstring ReadPropString(IPropertyStore* props, const PROPERTYKEY& key) {
    if (!props) return {};
    PROPVARIANT var;
    PropVariantInit(&var);
    std::wstring val;
    if (SUCCEEDED(props->GetValue(key, &var)) && var.vt == VT_LPWSTR && var.pwszVal) {
        val = var.pwszVal;
    }
    PropVariantClear(&var);
    return val;
}

static GUID ReadPropGuid(IPropertyStore* props, const PROPERTYKEY& key) {
    GUID g{};
    if (!props) return g;
    PROPVARIANT var;
    PropVariantInit(&var);
    if (SUCCEEDED(props->GetValue(key, &var)) && var.vt == VT_CLSID && var.puuid) {
        g = *var.puuid;
    }
    PropVariantClear(&var);
    return g;
}

static DWORD ReadPropUInt32(IPropertyStore* props, const PROPERTYKEY& key, DWORD fallback = 0) {
    if (!props) return fallback;
    PROPVARIANT var;
    PropVariantInit(&var);
    DWORD val = fallback;
    if (SUCCEEDED(props->GetValue(key, &var))) {
        if (var.vt == VT_UI4) {
            val = var.ulVal;
        } else if (var.vt == VT_I4) {
            val = (DWORD)var.lVal;
        }
    }
    PropVariantClear(&var);
    return val;
}

static bool IsKnownBtContainer(const GUID& containerId,
                                 const std::vector<GUID>& knownBtContainers) {
    if (IsNullGuid(containerId)) return false;
    for (const auto& g : knownBtContainers) {
        if (AreGuidsEqual(containerId, g)) return true;
    }
    return false;
}

static bool InspectAudioDevice(IMMDevice* pDevice,
                               const std::vector<GUID>& knownBtContainers,
                               AudioEndpointInfo& out) {
    if (!pDevice) return false;

    LPWSTR rawId = nullptr;
    if (FAILED(pDevice->GetId(&rawId)) || !rawId) {
        return false;
    }
    out.id = rawId;
    CoTaskMemFree(rawId);

    if (FAILED(pDevice->GetState(&out.state))) {
        return false;
    }

    IMMEndpoint* pEndpoint = nullptr;
    if (SUCCEEDED(pDevice->QueryInterface(__uuidof(IMMEndpoint), (void**)&pEndpoint)) && pEndpoint) {
        pEndpoint->GetDataFlow(&out.dataFlow);
        pEndpoint->Release();
    }

    IPropertyStore* pProps = nullptr;
    if (SUCCEEDED(pDevice->OpenPropertyStore(STGM_READ, &pProps)) && pProps) {
        out.friendlyName = ReadPropString(pProps, kPkeyDeviceFriendlyName);
        out.interfaceName = ReadPropString(pProps, kPkeyDeviceInterfaceFriendlyName);
        out.enumeratorName = ReadPropString(pProps, kPkeyDeviceEnumeratorName);
        out.containerId = ReadPropGuid(pProps, kPkeyDeviceContainerId);
        out.formFactor = (EndpointFormFactor)ReadPropUInt32(
            pProps, kPkeyAudioEndpointFormFactor, UnknownFormFactor);
        pProps->Release();
    }

    std::wstring enumLower = ToLower(out.enumeratorName);
    std::wstring friendlyLower = ToLower(out.friendlyName);

    out.isBluetooth =
        (enumLower.rfind(L"bth", 0) == 0) ||
        IsKnownBtContainer(out.containerId, knownBtContainers);

    out.isHandsFree =
        (enumLower == L"bthhfenum") ||
        (friendlyLower.find(L"hands-free") != std::wstring::npos) ||
        (friendlyLower.find(L"ag audio") != std::wstring::npos) ||
        (out.formFactor == Headset);

    return true;
}

static std::vector<AudioEndpointInfo> EnumerateAudioEndpoints(
    IMMDeviceEnumerator* pEnumerator,
    EDataFlow flow,
    DWORD stateMask,
    const std::vector<GUID>& knownBtContainers) {
    std::vector<AudioEndpointInfo> result;
    if (!pEnumerator) return result;

    IMMDeviceCollection* pCollection = nullptr;
    if (FAILED(pEnumerator->EnumAudioEndpoints(flow, stateMask, &pCollection)) || !pCollection) {
        return result;
    }

    UINT count = 0;
    pCollection->GetCount(&count);
    result.reserve(count);
    for (UINT i = 0; i < count; ++i) {
        IMMDevice* pDevice = nullptr;
        if (SUCCEEDED(pCollection->Item(i, &pDevice)) && pDevice) {
            AudioEndpointInfo info;
            if (InspectAudioDevice(pDevice, knownBtContainers, info)) {
                info.dataFlow = flow;
                result.push_back(std::move(info));
            }
            pDevice->Release();
        }
    }

    pCollection->Release();
    return result;
}

static bool GetAudioEndpointById(IMMDeviceEnumerator* pEnumerator,
                                 const std::wstring& deviceId,
                                 const std::vector<GUID>& knownBtContainers,
                                 AudioEndpointInfo& out) {
    if (!pEnumerator || deviceId.empty()) return false;
    IMMDevice* pDevice = nullptr;
    if (FAILED(pEnumerator->GetDevice(deviceId.c_str(), &pDevice)) || !pDevice) {
        return false;
    }
    bool ok = InspectAudioDevice(pDevice, knownBtContainers, out);
    pDevice->Release();
    return ok;
}

static bool GetDefaultAudioEndpointInfo(IMMDeviceEnumerator* pEnumerator,
                                        EDataFlow flow,
                                        const std::vector<GUID>& knownBtContainers,
                                        AudioEndpointInfo& out) {
    if (!pEnumerator) return false;
    IMMDevice* pDevice = nullptr;
    if (FAILED(pEnumerator->GetDefaultAudioEndpoint(flow, eConsole, &pDevice)) || !pDevice) {
        return false;
    }
    bool ok = InspectAudioDevice(pDevice, knownBtContainers, out);
    if (ok) out.dataFlow = flow;
    pDevice->Release();
    return ok;
}

static bool SetDefaultAudioDevice(const std::wstring& deviceId) {
    if (deviceId.empty()) return false;

    HRESULT hr = E_FAIL;
    IPolicyConfig* pPolicyConfig = nullptr;
    hr = CoCreateInstance(kClsidPolicyConfigClient, nullptr, CLSCTX_ALL,
                          kIidPolicyConfig, (void**)&pPolicyConfig);
    if (SUCCEEDED(hr) && pPolicyConfig) {
        hr = pPolicyConfig->SetDefaultEndpoint(deviceId.c_str(), eConsole);
        if (SUCCEEDED(hr)) {
            pPolicyConfig->SetDefaultEndpoint(deviceId.c_str(), eMultimedia);
            pPolicyConfig->SetDefaultEndpoint(deviceId.c_str(), eCommunications);
        }
        pPolicyConfig->Release();
        return SUCCEEDED(hr);
    }

    IPolicyConfigVista* pPolicyVista = nullptr;
    hr = CoCreateInstance(kClsidPolicyConfigClient, nullptr, CLSCTX_ALL,
                          kIidPolicyConfigVista, (void**)&pPolicyVista);
    if (SUCCEEDED(hr) && pPolicyVista) {
        hr = pPolicyVista->SetDefaultEndpoint(deviceId.c_str(), eConsole);
        if (SUCCEEDED(hr)) {
            pPolicyVista->SetDefaultEndpoint(deviceId.c_str(), eMultimedia);
            pPolicyVista->SetDefaultEndpoint(deviceId.c_str(), eCommunications);
        }
        pPolicyVista->Release();
        return SUCCEEDED(hr);
    }

    Wh_Log(L"Failed to create PolicyConfig COM client: 0x%08X", (unsigned int)hr);
    return false;
}

static std::wstring GetBestEndpointDisplayName(const AudioEndpointInfo& ep,
                                               const std::wstring& btNameHint = L"") {
    if (!btNameHint.empty()) return btNameHint;
    if (!ep.friendlyName.empty()) return ep.friendlyName;
    if (!ep.interfaceName.empty()) return ep.interfaceName;
    return L"Audio device";
}

// Checks for a real active render session. System sounds are excluded because
// they don't expose a process id and must never trigger auto-pause.
static bool IsAnyUserRenderSessionActive(IMMDeviceEnumerator* pEnumerator) {
    if (!pEnumerator) return false;

    IMMDevice* device = nullptr;
    if (FAILED(pEnumerator->GetDefaultAudioEndpoint(eRender, eConsole, &device)) ||
        !device) {
        return false;
    }

    IAudioSessionManager2* manager = nullptr;
    bool active = false;
    if (SUCCEEDED(device->Activate(__uuidof(IAudioSessionManager2), CLSCTX_ALL,
                                   nullptr, reinterpret_cast<void**>(&manager))) &&
        manager) {
        IAudioSessionEnumerator* sessions = nullptr;
        if (SUCCEEDED(manager->GetSessionEnumerator(&sessions)) && sessions) {
            int count = 0;
            sessions->GetCount(&count);
            for (int i = 0; i < count && !active; ++i) {
                IAudioSessionControl* control = nullptr;
                if (SUCCEEDED(sessions->GetSession(i, &control)) && control) {
                    IAudioSessionControl2* control2 = nullptr;
                    AudioSessionState state = AudioSessionStateInactive;
                    DWORD processId = 0;
                    if (SUCCEEDED(control->GetState(&state)) &&
                        state == AudioSessionStateActive &&
                        SUCCEEDED(control->QueryInterface(
                            __uuidof(IAudioSessionControl2),
                            reinterpret_cast<void**>(&control2))) &&
                        control2 && SUCCEEDED(control2->GetProcessId(&processId)) &&
                        processId != 0) {
                        active = true;
                    }
                    if (control2) control2->Release();
                    control->Release();
                }
            }
            sessions->Release();
        }
        manager->Release();
    }
    device->Release();
    return active;
}

// Pauses all active playing media sessions via WinRT SMTC. For players without
// SMTC, use one non-toggle pause command only when a user audio session exists.
static bool PauseActiveAudioSessions(IMMDeviceEnumerator* pEnumerator) {
    bool pausedAny = false;

    try {
        auto manager = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
        if (manager) {
            auto sessions = manager.GetSessions();
            for (uint32_t i = 0; i < sessions.Size(); ++i) {
                auto session = sessions.GetAt(i);
                auto info = session.GetPlaybackInfo();
                if (info && info.PlaybackStatus() ==
                                GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing) {
                    if (session.TryPauseAsync().get()) {
                        pausedAny = true;
                    }
                }
            }
        }
    } catch (const winrt::hresult_error& ex) {
        Wh_Log(L"SMTC pause check exception: 0x%08X", (unsigned int)ex.code());
    } catch (...) {
    }

    if (pausedAny) {
        Wh_Log(L"Paused playing media session(s) via SMTC.");
        return true;
    }

    // Fallback for players without SMTC integration. Never infer playback from
    // a peak meter, which also sees system sounds.
    if (IsAnyUserRenderSessionActive(pEnumerator)) {
        HWND fg = GetForegroundWindow();
        if (fg) {
            DWORD_PTR result = 0;
            if (SendMessageTimeoutW(
                    fg, WM_APPCOMMAND, reinterpret_cast<WPARAM>(fg),
                    MAKELPARAM(0, APPCOMMAND_MEDIA_PAUSE), SMTO_ABORTIFHUNG,
                    200, &result)) {
                Wh_Log(L"Active user audio session detected; sent one media pause command.");
                return true;
            }
        }
    }

    return false;
}
// ===== END 03_audio_core.hpp =====

// ===== BEGIN 05_bt_audio_engine.hpp =====
// ============================================================================
// Module 05 — FUNCIONES: eventos Bluetooth y precedencia de cambios
// ============================================================================

struct PendingAudioEvent {
    enum class Kind { StateChanged, DefaultChanged };
    Kind kind = Kind::StateChanged;
    std::wstring endpointId;
    DWORD newState = 0;
    EDataFlow dataFlow = eRender;
    ULONGLONG tick = 0;
};

struct BtDeviceRecord {
    std::wstring name;
    GUID containerId{};
    bool connected = false;
};

struct PendingBtEvent {
    std::wstring name;
    GUID containerId{};
    bool connected = false;
    ULONGLONG tick = 0;
};

static SRWLOCK g_eventsLock = SRWLOCK_INIT;
static std::deque<PendingAudioEvent> g_pendingAudioEvents;
static std::deque<PendingBtEvent> g_pendingBtEvents;
static std::unordered_map<std::wstring, BtDeviceRecord> g_btDevicesById;

static constexpr size_t kMaxPendingEvents = 512;

class ExclusiveEventsLock {
   public:
    ExclusiveEventsLock() { AcquireSRWLockExclusive(&g_eventsLock); }
    ~ExclusiveEventsLock() { ReleaseSRWLockExclusive(&g_eventsLock); }
    ExclusiveEventsLock(const ExclusiveEventsLock&) = delete;
    ExclusiveEventsLock& operator=(const ExclusiveEventsLock&) = delete;
};

static void QueueAudioEvent(PendingAudioEvent event) {
    {
        ExclusiveEventsLock lock;
        if (!g_pendingAudioEvents.empty()) {
            const auto& previous = g_pendingAudioEvents.back();
            if (previous.kind == event.kind &&
                previous.endpointId == event.endpointId &&
                previous.newState == event.newState &&
                previous.dataFlow == event.dataFlow) {
                return;
            }
        }
        if (g_pendingAudioEvents.size() >= kMaxPendingEvents) {
            g_pendingAudioEvents.pop_front();
        }
        g_pendingAudioEvents.push_back(std::move(event));
    }
    if (g_hWakeEvent) SetEvent(g_hWakeEvent);
}

static void QueueBtEvent(PendingBtEvent event) {
    {
        ExclusiveEventsLock lock;
        if (!g_pendingBtEvents.empty()) {
            const auto& previous = g_pendingBtEvents.back();
            if (previous.connected == event.connected &&
                previous.name == event.name &&
                ((IsNullGuid(previous.containerId) && IsNullGuid(event.containerId)) ||
                 AreGuidsEqual(previous.containerId, event.containerId))) {
                return;
            }
        }
        if (g_pendingBtEvents.size() >= kMaxPendingEvents) {
            g_pendingBtEvents.pop_front();
        }
        g_pendingBtEvents.push_back(std::move(event));
    }
    if (g_hWakeEvent) SetEvent(g_hWakeEvent);
}

[[clang::no_destroy]] static DeviceWatcher g_classicWatcher{nullptr};
[[clang::no_destroy]] static DeviceWatcher g_leWatcher{nullptr};

class AudioNotificationClient final : public IMMNotificationClient {
   public:
    AudioNotificationClient() = default;

    ULONG STDMETHODCALLTYPE AddRef() override {
        return InterlockedIncrement(&m_refCount);
    }

    ULONG STDMETHODCALLTYPE Release() override {
        ULONG ref = InterlockedDecrement(&m_refCount);
        if (ref == 0) delete this;
        return ref;
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject) override {
        if (!ppvObject) return E_POINTER;
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IMMNotificationClient)) {
            *ppvObject = static_cast<IMMNotificationClient*>(this);
            AddRef();
            return S_OK;
        }
        *ppvObject = nullptr;
        return E_NOINTERFACE;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR pwstrDeviceId, DWORD dwNewState) override {
        if (pwstrDeviceId && *pwstrDeviceId) {
            QueueAudioEvent({
                PendingAudioEvent::Kind::StateChanged,
                pwstrDeviceId, dwNewState, eRender, GetTickCount64()});
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR pwstrDeviceId) override {
        if (pwstrDeviceId && *pwstrDeviceId) {
            QueueAudioEvent({
                PendingAudioEvent::Kind::StateChanged,
                pwstrDeviceId, DEVICE_STATE_ACTIVE, eRender, GetTickCount64()});
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR pwstrDeviceId) override {
        if (pwstrDeviceId && *pwstrDeviceId) {
            QueueAudioEvent({
                PendingAudioEvent::Kind::StateChanged,
                pwstrDeviceId, DEVICE_STATE_NOTPRESENT, eRender, GetTickCount64()});
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow,
                                                     ERole role,
                                                     LPCWSTR pwstrDefaultDeviceId) override {
        if (role == eConsole) {
            QueueAudioEvent({
                PendingAudioEvent::Kind::DefaultChanged,
                pwstrDefaultDeviceId ? pwstrDefaultDeviceId : L"",
                0, flow, GetTickCount64()});
        }
        return S_OK;
    }

    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override {
        return S_OK;
    }

   private:
    ~AudioNotificationClient() = default;
    volatile LONG m_refCount = 1;
};

static GUID ReadWinrtContainerId(
    winrt::Windows::Foundation::Collections::IMapView<
        winrt::hstring,
        winrt::Windows::Foundation::IInspectable> const& props) {
    GUID g{};
    try {
        auto val = props.TryLookup(L"System.Devices.Aep.ContainerId");
        if (val) {
            winrt::guid wg = winrt::unbox_value<winrt::guid>(val);
            memcpy(&g, &wg, sizeof(GUID));
        }
    } catch (...) {
    }
    return g;
}

static bool ReadWinrtBool(
    winrt::Windows::Foundation::Collections::IMapView<
        winrt::hstring,
        winrt::Windows::Foundation::IInspectable> const& props,
    winrt::hstring const& key,
    bool fallback = false) {
    try {
        auto val = props.TryLookup(key);
        if (val) return winrt::unbox_value<bool>(val);
    } catch (...) {
    }
    return fallback;
}

static DeviceWatcher StartBtWatcher(winrt::hstring const& selector) {
    try {
        auto watcher = DeviceInformation::CreateWatcher(
            selector,
            std::vector<winrt::hstring>{
                L"System.Devices.Aep.IsConnected",
                L"System.Devices.Aep.ContainerId"},
            DeviceInformationKind::AssociationEndpoint);

        watcher.Added([](DeviceWatcher const&, DeviceInformation const& info) {
            try {
                std::wstring id = info.Id().c_str();
                std::wstring name = info.Name().c_str();
                GUID containerId = ReadWinrtContainerId(info.Properties());
                bool isConn = ReadWinrtBool(info.Properties(), L"System.Devices.Aep.IsConnected", false);

                {
                    ExclusiveEventsLock lock;
                    auto& rec = g_btDevicesById[id];
                    if (!name.empty()) rec.name = name;
                    if (!IsNullGuid(containerId)) rec.containerId = containerId;
                    rec.connected = isConn;
                }

                // Added can race with the initial baseline enumeration. Queue
                // connected devices here; the normal container deduplication
                // will discard duplicates while preserving genuinely new ones.
                if (isConn) {
                    QueueBtEvent({name, containerId, true, GetTickCount64()});
                }
            } catch (...) {
            }
        });

        watcher.Updated([](DeviceWatcher const&, DeviceInformationUpdate const& update) {
            try {
                std::wstring id = update.Id().c_str();
                auto props = update.Properties();
                auto connVal = props.TryLookup(L"System.Devices.Aep.IsConnected");
                GUID updatedContainer = ReadWinrtContainerId(props);

                PendingBtEvent pending;
                bool shouldQueue = false;
                {
                    ExclusiveEventsLock lock;
                    auto& rec = g_btDevicesById[id];
                    if (!IsNullGuid(updatedContainer)) rec.containerId = updatedContainer;
                    if (connVal) {
                        bool isConn = winrt::unbox_value<bool>(connVal);
                        bool changed = (rec.connected != isConn);
                        rec.connected = isConn;
                        if (changed) {
                            pending = {rec.name, rec.containerId, isConn, GetTickCount64()};
                            shouldQueue = true;
                        }
                    }
                }
                if (shouldQueue) QueueBtEvent(pending);
            } catch (...) {
            }
        });

        watcher.Removed([](DeviceWatcher const&, DeviceInformationUpdate const& update) {
            try {
                std::wstring id = update.Id().c_str();
                PendingBtEvent pending;
                bool shouldQueue = false;
                {
                    ExclusiveEventsLock lock;
                    auto it = g_btDevicesById.find(id);
                    if (it != g_btDevicesById.end()) {
                        if (it->second.connected) {
                            pending = {it->second.name, it->second.containerId,
                                       false, GetTickCount64()};
                            shouldQueue = true;
                        }
                        g_btDevicesById.erase(it);
                    }
                }
                if (shouldQueue) QueueBtEvent(pending);
            } catch (...) {
            }
        });

        watcher.Start();
        return watcher;
    } catch (const winrt::hresult_error& ex) {
        Wh_Log(L"Exception starting BT watcher: 0x%08X (%s)",
               (unsigned int)ex.code(), ex.message().c_str());
        return nullptr;
    }
}

static void StartBtWatchers() {
    if (!g_classicWatcher) {
        g_classicWatcher = StartBtWatcher(BluetoothDevice::GetDeviceSelectorFromPairingState(true));
    }
    if (!g_leWatcher) {
        g_leWatcher = StartBtWatcher(BluetoothLEDevice::GetDeviceSelectorFromPairingState(true));
    }
}

static void StopBtWatchers() {
    auto stopOne = [](DeviceWatcher& w) {
        if (!w) return;
        try {
            auto status = w.Status();
            if (status == DeviceWatcherStatus::Started ||
                status == DeviceWatcherStatus::EnumerationCompleted) {
                w.Stop();
            }
        } catch (...) {
        }
        w = nullptr;
    };
    stopOne(g_classicWatcher);
    stopOne(g_leWatcher);
}

static std::vector<GUID> GetKnownBtContainersSnapshot(
    std::unordered_map<std::wstring, std::wstring>* outContainerNames = nullptr) {
    std::vector<GUID> containers;
    AcquireSRWLockShared(&g_eventsLock);
    containers.reserve(g_btDevicesById.size());
    for (const auto& [id, rec] : g_btDevicesById) {
        if (!IsNullGuid(rec.containerId)) {
            if (!IsKnownBtContainer(rec.containerId, containers)) {
                containers.push_back(rec.containerId);
            }
            if (outContainerNames && !rec.name.empty()) {
                (*outContainerNames)[GuidToString(rec.containerId)] = rec.name;
            }
        }
    }
    ReleaseSRWLockShared(&g_eventsLock);
    return containers;
}

static size_t CountConnectedBluetoothDevices() {
    std::unordered_set<std::wstring> identities;
    AcquireSRWLockShared(&g_eventsLock);
    identities.reserve(g_btDevicesById.size());
    for (const auto& [id, record] : g_btDevicesById) {
        if (!record.connected) continue;
        identities.insert(IsNullGuid(record.containerId)
                              ? L"id:" + id
                              : L"container:" + GuidToString(record.containerId));
    }
    ReleaseSRWLockShared(&g_eventsLock);
    return identities.size();
}

static bool IsKnownConnectedBluetoothContainer(const GUID& containerId) {
    if (IsNullGuid(containerId)) return false;
    AcquireSRWLockShared(&g_eventsLock);
    for (const auto& [id, record] : g_btDevicesById) {
        if (record.connected && AreGuidsEqual(record.containerId, containerId)) {
            ReleaseSRWLockShared(&g_eventsLock);
            return true;
        }
    }
    ReleaseSRWLockShared(&g_eventsLock);
    return false;
}

static void SeedConnectedBtDevicesBaseline() {
    try {
        auto seedSelector = [](winrt::hstring const& selector) {
            auto devices = DeviceInformation::FindAllAsync(
                               selector,
                               std::vector<winrt::hstring>{
                                   L"System.Devices.Aep.IsConnected",
                                   L"System.Devices.Aep.ContainerId"})
                               .get();
            AcquireSRWLockExclusive(&g_eventsLock);
            for (uint32_t i = 0; i < devices.Size(); ++i) {
                auto dev = devices.GetAt(i);
                std::wstring id = dev.Id().c_str();
                std::wstring name = dev.Name().c_str();
                GUID containerId = ReadWinrtContainerId(dev.Properties());
                auto& rec = g_btDevicesById[id];
                if (!name.empty()) rec.name = name;
                if (!IsNullGuid(containerId)) rec.containerId = containerId;
                rec.connected = true;
            }
            ReleaseSRWLockExclusive(&g_eventsLock);
        };

        seedSelector(BluetoothDevice::GetDeviceSelectorFromConnectionStatus(
            BluetoothConnectionStatus::Connected));
        seedSelector(BluetoothLEDevice::GetDeviceSelectorFromConnectionStatus(
            BluetoothConnectionStatus::Connected));
    } catch (...) {
    }
}

static void ResetBluetoothEventState() {
    ExclusiveEventsLock lock;
    g_pendingAudioEvents.clear();
    g_pendingBtEvents.clear();
    g_btDevicesById.clear();
}

struct FlowState {
    EDataFlow flow = eRender;
    PCWSTR persistedKey = L"lastNonBtOutputId";
    AudioEndpointInfo currentDefault;
    std::vector<AudioEndpointInfo> history;
    AudioEndpointInfo lastNonBt;
    std::wstring selfSwitchedId;
    ULONGLONG selfSwitchedTick = 0;
    GUID recentlyLostBtContainer{};
    std::wstring recentlyLostBtEndpointId;
    ULONGLONG recentlyLostBtTick = 0;
    GUID protectAgainstBtContainer{};
    ULONGLONG protectUntilTick = 0;
};

static void PersistLastNonBtId(const FlowState& fs) {
    if (!fs.lastNonBt.id.empty()) {
        Wh_SetStringValue(fs.persistedKey, fs.lastNonBt.id.c_str());
    }
}

static void PushToHistory(FlowState& fs, const AudioEndpointInfo& ep) {
    if (ep.id.empty()) return;
    const size_t historyLimit = GetMaxManagedDevicesSetting();
    fs.history.erase(
        std::remove_if(fs.history.begin(), fs.history.end(),
                       [&](const AudioEndpointInfo& item) { return item.id == ep.id; }),
        fs.history.end());
    fs.history.push_back(ep);
    while (fs.history.size() > historyLimit) {
        fs.history.erase(fs.history.begin());
    }
}

static bool EndpointMatchesDisconnectedBt(const AudioEndpointInfo& ep,
                                          const std::wstring& disconnectedEndpointId,
                                          const GUID& disconnectedContainerId) {
    if (!disconnectedEndpointId.empty() && ep.id == disconnectedEndpointId) return true;
    if (!IsNullGuid(disconnectedContainerId) && !IsNullGuid(ep.containerId) &&
        AreGuidsEqual(ep.containerId, disconnectedContainerId)) {
        return true;
    }
    return false;
}

static void RemoveFromHistory(FlowState& fs,
                              const std::wstring& endpointId,
                              const GUID& containerId) {
    fs.history.erase(
        std::remove_if(fs.history.begin(), fs.history.end(),
                       [&](const AudioEndpointInfo& item) {
                           return EndpointMatchesDisconnectedBt(item, endpointId, containerId);
                       }),
        fs.history.end());
}

static bool PerformFlowSwitch(FlowState& fs, const AudioEndpointInfo& target) {
    if (target.id.empty()) return false;
    fs.selfSwitchedId = target.id;
    fs.selfSwitchedTick = GetTickCount64();

    if (!SetDefaultAudioDevice(target.id)) return false;

    if (!fs.currentDefault.id.empty() && fs.currentDefault.id != target.id &&
        fs.currentDefault.state == DEVICE_STATE_ACTIVE) {
        PushToHistory(fs, fs.currentDefault);
    }

    fs.currentDefault = target;
    fs.currentDefault.state = DEVICE_STATE_ACTIVE;
    if (!target.isBluetooth) {
        fs.lastNonBt = fs.currentDefault;
        PersistLastNonBtId(fs);
    }
    return true;
}

static void InitFlowState(FlowState& fs,
                          IMMDeviceEnumerator* pEnumerator,
                          const std::vector<GUID>& knownBtContainers) {
    AudioEndpointInfo cur;
    if (GetDefaultAudioEndpointInfo(pEnumerator, fs.flow, knownBtContainers, cur)) {
        fs.currentDefault = cur;
        if (!cur.isBluetooth) {
            fs.lastNonBt = cur;
            PersistLastNonBtId(fs);
            return;
        }
    }

    std::wstring savedId = ReadStoredStringValue(fs.persistedKey);
    if (!savedId.empty()) {
        AudioEndpointInfo savedInfo;
        if (GetAudioEndpointById(pEnumerator, savedId, knownBtContainers, savedInfo) &&
            savedInfo.state == DEVICE_STATE_ACTIVE && !savedInfo.isBluetooth) {
            fs.lastNonBt = savedInfo;
            PushToHistory(fs, savedInfo);
            return;
        }
    }

    auto active = EnumerateAudioEndpoints(pEnumerator, fs.flow, DEVICE_STATE_ACTIVE, knownBtContainers);
    for (const auto& ep : active) {
        if (!ep.isBluetooth) {
            fs.lastNonBt = ep;
            PushToHistory(fs, ep);
            break;
        }
    }
}

static bool PickBestBtEndpoint(const std::vector<AudioEndpointInfo>& activeEndpoints,
                               const GUID& targetContainerId,
                               const std::wstring& targetBtName,
                               AudioEndpointInfo& out) {
    const AudioEndpointInfo* firstMatch = nullptr;
    const AudioEndpointInfo* preferredMatch = nullptr;

    auto consider = [&](const AudioEndpointInfo& ep) {
        if (!firstMatch) firstMatch = &ep;
        if (!ep.isHandsFree && !preferredMatch) preferredMatch = &ep;
    };

    for (const auto& ep : activeEndpoints) {
        if (!ep.isBluetooth || IsNullGuid(targetContainerId) ||
            !SameContainerId(ep.containerId, targetContainerId)) {
            continue;
        }
        consider(ep);
    }

    if (!firstMatch && !targetBtName.empty()) {
        DeviceFilterRule rule = BuildFilterRule(targetBtName, true);
        for (const auto& ep : activeEndpoints) {
            if (ep.isBluetooth &&
                MatchesAnyRule({ep.interfaceName, ep.friendlyName}, rule)) {
                consider(ep);
            }
        }
    }

    if (!firstMatch) return false;
    out = *(preferredMatch ? preferredMatch : firstMatch);
    return true;
}

static bool HasAnyEndpointForContainerInAllStates(IMMDeviceEnumerator* pEnumerator,
                                                  const GUID& containerId,
                                                  const std::vector<GUID>& knownBtContainers) {
    if (IsNullGuid(containerId)) return false;
    for (EDataFlow flow : {eRender, eCapture}) {
        auto all = EnumerateAudioEndpoints(pEnumerator, flow, DEVICE_STATEMASK_ALL, knownBtContainers);
        for (const auto& ep : all) {
            if (!IsNullGuid(ep.containerId) && AreGuidsEqual(ep.containerId, containerId)) {
                return true;
            }
        }
    }
    return false;
}

static bool HasActiveSiblingEndpoint(IMMDeviceEnumerator* pEnumerator,
                                     const std::wstring& disconnectedEndpointId,
                                     const GUID& disconnectedContainerId,
                                     const std::vector<GUID>& knownBtContainers) {
    if (!pEnumerator) return false;

    GUID containerId = disconnectedContainerId;
    EDataFlow flow = eRender;
    bool hasFlow = false;
    AudioEndpointInfo disconnectedInfo;
    if (!disconnectedEndpointId.empty() &&
        GetAudioEndpointById(pEnumerator, disconnectedEndpointId, knownBtContainers,
                             disconnectedInfo)) {
        if (IsNullGuid(containerId)) containerId = disconnectedInfo.containerId;
        flow = disconnectedInfo.dataFlow;
        hasFlow = true;
    }
    if (IsNullGuid(containerId)) return false;

    const EDataFlow flows[] = {eRender, eCapture};
    for (EDataFlow candidateFlow : flows) {
        if (hasFlow && candidateFlow != flow) continue;
        auto active = EnumerateAudioEndpoints(
            pEnumerator, candidateFlow, DEVICE_STATE_ACTIVE, knownBtContainers);
        for (const auto& ep : active) {
            if (ep.id == disconnectedEndpointId || !ep.isBluetooth) continue;
            if (!IsNullGuid(ep.containerId) &&
                AreGuidsEqual(ep.containerId, containerId)) {
                return true;
            }
        }
    }
    return false;
}

static bool SelectDisconnectTarget(const FlowState& fs,
                                   const std::vector<AudioEndpointInfo>& activeEndpoints,
                                   const std::wstring& excludeId,
                                   const GUID& excludeContainer,
                                   AudioEndpointInfo& out) {
    auto findActiveById = [&](const std::wstring& id, AudioEndpointInfo& found) -> bool {
        if (id.empty()) return false;
        for (const auto& ep : activeEndpoints) {
            if (ep.id == id && !EndpointMatchesDisconnectedBt(ep, excludeId, excludeContainer)) {
                found = ep;
                return true;
            }
        }
        return false;
    };

    for (auto it = fs.history.rbegin(); it != fs.history.rend(); ++it) {
        if (findActiveById(it->id, out)) return true;
    }

    if (findActiveById(fs.lastNonBt.id, out)) return true;

    for (const auto& ep : activeEndpoints) {
        if (!ep.isBluetooth && !EndpointMatchesDisconnectedBt(ep, excludeId, excludeContainer)) {
            out = ep;
            return true;
        }
    }

    return false;
}

static void ShowLanguageDetectionNotice(const Settings& cfg) {
    if (!cfg.showNotification || !IsLanguageDetectionNoticePending()) return;
    LocalizedMessages localized = LocalizedMessages::For(cfg.messageLanguage);
    if (PopupUI::Show(localized.languageDetected, L"", cfg.notificationDurationMs,
                      PopupTone::Neutral)) {
        MarkLanguageDetectionNoticeShown();
    }
}

enum class BluetoothConnectionResult {
    Ignored,
    Succeeded,
    Failed,
};

static BluetoothConnectionResult HandleBluetoothConnection(IMMDeviceEnumerator* pEnumerator,
                                      FlowState& outputFlow,
                                      FlowState& inputFlow,
                                      const GUID& containerId,
                                      const std::wstring& btNameHint,
                                      const Settings& cfg) {
    std::vector<GUID> knownContainers = GetKnownBtContainersSnapshot();
    if (!IsNullGuid(containerId) && !IsKnownBtContainer(containerId, knownContainers)) {
        knownContainers.push_back(containerId);
    }

    bool hasKnownAudioProfile = HasAnyEndpointForContainerInAllStates(
        pEnumerator, containerId, knownContainers);

    DWORD waitLimitMs = hasKnownAudioProfile ? 3600 : 600;
    DWORD elapsed = 0;
    AudioEndpointInfo btOut, btIn;
    bool hasOut = false, hasIn = false;

    while (true) {
        if (WaitForSingleObject(g_hStopEvent, 0) == WAIT_OBJECT_0) {
            return BluetoothConnectionResult::Ignored;
        }

        auto activeOut = EnumerateAudioEndpoints(pEnumerator, eRender, DEVICE_STATE_ACTIVE, knownContainers);
        auto activeIn = EnumerateAudioEndpoints(pEnumerator, eCapture, DEVICE_STATE_ACTIVE, knownContainers);

        hasOut = PickBestBtEndpoint(activeOut, containerId, btNameHint, btOut);
        hasIn = PickBestBtEndpoint(activeIn, containerId, btNameHint, btIn);

        bool desiredReady = IsSwitchModeSatisfied(cfg.switchMode, hasOut, hasIn);

        if (desiredReady || elapsed >= waitLimitMs) break;

        if (WaitForSingleObject(g_hStopEvent, 200) == WAIT_OBJECT_0) {
            return BluetoothConnectionResult::Ignored;
        }
        elapsed += 200;
    }

    // Bluetooth events also cover non-audio devices. They are valid events,
    // but not audio-switch candidates and must not produce an error popup.
    bool hasDesiredAudioProfile = IsSwitchModeSatisfied(cfg.switchMode, hasOut, hasIn);

    if (!hasDesiredAudioProfile) {
        Wh_Log(L"Ignoring Bluetooth connection without an active audio profile: %s",
               btNameHint.c_str());
        return BluetoothConnectionResult::Ignored;
    }

    if (cfg.connectionDelayMs > 0) {
        if (WaitForSingleObject(g_hStopEvent, (DWORD)cfg.connectionDelayMs) == WAIT_OBJECT_0) {
            return BluetoothConnectionResult::Ignored;
        }
        auto activeOut = EnumerateAudioEndpoints(pEnumerator, eRender, DEVICE_STATE_ACTIVE, knownContainers);
        auto activeIn = EnumerateAudioEndpoints(pEnumerator, eCapture, DEVICE_STATE_ACTIVE, knownContainers);
        hasOut = PickBestBtEndpoint(activeOut, containerId, btNameHint, btOut);
        hasIn = PickBestBtEndpoint(activeIn, containerId, btNameHint, btIn);

        hasDesiredAudioProfile = IsSwitchModeSatisfied(cfg.switchMode, hasOut, hasIn);
        if (!hasDesiredAudioProfile) {
            return BluetoothConnectionResult::Ignored;
        }
    }

    std::wstring resolvedName = btNameHint;
    if (resolvedName.empty()) {
        resolvedName = hasOut ? GetBestEndpointDisplayName(btOut) : GetBestEndpointDisplayName(btIn);
    }

    if (!ShouldBluetoothDeviceSwitch(resolvedName, cfg)) {
        Wh_Log(L"Skipping Bluetooth device \"%s\" due to filter rules.", resolvedName.c_str());
        return BluetoothConnectionResult::Ignored;
    }

    bool switchedOut = false, switchedIn = false;
    bool outputReady = false, inputReady = false;

    auto ensurePreBtSaved = [&](FlowState& fs, const AudioEndpointInfo& btTarget) {
        if (!fs.currentDefault.id.empty() &&
            !EndpointMatchesDisconnectedBt(fs.currentDefault, btTarget.id, btTarget.containerId)) {
            PushToHistory(fs, fs.currentDefault);
            if (!fs.currentDefault.isBluetooth) {
                fs.lastNonBt = fs.currentDefault;
                PersistLastNonBtId(fs);
            }
        }
    };

    if (cfg.switchMode == SwitchMode::Both || cfg.switchMode == SwitchMode::OutputOnly) {
        if (hasOut) {
            ensurePreBtSaved(outputFlow, btOut);
            if (outputFlow.currentDefault.id == btOut.id) {
                outputReady = true;
            } else if (PerformFlowSwitch(outputFlow, btOut)) {
                switchedOut = true;
                outputReady = true;
            }
        }
    }

    if (cfg.switchMode == SwitchMode::Both || cfg.switchMode == SwitchMode::InputOnly) {
        if (hasIn) {
            ensurePreBtSaved(inputFlow, btIn);
            if (inputFlow.currentDefault.id == btIn.id) {
                inputReady = true;
            } else if (PerformFlowSwitch(inputFlow, btIn)) {
                switchedIn = true;
                inputReady = true;
            }
        }
    }

    bool switchSucceeded = IsSwitchModeSatisfied(cfg.switchMode, outputReady, inputReady);

    // A partial switch is not a successful connection. Do not emit a green
    // connection notification when one half of "both" failed.
    if (!switchSucceeded) {
        return BluetoothConnectionResult::Failed;
    }

    ULONGLONG now = GetTickCount64();
    if (cfg.switchMode == SwitchMode::OutputOnly && !IsNullGuid(containerId)) {
        inputFlow.protectAgainstBtContainer = containerId;
        inputFlow.protectUntilTick = now + 5000;
        if (!inputFlow.currentDefault.id.empty() &&
            AreGuidsEqual(inputFlow.currentDefault.containerId, containerId)) {
            auto activeIn = EnumerateAudioEndpoints(pEnumerator, eCapture, DEVICE_STATE_ACTIVE, knownContainers);
            AudioEndpointInfo restoreIn;
            if (SelectDisconnectTarget(inputFlow, activeIn,
                                       inputFlow.currentDefault.id, containerId, restoreIn)) {
                PerformFlowSwitch(inputFlow, restoreIn);
            }
        }
    } else if (cfg.switchMode == SwitchMode::InputOnly && !IsNullGuid(containerId)) {
        outputFlow.protectAgainstBtContainer = containerId;
        outputFlow.protectUntilTick = now + 5000;
        if (!outputFlow.currentDefault.id.empty() &&
            AreGuidsEqual(outputFlow.currentDefault.containerId, containerId)) {
            auto activeOut = EnumerateAudioEndpoints(pEnumerator, eRender, DEVICE_STATE_ACTIVE, knownContainers);
            AudioEndpointInfo restoreOut;
            if (SelectDisconnectTarget(outputFlow, activeOut,
                                       outputFlow.currentDefault.id, containerId, restoreOut)) {
                PerformFlowSwitch(outputFlow, restoreOut);
            }
        }
    }

    bool connectionRecognized = hasOut || hasIn;
    if (cfg.showNotification && connectionRecognized) {
        LocalizedMessages localized = LocalizedMessages::For(cfg.messageLanguage);
        ShowLanguageDetectionNotice(cfg);
        std::wstring tmpl = cfg.semanticNotifications ? cfg.notificationMessageConnect
                                                      : cfg.notificationMessage;
        PopupTone tone = cfg.semanticNotifications ? PopupTone::ConnectGreen : PopupTone::Neutral;
        std::wstring popupPrimary = FormatNotificationMessage(
            tmpl, resolvedName, localized.genericTemplate);
        std::wstring popupSecondary;
        if (cfg.switchMode == SwitchMode::OutputOnly) {
            popupSecondary = localized.outputOnly;
        } else if (cfg.switchMode == SwitchMode::InputOnly) {
            popupSecondary = localized.inputOnly;
        } else if (switchedOut && switchedIn) {
            popupSecondary = localized.bothFlows;
        } else if (switchedOut) {
            popupSecondary = localized.audioOutput;
        } else if (switchedIn) {
            popupSecondary = localized.microphone;
        } else {
            popupSecondary = localized.alreadyActive;
        }
        PopupUI::Show(popupPrimary, popupSecondary, cfg.notificationDurationMs, tone);
    }
    return BluetoothConnectionResult::Succeeded;
}

static void HandleBluetoothDisconnection(IMMDeviceEnumerator* pEnumerator,
                                         FlowState& outputFlow,
                                         FlowState& inputFlow,
                                         const std::wstring& disconnectedEndpointId,
                                         const GUID& disconnectedContainerId,
                                         const std::wstring& disconnectedNameHint,
                                         const Settings& cfg) {
    std::vector<GUID> knownContainers = GetKnownBtContainersSnapshot();
    if (HasActiveSiblingEndpoint(pEnumerator, disconnectedEndpointId,
                                 disconnectedContainerId, knownContainers)) {
        // TWS/ear-in devices can expose one endpoint per ear. Losing one
        // endpoint is not a device disconnect while its sibling remains
        // active; do not restore, pause playback or show a false message.
        Wh_Log(L"Ignoring partial Bluetooth endpoint loss; another instance remains active.");
        return;
    }

    ULONGLONG now = GetTickCount64();

    auto matchesFlowByName = [&](const AudioEndpointInfo& ep) -> bool {
        if (disconnectedNameHint.empty() || !ep.isBluetooth) return false;
        return MatchesAnyRule({ep.interfaceName, ep.friendlyName},
                              BuildFilterRule(disconnectedNameHint, true));
    };

    auto wasFlowUsingDisconnected = [&](const FlowState& fs, bool* outViaEmergencyLoss) -> bool {
        *outViaEmergencyLoss = false;
        if (EndpointMatchesDisconnectedBt(fs.currentDefault, disconnectedEndpointId, disconnectedContainerId) ||
            (disconnectedEndpointId.empty() && IsNullGuid(disconnectedContainerId) &&
             matchesFlowByName(fs.currentDefault))) {
            return true;
        }
        if ((now - fs.recentlyLostBtTick) <= 3500) {
            if (!disconnectedEndpointId.empty() && fs.recentlyLostBtEndpointId == disconnectedEndpointId) {
                *outViaEmergencyLoss = true;
                return true;
            }
            if (!IsNullGuid(disconnectedContainerId) && !IsNullGuid(fs.recentlyLostBtContainer) &&
                AreGuidsEqual(fs.recentlyLostBtContainer, disconnectedContainerId)) {
                *outViaEmergencyLoss = true;
                return true;
            }
        }
        return false;
    };

    bool outEmergencyLoss = false;
    bool inEmergencyLoss = false;
    bool needRestoreOut = wasFlowUsingDisconnected(outputFlow, &outEmergencyLoss);
    bool needRestoreIn = wasFlowUsingDisconnected(inputFlow, &inEmergencyLoss);

    RemoveFromHistory(outputFlow, disconnectedEndpointId, disconnectedContainerId);
    RemoveFromHistory(inputFlow, disconnectedEndpointId, disconnectedContainerId);

    // Only the currently used flow owns the visible disconnect transition.
    // Older devices in the precedence chain are removed silently so their
    // disappearance cannot produce a false switch message.
    bool disconnectionRecognized = needRestoreOut || needRestoreIn;

    // Resolve the notification target before any switch mutates the history.
    // The disconnect message must name the device we return to, never the
    // Bluetooth device that just disappeared.
    AudioEndpointInfo notificationOut, notificationIn;
    if (needRestoreOut) {
        auto activeOut = EnumerateAudioEndpoints(pEnumerator, eRender,
                                                 DEVICE_STATE_ACTIVE, knownContainers);
        SelectDisconnectTarget(outputFlow, activeOut,
                               disconnectedEndpointId, disconnectedContainerId,
                               notificationOut);
    }
    if (needRestoreIn) {
        auto activeIn = EnumerateAudioEndpoints(pEnumerator, eCapture,
                                                DEVICE_STATE_ACTIVE, knownContainers);
        SelectDisconnectTarget(inputFlow, activeIn,
                               disconnectedEndpointId, disconnectedContainerId,
                               notificationIn);
    }

    bool pausedAudio = false;

    bool didOut = false, didIn = false;
    bool restoreSwitchFailed = false;
    AudioEndpointInfo restoredOut, restoredIn;

    if (cfg.disconnectBehavior != DisconnectBehavior::Disabled) {
        if (needRestoreOut) {
            auto activeOut = EnumerateAudioEndpoints(pEnumerator, eRender, DEVICE_STATE_ACTIVE, knownContainers);
            if (SelectDisconnectTarget(outputFlow, activeOut,
                                       disconnectedEndpointId, disconnectedContainerId, restoredOut)) {
                if (outputFlow.currentDefault.id != restoredOut.id || outEmergencyLoss) {
                    if (PerformFlowSwitch(outputFlow, restoredOut)) {
                        didOut = true;
                    } else if (outputFlow.currentDefault.id == restoredOut.id) {
                        didOut = true;
                    } else {
                        restoreSwitchFailed = true;
                    }
                }
                outputFlow.recentlyLostBtTick = 0;
            }
        }

        if (needRestoreIn) {
            auto activeIn = EnumerateAudioEndpoints(pEnumerator, eCapture, DEVICE_STATE_ACTIVE, knownContainers);
            if (SelectDisconnectTarget(inputFlow, activeIn,
                                       disconnectedEndpointId, disconnectedContainerId, restoredIn)) {
                if (inputFlow.currentDefault.id != restoredIn.id || inEmergencyLoss) {
                    if (PerformFlowSwitch(inputFlow, restoredIn)) {
                        didIn = true;
                    } else if (inputFlow.currentDefault.id == restoredIn.id) {
                        didIn = true;
                    } else {
                        restoreSwitchFailed = true;
                    }
                }
                inputFlow.recentlyLostBtTick = 0;
            }
        }
    }

    // Pause only after a real output restoration. A disconnected secondary
    // multipoint profile must not pause playback while another active profile
    // remains in use, and a failed restoration must not claim a successful
    // transition.
    if (cfg.pauseOnDisconnect && didOut) {
        pausedAudio = PauseActiveAudioSessions(pEnumerator);
    }

    if (cfg.showNotification && disconnectionRecognized) {
        LocalizedMessages localized = LocalizedMessages::For(cfg.messageLanguage);
        const AudioEndpointInfo& messageOut = restoredOut.id.empty() ? notificationOut : restoredOut;
        const AudioEndpointInfo& messageIn = restoredIn.id.empty() ? notificationIn : restoredIn;
        std::wstring outName = messageOut.id.empty()
                                   ? localized.previousDevice
                                   : GetBestEndpointDisplayName(messageOut);
        std::wstring inName = messageIn.id.empty()
                                  ? localized.previousDevice
                                  : GetBestEndpointDisplayName(messageIn);
        if (outName.empty()) outName = localized.previousDevice;
        if (inName.empty()) inName = outName;

        bool restoreFailed = cfg.disconnectBehavior != DisconnectBehavior::Disabled &&
                             (restoreSwitchFailed ||
                             ((needRestoreOut && notificationOut.id.empty()) ||
                              (needRestoreIn && notificationIn.id.empty())));
        std::wstring tmpl = cfg.semanticNotifications ? cfg.notificationMessageDisconnect
                                                      : cfg.notificationMessage;
        PopupTone tone = restoreFailed
                             ? PopupTone::ErrorRed
                             : (cfg.semanticNotifications ? PopupTone::ErrorRed
                                                           : PopupTone::Neutral);

        std::wstring primaryText;
        std::wstring secondaryText;

        if (restoreFailed) {
            primaryText = localized.restoreError;
            secondaryText = localized.previousUnavailable;
        } else if (didOut && didIn) {
            bool sameDevice =
                (!IsNullGuid(restoredOut.containerId) && !IsNullGuid(restoredIn.containerId) &&
                 AreGuidsEqual(restoredOut.containerId, restoredIn.containerId)) ||
                (!restoredOut.interfaceName.empty() && restoredOut.interfaceName == restoredIn.interfaceName);

            if (sameDevice) {
                std::wstring unifiedName = !restoredOut.interfaceName.empty()
                                               ? restoredOut.interfaceName
                                               : outName;
                primaryText = FormatNotificationMessage(
                    tmpl, unifiedName, localized.genericTemplate);
                secondaryText = localized.bothFlows;
            } else {
                primaryText = FormatNotificationMessage(
                    tmpl, outName, localized.genericTemplate);
                secondaryText = localized.microphone + L": " + inName;
            }
        } else if (didOut) {
            primaryText = FormatNotificationMessage(
                tmpl, outName, localized.genericTemplate);
            secondaryText = localized.audioOutput;
        } else if (didIn) {
            primaryText = FormatNotificationMessage(
                tmpl, inName, localized.genericTemplate);
            secondaryText = localized.microphone;
        } else {
            primaryText = FormatNotificationMessage(
                tmpl, outName, localized.genericTemplate);
            secondaryText = localized.noSwitch;
        }

        PopupUI::Show(primaryText, secondaryText, cfg.notificationDurationMs, tone);
    }

    // Yellow auto-pause notification ALWAYS appears after the disconnect switch message
    if (cfg.showNotification && pausedAudio) {
        LocalizedMessages localized = LocalizedMessages::For(cfg.messageLanguage);
        std::wstring pauseMsg = cfg.semanticNotifications ? cfg.notificationMessagePause
                                                          : localized.pauseFallback;
        PopupTone pauseTone = cfg.semanticNotifications ? PopupTone::PauseYellow
                                                        : PopupTone::Neutral;
        PopupUI::Show(pauseMsg, L"", cfg.notificationDurationMs, pauseTone);
    }
}

static DWORD WINAPI WorkerThreadProc(LPVOID) {
    Wh_Log(L"Worker thread started.");

    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (const winrt::hresult_error& ex) {
        Wh_Log(L"WinRT init failed: 0x%08X", (unsigned int)ex.code());
        return 1;
    }

    IMMDeviceEnumerator* pEnumerator = nullptr;
    HRESULT hr = CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                  __uuidof(IMMDeviceEnumerator), (void**)&pEnumerator);
    if (FAILED(hr) || !pEnumerator) {
        Wh_Log(L"CoCreateInstance(MMDeviceEnumerator) failed: 0x%08X", (unsigned int)hr);
        winrt::uninit_apartment();
        return 1;
    }

    AudioNotificationClient* pNotifyClient = new AudioNotificationClient();
    hr = pEnumerator->RegisterEndpointNotificationCallback(pNotifyClient);
    if (FAILED(hr)) {
        Wh_Log(L"RegisterEndpointNotificationCallback failed: 0x%08X", (unsigned int)hr);
        pNotifyClient->Release();
        pEnumerator->Release();
        winrt::uninit_apartment();
        return 1;
    }

    ResetBluetoothEventState();
    SeedConnectedBtDevicesBaseline();
    std::unordered_map<std::wstring, std::wstring> containerNames;
    std::vector<GUID> knownContainers = GetKnownBtContainersSnapshot(&containerNames);

    FlowState outputFlow;
    outputFlow.flow = eRender;
    outputFlow.persistedKey = L"lastNonBtOutputId";
    InitFlowState(outputFlow, pEnumerator, knownContainers);

    FlowState inputFlow;
    inputFlow.flow = eCapture;
    inputFlow.persistedKey = L"lastNonBtInputId";
    InitFlowState(inputFlow, pEnumerator, knownContainers);

    std::unordered_set<std::wstring> activeBtEndpointIds;
    std::unordered_set<std::wstring> handledBtContainers;
    for (EDataFlow f : {eRender, eCapture}) {
        auto eps = EnumerateAudioEndpoints(pEnumerator, f, DEVICE_STATE_ACTIVE, knownContainers);
        for (const auto& ep : eps) {
            if (ep.isBluetooth) {
                activeBtEndpointIds.insert(ep.id);
                if (!IsNullGuid(ep.containerId)) {
                    handledBtContainers.insert(GuidToString(ep.containerId));
                }
            }
        }
    }

    StartBtWatchers();

    HANDLE waitHandles[] = {g_hStopEvent, g_hWakeEvent};
    while (true) {
        DWORD waitRes = WaitForMultipleObjects(2, waitHandles, FALSE, INFINITE);
        if (waitRes == WAIT_OBJECT_0) break;

        std::deque<PendingAudioEvent> audioEvents;
        std::deque<PendingBtEvent> btEvents;
        AcquireSRWLockExclusive(&g_eventsLock);
        audioEvents.swap(g_pendingAudioEvents);
        btEvents.swap(g_pendingBtEvents);
        ReleaseSRWLockExclusive(&g_eventsLock);

        Settings cfg = GetSettingsSnapshot();
        containerNames.clear();
        knownContainers = GetKnownBtContainersSnapshot(&containerNames);

        struct PendingConnectCandidate {
            GUID containerId{};
            std::wstring nameHint;
        };
        struct PendingWiredCandidate {
            std::wstring endpointId;
            EDataFlow dataFlow = eRender;
        };
        struct PendingDisconnectCandidate {
            std::wstring endpointId;
            GUID containerId{};
            std::wstring nameHint;
        };

        std::vector<PendingConnectCandidate> connectCandidates;
        std::vector<PendingWiredCandidate> wiredCandidates;
        std::vector<PendingDisconnectCandidate> disconnectCandidates;
        connectCandidates.reserve(btEvents.size() + audioEvents.size());
        wiredCandidates.reserve(audioEvents.size());
        disconnectCandidates.reserve(btEvents.size() + audioEvents.size());

        // Coalesce contradictory notifications for the same Bluetooth
        // container. DeviceWatcher and the audio endpoint callback can report
        // the same transition several times, and a reconnect may arrive
        // before the worker drains the previous batch.
        auto queueConnect = [&](const GUID& containerId, const std::wstring& name) {
            if (!IsNullGuid(containerId)) {
                disconnectCandidates.erase(
                    std::remove_if(disconnectCandidates.begin(), disconnectCandidates.end(),
                                   [&](const PendingDisconnectCandidate& item) {
                                       return SameContainerId(item.containerId, containerId);
                                   }),
                    disconnectCandidates.end());
                for (const auto& item : connectCandidates) {
                    if (SameContainerId(item.containerId, containerId)) return;
                }
            }
            connectCandidates.push_back({containerId, name});
        };

        auto queueWired = [&](const std::wstring& endpointId, EDataFlow dataFlow) {
            if (endpointId.empty()) return;
            for (const auto& item : wiredCandidates) {
                if (item.endpointId == endpointId && item.dataFlow == dataFlow) return;
            }
            wiredCandidates.push_back({endpointId, dataFlow});
        };

        auto queueDisconnect = [&](const std::wstring& endpointId,
                                   const GUID& containerId,
                                   const std::wstring& name) {
            if (!IsNullGuid(containerId)) {
                // A connection wins over a contradictory transient
                // disconnection from the same event batch. The connection
                // phase must remain observable and must be processed first.
                for (const auto& item : connectCandidates) {
                    if (SameContainerId(item.containerId, containerId)) return;
                }
                for (const auto& item : disconnectCandidates) {
                    if (SameContainerId(item.containerId, containerId)) return;
                }
            } else if (!endpointId.empty()) {
                for (const auto& item : disconnectCandidates) {
                    if (item.endpointId == endpointId) return;
                }
            }
            disconnectCandidates.push_back({endpointId, containerId, name});
        };

        for (const auto& ev : btEvents) {
            std::wstring cKey = IsNullGuid(ev.containerId) ? L"" : GuidToString(ev.containerId);
            if (ev.connected) {
                if (!cKey.empty() && handledBtContainers.find(cKey) != handledBtContainers.end()) {
                    continue;
                }
                if (!cKey.empty()) handledBtContainers.insert(cKey);
                queueConnect(ev.containerId, ev.name);
            } else {
                if (!cKey.empty()) handledBtContainers.erase(cKey);
                queueDisconnect(L"", ev.containerId, ev.name);
            }
        }

        for (const auto& ev : audioEvents) {
            if (ev.kind == PendingAudioEvent::Kind::DefaultChanged) {
                FlowState& fs = (ev.dataFlow == eRender) ? outputFlow : inputFlow;
                if (ev.endpointId == fs.selfSwitchedId && (ev.tick - fs.selfSwitchedTick) < 3000) {
                    continue;
                }
                if (ev.endpointId == fs.currentDefault.id) continue;

                AudioEndpointInfo newInfo;
                bool gotNew = GetAudioEndpointById(pEnumerator, ev.endpointId, knownContainers, newInfo);
                if (gotNew) newInfo.dataFlow = ev.dataFlow;

                if (gotNew && ev.tick <= fs.protectUntilTick &&
                    !IsNullGuid(fs.protectAgainstBtContainer) &&
                    AreGuidsEqual(newInfo.containerId, fs.protectAgainstBtContainer)) {
                    auto activeList = EnumerateAudioEndpoints(
                        pEnumerator, fs.flow, DEVICE_STATE_ACTIVE, knownContainers);
                    AudioEndpointInfo restoreEp;
                    if (SelectDisconnectTarget(fs, activeList, newInfo.id,
                                               fs.protectAgainstBtContainer, restoreEp)) {
                        PerformFlowSwitch(fs, restoreEp);
                    }
                    continue;
                }

                if (fs.currentDefault.isBluetooth) {
                    AudioEndpointInfo prevCheck;
                    bool prevStillActive =
                        GetAudioEndpointById(pEnumerator, fs.currentDefault.id, knownContainers, prevCheck) &&
                        prevCheck.state == DEVICE_STATE_ACTIVE;
                    if (!prevStillActive) {
                        fs.recentlyLostBtContainer = fs.currentDefault.containerId;
                        fs.recentlyLostBtEndpointId = fs.currentDefault.id;
                        fs.recentlyLostBtTick = ev.tick;
                        queueDisconnect(fs.currentDefault.id, fs.currentDefault.containerId,
                                        fs.currentDefault.interfaceName);
                    }
                }

                if (gotNew && newInfo.state == DEVICE_STATE_ACTIVE) {
                    if (!fs.currentDefault.id.empty() && fs.currentDefault.state == DEVICE_STATE_ACTIVE) {
                        PushToHistory(fs, fs.currentDefault);
                    }
                    fs.currentDefault = newInfo;
                    if (!newInfo.isBluetooth) {
                        fs.lastNonBt = newInfo;
                        PersistLastNonBtId(fs);
                    }
                } else if (ev.endpointId.empty()) {
                    fs.currentDefault = AudioEndpointInfo{};
                }
            } else if (ev.kind == PendingAudioEvent::Kind::StateChanged) {
                AudioEndpointInfo ep;
                bool inspected = GetAudioEndpointById(pEnumerator, ev.endpointId, knownContainers, ep);
                bool isActive = inspected && (ep.state == DEVICE_STATE_ACTIVE) &&
                                (ev.newState == DEVICE_STATE_ACTIVE);

                if (isActive && ep.isBluetooth) {
                    if (activeBtEndpointIds.find(ep.id) == activeBtEndpointIds.end()) {
                        std::wstring cKey = IsNullGuid(ep.containerId) ? L"" : GuidToString(ep.containerId);
                        if (cKey.empty() || handledBtContainers.find(cKey) == handledBtContainers.end()) {
                            if (!cKey.empty()) handledBtContainers.insert(cKey);
                            std::wstring nameHint;
                            auto itName = containerNames.find(cKey);
                            if (itName != containerNames.end()) {
                                nameHint = itName->second;
                            } else if (!ep.interfaceName.empty()) {
                                nameHint = ep.interfaceName;
                            }
                            queueConnect(ep.containerId, nameHint);
                        } else {
                            // Container is handled after connectCandidates, track endpoint after loop
                        }
                    }
                } else if (isActive && !ep.isBluetooth && cfg.includeWiredDevices) {
                    queueWired(ep.id, ep.dataFlow);
                } else if (!isActive) {
                    bool wasTrackedBt = activeBtEndpointIds.erase(ev.endpointId) > 0;
                    if (wasTrackedBt || (inspected && ep.isBluetooth)) {
                        if (inspected && !IsNullGuid(ep.containerId)) {
                            bool anyOtherActive = false;
                            for (EDataFlow f : {eRender, eCapture}) {
                                auto list = EnumerateAudioEndpoints(
                                    pEnumerator, f, DEVICE_STATE_ACTIVE, knownContainers);
                                for (const auto& item : list) {
                                    if (item.id != ev.endpointId &&
                                        AreGuidsEqual(item.containerId, ep.containerId)) {
                                        anyOtherActive = true;
                                        break;
                                    }
                                }
                                if (anyOtherActive) break;
                            }
                            if (!anyOtherActive) {
                                handledBtContainers.erase(GuidToString(ep.containerId));
                                queueDisconnect(ev.endpointId, ep.containerId, ep.interfaceName);
                            }
                        } else {
                            queueDisconnect(ev.endpointId, GUID{}, ep.interfaceName);
                        }
                    }
                }
            }
        }

        // Apply new connections first. During multipoint handoff Windows can
        // report the old profile disappearing in the same batch as the new
        // profile appearing. Processing disconnects first would show an
        // impossible "disconnected" message before the actual connection.
        for (const auto& cc : connectCandidates) {
            Settings currentCfg = GetSettingsSnapshot();
            bool isExistingDevice = IsKnownConnectedBluetoothContainer(cc.containerId);
            if (!isExistingDevice &&
                CountConnectedBluetoothDevices() >= (size_t)currentCfg.maxManagedDevices) {
                if (currentCfg.showNotification) {
                    LocalizedMessages localized = LocalizedMessages::For(currentCfg.messageLanguage);
                    PopupUI::Show(
                        localized.limitTitle,
                        localized.limitDescription,
                        currentCfg.notificationDurationMs, PopupTone::LimitOrange);
                }
                continue;
            }
            BluetoothConnectionResult connectionResult = HandleBluetoothConnection(
                pEnumerator, outputFlow, inputFlow, cc.containerId, cc.nameHint,
                currentCfg);
            if (connectionResult == BluetoothConnectionResult::Failed &&
                currentCfg.showNotification) {
                LocalizedMessages localized = LocalizedMessages::For(currentCfg.messageLanguage);
                PopupUI::Show(localized.connectionError,
                              localized.connectionErrorDescription,
                              currentCfg.notificationDurationMs, PopupTone::ErrorRed);
            }
            knownContainers = GetKnownBtContainersSnapshot();
            for (EDataFlow f : {eRender, eCapture}) {
                auto eps = EnumerateAudioEndpoints(pEnumerator, f, DEVICE_STATE_ACTIVE, knownContainers);
                for (const auto& ep : eps) {
                    if (ep.isBluetooth) activeBtEndpointIds.insert(ep.id);
                }
            }
        }

        if (cfg.includeWiredDevices) {
            for (const auto& wired : wiredCandidates) {
                AudioEndpointInfo endpoint;
                if (!GetAudioEndpointById(pEnumerator, wired.endpointId,
                                          knownContainers, endpoint) ||
                    endpoint.state != DEVICE_STATE_ACTIVE || endpoint.isBluetooth) {
                    continue;
                }

                FlowState& flow = (wired.dataFlow == eRender) ? outputFlow : inputFlow;
                if (flow.currentDefault.id == endpoint.id) continue;
                if (!PerformFlowSwitch(flow, endpoint)) continue;

                if (cfg.showNotification) {
                    ShowLanguageDetectionNotice(cfg);
                    LocalizedMessages localized = LocalizedMessages::For(cfg.messageLanguage);
                    std::wstring message = FormatNotificationMessage(
                        cfg.semanticNotifications ? cfg.notificationMessageConnect
                                                  : cfg.notificationMessage,
                        GetBestEndpointDisplayName(endpoint), localized.genericTemplate);
                    PopupUI::Show(message,
                                  wired.dataFlow == eRender ? localized.audioOutput
                                                            : localized.microphone,
                                  cfg.notificationDurationMs,
                                  cfg.semanticNotifications ? PopupTone::ConnectGreen
                                                             : PopupTone::Neutral);
                }
            }
        }

        // A connection in the same batch supersedes the transient disconnect
        // notification. The disconnect handler still runs for state cleanup
        // and restoration decisions, but its visual notification is muted.
        Settings disconnectSettings = cfg;
        if (!connectCandidates.empty()) {
            disconnectSettings.showNotification = false;
        }
        for (const auto& dc : disconnectCandidates) {
            HandleBluetoothDisconnection(pEnumerator, outputFlow, inputFlow,
                                         dc.endpointId, dc.containerId, dc.nameHint,
                                         disconnectSettings);
        }
    }

    StopBtWatchers();
    pEnumerator->UnregisterEndpointNotificationCallback(pNotifyClient);
    pNotifyClient->Release();
    pEnumerator->Release();
    winrt::uninit_apartment();

    Wh_Log(L"Worker thread exiting.");
    return 0;
}
// ===== END 05_bt_audio_engine.hpp =====

// ===== BEGIN 99_mod_entry.cpp =====
// ============================================================================
// Module 99 — FUNCIONES: ciclo de vida y entrada del mod
// ============================================================================

BOOL WhTool_ModInit() {
    Wh_Log(L"Bluetooth Auto-Device Switcher initializing...");
    LoadSettings();

    g_hStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_hWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_hStopEvent || !g_hWakeEvent) {
        if (g_hStopEvent) CloseHandle(g_hStopEvent);
        if (g_hWakeEvent) CloseHandle(g_hWakeEvent);
        g_hStopEvent = nullptr;
        g_hWakeEvent = nullptr;
        return FALSE;
    }

    PopupUI::Start();

    g_hWorkerThread = CreateThread(nullptr, 0, WorkerThreadProc, nullptr, 0, nullptr);
    if (!g_hWorkerThread) {
        PopupUI::Stop();
        CloseHandle(g_hWakeEvent);
        CloseHandle(g_hStopEvent);
        g_hWakeEvent = nullptr;
        g_hStopEvent = nullptr;
        return FALSE;
    }

    Wh_Log(L"Bluetooth Auto-Device Switcher initialized.");
    return TRUE;
}

void WhTool_ModUninit() {
    Wh_Log(L"Bluetooth Auto-Device Switcher uninitializing...");
    if (g_hStopEvent) SetEvent(g_hStopEvent);
    if (g_hWorkerThread) {
        WaitForSingleObject(g_hWorkerThread, INFINITE);
        CloseHandle(g_hWorkerThread);
        g_hWorkerThread = nullptr;
    }
    PopupUI::Stop();

    if (g_hStopEvent) { CloseHandle(g_hStopEvent); g_hStopEvent = nullptr; }
    if (g_hWakeEvent) { CloseHandle(g_hWakeEvent); g_hWakeEvent = nullptr; }
}

void WhTool_ModSettingsChanged() {
    Wh_Log(L"Settings changed, reloading...");
    LoadSettings();
    Settings cfg = GetSettingsSnapshot();

    if (g_hWakeEvent) SetEvent(g_hWakeEvent);
}

// clang-format off
////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod launcher boilerplate (runs in isolated windhawk.exe process)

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

        IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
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

    WCHAR commandLine[MAX_PATH + 2 +
                      (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) -
                      1];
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
        LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{};
    si.cb = sizeof(STARTUPINFO);
    si.dwFlags = STARTF_FORCEOFFFEEDBACK;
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
// clang-format on
// ===== END 99_mod_entry.cpp =====


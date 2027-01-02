// ==WindhawkMod==
// @id              dynamic-pill-overlay
// @name            DynamicPill
// @description     Minimalist Apple-style music island overlay for Windows: playback controls, album art, audio visualizer, and system notifications
// @description:ru-RU Минималистичный музыкальный островок в стиле Apple для Windows: управление воспроизведением, обложка альбома, аудиоэквалайзер и системные уведомления.
// @version         3.0.0
// @author          qhaton
// @github          https://github.com/qhaton
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lshell32 -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# DynamicPill

![DynamicPill](https://raw.githubusercontent.com/qhaton/dun-pill/catalog-screenshot/assets/catalog-screenshot.jpg)

A compact music overlay for Windows inspired by Apple's Dynamic Island.
It sits at the top of the screen and combines music controls, information
about the current track, and unobtrusive system notifications.

## Features

- **Mini player:** shows album art and an animated equalizer.
- **Music controls:** the expanded player lets you skip tracks and control playback.
- **Progress:** click the bar or drag the scrubber to seek within the track.
- **Audio reactivity:** the equalizer reacts to the sound of the current player, not the whole system mix.
- **Notifications:** power connection, battery saver, and Bluetooth devices.
- **Appearance settings:** sizes, position, border, and font.

## Controls

- Click the island to expand or collapse the player.
- Hover the progress bar — a seek scrubber appears.
- Click or drag the progress bar in the expanded player to seek.
- Clicking outside the player collapses it.
- Middle-click the island to show a test notification.

## Difference from similar mods

- **Media-first, minimal scope:** only music playback, track info, and system
  notifications — no weather, clipboard, lyrics, or other panels. Unlike
  *Dynamic Island for Windows*, which is a modular system (clipboard, timer,
  volume, brightness, …) whose modules can be disabled to approach this scope,
  DynamicPill ships exactly this scope and nothing else.
- **Player-only audio analysis:** by default the visualizer reacts to the
  current music player's audio via a process loopback instead of the whole
  system mix used by *Dynamic Island for Windows* and *Dynamic Island Media
  Player*.
- **More than a media island:** compared to *Dynamic Island Media Player* (a
  media-only fork with art, controls, and scrubbing), DynamicPill adds the
  audio-reactive visualizer and the power/Bluetooth notification cards.
- **Motion follows the Apple Human Interface Guidelines:** spring-based
  expansion with reduced-motion support (honors the Windows "Animation
  effects" setting).

*Now Playing…* is a different concept: a now-playing bar pinned to the top edge
of the screen, without an island, notifications, or a visualizer.

## Notes

- For album art and track info, the player app must support Windows media sessions.
- On multiple monitors, the island appears on the monitor under the cursor when it shows up, and moves only after display configuration changes.
- While the island is hidden because of a fullscreen app, player polling, audio capture, and rendering are paused.
- The font is configurable in settings; the default is **Inter** (the font must be installed).
- The equalizer only analyzes the sound and does not modify it; without the "player only" setting it reacts to the whole system mix.

---

# DynamicPill (русский)

Компактный музыкальный островок для Windows, вдохновлённый Dynamic Island от Apple.
Он располагается в верхней части экрана и объединяет управление музыкой,
информацию о текущем треке и ненавязчивые системные уведомления.

## Возможности

- **Мини-плеер:** отображает обложку и анимированный эквалайзер.
- **Управление музыкой:** раскрытый плеер позволяет переключать треки и управлять воспроизведением.
- **Прогресс:** нажмите на шкалу или перетащите ползунок, чтобы перемотать трек.
- **Аудиореактивность:** эквалайзер реагирует на звук текущего плеера, а не на весь системный микс.
- **Уведомления:** подключение питания, энергосбережение и Bluetooth-устройства.
- **Настройка внешнего вида:** размеры, положение, обводка и шрифт.

## Управление

- Нажмите на островок, чтобы раскрыть или свернуть плеер.
- Наведите курсор на шкалу прогресса — появится ползунок перемотки.
- Нажмите или перетащите шкалу прогресса в раскрытом плеере, чтобы перемотать трек.
- Нажатие вне плеера сворачивает его.
- Средняя кнопка мыши по островку показывает тестовое уведомление.

## Примечания

- Для обложек и информации о треке приложение-плеер должно поддерживать медиасессию Windows.
- На нескольких мониторах островок появляется на мониторе под курсором и переезжает только при изменении конфигурации дисплеев.
- Пока островок скрыт из-за полноэкранного приложения, опрос плеера, захват звука и отрисовка остановлены.
- Шрифт настраивается в настройках; по умолчанию **Inter** (нужен установленный шрифт).
- Эквалайзер только анализирует звук и не меняет его; без настройки «только для плеера» — весь системный микс.

## Отличия от похожих модов

- **Только музыка и уведомления:** нет погоды, буфера обмена, текста песен и других панелей — только воспроизведение, трек и системные события. В отличие от *Dynamic Island for Windows* (модульная система: буфер, таймер, громкость, яркость…), DynamicPill сразу содержит ровно этот набор.
- **Звук только плеера:** по умолчанию визуал реагирует на аудио текущего плеера через process loopback, а не на весь системный микс, как в *Dynamic Island for Windows* и *Dynamic Island Media Player*.
- **Больше, чем плеер:** в отличие от *Dynamic Island Media Player* (медиа-форк с обложкой, кнопками и перемоткой), DynamicPill добавляет аудиореактивный визуал и карточки питания/Bluetooth.
- **Анимации по Apple HIG:** пружинное раскрытие с поддержкой Reduce Motion (учитывает настройку Windows «Эффекты анимации»).

*Now Playing…* — другой формат: полоса «сейчас играет» у верхнего края экрана без островка, уведомлений и визуализатора.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- pillWidth: 126
  $name: Compact island width
  $name:ru-RU: Ширина компактного островка
  $description: Width of the mini player in the collapsed state, in pixels.
  $description:ru-RU: Ширина мини-плеера в свернутом состоянии, в пикселях.
- pillHeight: 32
  $name: Compact island height
  $name:ru-RU: Высота компактного островка
  $description: Height of the mini player in the collapsed state, in pixels.
  $description:ru-RU: Высота мини-плеера в свернутом состоянии, в пикселях.
- topOffset: 8
  $name: Top offset
  $name:ru-RU: Отступ от верхнего края
  $description: Distance between the top edge of the screen and the island, in pixels.
  $description:ru-RU: Расстояние между верхним краем экрана и островком, в пикселях.
- expandedWidth: 366
  $name: Expanded player width
  $name:ru-RU: Ширина раскрытого плеера
  $description: Width of the large player panel, in pixels.
  $description:ru-RU: Ширина большой панели плеера, в пикселях.
- expandedHeight: 180
  $name: Expanded player height
  $name:ru-RU: Высота раскрытого плеера
  $description: Height of the large player panel, in pixels.
  $description:ru-RU: Высота большой панели плеера, в пикселях.
- showBorder: true
  $name: Show subtle border
  $name:ru-RU: Показывать тонкую обводку
  $description: Adds a light border around the island.
  $description:ru-RU: Добавляет лёгкую светлую обводку по краю островка.
- hideInFullscreen: true
  $name: Hide in fullscreen mode
  $name:ru-RU: Скрывать в полноэкранном режиме
  $description: Automatically hides the island when a fullscreen app is active.
  $description:ru-RU: Автоматически скрывает островок, когда активно полноэкранное приложение.
- fontFamily: Inter
  $name: Font
  $name:ru-RU: Шрифт
  $description: Font family (e.g. Inter, SF Pro Text, Segoe UI). The font must be installed.
  $description:ru-RU: Семейство шрифта (например Inter, SF Pro Text, Segoe UI). Шрифт должен быть установлен.
- equalizerOnlyPlayer: true
  $name: Equalizer (current player only)
  $name:ru-RU: Эквалайзер только для текущего плеера
  $description: Bars react only to the sound of the app playing the track. If the process can't be identified, the whole system mix is used.
  $description:ru-RU: Полосы реагируют лишь на звук приложения, играющего трек. Если процесс определить не удалось — используется весь системный звук.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <objidl.h>
#include <shellapi.h>

#include <algorithm>

#include <gdiplus.h>
#include <audioclient.h>
#if defined(__has_include) && __has_include(<audioclientactivationparams.h>)
#include <audioclientactivationparams.h>
#else
// Старый SDK без process loopback: объявляем нужные типы сами.
enum AUDIOCLIENT_ACTIVATION_TYPE { AUDIOCLIENT_ACTIVATION_TYPE_DEFAULT,
                                   AUDIOCLIENT_ACTIVATION_TYPE_PROCESS_LOOPBACK };
enum PROCESS_LOOPBACK_MODE { PROCESS_LOOPBACK_MODE_INCLUDE_TARGET_PROCESS_TREE,
                             PROCESS_LOOPBACK_MODE_EXCLUDE_TARGET_PROCESS_TREE };
struct AUDIOCLIENT_PROCESS_LOOPBACK_PARAMS {
    DWORD TargetProcessId;
    PROCESS_LOOPBACK_MODE ProcessLoopbackMode;
};
struct AUDIOCLIENT_ACTIVATION_PARAMS {
    AUDIOCLIENT_ACTIVATION_TYPE ActivationType;
    union {
        AUDIOCLIENT_PROCESS_LOOPBACK_PARAMS ProcessLoopbackParams;
    } u;
};
#endif
#ifndef VIRTUAL_AUDIO_DEVICE_PROCESS_LOOPBACK
#define VIRTUAL_AUDIO_DEVICE_PROCESS_LOOPBACK L"VAD\\Process_Loopback"
#endif
#include <mmdeviceapi.h>
#include <mmreg.h>
#include <process.h>
#include <appmodel.h>
#include <tlhelp32.h>

#include <winrt/base.h>
#include <winrt/Windows.Devices.Bluetooth.h>
#include <winrt/Windows.Devices.Enumeration.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>

#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <cwchar>
#include <deque>
#include <initializer_list>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <utility>
#include <vector>

using namespace Gdiplus;
using namespace winrt::Windows::Devices::Bluetooth;
using namespace winrt::Windows::Devices::Enumeration;
using namespace winrt::Windows::Media::Control;
using namespace winrt::Windows::Storage::Streams;

namespace {

constexpr float kPi = 3.14159265f;
constexpr float kPad = 36.0f;  // поле вокруг островка под тень и пружину
constexpr int kBars = 5;

constexpr UINT kMsgRefresh = WM_APP + 1;
constexpr UINT kMsgSettings = WM_APP + 2;
constexpr UINT kMsgBluetooth = WM_APP + 3;

constexpr ULONGLONG kIdleAfterMs = 10000;  // пауза/нет сессии → idle
constexpr ULONGLONG kNotificationMs = 2800;
constexpr ULONGLONG kNotificationFadeMs = 340;
constexpr ULONGLONG kNotificationIntroMs = 700;
constexpr ULONGLONG kPlayIconMs = 320;
constexpr ULONGLONG kSkipIconMs = 210;
constexpr ULONGLONG kReduceFadeMs = 150;  // Reduce Motion: кроссфейд вместо движения (HIG)
constexpr ULONGLONG kFullscreenCheckMs = 1000;
constexpr float kGlowSpeed = 14.0f;  // сглаживание подсветки кнопок, 1/с
constexpr int kArtRetries = 16;  // обложка часто приходит позже названия (16 × 500 мс)

// GUID_POWER_SAVING_STATUS и GUID_ACDC_POWER_SOURCE
constexpr GUID kGuidPowerSaving =
    {0xE00958C0, 0xC213, 0x4ACE, {0xAC, 0x77, 0xFE, 0xCC, 0xED, 0x2E, 0xEE, 0xA5}};
constexpr GUID kGuidPowerSource =
    {0x5D3E9A59, 0xE9D5, 0x4B00, {0xA6, 0xBD, 0xFF, 0x34, 0xFF, 0x51, 0x65, 0x48}};

enum class Command { Toggle, Prev, Next, Seek };
enum class Zone { None, Prev, Play, Next, Track };
enum class NotificationKind { None, Charging, PowerSaverOn, PowerSaverOff, Bluetooth, Test };

struct CommandRequest {
    Command command;
    double seekTarget = 0;
};

// ─── Состояние ──────────────────────────────────────────────────────────────

struct Settings {
    float compactW, compactH, top, expandedW, expandedH;
    bool border, hideFullscreen, playerOnly;
    std::wstring fontFamily;
} g_cfg;  // после запуска потоков меняется только в потоке интерфейса

using ArtBytes = std::shared_ptr<const std::vector<BYTE>>;

struct Media {
    bool active = false;  // есть медиасессия
    bool playing = false;
    bool canSeek = false;
    std::wstring title, artist;
    double position = 0, duration = 0, rate = 1;
    ULONGLONG stamp = 0;  // момент, на который верна position
    ArtBytes art;
    unsigned artVersion = 0;
    unsigned trackId = 0;

    double PositionNow() const {
        double p = position;
        if (playing) p += (GetTickCount64() - stamp) / 1000.0 * rate;
        return duration > 0 ? std::fmax(0.0, std::fmin(p, duration)) : 0.0;
    }
};

std::mutex g_mediaMutex;
Media g_media;
std::mutex g_commandMutex;
std::deque<CommandRequest> g_commands;
HANDLE g_stopEvent, g_commandEvent, g_audioEvent;
HANDLE g_threads[4];
std::atomic<HWND> g_hwnd{nullptr};
std::atomic<bool> g_suspended{false};  // островок скрыт: фоновая работа на паузе
std::atomic<bool> g_settingsDirty{false};  // настройки смен до создания окна
std::atomic<bool> g_playerOnly{true};      // эквалайзер слушает только текущий плеер
std::atomic<DWORD> g_targetPid{0};         // PID процесса плеера, 0 — системный микс
std::array<std::atomic<float>, kBars> g_levels{};

float Clamp01(float v) { return std::fmax(0.0f, std::fmin(1.0f, v)); }

// Плавная S-кривая: мягкий вход и выход вместо линейного кроссфейда.
float Smooth01(float v) {
    const float x = Clamp01(v);
    return x * x * (3.0f - 2.0f * x);
}

// HIG: при системной настройке «Уменьшить движение» анимации заменяются
// коротким кроссфейдом. SPI_GETCLIENTAREAANIMATION: FALSE = анимации выключены.
#ifndef SPI_GETCLIENTAREAANIMATION
#define SPI_GETCLIENTAREAANIMATION 0x1042
#endif

bool g_reduceMotion = false;

// Кэш: значение читается при старте окна и обновляется по WM_SETTINGCHANGE,
// а не двумя SPI-вызовами на каждом кадре.
void RefreshReduceMotion() {
    BOOL animations = TRUE;
    SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0);
    g_reduceMotion = animations == FALSE;
}

bool ReduceMotionEnabled() {
    return g_reduceMotion;
}

bool Signaled(HANDLE event, DWORD waitMs = 0) {
    return WaitForSingleObject(event, waitMs) == WAIT_OBJECT_0;
}

void Notify(UINT msg) {
    if (HWND hwnd = g_hwnd.load()) PostMessageW(hwnd, msg, 0, 0);
}

void LoadSettings() {
    auto get = [](PCWSTR name, int lo, int hi, int fallback) {
        const int v = Wh_GetIntSetting(name);
        return static_cast<float>(v <= 0 ? fallback : std::clamp(v, lo, hi));
    };
    g_cfg.compactW = get(L"pillWidth", 40, 400, 126);
    g_cfg.compactH = get(L"pillHeight", 14, 60, 32);
    g_cfg.expandedW = get(L"expandedWidth", 300, 600, 366);
    g_cfg.expandedH = get(L"expandedHeight", 170, 320, 180);
    g_cfg.top = static_cast<float>(std::clamp(Wh_GetIntSetting(L"topOffset"), 0, 200));
    g_cfg.border = Wh_GetIntSetting(L"showBorder") != 0;
    g_cfg.hideFullscreen = Wh_GetIntSetting(L"hideInFullscreen") != 0;
    g_cfg.playerOnly = Wh_GetIntSetting(L"equalizerOnlyPlayer") != 0;
    PCWSTR fontFamily = Wh_GetStringSetting(L"fontFamily");
    g_cfg.fontFamily = fontFamily;
    Wh_FreeStringSetting(fontFamily);
    g_playerOnly.store(g_cfg.playerOnly);
}

// Язык интерфейса: английский по умолчанию, русский — если системный язык
// пользователя русский.
bool IsRussianUi() {
    static const bool ru =
        PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_RUSSIAN;
    return ru;
}

// ─── Звук: WASAPI loopback + 5 полосовых фильтров ───────────────────────────

struct Biquad {
    float b0 = 0, a1 = 0, a2 = 0, x1 = 0, x2 = 0, y1 = 0, y2 = 0;

    void Design(float freq, float sampleRate, float q = 1.1f) {
        const float w = 2 * kPi * freq / sampleRate;
        const float alpha = std::sin(w) / (2 * q);
        b0 = alpha / (1 + alpha);
        a1 = -2 * std::cos(w) / (1 + alpha);
        a2 = (1 - alpha) / (1 + alpha);
    }

    float Process(float x) {
        float y = b0 * (x - x2) - a1 * y1 - a2 * y2;
        if (std::fabs(y) < 1e-15f) y = 0;  // денормалы на тишине тормозят CPU
        x2 = x1; x1 = x; y2 = y1; y1 = y;
        return y;
    }
};

std::wstring DeviceId(IMMDevice* device) {
    LPWSTR id = nullptr;
    if (!device || FAILED(device->GetId(&id))) return {};
    std::wstring result = id;
    CoTaskMemFree(id);
    return result;
}

// Форматы сэмплов микшера: 32-float и PCM 16/24/32.
enum class SampleFormat { Float32, Pcm16, Pcm24, Pcm32 };

// Читает один сэмпл с нормализацией в диапазон [-1, 1].
float ReadSample(const BYTE* data, size_t index, SampleFormat format) {
    switch (format) {
        case SampleFormat::Float32:
            return reinterpret_cast<const float*>(data)[index];
        case SampleFormat::Pcm16:
            return reinterpret_cast<const int16_t*>(data)[index] / 32768.0f;
        case SampleFormat::Pcm24: {
            const BYTE* p = data + index * 3;
            int32_t value = p[0] | (p[1] << 8) | (p[2] << 16);
            if (value & 0x800000) value -= 0x1000000;  // знаковое 24-bit
            return static_cast<float>(value) / 8388608.0f;
        }
        case SampleFormat::Pcm32:
            return static_cast<float>(reinterpret_cast<const int32_t*>(data)[index]) /
                   2147483648.0f;
    }
    return 0.0f;
}

winrt::com_ptr<IMMDevice> DefaultDevice(IMMDeviceEnumerator* enumerator) {
    winrt::com_ptr<IMMDevice> device;
    enumerator->GetDefaultAudioEndpoint(eRender, eConsole, device.put());
    return device;
}

// Завершение асинхронной ActivateAudioInterfaceAsync для process loopback.
class ProcessLoopbackHandler final : public IActivateAudioInterfaceCompletionHandler {
public:
    ProcessLoopbackHandler() : event_(CreateEventW(nullptr, TRUE, FALSE, nullptr)) {}
    ~ProcessLoopbackHandler() {
        if (event_) CloseHandle(event_);
    }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (!ppv) return E_POINTER;
        if (riid == __uuidof(IUnknown) ||
            riid == __uuidof(IActivateAudioInterfaceCompletionHandler)) {
            *ppv = static_cast<IActivateAudioInterfaceCompletionHandler*>(this);
        } else if (riid == __uuidof(IAgileObject)) {
            *ppv = static_cast<IUnknown*>(
                static_cast<IActivateAudioInterfaceCompletionHandler*>(this));
        } else {
            *ppv = nullptr;
            return E_NOINTERFACE;
        }
        AddRef();
        return S_OK;
    }

    ULONG STDMETHODCALLTYPE AddRef() override { return InterlockedIncrement(&refs_); }

    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG refs = InterlockedDecrement(&refs_);
        if (refs == 0) delete this;
        return refs;
    }

    HRESULT STDMETHODCALLTYPE ActivateCompleted(IActivateAudioInterfaceAsyncOperation* op) override {
        HRESULT hr = E_POINTER;
        if (op) {
            // Сигнатура SDK: результат активации + интерфейс (IUnknown**).
            IUnknown* activated = nullptr;
            hr = op->GetActivateResult(&result_, &activated);
            if (SUCCEEDED(hr) && activated) {
                hr = activated->QueryInterface(__uuidof(IAudioClient), client_.put_void());
            }
            if (activated) activated->Release();
        }
        if (FAILED(hr)) result_ = hr;
        SetEvent(event_);
        return S_OK;
    }

    bool Wait(DWORD ms) { return WaitForSingleObject(event_, ms) == WAIT_OBJECT_0; }
    HRESULT Result() const { return result_; }
    winrt::com_ptr<IAudioClient> TakeClient() { return client_; }

private:
    LONG refs_ = 1;
    HANDLE event_ = nullptr;
    HRESULT result_ = E_FAIL;
    winrt::com_ptr<IAudioClient> client_;
};

// Активирует IAudioClient для захвата звука одного дерева процессов.
// Недоступно на старых Windows — тогда возвращается nullptr (фолбэк на микс).
winrt::com_ptr<IAudioClient> ActivateProcessClient(DWORD pid) {
    // В тулчейне мода нет импорт-библиотеки mmdevapi, поэтому функцию
    // берём из DLL на лету (так же поступают miniaudio и openal-soft).
    using ActivateAudioInterfaceAsyncFn = HRESULT(WINAPI*)(
        LPCWSTR, REFIID, PROPVARIANT*, IActivateAudioInterfaceCompletionHandler*,
        IActivateAudioInterfaceAsyncOperation**);
    HMODULE mmdevapi = GetModuleHandleW(L"mmdevapi.dll");
    if (!mmdevapi) mmdevapi = LoadLibraryExW(L"mmdevapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    const auto activateAsync = reinterpret_cast<ActivateAudioInterfaceAsyncFn>(
        mmdevapi ? GetProcAddress(mmdevapi, "ActivateAudioInterfaceAsync") : nullptr);
    if (!activateAsync) {
        Wh_Log(L"Dynamic Pill: ActivateAudioInterfaceAsync not found in mmdevapi.dll");
        return nullptr;
    }

    AUDIOCLIENT_ACTIVATION_PARAMS params{};
    params.ActivationType = AUDIOCLIENT_ACTIVATION_TYPE_PROCESS_LOOPBACK;
    params.u.ProcessLoopbackParams.TargetProcessId = pid;
    params.u.ProcessLoopbackParams.ProcessLoopbackMode =
        PROCESS_LOOPBACK_MODE_INCLUDE_TARGET_PROCESS_TREE;
    PROPVARIANT value{};
    value.vt = VT_BLOB;
    value.blob.cbSize = sizeof(params);
    value.blob.pBlobData = reinterpret_cast<BYTE*>(&params);

    ProcessLoopbackHandler* handler = new ProcessLoopbackHandler();
    IActivateAudioInterfaceAsyncOperation* operation = nullptr;
    const HRESULT hr = activateAsync(VIRTUAL_AUDIO_DEVICE_PROCESS_LOOPBACK,
                                     __uuidof(IAudioClient), &value, handler, &operation);
    winrt::com_ptr<IAudioClient> client;
    if (FAILED(hr)) {
        Wh_Log(L"Dynamic Pill: process loopback activation failed (0x%08lX)", hr);
    } else if (!handler->Wait(5000)) {
        Wh_Log(L"Dynamic Pill: process loopback activation timed out");
    } else if (SUCCEEDED(handler->Result())) {
        client = handler->TakeClient();
    } else {
        Wh_Log(L"Dynamic Pill: process loopback error (0x%08lX)", handler->Result());
    }
    if (operation) operation->Release();
    handler->Release();  // при таймауте обработчик может утечь — это лучше зависания
    return client;
}

// GetMixFormat недоступен для VAD-активации: запрашиваем фиксированный формат,
// движок WASAPI сам конвертирует его в формат устройства.
WAVEFORMATEX ProcessLoopbackFormat() {
    WAVEFORMATEX format{};
    format.wFormatTag = WAVE_FORMAT_IEEE_FLOAT;
    format.nChannels = 2;
    format.nSamplesPerSec = 48000;
    format.wBitsPerSample = 32;
    format.nBlockAlign = 8;
    format.nAvgBytesPerSec = 48000 * 8;
    return format;
}

// Слушает звук текущего плеера (process loopback) либо — как fallback —
// общий микс устройства, пока плеер не сменится, устройство не пропадёт
// или эквалайзер не перестанет быть нужен.
void CaptureDefaultDevice(IMMDeviceEnumerator* enumerator) {
    const DWORD targetPid = g_targetPid.load();

    winrt::com_ptr<IAudioClient> client;
    winrt::com_ptr<IAudioCaptureClient> capture;
    WAVEFORMATEX processFormat{};
    WAVEFORMATEX* format = nullptr;
    std::wstring deviceId;
    SampleFormat sampleFormat = SampleFormat::Float32;
    bool supported = true;
    int channels = 2;
    float sampleRate = 48000;
    bool isProcess = false;

    // Две попытки: сначала процесс плеера, затем системный микс.
    for (int attempt = 0; attempt < 2; ++attempt) {
        const bool wantProcess = attempt == 0 && targetPid != 0;
        // Свежие указатели на каждую попытку: освобождение старых берёт на
        // себя деструктор, отдельный сброс не нужен.
        winrt::com_ptr<IAudioClient> attemptClient;
        winrt::com_ptr<IAudioCaptureClient> attemptCapture;
        format = nullptr;
        supported = true;
        isProcess = false;

        if (wantProcess) {
            attemptClient = ActivateProcessClient(targetPid);
            if (!attemptClient) {
                Wh_Log(L"Dynamic Pill: process loopback unavailable, using system mix");
                continue;
            }
            processFormat = ProcessLoopbackFormat();
            format = &processFormat;
            isProcess = true;
        } else {
            const auto device = DefaultDevice(enumerator);
            if (!device ||
                FAILED(device->Activate(__uuidof(IAudioClient), CLSCTX_ALL, nullptr,
                                        attemptClient.put_void()))) {
                return;
            }
            if (FAILED(attemptClient->GetMixFormat(&format))) return;
            deviceId = DeviceId(device.get());
        }

        const bool isFloat =
            format->wBitsPerSample == 32 &&
            (format->wFormatTag == WAVE_FORMAT_IEEE_FLOAT ||
             (format->wFormatTag == WAVE_FORMAT_EXTENSIBLE &&
              reinterpret_cast<WAVEFORMATEXTENSIBLE*>(format)->SubFormat.Data1 ==
                  WAVE_FORMAT_IEEE_FLOAT));
        if (isFloat) {
            sampleFormat = SampleFormat::Float32;
        } else if (format->wBitsPerSample == 16) {
            sampleFormat = SampleFormat::Pcm16;
        } else if (format->wBitsPerSample == 24) {
            sampleFormat = SampleFormat::Pcm24;
        } else if (format->wBitsPerSample == 32) {
            sampleFormat = SampleFormat::Pcm32;
        } else {
            supported = false;
            Wh_Log(L"Dynamic Pill: unsupported mix format %u-bit", format->wBitsPerSample);
        }
        channels = std::max<int>(1, format->nChannels);
        sampleRate = static_cast<float>(format->nSamplesPerSec);

        const DWORD streamFlags =
            AUDCLNT_STREAMFLAGS_LOOPBACK |
            (isProcess ? AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM |
                             AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY
                       : 0);
        HRESULT hr = supported ? attemptClient->Initialize(AUDCLNT_SHAREMODE_SHARED,
                                                           streamFlags, 1000000, 0, format,
                                                           nullptr)
                               : E_FAIL;
        if (SUCCEEDED(hr)) {
            hr = attemptClient->GetService(__uuidof(IAudioCaptureClient),
                                           attemptCapture.put_void());
        }
        if (SUCCEEDED(hr)) hr = attemptClient->Start();
        if (!isProcess) CoTaskMemFree(format);
        if (SUCCEEDED(hr)) {
            client = std::move(attemptClient);
            capture = std::move(attemptCapture);
            break;
        }

        if (isProcess) {
            Wh_Log(L"Dynamic Pill: process loopback init failed (0x%08lX), using system mix", hr);
            continue;
        }
        return;
    }
    if (!capture) return;

    constexpr float kFreqs[kBars] = {80, 250, 800, 2500, 7000};
    Biquad filters[kBars];
    float peaks[kBars] = {};
    for (int b = 0; b < kBars; ++b) filters[b].Design(kFreqs[b], sampleRate);

    ULONGLONG lastCheck = GetTickCount64();
    int emptyTicks = 0;

    while (!Signaled(g_stopEvent, 16) && Signaled(g_audioEvent)) {
        float energy[kBars] = {};
        size_t total = 0;
        UINT32 packet = 0;
        HRESULT hr;
        while (SUCCEEDED(hr = capture->GetNextPacketSize(&packet)) && packet > 0) {
            BYTE* data = nullptr;
            UINT32 frames = 0;
            DWORD flags = 0;
            if (FAILED(hr = capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) break;
            const bool silent = flags & AUDCLNT_BUFFERFLAGS_SILENT;
            for (UINT32 f = 0; f < frames; ++f) {
                float sample = 0;
                if (!silent) {
                    const size_t first = static_cast<size_t>(f) * channels;
                    for (int c = 0; c < channels; ++c) {
                        sample += ReadSample(data, first + c, sampleFormat);
                    }
                    sample /= channels;
                }
                for (int b = 0; b < kBars; ++b) {
                    const float y = filters[b].Process(sample);
                    energy[b] += y * y;
                }
            }
            total += frames;
            capture->ReleaseBuffer(frames);
        }
        if (FAILED(hr)) break;

        // Единичный пустой тик не должен заставлять полосы мигать.
        emptyTicks = total ? 0 : emptyTicks + 1;
        if (total || emptyTicks > 3) {
            // Авто-усиление: эквалайзер одинаково живой при любой громкости.
            for (int b = 0; b < kBars; ++b) {
                const float rms = total ? std::sqrt(energy[b] / total) : 0.0f;
                peaks[b] = std::fmax(std::fmax(rms, peaks[b] * 0.99f), 0.01f);
                const float level = Clamp01(rms / peaks[b]);
                // x^1.5 без std::pow: заметно дешевле в горячем цикле.
                g_levels[b] = rms < 0.0005f ? 0.0f : level * std::sqrt(level);
            }
        }

        if (GetTickCount64() - lastCheck > 2000) {
            lastCheck = GetTickCount64();
            // Плеер сменился — перезапускаемся на его новый процесс.
            if (g_targetPid.load() != targetPid) break;
            if (!isProcess && DeviceId(DefaultDevice(enumerator).get()) != deviceId) break;
        }
    }
    client->Stop();
    for (auto& level : g_levels) level = 0.0f;
}

unsigned __stdcall AudioThread(void*) {
    bool inited = false;
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        inited = true;
        winrt::com_ptr<IMMDeviceEnumerator> enumerator;
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                       __uuidof(IMMDeviceEnumerator), enumerator.put_void()))) {
            // Поток спит, пока эквалайзер не виден.
            const HANDLE events[] = {g_stopEvent, g_audioEvent};
            while (WaitForMultipleObjects(2, events, FALSE, INFINITE) == WAIT_OBJECT_0 + 1) {
                CaptureDefaultDevice(enumerator.get());
                // Пауза перед повтором, только если захват оборвался сам.
                if (Signaled(g_stopEvent, Signaled(g_audioEvent) ? 1000 : 0)) break;
            }
        }
    } catch (...) {
        Wh_Log(L"Dynamic Pill: audio thread failed");
    }
    if (inited) winrt::uninit_apartment();
    return 0;
}

// ─── Медиасессия Windows ────────────────────────────────────────────────────

// Ждёт WinRT-операцию не дольше timeout; при зависании отменяет её и бросает
// исключение, чтобы поток не блокировал выгрузку мода (и Проводник).
template <typename Op>
auto GetWithTimeout(Op const& op, std::chrono::seconds timeout = std::chrono::seconds(5)) {
    if (op.wait_for(timeout) != winrt::Windows::Foundation::AsyncStatus::Completed) {
        op.Cancel();
        throw winrt::hresult_error(HRESULT_FROM_WIN32(ERROR_TIMEOUT));
    }
    return op.GetResults();
}

ArtBytes ReadThumbnail(IRandomAccessStreamReference const& ref) {
    if (!ref) return nullptr;
    // Обложка не должна надолго останавливать опрос плеера — таймаут короче,
    // чем у остальных WinRT-ожиданий.
    constexpr auto kArtTimeout = std::chrono::seconds(2);
    auto stream = GetWithTimeout(ref.OpenReadAsync(), kArtTimeout);
    const uint64_t size64 = stream.Size();
    if (size64 == 0 || size64 > 8 * 1024 * 1024) return nullptr;
    const auto size = static_cast<uint32_t>(size64);
    auto buffer = GetWithTimeout(stream.ReadAsync(Buffer(size), size, InputStreamOptions::None),
                                 kArtTimeout);
    if (buffer.Length() == 0) return nullptr;
    auto bytes = std::make_shared<std::vector<BYTE>>(buffer.Length());
    DataReader::FromBuffer(buffer).ReadBytes(*bytes);
    return bytes;
}

// Будит интерфейс только при видимых изменениях.
void PublishMedia(Media next) {
    bool changed;
    {
        std::lock_guard<std::mutex> lock(g_mediaMutex);
        next.artVersion = g_media.artVersion + (next.art != g_media.art ? 1 : 0);
        changed = next.active != g_media.active || next.playing != g_media.playing ||
                  next.canSeek != g_media.canSeek || next.trackId != g_media.trackId ||
                  next.artVersion != g_media.artVersion || next.duration != g_media.duration ||
                  next.rate != g_media.rate || next.title != g_media.title ||
                  next.artist != g_media.artist ||
                  // Позиция на паузе: сравниваем с допуском, а не побитово.
                  (!next.playing && std::fabs(next.position - g_media.position) > 0.001);
        g_media = std::move(next);
    }
    if (changed) Notify(kMsgRefresh);
}

// Пустое состояние с новым trackId.
Media NextMedia(const Media& previous) {
    Media media;
    media.trackId = previous.trackId + 1;
    return media;
}

void PollSession(GlobalSystemMediaTransportControlsSession const& session, Media& state,
                 int& artRetries) {
    const auto props = GetWithTimeout(session.TryGetMediaPropertiesAsync());
    const auto info = session.GetPlaybackInfo();
    const auto timeline = session.GetTimelineProperties();
    if (!props || !info || !timeline) return;

    const std::wstring title{props.Title()};
    const std::wstring artist{props.Artist()};
    if (title != state.title || artist != state.artist) {
        state.title = title;
        state.artist = artist;
        state.art = nullptr;
        artRetries = kArtRetries;
        ++state.trackId;
    }
    if (artRetries > 0) {
        --artRetries;
        try {
            auto art = ReadThumbnail(props.Thumbnail());
            if (art) {
                // Сравниваем байты здесь, а не под мьютексом.
                if (!state.art || *art != *state.art) state.art = std::move(art);
                artRetries = 0;  // обложка получена — повторные чтения не нужны
            }
        } catch (...) {
            // Поток обложки завис или отказался: не пробуем снова, иначе
            // каждый цикл опроса плеера будет вставать на таймаут.
            artRetries = 0;
        }
    }

    state.active = true;
    state.playing = info.PlaybackStatus() ==
                    GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing;
    const auto controls = info.Controls();
    state.canSeek = controls && controls.IsPlaybackPositionEnabled();
    const auto rate = info.PlaybackRate();
    state.rate = rate ? rate.Value() : 1.0;

    const double start = timeline.StartTime().count() / 1e7;
    state.duration = timeline.EndTime().count() / 1e7 - start;
    state.position = timeline.Position().count() / 1e7 - start;
    state.stamp = GetTickCount64();
    if (state.playing) {
        const double age = std::chrono::duration<double>(
            winrt::clock::now() - timeline.LastUpdatedTime()).count();
        if (age > 0 && age < 86400) state.position += age * state.rate;
    }
    PublishMedia(state);
}

void ClearCommands() {
    std::lock_guard<std::mutex> lock(g_commandMutex);
    g_commands.clear();
}

// Выполняет накопленные команды по порядку. true, если что-то выполнено.
bool RunCommands(GlobalSystemMediaTransportControlsSession const& session) {
    std::deque<CommandRequest> pending;
    {
        std::lock_guard<std::mutex> lock(g_commandMutex);
        pending.swap(g_commands);
    }
    for (size_t i = 0; i < pending.size(); ++i) {
        // При перемотке в очередь попадает несколько seek'ов подряд —
        // выполняем только последний в серии, остальные он и так заменяет.
        if (pending[i].command == Command::Seek && i + 1 < pending.size() &&
            pending[i + 1].command == Command::Seek) {
            continue;
        }
        if (Signaled(g_stopEvent)) break;
        try {
            switch (pending[i].command) {
                case Command::Toggle: GetWithTimeout(session.TryTogglePlayPauseAsync()); break;
                case Command::Prev: GetWithTimeout(session.TrySkipPreviousAsync()); break;
                case Command::Next: GetWithTimeout(session.TrySkipNextAsync()); break;
                case Command::Seek: {
                    const auto timeline = session.GetTimelineProperties();
                    if (!timeline) break;
                    GetWithTimeout(session.TryChangePlaybackPositionAsync(
                        timeline.StartTime().count() +
                        static_cast<int64_t>(pending[i].seekTarget * 1e7)));
                    break;
                }
            }
        } catch (...) {
            // Одна неудачная команда не должна сбрасывать менеджер сессий.
        }
    }
    return !pending.empty();
}

// AUMID плеера → PID: у десктопных приложений это имя .exe,
// у пакетных — имя семейства пакета (полное имя пакета = семейство + "_" + ...).
DWORD FindProcessByAumid(const std::wstring& aumid) {
    if (aumid.empty()) return 0;
    std::wstring exe, packageFamily;
    const size_t bang = aumid.find(L'!');
    if (bang != std::wstring::npos) {
        packageFamily = aumid.substr(0, bang);
    } else {
        exe = aumid.substr(aumid.find_last_of(L"\\/") + 1);
    }

    const HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) return 0;
    DWORD pid = 0;
    PROCESSENTRY32W entry{sizeof(entry)};
    if (Process32FirstW(snapshot, &entry)) {
        do {
            if (!exe.empty()) {
                if (_wcsicmp(entry.szExeFile, exe.c_str()) == 0) {
                    pid = entry.th32ProcessID;
                    break;
                }
            } else {
                const HANDLE process =
                    OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, entry.th32ProcessID);
                if (process) {
                    UINT32 length = 0;
                    if (GetPackageFullName(process, &length, nullptr) ==
                        ERROR_INSUFFICIENT_BUFFER) {
                        std::wstring fullName(length, L'\0');
                        if (GetPackageFullName(process, &length, fullName.data()) ==
                                ERROR_SUCCESS &&
                            fullName.size() > packageFamily.size() &&
                            _wcsnicmp(fullName.c_str(), packageFamily.c_str(),
                                      packageFamily.size()) == 0 &&
                            fullName[packageFamily.size()] == L'_') {
                            pid = entry.th32ProcessID;
                            CloseHandle(process);
                            break;
                        }
                    }
                    CloseHandle(process);
                }
            }
        } while (Process32NextW(snapshot, &entry));
    }
    CloseHandle(snapshot);
    return pid;
}

unsigned __stdcall MediaThread(void*) {
    bool inited = false;
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        inited = true;
        GlobalSystemMediaTransportControlsSessionManager manager{nullptr};
        const HANDLE events[] = {g_stopEvent, g_commandEvent};
        Media state;  // собственная копия потока, g_media только публикуется
        std::wstring sessionId;
        DWORD sessionPid = 0;  // PID процесса плеера текущей сессии, 0 — не найден
        int artRetries = 0;
        ULONGLONG missingSince = 0;
        bool idle = false;  // сессии нет: опрашиваем редко, а не каждые 500 мс
        DWORD wait = 500;   // пауза между опросами (нужна и в условии цикла)
        do {
            try {
                if (!manager) {
                    manager = GetWithTimeout(
                        GlobalSystemMediaTransportControlsSessionManager::RequestAsync());
                }
                if (auto session = manager.GetCurrentSession()) {
                    missingSince = 0;
                    idle = false;
                    const std::wstring id{session.SourceAppUserModelId()};
                    if (id != sessionId) {
                        sessionId = id;
                        state = NextMedia(state);
                        artRetries = kArtRetries;
                        ClearCommands();  // команды старому плееру не нужны новому
                        sessionPid = FindProcessByAumid(id);
                    }
                    g_targetPid.store(g_playerOnly.load() ? sessionPid : 0);
                    // После команды выдерживаем 200 мс, чтобы плеер обновил
                    // состояние; если мод останавливают — выходим сразу.
                    if (RunCommands(session) && Signaled(g_stopEvent, 200)) break;
                    PollSession(session, state, artRetries);
                } else {
                    ClearCommands();
                    g_targetPid.store(0);
                    idle = true;
                    if (state.active) {
                        const ULONGLONG now = GetTickCount64();
                        if (!missingSince) {
                            missingSince = now;
                            state.position = state.PositionNow();
                            state.playing = state.canSeek = false;
                            PublishMedia(state);
                        } else if (now - missingSince >= kIdleAfterMs) {
                            state = NextMedia(state);
                            sessionId.clear();
                            PublishMedia(state);
                        }
                    }
                }
            } catch (...) {
                manager = nullptr;  // после сбоя медиаслужбы запрашиваем менеджер заново
            }
            // Пока островок скрыт, спим до его возвращения на экран.
            // Без активной сессии опрос реже: 500 мс нужно только чтобы ловить трек.
            wait = g_suspended ? INFINITE : (idle && !state.active) ? 2000 : 500;
        } while (WaitForMultipleObjects(2, events, FALSE, wait) != WAIT_OBJECT_0);
    } catch (...) {
        // Исключение не должно дойти до процедуры потока — это уронило бы Проводник.
        Wh_Log(L"Dynamic Pill: media thread failed");
    }
    if (inited) winrt::uninit_apartment();
    return 0;
}

// ─── Bluetooth: события подключения сопряжённых устройств ───────────────────

struct BluetoothEntry {
    std::wstring name;
    bool connected = false;
};

std::mutex g_bluetoothMutex;
std::map<std::wstring, BluetoothEntry> g_bluetoothDevices;  // по id устройства
std::wstring g_bluetoothName;  // последнее подключившееся
std::atomic<int> g_bluetoothCallbacks{0};

// Не даёт выгрузить мод, пока выполняется обработчик из пула потоков.
struct CallbackScope {
    CallbackScope() { ++g_bluetoothCallbacks; }
    ~CallbackScope() { --g_bluetoothCallbacks; }
};

void UpdateBluetoothDevice(const std::wstring& id, const std::wstring& name,
                           std::optional<bool> connected, bool announce) {
    {
        std::lock_guard<std::mutex> lock(g_bluetoothMutex);
        auto& device = g_bluetoothDevices[id];
        if (!name.empty()) device.name = name;
        if (!connected) return;
        // Наушники часто видны дважды (Classic и LE): уведомляем один раз.
        bool wasConnected = false;
        for (const auto& [otherId, other] : g_bluetoothDevices) {
            if (other.connected && other.name == device.name) wasConnected = true;
        }
        device.connected = *connected;
        if (!announce || wasConnected || !*connected || device.name.empty()) return;
        g_bluetoothName = device.name;
    }
    Notify(kMsgBluetooth);
}

class BluetoothWatch {
public:
    explicit BluetoothWatch(winrt::hstring const& selector) {
        static constexpr wchar_t kConnected[] = L"System.Devices.Aep.IsConnected";
        std::vector<winrt::hstring> properties{kConnected};
        watcher_ = DeviceInformation::CreateWatcher(
            selector, winrt::single_threaded_vector(std::move(properties)),
            DeviceInformationKind::AssociationEndpoint);

        // Уже подключённые при запуске устройства не объявляются.
        auto ready = std::make_shared<std::atomic<bool>>(false);
        added_ = watcher_.Added([ready](DeviceWatcher const&, DeviceInformation const& info) {
            CallbackScope scope;
            const bool connected = winrt::unbox_value_or<bool>(
                info.Properties().TryLookup(kConnected), false);
            UpdateBluetoothDevice(std::wstring{info.Id()}, std::wstring{info.Name()},
                                  connected, *ready);
        });
        updated_ = watcher_.Updated(
            [ready](DeviceWatcher const&, DeviceInformationUpdate const& update) {
                CallbackScope scope;
                std::optional<bool> connected;
                if (auto value = update.Properties().TryLookup(kConnected)) {
                    connected = winrt::unbox_value_or<bool>(value, false);
                }
                UpdateBluetoothDevice(std::wstring{update.Id()}, L"", connected, *ready);
            });
        removed_ = watcher_.Removed(
            [](DeviceWatcher const&, DeviceInformationUpdate const& update) {
                CallbackScope scope;
                std::lock_guard<std::mutex> lock(g_bluetoothMutex);
                g_bluetoothDevices.erase(std::wstring{update.Id()});
            });
        completed_ = watcher_.EnumerationCompleted(
            [ready](DeviceWatcher const&, winrt::Windows::Foundation::IInspectable const&) {
                *ready = true;
            });
        watcher_.Start();
    }

    ~BluetoothWatch() {
        try {
            watcher_.Stop();
            for (int i = 0; i < 200; ++i) {
                const auto status = watcher_.Status();
                if (status == DeviceWatcherStatus::Stopped ||
                    status == DeviceWatcherStatus::Aborted) {
                    break;
                }
                Sleep(10);
            }
        } catch (...) {
        }
        // Отписка тоже может бросить (например, при Aborted): исключение из
        // деструктора уронило бы процесс мода.
        try {
            watcher_.Added(added_);
            watcher_.Updated(updated_);
            watcher_.Removed(removed_);
            watcher_.EnumerationCompleted(completed_);
        } catch (...) {
        }
    }

private:
    DeviceWatcher watcher_{nullptr};
    winrt::event_token added_, updated_, removed_, completed_;
};

unsigned __stdcall BluetoothThread(void*) {
    bool inited = false;
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
        inited = true;
        try {
            BluetoothWatch classic(BluetoothDevice::GetDeviceSelectorFromPairingState(true));
            BluetoothWatch lowEnergy(BluetoothLEDevice::GetDeviceSelectorFromPairingState(true));
            WaitForSingleObject(g_stopEvent, INFINITE);
        } catch (...) {
            Wh_Log(L"Dynamic Pill: Bluetooth monitoring unavailable");
        }
        // Ждём завершения колбэков, но не бесконечно: зависший обработчик
        // не должен намертво блокировать выгрузку мода.
        for (int i = 0; i < 500 && g_bluetoothCallbacks > 0; ++i) Sleep(10);
        if (g_bluetoothCallbacks > 0) {
            Wh_Log(L"Dynamic Pill: bluetooth callbacks still running on unload");
        }
        {
            std::lock_guard<std::mutex> lock(g_bluetoothMutex);
            g_bluetoothDevices.clear();
        }
    } catch (...) {
        Wh_Log(L"Dynamic Pill: bluetooth thread failed");
    }
    if (inited) winrt::uninit_apartment();
    return 0;
}

// ─── Шрифты: Inter, иначе системный ─────────────────────────────────────────

struct Fonts {
    std::unique_ptr<PrivateFontCollection> files;
    std::unique_ptr<Font> title, artist, time, cardTitle, cardText;

    std::unique_ptr<FontFamily> Find(const std::vector<std::wstring>& names) const {
        for (const std::wstring& name : names) {
            for (const FontCollection* source :
                 {static_cast<const FontCollection*>(nullptr),
                  static_cast<const FontCollection*>(files.get())}) {
                auto family = std::make_unique<FontFamily>(name.c_str(), source);
                if (family->IsAvailable()) return family;
            }
        }
        return nullptr;
    }

    void Load() {
        Reset();  // сначала шрифты, потом коллекция, на которую они ссылаются

        // GDI+ не видит шрифты, установленные только для пользователя, — грузим их файлами.
        files = std::make_unique<PrivateFontCollection>();
        for (PCWSTR dir : {L"%LOCALAPPDATA%\\Microsoft\\Windows\\Fonts\\", L"%WINDIR%\\Fonts\\"}) {
            for (PCWSTR file : {L"Inter-Regular.ttf", L"Inter-SemiBold.ttf", L"Inter-Regular.otf",
                                L"Inter-SemiBold.otf", L"Inter_18pt-Regular.ttf",
                                L"Inter_18pt-SemiBold.ttf", L"SF-Pro-Text-Regular.otf",
                                L"SF-Pro-Text-Semibold.otf", L"SF-Pro-Display-Regular.otf",
                                L"SF-Pro-Display-Semibold.otf"}) {
                wchar_t path[MAX_PATH];
                ExpandEnvironmentStringsW((std::wstring(dir) + file).c_str(), path, MAX_PATH);
                if (GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES) files->AddFontFile(path);
            }
        }

        NONCLIENTMETRICSW metrics{};
        metrics.cbSize = sizeof(metrics);
        PCWSTR system = L"Segoe UI";
        if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(metrics), &metrics, 0)) {
            system = metrics.lfMessageFont.lfFaceName;
        }
        // Сначала шрифт из настройки, затем ближайшие по характеру гротески.
        std::vector<std::wstring> regularNames{L"Segoe UI Variable Text", L"Segoe UI Variable",
                                               system, L"Segoe UI"};
        std::vector<std::wstring> semiboldNames{L"Segoe UI Semibold"};
        if (g_cfg.fontFamily.empty()) {
            // Шрифт не выбран — вперёд идут шрифты в духе Apple (SF Pro).
            regularNames.insert(regularNames.begin(),
                                {L"SF Pro Text", L"SF Pro Display", L"SF Pro", L"Inter",
                                 L"Inter 18pt", L"Inter Variable"});
            semiboldNames.insert(semiboldNames.begin(),
                                 {L"SF Pro Text Semibold", L"SF Pro Display Semibold",
                                  L"SF Pro Semibold", L"Inter SemiBold",
                                  L"Inter 18pt SemiBold"});
        } else {
            // Полужирная вариация семейства: «Inter» → «Inter SemiBold».
            semiboldNames.insert(
                semiboldNames.begin(),
                {g_cfg.fontFamily + L" SemiBold", g_cfg.fontFamily + L" Semibold"});
            regularNames.insert(regularNames.begin(), g_cfg.fontFamily);
        }
        const auto regular = Find(regularNames);
        const auto semibold = Find(semiboldNames);
        const FontFamily* text = regular ? regular.get() : FontFamily::GenericSansSerif();
        const FontFamily* strong = semibold ? semibold.get() : text;

        title = std::make_unique<Font>(strong, 16.0f,
                                       semibold ? FontStyleRegular : FontStyleBold, UnitPixel);
        artist = std::make_unique<Font>(text, 13.5f, FontStyleRegular, UnitPixel);
        time = std::make_unique<Font>(text, 11.0f, FontStyleRegular, UnitPixel);
        cardTitle = std::make_unique<Font>(strong, 13.0f,
                                           semibold ? FontStyleRegular : FontStyleBold, UnitPixel);
        cardText = std::make_unique<Font>(text, 12.0f, FontStyleRegular, UnitPixel);
    }

    void Reset() {
        title.reset();
        artist.reset();
        time.reset();
        cardTitle.reset();
        cardText.reset();
        files.reset();
    }
};

// ─── Рисование ──────────────────────────────────────────────────────────────

// Пружина в духе SwiftUI: response 0.48, damping 0.88.
// Чуть мягче и без заметного перелёта — движение выглядит плавнее.
struct Spring {
    float value = 0, target = 0, velocity = 0;
    float epsilon = 0.002f;

    bool Settled() const {
        return std::fabs(target - value) < epsilon && std::fabs(velocity) < epsilon * 10;
    }

    void Step(float dt) {
        constexpr float omega = 2 * kPi / 0.48f;
        constexpr float damping = 1.76f;  // 2 * zeta, zeta = 0.88
        constexpr float h = 1.0f / 240.0f;
        for (float left = dt; left > 0; left -= h) {
            const float step = std::fmin(left, h);
            velocity += (omega * omega * (target - value) - damping * omega * velocity) * step;
            value += velocity * step;
        }
        if (Settled()) {
            value = target;
            velocity = 0;
        }
    }
};

void RoundRect(GraphicsPath& path, const RectF& r, float radius) {
    const float d = std::fmax(0.1f, std::fmin(radius * 2, std::fmin(r.Width, r.Height)));
    path.AddArc(r.X, r.Y, d, d, 180, 90);
    path.AddArc(r.GetRight() - d, r.Y, d, d, 270, 90);
    path.AddArc(r.GetRight() - d, r.GetBottom() - d, d, d, 0, 90);
    path.AddArc(r.X, r.GetBottom() - d, d, d, 90, 90);
    path.CloseFigure();
}

void FillRound(Graphics& g, const RectF& r, float radius, const Color& color) {
    GraphicsPath path;
    RoundRect(path, r, radius);
    SolidBrush brush(color);
    g.FillPath(&brush, &path);
}

Color Rgba(float alpha, BYTE r, BYTE g, BYTE b) {
    return Color(static_cast<BYTE>(Clamp01(alpha) * 255), r, g, b);
}

Color White(float alpha) { return Rgba(alpha, 255, 255, 255); }

std::wstring FormatTime(double seconds, bool remaining) {
    const int t = static_cast<int>(std::fmax(0.0, seconds));
    wchar_t buf[32];
    if (t >= 3600) {
        swprintf_s(buf, L"%d:%02d:%02d", t / 3600, t / 60 % 60, t % 60);
    } else {
        swprintf_s(buf, L"%d:%02d", t / 60, t % 60);
    }
    return remaining ? std::wstring(L"−") + buf : buf;
}

// Время меняется раз в секунду, а DrawString дёргается на каждом кадре:
// держим последнюю строку и не аллоцируем память в цикле отрисовки.
struct TimeCache {
    int key = -1;
    std::wstring text;
};

std::wstring& FormatTimeCached(double seconds, bool remaining, TimeCache& cache) {
    const int whole = static_cast<int>(std::fmax(0.0, seconds));
    const int key = whole * 2 + (remaining ? 1 : 0);
    if (cache.key != key) {
        cache.key = key;
        cache.text = FormatTime(whole, remaining);
    }
    return cache.text;
}

struct Layout {
    RectF art, title, artist, wave, track, prev, play, next;
    float timeW;  // место под подписи времени по бокам шкалы

    Layout(const RectF& p, bool hours) : timeW(hours ? 56.0f : 44.0f) {
        constexpr float m = 22;
        art = RectF(p.X + m, p.Y + m, 60, 60);
        wave = RectF(p.GetRight() - m - 22, art.Y + 19, 22, 22);
        const float textX = art.GetRight() + 14;
        const float textW = wave.X - textX - 12;
        title = RectF(textX, art.Y + 11, textW, 20);
        artist = RectF(textX, art.Y + 32, textW, 19);

        const float controlsY = p.GetBottom() - 34;
        const float trackY = (art.GetBottom() + controlsY - 18) / 2 + 2;
        track = RectF(p.X + m + timeW, trackY - 3, p.Width - 2 * (m + timeW), 6);

        const float cx = p.X + p.Width / 2;
        auto button = [&](float x) { return RectF(x - 22, controlsY - 22, 44, 44); };
        prev = button(cx - 66);
        play = button(cx);
        next = button(cx + 66);
    }

    Zone HitTest(const PointF& pt) const {
        RectF seek = track;
        seek.Inflate(0, 19);  // зона 44 px по HIG (6 + 19 сверху + 19 снизу)
        if (prev.Contains(pt)) return Zone::Prev;
        if (play.Contains(pt)) return Zone::Play;
        if (next.Contains(pt)) return Zone::Next;
        if (seek.Contains(pt)) return Zone::Track;
        return Zone::None;
    }
};

// Значки уведомлений рисуются в квадрате 26×26 с левым верхним углом (x, y).
// level — заряд батареи 0..1, t — прогресс появления 0..1.
void DrawBatteryIcon(Graphics& g, float x, float y, float alpha, float level, float t) {
    // Корпус 26×14, заливка по реальному заряду, молния по центру.
    const RectF body(x - 1, y + 6, 26, 14);
    GraphicsPath outline;
    RoundRect(outline, body, 4.5f);
    Pen border(White(alpha * 0.45f), 1.3f);
    g.DrawPath(&border, &outline);
    FillRound(g, RectF(body.GetRight() + 1.8f, y + 10.5f, 2.2f, 5), 1.1f, White(alpha * 0.45f));

    const float eased = 1 - (1 - t) * (1 - t) * (1 - t);
    const float width = (body.Width - 4.4f) * std::fmax(0.18f, level) * eased;
    if (width > 0.5f) {
        FillRound(g, RectF(body.X + 2.2f, body.Y + 2.2f, width, body.Height - 4.4f), 2.6f,
                  Rgba(alpha, 48, 209, 88));
    }

    const float cx = body.X + body.Width / 2, cy = body.Y + body.Height / 2;
    const PointF points[] = {PointF(cx + 1.8f, cy - 9),   PointF(cx - 4.8f, cy + 1.2f),
                             PointF(cx - 0.6f, cy + 1.2f), PointF(cx - 1.8f, cy + 9),
                             PointF(cx + 4.8f, cy - 1.2f), PointF(cx + 0.6f, cy - 1.2f)};
    GraphicsPath bolt;
    bolt.AddPolygon(points, 6);
    Pen gap(Rgba(alpha, 0, 0, 0), 2.6f);  // чёрный зазор отделяет молнию от заливки
    gap.SetLineJoin(LineJoinRound);
    g.DrawPath(&gap, &bolt);
    SolidBrush brush(White(alpha));
    g.FillPath(&brush, &bolt);
}

void DrawBluetoothIcon(Graphics& g, float x, float y, float alpha) {
    SolidBrush circle(Rgba(alpha, 10, 132, 255));
    g.FillEllipse(&circle, x, y, 26.0f, 26.0f);
    Pen pen(White(alpha), 1.8f);
    pen.SetLineJoin(LineJoinRound);
    pen.SetStartCap(LineCapRound);
    pen.SetEndCap(LineCapRound);
    const PointF rune[] = {PointF(x + 8.5f, y + 8.8f),  PointF(x + 17.5f, y + 17.2f),
                           PointF(x + 13, y + 21.2f),   PointF(x + 13, y + 4.8f),
                           PointF(x + 17.5f, y + 8.8f), PointF(x + 8.5f, y + 17.2f)};
    g.DrawLines(&pen, rune, 6);
}

void DrawLeafIcon(Graphics& g, float x, float y, float alpha) {
    GraphicsPath leaf;
    leaf.AddBezier(x + 4, y + 20, x + 3, y + 6, x + 14, y + 2, x + 23, y + 4);
    leaf.AddBezier(x + 23, y + 4, x + 23, y + 17, x + 14, y + 24, x + 4, y + 20);
    SolidBrush brush(Rgba(alpha, 48, 209, 88));
    g.FillPath(&brush, &leaf);
    Pen vein(Rgba(alpha * 0.86f, 0, 100, 35), 1.2f);
    vein.SetStartCap(LineCapRound);
    vein.SetEndCap(LineCapRound);
    g.DrawLine(&vein, x + 6, y + 20, x + 19, y + 7);
}

void DrawBellIcon(Graphics& g, float x, float y, float alpha) {
    Pen pen(White(alpha), 1.8f);
    pen.SetStartCap(LineCapRound);
    pen.SetEndCap(LineCapRound);
    GraphicsPath bell;
    bell.AddBezier(x + 7, y + 17, x + 7, y + 14, x + 7, y + 5, x + 13, y + 5);
    bell.AddBezier(x + 13, y + 5, x + 19, y + 5, x + 19, y + 14, x + 19, y + 17);
    g.DrawPath(&pen, &bell);
    g.DrawLine(&pen, x + 5, y + 18, x + 21, y + 18);
    g.DrawArc(&pen, RectF(x + 10, y + 19, 6, 5), 0, 180);
    FillRound(g, RectF(x + 11.2f, y + 2.5f, 3.6f, 3.6f), 1.8f, White(alpha));
}

// Значок «вперёд»; для «назад» direction = -1.
void DrawSkip(Graphics& g, float cx, float cy, float direction, const Color& color, float scale) {
    const GraphicsState state = g.Save();
    g.TranslateTransform(cx, cy);
    g.ScaleTransform(scale, scale);
    SolidBrush brush(color);
    Pen round(color, 2.0f);
    round.SetLineJoin(LineJoinRound);
    for (float offset : {-10.0f, 0.0f}) {
        const PointF triangle[] = {PointF(direction * (offset + 1), -6),
                                   PointF(direction * (offset + 10), 0),
                                   PointF(direction * (offset + 1), 6)};
        g.FillPolygon(&brush, triangle, 3);
        g.DrawPolygon(&round, triangle, 3);
    }
    g.Restore(state);
}

void DrawPlayPause(Graphics& g, float cx, float cy, bool playing, const Color& color,
                   float scale) {
    const GraphicsState state = g.Save();
    g.TranslateTransform(cx, cy);
    g.ScaleTransform(scale, scale);
    if (playing) {
        FillRound(g, RectF(-9, -12, 7, 24), 0.8f, color);
        FillRound(g, RectF(2, -12, 7, 24), 0.8f, color);
    } else {
        const PointF triangle[] = {PointF(-6, -10), PointF(10, 0), PointF(-6, 10)};
        SolidBrush brush(color);
        Pen round(color, 2.5f);
        round.SetLineJoin(LineJoinRound);
        g.FillPolygon(&brush, triangle, 3);
        g.DrawPolygon(&round, triangle, 3);
    }
    g.Restore(state);
}

// ─── Интерфейс ──────────────────────────────────────────────────────────────

class Island {
public:
    void Run() {
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        GdiplusStartupInput input;
        ULONG_PTR token = 0;
        if (GdiplusStartup(&token, &input, nullptr) != Ok) return;

        HMODULE module = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(&Island::WndProc), &module);

        WNDCLASSW wc{};
        wc.lpfnWndProc = WndProc;
        wc.hInstance = module;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.lpszClassName = L"DynamicPillPlayer";
        bool registered = false;
        try {
            fonts_.Load();
            registered = RegisterClassW(&wc) != 0;
            if (registered) {
                CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE,
                                wc.lpszClassName, L"", WS_POPUP, 0, 0, 1, 1,
                                nullptr, nullptr, module, this);
                if (hwnd_) {
                    RunWindow();
                    DestroyWindow(hwnd_);
                    hwnd_ = nullptr;
                } else {
                    Wh_Log(L"Dynamic Pill: CreateWindowExW failed (%lu)", GetLastError());
                }
            } else {
                Wh_Log(L"Dynamic Pill: RegisterClassW failed (%lu)", GetLastError());
            }
        } catch (...) {
            // Исключение не должно дойти до потока — это уронило бы Проводник.
            Wh_Log(L"Dynamic Pill: UI run failed");
            g_hwnd = nullptr;
            if (hwnd_) {
                DestroyWindow(hwnd_);
                hwnd_ = nullptr;
            }
        }
        if (registered) UnregisterClassW(wc.lpszClassName, module);

        // Все объекты GDI+ нужно освободить до GdiplusShutdown.
        ReleaseSurface();
        artwork_.reset();
        cache_.reset();
        cacheValid_ = false;
        fonts_.Reset();
        GdiplusShutdown(token);
    }

private:
    HWND hwnd_ = nullptr;
    Fonts fonts_;
    Spring width_{0, 0, 0, 0.05f}, height_{0, 0, 0, 0.05f}, expand_;
    bool expanded_ = false, hover_ = false, hidden_ = false, dirty_ = true, wasDown_ = false;
    bool pressed_ = false;   // левая кнопка нажата именно над островком
    bool dragging_ = false;  // идёт перемотка: мышь сжата над шкалой прогресса
    double dragTarget_ = 0;  // позиция под курсором, с
    ULONGLONG lastSeekAt_ = 0;  // когда отправляли последний Seek при перетаскивании
    Zone hoverZone_ = Zone::None;

    // Плавная подсветка кнопок: prev, play, next. 0..1, сглаживается по времени.
    float glow_[3] = {};
    float scale_ = 1;
    Spring knob_;  // ползунок перемотки: 0 — скрыт, 1 — виден

    // Состояние медиа с точки зрения интерфейса
    bool mediaShown_ = false;  // false = idle
    bool playing_ = false;
    bool seekable_ = false;  // есть перемотка — для ползунка шкалы
    unsigned trackId_ = 0;
    ULONGLONG stoppedSince_ = 0;

    // Уведомление
    NotificationKind notification_ = NotificationKind::None;
    bool expandedBeforeNotification_ = false;
    ULONGLONG notificationStart_ = 0, notificationUntil_ = 0;
    ULONGLONG reduceFadeT0_ = 0;  // старта кроссфейда Reduce Motion (0 — нет перехода)
    HPOWERNOTIFY saverNotify_ = nullptr, sourceNotify_ = nullptr;
    bool onAc_ = false, onAcKnown_ = false;
    bool saver_ = false, saverKnown_ = false;
    int batteryPercent_ = -1;  // -1 = неизвестно
    std::wstring deviceName_;

    // Анимации значков
    ULONGLONG playTransitionStart_ = 0;
    Zone skipZone_ = Zone::None;
    ULONGLONG skipStart_ = 0;

    float levels_[kBars] = {};
    std::unique_ptr<Bitmap> artwork_;
    unsigned artVersion_ = 0;
    int artSize_ = 0;
    int artDecodeTries_ = 0;   // попытки декодирования текущей обложки
    bool artDecodeDone_ = false;
    Color accent_{255, 255, 255, 255};
    TimeCache elapsed_, remaining_;

    // Статичный слой раскрытого плеера: обложка, текст, кнопки, тень и обводка.
    // Всё это меняется только вместе с треком, поэтому перерисовываем его
    // лишь при смене состояния, а каждый кадр добавляем только анимацию.
    struct CacheKey {
        unsigned trackId = 0, artVersion = 0, fontVersion = 0;
        int artSize = 0, left = 0, width = 0, height = 0;
        float scale = 0;
        bool active = false, playing = false, border = false, hours = false;

        bool operator==(const CacheKey& other) const {
            return trackId == other.trackId && artVersion == other.artVersion &&
                   fontVersion == other.fontVersion && artSize == other.artSize &&
                   left == other.left && width == other.width && height == other.height &&
                   scale == other.scale && active == other.active && playing == other.playing &&
                   border == other.border && hours == other.hours;
        }
    };
    std::unique_ptr<Bitmap> cache_;
    CacheKey cacheKey_{};
    int cacheWidth_ = 0, cacheHeight_ = 0;
    bool cacheValid_ = false;
    unsigned fontVersion_ = 0;

    HDC dc_ = nullptr;
    HBITMAP bitmap_ = nullptr;
    HGDIOBJ oldBitmap_ = nullptr;
    void* bits_ = nullptr;
    std::unique_ptr<Bitmap> surface_;  // обёртка GDI+ над bits_, живёт с холстом
    SIZE size_{};
    LONG originX_ = 0;  // левый край окна внутри холста, px
    RECT monitor_{};    // монитор, на котором сейчас показан островок
    ULONGLONG lastTopmost_ = 0;          // последнее «поднятие» над окнами
    ULONGLONG lastFullscreenCheck_ = 0;  // последнее решение о фуллскрине

    bool Notifying() const { return notification_ != NotificationKind::None; }

    bool GlowIdle() const {
        return glow_[0] < 0.004f && glow_[1] < 0.004f && glow_[2] < 0.004f;
    }

    // Подсветка кнопок догоняет курсор, а не включается мгновенно.
    // Экспоненциальное сглаживание не зависит от частоты кадров.
    bool UpdateGlow(float dt) {
        const float k = 1.0f - std::exp(-kGlowSpeed * dt);
        bool moving = false;
        for (int i = 0; i < 3; ++i) {
            const Zone zone = i == 0 ? Zone::Prev : i == 1 ? Zone::Play : Zone::Next;
            const float target = hoverZone_ == zone ? 1.0f : 0.0f;
            if (glow_[i] == target) continue;
            const float next = glow_[i] + (target - glow_[i]) * k;
            // Остаток меньше 2% не виден — защёлкиваем ровно в цель,
            // иначе подсветка навсегда осталась бы «чуть живой».
            glow_[i] = std::fabs(target - next) < 0.02f ? target : next;
            moving = true;
        }
        return moving;
    }

    // Островок центрируется на мониторе под курсором — так он появляется там,
    // где сейчас работает пользователь, а не только на первом экране.
    void RefreshScreenMetrics() {
        POINT cursor{};
        const HMONITOR monitor =
            GetCursorPos(&cursor) ? MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY) : nullptr;
        MONITORINFO info{};
        info.cbSize = sizeof(info);
        if (monitor && GetMonitorInfoW(monitor, &info)) {
            monitor_ = info.rcMonitor;
        } else {
            monitor_ = RECT{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
        }
    }

    void RunWindow() {
        RefreshScreenMetrics();
        RefreshReduceMotion();
        scale_ = GetDpiForWindow(hwnd_) / 96.0f;
        // Настройки могли смениться до создания окна — применяем их сейчас.
        if (g_settingsDirty.exchange(false)) {
            LoadSettings();
            fonts_.Load();
            ++fontVersion_;
        }
        ResetSprings();
        g_hwnd = hwnd_;
        saverNotify_ = RegisterPowerSettingNotification(hwnd_, &kGuidPowerSaving,
                                                        DEVICE_NOTIFY_WINDOW_HANDLE);
        sourceNotify_ = RegisterPowerSettingNotification(hwnd_, &kGuidPowerSource,
                                                         DEVICE_NOTIFY_WINDOW_HANDLE);
        RefreshPowerSource();
        ShowWindow(hwnd_, SW_SHOWNOACTIVATE);
        try {
            Loop();
        } catch (...) {
            Wh_Log(L"Dynamic Pill: UI loop failed");
        }
        g_hwnd = nullptr;
        ResetEvent(g_audioEvent);
        if (saverNotify_) UnregisterPowerSettingNotification(saverNotify_);
        if (sourceNotify_) UnregisterPowerSettingNotification(sourceNotify_);
    }

    // ── Размеры и состояния ────────────────────────────────────────────────

    float CollapsedWidth() const { return mediaShown_ ? g_cfg.compactW + 8.0f : 70.0f; }
    float CollapsedHeight() const {
        return mediaShown_ ? g_cfg.compactH : g_cfg.compactH * 0.5f;
    }

    float NotificationWidth() const {
        const float desired = std::fmax(CollapsedWidth() + 112.0f, 260.0f);
        const float upper = std::fmax(CollapsedWidth() + 20.0f, g_cfg.expandedW - 12.0f);
        return std::fmin(desired, upper);
    }
    float NotificationHeight() const {
        return std::fmin(g_cfg.compactH + 30.0f, std::fmax(52.0f, g_cfg.expandedH - 12.0f));
    }

    void ResetSprings() {
        width_.value = width_.target = CollapsedWidth();
        height_.value = height_.target = CollapsedHeight();
        expand_ = {};
        expanded_ = false;
        UpdateTargets();
    }

    void UpdateTargets() {
        if (Notifying()) {
            width_.target = NotificationWidth();
            height_.target = NotificationHeight();
            expand_.target = 0;
        } else if (expanded_) {
            width_.target = g_cfg.expandedW;
            height_.target = g_cfg.expandedH;
            expand_.target = 1;
        } else {
            const float grow = hover_ ? (mediaShown_ ? 1.0f : 0.5f) : 0.0f;
            width_.target = CollapsedWidth() + 8.0f * grow;
            height_.target = CollapsedHeight() + 2.0f * grow;
            expand_.target = 0;
        }
        dirty_ = true;
    }

    void SetExpanded(bool expanded) {
        if (Notifying()) return;
        dragging_ = false;
        expanded_ = expanded;
        hoverZone_ = Zone::None;
        UpdateTargets();
    }

    void ShowNotification(NotificationKind kind) {
        if (!Notifying()) expandedBeforeNotification_ = expanded_;
        notification_ = kind;
        notificationStart_ = GetTickCount64();
        notificationUntil_ = notificationStart_ + kNotificationMs;
        expanded_ = false;
        hover_ = false;
        dragging_ = false;
        hoverZone_ = Zone::None;
        UpdateTargets();
    }

    void RefreshPowerSource() {
        // Дубли событий отсеиваются сравнением с предыдущим состоянием (onAc_),
        // поэтому отдельный таймерный дебаунс не нужен и не глотает настоящие события.
        SYSTEM_POWER_STATUS status{};
        if (!GetSystemPowerStatus(&status) || status.ACLineStatus > 1) return;
        const bool onAc = status.ACLineStatus == 1;
        batteryPercent_ = status.BatteryLifePercent <= 100 ? status.BatteryLifePercent : -1;
        if (onAcKnown_ && onAc && !onAc_) ShowNotification(NotificationKind::Charging);
        onAc_ = onAc;
        onAcKnown_ = true;
    }

    void OnPowerSetting(const POWERBROADCAST_SETTING& setting) {
        if (IsEqualGUID(setting.PowerSetting, kGuidPowerSource)) {
            RefreshPowerSource();
        } else if (IsEqualGUID(setting.PowerSetting, kGuidPowerSaving) &&
                   setting.DataLength >= sizeof(DWORD)) {
            const bool enabled = *reinterpret_cast<const DWORD*>(setting.Data) != 0;
            if (saverKnown_ && enabled != saver_) {
                ShowNotification(enabled ? NotificationKind::PowerSaverOn
                                         : NotificationKind::PowerSaverOff);
            }
            saver_ = enabled;
            saverKnown_ = true;
        }
    }

    // ── Поверхность и обложка ──────────────────────────────────────────────

    // Видимый (анимируемый) прямоугольник островка.
    RectF PillRect() const {
        const float canvasW = size_.cx / scale_;
        return RectF((canvasW - width_.value) / 2, kPad, width_.value, height_.value);
    }

    // Прямоугольник для проверки курсора: по целевому размеру, а не по анимируемому.
    // Это даёт гистерезис: при наведении цель растёт, и курсор на краю не вызывает дрожание.
    RectF HitRect() const {
        const float canvasW = size_.cx / scale_;
        return RectF((canvasW - width_.target) / 2, kPad, width_.target, height_.target);
    }

    Layout CurrentLayout(double duration) const {
        const float canvasW = size_.cx / scale_;
        // По конечному размеру: содержимое не «ездит» во время анимации.
        return Layout(RectF((canvasW - g_cfg.expandedW) / 2, kPad,
                            g_cfg.expandedW, g_cfg.expandedH),
                      duration >= 3600);
    }

    // Поверхность выделяется один раз под самый большой размер островка.
    bool EnsureSurface() {
        const float w = std::fmax(g_cfg.expandedW, g_cfg.compactW + 16) + 2 * kPad;
        const float h = std::fmax(g_cfg.expandedH, g_cfg.compactH + 30) + 2 * kPad;
        const SIZE need{static_cast<LONG>(std::ceil(w * scale_)),
                        static_cast<LONG>(std::ceil(h * scale_))};
        if (bits_ && need.cx == size_.cx && need.cy == size_.cy) return true;

        ReleaseSurface();
        BITMAPINFO info{};
        info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
        info.bmiHeader.biWidth = need.cx;
        info.bmiHeader.biHeight = -need.cy;
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        dc_ = CreateCompatibleDC(nullptr);
        if (!dc_) return false;
        bitmap_ = CreateDIBSection(dc_, &info, DIB_RGB_COLORS, &bits_, nullptr, 0);
        if (!bitmap_) {
            ReleaseSurface();
            return false;
        }
        oldBitmap_ = SelectObject(dc_, bitmap_);
        size_ = need;
        // Обёртка GDI+ создаётся один раз вместе с холстом, а не в каждом кадре.
        surface_ = std::make_unique<Bitmap>(need.cx, need.cy, need.cx * 4,
                                            PixelFormat32bppPARGB, static_cast<BYTE*>(bits_));
        if (!surface_ || surface_->GetLastStatus() != Ok) {
            ReleaseSurface();
            return false;
        }
        cacheValid_ = false;  // размеры холста изменились
        return true;
    }

    void ReleaseSurface() {
        surface_.reset();  // обёртка не должна переживать освобождённые биты
        if (oldBitmap_) SelectObject(dc_, oldBitmap_);
        if (bitmap_) DeleteObject(bitmap_);
        if (dc_) DeleteDC(dc_);
        dc_ = nullptr;
        bitmap_ = nullptr;
        oldBitmap_ = nullptr;
        bits_ = nullptr;
        size_ = {};
    }

    // ── Кэш статичного слоя ────────────────────────────────────────────────

    CacheKey BuildCacheKey(const Media& media, LONG left, const SIZE& visible) const {
        CacheKey key;
        key.trackId = media.trackId;
        key.artVersion = artVersion_;
        key.fontVersion = fontVersion_;
        key.artSize = artSize_;
        key.left = left;
        key.width = visible.cx;
        key.height = visible.cy;
        key.scale = scale_;
        key.active = media.active;
        key.playing = media.playing;
        key.border = g_cfg.border;
        key.hours = media.duration >= 3600;  // влияет только на раскладку шкалы
        return key;
    }

    // Сохраняет видимую полосу холста в отдельный снимок.
    void SaveCache(Bitmap& surface, LONG left, const SIZE& visible) {
        if (visible.cx <= 0 || visible.cy <= 0) return;
        if (!cache_ || cacheWidth_ != visible.cx || cacheHeight_ != visible.cy) {
            cache_.reset();
            cache_ = std::make_unique<Bitmap>(visible.cx, visible.cy, PixelFormat32bppPARGB);
            if (!cache_ || cache_->GetLastStatus() != Ok) {
                cache_.reset();
                cacheValid_ = false;
                return;
            }
            cacheWidth_ = visible.cx;
            cacheHeight_ = visible.cy;
        }
        Graphics snapshot(cache_.get());
        snapshot.SetCompositingMode(CompositingModeSourceCopy);
        const Rect dest(0, 0, visible.cx, visible.cy);
        // Status — enum, поэтому сравниваем с Ok, а не через FAILED().
        if (snapshot.DrawImage(&surface, dest, left, 0, visible.cx, visible.cy, UnitPixel) !=
            Ok) {
            cacheValid_ = false;
            return;
        }
        cacheValid_ = true;
    }

    // Декодирует обложку сразу в нужный размер, а не уменьшает 256 px в каждом кадре.
    void UpdateArtwork(const Media& media) {
        const int target = std::clamp(static_cast<int>(std::ceil(60 * scale_)), 64, 256);
        if (media.artVersion != artVersion_ || target != artSize_) {
            artVersion_ = media.artVersion;
            artSize_ = target;
            artwork_.reset();
            accent_ = Color(255, 255, 255, 255);
            artDecodeTries_ = 0;
            artDecodeDone_ = false;
        }
        if (artDecodeDone_ || artDecodeTries_ >= 3) return;
        // Байтов пока нет: считаем работу законченной: новая версия artVersion
        // (обложка пришла позже названия) разбудит нас заново.
        if (!media.art || media.art->empty()) {
            artDecodeDone_ = true;
            return;
        }
        // Сбой декодирования повторяем несколько раз, но не каждый кадр.
        ++artDecodeTries_;

        HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, media.art->size());
        if (!memory) return;
        void* data = GlobalLock(memory);
        if (!data) {
            GlobalFree(memory);
            return;
        }
        memcpy(data, media.art->data(), media.art->size());
        GlobalUnlock(memory);

        winrt::com_ptr<IStream> stream;
        if (FAILED(CreateStreamOnHGlobal(memory, TRUE, stream.put()))) {
            GlobalFree(memory);
            return;
        }
        Bitmap source(stream.get());
        if (source.GetLastStatus() != Ok) return;

        // Квадрат по центру, без растягивания.
        const int w = static_cast<int>(source.GetWidth());
        const int h = static_cast<int>(source.GetHeight());
        const int side = std::min(w, h);
        if (side <= 0) return;

        artwork_ = std::make_unique<Bitmap>(target, target, PixelFormat32bppPARGB);
        if (artwork_->GetLastStatus() != Ok) {
            artwork_.reset();
            return;
        }
        {
            // Graphics живёт только в этом блоке: к LockBits все операции уже записаны.
            Graphics g(artwork_.get());
            g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
            ImageAttributes edges;
            edges.SetWrapMode(WrapModeTileFlipXY);  // без полупрозрачной каймы
            g.DrawImage(&source, Rect(0, 0, target, target), (w - side) / 2, (h - side) / 2,
                        side, side, UnitPixel, &edges);
            g.Flush(FlushIntentionSync);
        }
        artDecodeDone_ = true;
        PickAccent();
    }

    // Цвет эквалайзера берётся из обложки.
    // Пиксели читаются одним LockBits: GetPixel на каждый вызов слишком медленный.
    void PickAccent() {
        if (!artwork_) return;
        const Rect region(0, 0, artSize_, artSize_);
        BitmapData data{};
        // В SDK Windhawk LockBits принимает указатель, а не ссылку.
        if (artwork_->LockBits(&region, ImageLockModeRead, PixelFormat32bppPARGB, &data) != Ok) {
            return;
        }
        double r = 0, g = 0, b = 0, total = 0;
        const int step = std::max(1, artSize_ / 16);
        for (int y = step / 2; y < artSize_; y += step) {
            const BYTE* row = static_cast<const BYTE*>(data.Scan0) +
                              static_cast<size_t>(y) * data.Stride;
            for (int x = step / 2; x < artSize_; x += step) {
                const BYTE* px = row + static_cast<size_t>(x) * 4;
                const int blue = px[0], green = px[1], red = px[2];
                const int hi = std::max({red, green, blue});
                const int lo = std::min({red, green, blue});
                const double weight = (hi - lo) * static_cast<double>(hi);
                r += red * weight;
                g += green * weight;
                b += blue * weight;
                total += weight;
            }
        }
        artwork_->UnlockBits(&data);
        if (total <= 0) return;
        r /= total;
        g /= total;
        b /= total;
        const double boost = 255.0 / std::fmax(1.0, std::fmax(r, std::fmax(g, b)));
        accent_ = Color(255, static_cast<BYTE>(r * boost), static_cast<BYTE>(g * boost),
                        static_cast<BYTE>(b * boost));
    }

    // ── Отрисовка ──────────────────────────────────────────────────────────

    void DrawArtwork(Graphics& g, const RectF& r, float alpha) {
        const float radius = r.Width * 0.235f;
        if (artwork_) {
            // Кисть-текстура даёт сглаженные углы, в отличие от SetClip.
            ColorMatrix matrix = {{{1, 0, 0, 0, 0}, {0, 1, 0, 0, 0}, {0, 0, 1, 0, 0},
                                   {0, 0, 0, alpha, 0}, {0, 0, 0, 0, 1}}};
            ImageAttributes attributes;
            attributes.SetColorMatrix(&matrix);
            TextureBrush brush(artwork_.get(), Rect(0, 0, artSize_, artSize_), &attributes);
            brush.TranslateTransform(r.X, r.Y);
            brush.ScaleTransform(r.Width / artSize_, r.Height / artSize_);
            GraphicsPath path;
            RoundRect(path, r, radius);
            g.FillPath(&brush, &path);
            return;
        }
        FillRound(g, r, radius, Rgba(alpha, 44, 44, 46));
        const float u = r.Width / 20;
        SolidBrush note(White(alpha * 0.5f));
        Pen stem(White(alpha * 0.5f), u * 1.3f);
        g.FillEllipse(&note, r.X + 6 * u, r.Y + 12 * u, 4.5f * u, 3.5f * u);
        g.DrawLine(&stem, r.X + 10 * u, r.Y + 14 * u, r.X + 10 * u, r.Y + 5 * u);
        g.DrawLine(&stem, r.X + 10 * u, r.Y + 5.5f * u, r.X + 14 * u, r.Y + 7.5f * u);
    }

    void DrawWave(Graphics& g, const RectF& r, float alpha) {
        const float barW = r.Width * 0.12f;
        const float gap = (r.Width - kBars * barW) / (kBars - 1);
        const Color color = Rgba(alpha, accent_.GetR(), accent_.GetG(), accent_.GetB());
        // Один путь и одна кисть на все полосы вместо пяти пар на кадр.
        GraphicsPath bars;
        for (int i = 0; i < kBars; ++i) {
            const float h = barW + (r.Height * 0.85f - barW) * levels_[i];
            const RectF bar(r.X + i * (barW + gap), r.Y + (r.Height - h) / 2, barW, h);
            RoundRect(bars, bar, barW / 2);
        }
        SolidBrush brush(color);
        g.FillPath(&brush, &bars);
    }

    void DrawCompact(Graphics& g, const RectF& pill, float alpha) {
        const float side = pill.Height * 0.68f;
        const float margin = (pill.Height - side) / 2 + 1;
        const float y = pill.Y + (pill.Height - side) / 2;
        if (pill.Width > side * 2 + margin * 3) {
            DrawArtwork(g, RectF(pill.X + margin + 3.0f, y, side, side), alpha);
        }
        const float waveSize = side * 0.72f;
        DrawWave(g, RectF(pill.GetRight() - margin - waveSize,
                          pill.Y + (pill.Height - waveSize) / 2, waveSize, waveSize),
                 alpha);
    }

    void DrawControls(Graphics& g, const Layout& l, bool playing, float alpha, ULONGLONG now) {
        const RectF* buttons[3] = {&l.prev, &l.play, &l.next};
        for (int i = 0; i < 3; ++i) {
            if (glow_[i] < 0.004f) continue;
            SolidBrush highlight(White(alpha * 0.12f * glow_[i]));
            g.FillEllipse(&highlight, *buttons[i]);
        }

        const Color color = White(alpha);
        const float cy = l.play.Y + 22;

        // Старый значок сжимается, новый вырастает из того же центра.
        float iconScale = 1.0f;
        bool iconPlaying = playing;
        if (playTransitionStart_ && now - playTransitionStart_ < kPlayIconMs) {
            const float t = static_cast<float>(now - playTransitionStart_) / kPlayIconMs;
            auto ease = [](float x) { return x * x * (3.0f - 2.0f * x); };
            if (t < 0.45f) {
                iconPlaying = !playing;
                iconScale = 1.0f - 0.42f * ease(t / 0.45f);
            } else {
                iconScale = 0.58f + 0.42f * ease((t - 0.45f) / 0.55f);
            }
        }
        DrawPlayPause(g, l.play.X + 22, cy, iconPlaying, color, iconScale);

        // Короткий отклик на нажатие кнопок перехода.
        float press = 1.0f;
        if (skipStart_ && now - skipStart_ < kSkipIconMs) {
            press = 1.0f - 0.12f * std::sin(kPi * (now - skipStart_) / kSkipIconMs);
        }
        DrawSkip(g, l.prev.X + 22, cy, -1, color, skipZone_ == Zone::Prev ? press : 1.0f);
        DrawSkip(g, l.next.X + 22, cy, 1, color, skipZone_ == Zone::Next ? press : 1.0f);
    }

    void DrawNotification(Graphics& g, ULONGLONG now) {
        // Появление чуть позже начала роста, чтобы края островка не резали содержимое.
        const float fadeIn = Smooth01((static_cast<float>(now - notificationStart_) - 80) / 260);
        const float fadeOut =
            now < notificationUntil_
                ? 1.0f
                : Smooth01(1.0f - static_cast<float>(now - notificationUntil_) / kNotificationFadeMs);
        const float alpha = fadeIn * fadeOut;
        if (alpha <= 0) return;

        // Раскладка по конечному размеру и без масштабирования: ровные края и текст.
        const float width = NotificationWidth();
        const RectF card((size_.cx / scale_ - width) / 2, kPad, width, NotificationHeight());
        const float iconX = card.X + 18, centerY = card.Y + card.Height / 2;
        const float iconY = centerY - 13;

        std::wstring title, subtitle;
        switch (notification_) {
            case NotificationKind::Charging:
                DrawBatteryIcon(g, iconX, iconY, alpha,
                                batteryPercent_ < 0 ? 1.0f : batteryPercent_ / 100.0f,
                                Smooth01(static_cast<float>(now - notificationStart_) /
                                         kNotificationIntroMs));
                title = IsRussianUi() ? L"Зарядка" : L"Charging";
                subtitle = batteryPercent_ < 0
                               ? (IsRussianUi() ? L"Подключено к питанию" : L"Plugged in")
                               : (IsRussianUi() ? L"Заряд " : L"Battery ") +
                                     std::to_wstring(batteryPercent_) + L"%";
                break;
            case NotificationKind::PowerSaverOn:
            case NotificationKind::PowerSaverOff:
                DrawLeafIcon(g, iconX, iconY, alpha);
                title = IsRussianUi() ? L"Энергосбережение" : L"Battery saver";
                subtitle = notification_ == NotificationKind::PowerSaverOn
                               ? (IsRussianUi() ? L"Включено" : L"On")
                               : (IsRussianUi() ? L"Выключено" : L"Off");
                break;
            case NotificationKind::Bluetooth:
                DrawBluetoothIcon(g, iconX, iconY, alpha);
                title = deviceName_;
                subtitle = IsRussianUi() ? L"Подключено" : L"Connected";
                break;
            case NotificationKind::Test:
                DrawBellIcon(g, iconX, iconY, alpha);
                title = IsRussianUi() ? L"Проверка уведомлений" : L"Test notification";
                subtitle = IsRussianUi() ? L"Тестовая карточка острова" : L"Island test card";
                break;
            case NotificationKind::None:
                return;
        }

        const GraphicsState state = g.Save();
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        StringFormat format(StringFormat::GenericTypographic());
        format.SetFormatFlags(StringFormatFlagsNoWrap);
        format.SetTrimming(StringTrimmingEllipsisCharacter);
        SolidBrush primary(White(alpha)), secondary(White(alpha * 0.6f));
        const float textX = card.X + 58, textW = card.Width - 74;
        g.DrawString(title.c_str(), -1, fonts_.cardTitle.get(),
                     RectF(textX, centerY - 16, textW, 17), &format, &primary);
        g.DrawString(subtitle.c_str(), -1, fonts_.cardText.get(),
                     RectF(textX, centerY + 2, textW, 16), &format, &secondary);
        g.Restore(state);
    }

    // drawStatic — обложка, подписи, фон шкалы и кнопки; drawDynamic — то,
    // что меняется каждый кадр: эквалайзер, заполнение шкалы и время.
    void DrawExpanded(Graphics& g, const Media& media, float alpha, ULONGLONG now,
                      bool drawStatic, bool drawDynamic) {
        const GraphicsState state = g.Save();
        g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        const Layout l = CurrentLayout(media.duration);
        StringFormat format(StringFormat::GenericTypographic());
        format.SetFormatFlags(StringFormatFlagsNoWrap);
        format.SetTrimming(StringTrimmingEllipsisCharacter);
        SolidBrush primary(White(alpha)), secondary(White(alpha * 0.6f));

        if (drawStatic) {
            DrawArtwork(g, l.art, alpha);
            PCWSTR title = !media.active
                            ? (IsRussianUi() ? L"Не воспроизводится" : L"Nothing playing")
                            : media.title.empty()
                                  ? (IsRussianUi() ? L"Без названия" : L"No title")
                                  : media.title.c_str();
            PCWSTR artist = media.active
                                ? media.artist.c_str()
                                : (IsRussianUi() ? L"Включите музыку или видео"
                                                 : L"Play some music or video");
            g.DrawString(title, -1, fonts_.title.get(), l.title, &format, &primary);
            g.DrawString(artist, -1, fonts_.artist.get(), l.artist, &format, &secondary);
        }

        if (drawDynamic && media.playing) DrawWave(g, l.wave, alpha);

        const double position = media.PositionNow();
        const float progress =
            media.duration > 0 ? Clamp01(static_cast<float>(position / media.duration)) : 0;
        RectF track = l.track;
        if (hoverZone_ == Zone::Track && media.canSeek) track.Inflate(0, 1.5f);
        if (drawStatic) FillRound(g, track, track.Height / 2, White(alpha * 0.2f));
        if (drawDynamic && progress > 0) {
            FillRound(g, RectF(track.X, track.Y, track.Width * progress, track.Height),
                      track.Height / 2, White(alpha * 0.9f));
        }
        // Ползунок перемотки появляется под курсором — как в плеерах Apple.
        if (drawDynamic && knob_.value > 0.01f && media.duration > 0) {
            const float cx = track.X + track.Width * progress;
            const float cy = track.Y + track.Height / 2;
            const float knobRadius = 6.0f * Clamp01(knob_.value);
            SolidBrush knobBrush(White(alpha * Clamp01(knob_.value)));
            g.FillEllipse(&knobBrush, cx - knobRadius, cy - knobRadius,
                          knobRadius * 2, knobRadius * 2);
        }

        if (drawDynamic && media.duration > 0) {
            const float y = l.track.Y - 5;
            format.SetLineAlignment(StringAlignmentCenter);
            g.DrawString(FormatTimeCached(position, false, elapsed_).c_str(), -1, fonts_.time.get(),
                         RectF(l.track.X - l.timeW, y, l.timeW - 6, 16), &format, &secondary);
            format.SetAlignment(StringAlignmentFar);
            g.DrawString(FormatTimeCached(media.duration - position, true, remaining_).c_str(), -1,
                         fonts_.time.get(),
                         RectF(l.track.GetRight() + 4, y, l.timeW - 4, 16), &format, &secondary);
        }

        if (drawStatic) DrawControls(g, l, media.playing, alpha, now);
        g.Restore(state);
    }

    void Render() {
        if (!EnsureSurface()) return;
        Media media;
        {
            std::lock_guard<std::mutex> lock(g_mediaMutex);
            media = g_media;
        }
        UpdateArtwork(media);

        // Обновляется только область вокруг островка, а не весь холст.
        const RectF pill = PillRect();
        const LONG left = std::max<LONG>(0, std::floor((pill.X - kPad) * scale_));
        const LONG right =
            std::min<LONG>(size_.cx, std::ceil((pill.GetRight() + kPad) * scale_));
        SIZE visible{right - left,
                     std::min<LONG>(size_.cy, std::ceil((pill.GetBottom() + kPad) * scale_))};

        const float e = Clamp01(expand_.value);
        const ULONGLONG now = GetTickCount64();
        // Reduce Motion: движение отключено — новое состояние проявляется
        // кроссфейдом за kReduceFadeMs (HIG «Уменьшить движение»).
        float motionFade = 1.0f;
        if (reduceFadeT0_ != 0 && ReduceMotionEnabled() &&
            now - reduceFadeT0_ < kReduceFadeMs) {
            motionFade = Smooth01(Clamp01(static_cast<float>(now - reduceFadeT0_) /
                                          static_cast<float>(kReduceFadeMs)));
        }
        const float compactAlpha =
            (Notifying() ? 0.0f : 1.0f - Smooth01(e * 4)) * motionFade;
        const float radius =
            Notifying() ? pill.Height / 2
                        : std::fmax(0.0f, std::fmin(pill.Height / 2, 48.0f) -
                                              (mediaShown_ ? 2.0f * compactAlpha : 0.0f));

        // Статику кэшируем только в полностью раскрытом и неподвижном виде:
        // анимация раскрытия, hover и анимации значков меняют кадр целиком.
        const bool cacheable = expanded_ && !Notifying() && expand_.Settled() && !hover_ &&
                               hoverZone_ == Zone::None && !playTransitionStart_ &&
                               !skipStart_ && GlowIdle() && motionFade >= 1.0f;
        const CacheKey key = BuildCacheKey(media, left, visible);
        const bool useCache = cacheable && cacheValid_ && key == cacheKey_;

        if (!surface_) return;  // холст не создался — кадр пропускаем
        Graphics g(surface_.get());

        // Очищаем только видимую полосу: Clear заливал бы весь холст.
        if (auto* pixels = static_cast<BYTE*>(bits_); pixels && visible.cx > 0) {
            const LONG cy = std::min<LONG>(visible.cy, size_.cy);
            for (LONG y = 0; y < cy; ++y) {
                std::memset(pixels + static_cast<size_t>(y) * size_.cx * 4 + left * 4, 0,
                            static_cast<size_t>(visible.cx) * 4);
            }
        }

        if (useCache) {
            // Кэш — уже готовый кадр: копируем пиксель в пиксель, без масштаба.
            g.SetInterpolationMode(InterpolationModeNearestNeighbor);
            g.SetPixelOffsetMode(PixelOffsetModeHalf);
            g.DrawImage(cache_.get(), left, 0, cacheWidth_, cacheHeight_);
        }

        g.ScaleTransform(scale_, scale_);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.SetPixelOffsetMode(PixelOffsetModeHalf);
        g.SetInterpolationMode(InterpolationModeHighQualityBicubic);
        g.SetTextRenderingHint(TextRenderingHintAntiAlias);

        GraphicsPath body;
        RoundRect(body, pill, radius);

        if (useCache) {
            // Поверх готовой статики — только то, что живёт каждый кадр.
            g.SetClip(&body);
            DrawExpanded(g, media, 1.0f, now, /*drawStatic=*/false, /*drawDynamic=*/true);
            g.ResetClip();
        } else {
            // Тень только у раскрытого плеера, чтобы не перехватывать клики в покое.
            // Один путь и кисть на все слои: раньше на каждый кадр шло 12 объектов GDI+.
            if (e > 0.01f) {
                SolidBrush shadowBrush(Color(static_cast<BYTE>(4 * e), 0, 0, 0));
                // Один путь на все двенадцать слоёв: пересоздание путей каждый
                // кадр анимации заметно дороже, чем Reset().
                GraphicsPath path;
                for (int i = 12; i > 0; --i) {
                    RectF shadow = pill;
                    shadow.Inflate(i * 2.0f, i * 2.0f);
                    shadow.Y += 5;
                    path.Reset();
                    RoundRect(path, shadow, radius + i * 2.0f);
                    g.FillPath(&shadowBrush, &path);
                }
            }
            FillRound(g, pill, radius, Color(255, 0, 0, 0));

            g.SetClip(&body);
            if (mediaShown_ && compactAlpha > 0) DrawCompact(g, pill, compactAlpha);
            if (Notifying()) {
                DrawNotification(g, now);
            } else if (const float alpha = Smooth01((e - 0.35f) / 0.65f) * motionFade;
                       alpha > 0) {
                // Если кадр пойдёт в кэш, динамику (время, шкалу, эквалайзер) не рисуем:
                // в снимок должна попасть только статика.
                DrawExpanded(g, media, alpha, now, /*drawStatic=*/true,
                             /*drawDynamic=*/!cacheable);
            }
            g.ResetClip();

            if (g_cfg.border) {
                RectF edge = pill;
                edge.Inflate(-0.5f, -0.5f);
                GraphicsPath outline;
                RoundRect(outline, edge, radius - 0.5f);
                Pen hairline(White(0.18f + 0.10f * Smooth01(e)), 1.0f);
                g.DrawPath(&hairline, &outline);
            }

            if (cacheable) {
                g.Flush(FlushIntentionFlush);  // сначала дописываем статику в DIB
                SaveCache(*surface_, left, visible);
                cacheKey_ = key;
                // Динамика рисуется уже после снимка, поверх чистой статики.
                g.SetClip(&body);
                DrawExpanded(g, media, 1.0f, now, /*drawStatic=*/false, /*drawDynamic=*/true);
                g.ResetClip();
            }
        }
        g.Flush(FlushIntentionFlush);

        POINT source{left, 0};
        const LONG monitorW = monitor_.right - monitor_.left;
        POINT destination{monitor_.left + (monitorW - size_.cx) / 2 + left,
                          monitor_.top +
                              static_cast<LONG>(std::lround((g_cfg.top - kPad) * scale_))};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
        UpdateLayeredWindow(hwnd_, nullptr, &destination, &visible, dc_, &source, 0, &blend,
                            ULW_ALPHA);
        originX_ = left;
        dirty_ = false;
    }

    // ── Ввод ───────────────────────────────────────────────────────────────

    void Send(Command command, double seekTarget = 0) {
        {
            std::lock_guard<std::mutex> lock(g_commandMutex);
            if (g_commands.size() >= 32) g_commands.pop_front();
            g_commands.push_back({command, seekTarget});
        }
        SetEvent(g_commandEvent);
    }

    // Обновляет цель перемотки и оптимистичное состояние под курсором.
    // Мьютексы g_mediaMutex и g_commandMutex не вкладываются друг в друга.
    void UpdateDrag(const PointF& pt) {
        double target;
        {
            std::lock_guard<std::mutex> lock(g_mediaMutex);
            const Layout l = CurrentLayout(g_media.duration);
            target = Clamp01((pt.X - l.track.X) / l.track.Width) * g_media.duration;
            g_media.position = target;
            g_media.stamp = GetTickCount64();
        }
        dragTarget_ = target;
        dirty_ = true;
        const ULONGLONG now = GetTickCount64();
        if (now - lastSeekAt_ >= 400) {  // не заваливаем плеер запросами
            lastSeekAt_ = now;
            Send(Command::Seek, target);
        }
    }

    void FinishDrag() {
        dragging_ = false;
        lastSeekAt_ = 0;
        Send(Command::Seek, dragTarget_);  // финальный точный seek
        dirty_ = true;
    }

    void OnClick(const PointF& pt) {
        if (Notifying()) return;
        const bool inside = HitRect().Contains(pt);
        if (!inside || !expanded_) {
            SetExpanded(inside);
            return;
        }

        Command command = Command::Toggle;
        double seekTarget = 0;
        Zone zone;
        {
            std::lock_guard<std::mutex> lock(g_mediaMutex);
            const Layout l = CurrentLayout(g_media.duration);
            zone = l.HitTest(pt);
            if (zone != Zone::None) {
                if (!g_media.active) return;
                // Сразу показываем результат, не дожидаясь опроса плеера.
                const double position = g_media.PositionNow();
                switch (zone) {
                    case Zone::Track:
                        if (!g_media.canSeek || g_media.duration <= 0) return;
                        command = Command::Seek;
                        seekTarget = Clamp01((pt.X - l.track.X) / l.track.Width) *
                                     g_media.duration;
                        g_media.position = seekTarget;
                        break;
                    case Zone::Play:
                        command = Command::Toggle;
                        g_media.position = position;
                        g_media.playing = !g_media.playing;
                        break;
                    default:
                        command = zone == Zone::Prev ? Command::Prev : Command::Next;
                        g_media.position = position;
                        break;
                }
                g_media.stamp = GetTickCount64();
            }
        }
        if (zone == Zone::None) {
            SetExpanded(false);
            return;
        }
        if (zone == Zone::Prev || zone == Zone::Next) {
            skipZone_ = zone;
            skipStart_ = GetTickCount64();
        }
        Send(command, seekTarget);
        dirty_ = true;
    }

    PointF ToCanvas(LPARAM lParam) const {
        return PointF((static_cast<short>(LOWORD(lParam)) + originX_) / scale_,
                      static_cast<short>(HIWORD(lParam)) / scale_);
    }

    void OnMouseMove(const PointF& pt) {
        if (dragging_) {
            UpdateDrag(pt);
        } else {
            const bool inside = HitRect().Contains(pt);
            Zone zone = Zone::None;
            if (expanded_) {
                std::lock_guard<std::mutex> lock(g_mediaMutex);
                zone = CurrentLayout(g_media.duration).HitTest(pt);
            }
            if (inside != hover_ || zone != hoverZone_) {
                hover_ = inside;
                hoverZone_ = zone;
                UpdateTargets();
            }
        }
        TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd_, 0};
        TrackMouseEvent(&track);
    }

    LRESULT Handle(UINT msg, WPARAM wParam, LPARAM lParam) {
        switch (msg) {
            case WM_MOUSEACTIVATE:
                return MA_NOACTIVATE;
            case WM_LBUTTONDOWN:
                // Клик засчитывается, только если и нажатие, и отпускание были над островком.
                pressed_ = true;
                SetCapture(hwnd_);
                // Нажатие на шкалу прогресса сразу начинает перемотку.
                if (!Notifying() && expanded_) {
                    const PointF pt = ToCanvas(lParam);
                    bool onTrack = false;
                    {
                        std::lock_guard<std::mutex> lock(g_mediaMutex);
                        onTrack = g_media.active && g_media.canSeek && g_media.duration > 0 &&
                                  CurrentLayout(g_media.duration).HitTest(pt) == Zone::Track;
                    }
                    if (onTrack) {
                        dragging_ = true;
                        // Ближайший seek — только через паузу троттлинга или по отпусканию.
                        lastSeekAt_ = GetTickCount64();
                        UpdateDrag(pt);
                    }
                }
                return 0;
            case WM_LBUTTONUP: {
                const bool wasPressed = pressed_;
                const bool wasDragging = dragging_;
                pressed_ = false;
                if (GetCapture() == hwnd_) ReleaseCapture();
                if (wasDragging) {
                    FinishDrag();  // перемотка завершается точным seek
                } else if (wasPressed) {
                    OnClick(ToCanvas(lParam));
                }
                return 0;
            }
            case WM_CAPTURECHANGED:
                pressed_ = false;
                dragging_ = false;  // захват потерян — перемотку прерываем
                return 0;
            case WM_MBUTTONUP:
                // Тест — только по самому островку, а не по прозрачному полю вокруг.
                if (!Notifying() && HitRect().Contains(ToCanvas(lParam))) {
                    ShowNotification(NotificationKind::Test);
                }
                return 0;
            case WM_MOUSEMOVE:
                OnMouseMove(ToCanvas(lParam));
                return 0;
            case WM_MOUSELEAVE:
                hover_ = false;
                hoverZone_ = Zone::None;
                UpdateTargets();
                return 0;
            case WM_POWERBROADCAST:
                if (wParam == PBT_APMPOWERSTATUSCHANGE) {
                    RefreshPowerSource();
                } else if (wParam == PBT_POWERSETTINGCHANGE && lParam) {
                    OnPowerSetting(*reinterpret_cast<const POWERBROADCAST_SETTING*>(lParam));
                }
                return TRUE;
            case kMsgBluetooth:
                {
                    std::lock_guard<std::mutex> lock(g_bluetoothMutex);
                    deviceName_ = g_bluetoothName;
                }
                ShowNotification(NotificationKind::Bluetooth);
                return 0;
            case kMsgSettings:
                g_settingsDirty = false;
                LoadSettings();
                ResetSprings();
                fonts_.Load();
                ++fontVersion_;  // шрифт мог смениться
                cacheValid_ = false;
                dirty_ = true;
                return 0;
            case WM_SETTINGCHANGE:
                // Reduce Motion мог смениться любым системным изменением.
                RefreshReduceMotion();
                // Это сообщение приходит часто; шрифты перечитываем только когда нужно.
                if (wParam != SPI_SETNONCLIENTMETRICS) break;
                [[fallthrough]];
            case WM_FONTCHANGE:
                fonts_.Load();
                ++fontVersion_;  // шрифты в кэше устарели
                cacheValid_ = false;
                dirty_ = true;
                return 0;
            case WM_DISPLAYCHANGE:
                RefreshScreenMetrics();
                dirty_ = true;
                return 0;
            case WM_DPICHANGED:
                scale_ = HIWORD(wParam) / 96.0f;
                dirty_ = true;
                return 0;
            case kMsgRefresh:
                dirty_ = true;
                return 0;
        }
        return DefWindowProcW(hwnd_, msg, wParam, lParam);
    }

    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        if (msg == WM_NCCREATE) {
            auto* self = static_cast<Island*>(
                reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
            self->hwnd_ = hwnd;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
        }
        auto* self = reinterpret_cast<Island*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        return self ? self->Handle(msg, wParam, lParam)
                    : DefWindowProcW(hwnd, msg, wParam, lParam);
    }

    // ── Главный цикл ───────────────────────────────────────────────────────

    // Нажатие мимо раскрытого плеера сворачивает его.
    void CheckOutsideClick() {
        if (!expanded_) {
            wasDown_ = false;  // в свёрнутом виде опрашивать клавиатуру не нужно
            return;
        }
        const bool down = (GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON)) & 0x8000;
        POINT cursor;
        if (down && !wasDown_ && expanded_ && GetCursorPos(&cursor) &&
            WindowFromPoint(cursor) != hwnd_) {
            SetExpanded(false);
        }
        wasDown_ = down;
    }

    // Энергосберегающий режим на время полноэкранного приложения.
    void SetHidden(bool hidden) {
        hidden_ = hidden;
        g_suspended = hidden;
        playTransitionStart_ = skipStart_ = 0;
        if (hidden) {
            SetExpanded(false);
            hover_ = false;
            pressed_ = false;
            ShowWindow(hwnd_, SW_HIDE);
            ResetEvent(g_audioEvent);
            for (float& level : levels_) level = 0;
            // Освобождаем буферы; при возврате они создаются заново.
            ReleaseSurface();
            artwork_.reset();
            artSize_ = 0;
            cache_.reset();  // кэш тоже не нужен, пока островок скрыт
            cacheValid_ = false;
        } else {
            SetEvent(g_commandEvent);  // будим поток медиа
            lastTopmost_ = 0;          // вернуть окно поверх сразу
            lastFullscreenCheck_ = 0;  // и проверить режим немедленно
            RefreshScreenMetrics();    // курсор мог переехать на другой монитор
            UpdateTargets();
            for (Spring* spring : {&width_, &height_, &expand_}) {
                spring->value = spring->target;
                spring->velocity = 0;
            }
            Render();  // сначала свежий кадр, потом показ
            ShowWindow(hwnd_, SW_SHOWNOACTIVATE);
        }
    }

    void UpdateVisibility(ULONGLONG now) {
        // DPI может смениться и без WM_DPICHANGED — сверяемся раз в полсекунды.
        const float dpi = GetDpiForWindow(hwnd_) / 96.0f;
        if (dpi > 0 && dpi != scale_) {
            scale_ = dpi;
            dirty_ = true;
        }
        // Проверка фуллскрина дорога (shell-вызов), поэтому реже, чем отрисовка.
        if (now - lastFullscreenCheck_ >= kFullscreenCheckMs) {
            lastFullscreenCheck_ = now;
            QUERY_USER_NOTIFICATION_STATE state{};
            const bool fullscreen =
                g_cfg.hideFullscreen && SUCCEEDED(SHQueryUserNotificationState(&state)) &&
                (state == QUNS_BUSY || state == QUNS_RUNNING_D3D_FULL_SCREEN ||
                 state == QUNS_PRESENTATION_MODE);
            if (fullscreen != hidden_) SetHidden(fullscreen);
        }
        // Поднимаем над другими topmost-окнами редко, а не каждый тик.
        if (!hidden_ && now - lastTopmost_ >= 3000) {
            lastTopmost_ = now;
            SetWindowPos(hwnd_, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        }
    }

    void UpdateNotification(ULONGLONG now) {
        if (!Notifying() || now < notificationUntil_ + kNotificationFadeMs) return;
        notification_ = NotificationKind::None;
        expanded_ = expandedBeforeNotification_ && !hidden_;
        UpdateTargets();
    }

    void UpdateMediaState(ULONGLONG now) {
        bool active, playing, canSeek;
        unsigned trackId;
        {
            std::lock_guard<std::mutex> lock(g_mediaMutex);
            active = g_media.active;
            playing = active && g_media.playing;
            trackId = g_media.trackId;
            canSeek = g_media.canSeek && g_media.duration > 0;
        }
        seekable_ = canSeek;
        if (playing || trackId != trackId_) stoppedSince_ = 0;
        if (!playing && !stoppedSince_) stoppedSince_ = now;
        trackId_ = trackId;

        if (playing != playing_) {
            playing_ = playing;
            playTransitionStart_ = expanded_ ? now : 0;
            dirty_ = true;
        }
        const bool shown = active && (playing || now - stoppedSince_ < kIdleAfterMs);
        if (shown != mediaShown_) {
            mediaShown_ = shown;
            UpdateTargets();
        }
    }

    // true, пока значок анимируется; после окончания запрашивает финальный кадр.
    bool Animating(ULONGLONG& start, ULONGLONG duration, ULONGLONG now) {
        if (!start) return false;
        if (now - start < duration) return true;
        start = 0;
        dirty_ = true;
        return false;
    }

    // Быстрый подъём и мягкий спад полос.
    bool UpdateLevels(float dt) {
        bool moving = false;
        for (int i = 0; i < kBars; ++i) {
            const float target = playing_ ? g_levels[i].load() : 0.0f;
            const float speed = target > levels_[i] ? 24.0f : 8.0f;
            const float step = (target - levels_[i]) * (1 - std::exp(-speed * dt));
            levels_[i] += step;
            if (std::fabs(step) > 0.001f) moving = true;
        }
        return moving;
    }

    void Loop() {
        LARGE_INTEGER frequency, last;
        QueryPerformanceFrequency(&frequency);
        QueryPerformanceCounter(&last);
        ULONGLONG lastVisibility = 0;
        DWORD timeout = 0;
        bool moving = false;
        for (;;) {
            if (MsgWaitForMultipleObjects(1, &g_stopEvent, FALSE, timeout, QS_ALLINPUT) ==
                WAIT_OBJECT_0) {
                return;
            }
            MSG msg;
            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) DispatchMessageW(&msg);

            const ULONGLONG now = GetTickCount64();
            if (hidden_ || now - lastVisibility >= 500) {
                lastVisibility = now;
                UpdateVisibility(now);
            }
            UpdateNotification(now);

            if (hidden_) {
                // Пока скрыты, просыпаемся раз в полсекунды; сама проверка
                // фуллскрина дополнительно ограничена kFullscreenCheckMs.
                moving = false;
                timeout = 500;
                continue;
            }

            CheckOutsideClick();
            UpdateMediaState(now);
            if (playing_ && !Notifying()) {
                SetEvent(g_audioEvent);
            } else {
                ResetEvent(g_audioEvent);
            }

            // GetTickCount64 слишком груб (~16 мс) для плавной анимации.
            LARGE_INTEGER counter;
            QueryPerformanceCounter(&counter);
            const float elapsed =
                static_cast<float>(counter.QuadPart - last.QuadPart) / frequency.QuadPart;
            last = counter;
            // После простоя не делаем скачок на первом кадре.
            const float dt = std::fmin(elapsed, moving ? 0.05f : 1.0f / 60);

            knob_.target = (hoverZone_ == Zone::Track && seekable_) ? 1.0f : 0.0f;
            if (ReduceMotionEnabled()) {
                // Reduce Motion (HIG): геометрия сразу в конечном положении,
                // без пружины; кроссфейд 150 мс считает Render по reduceFadeT0_.
                if (expand_.value != expand_.target) reduceFadeT0_ = now;
                width_.value = width_.target;
                height_.value = height_.target;
                expand_.value = expand_.target;
                knob_.value = knob_.target;
            } else {
                width_.Step(dt);
                height_.Step(dt);
                expand_.Step(dt);
                knob_.Step(dt);
            }
            const bool springs = !width_.Settled() || !height_.Settled() || !expand_.Settled() ||
                                 !knob_.Settled();
            const bool glow = UpdateGlow(dt);
            const bool playIcon = Animating(playTransitionStart_, kPlayIconMs, now);
            const bool skipIcon = Animating(skipStart_, kSkipIconMs, now);
            const bool waving = UpdateLevels(dt);
            const bool card = Notifying() && (now - notificationStart_ < kNotificationIntroMs ||
                                              now >= notificationUntil_);
            const bool reduceFade = reduceFadeT0_ != 0 && now - reduceFadeT0_ < kReduceFadeMs;
            const bool fast = springs || glow || playIcon || skipIcon || card || reduceFade;
            moving = fast || waving;

            if (dirty_ || moving || (playing_ && expanded_)) Render();

            // В раскрытом виде опрашиваем чаще, чтобы не пропускать клики мимо.
            timeout = fast ? 15 : expanded_ ? 20 : waving ? 30 : 100;
        }
    }
};

unsigned __stdcall UiThread(void*) {
    bool inited = false;
    try {
        winrt::init_apartment(winrt::apartment_type::single_threaded);
        inited = true;
        Island island;
        island.Run();
    } catch (...) {
        Wh_Log(L"Dynamic Pill: UI thread failed");
        // Окно могло пережить падение потока — убираем его, чтобы не
        // осталось сообщение в WndProc с висячим указателем на Island.
        if (HWND hwnd = g_hwnd.exchange(nullptr)) DestroyWindow(hwnd);
    }
    if (inited) winrt::uninit_apartment();
    return 0;
}

void Shutdown() {
    if (g_stopEvent) SetEvent(g_stopEvent);
    for (HANDLE& thread : g_threads) {
        if (!thread) continue;
        // Ждём до конца: выгрузка мода при живом потоке уронит Проводник.
        // Зависание исключено: все WinRT-ожидания в потоках ограничены таймаутом.
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
        thread = nullptr;
    }
    for (HANDLE* handle : {&g_stopEvent, &g_commandEvent, &g_audioEvent}) {
        if (*handle) CloseHandle(*handle);
        *handle = nullptr;
    }
}

}  // namespace

BOOL WhTool_ModInit() {
    LoadSettings();
    g_stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_commandEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_audioEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    bool ok = g_stopEvent && g_commandEvent && g_audioEvent;
    if (ok) {
        const _beginthreadex_proc_type procs[] = {UiThread, MediaThread, AudioThread,
                                                  BluetoothThread};
        for (int i = 0; i < 4 && ok; ++i) {
            g_threads[i] = reinterpret_cast<HANDLE>(
                _beginthreadex(nullptr, 0, procs[i], nullptr, 0, nullptr));
            ok = g_threads[i] != nullptr;
        }
    }
    if (!ok) Shutdown();
    return ok;
}

void WhTool_ModUninit() {
    Shutdown();
}

void WhTool_ModSettingsChanged() {
    g_settingsDirty = true;  // окна ещё может не быть — применим в RunWindow
    Notify(kMsgSettings);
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

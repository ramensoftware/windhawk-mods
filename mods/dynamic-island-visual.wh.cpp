// ==WindhawkMod==
// @id              dynamic-island-visual
// @name            Dynamic Island (Complete Edition)
// @name:ru-RU      Dynamic Island (Полная версия)
// @description     Native Windows 11 Dynamic Island with SMTC media & synced lyrics, weather, audio mixer, system monitor, clipboard/screenshot studio, notifications, calendar, and customizable HUDs
// @description:ru-RU Полноценный Dynamic Island для Windows 11: медиа и тексты песен, погода, микшер звука, мониторинг ПК, полка скриншотов и буфера, календарь, уведомления и гибкие настройки
// @version         1.0.0
// @author          Kirmaster26533
// @github          https://github.com/Kirmaster26533
// @license         MIT
// @include         windhawk.exe
// @compilerOptions -ld2d1 -ldwrite -lgdi32 -luser32 -ldwmapi -lole32 -loleaut32 -lshell32 -lsetupapi -ladvapi32 -lruntimeobject -lwinhttp
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dynamic Island (Complete Edition)

A native Direct2D **Dynamic Island** for Windows 11 running as an isolated Windhawk tool mod (outside `explorer.exe`), featuring 240 Hz sub-stepped spring physics, demand-driven idle rendering, soft Gaussian drop shadows, liquid split-bubble animations, automatic English/Russian UI localization, dark/light glass themes, and built-in productivity tabs.

## Features

- **Customizable Collapsed Pill**: Choose 1–6 compact slots (Clock, Date, Weather, CPU, RAM, Network Down/Up, Keyboard Layout, Veil VPN status) or let live media automatically expand into a compact track/lyric pill with a real-time WASAPI audio equalizer.
- **Media Player & Synced Lyrics**: Integrates with Windows SMTC (YouTube Music, Spotify, browsers, VLC, etc.) via event-driven notifications with adaptive 16:9 / 1:1 album art, dynamic cover-matched ambient glow, multi-player switcher, seek bar, live WASAPI spectrum, and LRCLIB word/line-synced karaoke lyrics with timing offset controls.
- **Extended Weather**: Supports Open-Meteo (+ air quality), Yandex Weather (with optional API key), and wttr.in, with IP geolocation, global city search, saved city switcher, animated vector weather icons, and an expanded forecast view (hourly, 7-day, wind, UV, humidity, AQI, sunrise/sunset).
- **System Control Center**: Volume and screen brightness sliders (LCD IOCTL / DDC/CI / reversible gamma LUT), Microphone mute, Keep Awake (Caffeine), extended H:M:S Timer with presets & split-bubble countdown, interactive Calendar with scheduled reminder alerts, drag-and-drop Quick App Launcher (8 pinned slots), mounted USB drive safe-eject list, and Lock / Sleep / Empty Recycle Bin / Task Manager actions.
- **Audio Tab**: Instant playback output device switcher and per-application WASAPI volume mixer with mute toggles and mouse-wheel control.
- **Hardware Monitor**: Real-time sparkline graphs and telemetry for CPU, RAM, NVIDIA GPU (via NVML on 64-bit when available), network download/upload speeds, and logical disk usage.
- **Productivity Shelf**:
  - Clipboard text & file history (respecting password-manager privacy opt-out formats) with one-click copy, plain-text paste, and QR code generator.
  - Screenshot history with a built-in annotation & redaction editor (pen, highlighter, arrow, rectangle, mosaic/blur/blackout redaction, undo, copy, Desktop PNG export, and "Edit in Paint" which saves a persistent `Screenshot_Edit_*.png` copy on the Desktop).
  - Quick inline Translator modal (translates only text you explicitly type or paste — never reads the clipboard automatically on open).
  - Notification history with real app icons and full-message preview modal.
- **Smart OS Toasts & HUDs**: Native toasts for Volume, Brightness, Keyboard Layout, Caps/Num/Scroll Lock, Mic/Camera privacy, Bluetooth battery, USB plug/eject, Battery charging, Completed Downloads, Screenshots, and Windows toast notifications (with optional corner-banner suppression, disabled by default). Note: Windows toast banner capture and duplicate system-toast filtering currently support English and Russian Windows display languages.
- **Optional Veil VPN Integration**: Disabled by default (`enableVeilIntegration`). When explicitly enabled and Veil for Windows is installed, connects strictly to Veil's local loopback bridge API (`127.0.0.1` / `localhost` / `::1`) for one-click connect/disconnect, mode/engine switching, live speed, server search, ping sorting, and vector country flags.
- **Flexible Placement & Gestures**:
  - Multi-monitor selection, custom X offset (-600..600), top margin (0–80), UI scale (80–130%), glass opacity (70–100%), 5 accent palettes, 4 spring presets, and 4 tab transition animations.
  - Auto-hide in fullscreen and optional edge-peek mode when Always-on-Top is disabled.
  - **Gestures & Hotkeys**: Wheel = volume, `Shift+Wheel` = brightness, `Ctrl+Wheel` = next/previous track, Middle-click = play/pause, `Alt+Space` = toggle island, `Alt+Shift+S` = open Shelf, `Alt+Shift+E` = open Screenshot Editor.

## Network & Privacy Disclosure

All network requests use HTTPS (except the optional local loopback Veil bridge on `127.0.0.1` / `localhost` / `::1`). No telemetry or analytics are collected. External hosts contacted by enabled features:

| Service / Host | Data Sent | When | Default / How to Disable |
| :--- | :--- | :--- | :--- |
| `lrclib.net` (`/api/get`, `/api/search`) | Track title, artist, duration | On track change (and when track duration arrives) | **On by default** (`enableLyrics = false`) |
| `itunes.apple.com` + `*.mzstatic.com` (allowlisted artwork CDN) | Track artist & title | Only when SMTC supplies no album art after 1.1 s | **Off by default** (`enableCoverArtFallback = false`) |
| `get.geojs.io` (`/v1/ip/geo.json`) | Client IP (for city geolocation) | On start / city reset when `weatherCity` is empty or when `Auto (IP)` is picked in the island (never called when a custom city fails lookup) | **On by default** when `weatherCity` is empty (`enableWeather = false` or set `weatherCity`) |
| `geocoding-api.open-meteo.com` | City name or typed search query | On custom city lookup or while typing in City Search | Active when `enableWeather = true` (`enableWeather = false`) |
| `api.open-meteo.com` & `air-quality-api.open-meteo.com` | City coordinates (lat/lon) | On start, city switch, and every 20 min (Open-Meteo provider) | **On by default** (`enableWeather = false` or switch provider) |
| `api.weather.yandex.ru` | City coordinates & your API key | Only when Yandex Weather provider is selected | Off unless Yandex provider is chosen (`weatherProvider` / `enableWeather = false`) |
| `wttr.in` | City coordinates | Only when wttr.in provider is selected | Off unless wttr.in provider is chosen (`weatherProvider` / `enableWeather = false`) |
| `translate.googleapis.com` & fallback `api.mymemory.translated.net` | Up to 360 chars of text you explicitly type or paste | Only when you type/paste inside the Translator modal (clipboard is never read automatically on open) | On-demand only (do not use the Translator modal) |
| Veil Local Bridge (loopback only: `127.0.0.1` / `localhost` / `::1`, port & token from `%LocalAppData%\Veil.Windows\bridge.json`) | Auth token (`X-Veil-Token`), status polls, user commands | Only when Veil integration is enabled and Veil is running | **Off by default** (`enableVeilIntegration = false`) |

## Why a Separate Mod (Comparison with Existing Mods)

Several great Dynamic Island mods already exist in the Windhawk repository, including `dynamic-island-for-windows`, `dynamic-island-media-player`, `notify-enhanced`, and `mac-island-dock`. **Dynamic Island (Complete Edition)** is offered as a separate mod because it takes a fundamentally different architectural and feature approach:

- **Dedicated Direct2D Spring-Physics Engine (Tool Mod)**: Built from scratch as an isolated `windhawk.exe` tool mod with a custom 240 Hz sub-stepped spring physics engine, liquid split-bubble Bézier bridges, dynamic album-art ambient glow, and demand-driven idle rendering (zero Explorer hooks, zero Explorer crash risk).
- **Integrated Visual & Audio Productivity Suite**: Combines features not found together in `dynamic-island-for-windows` or the other island mods — including a built-in **Screenshot Annotation & Redaction Studio** (pen, arrow, rectangle, highlighter, mosaic/Gaussian/blackout blur), a **Per-Application WASAPI Audio Mixer & Output Device Switcher**, an **Inline Translator** modal, native **Brightness & Lock-Key HUDs**, an **Extended H:M:S Timer** with split-bubble countdown, a **Quick App Launcher** with drag-and-drop & file picker, **Safe USB Drive Eject** (`CM_Request_Device_EjectW`), and optional **Veil VPN** local API control.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- topMargin: 10
  $name: Top margin (px)
  $name:ru-RU: Отступ сверху (px)
  $description: Distance from the top edge of the monitor to the island (0–80).
  $description:ru-RU: Расстояние от верхнего края монитора до острова (0–80).
- offsetX: 0
  $name: Horizontal offset (px)
  $name:ru-RU: Горизонтальное смещение (px)
  $description: Offset from screen center (-600 to 600; negative = left, positive = right).
  $description:ru-RU: Смещение от центра экрана (от -600 до 600; отрицательное — влево, положительное — вправо).
- scalePercent: 100
  $name: Scale (%)
  $name:ru-RU: Масштаб (%)
  $description: Overall island scale (80–130).
  $description:ru-RU: Общий масштаб острова (от 80 до 130).
- animationPreset: smooth
  $name: Animation physics preset
  $name:ru-RU: Характер анимаций
  $description: Base spring physics preset (can also be changed inside the island Settings tab).
  $description:ru-RU: Базовый пресет пружинной физики (можно менять и прямо в ⚙ настройках острова).
  $options:
  - smooth: iOS Spring (balanced)
  - snappy: Snappy (fast and crisp)
  - bouncy: Bouncy (elastic overshoot)
  - silky: Silky (soft and cinematic)
  $options:ru-RU:
  - smooth: iOS Spring (сбалансированный)
  - snappy: Snappy (быстрый и чёткий)
  - bouncy: Bouncy (упругий с заметным отскоком)
  - silky: Silky (мягкий и кинематографичный)
- accentTheme: aurora
  $name: Accent glow theme
  $name:ru-RU: Цветовая тема свечения
  $description: Default gradient palette (automatically adapts to album art during media playback).
  $description:ru-RU: Базовая палитра градиентов (в медиа-режиме подстраивается под обложку).
  $options:
  - aurora: Aurora (violet-blue)
  - emerald: Emerald (green-teal)
  - amber: Amber (warm gold)
  - rose: Rose (crimson-coral)
  - monochrome: Monochrome (clean silver)
  $options:ru-RU:
  - aurora: Aurora (фиолетово-синий)
  - emerald: Emerald (изумрудно-бирюзовый)
  - amber: Amber (тёплый янтарь)
  - rose: Rose (малиново-коралловый)
  - monochrome: Monochrome (чистый серебристый)
- glassOpacity: 100
  $name: Background opacity (%)
  $name:ru-RU: Плотность корпуса (%)
  $description: Island background opacity (70–100).
  $description:ru-RU: Непрозрачность фона (70–100).
- rimBrightness: 100
  $name: Rim brightness (%)
  $name:ru-RU: Яркость контура (%)
  $description: Intensity of the subtle pill border highlight (0–150).
  $description:ru-RU: Интенсивность тонкой кромки острова (0–150).
- shadowStrength: 100
  $name: Shadow intensity (%)
  $name:ru-RU: Интенсивность тени (%)
  $description: Depth of the soft Gaussian drop shadow (0–150).
  $description:ru-RU: Глубина плавной гауссовой тени (0–150).
- volumeScrollStep: 4
  $name: Volume scroll step (%)
  $name:ru-RU: Шаг громкости за 1 прокрут (%)
  $description: Percentage change per mouse wheel notch (1–25).
  $description:ru-RU: На сколько процентов меняется громкость за один щелчок колеса мыши (1–25).
- brightnessScrollStep: 5
  $name: Brightness scroll step (%)
  $name:ru-RU: Шаг яркости за 1 прокрут (%)
  $description: Percentage change per Shift+wheel notch (1–25).
  $description:ru-RU: На сколько процентов меняется яркость за один щелчок колеса мыши (1–25).
- enableMedia: true
  $name: Media player (SMTC + album art + equalizer)
  $name:ru-RU: Медиа-плеер (SMTC + обложки + эквалайзер)
  $description: Show the active media session (YouTube Music, Spotify, browsers, etc.) and live audio visualizer.
  $description:ru-RU: Показывать активный трек (YouTube Music, Spotify, браузер и др.) и живой аудио-визуализатор.
- enableLyrics: true
  $name: Synced lyrics (LRCLIB)
  $name:ru-RU: Живые тексты песен (LRCLIB)
  $description: Automatically fetch time-synced karaoke lyrics for the playing track.
  $description:ru-RU: Автоматически загружать синхронизированные тексты для играющего трека.
- enableCoverArtFallback: false
  $name: Online cover art fallback (iTunes)
  $name:ru-RU: Поиск недостающих обложек онлайн (iTunes)
  $description: When a media player does not supply album artwork, query itunes.apple.com using the track artist and title.
  $description:ru-RU: Если плеер не передаёт обложку трека, искать её через itunes.apple.com по названию и исполнителю.
- showLyricsInCompact: false
  $name: Show lyrics line in compact pill
  $name:ru-RU: Показывать строку текста в компактном острове
  $description: Display the active lyric line instead of the track title in the compact media capsule.
  $description:ru-RU: Подменять название трека на текущую строчку песни в компактной капсуле.
- enableWeather: true
  $name: Live weather
  $name:ru-RU: Живая погода
  $description: Show current temperature in Idle mode and enable the Weather forecast tab.
  $description:ru-RU: Показывать температуру в покое и вкладку прогноза погоды.
- weatherProvider: open_meteo
  $name: Weather provider
  $name:ru-RU: Провайдер погоды
  $description: Weather data source (can also be switched inside the island Settings tab).
  $description:ru-RU: Источник прогноза погоды (можно переключать и прямо в ⚙ настройках острова).
  $options:
  - open_meteo: Open-Meteo (free, no API key)
  - yandex: Yandex Weather (requires API key)
  - wttr: wttr.in (free, no API key)
  $options:ru-RU:
  - open_meteo: Open-Meteo (бесплатно, без ключа)
  - yandex: Яндекс Погода (нужен бесплатный API-ключ)
  - wttr: wttr.in (бесплатно, без ключа)
- yandexWeatherApiKey: ""
  $name: Yandex Weather API key
  $name:ru-RU: API-ключ Яндекс Погоды
  $description: Optional API key from developer.tech.yandex.ru (only needed when Yandex Weather is selected).
  $description:ru-RU: Бесплатный тестовый ключ из developer.tech.yandex.ru (нужен только при выборе «Яндекс Погода»).
- weatherCity: ""
  $name: Weather city (optional)
  $name:ru-RU: Город для погоды (опционально)
  $description: Leave empty for automatic IP location, or enter a city name.
  $description:ru-RU: Оставьте пустым для автоопределения по IP, либо укажите город (например, Москва).
- enableVolumeHud: true
  $name: Volume HUD (WASAPI)
  $name:ru-RU: HUD громкости (WASAPI)
- enableBrightnessHud: true
  $name: Screen brightness HUD
  $name:ru-RU: HUD яркости экрана
- enableKeyboardHud: true
  $name: Keyboard layout & Lock key indicators
  $name:ru-RU: Индикатор раскладки и Caps/Num/Scroll Lock
- enablePrivacyIndicators: true
  $name: Microphone & Camera privacy indicator
  $name:ru-RU: Приватность микрофона и камеры (+ 1-клик Mute)
- enableBluetoothHud: true
  $name: Bluetooth device & battery toasts
  $name:ru-RU: Уведомления Bluetooth (+ заряд батареи)
- enableUsbHud: true
  $name: USB drive notifications & quick eject
  $name:ru-RU: Уведомления USB-дисков (+ открыть/извлечь)
- enableBatteryHud: true
  $name: Battery & charging notifications
  $name:ru-RU: Уведомления батареи и зарядки
- enableNotifications: true
  $name: Windows toast notifications
  $name:ru-RU: Уведомления Windows (Telegram, Discord, браузер)
  $description: Display Windows toast notifications inside Dynamic Island.
  $description:ru-RU: Показывать системные уведомления Windows прямо в Dynamic Island.
- hideWindowsToasts: false
  $name: Suppress Windows corner toast banners
  $name:ru-RU: Скрывать системные баннеры уведомлений Windows
  $description: Hide Windows corner toast banners once captured by Dynamic Island (off by default).
  $description:ru-RU: Скрывать стандартные баннеры Windows в углу экрана после перехвата островом (выкл. по умолчанию).
- enableVeilIntegration: false
  $name: Veil VPN local bridge integration
  $name:ru-RU: Интеграция с Veil VPN (локальный API)
  $description: Show the Veil tab and connect to Veil for Windows via its local 127.0.0.1 bridge API when installed (off by default).
  $description:ru-RU: Показывать вкладку Veil и подключаться к локальному API Veil (127.0.0.1), если приложение установлено (выкл. по умолчанию).
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windowsx.h>
#include <iphlpapi.h>
#include <d2d1.h>
#include <dwrite.h>
#include <dwmapi.h>
#include <mmdeviceapi.h>
#include <mmreg.h>
#include <endpointvolume.h>
#include <audioclient.h>
#include <audiopolicy.h>
#include <propsys.h>
#include <uiautomation.h>
#include <dbt.h>
#include <setupapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <sddl.h>
#include <commdlg.h>
#include <tlhelp32.h>
#include <winhttp.h>
#include <wincodec.h>

#ifdef GetCurrentTime
#undef GetCurrentTime
#endif
#ifdef min
#undef min
#endif
#ifdef max
#undef max
#endif

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Media.Control.h>
#include <winrt/Windows.Storage.Streams.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <deque>
#include <functional>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <tuple>
#include <utility>
#include <vector>

namespace {

// ============================================================================
// Explicit COM & Device Property GUIDs (zero __uuidof / MinGW linker issues)
// ============================================================================
static constexpr GUID kIID_IUnknown = {
    0x00000000, 0x0000, 0x0000, { 0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 }
};
static constexpr GUID kIID_ID2D1Factory = {
    0x06152247, 0x6f50, 0x465a, { 0x92, 0x45, 0x11, 0x8b, 0xfd, 0x3b, 0x60, 0x07 }
};
static constexpr GUID kIID_IDWriteFactory = {
    0xb859ee5a, 0xd838, 0x4b5b, { 0xa2, 0xe8, 0x1a, 0xdc, 0x7d, 0x93, 0xdb, 0x48 }
};
static constexpr GUID kCLSID_MMDeviceEnumerator = {
    0xBCDE0395, 0xE52F, 0x467C, { 0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E }
};
static constexpr GUID kIID_IMMDeviceEnumerator = {
    0xA95664D2, 0x9614, 0x4F35, { 0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6 }
};
static constexpr GUID kIID_IAudioEndpointVolume = {
    0x5CDF2C82, 0x841E, 0x4546, { 0x97, 0x22, 0x0C, 0xF7, 0x40, 0x78, 0x22, 0x9A }
};
static constexpr GUID kIID_IAudioEndpointVolumeCallback = {
    0x657804FA, 0xD6AD, 0x4496, { 0x8A, 0x60, 0x35, 0x27, 0x52, 0xAF, 0x4F, 0x89 }
};
static constexpr GUID kIID_IMMNotificationClient = {
    0x7991EEC9, 0x7E89, 0x4D85, { 0x83, 0x90, 0x6C, 0x70, 0x3C, 0xEC, 0x60, 0xC0 }
};
static constexpr GUID kIID_IAudioClient = {
    0x1CB9AD4C, 0xDBFA, 0x4C32, { 0xB1, 0x78, 0xC2, 0xF5, 0x68, 0xA7, 0x03, 0xB2 }
};
static constexpr GUID kIID_IAudioCaptureClient = {
    0xC8ADBD64, 0xE71E, 0x48A0, { 0xA4, 0xDE, 0x18, 0x5C, 0x39, 0x5C, 0xD3, 0x17 }
};
static constexpr GUID kIID_IAudioSessionManager2 = {
    0x77AA99A0, 0x1BD6, 0x484F, { 0x8B, 0xC7, 0x2C, 0x65, 0x4C, 0x9A, 0x9B, 0x6F }
};
static constexpr GUID kIID_IAudioSessionControl2 = {
    0xBFB7FF88, 0x7239, 0x4FC9, { 0x8F, 0xA2, 0x07, 0xC9, 0x50, 0xBE, 0x9C, 0x6D }
};
static constexpr GUID kIID_ISimpleAudioVolume = {
    0x87CE5498, 0x68D6, 0x44E5, { 0x92, 0x15, 0x6D, 0xA4, 0x7E, 0xF8, 0x83, 0xD8 }
};
static constexpr GUID kCLSID_PolicyConfigClient = {
    0x870AF99C, 0x171D, 0x4F9E, { 0xAF, 0x0D, 0xE6, 0x3D, 0xF4, 0x0C, 0x2B, 0xC9 }
};
static constexpr GUID kIID_IPolicyConfig = {
    0xF8679F50, 0x850A, 0x41CF, { 0x9C, 0x72, 0x43, 0x0F, 0x29, 0x02, 0x90, 0xC8 }
};
static constexpr PROPERTYKEY kPkeyDeviceFriendlyName = {
    { 0xA45C254E, 0xDF1C, 0x4EFD, { 0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0 } }, 14
};
static constexpr GUID kCLSID_WICImagingFactory = {
    0xCACAF262, 0x9370, 0x4615, { 0xA1, 0x3B, 0x9F, 0x55, 0x39, 0xDA, 0x4C, 0x0A }
};
static constexpr GUID kIID_IWICImagingFactory = {
    0xEC5EC8A9, 0xC395, 0x4314, { 0x9C, 0x77, 0x54, 0xD7, 0xA9, 0x35, 0xFF, 0x70 }
};
static constexpr GUID kGuidWic32bppPBGRA = {
    0x6FDDC324, 0x4E03, 0x4BFE, { 0xB1, 0x85, 0x3D, 0x77, 0x76, 0x8D, 0xC9, 0x10 }
};
static constexpr GUID kGuidContainerFormatPng = {
    0x1B7CFAF4, 0x713F, 0x473C, { 0xBB, 0xCD, 0x61, 0x37, 0x42, 0x5F, 0xAE, 0xAF }
};
static constexpr GUID kCLSID_CUIAutomation = {
    0xFF48DBA4, 0x60EF, 0x4201, { 0xAA, 0x87, 0x54, 0x10, 0x3E, 0xEF, 0x59, 0x4E }
};
static constexpr GUID kIID_IUIAutomation = {
    0x30CBE57D, 0xD9D0, 0x452A, { 0xAB, 0x13, 0x7A, 0xC5, 0xAC, 0x48, 0x25, 0xEE }
};
static constexpr GUID kGuidDevClassBluetooth = {
    0xE0CBF06C, 0xCD8B, 0x4647, { 0xBB, 0x8A, 0x26, 0x3B, 0x43, 0xF0, 0xF9, 0x74 }
};

struct LocalDevPropKey {
    GUID fmtid;
    ULONG pid;
};

static constexpr LocalDevPropKey kDevPkeyIsConnected = {
    { 0x83DA6326, 0x97A6, 0x4088, { 0x94, 0x53, 0xA1, 0x92, 0x3F, 0x57, 0x3B, 0x29 } }, 15
};
static constexpr LocalDevPropKey kDevPkeyBtBattery = {
    { 0x104EA319, 0x6EE2, 0x4701, { 0xBD, 0x47, 0x8D, 0xDB, 0xF4, 0x25, 0xBB, 0xE5 } }, 2
};

constexpr DWORD kIoctlQueryDisplayBrightness = 0x00230498;
constexpr DWORD kIoctlSetDisplayBrightness = 0x0023049C;

struct DisplayBrightnessIoctl {
    UCHAR ucDisplayPolicy;
    UCHAR ucACBrightness;
    UCHAR ucDCBrightness;
};

constexpr float kPi = 3.14159265358979323846f;
constexpr float kMaxExpandedW = 860.0f;
constexpr float kMaxExpandedH = 600.0f;
constexpr float kCanvasW = 1000.0f;
constexpr float kCanvasH = 740.0f;
constexpr float kBaseTopPad = 24.0f;

constexpr UINT WM_APP_RELOAD_SETTINGS      = WM_APP + 101;
constexpr UINT WM_APP_VOLUME_CHANGED       = WM_APP + 102;
constexpr UINT WM_APP_MIC_MUTE_CHANGED     = WM_APP + 103;
constexpr UINT WM_APP_AUDIO_DEVICE_CHANGED = WM_APP + 104;
constexpr UINT WM_APP_SYS_EVENT            = WM_APP + 105;
constexpr UINT WM_APP_MEDIA_UPDATED        = WM_APP + 106;
constexpr UINT WM_APP_WEATHER_UPDATED      = WM_APP + 107;
constexpr UINT WM_APP_NOTIFICATION         = WM_APP + 108;
constexpr UINT WM_APP_VEIL_UPDATED         = WM_APP + 109;

enum SysEventCode : WPARAM {
    EVT_BRIGHTNESS_CHANGED = 1,
    EVT_LAYOUT_CHANGED     = 2,
    EVT_LOCK_KEY_CHANGED   = 3,
    EVT_PRIVACY_CHANGED    = 4,
    EVT_BLUETOOTH_CHANGED  = 5,
    EVT_DOWNLOAD_DONE      = 6,
    EVT_USB_EJECT_RESULT   = 7,
    EVT_BATTERY_POLL       = 8,
    EVT_CITY_SEARCH_DONE   = 9,
    EVT_TRANSLATE_DONE     = 10,
    EVT_APP_FILE_PICKED    = 11
};

// ============================================================================
// Localization, Lifecycle Sync, Joined Task Queue & Storage Helpers
// ============================================================================
static std::atomic<bool> g_stopRequested{ false };
static HANDLE g_stopEvent = nullptr;

static bool IsRussianUi() {
    static const bool s_ru = (PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_RUSSIAN);
    return s_ru;
}

static inline const wchar_t* LText(const wchar_t* en, const wchar_t* ru) {
    return IsRussianUi() ? ru : en;
}

static bool WaitStopMs(DWORD ms) {
    if (g_stopRequested.load()) return true;
    if (g_stopEvent) return WaitForSingleObject(g_stopEvent, ms) != WAIT_TIMEOUT;
    Sleep(ms);
    return g_stopRequested.load();
}

static HMODULE GetModModuleHandle() {
    HMODULE hMod = nullptr;
    GetModuleHandleExW(
        GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&GetModModuleHandle),
        &hMod);
    return hMod ? hMod : GetModuleHandleW(nullptr);
}

static std::wstring GetKnownFolderPathSafe(const GUID& folderId, const wchar_t* fallbackSubfolder) {
    PWSTR path = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(folderId, 0, nullptr, &path)) && path) {
        std::wstring out(path);
        CoTaskMemFree(path);
        return out;
    }
    wchar_t buf[MAX_PATH] = {};
    if (ExpandEnvironmentStringsW(fallbackSubfolder, buf, MAX_PATH) > 0) return buf;
    return {};
}

static constexpr GUID kFolderIdDesktop   = { 0xB4BFCC3A, 0xDB2C, 0x424C, { 0xB0, 0x29, 0x7F, 0xE9, 0x9A, 0x87, 0xC6, 0x41 } };
static constexpr GUID kFolderIdDownloads = { 0x374DE290, 0x123F, 0x4565, { 0x91, 0x64, 0x39, 0xC4, 0x92, 0x5E, 0x46, 0x7B } };

static std::wstring GetUserSidString() {
    static const std::wstring s_sid = []() -> std::wstring {
        HANDLE hTok = nullptr;
        if (!OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hTok) || !hTok) return L"default";
        DWORD req = 0;
        GetTokenInformation(hTok, TokenUser, nullptr, 0, &req);
        std::wstring res = L"default";
        if (req > 0 && req < 4096) {
            std::vector<BYTE> buf(req);
            if (GetTokenInformation(hTok, TokenUser, buf.data(), req, &req)) {
                auto* tu = reinterpret_cast<TOKEN_USER*>(buf.data());
                LPWSTR sidStr = nullptr;
                if (tu && tu->User.Sid && ConvertSidToStringSidW(tu->User.Sid, &sidStr) && sidStr) {
                    res = sidStr;
                    LocalFree(sidStr);
                }
            }
        }
        CloseHandle(hTok);
        return res;
    }();
    return s_sid;
}

static std::wstring GetUserStorageKey(const wchar_t* name) {
    return GetUserSidString() + L"_" + name;
}

static std::wstring GetModTempDir(bool create = true) {
    wchar_t base[MAX_PATH] = {};
    if (Wh_GetModStoragePath(base, ARRAYSIZE(base)) > 0 && base[0] != L'\0') {
        std::wstring tmp = std::wstring(base) + L"\\temp_" + GetUserSidString();
        if (create) {
            CreateDirectoryW(base, nullptr);
            CreateDirectoryW(tmp.c_str(), nullptr);
        }
        return tmp;
    }
    return {};
}

static void CleanupModTempDir() {
    std::wstring dir = GetModTempDir(false);
    if (dir.empty() || GetFileAttributesW(dir.c_str()) == INVALID_FILE_ATTRIBUTES) return;
    WIN32_FIND_DATAW fd = {};
    HANDLE h = FindFirstFileW((dir + L"\\*.png").c_str(), &fd);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            if (!(fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                DeleteFileW((dir + L"\\" + fd.cFileName).c_str());
            }
        } while (FindNextFileW(h, &fd));
        FindClose(h);
    }
    RemoveDirectoryW(dir.c_str());
}

enum class BgTaskSlot { Any = 0, Lyrics, CoverArt, CitySearch, Translate };

struct QueuedBgTask {
    BgTaskSlot slot = BgTaskSlot::Any;
    std::function<void()> fn;
};

static std::mutex g_bgTaskMutex;
static std::deque<QueuedBgTask> g_bgTaskQueue;
static HANDLE g_bgTaskWakeEvent = nullptr;
static HANDLE g_bgTaskThread = nullptr;

static bool EnqueueBgTask(std::function<void()> fn, BgTaskSlot slot = BgTaskSlot::Any) {
    if (g_stopRequested.load() || !fn) return false;
    {
        std::lock_guard<std::mutex> lk(g_bgTaskMutex);
        if (slot != BgTaskSlot::Any) {
            for (auto& existing : g_bgTaskQueue) {
                if (existing.slot == slot) {
                    existing.fn = std::move(fn);
                    if (g_bgTaskWakeEvent) SetEvent(g_bgTaskWakeEvent);
                    return true;
                }
            }
        }
        if (g_bgTaskQueue.size() >= 24) return false;
        g_bgTaskQueue.push_back({ slot, std::move(fn) });
    }
    if (g_bgTaskWakeEvent) SetEvent(g_bgTaskWakeEvent);
    return true;
}

static DWORD WINAPI BgTaskWorkerThreadProc(LPVOID) {
    HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    while (!g_stopRequested.load()) {
        std::function<void()> task;
        {
            std::lock_guard<std::mutex> lk(g_bgTaskMutex);
            if (!g_bgTaskQueue.empty()) {
                task = std::move(g_bgTaskQueue.front().fn);
                g_bgTaskQueue.pop_front();
            }
        }
        if (task) {
            try { task(); } catch (...) {}
            continue;
        }
        HANDLE waits[2] = { g_bgTaskWakeEvent, g_stopEvent };
        if (g_bgTaskWakeEvent && g_stopEvent) {
            WaitForMultipleObjects(2, waits, FALSE, INFINITE);
        } else {
            WaitStopMs(100);
        }
    }
    if (SUCCEEDED(comHr)) CoUninitialize();
    return 0;
}

static std::mutex g_localTaskMutex;
static std::deque<std::function<void()>> g_localTaskQueue;
static HANDLE g_localTaskWakeEvent = nullptr;
static HANDLE g_localTaskThread = nullptr;

static bool EnqueueLocalTask(std::function<void()> fn) {
    if (g_stopRequested.load() || !fn) return false;
    {
        std::lock_guard<std::mutex> lk(g_localTaskMutex);
        if (g_localTaskQueue.size() >= 16) return false;
        g_localTaskQueue.push_back(std::move(fn));
    }
    if (g_localTaskWakeEvent) SetEvent(g_localTaskWakeEvent);
    return true;
}

static DWORD WINAPI LocalTaskWorkerThreadProc(LPVOID) {
    HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    while (!g_stopRequested.load()) {
        std::function<void()> task;
        {
            std::lock_guard<std::mutex> lk(g_localTaskMutex);
            if (!g_localTaskQueue.empty()) {
                task = std::move(g_localTaskQueue.front());
                g_localTaskQueue.pop_front();
            }
        }
        if (task) {
            try { task(); } catch (...) {}
            continue;
        }
        HANDLE waits[2] = { g_localTaskWakeEvent, g_stopEvent };
        if (g_localTaskWakeEvent && g_stopEvent) {
            WaitForMultipleObjects(2, waits, FALSE, INFINITE);
        } else {
            WaitStopMs(100);
        }
    }
    if (SUCCEEDED(comHr)) CoUninitialize();
    return 0;
}

// Owned modal file picker run on the overlay thread so it closes together with the window
static std::wstring BrowseAppFileModal(HWND owner) {
    HMODULE hDlg = LoadLibraryExW(L"comdlg32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!hDlg) return {};
    std::wstring picked;
    using GetOpenFileNameFn = BOOL(WINAPI*)(LPOPENFILENAMEW);
    auto fnOpen = reinterpret_cast<GetOpenFileNameFn>(GetProcAddress(hDlg, "GetOpenFileNameW"));
    if (fnOpen) {
        wchar_t fileBuf[MAX_PATH] = {};
        OPENFILENAMEW ofn = {};
        ofn.lStructSize = sizeof(ofn);
        ofn.hwndOwner = owner;
        ofn.lpstrFilter = IsRussianUi()
            ? L"Программы и ярлыки (*.exe;*.lnk;*.bat;*.cmd)\0*.exe;*.lnk;*.bat;*.cmd\0Все файлы (*.*)\0*.*\0"
            : L"Apps & Shortcuts (*.exe;*.lnk;*.bat;*.cmd)\0*.exe;*.lnk;*.bat;*.cmd\0All Files (*.*)\0*.*\0";
        ofn.lpstrFile = fileBuf;
        ofn.nMaxFile = MAX_PATH;
        ofn.lpstrTitle = LText(L"Select an app or file for Quick Launch", L"Выберите программу или файл для Быстрого запуска");
        ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NODEREFERENCELINKS | OFN_NOCHANGEDIR;
        if (fnOpen(&ofn) && fileBuf[0]) {
            picked = fileBuf;
        }
    }
    FreeLibrary(hDlg);
    return picked;
}

static std::mutex g_trMutex;
static std::wstring g_trResultText;
static std::wstring g_trDetectedLang;
static uint32_t g_trResultSeq = 0;

struct TranslateReqCtx {
    std::wstring source;
    std::wstring targetLang; // "ru", "en", "de", "fr", "es"
    uint32_t seq = 0;
    HWND hwnd = nullptr;
};

struct CitySearchItem {
    std::wstring name;
    std::wstring admin1;
    std::wstring country;
};

static std::mutex g_citySearchMutex;
static std::vector<CitySearchItem> g_citySearchResults;
static uint32_t g_citySearchResultSeq = 0;

struct CitySearchCtx {
    std::wstring query;
    uint32_t seq = 0;
    HWND hwnd = nullptr;
};

struct EjectDriveCtx {
    wchar_t driveLetter = 0;
    HWND hwnd = nullptr;
};

static DWORD WINAPI EjectDriveThreadProc(LPVOID param) {
    auto* ctx = reinterpret_cast<EjectDriveCtx*>(param);
    if (!ctx) return 0;
    wchar_t letter = ctx->driveLetter;
    HWND hwnd = ctx->hwnd;
    delete ctx;

    bool ok = false;
    struct LocalStorageDeviceNumber {
        DWORD deviceType;
        DWORD deviceNumber;
        DWORD partitionNumber;
    };
    constexpr DWORD kIoctlStorageGetDeviceNumber = 0x002D1080;

    // 1. Native Windows 10/11 "Safely Remove Hardware" via SetupAPI + CM_Request_Device_EjectW (no Admin needed!)
    wchar_t volPath[16] = {};
    swprintf_s(volPath, L"\\\\.\\%c:", letter);
    LocalStorageDeviceNumber volSdn = {};
    bool gotVolSdn = false;
    {
        HANDLE hVol = CreateFileW(volPath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (hVol != INVALID_HANDLE_VALUE) {
            DWORD br = 0;
            if (DeviceIoControl(hVol, kIoctlStorageGetDeviceNumber, nullptr, 0, &volSdn, sizeof(volSdn), &br, nullptr)) {
                gotVolSdn = true;
            }
            CloseHandle(hVol);
        }
    }

    if (gotVolSdn) {
        wchar_t rootPath[8] = { letter, L':', L'\\', L'\0' };
        UINT driveType = GetDriveTypeW(rootPath);
        static constexpr GUID kGuidDevInterfaceDisk  = { 0x53F56307, 0xB6BF, 0x11D0, { 0x94, 0xF2, 0x00, 0xA0, 0xC9, 0x1E, 0xFB, 0x8B } };
        static constexpr GUID kGuidDevInterfaceCdrom = { 0x53F56308, 0xB6BF, 0x11D0, { 0x94, 0xF2, 0x00, 0xA0, 0xC9, 0x1E, 0xFB, 0x8B } };
        const GUID* pGuid = (driveType == DRIVE_CDROM) ? &kGuidDevInterfaceCdrom : &kGuidDevInterfaceDisk;

        HDEVINFO hDevInfo = SetupDiGetClassDevsW(pGuid, nullptr, nullptr, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
        if (hDevInfo != INVALID_HANDLE_VALUE) {
            DWORD targetDevInst = 0;
            SP_DEVICE_INTERFACE_DATA ifData = {};
            ifData.cbSize = sizeof(ifData);

            for (DWORD idx = 0; SetupDiEnumDeviceInterfaces(hDevInfo, nullptr, pGuid, idx, &ifData); ++idx) {
                DWORD reqSz = 0;
                SetupDiGetDeviceInterfaceDetailW(hDevInfo, &ifData, nullptr, 0, &reqSz, nullptr);
                if (reqSz == 0 || reqSz > 4096) continue;
                std::vector<BYTE> detBuf(reqSz);
                auto* det = reinterpret_cast<PSP_DEVICE_INTERFACE_DETAIL_DATA_W>(detBuf.data());
                det->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
                SP_DEVINFO_DATA devInfo = {};
                devInfo.cbSize = sizeof(devInfo);
                if (!SetupDiGetDeviceInterfaceDetailW(hDevInfo, &ifData, det, reqSz, nullptr, &devInfo)) continue;

                HANDLE hDisk = CreateFileW(det->DevicePath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
                if (hDisk != INVALID_HANDLE_VALUE) {
                    LocalStorageDeviceNumber diskSdn = {};
                    DWORD br = 0;
                    bool matched = DeviceIoControl(hDisk, kIoctlStorageGetDeviceNumber, nullptr, 0, &diskSdn, sizeof(diskSdn), &br, nullptr) &&
                                   diskSdn.deviceType == volSdn.deviceType &&
                                   diskSdn.deviceNumber == volSdn.deviceNumber;
                    CloseHandle(hDisk);
                    if (matched) {
                        targetDevInst = devInfo.DevInst;
                        break;
                    }
                }
            }
            SetupDiDestroyDeviceInfoList(hDevInfo);

            if (targetDevInst != 0) {
                HMODULE hCfg = LoadLibraryExW(L"cfgmgr32.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
                if (hCfg) {
                    using CmGetParentFn = DWORD(WINAPI*)(DWORD*, DWORD, ULONG);
                    using CmEjectFn = DWORD(WINAPI*)(DWORD, DWORD*, wchar_t*, ULONG, ULONG);
                    auto fnGetParent = reinterpret_cast<CmGetParentFn>(GetProcAddress(hCfg, "CM_Get_Parent"));
                    auto fnEject     = reinterpret_cast<CmEjectFn>(GetProcAddress(hCfg, "CM_Request_Device_EjectW"));
                    if (fnGetParent && fnEject) {
                        DWORD parentInst = 0;
                        DWORD ejectTarget = (fnGetParent(&parentInst, targetDevInst, 0) == 0 && parentInst != 0) ? parentInst : targetDevInst;
                        for (int attempt = 0; attempt < 3 && !ok && !g_stopRequested.load(); ++attempt) {
                            DWORD vetoType = 0;
                            wchar_t vetoName[260] = {};
                            DWORD cr = fnEject(ejectTarget, &vetoType, vetoName, 260, 0);
                            if (cr == 0 && vetoType == 0) {
                                ok = true;
                                break;
                            }
                            if (ejectTarget != targetDevInst) {
                                vetoType = 0;
                                cr = fnEject(targetDevInst, &vetoType, vetoName, 260, 0);
                                if (cr == 0 && vetoType == 0) {
                                    ok = true;
                                    break;
                                }
                            }
                            if (WaitStopMs(250)) break;
                        }
                    }
                    FreeLibrary(hCfg);
                }
            }
        }
    }

    // 2. Fallback: volume lock + dismount + eject media (for optical / virtual removable volumes)
    if (!ok && !g_stopRequested.load()) {
        HANDLE hVol = CreateFileW(volPath, GENERIC_READ | GENERIC_WRITE,
                                  FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                  OPEN_EXISTING, 0, nullptr);
        if (hVol != INVALID_HANDLE_VALUE) {
            constexpr DWORD kFsctlLockVolume          = 0x00090018;
            constexpr DWORD kFsctlDismountVolume      = 0x00090020;
            constexpr DWORD kIoctlStorageMediaRemoval = 0x002D4804;
            constexpr DWORD kIoctlStorageEjectMedia   = 0x002D4808;
            DWORD bytesRet = 0;
            for (int attempt = 0; attempt < 4 && !g_stopRequested.load(); ++attempt) {
                if (DeviceIoControl(hVol, kFsctlLockVolume, nullptr, 0, nullptr, 0, &bytesRet, nullptr)) {
                    DeviceIoControl(hVol, kFsctlDismountVolume, nullptr, 0, nullptr, 0, &bytesRet, nullptr);
                    BYTE preventRemoval = 0;
                    DeviceIoControl(hVol, kIoctlStorageMediaRemoval, &preventRemoval, sizeof(preventRemoval), nullptr, 0, &bytesRet, nullptr);
                    DeviceIoControl(hVol, kIoctlStorageEjectMedia, nullptr, 0, nullptr, 0, &bytesRet, nullptr);
                    ok = true;
                    break;
                }
                if (WaitStopMs(150)) break;
            }
            CloseHandle(hVol);
        }
    }

    if (!g_stopRequested.load() && hwnd && IsWindow(hwnd)) {
        LPARAM extra = (static_cast<LPARAM>(letter) << 1) | (ok ? 1 : 0);
        PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_USB_EJECT_RESULT, extra);
    }
    return 0;
}

static void EjectDriveAsync(wchar_t driveLetter, HWND hwnd) {
    if (!driveLetter) return;
    bool queued = EnqueueLocalTask([driveLetter, hwnd]() {
        auto* ctx = new EjectDriveCtx{ driveLetter, hwnd };
        EjectDriveThreadProc(ctx);
    });
    if (!queued && hwnd && IsWindow(hwnd)) {
        LPARAM extra = (static_cast<LPARAM>(driveLetter) << 1);
        PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_USB_EJECT_RESULT, extra);
    }
}

constexpr const wchar_t* kWindowClassName = L"WindhawkDynamicIslandCompleteWnd";

// ============================================================================
// Math & Color Helpers
// ============================================================================
inline float ClampF(float v, float lo, float hi) { return (v < lo) ? lo : ((v > hi) ? hi : v); }
inline float LerpF(float a, float b, float t) { return a + (b - a) * t; }

inline float SmoothStep(float e0, float e1, float x) {
    float t = ClampF((x - e0) / (e1 - e0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

inline float EaseOutCubic(float t) {
    float u = 1.0f - ClampF(t, 0.0f, 1.0f);
    return 1.0f - u * u * u;
}

inline D2D1_COLOR_F MakeColor(float r, float g, float b, float a = 1.0f) { return D2D1_COLOR_F{ r, g, b, a }; }

inline D2D1_COLOR_F LerpColor(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b, float t) {
    float k = ClampF(t, 0.0f, 1.0f);
    return D2D1_COLOR_F{ LerpF(a.r, b.r, k), LerpF(a.g, b.g, k), LerpF(a.b, b.b, k), LerpF(a.a, b.a, k) };
}

inline D2D1_COLOR_F WithAlpha(const D2D1_COLOR_F& c, float a) { return D2D1_COLOR_F{ c.r, c.g, c.b, ClampF(a, 0.0f, 1.0f) }; }

inline D2D1_MATRIX_3X2_F MatrixIdentity() {
    D2D1_MATRIX_3X2_F m = {};
    m._11 = 1.0f;
    m._22 = 1.0f;
    return m;
}

inline D2D1_MATRIX_3X2_F MatrixTranslation(float tx, float ty) {
    D2D1_MATRIX_3X2_F m = MatrixIdentity();
    m._31 = tx;
    m._32 = ty;
    return m;
}

inline D2D1_MATRIX_3X2_F MatrixScale(float sx, float sy, float cx = 0.0f, float cy = 0.0f) {
    D2D1_MATRIX_3X2_F m = {};
    m._11 = sx;
    m._22 = sy;
    m._31 = cx - sx * cx;
    m._32 = cy - sy * cy;
    return m;
}

inline D2D1_MATRIX_3X2_F MatrixMultiply(const D2D1_MATRIX_3X2_F& a, const D2D1_MATRIX_3X2_F& b) {
    D2D1_MATRIX_3X2_F r = {};
    r._11 = a._11 * b._11 + a._12 * b._21;
    r._12 = a._11 * b._12 + a._12 * b._22;
    r._21 = a._21 * b._11 + a._22 * b._21;
    r._22 = a._21 * b._12 + a._22 * b._22;
    r._31 = a._31 * b._11 + a._32 * b._21 + b._31;
    r._32 = a._31 * b._12 + a._32 * b._22 + b._32;
    return r;
}

inline bool GuidEquals(const GUID& a, const GUID& b) { return memcmp(&a, &b, sizeof(GUID)) == 0; }

inline int64_t GetUtcNow100ns() {
    FILETIME ft = {};
    GetSystemTimeAsFileTime(&ft);
    return (static_cast<int64_t>(ft.dwHighDateTime) << 32) | static_cast<int64_t>(ft.dwLowDateTime);
}

// ============================================================================
// UTF-8 / URL / Minimal JSON Utilities (for LRCLIB & Open-Meteo)
// ============================================================================
std::wstring Utf8ToWide(const std::string& utf8) {
    if (utf8.empty()) return {};
    int needed = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
    if (needed <= 0) return {};
    std::wstring out(needed, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), out.data(), needed);
    return out;
}

std::string WideToUtf8(const std::wstring& wide) {
    if (wide.empty()) return {};
    int needed = WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), nullptr, 0, nullptr, nullptr);
    if (needed <= 0) return {};
    std::string out(needed, '\0');
    WideCharToMultiByte(CP_UTF8, 0, wide.data(), static_cast<int>(wide.size()), out.data(), needed, nullptr, nullptr);
    return out;
}

std::wstring UrlEncodeWide(const std::wstring& input) {
    std::string utf8 = WideToUtf8(input);
    static constexpr wchar_t kHex[] = L"0123456789ABCDEF";
    std::wstring out;
    out.reserve(utf8.size() * 2);
    for (unsigned char c : utf8) {
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
            c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back(static_cast<wchar_t>(c));
        } else {
            out.push_back(L'%');
            out.push_back(kHex[(c >> 4) & 0xF]);
            out.push_back(kHex[c & 0xF]);
        }
    }
    return out;
}

static std::mutex g_httpHandlesMutex;
static std::vector<HINTERNET> g_activeHttpHandles;

static bool TrackHttpHandle(HINTERNET h) {
    if (!h) return false;
    std::lock_guard<std::mutex> lk(g_httpHandlesMutex);
    if (g_stopRequested.load()) {
        WinHttpCloseHandle(h);
        return false;
    }
    g_activeHttpHandles.push_back(h);
    return true;
}

static void CloseTrackedHttpHandle(HINTERNET& h) {
    if (!h) return;
    bool shouldClose = false;
    {
        std::lock_guard<std::mutex> lk(g_httpHandlesMutex);
        auto it = std::find(g_activeHttpHandles.begin(), g_activeHttpHandles.end(), h);
        if (it != g_activeHttpHandles.end()) {
            g_activeHttpHandles.erase(it);
            shouldClose = true;
        }
    }
    HINTERNET raw = h;
    h = nullptr;
    if (shouldClose) WinHttpCloseHandle(raw);
}

static HINTERNET OpenTrackedHttpSession(DWORD accessType) {
    if (g_stopRequested.load()) return nullptr;
    HINTERNET h = WinHttpOpen(L"WindhawkDynamicIsland/" WH_MOD_VERSION, accessType,
                              WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
    if (!TrackHttpHandle(h)) return nullptr;
    return h;
}

static void CancelAllActiveHttpSessions() {
    std::vector<HINTERNET> toClose;
    {
        std::lock_guard<std::mutex> lk(g_httpHandlesMutex);
        toClose.swap(g_activeHttpHandles);
    }
    // Close in reverse order (requests -> connections -> sessions) to abort synchronous WinHTTP calls immediately
    for (auto it = toClose.rbegin(); it != toClose.rend(); ++it) {
        WinHttpCloseHandle(*it);
    }
}

std::string HttpRequestUtf8(const wchar_t* method, const wchar_t* host, const wchar_t* path,
                            const wchar_t* extraHeaders = nullptr, const std::string* body = nullptr,
                            DWORD* outStatus = nullptr) {
    if (outStatus) *outStatus = 0;
    std::string result;
    if (g_stopRequested.load()) return result;
    HINTERNET hSession = OpenTrackedHttpSession(WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY);
    if (!hSession) return result;
    if (g_stopRequested.load()) { CloseTrackedHttpHandle(hSession); return result; }
    WinHttpSetTimeouts(hSession, 3500, 3500, 3500, 4500);

    HINTERNET hConnect = g_stopRequested.load() ? nullptr : WinHttpConnect(hSession, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (TrackHttpHandle(hConnect)) {
        HINTERNET hReq = g_stopRequested.load() ? nullptr : WinHttpOpenRequest(hConnect, method, path, nullptr, WINHTTP_NO_REFERER,
                                                                               WINHTTP_DEFAULT_ACCEPT_TYPES, WINHTTP_FLAG_SECURE);
        if (TrackHttpHandle(hReq)) {
            LPCWSTR hdrs = (extraHeaders && extraHeaders[0] != L'\0') ? extraHeaders : WINHTTP_NO_ADDITIONAL_HEADERS;
            DWORD hdrLen = (extraHeaders && extraHeaders[0] != L'\0') ? static_cast<DWORD>(-1L) : 0;
            LPVOID optData = (body && !body->empty()) ? const_cast<char*>(body->data()) : WINHTTP_NO_REQUEST_DATA;
            DWORD optLen = (body && !body->empty()) ? static_cast<DWORD>(body->size()) : 0;

            if (!g_stopRequested.load() &&
                WinHttpSendRequest(hReq, hdrs, hdrLen, optData, optLen, optLen, 0) &&
                WinHttpReceiveResponse(hReq, nullptr)) {
                DWORD status = 0;
                DWORD sz = sizeof(status);
                WinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                    WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX);
                if (outStatus) *outStatus = status;
                if (status == 200) {
                    DWORD avail = 0;
                    while (!g_stopRequested.load() && WinHttpQueryDataAvailable(hReq, &avail) && avail > 0 && result.size() < 512 * 1024) {
                        std::string chunk(avail, '\0');
                        DWORD read = 0;
                        if (WinHttpReadData(hReq, chunk.data(), avail, &read) && read > 0) {
                            chunk.resize(read);
                            result += chunk;
                        } else {
                            break;
                        }
                    }
                }
            }
            CloseTrackedHttpHandle(hReq);
        }
        CloseTrackedHttpHandle(hConnect);
    }
    CloseTrackedHttpHandle(hSession);
    return result;
}

std::string HttpGetUtf8(const wchar_t* host, const wchar_t* path) {
    return HttpRequestUtf8(L"GET", host, path);
}

std::string HttpRequestLocalUtf8(const wchar_t* host, INTERNET_PORT port, const wchar_t* method,
                                 const wchar_t* path, const std::wstring& token,
                                 const std::string* jsonBody = nullptr, int timeoutMs = 1200,
                                 DWORD* outStatus = nullptr) {
    if (outStatus) *outStatus = 0;
    std::string result;
    if (g_stopRequested.load()) return result;
    HINTERNET hSession = OpenTrackedHttpSession(WINHTTP_ACCESS_TYPE_NO_PROXY);
    if (!hSession) return result;
    if (g_stopRequested.load()) { CloseTrackedHttpHandle(hSession); return result; }
    WinHttpSetTimeouts(hSession, timeoutMs, timeoutMs, timeoutMs, timeoutMs + 500);

    HINTERNET hConnect = g_stopRequested.load() ? nullptr : WinHttpConnect(hSession, host, port, 0);
    if (TrackHttpHandle(hConnect)) {
        HINTERNET hReq = g_stopRequested.load() ? nullptr : WinHttpOpenRequest(hConnect, method, path, nullptr, WINHTTP_NO_REFERER,
                                                                               WINHTTP_DEFAULT_ACCEPT_TYPES, 0);
        if (TrackHttpHandle(hReq)) {
            std::wstring hdrs = L"X-Veil-Client: Dynamic Island\r\nConnection: close\r\n";
            if (!token.empty()) hdrs += L"X-Veil-Token: " + token + L"\r\n";
            if (jsonBody) hdrs += L"Content-Type: application/json; charset=utf-8\r\n";

            LPVOID optData = (jsonBody && !jsonBody->empty()) ? const_cast<char*>(jsonBody->data()) : WINHTTP_NO_REQUEST_DATA;
            DWORD optLen = (jsonBody && !jsonBody->empty()) ? static_cast<DWORD>(jsonBody->size()) : 0;

            if (!g_stopRequested.load() &&
                WinHttpSendRequest(hReq, hdrs.c_str(), static_cast<DWORD>(-1L), optData, optLen, optLen, 0) &&
                WinHttpReceiveResponse(hReq, nullptr)) {
                DWORD status = 0, sz = sizeof(status);
                WinHttpQueryHeaders(hReq, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                    WINHTTP_HEADER_NAME_BY_INDEX, &status, &sz, WINHTTP_NO_HEADER_INDEX);
                if (outStatus) *outStatus = status;
                DWORD avail = 0;
                while (!g_stopRequested.load() && WinHttpQueryDataAvailable(hReq, &avail) && avail > 0 && result.size() < 2 * 1024 * 1024) {
                    std::string chunk(avail, '\0');
                    DWORD read = 0;
                    if (WinHttpReadData(hReq, chunk.data(), avail, &read) && read > 0) {
                        chunk.resize(read);
                        result += chunk;
                    } else {
                        break;
                    }
                }
            }
            CloseTrackedHttpHandle(hReq);
        }
        CloseTrackedHttpHandle(hConnect);
    }
    CloseTrackedHttpHandle(hSession);
    return result;
}

std::string JsonEscapeUtf8(const std::string& s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (unsigned char c : s) {
        if (c == '"') out += "\\\"";
        else if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else if (c >= 0x20) out.push_back(static_cast<char>(c));
    }
    return out;
}

bool JsonExtractBool(const std::string& json, const char* key, bool defaultVal = false, size_t startPos = 0) {
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle, startPos);
    if (pos == std::string::npos) return defaultVal;
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return defaultVal;
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n')) ++pos;
    if (json.compare(pos, 4, "true") == 0) return true;
    if (json.compare(pos, 5, "false") == 0) return false;
    return defaultVal;
}

std::string JsonExtractObject(const std::string& json, const char* key, size_t startPos = 0) {
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle, startPos);
    if (pos == std::string::npos) return {};
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return {};
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n')) ++pos;
    if (pos >= json.size() || json[pos] != '{') return {};
    size_t objStart = pos;
    int depth = 0;
    bool inStr = false;
    while (pos < json.size()) {
        char c = json[pos++];
        if (inStr) {
            if (c == '\\' && pos < json.size()) ++pos;
            else if (c == '"') inStr = false;
        } else {
            if (c == '"') inStr = true;
            else if (c == '{') ++depth;
            else if (c == '}') { --depth; if (depth == 0) return json.substr(objStart, pos - objStart); }
        }
    }
    return {};
}

std::vector<std::string> JsonExtractObjectArray(const std::string& json, const char* key, size_t maxCount = 250) {
    std::vector<std::string> items;
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle);
    if (pos == std::string::npos) return items;
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return items;
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n')) ++pos;
    if (pos >= json.size() || json[pos] != '[') return items;
    ++pos;
    size_t n = json.size();
    while (pos < n && items.size() < maxCount) {
        while (pos < n && json[pos] != '{' && json[pos] != ']') ++pos;
        if (pos >= n || json[pos] == ']') break;
        size_t objStart = pos;
        int depth = 0;
        bool inStr = false;
        while (pos < n) {
            char c = json[pos++];
            if (inStr) {
                if (c == '\\' && pos < n) ++pos;
                else if (c == '"') inStr = false;
            } else {
                if (c == '"') inStr = true;
                else if (c == '{') ++depth;
                else if (c == '}') { --depth; if (depth == 0) break; }
            }
        }
        items.push_back(json.substr(objStart, pos - objStart));
    }
    return items;
}

std::string JsonExtractString(const std::string& json, const char* key, size_t startPos = 0) {
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle, startPos);
    if (pos == std::string::npos) return {};
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return {};
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '\r' || json[pos] == '\n')) ++pos;
    if (pos >= json.size() || json[pos] != '"') return {};
    ++pos;

    std::string out;
    while (pos < json.size()) {
        char c = json[pos++];
        if (c == '"') break;
        if (c == '\\' && pos < json.size()) {
            char e = json[pos++];
            if (e == 'n') out.push_back('\n');
            else if (e == 'r') out.push_back('\r');
            else if (e == 't') out.push_back('\t');
            else if (e == '"' || e == '\\' || e == '/') out.push_back(e);
            else if (e == 'u' && pos + 4 <= json.size()) {
                unsigned int cp = 0;
                if (sscanf(json.substr(pos, 4).c_str(), "%x", &cp) == 1) {
                    pos += 4;
                    // Decode UTF-16 surrogate pairs (e.g. \uD83D\uDD25 -> 🔥, \uD83C\uDFAE -> 🎮)
                    if (cp >= 0xD800u && cp <= 0xDBFFu && pos + 6 <= json.size() &&
                        json[pos] == '\\' && json[pos + 1] == 'u') {
                        unsigned int lo = 0;
                        if (sscanf(json.substr(pos + 2, 4).c_str(), "%x", &lo) == 1 && lo >= 0xDC00u && lo <= 0xDFFFu) {
                            cp = 0x10000u + ((cp - 0xD800u) << 10) + (lo - 0xDC00u);
                            pos += 6;
                        }
                    }
                    if (cp < 0x80u) {
                        out.push_back(static_cast<char>(cp));
                    } else if (cp < 0x800u) {
                        out.push_back(static_cast<char>(0xC0u | (cp >> 6)));
                        out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                    } else if (cp < 0x10000u) {
                        if (cp < 0xD800u || cp > 0xDFFFu) {
                            out.push_back(static_cast<char>(0xE0u | (cp >> 12)));
                            out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
                            out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                        }
                    } else if (cp <= 0x10FFFFu) {
                        out.push_back(static_cast<char>(0xF0u | (cp >> 18)));
                        out.push_back(static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu)));
                        out.push_back(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
                        out.push_back(static_cast<char>(0x80u | (cp & 0x3Fu)));
                    }
                } else {
                    pos += 4;
                }
            }
        } else {
            out.push_back(c);
        }
    }
    return out;
}

bool JsonExtractDouble(const std::string& json, const char* key, double& outVal, size_t startPos = 0) {
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle, startPos);
    if (pos == std::string::npos) return false;
    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return false;
    ++pos;
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == '"')) ++pos;
    if (pos >= json.size()) return false;
    char* endPtr = nullptr;
    double v = strtod(json.c_str() + pos, &endPtr);
    if (endPtr == json.c_str() + pos) return false;
    outVal = v;
    return true;
}

std::vector<double> JsonExtractDoubleArray(const std::string& json, const char* key, size_t startPos = 0, size_t maxCount = 24) {
    std::vector<double> vals;
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle, startPos);
    if (pos == std::string::npos) return vals;
    pos = json.find('[', pos + needle.size());
    if (pos == std::string::npos) return vals;
    ++pos;
    while (pos < json.size() && vals.size() < maxCount) {
        while (pos < json.size() && (json[pos] == ' ' || json[pos] == ',' || json[pos] == '\n' || json[pos] == '\r')) ++pos;
        if (pos >= json.size() || json[pos] == ']') break;
        char* endPtr = nullptr;
        double v = strtod(json.c_str() + pos, &endPtr);
        if (endPtr == json.c_str() + pos) break;
        vals.push_back(v);
        pos = static_cast<size_t>(endPtr - json.c_str());
    }
    return vals;
}

std::vector<std::string> JsonExtractStringArray(const std::string& json, const char* key, size_t startPos = 0, size_t maxCount = 8) {
    std::vector<std::string> vals;
    std::string needle = std::string("\"") + key + "\"";
    size_t pos = json.find(needle, startPos);
    if (pos == std::string::npos) return vals;
    pos = json.find('[', pos + needle.size());
    if (pos == std::string::npos) return vals;
    ++pos;
    while (pos < json.size() && vals.size() < maxCount) {
        while (pos < json.size() && (json[pos] == ' ' || json[pos] == ',' || json[pos] == '\n' || json[pos] == '\r')) ++pos;
        if (pos >= json.size() || json[pos] == ']') break;
        if (json[pos] != '"') break;
        ++pos;
        std::string item;
        while (pos < json.size() && json[pos] != '"') {
            if (json[pos] == '\\' && pos + 1 < json.size()) {
                item.push_back(json[pos + 1]);
                pos += 2;
            } else {
                item.push_back(json[pos++]);
            }
        }
        if (pos < json.size() && json[pos] == '"') ++pos;
        vals.push_back(std::move(item));
    }
    return vals;
}

// ============================================================================
// Lightweight COM Smart Pointer & Spring Engine
// ============================================================================
template <typename T>
class ComPtr {
public:
    ComPtr() = default;
    ~ComPtr() { Reset(); }
    ComPtr(const ComPtr&) = delete;
    ComPtr& operator=(const ComPtr&) = delete;
    ComPtr(ComPtr&& other) noexcept : m_ptr(other.m_ptr) { other.m_ptr = nullptr; }
    ComPtr& operator=(ComPtr&& other) noexcept {
        if (this != &other) { Reset(); m_ptr = other.m_ptr; other.m_ptr = nullptr; }
        return *this;
    }
    void Reset() { if (m_ptr) { m_ptr->Release(); m_ptr = nullptr; } }
    T* Get() const { return m_ptr; }
    T** Put() { Reset(); return &m_ptr; }
    T* operator->() const { return m_ptr; }
    explicit operator bool() const { return m_ptr != nullptr; }
private:
    T* m_ptr = nullptr;
};

struct Spring {
    float value = 0.0f;
    float velocity = 0.0f;
    float target = 0.0f;
    float stiffness = 360.0f;
    float damping = 26.0f;

    void Snap(float v) { value = v; target = v; velocity = 0.0f; }
    void Configure(float k, float c) { stiffness = k; damping = c; }
    void Step(float dt) {
        constexpr float kSub = 1.0f / 240.0f;
        float rem = ClampF(dt, 0.0f, 0.05f);
        while (rem > 1e-6f) {
            float h = (rem > kSub) ? kSub : rem;
            float f = -stiffness * (value - target) - damping * velocity;
            velocity += f * h;
            value += velocity * h;
            rem -= h;
        }
    }
};

// ============================================================================
// Settings, In-Island Preferences (Persisted via Wh_*Value) & Palettes
// ============================================================================
enum class AnimPreset { Smooth = 0, Snappy, Bouncy, Silky };
enum class AccentTheme { Aurora, Emerald, Amber, Rose, Monochrome };
enum class WeatherProvider { OpenMeteo = 0, Yandex = 1, Wttr = 2 };

const wchar_t* WeatherProviderDisplayName(WeatherProvider p) {
    switch (p) {
        case WeatherProvider::Yandex: return LText(L"Yandex Weather", L"Яндекс Погода");
        case WeatherProvider::Wttr:   return L"wttr.in";
        case WeatherProvider::OpenMeteo:
        default:                      return L"Open-Meteo";
    }
}

struct ThemePalette {
    D2D1_COLOR_F primary;
    D2D1_COLOR_F secondary;
    D2D1_COLOR_F highlight;
};

ThemePalette GetThemePalette(AccentTheme theme) {
    switch (theme) {
        case AccentTheme::Emerald:
            return { MakeColor(0.16f, 0.88f, 0.62f), MakeColor(0.08f, 0.68f, 0.88f), MakeColor(0.58f, 1.00f, 0.84f) };
        case AccentTheme::Amber:
            return { MakeColor(1.00f, 0.72f, 0.24f), MakeColor(0.98f, 0.42f, 0.28f), MakeColor(1.00f, 0.88f, 0.60f) };
        case AccentTheme::Rose:
            return { MakeColor(0.98f, 0.34f, 0.56f), MakeColor(0.76f, 0.32f, 0.96f), MakeColor(1.00f, 0.70f, 0.82f) };
        case AccentTheme::Monochrome:
            return { MakeColor(0.86f, 0.88f, 0.94f), MakeColor(0.58f, 0.62f, 0.70f), MakeColor(1.00f, 1.00f, 1.00f) };
        case AccentTheme::Aurora:
        default:
            return { MakeColor(0.56f, 0.44f, 1.00f), MakeColor(0.22f, 0.76f, 1.00f), MakeColor(0.76f, 0.74f, 1.00f) };
    }
}

struct PinnedAppItem {
    std::wstring name;
    std::wstring target;
};

struct CalendarEventItem {
    int year = 2026;
    int month = 1;
    int day = 1;
    int hour = 12;
    int minute = 0;
    std::wstring text;
    bool fired = false;
};

struct QuickPrefs {
    bool lightTheme = false;          // false = Dark (Black), true = Light (Pearl White)
    bool closeOnOutsideClick = true;  // Click desktop / anywhere outside to close
    bool alwaysOnTop = true;          // Stay above fullscreen/borderless apps & taskbar
    bool hideInFullscreen = true;     // Auto-hide in fullscreen games / videos
    bool enableGlobalHotkey = true;   // Alt+Space toggles island from anywhere
    int presetOverride = -1;          // -1 = use Windhawk setting, 0..3 = local override
    int volumeStepOverride = 0;       // 0 = use Windhawk setting, 1..25 = local override (%)
    int brightnessStepOverride = 0;   // 0 = use Windhawk setting, 1..25 = local override (%)
    int weatherProviderOverride = -1; // -1 = use Windhawk setting, 0..2 = local override
    int tabAnimStyle = 0;             // 0 = Carousel (default), 1 = Zoom, 2 = Fade, 3 = None
    int idleSlotCount = 3;            // 1..6 visible slots in collapsed Idle pill
    int idleSlots[6] = { 0, 1, 2, 3, 4, 5 }; // 0=Time,1=Date,2=Weather,3=CPU,4=RAM,5=Net↓,6=Net↑,7=Layout,8=Empty,9=Veil
    std::vector<std::wstring> savedCities; // User's saved weather cities
    int activeCityIdx = 0;            // 0 = Auto (IP), 1..N = savedCities[idx-1]
    int notifDurationSec = 5;         // Notification toast display duration (2..15 sec)
    int hideWinToastsOverride = -1;   // -1 = use Windhawk setting, 0 = off, 1 = on
    bool defaultToSystemTab = true;   // Always open System tab when expanding from Idle
    int monitorIdx = 0;               // 0 = Primary, 1..N = other monitors
    int offsetXOverride = 0;          // Horizontal offset in DIP (-600..600)
    int topMarginOverride = -1;       // -1 = use Windhawk setting, 0..80 = local override
    int accentOverride = -1;          // -1 = use Windhawk setting, 0..4 = AccentTheme override
    int glassOpacityOverride = 0;     // 0 = use Windhawk setting, 70..100 = local override (%)
    int scaleOverride = 0;            // 0 = use Windhawk setting, 80..130 = local override (%)
    uint32_t visibleTabsMask = 0x7F;  // Bits 0..6 for Media,Weather,System,Audio,Monitor,Shelf,Veil
    bool pinnedAppsInit = false;
    std::vector<PinnedAppItem> pinnedApps; // Up to 8 quick-launch apps/folders/URLs
    std::vector<CalendarEventItem> calEvents; // Up to 32 scheduled calendar reminders
};

static int GetUserInt(PCWSTR key, int defVal) {
    return Wh_GetIntValue(GetUserStorageKey(key).c_str(), defVal);
}

static void SetUserInt(PCWSTR key, int val) {
    Wh_SetIntValue(GetUserStorageKey(key).c_str(), val);
}

static std::wstring GetUserStr(PCWSTR key, size_t cap = 512) {
    std::vector<wchar_t> buf(cap, L'\0');
    size_t n = Wh_GetStringValue(GetUserStorageKey(key).c_str(), buf.data(), cap);
    if (n == 0) return {};
    return std::wstring(buf.data());
}

static void SetUserStr(PCWSTR key, PCWSTR val) {
    Wh_SetStringValue(GetUserStorageKey(key).c_str(), val);
}

static void DelUserVal(PCWSTR key) {
    Wh_DeleteValue(GetUserStorageKey(key).c_str());
}

static constexpr size_t kMaxPinTargetLen = 2048;

void LoadQuickPrefs(QuickPrefs& p) {
    p.lightTheme = GetUserInt(L"LightTheme", 0) != 0;
    p.closeOnOutsideClick = GetUserInt(L"CloseOnOutsideClick", 1) != 0;
    p.alwaysOnTop = GetUserInt(L"AlwaysOnTop", 1) != 0;
    p.hideInFullscreen = GetUserInt(L"HideInFullscreen", 1) != 0;
    p.enableGlobalHotkey = GetUserInt(L"EnableGlobalHotkey", 1) != 0;

    int po = GetUserInt(L"PresetOverride", -1);
    p.presetOverride = (po >= -1 && po <= 3) ? po : -1;
    int vs = GetUserInt(L"VolumeStepOverride", 0);
    p.volumeStepOverride = (vs >= 0 && vs <= 25) ? vs : 0;
    int bs = GetUserInt(L"BrightnessStepOverride", 0);
    p.brightnessStepOverride = (bs >= 0 && bs <= 25) ? bs : 0;
    int wp = GetUserInt(L"WeatherProviderOverride", -1);
    p.weatherProviderOverride = (wp >= -1 && wp <= 2) ? wp : -1;
    int ta = GetUserInt(L"TabAnimStyle", 0);
    p.tabAnimStyle = (ta >= 0 && ta <= 3) ? ta : 0;

    int cnt = GetUserInt(L"IdleSlotCount", 3);
    p.idleSlotCount = (cnt >= 1 && cnt <= 6) ? cnt : 3;
    for (int i = 0; i < 6; ++i) {
        wchar_t kName[24];
        swprintf_s(kName, L"IdleSlot%d", i);
        int v = GetUserInt(kName, i);
        p.idleSlots[i] = (v >= 0 && v <= 9) ? v : i;
    }

    p.savedCities.clear();
    int cityCnt = GetUserInt(L"SavedCityCount", 0);
    if (cityCnt < 0) cityCnt = 0;
    if (cityCnt > 7) cityCnt = 7;
    for (int i = 0; i < cityCnt; ++i) {
        wchar_t kName[24];
        swprintf_s(kName, L"SavedCity%d", i);
        std::wstring city = GetUserStr(kName, 128);
        if (!city.empty()) p.savedCities.push_back(std::move(city));
    }
    p.activeCityIdx = GetUserInt(L"ActiveCityIdx", 0);
    if (p.activeCityIdx < 0 || p.activeCityIdx > static_cast<int>(p.savedCities.size())) p.activeCityIdx = 0;

    int nd = GetUserInt(L"NotifDurationSec", 5);
    p.notifDurationSec = (nd >= 2 && nd <= 15) ? nd : 5;
    int ht = GetUserInt(L"HideWinToastsOverride", -1);
    p.hideWinToastsOverride = (ht >= -1 && ht <= 1) ? ht : -1;
    p.defaultToSystemTab = GetUserInt(L"DefaultToSystemTab", 1) != 0;

    int mi = GetUserInt(L"MonitorIdx", 0);
    p.monitorIdx = (mi >= 0 && mi <= 8) ? mi : 0;
    int ox = GetUserInt(L"OffsetXOverride", 0);
    p.offsetXOverride = static_cast<int>(ClampF(static_cast<float>(ox), -600.0f, 600.0f));
    int tm = GetUserInt(L"TopMarginOverride", -1);
    p.topMarginOverride = (tm >= -1 && tm <= 80) ? tm : -1;
    int ac = GetUserInt(L"AccentOverride", -1);
    p.accentOverride = (ac >= -1 && ac <= 4) ? ac : -1;
    int go = GetUserInt(L"GlassOpacityOverride", 0);
    p.glassOpacityOverride = (go == 0 || (go >= 70 && go <= 100)) ? go : 0;
    int sc = GetUserInt(L"ScaleOverride", 0);
    p.scaleOverride = (sc == 0 || (sc >= 80 && sc <= 130)) ? sc : 0;

    uint32_t vm = static_cast<uint32_t>(GetUserInt(L"VisibleTabsMask", 0x7F)) & 0x7Fu;
    p.visibleTabsMask = (vm != 0) ? vm : 0x7Fu;

    p.pinnedAppsInit = GetUserInt(L"PinnedAppsInit", 0) != 0;
    p.pinnedApps.clear();
    if (p.pinnedAppsInit) {
        int appCnt = GetUserInt(L"PinnedAppCount", 0);
        if (appCnt < 0) appCnt = 0;
        if (appCnt > 8) appCnt = 8;
        for (int i = 0; i < appCnt; ++i) {
            wchar_t kN[28], kT[28];
            swprintf_s(kN, L"PinnedAppName%d", i);
            swprintf_s(kT, L"PinnedAppTarget%d", i);
            std::wstring nm = GetUserStr(kN, 128);
            std::wstring tg = GetUserStr(kT, kMaxPinTargetLen + 8);
            if (!nm.empty() && !tg.empty()) p.pinnedApps.push_back({ std::move(nm), std::move(tg) });
        }
    } else {
        p.pinnedAppsInit = true;
        p.pinnedApps = {
            { LText(L"📁 Explorer",   L"📁 Проводник"),   L"explorer.exe" },
            { LText(L"📝 Notepad",    L"📝 Блокнот"),     L"notepad.exe" },
            { LText(L"🧮 Calculator", L"🧮 Калькулятор"), L"calc.exe" },
            { LText(L"💻 Terminal",   L"💻 Терминал"),    L"cmd.exe" }
        };
    }

    p.calEvents.clear();
    int evCnt = GetUserInt(L"CalEventCount", 0);
    if (evCnt < 0) evCnt = 0;
    if (evCnt > 32) evCnt = 32;
    for (int i = 0; i < evCnt; ++i) {
        wchar_t kM[28], kX[28];
        swprintf_s(kM, L"CalEventMeta%d", i);
        swprintf_s(kX, L"CalEventText%d", i);
        std::wstring meta = GetUserStr(kM, 64);
        std::wstring txt = GetUserStr(kX, 256);
        int yy = 0, mm = 0, dd = 0, hh = 0, mn = 0, fd = 0;
        if (!meta.empty() && !txt.empty() &&
            swscanf_s(meta.c_str(), L"%d-%d-%d %d:%d %d", &yy, &mm, &dd, &hh, &mn, &fd) == 6) {
            CalendarEventItem ev;
            ev.year = yy; ev.month = mm; ev.day = dd; ev.hour = hh; ev.minute = mn;
            ev.fired = (fd != 0);
            ev.text = std::move(txt);
            p.calEvents.push_back(std::move(ev));
        }
    }
}

void SaveQuickPrefs(const QuickPrefs& p) {
    SetUserInt(L"LightTheme", p.lightTheme ? 1 : 0);
    SetUserInt(L"CloseOnOutsideClick", p.closeOnOutsideClick ? 1 : 0);
    SetUserInt(L"AlwaysOnTop", p.alwaysOnTop ? 1 : 0);
    SetUserInt(L"HideInFullscreen", p.hideInFullscreen ? 1 : 0);
    SetUserInt(L"EnableGlobalHotkey", p.enableGlobalHotkey ? 1 : 0);
    SetUserInt(L"PresetOverride", p.presetOverride);
    SetUserInt(L"VolumeStepOverride", p.volumeStepOverride);
    SetUserInt(L"BrightnessStepOverride", p.brightnessStepOverride);
    SetUserInt(L"WeatherProviderOverride", p.weatherProviderOverride);
    SetUserInt(L"TabAnimStyle", p.tabAnimStyle);
    SetUserInt(L"IdleSlotCount", p.idleSlotCount);
    for (int i = 0; i < 6; ++i) {
        wchar_t kName[24];
        swprintf_s(kName, L"IdleSlot%d", i);
        SetUserInt(kName, p.idleSlots[i]);
    }
    SetUserInt(L"ActiveCityIdx", p.activeCityIdx);
    SetUserInt(L"NotifDurationSec", p.notifDurationSec);
    SetUserInt(L"HideWinToastsOverride", p.hideWinToastsOverride);
    SetUserInt(L"DefaultToSystemTab", p.defaultToSystemTab ? 1 : 0);
    SetUserInt(L"MonitorIdx", p.monitorIdx);
    SetUserInt(L"OffsetXOverride", p.offsetXOverride);
    SetUserInt(L"TopMarginOverride", p.topMarginOverride);
    SetUserInt(L"AccentOverride", p.accentOverride);
    SetUserInt(L"GlassOpacityOverride", p.glassOpacityOverride);
    SetUserInt(L"ScaleOverride", p.scaleOverride);
    SetUserInt(L"VisibleTabsMask", static_cast<int>(p.visibleTabsMask & 0x7Fu));

    int cityCnt = static_cast<int>(std::min<size_t>(p.savedCities.size(), 7));
    SetUserInt(L"SavedCityCount", cityCnt);
    for (int i = 0; i < cityCnt; ++i) {
        wchar_t kName[24];
        swprintf_s(kName, L"SavedCity%d", i);
        SetUserStr(kName, p.savedCities[i].c_str());
    }
    for (int i = cityCnt; i < 7; ++i) {
        wchar_t kName[24];
        swprintf_s(kName, L"SavedCity%d", i);
        DelUserVal(kName);
    }

    SetUserInt(L"PinnedAppsInit", p.pinnedAppsInit ? 1 : 0);
    int appCnt = static_cast<int>(std::min<size_t>(p.pinnedApps.size(), 8));
    SetUserInt(L"PinnedAppCount", appCnt);
    for (int i = 0; i < appCnt; ++i) {
        wchar_t kN[28], kT[28];
        swprintf_s(kN, L"PinnedAppName%d", i);
        swprintf_s(kT, L"PinnedAppTarget%d", i);
        SetUserStr(kN, p.pinnedApps[i].name.c_str());
        SetUserStr(kT, p.pinnedApps[i].target.c_str());
    }
    for (int i = appCnt; i < 8; ++i) {
        wchar_t kN[28], kT[28];
        swprintf_s(kN, L"PinnedAppName%d", i);
        swprintf_s(kT, L"PinnedAppTarget%d", i);
        DelUserVal(kN);
        DelUserVal(kT);
    }

    int evCnt = static_cast<int>(std::min<size_t>(p.calEvents.size(), 32));
    SetUserInt(L"CalEventCount", evCnt);
    for (int i = 0; i < evCnt; ++i) {
        wchar_t kM[28], kX[28], meta[48];
        swprintf_s(kM, L"CalEventMeta%d", i);
        swprintf_s(kX, L"CalEventText%d", i);
        swprintf_s(meta, L"%04d-%02d-%02d %02d:%02d %d",
                   p.calEvents[i].year, p.calEvents[i].month, p.calEvents[i].day,
                   p.calEvents[i].hour, p.calEvents[i].minute, p.calEvents[i].fired ? 1 : 0);
        SetUserStr(kM, meta);
        SetUserStr(kX, p.calEvents[i].text.c_str());
    }
    for (int i = evCnt; i < 32; ++i) {
        wchar_t kM[28], kX[28];
        swprintf_s(kM, L"CalEventMeta%d", i);
        swprintf_s(kX, L"CalEventText%d", i);
        DelUserVal(kM);
        DelUserVal(kX);
    }
}

struct ModSettings {
    int topMargin = 10;
    int offsetX = 0;
    int scalePercent = 100;
    AnimPreset animPreset = AnimPreset::Smooth;
    AccentTheme accentTheme = AccentTheme::Aurora;
    int glassOpacity = 100;
    int rimBrightness = 100;
    int shadowStrength = 100;
    int volumeScrollStep = 4;
    int brightnessScrollStep = 5;
    bool enableMedia = true;
    bool enableLyrics = true;
    bool enableCoverArtFallback = false;
    bool showLyricsInCompact = false;
    bool enableWeather = true;
    WeatherProvider weatherProvider = WeatherProvider::OpenMeteo;
    std::wstring yandexWeatherApiKey;
    std::wstring weatherCity;
    bool enableVolumeHud = true;
    bool enableBrightnessHud = true;
    bool enableKeyboardHud = true;
    bool enablePrivacyIndicators = true;
    bool enableBluetoothHud = true;
    bool enableUsbHud = true;
    bool enableBatteryHud = true;
    bool enableNotifications = true;
    bool hideWindowsToasts = false;
    bool enableVeilIntegration = false;
};

std::mutex g_settingsMutex;
ModSettings g_settings;

ModSettings GetSettingsSnapshot() {
    std::lock_guard<std::mutex> lock(g_settingsMutex);
    return g_settings;
}

void LoadSettingsFromWindhawk() {
    ModSettings s;
    s.topMargin = static_cast<int>(ClampF(static_cast<float>(Wh_GetIntSetting(L"topMargin")), 0.0f, 80.0f));
    s.offsetX = static_cast<int>(ClampF(static_cast<float>(Wh_GetIntSetting(L"offsetX")), -600.0f, 600.0f));
    int scale = Wh_GetIntSetting(L"scalePercent");
    s.scalePercent = static_cast<int>(ClampF(static_cast<float>(scale > 0 ? scale : 100), 80.0f, 130.0f));
    int op = Wh_GetIntSetting(L"glassOpacity");
    s.glassOpacity = static_cast<int>(ClampF(static_cast<float>(op > 0 ? op : 100), 70.0f, 100.0f));
    s.rimBrightness = static_cast<int>(ClampF(static_cast<float>(Wh_GetIntSetting(L"rimBrightness")), 0.0f, 150.0f));
    s.shadowStrength = static_cast<int>(ClampF(static_cast<float>(Wh_GetIntSetting(L"shadowStrength")), 0.0f, 150.0f));
    int vStep = Wh_GetIntSetting(L"volumeScrollStep");
    s.volumeScrollStep = static_cast<int>(ClampF(static_cast<float>(vStep > 0 ? vStep : 4), 1.0f, 25.0f));
    int bStep = Wh_GetIntSetting(L"brightnessScrollStep");
    s.brightnessScrollStep = static_cast<int>(ClampF(static_cast<float>(bStep > 0 ? bStep : 5), 1.0f, 25.0f));

    s.enableMedia = Wh_GetIntSetting(L"enableMedia") != 0;
    s.enableLyrics = Wh_GetIntSetting(L"enableLyrics") != 0;
    s.enableCoverArtFallback = Wh_GetIntSetting(L"enableCoverArtFallback") != 0;
    s.showLyricsInCompact = Wh_GetIntSetting(L"showLyricsInCompact") != 0;
    s.enableWeather = Wh_GetIntSetting(L"enableWeather") != 0;
    s.enableVolumeHud = Wh_GetIntSetting(L"enableVolumeHud") != 0;
    s.enableBrightnessHud = Wh_GetIntSetting(L"enableBrightnessHud") != 0;
    s.enableKeyboardHud = Wh_GetIntSetting(L"enableKeyboardHud") != 0;
    s.enablePrivacyIndicators = Wh_GetIntSetting(L"enablePrivacyIndicators") != 0;
    s.enableBluetoothHud = Wh_GetIntSetting(L"enableBluetoothHud") != 0;
    s.enableUsbHud = Wh_GetIntSetting(L"enableUsbHud") != 0;
    s.enableBatteryHud = Wh_GetIntSetting(L"enableBatteryHud") != 0;
    s.enableNotifications = Wh_GetIntSetting(L"enableNotifications") != 0;
    s.hideWindowsToasts = Wh_GetIntSetting(L"hideWindowsToasts") != 0;
    s.enableVeilIntegration = Wh_GetIntSetting(L"enableVeilIntegration") != 0;

    PCWSTR pStr = Wh_GetStringSetting(L"animationPreset");
    if (wcscmp(pStr, L"snappy") == 0) s.animPreset = AnimPreset::Snappy;
    else if (wcscmp(pStr, L"bouncy") == 0) s.animPreset = AnimPreset::Bouncy;
    else if (wcscmp(pStr, L"silky") == 0) s.animPreset = AnimPreset::Silky;
    else s.animPreset = AnimPreset::Smooth;
    Wh_FreeStringSetting(pStr);

    PCWSTR tStr = Wh_GetStringSetting(L"accentTheme");
    if (wcscmp(tStr, L"emerald") == 0) s.accentTheme = AccentTheme::Emerald;
    else if (wcscmp(tStr, L"amber") == 0) s.accentTheme = AccentTheme::Amber;
    else if (wcscmp(tStr, L"rose") == 0) s.accentTheme = AccentTheme::Rose;
    else if (wcscmp(tStr, L"monochrome") == 0) s.accentTheme = AccentTheme::Monochrome;
    else s.accentTheme = AccentTheme::Aurora;
    Wh_FreeStringSetting(tStr);

    PCWSTR wpStr = Wh_GetStringSetting(L"weatherProvider");
    if (wcscmp(wpStr, L"yandex") == 0) s.weatherProvider = WeatherProvider::Yandex;
    else if (wcscmp(wpStr, L"wttr") == 0) s.weatherProvider = WeatherProvider::Wttr;
    else s.weatherProvider = WeatherProvider::OpenMeteo;
    Wh_FreeStringSetting(wpStr);

    PCWSTR ykStr = Wh_GetStringSetting(L"yandexWeatherApiKey");
    {
        std::wstring k = ykStr;
        while (!k.empty() && (k.front() == L' ' || k.front() == L'\t' || k.front() == L'\r' || k.front() == L'\n')) k.erase(k.begin());
        while (!k.empty() && (k.back() == L' ' || k.back() == L'\t' || k.back() == L'\r' || k.back() == L'\n')) k.pop_back();
        s.yandexWeatherApiKey = std::move(k);
    }
    Wh_FreeStringSetting(ykStr);

    PCWSTR cityStr = Wh_GetStringSetting(L"weatherCity");
    {
        std::wstring c = cityStr;
        while (!c.empty() && (c.front() == L' ' || c.front() == L'\t')) c.erase(c.begin());
        while (!c.empty() && (c.back() == L' ' || c.back() == L'\t')) c.pop_back();
        s.weatherCity = std::move(c);
    }
    Wh_FreeStringSetting(cityStr);

    std::lock_guard<std::mutex> lock(g_settingsMutex);
    g_settings = s;
}

// ============================================================================
// Shared Live State Structures (Media, Lyrics, Audio Spectrum, Weather, System)
// ============================================================================
struct LyricWord {
    double timeSec = 0.0;
    size_t charStart = 0;
    size_t charEnd = 0;
};

struct LyricLine {
    double timeSec = 0.0;
    std::wstring text;
    std::vector<LyricWord> words; // Populated automatically if Enhanced LRC (<mm:ss.xx>) is present
};

struct MediaSnapshot {
    bool hasSession = false;
    bool isPlaying = false;
    int sessionCount = 0;
    int activeSessionIdx = 0;
    std::wstring title;
    std::wstring artist;
    std::wstring sourceApp;
    double positionSec = 0.0;
    double durationSec = 0.0;
    int64_t positionAnchorUtc100ns = 0;

    // Decoded 32bpp PBGRA album art & adaptive accent colors
    uint32_t artGeneration = 0;
    int artW = 0;
    int artH = 0;
    std::vector<BYTE> artPixels;
    D2D1_COLOR_F artColorA = MakeColor(0.56f, 0.44f, 1.00f);
    D2D1_COLOR_F artColorB = MakeColor(0.22f, 0.76f, 1.00f);

    // Synced lyrics (LRCLIB)
    bool lyricsLoading = false;
    bool hasSyncedLyrics = false;
    double lyricsDurationSec = 0.0;
    std::vector<LyricLine> syncedLyrics;
    std::wstring plainLyricsPreview;
};

struct DailyWeatherItem {
    bool valid = false;
    std::wstring dayLabel;
    double minTempC = 0.0;
    double maxTempC = 0.0;
    int wmoCode = 0;
    int precipProb = -1;
};

struct WeatherSnapshot {
    bool valid = false;
    std::wstring providerName = L"Open-Meteo";
    std::wstring statusMessage;
    std::wstring city = L"—";
    double tempC = 0.0;
    double feelsLikeC = 0.0;
    int humidity = 0;
    double windKmh = 0.0;
    double windGustKmh = 0.0;
    std::wstring windDir;
    int pressureMmHg = 0;
    int cloudCover = -1;
    double uvIndex = -1.0;
    double visibilityKm = -1.0;
    double dewPointC = -999.0;
    double precipMm = -1.0;
    int aqi = -1;
    double pm25 = -1.0;
    std::wstring sunrise = L"—";
    std::wstring sunset = L"—";
    int wmoCode = 0;
    std::wstring condition = LText(L"Loading...", L"Загрузка...");
    double hourlyTemp[10] = {};
    int hourlyCode[10] = {};
    int hourlyHour[10] = {};
    int hourlyPrecipProb[10] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
    DailyWeatherItem daily[7];
};

struct BluetoothDeviceSnapshot {
    std::wstring id;
    std::wstring name;
    bool connected = false;
    int battery = -1;
};

struct AudioOutputDeviceInfo {
    std::wstring id;
    std::wstring shortName;
    bool isDefault = false;
};

struct AppAudioSessionInfo {
    std::wstring appName;
    float volume = 1.0f;
    bool muted = false;
    bool active = false;
};

struct ScreenshotEntry {
    std::vector<BYTE> pbgra;
    int w = 0;
    int h = 0;
    uint64_t pixelHash = 0;
    std::wstring timeLabel;
    ComPtr<ID2D1Bitmap> bmp;
};

enum class ShotEditTool { Pen = 0, Arrow = 1, Rect = 2, Blur = 3, Marker = 4 };
enum class ShotBlurMode { Mosaic = 0, Gaussian = 1, SolidBlack = 2 };

struct ShotEditOp {
    ShotEditTool tool = ShotEditTool::Pen;
    ShotBlurMode blurMode = ShotBlurMode::Mosaic;
    D2D1_COLOR_F color = { 1.0f, 0.24f, 0.30f, 1.0f };
    float thickness = 4.0f; // base px at 1000px image dimension
    std::vector<D2D1_POINT_2F> pts; // normalized [0..1]
    float x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f; // normalized [0..1]
};

static const D2D1_COLOR_F kShotEditorColors[6] = {
    { 1.00f, 0.24f, 0.30f, 1.0f }, // Red
    { 1.00f, 0.83f, 0.15f, 1.0f }, // Yellow
    { 0.18f, 0.90f, 0.54f, 1.0f }, // Green
    { 0.22f, 0.72f, 1.00f, 1.0f }, // Blue
    { 1.00f, 1.00f, 1.00f, 1.0f }, // White
    { 0.10f, 0.10f, 0.12f, 1.0f }  // Black
};
static const float kShotEditorThicks[3] = { 2.5f, 5.0f, 9.0f };

struct DiskDriveInfo {
    wchar_t letter = L'C';
    std::wstring label;
    std::wstring fsName;
    double freeGb = 0.0;
    double totalGb = 0.0;
    float usedFrac = 0.0f;
    bool isUsbOrRemovable = false;
};

struct SystemTelemetry {
    bool brightnessSupported = false;
    bool brightnessIsLaptop = false;
    float brightnessLevel = 0.75f;

    std::wstring layoutCode = L"EN";
    std::wstring layoutName = L"English";
    std::wstring lastLockName = L"Caps Lock";
    bool lastLockState = false;

    bool micActive = false;
    bool camActive = false;
    std::wstring micApp;
    std::wstring camApp;

    std::vector<BluetoothDeviceSnapshot> connectedBtDevices;
    std::wstring lastBtName = L"Bluetooth";
    bool lastBtConnected = true;
    int lastBtBattery = -1;

    float cpuUsage = 0.0f; // 0..1
    float ramUsage = 0.0f; // 0..1
    float ramUsedGb = 0.0f;
    float ramTotalGb = 0.0f;

    // Live GPU Telemetry (NVML for NVIDIA + display name fallback)
    bool gpuValid = false;
    std::wstring gpuName;
    float gpuUsage = 0.0f;      // 0..1
    int gpuTempC = -1;
    float gpuVramUsedGb = 0.0f;
    float gpuVramTotalGb = 0.0f;
    int gpuPowerW = -1;

    // Logical Disks (C:, D:, ...)
    std::vector<DiskDriveInfo> disks;

    // Live Network Speed
    double netDownBps = 0.0;
    double netUpBps = 0.0;

    // Browser Downloads Watcher
    bool dlActive = false;
    std::wstring dlFileName;
    uint64_t dlBytes = 0;
    double dlSpeedBps = 0.0;
    std::wstring lastDoneDlName;
    std::wstring lastDoneDlPath;
    uint64_t lastDoneDlBytes = 0;
};

std::mutex g_sysMutex;
SystemTelemetry g_sys;

std::mutex g_mediaMutex;
MediaSnapshot g_media;

std::mutex g_weatherMutex;
WeatherSnapshot g_weather;

std::mutex g_spectrumMutex;
float g_audioBands[8] = {};
bool g_audioActive = false;

enum MediaCmd : int {
    MCMD_NONE = 0,
    MCMD_PLAY_PAUSE = 1,
    MCMD_NEXT = 2,
    MCMD_PREV = 3,
    MCMD_SEEK = 4
};

std::atomic<HWND> g_overlayHwnd{ nullptr };
std::atomic<bool> g_btRescanRequested{ false };
std::atomic<bool> g_diskRescanRequested{ false };
std::atomic<bool> g_hideWinToasts{ false };
std::atomic<int> g_pendingBrightnessSet{ -1 };
std::atomic<int> g_pendingMediaCmd{ MCMD_NONE };
std::atomic<int> g_pendingMediaSeekSec{ -1 };
std::atomic<int> g_mediaSessionSwitchDelta{ 0 };
std::atomic<bool> g_mediaPlayingActive{ false };
std::atomic<bool> g_weatherRefreshRequested{ false };
std::atomic<int> g_weatherProviderOverride{ -1 };
std::mutex g_weatherCityMutex;
bool g_weatherCityOverrideActive = false;
std::wstring g_weatherCityOverride;
std::atomic<bool> g_loopbackReinitRequested{ false };
HANDLE g_mediaWakeEvent = nullptr;
HANDLE g_weatherWakeEvent = nullptr;
HANDLE g_sysWakeEvent = nullptr;

static inline void WakeMediaThread() {
    if (g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
}
static inline void WakeWeatherThread() {
    g_weatherRefreshRequested.store(true);
    if (g_weatherWakeEvent) SetEvent(g_weatherWakeEvent);
}
static inline void WakeSysThread() {
    if (g_sysWakeEvent) SetEvent(g_sysWakeEvent);
}

struct ToastNotificationData {
    std::wstring appName;
    std::wstring title;
    std::wstring body;
    std::wstring timeLabel;
    std::vector<BYTE> iconPbgra;
    int iconW = 0;
    int iconH = 0;
};

struct VeilServerInfo {
    std::string id;
    std::wstring name;
    std::wstring displayName;
    std::wstring protocol;
    std::wstring countryCode;
    std::string subscriptionId;
    std::wstring subscriptionTitle;
    std::wstring groupTitle;
    int pingMs = -1; // -1 = none/null
    bool pingFailed = false;
    bool pingPending = false;
    std::wstring ip;
    std::wstring exitIp;
    std::wstring location;
    bool isFavorite = false;
    bool isSelected = false;
    bool isActive = false;
};

struct VeilSubInfo {
    std::string id;
    std::wstring title;
    int serverCount = 0;
    bool updating = false;
    bool pingBusy = false;
};

struct VeilRoutingProfile {
    std::string id;
    std::wstring name;
};

struct VeilSnapshot {
    bool bridgeFound = false;
    bool running = false;
    std::wstring exePath;
    std::wstring version;

    bool connected = false;
    bool connecting = false;
    bool trafficBlocked = false;
    bool isAdmin = false;
    int uptimeSec = 0;
    std::wstring engine;

    double downBps = 0.0;
    double upBps = 0.0;
    double sessionDownBytes = 0.0;
    double sessionUpBytes = 0.0;

    bool hasActiveServer = false;
    VeilServerInfo activeServer;
    bool hasSelectedServer = false;
    VeilServerInfo selectedServer;

    std::wstring exitIp;
    std::wstring exitCountry;
    std::wstring exitCountryCode;
    std::wstring exitCity;
    bool viaVpn = false;

    std::wstring modeValue = L"mixed";   // proxy | tun | mixed
    bool systemProxy = false;
    std::wstring coreEngine = L"Auto";   // Auto | Xray | SingBox

    bool routingEnabled = true;
    std::string activeRoutingProfileId;
    std::wstring activeRoutingProfileName;
    bool killSwitch = false;
    int perAppMode = 0; // 0=off, 1=whitelist, 2=bypass
    bool autoPingEnabled = false;
    bool autoFailoverEnabled = false;
    bool fragmentationEnabled = false;
    bool showPingLocation = true;

    std::vector<VeilRoutingProfile> routingProfiles;
    bool pingBusy = false;
    bool updatingSubs = false;
    int subCount = 0;
    int serverCount = 0;
    int favCount = 0;
    int catalogRevision = -1;

    std::vector<VeilSubInfo> subscriptions;
    std::vector<VeilServerInfo> servers;

    std::wstring lastError;
};

struct VeilCmd {
    std::wstring path;
    std::string jsonBody;
    bool reloadServersAfter = false;
};

std::mutex g_veilMutex;
VeilSnapshot g_veil;
std::mutex g_veilCmdMutex;
std::deque<VeilCmd> g_veilCmdQueue;
std::atomic<bool> g_veilFastPoll{ false };
std::atomic<bool> g_veilRefreshNow{ false };
HANDLE g_veilWakeEvent = nullptr;

std::mutex g_notifMutex;
ToastNotificationData g_lastNotif;

HANDLE g_workerThread = nullptr;
HANDLE g_sysMonitorThread = nullptr;
HANDLE g_mediaThread = nullptr;
HANDLE g_loopbackThread = nullptr;
HANDLE g_weatherThread = nullptr;
HANDLE g_notifThread = nullptr;
HANDLE g_veilThread = nullptr;

// ============================================================================
// 3-Tier Brightness Backend (LCD IOCTL -> DDC/CI -> Gamma LUT with restore)
// ============================================================================
struct PhysicalMonitorEntry {
    HANDLE hPhysicalMonitor;
    WCHAR szPhysicalMonitorDescription[128];
};

enum class BrightnessMode { None, LaptopIoctl, DdcCi, GammaFallback };

class BrightnessBackend {
public:
    BrightnessBackend() {
        m_dxva2 = LoadLibraryExW(L"dxva2.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (m_dxva2) {
            m_getNum = reinterpret_cast<GetNumFn>(GetProcAddress(m_dxva2, "GetNumberOfPhysicalMonitorsFromHMONITOR"));
            m_getMons = reinterpret_cast<GetMonsFn>(GetProcAddress(m_dxva2, "GetPhysicalMonitorsFromHMONITOR"));
            m_getBright = reinterpret_cast<GetBrightFn>(GetProcAddress(m_dxva2, "GetMonitorBrightness"));
            m_setBright = reinterpret_cast<SetBrightFn>(GetProcAddress(m_dxva2, "SetMonitorBrightness"));
            m_destroyMons = reinterpret_cast<DestroyMonsFn>(GetProcAddress(m_dxva2, "DestroyPhysicalMonitors"));
        }
    }

    ~BrightnessBackend() {
        if (m_gammaModified && m_hasOrigGamma) {
            HDC hdc = GetDC(nullptr);
            if (hdc) { SetDeviceGammaRamp(hdc, m_origGamma); ReleaseDC(nullptr, hdc); }
        }
        if (m_dxva2) FreeLibrary(m_dxva2);
    }

    BrightnessMode Detect(int& outPercent) {
        if (QueryLaptopBrightness(outPercent)) { m_mode = BrightnessMode::LaptopIoctl; return m_mode; }
        if (QueryDdcBrightness(outPercent)) { m_mode = BrightnessMode::DdcCi; return m_mode; }
        if (InitGammaFallback()) { m_mode = BrightnessMode::GammaFallback; outPercent = 100; return m_mode; }
        m_mode = BrightnessMode::None;
        return m_mode;
    }

    bool QueryCurrent(int& outPercent) {
        switch (m_mode) {
            case BrightnessMode::LaptopIoctl: return QueryLaptopBrightness(outPercent);
            case BrightnessMode::DdcCi:       return QueryDdcBrightness(outPercent);
            case BrightnessMode::GammaFallback: outPercent = m_gammaPercent; return true;
            default: return false;
        }
    }

    bool SetCurrent(int percent) {
        int clamped = static_cast<int>(ClampF(static_cast<float>(percent), 0.0f, 100.0f));
        switch (m_mode) {
            case BrightnessMode::LaptopIoctl:
                if (SetLaptopBrightness(clamped)) return true;
                if (InitGammaFallback()) { m_mode = BrightnessMode::GammaFallback; return SetGammaBrightness(clamped); }
                return false;
            case BrightnessMode::DdcCi:
                if (SetDdcBrightness(clamped)) return true;
                if (InitGammaFallback()) { m_mode = BrightnessMode::GammaFallback; return SetGammaBrightness(clamped); }
                return false;
            case BrightnessMode::GammaFallback:
                return SetGammaBrightness(clamped);
            default:
                return false;
        }
    }

private:
    bool QueryLaptopBrightness(int& outPercent) {
        HANDLE hLcd = CreateFileW(L"\\\\.\\LCD", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (hLcd == INVALID_HANDLE_VALUE) hLcd = CreateFileW(L"\\\\.\\LCD", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (hLcd == INVALID_HANDLE_VALUE) return false;
        DisplayBrightnessIoctl db = {};
        DWORD ret = 0;
        BOOL ok = DeviceIoControl(hLcd, kIoctlQueryDisplayBrightness, nullptr, 0, &db, sizeof(db), &ret, nullptr);
        CloseHandle(hLcd);
        if (!ok) return false;
        SYSTEM_POWER_STATUS sps = {};
        bool onAc = (GetSystemPowerStatus(&sps) && sps.ACLineStatus == 1);
        int val = onAc ? static_cast<int>(db.ucACBrightness) : static_cast<int>(db.ucDCBrightness);
        if (val > 100) val = static_cast<int>(db.ucACBrightness);
        outPercent = static_cast<int>(ClampF(static_cast<float>(val), 0.0f, 100.0f));
        return true;
    }

    bool SetLaptopBrightness(int percent) {
        HANDLE hLcd = CreateFileW(L"\\\\.\\LCD", GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
        if (hLcd == INVALID_HANDLE_VALUE) return false;
        UCHAR val = static_cast<UCHAR>(ClampF(static_cast<float>(percent), 0.0f, 100.0f));
        DisplayBrightnessIoctl db = { 3, val, val };
        DWORD ret = 0;
        BOOL ok = DeviceIoControl(hLcd, kIoctlSetDisplayBrightness, &db, sizeof(db), nullptr, 0, &ret, nullptr);
        CloseHandle(hLcd);
        return ok == TRUE;
    }

    bool QueryDdcBrightness(int& outPercent) {
        if (!m_getNum || !m_getMons || !m_getBright || !m_destroyMons) return false;
        HMONITOR hMon = MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
        DWORD count = 0;
        if (!m_getNum(hMon, &count) || count == 0) return false;
        std::vector<PhysicalMonitorEntry> mons(count);
        if (!m_getMons(hMon, count, mons.data())) return false;
        bool ok = false;
        DWORD minB = 0, curB = 0, maxB = 100;
        if (m_getBright(mons[0].hPhysicalMonitor, &minB, &curB, &maxB) && maxB > minB) {
            outPercent = static_cast<int>(roundf(ClampF(static_cast<float>(curB - minB) / static_cast<float>(maxB - minB), 0.0f, 1.0f) * 100.0f));
            ok = true;
        }
        m_destroyMons(count, mons.data());
        return ok;
    }

    bool SetDdcBrightness(int percent) {
        if (!m_getNum || !m_getMons || !m_getBright || !m_setBright || !m_destroyMons) return false;
        HMONITOR hMon = MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
        DWORD count = 0;
        if (!m_getNum(hMon, &count) || count == 0) return false;
        std::vector<PhysicalMonitorEntry> mons(count);
        if (!m_getMons(hMon, count, mons.data())) return false;
        bool ok = false;
        DWORD minB = 0, curB = 0, maxB = 100;
        if (m_getBright(mons[0].hPhysicalMonitor, &minB, &curB, &maxB) && maxB > minB) {
            DWORD target = minB + static_cast<DWORD>(roundf(ClampF(static_cast<float>(percent) / 100.0f, 0.0f, 1.0f) * static_cast<float>(maxB - minB)));
            ok = (m_setBright(mons[0].hPhysicalMonitor, target) == TRUE);
        }
        m_destroyMons(count, mons.data());
        return ok;
    }

    bool InitGammaFallback() {
        if (m_hasOrigGamma) return true;
        HDC hdc = GetDC(nullptr);
        if (!hdc) return false;
        BOOL ok = GetDeviceGammaRamp(hdc, m_origGamma);
        ReleaseDC(nullptr, hdc);
        if (ok) { m_hasOrigGamma = true; m_gammaPercent = 100; return true; }
        return false;
    }

    bool SetGammaBrightness(int percent) {
        if (!InitGammaFallback()) return false;
        HDC hdc = GetDC(nullptr);
        if (!hdc) return false;
        float scale = 0.30f + 0.70f * ClampF(static_cast<float>(percent) / 100.0f, 0.0f, 1.0f);
        WORD ramp[3][256];
        for (int c = 0; c < 3; ++c) {
            for (int i = 0; i < 256; ++i) {
                float v = static_cast<float>(m_origGamma[c][i]) * scale;
                if (v > 65535.0f) v = 65535.0f;
                ramp[c][i] = static_cast<WORD>(v);
            }
        }
        BOOL ok = SetDeviceGammaRamp(hdc, ramp);
        ReleaseDC(nullptr, hdc);
        if (ok) { m_gammaModified = true; m_gammaPercent = percent; return true; }
        return false;
    }

    using GetNumFn = BOOL(WINAPI*)(HMONITOR, LPDWORD);
    using GetMonsFn = BOOL(WINAPI*)(HMONITOR, DWORD, PhysicalMonitorEntry*);
    using GetBrightFn = BOOL(WINAPI*)(HANDLE, LPDWORD, LPDWORD, LPDWORD);
    using SetBrightFn = BOOL(WINAPI*)(HANDLE, DWORD);
    using DestroyMonsFn = BOOL(WINAPI*)(DWORD, PhysicalMonitorEntry*);

    BrightnessMode m_mode = BrightnessMode::None;
    HMODULE m_dxva2 = nullptr;
    GetNumFn m_getNum = nullptr;
    GetMonsFn m_getMons = nullptr;
    GetBrightFn m_getBright = nullptr;
    SetBrightFn m_setBright = nullptr;
    DestroyMonsFn m_destroyMons = nullptr;
    WORD m_origGamma[3][256] = {};
    bool m_hasOrigGamma = false;
    bool m_gammaModified = false;
    int m_gammaPercent = 100;
};

// ============================================================================
// Synced Lyrics Parser (LRC format from LRCLIB)
// ============================================================================
std::vector<LyricLine> ParseLrc(const std::string& lrcUtf8) {
    std::vector<LyricLine> lines;
    size_t pos = 0;
    while (pos < lrcUtf8.size()) {
        size_t eol = lrcUtf8.find('\n', pos);
        if (eol == std::string::npos) eol = lrcUtf8.size();
        std::string row = lrcUtf8.substr(pos, eol - pos);
        pos = (eol < lrcUtf8.size()) ? (eol + 1) : lrcUtf8.size();
        while (!row.empty() && (row.back() == '\r' || row.back() == ' ')) row.pop_back();

        if (row.size() >= 8 && row[0] == '[') {
            size_t closeBr = row.find(']');
            if (closeBr != std::string::npos && closeBr >= 5) {
                int mm = 0;
                double ss = 0.0;
                if (sscanf(row.c_str() + 1, "%d:%lf", &mm, &ss) == 2) {
                    double lineTime = static_cast<double>(mm) * 60.0 + ss;
                    std::string rawText = row.substr(closeBr + 1);
                    size_t firstNonSpace = rawText.find_first_not_of(" \t");
                    rawText = (firstNonSpace != std::string::npos) ? rawText.substr(firstNonSpace) : "";
                    if (rawText.empty()) continue;

                    // Parse Enhanced LRC word tags (<mm:ss.xx>) if present, while building clean text
                    LyricLine entry;
                    entry.timeSec = lineTime;
                    if (rawText.find('<') != std::string::npos) {
                        std::wstring clean;
                        size_t p = 0;
                        double curWordTime = lineTime;
                        while (p < rawText.size()) {
                            if (rawText[p] == '<') {
                                size_t closeAng = rawText.find('>', p + 1);
                                if (closeAng != std::string::npos && closeAng - p <= 14) {
                                    int wm = 0; double ws = 0.0;
                                    if (sscanf(rawText.c_str() + p + 1, "%d:%lf", &wm, &ws) == 2) {
                                        curWordTime = static_cast<double>(wm) * 60.0 + ws;
                                        p = closeAng + 1;
                                        continue;
                                    }
                                }
                            }
                            size_t nextTag = rawText.find('<', p);
                            if (nextTag == std::string::npos) nextTag = rawText.size();
                            std::wstring seg = Utf8ToWide(rawText.substr(p, nextTag - p));
                            if (!seg.empty()) {
                                size_t startIdx = clean.size();
                                clean += seg;
                                entry.words.push_back({ curWordTime, startIdx, clean.size() });
                            }
                            p = nextTag;
                        }
                        entry.text = std::move(clean);
                    } else {
                        entry.text = Utf8ToWide(rawText);
                    }

                    if (!entry.text.empty()) lines.push_back(std::move(entry));
                }
            }
        }
    }
    std::sort(lines.begin(), lines.end(), [](const LyricLine& a, const LyricLine& b) {
        return a.timeSec < b.timeSec;
    });
    return lines;
}

std::wstring CleanTrackPart(const std::wstring& s) {
    // Trim common YouTube suffixes like "(Official Video)", "(Official Lyric Video)", "[Lyrics]", " - Topic"
    std::wstring out = s;
    static const wchar_t* kStrip[] = {
        L" - Topic", L" (Official Music Video)", L" (Official Lyric Video)", L" [Official Lyric Video]",
        L" (Official Video)", L" [Official Video]", L" (Official Audio)", L" [Official Audio]",
        L" (Official Visualizer)", L" (Lyric Video)", L" [Lyric Video]", L" (Lyrics)", L" [Lyrics]"
    };
    for (const wchar_t* tag : kStrip) {
        size_t p = out.find(tag);
        if (p != std::wstring::npos) out.erase(p, wcslen(tag));
    }
    while (!out.empty() && out.back() == L' ') out.pop_back();
    while (!out.empty() && out.front() == L' ') out.erase(out.begin());
    return out;
}

struct LrcCandidate {
    double duration = 0.0;
    std::string synced;
    std::string plain;
};

// Parse top-level JSON objects in an LRCLIB search array and pick the synced LRC closest to targetDuration
LrcCandidate PickBestLrclibMatch(const std::string& jsonArray, double targetDurSec) {
    LrcCandidate best;
    double bestDiff = 1e9;
    bool bestHasSynced = false;

    size_t pos = 0;
    while (pos < jsonArray.size()) {
        size_t objStart = jsonArray.find("{\"id\"", pos);
        if (objStart == std::string::npos) break;
        size_t nextObj = jsonArray.find("{\"id\"", objStart + 5);
        size_t objEnd = (nextObj == std::string::npos) ? jsonArray.size() : nextObj;
        std::string chunk = jsonArray.substr(objStart, objEnd - objStart);
        pos = objEnd;

        double dur = 0.0;
        JsonExtractDouble(chunk, "duration", dur);
        std::string synced = JsonExtractString(chunk, "syncedLyrics");
        std::string plain = JsonExtractString(chunk, "plainLyrics");
        bool hasSynced = !synced.empty();
        if (!hasSynced && plain.empty()) continue;

        double diff = (targetDurSec > 5.0 && dur > 5.0) ? fabs(dur - targetDurSec) : 0.0;
        bool better = false;
        if (hasSynced && !bestHasSynced) {
            better = true;
        } else if (hasSynced == bestHasSynced) {
            if (best.synced.empty() && best.plain.empty()) better = true;
            else if (targetDurSec > 5.0 && diff < bestDiff) better = true;
        }

        if (better) {
            bestHasSynced = hasSynced;
            bestDiff = diff;
            best.duration = dur;
            best.synced = std::move(synced);
            best.plain = std::move(plain);
        }
    }
    return best;
}

void FetchLyricsForTrack(const std::wstring& rawTitle, const std::wstring& rawArtist, double targetDurSec) {
    std::wstring title = CleanTrackPart(rawTitle);
    std::wstring artist = CleanTrackPart(rawArtist);
    if (title.empty()) {
        bool cleared = false;
        {
            std::lock_guard<std::mutex> lock(g_mediaMutex);
            if (g_media.title == rawTitle && g_media.artist == rawArtist && g_media.lyricsLoading) {
                g_media.lyricsLoading = false;
                cleared = true;
            }
        }
        if (cleared) {
            HWND hwnd = g_overlayHwnd.load();
            if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_MEDIA_UPDATED, 0, 0);
        }
        return;
    }

    std::vector<LyricLine> parsed;
    std::wstring plain;
    double matchedDur = 0.0;

    // 1. Try exact LRCLIB /api/get WITH duration (matches exact Music Video vs Studio Audio length!)
    {
        std::wstring path = L"/api/get?track_name=" + UrlEncodeWide(title);
        if (!artist.empty()) path += L"&artist_name=" + UrlEncodeWide(artist);
        if (targetDurSec > 10.0) {
            wchar_t durBuf[32];
            swprintf_s(durBuf, L"&duration=%d", static_cast<int>(round(targetDurSec)));
            path += durBuf;
        }
        std::string body = HttpGetUtf8(L"lrclib.net", path.c_str());
        if (!body.empty()) {
            JsonExtractDouble(body, "duration", matchedDur);
            std::string synced = JsonExtractString(body, "syncedLyrics");
            if (!synced.empty()) parsed = ParseLrc(synced);
            if (parsed.empty()) {
                std::string pStr = JsonExtractString(body, "plainLyrics");
                if (!pStr.empty()) {
                    if (pStr.size() > 240) pStr.resize(240);
                    plain = Utf8ToWide(pStr);
                }
            }
        }
    }

    // 2. If exact duration get didn't return synced lyrics, search ALL versions and pick closest duration!
    if (parsed.empty()) {
        std::wstring sPath = L"/api/search?track_name=" + UrlEncodeWide(title);
        if (!artist.empty()) sPath += L"&artist_name=" + UrlEncodeWide(artist);
        std::string sBody = HttpGetUtf8(L"lrclib.net", sPath.c_str());
        if (sBody.size() < 10) {
            std::wstring q = artist.empty() ? title : (artist + L" " + title);
            sBody = HttpGetUtf8(L"lrclib.net", (L"/api/search?q=" + UrlEncodeWide(q)).c_str());
        }
        if (sBody.size() >= 10) {
            LrcCandidate best = PickBestLrclibMatch(sBody, targetDurSec);
            if (!best.synced.empty()) {
                parsed = ParseLrc(best.synced);
                matchedDur = best.duration;
            } else if (!best.plain.empty() && plain.empty()) {
                if (best.plain.size() > 240) best.plain.resize(240);
                plain = Utf8ToWide(best.plain);
                matchedDur = best.duration;
            }
        }
    }

    {
        std::lock_guard<std::mutex> lock(g_mediaMutex);
        if (g_media.title == rawTitle && g_media.artist == rawArtist) {
            g_media.lyricsLoading = false;
            g_media.hasSyncedLyrics = !parsed.empty();
            g_media.lyricsDurationSec = matchedDur;
            g_media.syncedLyrics = std::move(parsed);
            g_media.plainLyricsPreview = std::move(plain);
        }
    }

    HWND hwnd = g_overlayHwnd.load();
    if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_MEDIA_UPDATED, 0, 0);
}

// ============================================================================
// Decode Album Art via WIC + Extract Dominant Adaptive Accent Colors
// ============================================================================
bool DecodeImageAndAccent(const std::vector<BYTE>& encoded, int& outW, int& outH,
                          std::vector<BYTE>& outPbgra, D2D1_COLOR_F& outColA, D2D1_COLOR_F& outColB,
                          bool* outLooksLikeTransparentIcon = nullptr)
{
    if (outLooksLikeTransparentIcon) *outLooksLikeTransparentIcon = false;
    if (encoded.empty()) return false;
    ComPtr<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(kCLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IWICImagingFactory, reinterpret_cast<void**>(wic.Put()))) || !wic) {
        return false;
    }

    ComPtr<IWICStream> stream;
    if (FAILED(wic->CreateStream(stream.Put())) || !stream) return false;
    if (FAILED(stream->InitializeFromMemory(const_cast<BYTE*>(encoded.data()), static_cast<DWORD>(encoded.size())))) return false;

    ComPtr<IWICBitmapDecoder> decoder;
    if (FAILED(wic->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnLoad, decoder.Put())) || !decoder) return false;

    ComPtr<IWICBitmapFrameDecode> frame;
    if (FAILED(decoder->GetFrame(0, frame.Put())) || !frame) return false;

    UINT srcW = 0, srcH = 0;
    frame->GetSize(&srcW, &srcH);
    if (srcW == 0 || srcH == 0) return false;

    // Preserve true aspect ratio (supports both 1:1 album covers AND 16:9 YouTube Music thumbnails!)
    UINT dstW = srcW, dstH = srcH;
    constexpr float kMaxDim = 224.0f;
    float maxSide = static_cast<float>(srcW > srcH ? srcW : srcH);
    if (maxSide > kMaxDim) {
        float sc = kMaxDim / maxSide;
        dstW = static_cast<UINT>(roundf(srcW * sc));
        dstH = static_cast<UINT>(roundf(srcH * sc));
    }
    if (dstW < 16) dstW = 16;
    if (dstH < 16) dstH = 16;

    ComPtr<IWICBitmapScaler> scaler;
    if (FAILED(wic->CreateBitmapScaler(scaler.Put())) || !scaler) return false;
    if (FAILED(scaler->Initialize(frame.Get(), dstW, dstH, WICBitmapInterpolationModeFant))) return false;

    ComPtr<IWICFormatConverter> conv;
    if (FAILED(wic->CreateFormatConverter(conv.Put())) || !conv) return false;
    if (FAILED(conv->Initialize(scaler.Get(), kGuidWic32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0, WICBitmapPaletteTypeCustom))) return false;

    UINT stride = dstW * 4;
    std::vector<BYTE> fullPixels(stride * dstH);
    if (FAILED(conv->CopyPixels(nullptr, stride, static_cast<UINT>(fullPixels.size()), fullPixels.data()))) return false;

    // Detect circular/transparent browser app icons (Chrome/Edge/Firefox send their own icon while thumbnail loads or is missing!)
    if (outLooksLikeTransparentIcon) {
        int diffWH = static_cast<int>(dstW) - static_cast<int>(dstH);
        if (diffWH >= -2 && diffWH <= 2 && dstW >= 16 && dstH >= 16) {
            auto alphaAt = [&](UINT x, UINT y) -> BYTE { return fullPixels[(y * dstW + x) * 4 + 3]; };
            BYTE c1 = alphaAt(1, 1);
            BYTE c2 = alphaAt(dstW - 2, 1);
            BYTE c3 = alphaAt(1, dstH - 2);
            BYTE c4 = alphaAt(dstW - 2, dstH - 2);
            if (c1 < 24 && c2 < 24 && c3 < 24 && c4 < 24) {
                *outLooksLikeTransparentIcon = true;
            }
        }
    }

    // Auto-crop pure-black top/bottom letterbox bars (classic YouTube 4:3 hqdefault thumbnails -> true 16:9!)
    UINT cropTop = 0, cropBot = dstH;
    if (dstH >= 72) {
        auto isBlackRow = [&](UINT y) -> bool {
            double sum = 0.0;
            UINT samples = 0;
            for (UINT x = 4; x < dstW - 4; x += 4) {
                size_t idx = (y * dstW + x) * 4;
                sum += fullPixels[idx] + fullPixels[idx + 1] + fullPixels[idx + 2];
                ++samples;
            }
            return (samples > 0 && (sum / (samples * 3.0)) < 9.0);
        };
        UINT maxBar = dstH / 4;
        while (cropTop < maxBar && isBlackRow(cropTop)) ++cropTop;
        while (cropBot > dstH - maxBar && isBlackRow(cropBot - 1)) --cropBot;
        // Only apply letterbox crop if both top and bottom have symmetric black bars
        if (cropTop < 4 || (dstH - cropBot) < 4 || cropBot <= cropTop + 32) {
            cropTop = 0;
            cropBot = dstH;
        }
    }

    UINT finalH = cropBot - cropTop;
    outPbgra.resize(stride * finalH);
    memcpy(outPbgra.data(), fullPixels.data() + cropTop * stride, stride * finalH);
    outW = static_cast<int>(dstW);
    outH = static_cast<int>(finalH);

    // Sample vibrant dominant color from cover art
    double rSum = 0, gSum = 0, bSum = 0, wSum = 0;
    UINT padY = finalH / 10;
    UINT padX = dstW / 10;
    for (UINT y = padY; y < finalH - padY; y += 4) {
        for (UINT x = padX; x < dstW - padX; x += 4) {
            size_t idx = (y * dstW + x) * 4;
            float b = outPbgra[idx + 0] / 255.0f;
            float g = outPbgra[idx + 1] / 255.0f;
            float r = outPbgra[idx + 2] / 255.0f;
            float mx = (r > g ? (r > b ? r : b) : (g > b ? g : b));
            float mn = (r < g ? (r < b ? r : b) : (g < b ? g : b));
            float sat = (mx > 0.01f) ? ((mx - mn) / mx) : 0.0f;
            float weight = 0.25f + sat * 2.5f * mx;
            rSum += r * weight; gSum += g * weight; bSum += b * weight; wSum += weight;
        }
    }
    if (wSum > 0.01) {
        float r = ClampF(static_cast<float>(rSum / wSum), 0.15f, 1.0f);
        float g = ClampF(static_cast<float>(gSum / wSum), 0.15f, 1.0f);
        float b = ClampF(static_cast<float>(bSum / wSum), 0.15f, 1.0f);
        // Boost saturation/brightness slightly so the glow pops on dark & light themes
        float boost = 1.22f;
        outColA = MakeColor(ClampF(r * boost, 0.20f, 1.0f), ClampF(g * boost, 0.20f, 1.0f), ClampF(b * boost, 0.20f, 1.0f));
        outColB = MakeColor(ClampF(b * 0.85f + 0.15f, 0.18f, 1.0f), ClampF(r * 0.70f + 0.22f, 0.18f, 1.0f), ClampF(g * 0.90f + 0.20f, 0.20f, 1.0f));
    }
    return true;
}

// ============================================================================
// SMTC Media + Lyrics Monitor Thread (C++/WinRT in MTA — zero UI blocking!)
// ============================================================================
std::wstring FriendlyMediaSourceName(const std::wstring& aumid) {
    if (aumid.empty()) return LText(L"Media", L"Медиа");
    if (wcsstr(aumid.c_str(), L"Spotify") || wcsstr(aumid.c_str(), L"spotify")) return L"Spotify";
    if (wcsstr(aumid.c_str(), L"chrome") || wcsstr(aumid.c_str(), L"Chrome")) return L"Chrome";
    if (wcsstr(aumid.c_str(), L"msedge") || wcsstr(aumid.c_str(), L"Edge")) return L"Edge";
    if (wcsstr(aumid.c_str(), L"firefox") || wcsstr(aumid.c_str(), L"Firefox")) return L"Firefox";
    if (wcsstr(aumid.c_str(), L"Yandex") || wcsstr(aumid.c_str(), L"yandex")) return LText(L"Yandex", L"Яндекс");
    if (wcsstr(aumid.c_str(), L"Telegram") || wcsstr(aumid.c_str(), L"telegram")) return L"Telegram";
    if (wcsstr(aumid.c_str(), L"vlc") || wcsstr(aumid.c_str(), L"VLC")) return L"VLC";
    if (wcsstr(aumid.c_str(), L"Music") || wcsstr(aumid.c_str(), L"YouTube")) return L"YouTube Music";
    size_t dot = aumid.find(L'.');
    std::wstring s = (dot != std::wstring::npos && dot > 2) ? aumid.substr(0, dot) : aumid;
    if (s.size() > 14) s.resize(14);
    return s;
}

uint64_t HashBytesFnv1a(const std::vector<BYTE>& data) {
    uint64_t h = 14695981039346656037ULL;
    for (BYTE b : data) {
        h ^= static_cast<uint64_t>(b);
        h *= 1099511628211ULL;
    }
    return h;
}

bool ReadSmtcThumbnailBytes(const winrt::Windows::Storage::Streams::IRandomAccessStreamReference& thumbRef,
                            std::vector<BYTE>& outBytes, uint64_t& outHash)
{
    outBytes.clear();
    outHash = 0;
    if (!thumbRef) return false;
    try {
        using namespace winrt::Windows::Storage::Streams;
        auto stream = thumbRef.OpenReadAsync().get();
        if (!stream) return false;
        uint64_t sz = stream.Size();
        if (sz == 0 || sz > 8 * 1024 * 1024) return false;

        outBytes.reserve(static_cast<size_t>(sz));
        uint64_t remaining = sz;
        while (remaining > 0) {
            uint32_t chunkCap = static_cast<uint32_t>(remaining > 65536 ? 65536 : remaining);
            Buffer buf(chunkCap);
            auto resBuf = stream.ReadAsync(buf, chunkCap, InputStreamOptions::None).get();
            uint32_t got = resBuf ? resBuf.Length() : 0;
            if (got == 0) break;
            auto reader = DataReader::FromBuffer(resBuf);
            size_t prevSz = outBytes.size();
            outBytes.resize(prevSz + got);
            reader.ReadBytes(winrt::array_view<uint8_t>(outBytes.data() + prevSz, outBytes.data() + prevSz + got));
            remaining -= got;
        }
        if (outBytes.empty()) return false;
        outHash = HashBytesFnv1a(outBytes);
        return true;
    } catch (...) {
        outBytes.clear();
        outHash = 0;
        return false;
    }
}

void FetchCoverArtFallback(const std::wstring& rawTitle, const std::wstring& rawArtist) {
    HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    std::wstring cleanT = CleanTrackPart(rawTitle);
    std::wstring cleanA = CleanTrackPart(rawArtist);
    // Also strip "Ft. ..." / "feat. ..." from title for cleaner iTunes search
    auto stripFeat = [](std::wstring s) -> std::wstring {
        static const wchar_t* kF[] = { L" Ft.", L" ft.", L" Feat.", L" feat.", L" (feat.", L" (ft." };
        for (const wchar_t* tag : kF) {
            size_t p = s.find(tag);
            if (p != std::wstring::npos && p > 1) s.resize(p);
        }
        while (!s.empty() && s.back() == L' ') s.pop_back();
        return s;
    };

    std::wstring qTitle = stripFeat(cleanT);
    std::wstring q1 = cleanA.empty() ? qTitle : (cleanA + L" " + qTitle);
    if (!q1.empty()) {
        std::string resp = HttpGetUtf8(L"itunes.apple.com", (L"/search?term=" + UrlEncodeWide(q1) + L"&media=music&entity=song&limit=1").c_str());
        std::string artUrl = JsonExtractString(resp, "artworkUrl100");
        if (artUrl.empty() && !qTitle.empty() && qTitle != q1) {
            resp = HttpGetUtf8(L"itunes.apple.com", (L"/search?term=" + UrlEncodeWide(qTitle) + L"&media=music&entity=song&limit=1").c_str());
            artUrl = JsonExtractString(resp, "artworkUrl100");
        }
        if (!artUrl.empty()) {
            size_t szPos = artUrl.find("100x100bb");
            if (szPos != std::string::npos) artUrl.replace(szPos, 9, "300x300bb");
            const std::string prefix = "https://";
            if (artUrl.rfind(prefix, 0) == 0) {
                size_t slash = artUrl.find('/', prefix.size());
                if (slash != std::string::npos) {
                    std::wstring host = Utf8ToWide(artUrl.substr(prefix.size(), slash - prefix.size()));
                    std::wstring path = Utf8ToWide(artUrl.substr(slash));
                    static constexpr wchar_t kMzSuffix[] = L".mzstatic.com";
                    constexpr size_t kMzLen = ARRAYSIZE(kMzSuffix) - 1;
                    bool hostAllowed = host.size() > kMzLen &&
                        _wcsicmp(host.c_str() + host.size() - kMzLen, kMzSuffix) == 0 &&
                        host.find_first_of(L"@?#\\ \t\r\n") == std::wstring::npos;
                    std::string imgStr = hostAllowed ? HttpGetUtf8(host.c_str(), path.c_str()) : std::string();
                    if (!imgStr.empty()) {
                        std::vector<BYTE> encoded(imgStr.begin(), imgStr.end());
                        int decW = 0, decH = 0;
                        std::vector<BYTE> decPixels;
                        D2D1_COLOR_F colA = MakeColor(0.56f, 0.44f, 1.00f);
                        D2D1_COLOR_F colB = MakeColor(0.22f, 0.76f, 1.00f);
                        if (DecodeImageAndAccent(encoded, decW, decH, decPixels, colA, colB)) {
                            bool applied = false;
                            {
                                std::lock_guard<std::mutex> lock(g_mediaMutex);
                                if (g_media.title == rawTitle && g_media.artist == rawArtist && g_media.artPixels.empty()) {
                                    g_media.artW = decW;
                                    g_media.artH = decH;
                                    g_media.artPixels = std::move(decPixels);
                                    g_media.artColorA = colA;
                                    g_media.artColorB = colB;
                                    ++g_media.artGeneration;
                                    applied = true;
                                }
                            }
                            if (applied) {
                                HWND hwnd = g_overlayHwnd.load();
                                if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_MEDIA_UPDATED, 1, 0);
                            }
                        }
                    }
                }
            }
        }
    }

    if (SUCCEEDED(comHr)) CoUninitialize();
}

DWORD WINAPI MediaMonitorThreadProc(LPVOID) {
    winrt::init_apartment(winrt::apartment_type::multi_threaded);

    using namespace winrt::Windows::Media::Control;
    using namespace winrt::Windows::Storage::Streams;

    GlobalSystemMediaTransportControlsSessionManager manager{ nullptr };
    winrt::event_token tokMgrSessions{};
    winrt::event_token tokMgrCurrent{};
    GlobalSystemMediaTransportControlsSession trackedSession{ nullptr };
    winrt::event_token tokSessProps{};
    winrt::event_token tokSessPlayback{};
    winrt::event_token tokSessTimeline{};

    auto revokeSessionEvents = [&]() {
        if (trackedSession) {
            if (tokSessProps.value != 0)    { try { trackedSession.MediaPropertiesChanged(tokSessProps); } catch (...) {} tokSessProps = {}; }
            if (tokSessPlayback.value != 0) { try { trackedSession.PlaybackInfoChanged(tokSessPlayback); } catch (...) {} tokSessPlayback = {}; }
            if (tokSessTimeline.value != 0) { try { trackedSession.TimelinePropertiesChanged(tokSessTimeline); } catch (...) {} tokSessTimeline = {}; }
            trackedSession = nullptr;
        }
    };
    auto revokeManagerEvents = [&]() {
        revokeSessionEvents();
        if (manager) {
            if (tokMgrSessions.value != 0) { try { manager.SessionsChanged(tokMgrSessions); } catch (...) {} tokMgrSessions = {}; }
            if (tokMgrCurrent.value != 0)  { try { manager.CurrentSessionChanged(tokMgrCurrent); } catch (...) {} tokMgrCurrent = {}; }
            manager = nullptr;
        }
    };

    std::wstring selectedAumid;
    std::wstring lastTitle;
    std::wstring lastArtist;
    std::wstring lastSource;
    int lastSessionCount = 0;
    int lastActiveSessionIdx = 0;
    bool lastPlaying = false;
    double lastPosSec = -1.0;
    double lastDurSec = -1.0;
    int64_t lastTlUpdatedTicks = -1;
    int64_t currentAnchorUtc100ns = 0;
    uint64_t lastThumbHash = 0;
    bool hasRealSmtcArt = false;
    bool webArtFallbackStarted = false;
    DWORD trackStartTick = 0;
    DWORD lastThumbCheckTick = 0;

    while (!g_stopRequested.load()) {
        ModSettings cfg = GetSettingsSnapshot();
        if (!cfg.enableMedia) {
            g_mediaPlayingActive.store(false);
            WaitStopMs(1000);
            continue;
        }

        try {
            if (!manager) {
                manager = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
                if (manager && !g_stopRequested.load()) {
                    tokMgrSessions = manager.SessionsChanged([](auto const&, auto const&) { WakeMediaThread(); });
                    tokMgrCurrent  = manager.CurrentSessionChanged([](auto const&, auto const&) { WakeMediaThread(); });
                }
            }

            if (manager && !g_stopRequested.load()) {
                auto allSessions = manager.GetSessions();
                int totalSessions = allSessions ? static_cast<int>(allSessions.Size()) : 0;
                int switchDelta = g_mediaSessionSwitchDelta.exchange(0);

                GlobalSystemMediaTransportControlsSession session{ nullptr };
                int activeIdx = 0;

                if (totalSessions > 0) {
                    int foundIdx = -1;
                    if (!selectedAumid.empty()) {
                        for (int i = 0; i < totalSessions; ++i) {
                            auto s = allSessions.GetAt(static_cast<uint32_t>(i));
                            if (s && std::wstring(s.SourceAppUserModelId().c_str()) == selectedAumid) {
                                foundIdx = i;
                                break;
                            }
                        }
                    }
                    if (foundIdx < 0) {
                        auto cur = manager.GetCurrentSession();
                        std::wstring curId = cur ? std::wstring(cur.SourceAppUserModelId().c_str()) : L"";
                        foundIdx = 0;
                        for (int i = 0; i < totalSessions; ++i) {
                            auto s = allSessions.GetAt(static_cast<uint32_t>(i));
                            if (s && std::wstring(s.SourceAppUserModelId().c_str()) == curId) {
                                foundIdx = i;
                                break;
                            }
                        }
                    }
                    if (switchDelta != 0 && totalSessions > 1) {
                        foundIdx = ((foundIdx + switchDelta) % totalSessions + totalSessions) % totalSessions;
                        auto ns = allSessions.GetAt(static_cast<uint32_t>(foundIdx));
                        if (ns) selectedAumid = std::wstring(ns.SourceAppUserModelId().c_str());
                    }
                    activeIdx = foundIdx;
                    session = allSessions.GetAt(static_cast<uint32_t>(activeIdx));
                } else {
                    selectedAumid.clear();
                    session = manager.GetCurrentSession();
                }

                if (session != trackedSession) {
                    revokeSessionEvents();
                    trackedSession = session;
                    if (trackedSession) {
                        tokSessProps    = trackedSession.MediaPropertiesChanged([](auto const&, auto const&) { WakeMediaThread(); });
                        tokSessPlayback = trackedSession.PlaybackInfoChanged([](auto const&, auto const&) { WakeMediaThread(); });
                        tokSessTimeline = trackedSession.TimelinePropertiesChanged([](auto const&, auto const&) { WakeMediaThread(); });
                    }
                }

                if (session && !g_stopRequested.load()) {
                    // Process any queued user playback command immediately
                    int cmd = g_pendingMediaCmd.exchange(MCMD_NONE);
                    if (cmd == MCMD_PLAY_PAUSE) {
                        session.TryTogglePlayPauseAsync().get();
                    } else if (cmd == MCMD_NEXT) {
                        session.TrySkipNextAsync().get();
                    } else if (cmd == MCMD_PREV) {
                        session.TrySkipPreviousAsync().get();
                    } else if (cmd == MCMD_SEEK) {
                        int targetSec = g_pendingMediaSeekSec.exchange(-1);
                        if (targetSec >= 0) {
                            session.TryChangePlaybackPositionAsync(static_cast<int64_t>(targetSec) * 10000000LL).get();
                        }
                    }

                    auto pbInfo = session.GetPlaybackInfo();
                    bool playing = (pbInfo && pbInfo.PlaybackStatus() == GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing);
                    g_mediaPlayingActive.store(playing);

                    auto tl = session.GetTimelineProperties();
                    double posSec = 0.0, durSec = 0.0;
                    int64_t tlUpdatedTicks = 0;
                    if (tl) {
                        posSec = std::chrono::duration<double>(tl.Position()).count();
                        durSec = std::chrono::duration<double>(tl.EndTime()).count();
                        tlUpdatedTicks = tl.LastUpdatedTime().time_since_epoch().count();
                        if (posSec < 0.0) posSec = 0.0;
                        if (durSec < 0.0) durSec = 0.0;
                    }

                    auto props = session.TryGetMediaPropertiesAsync().get();
                    std::wstring title = props ? std::wstring(props.Title().c_str()) : L"";
                    std::wstring artist = props ? std::wstring(props.Artist().c_str()) : L"";
                    std::wstring source = FriendlyMediaSourceName(std::wstring(session.SourceAppUserModelId().c_str()));
                    bool isBrowserSrc = (source == L"Chrome" || source == L"Edge" || source == L"Firefox");

                    bool trackChanged = (title != lastTitle || artist != lastArtist || source != lastSource);
                    bool stateChanged = (playing != lastPlaying ||
                                         fabs(posSec - lastPosSec) > 0.05 ||
                                         fabs(durSec - lastDurSec) > 0.1 ||
                                         tlUpdatedTicks != lastTlUpdatedTicks ||
                                         totalSessions != lastSessionCount ||
                                         activeIdx != lastActiveSessionIdx);

                    // Compute exact UTC anchor from SMTC LastUpdatedTime (100% synced to Chrome/YouTube Music!)
                    int64_t nowUtc = GetUtcNow100ns();
                    if (tlUpdatedTicks > 100000000000000000LL && (nowUtc - tlUpdatedTicks) >= -50000000LL && (nowUtc - tlUpdatedTicks) < 360000000000LL) {
                        currentAnchorUtc100ns = tlUpdatedTicks;
                    } else if (trackChanged || stateChanged || currentAnchorUtc100ns == 0) {
                        currentAnchorUtc100ns = nowUtc;
                    }

                    DWORD nowTick = GetTickCount();

                    if (trackChanged) {
                        lastTitle = title;
                        lastArtist = artist;
                        lastSource = source;
                        lastSessionCount = totalSessions;
                        lastActiveSessionIdx = activeIdx;
                        lastPlaying = playing;
                        lastPosSec = posSec;
                        lastDurSec = durSec;
                        lastTlUpdatedTicks = tlUpdatedTicks;
                        lastThumbHash = 0;
                        hasRealSmtcArt = false;
                        webArtFallbackStarted = false;
                        trackStartTick = nowTick;
                        lastThumbCheckTick = nowTick;

                        int decW = 0, decH = 0;
                        std::vector<BYTE> decPixels;
                        D2D1_COLOR_F colA = MakeColor(0.56f, 0.44f, 1.00f);
                        D2D1_COLOR_F colB = MakeColor(0.22f, 0.76f, 1.00f);
                        bool hasArt = false;

                        if (props && props.Thumbnail()) {
                            std::vector<BYTE> encoded;
                            uint64_t h = 0;
                            if (ReadSmtcThumbnailBytes(props.Thumbnail(), encoded, h)) {
                                lastThumbHash = h;
                                bool looksLikeBrowserIcon = false;
                                if (DecodeImageAndAccent(encoded, decW, decH, decPixels, colA, colB, &looksLikeBrowserIcon)) {
                                    if (!(isBrowserSrc && looksLikeBrowserIcon)) {
                                        hasArt = true;
                                        hasRealSmtcArt = true;
                                    }
                                }
                            }
                        }

                        {
                            std::lock_guard<std::mutex> lock(g_mediaMutex);
                            g_media.hasSession = !title.empty();
                            g_media.isPlaying = playing;
                            g_media.sessionCount = totalSessions;
                            g_media.activeSessionIdx = activeIdx;
                            g_media.title = title;
                            g_media.artist = artist;
                            g_media.sourceApp = source;
                            g_media.positionSec = posSec;
                            g_media.durationSec = durSec;
                            g_media.positionAnchorUtc100ns = currentAnchorUtc100ns;
                            ++g_media.artGeneration;
                            if (hasArt) {
                                g_media.artW = decW;
                                g_media.artH = decH;
                                g_media.artPixels = std::move(decPixels);
                                g_media.artColorA = colA;
                                g_media.artColorB = colB;
                            } else {
                                g_media.artW = 0;
                                g_media.artH = 0;
                                g_media.artPixels.clear();
                            }
                            g_media.hasSyncedLyrics = false;
                            g_media.syncedLyrics.clear();
                            g_media.plainLyricsPreview.clear();
                            g_media.lyricsLoading = (cfg.enableLyrics && !title.empty());
                        }

                        HWND hwnd = g_overlayHwnd.load();
                        if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_MEDIA_UPDATED, 1, 0);

                        if (cfg.enableLyrics && !title.empty()) {
                            if (!EnqueueBgTask([title, artist, durSec]() {
                                FetchLyricsForTrack(title, artist, durSec);
                            }, BgTaskSlot::Lyrics)) {
                                std::lock_guard<std::mutex> lock(g_mediaMutex);
                                g_media.lyricsLoading = false;
                            }
                        }
                    } else {
                        if (stateChanged) {
                            bool durJustArrived = (lastDurSec <= 5.0 && durSec > 10.0);
                            lastSource = source;
                            lastSessionCount = totalSessions;
                            lastActiveSessionIdx = activeIdx;
                            lastPlaying = playing;
                            lastPosSec = posSec;
                            lastDurSec = durSec;
                            lastTlUpdatedTicks = tlUpdatedTicks;
                            {
                                std::lock_guard<std::mutex> lock(g_mediaMutex);
                                g_media.hasSession = !title.empty();
                                g_media.isPlaying = playing;
                                g_media.sessionCount = totalSessions;
                                g_media.activeSessionIdx = activeIdx;
                                g_media.sourceApp = source;
                                g_media.positionSec = posSec;
                                g_media.durationSec = durSec;
                                g_media.positionAnchorUtc100ns = currentAnchorUtc100ns;
                            }
                            HWND hwnd = g_overlayHwnd.load();
                            if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_MEDIA_UPDATED, 0, 0);

                            // If YouTube/browser hadn't reported real video duration yet on track switch, re-match lyrics now!
                            if (durJustArrived && cfg.enableLyrics && !title.empty()) {
                                EnqueueBgTask([title, artist, durSec]() {
                                    FetchLyricsForTrack(title, artist, durSec);
                                }, BgTaskSlot::Lyrics);
                            }
                        }

                        // Re-check SMTC thumbnail for delayed Chrome/YouTube cover art (bounded to first 8s of track!)
                        bool wantThumbRecheck = (nowTick - trackStartTick < 8000) &&
                                                ((!hasRealSmtcArt && (nowTick - lastThumbCheckTick >= 450)) ||
                                                 (hasRealSmtcArt && (nowTick - lastThumbCheckTick >= 1000)));
                        if (wantThumbRecheck && props && props.Thumbnail()) {
                            lastThumbCheckTick = nowTick;
                            std::vector<BYTE> encoded;
                            uint64_t h = 0;
                            if (ReadSmtcThumbnailBytes(props.Thumbnail(), encoded, h) && h != lastThumbHash) {
                                lastThumbHash = h;
                                int decW = 0, decH = 0;
                                std::vector<BYTE> decPixels;
                                D2D1_COLOR_F colA = MakeColor(0.56f, 0.44f, 1.00f);
                                D2D1_COLOR_F colB = MakeColor(0.22f, 0.76f, 1.00f);
                                bool looksLikeBrowserIcon = false;
                                if (DecodeImageAndAccent(encoded, decW, decH, decPixels, colA, colB, &looksLikeBrowserIcon) &&
                                    !(isBrowserSrc && looksLikeBrowserIcon)) {
                                    hasRealSmtcArt = true;
                                    {
                                        std::lock_guard<std::mutex> lock(g_mediaMutex);
                                        g_media.artW = decW;
                                        g_media.artH = decH;
                                        g_media.artPixels = std::move(decPixels);
                                        g_media.artColorA = colA;
                                        g_media.artColorB = colB;
                                        ++g_media.artGeneration;
                                    }
                                    HWND hwnd = g_overlayHwnd.load();
                                    if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_MEDIA_UPDATED, 1, 0);
                                }
                            }
                        }

                        // If browser still hasn't delivered real cover art after 1.1s, optionally fetch song cover via iTunes API
                        if (cfg.enableCoverArtFallback && !hasRealSmtcArt && !webArtFallbackStarted && !title.empty() && (nowTick - trackStartTick >= 1100)) {
                            webArtFallbackStarted = true;
                            EnqueueBgTask([title, artist]() {
                                FetchCoverArtFallback(title, artist);
                            }, BgTaskSlot::CoverArt);
                        }
                    }
                } else {
                    g_mediaPlayingActive.store(false);
                    if (!lastTitle.empty()) {
                        lastTitle.clear();
                        lastArtist.clear();
                        lastPlaying = false;
                        lastPosSec = -1.0;
                        lastDurSec = -1.0;
                        lastTlUpdatedTicks = -1;
                        currentAnchorUtc100ns = 0;
                        lastThumbHash = 0;
                        hasRealSmtcArt = false;
                        webArtFallbackStarted = false;
                        {
                            std::lock_guard<std::mutex> lock(g_mediaMutex);
                            g_media.hasSession = false;
                            g_media.isPlaying = false;
                            g_media.title.clear();
                            g_media.artist.clear();
                            g_media.artPixels.clear();
                            g_media.hasSyncedLyrics = false;
                            g_media.syncedLyrics.clear();
                            ++g_media.artGeneration;
                        }
                        HWND hwnd = g_overlayHwnd.load();
                        if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_MEDIA_UPDATED, 1, 0);
                    }
                }
            }
        } catch (...) {
            revokeManagerEvents();
        }

        if (g_stopRequested.load()) break;
        DWORD nowW = GetTickCount();
        DWORD waitMs = (!lastTitle.empty() && !hasRealSmtcArt && (nowW - trackStartTick < 5000)) ? 450
                     : (lastPlaying ? 1200 : 3500);
        if (g_mediaWakeEvent && g_stopEvent) {
            HANDLE waits[2] = { g_mediaWakeEvent, g_stopEvent };
            WaitForMultipleObjects(2, waits, FALSE, waitMs);
        } else {
            WaitStopMs(waitMs);
        }
    }

    revokeManagerEvents();
    g_mediaPlayingActive.store(false);
    winrt::uninit_apartment();
    return 0;
}

// ============================================================================
// WASAPI Loopback Real-Time Audio Spectrum Thread (8 Live Frequency Bands)
// ============================================================================
DWORD WINAPI AudioLoopbackThreadProc(LPVOID) {
    HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    float smoothBands[8] = {};

    while (!g_stopRequested.load()) {
        g_loopbackReinitRequested.store(false);
        ModSettings cfg = GetSettingsSnapshot();
        if (!cfg.enableMedia || !g_mediaPlayingActive.load()) {
            {
                std::lock_guard<std::mutex> lock(g_spectrumMutex);
                for (int b = 0; b < 8; ++b) g_audioBands[b] = 0.0f;
                g_audioActive = false;
            }
            WaitStopMs(350);
            continue;
        }

        ComPtr<IMMDeviceEnumerator> enumerator;
        ComPtr<IMMDevice> device;
        ComPtr<IAudioClient> client;
        ComPtr<IAudioCaptureClient> capture;
        WAVEFORMATEX* wf = nullptr;

        bool ok = SUCCEEDED(CoCreateInstance(kCLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                             kIID_IMMDeviceEnumerator, reinterpret_cast<void**>(enumerator.Put()))) &&
                  enumerator &&
                  SUCCEEDED(enumerator->GetDefaultAudioEndpoint(eRender, eConsole, device.Put())) &&
                  device &&
                  SUCCEEDED(device->Activate(kIID_IAudioClient, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(client.Put()))) &&
                  client &&
                  SUCCEEDED(client->GetMixFormat(&wf)) && wf;

        if (ok) {
            REFERENCE_TIME bufDur = 400000; // 40 ms
            ok = SUCCEEDED(client->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK, bufDur, 0, wf, nullptr)) &&
                 SUCCEEDED(client->GetService(kIID_IAudioCaptureClient, reinterpret_cast<void**>(capture.Put()))) &&
                 capture &&
                 SUCCEEDED(client->Start());
        }

        if (!ok) {
            if (wf) CoTaskMemFree(wf);
            WaitStopMs(1000);
            continue;
        }

        UINT32 channels = wf->nChannels;
        UINT32 sampleRate = wf->nSamplesPerSec;
        bool isFloat = (wf->wFormatTag == WAVE_FORMAT_IEEE_FLOAT) ||
                       (wf->wFormatTag == WAVE_FORMAT_EXTENSIBLE && wf->wBitsPerSample == 32);

        // 8 log-spaced target frequencies (Hz) for Goertzel band energy
        static constexpr float kBandFreqs[8] = { 65.0f, 130.0f, 260.0f, 520.0f, 1050.0f, 2100.0f, 4200.0f, 8000.0f };
        float coeffs[8];
        for (int b = 0; b < 8; ++b) {
            float omega = 2.0f * kPi * kBandFreqs[b] / static_cast<float>(sampleRate > 0 ? sampleRate : 48000);
            coeffs[b] = 2.0f * cosf(omega);
        }

        std::vector<float> monoBuf;
        monoBuf.reserve(512);

        while (!g_stopRequested.load() && !g_loopbackReinitRequested.load() && g_mediaPlayingActive.load()) {
            if (WaitStopMs(24)) break;
            UINT32 packetLen = 0;
            if (FAILED(capture->GetNextPacketSize(&packetLen))) break;

            bool gotAudio = false;
            monoBuf.clear();

            while (packetLen > 0) {
                BYTE* data = nullptr;
                UINT32 frames = 0;
                DWORD flags = 0;
                if (FAILED(capture->GetBuffer(&data, &frames, &flags, nullptr, nullptr))) {
                    packetLen = 0;
                    break;
                }

                if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT) && data && isFloat && channels > 0) {
                    const float* fdata = reinterpret_cast<const float*>(data);
                    UINT32 step = (frames > 256) ? (frames / 256) : 1;
                    for (UINT32 i = 0; i < frames && monoBuf.size() < 256; i += step) {
                        float sample = fdata[i * channels];
                        if (channels > 1) sample = 0.5f * (sample + fdata[i * channels + 1]);
                        monoBuf.push_back(sample);
                    }
                    gotAudio = true;
                }

                capture->ReleaseBuffer(frames);
                if (FAILED(capture->GetNextPacketSize(&packetLen))) break;
            }

            float targetBands[8] = {};
            if (gotAudio && monoBuf.size() >= 32) {
                size_t N = monoBuf.size();
                for (int b = 0; b < 8; ++b) {
                    float s0 = 0.0f, s1 = 0.0f, s2 = 0.0f;
                    float coeff = coeffs[b];
                    for (size_t i = 0; i < N; ++i) {
                        s0 = monoBuf[i] + coeff * s1 - s2;
                        s2 = s1;
                        s1 = s0;
                    }
                    float power = s1 * s1 + s2 * s2 - coeff * s1 * s2;
                    float mag = sqrtf(power > 0.0f ? power : 0.0f) / static_cast<float>(N);
                    // Perceptual gain curve (vivid response even at medium listening volume)
                    float gain = 13.0f + b * 4.8f;
                    targetBands[b] = ClampF(powf(mag * gain, 0.58f), 0.0f, 1.0f);
                }
            }

            bool anyEnergy = false;
            for (int b = 0; b < 8; ++b) {
                float rate = (targetBands[b] > smoothBands[b]) ? 0.55f : 0.20f;
                smoothBands[b] = LerpF(smoothBands[b], targetBands[b], rate);
                if (smoothBands[b] > 0.03f) anyEnergy = true;
            }

            {
                std::lock_guard<std::mutex> lock(g_spectrumMutex);
                for (int b = 0; b < 8; ++b) g_audioBands[b] = smoothBands[b];
                g_audioActive = anyEnergy;
            }
        }

        client->Stop();
        CoTaskMemFree(wf);
    }

    if (SUCCEEDED(comHr)) CoUninitialize();
    return 0;
}

// ============================================================================
// Live Weather Thread (Open-Meteo / Yandex Weather v3+v2 / wttr.in)
// ============================================================================
std::wstring WmoCodeToRussian(int code) {
    if (code == 0) return LText(L"Clear", L"Ясно");
    if (code == 1 || code == 2) return LText(L"Partly cloudy", L"Малооблачно");
    if (code == 3) return LText(L"Overcast", L"Пасмурно");
    if (code == 45 || code == 48) return LText(L"Fog", L"Туман");
    if (code >= 51 && code <= 57) return LText(L"Drizzle", L"Морось");
    if (code >= 61 && code <= 67) return LText(L"Rain", L"Дождь");
    if (code >= 71 && code <= 77) return LText(L"Snow", L"Снег");
    if (code >= 80 && code <= 82) return LText(L"Showers", L"Ливень");
    if (code >= 85 && code <= 86) return LText(L"Snowfall", L"Снегопад");
    if (code >= 95) return LText(L"Thunderstorm", L"Гроза");
    return LText(L"Cloudy", L"Облачно");
}

std::string FormatCoordDot(double v) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%.4f", v);
    std::string s(buf);
    for (char& c : s) {
        if (c == ',') c = '.';
    }
    return s;
}

void MapYandexCondition(const std::string& raw, int& outWmo, std::wstring& outRu) {
    std::string s;
    s.reserve(raw.size());
    for (unsigned char c : raw) {
        if (c >= 'A' && c <= 'Z') s.push_back(static_cast<char>(c - 'A' + 'a'));
        else if (c == '_') s.push_back('-');
        else s.push_back(static_cast<char>(c));
    }

    if (s == "clear") { outWmo = 0; outRu = LText(L"Clear", L"Ясно"); return; }
    if (s == "partly-cloudy") { outWmo = 1; outRu = LText(L"Partly cloudy", L"Малооблачно"); return; }
    if (s == "cloudy") { outWmo = 2; outRu = LText(L"Mostly cloudy", L"Облачно с прояснениями"); return; }
    if (s == "overcast") { outWmo = 3; outRu = LText(L"Overcast", L"Пасмурно"); return; }
    if (s == "drizzle") { outWmo = 51; outRu = LText(L"Drizzle", L"Морось"); return; }
    if (s == "light-rain") { outWmo = 53; outRu = LText(L"Light rain", L"Небольшой дождь"); return; }
    if (s == "rain" || s == "moderate-rain") { outWmo = 61; outRu = LText(L"Rain", L"Дождь"); return; }
    if (s == "heavy-rain" || s == "continuous-heavy-rain") { outWmo = 65; outRu = LText(L"Heavy rain", L"Сильный дождь"); return; }
    if (s == "showers") { outWmo = 80; outRu = LText(L"Showers", L"Ливень"); return; }
    if (s == "wet-snow" || s == "sleet") { outWmo = 67; outRu = LText(L"Sleet", L"Дождь со снегом"); return; }
    if (s == "light-snow") { outWmo = 71; outRu = LText(L"Light snow", L"Небольшой снег"); return; }
    if (s == "snow") { outWmo = 73; outRu = LText(L"Snow", L"Снег"); return; }
    if (s == "snow-showers" || s == "snowfall") { outWmo = 85; outRu = LText(L"Snowfall", L"Снегопад"); return; }
    if (s == "hail") { outWmo = 96; outRu = LText(L"Hail", L"Град"); return; }
    if (s == "thunderstorm") { outWmo = 95; outRu = LText(L"Thunderstorm", L"Гроза"); return; }
    if (s == "thunderstorm-with-rain") { outWmo = 95; outRu = LText(L"Storm & rain", L"Дождь с грозой"); return; }
    if (s == "thunderstorm-with-hail") { outWmo = 99; outRu = LText(L"Storm & hail", L"Гроза с градом"); return; }
    outWmo = 2;
    outRu = LText(L"Cloudy", L"Облачно");
}

int WwoCodeToWmo(int wwo) {
    if (wwo == 113) return 0;
    if (wwo == 116) return 1;
    if (wwo == 119) return 2;
    if (wwo == 122) return 3;
    if (wwo == 143 || wwo == 248 || wwo == 260) return 45;
    if (wwo == 176 || wwo == 263 || wwo == 266 || wwo == 293 || wwo == 296) return 51;
    if (wwo == 299 || wwo == 302 || wwo == 305 || wwo == 308 || wwo == 353) return 61;
    if (wwo == 356 || wwo == 359) return 80;
    if (wwo == 179 || wwo == 182 || wwo == 185 || wwo == 311 || wwo == 314 || wwo == 317 || wwo == 320 || wwo == 362 || wwo == 365) return 67;
    if (wwo == 227 || wwo == 230 || wwo == 323 || wwo == 326 || wwo == 329 || wwo == 332) return 71;
    if (wwo == 335 || wwo == 338 || wwo == 368 || wwo == 371) return 85;
    if (wwo == 200 || wwo == 386 || wwo == 389 || wwo == 392 || wwo == 395) return 95;
    return 2;
}

int ParseHourFromIsoOrEpoch(const std::string& json, size_t startPos, size_t endPos) {
    std::string tStr = JsonExtractString(json, "time", startPos);
    if (!tStr.empty()) {
        size_t tPos = tStr.find('T');
        if (tPos != std::string::npos && tPos + 2 < tStr.size()) {
            int hr = atoi(tStr.c_str() + tPos + 1);
            if (hr >= 0 && hr <= 23) return hr;
        }
    }
    double ts = 0.0;
    size_t keyPos = json.find("\"time\"", startPos);
    if (keyPos != std::string::npos && keyPos < endPos && JsonExtractDouble(json, "time", ts, startPos) && ts > 1000000000.0) {
        ULONGLONG ull = (static_cast<ULONGLONG>(ts) + 11644473600ULL) * 10000000ULL;
        FILETIME ftUtc = { static_cast<DWORD>(ull & 0xFFFFFFFFULL), static_cast<DWORD>(ull >> 32) };
        FILETIME ftLoc = {};
        SYSTEMTIME st = {};
        if (FileTimeToLocalFileTime(&ftUtc, &ftLoc) && FileTimeToSystemTime(&ftLoc, &st)) {
            return static_cast<int>(st.wHour);
        }
    }
    double hNum = -1.0;
    size_t hKey = json.find("\"hour\"", startPos);
    if (hKey != std::string::npos && hKey < endPos && JsonExtractDouble(json, "hour", hNum, startPos)) {
        int hr = static_cast<int>(round(hNum));
        if (hr >= 0 && hr <= 23) return hr;
    }
    return -1;
}

std::wstring WindDegToRussian(double deg) {
    static constexpr const wchar_t* kDirsEn[8] = { L"N", L"NE", L"E", L"SE", L"S", L"SW", L"W", L"NW" };
    static constexpr const wchar_t* kDirsRu[8] = { L"С", L"СВ", L"В", L"ЮВ", L"Ю", L"ЮЗ", L"З", L"СЗ" };
    int idx = static_cast<int>(floor((fmod(deg, 360.0) + 360.0 + 22.5) / 45.0)) % 8;
    return (IsRussianUi() ? kDirsRu : kDirsEn)[idx];
}

std::wstring YandexWindDirToRussian(const std::string& raw) {
    std::string s;
    for (unsigned char c : raw) {
        if (c >= 'A' && c <= 'Z') s.push_back(static_cast<char>(c - 'A' + 'a'));
        else if (c == '_' || c == '-') continue;
        else s.push_back(static_cast<char>(c));
    }
    if (s == "n" || s == "north") return LText(L"N", L"С");
    if (s == "ne" || s == "northeast") return LText(L"NE", L"СВ");
    if (s == "e" || s == "east") return LText(L"E", L"В");
    if (s == "se" || s == "southeast") return LText(L"SE", L"ЮВ");
    if (s == "s" || s == "south") return LText(L"S", L"Ю");
    if (s == "sw" || s == "southwest") return LText(L"SW", L"ЮЗ");
    if (s == "w" || s == "west") return LText(L"W", L"З");
    if (s == "nw" || s == "northwest") return LText(L"NW", L"СЗ");
    if (s == "c" || s == "calm") return LText(L"Calm", L"Штиль");
    return L"";
}

std::wstring ExtractHhMm(const std::string& isoOrClock) {
    if (isoOrClock.empty()) return L"—";
    size_t tPos = isoOrClock.find('T');
    if (tPos != std::string::npos && tPos + 5 < isoOrClock.size()) {
        return Utf8ToWide(isoOrClock.substr(tPos + 1, 5));
    }
    // Convert "08:57 AM" / "03:58 PM" (wttr.in) to 24h HH:MM
    int hh = 0, mm = 0;
    if (sscanf(isoOrClock.c_str(), "%d:%d", &hh, &mm) == 2) {
        if (isoOrClock.find("PM") != std::string::npos && hh < 12) hh += 12;
        else if (isoOrClock.find("AM") != std::string::npos && hh == 12) hh = 0;
        wchar_t buf[12];
        swprintf_s(buf, L"%02d:%02d", hh % 24, mm % 60);
        return buf;
    }
    return L"—";
}

std::wstring DayLabelFromOffset(int dayOffset) {
    if (dayOffset == 0) return LText(L"Today", L"Сегодня");
    if (dayOffset == 1) return LText(L"Tomorrow", L"Завтра");
    static constexpr const wchar_t* kDaysEn[7] = { L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat" };
    static constexpr const wchar_t* kDaysRu[7] = { L"Вс", L"Пн", L"Вт", L"Ср", L"Чт", L"Пт", L"Сб" };
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    int dow = (static_cast<int>(st.wDayOfWeek) + dayOffset) % 7;
    return (IsRussianUi() ? kDaysRu : kDaysEn)[dow];
}

bool FetchWeatherOpenMeteo(double lat, double lon, const std::wstring& city, WeatherSnapshot& ws) {
    std::wstring latW = Utf8ToWide(FormatCoordDot(lat));
    std::wstring lonW = Utf8ToWide(FormatCoordDot(lon));
    std::wstring path = L"/v1/forecast?latitude=" + latW + L"&longitude=" + lonW +
        L"&current=temperature_2m,relative_humidity_2m,apparent_temperature,weather_code,wind_speed_10m,wind_direction_10m,wind_gusts_10m,surface_pressure,cloud_cover,uv_index,precipitation,dew_point_2m"
        L"&hourly=temperature_2m,weather_code,precipitation_probability,visibility"
        L"&daily=weather_code,temperature_2m_max,temperature_2m_min,sunrise,sunset,precipitation_probability_max"
        L"&forecast_days=7&timezone=auto";

    std::string wJson = HttpGetUtf8(L"api.open-meteo.com", path.c_str());
    if (wJson.empty()) return false;
    size_t curPos = wJson.find("\"current\"");
    if (curPos == std::string::npos) return false;

    ws = WeatherSnapshot{};
    ws.valid = true;
    ws.providerName = L"Open-Meteo";
    ws.city = city;
    JsonExtractDouble(wJson, "temperature_2m", ws.tempC, curPos);
    JsonExtractDouble(wJson, "apparent_temperature", ws.feelsLikeC, curPos);
    double hum = 0, wcode = 0, wdir = -1, presHpa = 0, clouds = -1, uv = -1, precip = -1, dew = -999;
    JsonExtractDouble(wJson, "relative_humidity_2m", hum, curPos);
    JsonExtractDouble(wJson, "weather_code", wcode, curPos);
    JsonExtractDouble(wJson, "wind_speed_10m", ws.windKmh, curPos);
    JsonExtractDouble(wJson, "wind_gusts_10m", ws.windGustKmh, curPos);
    if (JsonExtractDouble(wJson, "wind_direction_10m", wdir, curPos) && wdir >= 0) ws.windDir = WindDegToRussian(wdir);
    if (JsonExtractDouble(wJson, "surface_pressure", presHpa, curPos) && presHpa > 300.0) ws.pressureMmHg = static_cast<int>(round(presHpa * 0.750062));
    if (JsonExtractDouble(wJson, "cloud_cover", clouds, curPos) && clouds >= 0) ws.cloudCover = static_cast<int>(round(clouds));
    if (JsonExtractDouble(wJson, "uv_index", uv, curPos) && uv >= 0) ws.uvIndex = uv;
    if (JsonExtractDouble(wJson, "precipitation", precip, curPos) && precip >= 0) ws.precipMm = precip;
    if (JsonExtractDouble(wJson, "dew_point_2m", dew, curPos) && dew > -100.0) ws.dewPointC = dew;
    ws.humidity = static_cast<int>(round(hum));
    ws.wmoCode = static_cast<int>(round(wcode));
    ws.condition = WmoCodeToRussian(ws.wmoCode);

    SYSTEMTIME st = {};
    GetLocalTime(&st);
    int baseHr = static_cast<int>(st.wHour);

    size_t hrPos = wJson.find("\"hourly\"");
    if (hrPos != std::string::npos) {
        auto hTemps = JsonExtractDoubleArray(wJson, "temperature_2m", hrPos, 48);
        auto hCodes = JsonExtractDoubleArray(wJson, "weather_code", hrPos, 48);
        auto hProbs = JsonExtractDoubleArray(wJson, "precipitation_probability", hrPos, 48);
        auto hVis   = JsonExtractDoubleArray(wJson, "visibility", hrPos, 48);
        if (baseHr < static_cast<int>(hVis.size()) && hVis[baseHr] > 0.0) {
            ws.visibilityKm = hVis[baseHr] / 1000.0;
        }
        for (int i = 0; i < 10; ++i) {
            int idx = baseHr + i + 1;
            ws.hourlyHour[i] = idx % 24;
            ws.hourlyTemp[i] = (idx < static_cast<int>(hTemps.size())) ? hTemps[idx] : ws.tempC;
            ws.hourlyCode[i] = (idx < static_cast<int>(hCodes.size())) ? static_cast<int>(hCodes[idx]) : ws.wmoCode;
            ws.hourlyPrecipProb[i] = (idx < static_cast<int>(hProbs.size())) ? static_cast<int>(round(hProbs[idx])) : -1;
        }
    }

    size_t dayPos = wJson.find("\"daily\"");
    if (dayPos != std::string::npos) {
        auto dCodes = JsonExtractDoubleArray(wJson, "weather_code", dayPos, 7);
        auto dMax   = JsonExtractDoubleArray(wJson, "temperature_2m_max", dayPos, 7);
        auto dMin   = JsonExtractDoubleArray(wJson, "temperature_2m_min", dayPos, 7);
        auto dProb  = JsonExtractDoubleArray(wJson, "precipitation_probability_max", dayPos, 7);
        auto dRise  = JsonExtractStringArray(wJson, "sunrise", dayPos, 7);
        auto dSet   = JsonExtractStringArray(wJson, "sunset", dayPos, 7);
        if (!dRise.empty()) ws.sunrise = ExtractHhMm(dRise[0]);
        if (!dSet.empty())  ws.sunset  = ExtractHhMm(dSet[0]);
        for (int i = 0; i < 7; ++i) {
            if (i < static_cast<int>(dMin.size()) && i < static_cast<int>(dMax.size())) {
                ws.daily[i].valid = true;
                ws.daily[i].dayLabel = DayLabelFromOffset(i);
                ws.daily[i].minTempC = dMin[i];
                ws.daily[i].maxTempC = dMax[i];
                ws.daily[i].wmoCode = (i < static_cast<int>(dCodes.size())) ? static_cast<int>(dCodes[i]) : ws.wmoCode;
                ws.daily[i].precipProb = (i < static_cast<int>(dProb.size())) ? static_cast<int>(round(dProb[i])) : -1;
            }
        }
    }

    // Optional bonus: Air Quality (European AQI + PM2.5) from Open-Meteo Air Quality API
    std::wstring aqPath = L"/v1/air-quality?latitude=" + latW + L"&longitude=" + lonW + L"&current=european_aqi,pm2_5";
    std::string aqJson = HttpGetUtf8(L"air-quality-api.open-meteo.com", aqPath.c_str());
    size_t aqCur = aqJson.find("\"current\"");
    if (aqCur != std::string::npos) {
        double aqiVal = -1, pmVal = -1;
        if (JsonExtractDouble(aqJson, "european_aqi", aqiVal, aqCur) && aqiVal >= 0) ws.aqi = static_cast<int>(round(aqiVal));
        if (JsonExtractDouble(aqJson, "pm2_5", pmVal, aqCur) && pmVal >= 0) ws.pm25 = pmVal;
    }
    return true;
}

bool FetchWeatherYandex(double lat, double lon, const std::wstring& city, const std::wstring& apiKey,
                        WeatherSnapshot& ws, std::wstring& outErr) {
    if (apiKey.empty()) {
        outErr = LText(L"Enter your Yandex Weather API key\nin Windhawk mod settings\n(developer.tech.yandex.ru)", L"Укажите API-ключ Яндекс Погоды\nв настройках мода Windhawk\n(developer.tech.yandex.ru)");
        return false;
    }

    std::string latS = FormatCoordDot(lat);
    std::string lonS = FormatCoordDot(lon);
    std::wstring gqlHeaders = L"X-Yandex-Weather-Key: " + apiKey + L"\r\nContent-Type: application/json\r\n";

    // Attempt 1: Official Yandex Weather API v3 (GraphQL)
    std::string gqlBody = "{\"query\":\"{ weatherByPoint(request: { lat: " + latS + ", lon: " + lonS +
        " }) { now { temperature feelsLike humidity windSpeed windDirection pressure condition } forecast { days { sunrise sunset hours { time temperature condition } } } } }\"}";
    DWORD status = 0;
    std::string resp = HttpRequestUtf8(L"POST", L"api.weather.yandex.ru", L"/graphql/query", gqlHeaders.c_str(), &gqlBody, &status);

    // Fallback to now-only GraphQL if forecast field restricted on test tier
    if (status == 200 && resp.find("\"now\"") == std::string::npos) {
        std::string gqlNowOnly = "{\"query\":\"{ weatherByPoint(request: { lat: " + latS + ", lon: " + lonS +
            " }) { now { temperature feelsLike humidity windSpeed windDirection pressure condition } } }\"}";
        resp = HttpRequestUtf8(L"POST", L"api.weather.yandex.ru", L"/graphql/query", gqlHeaders.c_str(), &gqlNowOnly, &status);
    }

    size_t nowPos = resp.find("\"now\"");
    if (status == 200 && nowPos != std::string::npos) {
        double temp = 0.0;
        if (JsonExtractDouble(resp, "temperature", temp, nowPos)) {
            ws = WeatherSnapshot{};
            ws.valid = true;
            ws.providerName = LText(L"Yandex Weather", L"Яндекс Погода");
            ws.city = city;
            ws.tempC = temp;
            ws.feelsLikeC = temp;
            JsonExtractDouble(resp, "feelsLike", ws.feelsLikeC, nowPos);
            double hum = 0.0, windMs = 0.0, pres = 0.0;
            if (JsonExtractDouble(resp, "humidity", hum, nowPos)) ws.humidity = static_cast<int>(round(hum));
            if (JsonExtractDouble(resp, "windSpeed", windMs, nowPos)) ws.windKmh = windMs * 3.6;
            if (JsonExtractDouble(resp, "pressure", pres, nowPos) && pres > 400.0) {
                ws.pressureMmHg = (pres > 850.0) ? static_cast<int>(round(pres * 0.750062)) : static_cast<int>(round(pres));
            }
            ws.windDir = YandexWindDirToRussian(JsonExtractString(resp, "windDirection", nowPos));
            std::string cond = JsonExtractString(resp, "condition", nowPos);
            MapYandexCondition(cond, ws.wmoCode, ws.condition);

            std::string sr = JsonExtractString(resp, "sunrise", nowPos);
            std::string ss = JsonExtractString(resp, "sunset", nowPos);
            if (!sr.empty()) ws.sunrise = ExtractHhMm(sr);
            if (!ss.empty()) ws.sunset = ExtractHhMm(ss);

            SYSTEMTIME st = {};
            GetLocalTime(&st);
            int baseHr = static_cast<int>(st.wHour);
            for (int i = 0; i < 10; ++i) {
                ws.hourlyHour[i] = (baseHr + i + 1) % 24;
                ws.hourlyTemp[i] = ws.tempC;
                ws.hourlyCode[i] = ws.wmoCode;
            }

            // Extract upcoming 10 hours + derive up to 7-day min/max from forecast.days[].hours[]
            size_t searchPos = resp.find("\"hours\"", nowPos);
            bool filled[10] = {};
            int dayIdx = 0;
            while (searchPos != std::string::npos) {
                size_t arrStart = resp.find('[', searchPos);
                if (arrStart == std::string::npos) break;
                size_t cur = arrStart + 1;
                double dMin = 1e9, dMax = -1e9;
                int midWmo = ws.wmoCode;
                bool anyDayT = false;
                while (cur < resp.size() && resp[cur] != ']') {
                    size_t objL = resp.find('{', cur);
                    size_t arrEnd = resp.find(']', cur);
                    if (objL == std::string::npos || (arrEnd != std::string::npos && objL > arrEnd)) break;
                    size_t objR = resp.find('}', objL);
                    if (objR == std::string::npos) break;
                    int hr = ParseHourFromIsoOrEpoch(resp, objL, objR);
                    double hTemp = ws.tempC;
                    if (JsonExtractDouble(resp, "temperature", hTemp, objL)) {
                        if (hTemp < dMin) dMin = hTemp;
                        if (hTemp > dMax) dMax = hTemp;
                        anyDayT = true;
                    }
                    std::string hCond = JsonExtractString(resp, "condition", objL);
                    int hWmo = ws.wmoCode;
                    std::wstring unusedRu;
                    if (!hCond.empty()) MapYandexCondition(hCond, hWmo, unusedRu);
                    if (hr == 12 || hr == 13 || hr == 14) midWmo = hWmo;
                    for (int i = 0; i < 10; ++i) {
                        if (!filled[i] && hr == ws.hourlyHour[i]) {
                            ws.hourlyTemp[i] = hTemp;
                            ws.hourlyCode[i] = hWmo;
                            filled[i] = true;
                        }
                    }
                    cur = objR + 1;
                }
                if (anyDayT && dayIdx < 7) {
                    ws.daily[dayIdx].valid = true;
                    ws.daily[dayIdx].dayLabel = DayLabelFromOffset(dayIdx);
                    ws.daily[dayIdx].minTempC = dMin;
                    ws.daily[dayIdx].maxTempC = dMax;
                    ws.daily[dayIdx].wmoCode = midWmo;
                }
                ++dayIdx;
                searchPos = resp.find("\"hours\"", cur);
            }
            return true;
        }
    }

    // Attempt 2: Legacy Yandex Weather API v2 REST (/v2/forecast)
    std::wstring v2Path = L"/v2/forecast?lat=" + Utf8ToWide(latS) + L"&lon=" + Utf8ToWide(lonS) + L"&lang=ru_RU&limit=3&hours=true";
    std::wstring v2Headers = L"X-Yandex-API-Key: " + apiKey + L"\r\nX-Yandex-Weather-Key: " + apiKey + L"\r\n";
    DWORD v2Status = 0;
    std::string v2Resp = HttpRequestUtf8(L"GET", L"api.weather.yandex.ru", v2Path.c_str(), v2Headers.c_str(), nullptr, &v2Status);
    size_t factPos = v2Resp.find("\"fact\"");
    if (v2Status == 200 && factPos != std::string::npos) {
        double temp = 0.0;
        if (JsonExtractDouble(v2Resp, "temp", temp, factPos)) {
            ws = WeatherSnapshot{};
            ws.valid = true;
            ws.providerName = LText(L"Yandex Weather", L"Яндекс Погода");
            ws.city = city;
            ws.tempC = temp;
            ws.feelsLikeC = temp;
            JsonExtractDouble(v2Resp, "feels_like", ws.feelsLikeC, factPos);
            double hum = 0.0, windMs = 0.0, gustMs = 0.0, presMm = 0.0;
            if (JsonExtractDouble(v2Resp, "humidity", hum, factPos)) ws.humidity = static_cast<int>(round(hum));
            if (JsonExtractDouble(v2Resp, "wind_speed", windMs, factPos)) ws.windKmh = windMs * 3.6;
            if (JsonExtractDouble(v2Resp, "wind_gust", gustMs, factPos)) ws.windGustKmh = gustMs * 3.6;
            if (JsonExtractDouble(v2Resp, "pressure_mm", presMm, factPos) && presMm > 400.0) ws.pressureMmHg = static_cast<int>(round(presMm));
            ws.windDir = YandexWindDirToRussian(JsonExtractString(v2Resp, "wind_dir", factPos));
            std::string cond = JsonExtractString(v2Resp, "condition", factPos);
            MapYandexCondition(cond, ws.wmoCode, ws.condition);

            std::string sr = JsonExtractString(v2Resp, "sunrise", factPos);
            std::string ss = JsonExtractString(v2Resp, "sunset", factPos);
            if (!sr.empty()) ws.sunrise = ExtractHhMm(sr);
            if (!ss.empty()) ws.sunset = ExtractHhMm(ss);

            SYSTEMTIME st = {};
            GetLocalTime(&st);
            int baseHr = static_cast<int>(st.wHour);
            for (int i = 0; i < 10; ++i) {
                ws.hourlyHour[i] = (baseHr + i + 1) % 24;
                ws.hourlyTemp[i] = ws.tempC;
                ws.hourlyCode[i] = ws.wmoCode;
            }

            size_t searchPos = v2Resp.find("\"hours\"", factPos);
            bool filled[10] = {};
            int dayIdx = 0;
            while (searchPos != std::string::npos) {
                size_t arrStart = v2Resp.find('[', searchPos);
                if (arrStart == std::string::npos) break;
                size_t cur = arrStart + 1;
                double dMin = 1e9, dMax = -1e9;
                int midWmo = ws.wmoCode;
                bool anyDayT = false;
                while (cur < v2Resp.size() && v2Resp[cur] != ']') {
                    size_t objL = v2Resp.find('{', cur);
                    size_t arrEnd = v2Resp.find(']', cur);
                    if (objL == std::string::npos || (arrEnd != std::string::npos && objL > arrEnd)) break;
                    size_t objR = v2Resp.find('}', objL);
                    if (objR == std::string::npos) break;
                    int hr = ParseHourFromIsoOrEpoch(v2Resp, objL, objR);
                    double hTemp = ws.tempC;
                    if (JsonExtractDouble(v2Resp, "temp", hTemp, objL)) {
                        if (hTemp < dMin) dMin = hTemp;
                        if (hTemp > dMax) dMax = hTemp;
                        anyDayT = true;
                    }
                    std::string hCond = JsonExtractString(v2Resp, "condition", objL);
                    int hWmo = ws.wmoCode;
                    std::wstring unusedRu;
                    if (!hCond.empty()) MapYandexCondition(hCond, hWmo, unusedRu);
                    if (hr == 12 || hr == 13 || hr == 14) midWmo = hWmo;
                    for (int i = 0; i < 10; ++i) {
                        if (!filled[i] && hr == ws.hourlyHour[i]) {
                            ws.hourlyTemp[i] = hTemp;
                            ws.hourlyCode[i] = hWmo;
                            filled[i] = true;
                        }
                    }
                    cur = objR + 1;
                }
                if (anyDayT && dayIdx < 7) {
                    ws.daily[dayIdx].valid = true;
                    ws.daily[dayIdx].dayLabel = DayLabelFromOffset(dayIdx);
                    ws.daily[dayIdx].minTempC = dMin;
                    ws.daily[dayIdx].maxTempC = dMax;
                    ws.daily[dayIdx].wmoCode = midWmo;
                }
                ++dayIdx;
                searchPos = v2Resp.find("\"hours\"", cur);
            }
            return true;
        }
    }

    DWORD code = (status != 0) ? status : v2Status;
    if (code == 401 || code == 403) {
        outErr = LText(L"Yandex Weather: invalid API key\n(HTTP ", L"Яндекс Погода: неверный API-ключ\n(HTTP ") + std::to_wstring(code) + LText(L"). Check your key in Windhawk", L"). Проверьте ключ в Windhawk");
    } else if (code != 0) {
        outErr = LText(L"Yandex Weather error (HTTP ", L"Ошибка Яндекс Погоды (HTTP ") + std::to_wstring(code) + LText(L")\nTry refreshing or switching provider", L")\nПопробуйте обновить или сменить провайдер");
    } else {
        outErr = LText(L"No response from api.weather.yandex.ru\nCheck your internet connection", L"Нет ответа от api.weather.yandex.ru\nПроверьте подключение к интернету");
    }
    return false;
}

bool FetchWeatherWttr(double lat, double lon, const std::wstring& city, WeatherSnapshot& ws) {
    bool isRu = IsRussianUi();
    std::wstring path = L"/" + Utf8ToWide(FormatCoordDot(lat)) + L"," + Utf8ToWide(FormatCoordDot(lon)) +
                        (isRu ? L"?format=j1&lang=ru" : L"?format=j1");
    std::string resp = HttpGetUtf8(L"wttr.in", path.c_str());
    if (resp.empty()) return false;
    size_t curPos = resp.find("\"current_condition\"");
    if (curPos == std::string::npos) return false;

    double temp = 0.0;
    if (!JsonExtractDouble(resp, "temp_C", temp, curPos)) return false;

    ws = WeatherSnapshot{};
    ws.valid = true;
    ws.providerName = L"wttr.in";
    ws.city = city;
    ws.tempC = temp;
    ws.feelsLikeC = temp;
    JsonExtractDouble(resp, "FeelsLikeC", ws.feelsLikeC, curPos);
    double hum = 0.0, windKmh = 0.0, wwo = 116.0, presHpa = 0.0, wdeg = -1.0, uv = -1.0, vis = -1.0, cld = -1.0;
    if (JsonExtractDouble(resp, "humidity", hum, curPos)) ws.humidity = static_cast<int>(round(hum));
    if (JsonExtractDouble(resp, "windspeedKmph", windKmh, curPos)) ws.windKmh = windKmh;
    if (JsonExtractDouble(resp, "weatherCode", wwo, curPos)) ws.wmoCode = WwoCodeToWmo(static_cast<int>(round(wwo)));
    if (JsonExtractDouble(resp, "pressure", presHpa, curPos) && presHpa > 300.0) ws.pressureMmHg = static_cast<int>(round(presHpa * 0.750062));
    if (JsonExtractDouble(resp, "winddirDegree", wdeg, curPos) && wdeg >= 0.0) ws.windDir = WindDegToRussian(wdeg);
    if (JsonExtractDouble(resp, "uvIndex", uv, curPos) && uv >= 0.0) ws.uvIndex = uv;
    if (JsonExtractDouble(resp, "visibility", vis, curPos) && vis >= 0.0) ws.visibilityKm = vis;
    if (JsonExtractDouble(resp, "cloudcover", cld, curPos) && cld >= 0.0) ws.cloudCover = static_cast<int>(round(cld));

    size_t descPos = resp.find(isRu ? "\"lang_ru\"" : "\"weatherDesc\"", curPos);
    size_t wPos = resp.find("\"weather\"", curPos);
    if (descPos != std::string::npos && (wPos == std::string::npos || descPos < wPos)) {
        std::string descVal = JsonExtractString(resp, "value", descPos);
        if (!descVal.empty()) ws.condition = Utf8ToWide(descVal);
    }
    if (ws.condition.empty()) ws.condition = WmoCodeToRussian(ws.wmoCode);

    SYSTEMTIME st = {};
    GetLocalTime(&st);
    int baseHr = static_cast<int>(st.wHour);
    for (int i = 0; i < 10; ++i) {
        ws.hourlyHour[i] = (baseHr + (i + 1) * 3) % 24;
        ws.hourlyTemp[i] = ws.tempC;
        ws.hourlyCode[i] = ws.wmoCode;
    }

    if (wPos != std::string::npos) {
        std::string sr = JsonExtractString(resp, "sunrise", wPos);
        std::string ss = JsonExtractString(resp, "sunset", wPos);
        if (!sr.empty()) ws.sunrise = ExtractHhMm(sr);
        if (!ss.empty()) ws.sunset = ExtractHhMm(ss);

        // Extract 3-day min/max from weather[] entries
        size_t dScan = wPos;
        for (int d = 0; d < 3; ++d) {
            size_t minP = resp.find("\"mintempC\"", dScan);
            size_t maxP = resp.find("\"maxtempC\"", dScan);
            if (minP == std::string::npos || maxP == std::string::npos) break;
            double dMin = ws.tempC, dMax = ws.tempC;
            JsonExtractDouble(resp, "mintempC", dMin, minP);
            JsonExtractDouble(resp, "maxtempC", dMax, maxP);
            ws.daily[d].valid = true;
            ws.daily[d].dayLabel = DayLabelFromOffset(d);
            ws.daily[d].minTempC = dMin;
            ws.daily[d].maxTempC = dMax;
            ws.daily[d].wmoCode = ws.wmoCode;
            dScan = (minP > maxP ? minP : maxP) + 12;
        }

        struct WttrSlot { int dayOffset; int hr; double tempC; int wmo; int prob; };
        std::vector<WttrSlot> slots;
        size_t scan = resp.find("\"hourly\"", wPos);
        int dayIdx = 0;
        while (scan != std::string::npos && dayIdx < 3) {
            size_t nextDay = resp.find("\"hourly\"", scan + 8);
            size_t limitPos = (nextDay != std::string::npos) ? nextDay : resp.size();
            size_t cur = scan;
            while (cur < limitPos) {
                size_t tPos = resp.find("\"tempC\"", cur);
                if (tPos == std::string::npos || tPos >= limitPos) break;
                double hT = ws.tempC, hTime = 0.0, hWwo = 116.0, hRain = -1.0;
                JsonExtractDouble(resp, "tempC", hT, tPos);
                size_t blockStart = (tPos > 300) ? (tPos - 300) : scan;
                size_t timeKey = resp.find("\"time\"", tPos);
                if (timeKey != std::string::npos && timeKey < limitPos && timeKey - tPos < 900) {
                    JsonExtractDouble(resp, "time", hTime, timeKey);
                } else {
                    JsonExtractDouble(resp, "time", hTime, blockStart);
                }
                size_t wcKey = resp.find("\"weatherCode\"", tPos);
                if (wcKey != std::string::npos && wcKey < limitPos && wcKey - tPos < 900) {
                    JsonExtractDouble(resp, "weatherCode", hWwo, wcKey);
                }
                size_t rainKey = resp.find("\"chanceofrain\"", blockStart);
                if (rainKey != std::string::npos && rainKey < limitPos && rainKey - blockStart < 1200) {
                    JsonExtractDouble(resp, "chanceofrain", hRain, rainKey);
                }
                int hr = static_cast<int>(round(hTime)) / 100;
                int wmo = WwoCodeToWmo(static_cast<int>(round(hWwo)));
                if (hr == 12 && dayIdx < 3) ws.daily[dayIdx].wmoCode = wmo;
                if (hr >= 0 && hr <= 23) {
                    slots.push_back({ dayIdx, hr, hT, wmo, (hRain >= 0.0) ? static_cast<int>(round(hRain)) : -1 });
                }
                cur = tPos + 7;
            }
            scan = nextDay;
            ++dayIdx;
        }
        int outIdx = 0;
        for (const auto& sl : slots) {
            int absHr = sl.dayOffset * 24 + sl.hr;
            if (absHr > baseHr && outIdx < 10) {
                ws.hourlyHour[outIdx] = sl.hr;
                ws.hourlyTemp[outIdx] = sl.tempC;
                ws.hourlyCode[outIdx] = sl.wmo;
                ws.hourlyPrecipProb[outIdx] = sl.prob;
                ++outIdx;
            }
        }
    }
    return true;
}

DWORD WINAPI WeatherThreadProc(LPVOID) {
    double lat = IsRussianUi() ? 55.7558 : 51.5072;
    double lon = IsRussianUi() ? 37.6173 : -0.1276;
    std::wstring city = LText(L"London", L"Москва");
    bool geoDone = false;
    std::wstring lastCustomCity;
    int lastProviderInt = -1;
    std::wstring lastYandexKey;

    DWORD lastFetch = 0;
    while (!g_stopRequested.load()) {
        ModSettings cfg = GetSettingsSnapshot();
        int ov = g_weatherProviderOverride.load();
        WeatherProvider activeProv = (ov >= 0 && ov <= 2) ? static_cast<WeatherProvider>(ov) : cfg.weatherProvider;

        std::wstring effectiveCity = cfg.weatherCity;
        {
            std::lock_guard<std::mutex> clk(g_weatherCityMutex);
            if (g_weatherCityOverrideActive) effectiveCity = g_weatherCityOverride;
        }

        bool configChanged = (static_cast<int>(activeProv) != lastProviderInt) ||
                             (cfg.yandexWeatherApiKey != lastYandexKey) ||
                             (effectiveCity != lastCustomCity);
        bool forced = g_weatherRefreshRequested.exchange(false) || configChanged;
        DWORD now = GetTickCount();

        if (cfg.enableWeather && (forced || lastFetch == 0 || (now - lastFetch >= 20 * 60 * 1000))) {
            if (effectiveCity != lastCustomCity) {
                lastCustomCity = effectiveCity;
                geoDone = false;
            }
            lastProviderInt = static_cast<int>(activeProv);
            lastYandexKey = cfg.yandexWeatherApiKey;

            bool cityLookupFailed = false;
            if (!geoDone) {
                if (!effectiveCity.empty()) {
                    std::wstring gPath = std::wstring(L"/v1/search?name=") + UrlEncodeWide(effectiveCity) +
                                         (IsRussianUi() ? L"&count=1&language=ru&format=json" : L"&count=1&language=en&format=json");
                    std::string gJson = HttpGetUtf8(L"geocoding-api.open-meteo.com", gPath.c_str());
                    size_t resPos = gJson.find("\"results\"");
                    if (resPos != std::string::npos) {
                        double glat = 0, glon = 0;
                        if (JsonExtractDouble(gJson, "latitude", glat, resPos) && JsonExtractDouble(gJson, "longitude", glon, resPos)) {
                            lat = glat;
                            lon = glon;
                            std::string cName = JsonExtractString(gJson, "name", resPos);
                            city = !cName.empty() ? Utf8ToWide(cName) : effectiveCity;
                            geoDone = true;
                        }
                    }
                    // Never fall back to IP geolocation when an explicit city was configured
                    if (!geoDone) cityLookupFailed = true;
                } else {
                    std::string geoJson = HttpGetUtf8(L"get.geojs.io", L"/v1/ip/geo.json");
                    if (!geoJson.empty()) {
                        double glat = 0, glon = 0;
                        if (JsonExtractDouble(geoJson, "latitude", glat) && JsonExtractDouble(geoJson, "longitude", glon)) {
                            lat = glat;
                            lon = glon;
                        }
                        std::string cStr = JsonExtractString(geoJson, "city");
                        if (!cStr.empty()) city = Utf8ToWide(cStr);
                        geoDone = true;
                    }
                }
            }

            WeatherSnapshot ws;
            std::wstring errMsg;
            bool ok = false;
            if (cityLookupFailed) {
                errMsg = std::wstring(LText(L"City not found: ", L"Город не найден: ")) + effectiveCity +
                         LText(L"\nCheck the city name or select another city", L"\nПроверьте название или выберите другой город");
            } else if (activeProv == WeatherProvider::Yandex) {
                ok = FetchWeatherYandex(lat, lon, city, cfg.yandexWeatherApiKey, ws, errMsg);
            } else if (activeProv == WeatherProvider::Wttr) {
                ok = FetchWeatherWttr(lat, lon, city, ws);
                if (!ok) errMsg = LText(L"No response from wttr.in\nClick Refresh or switch provider", L"Нет ответа от wttr.in\nНажмите «Обновить» или смените провайдер");
            } else {
                ok = FetchWeatherOpenMeteo(lat, lon, city, ws);
                if (!ok) errMsg = LText(L"No response from Open-Meteo\nClick Refresh or check network", L"Нет ответа от Open-Meteo\nНажмите «Обновить» или проверьте сеть");
            }

            if (!ok) {
                ws = WeatherSnapshot{};
                ws.valid = false;
                ws.providerName = WeatherProviderDisplayName(activeProv);
                ws.statusMessage = errMsg;
            }

            {
                std::lock_guard<std::mutex> lock(g_weatherMutex);
                g_weather = ws;
            }
            lastFetch = GetTickCount();
            HWND hwnd = g_overlayHwnd.load();
            if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_WEATHER_UPDATED, 0, 0);
        }

        if (g_weatherWakeEvent && g_stopEvent) {
            HANDLE waits[2] = { g_weatherWakeEvent, g_stopEvent };
            WaitForMultipleObjects(2, waits, FALSE, 10000);
        } else {
            WaitStopMs(1000);
        }
    }
    return 0;
}

// ============================================================================
// Privacy, Bluetooth & CPU/RAM System Monitor Thread
// ============================================================================
std::wstring CleanAppNameFromConsentKey(const std::wstring& rawKey) {
    size_t hashPos = rawKey.rfind(L'#');
    std::wstring name = (hashPos != std::wstring::npos) ? rawKey.substr(hashPos + 1) : rawKey;
    if (name.size() > 4 && _wcsicmp(name.c_str() + name.size() - 4, L".exe") == 0) name.resize(name.size() - 4);
    size_t usPos = name.find(L'_');
    if (usPos != std::wstring::npos) name = name.substr(0, usPos);
    size_t dotPos = name.rfind(L'.');
    if (dotPos != std::wstring::npos && dotPos + 1 < name.size()) name = name.substr(dotPos + 1);
    if (!name.empty() && name[0] >= L'a' && name[0] <= L'z') name[0] = static_cast<wchar_t>(name[0] - L'a' + L'A');
    return name;
}

bool ScanConsentStoreBranch(HKEY rootKey, const wchar_t* subPath, std::wstring& outActiveApp) {
    HKEY hKey = nullptr;
    if (RegOpenKeyExW(rootKey, subPath, 0, KEY_READ, &hKey) != ERROR_SUCCESS) return false;
    bool active = false;
    DWORD idx = 0;
    wchar_t sub[256];
    DWORD len = 256;
    while (RegEnumKeyExW(hKey, idx++, sub, &len, nullptr, nullptr, nullptr, nullptr) == ERROR_SUCCESS) {
        len = 256;
        if (_wcsicmp(sub, L"NonPackaged") == 0) continue;
        HKEY hApp = nullptr;
        if (RegOpenKeyExW(hKey, sub, 0, KEY_READ, &hApp) == ERROR_SUCCESS) {
            ULONGLONG st = 0, sp = 1;
            DWORD s1 = sizeof(st), s2 = sizeof(sp);
            LONG r1 = RegQueryValueExW(hApp, L"LastUsedTimeStart", nullptr, nullptr, reinterpret_cast<LPBYTE>(&st), &s1);
            LONG r2 = RegQueryValueExW(hApp, L"LastUsedTimeStop", nullptr, nullptr, reinterpret_cast<LPBYTE>(&sp), &s2);
            RegCloseKey(hApp);
            if (r1 == ERROR_SUCCESS && r2 == ERROR_SUCCESS && st > 0 && sp == 0) {
                outActiveApp = CleanAppNameFromConsentKey(sub);
                active = true;
                break;
            }
        }
    }
    RegCloseKey(hKey);
    return active;
}

bool QueryCapabilityActive(const wchar_t* capName, std::wstring& outApp) {
    std::wstring base = std::wstring(L"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\CapabilityAccessManager\\ConsentStore\\") + capName;
    if (ScanConsentStoreBranch(HKEY_CURRENT_USER, (base + L"\\NonPackaged").c_str(), outApp)) return true;
    return ScanConsentStoreBranch(HKEY_CURRENT_USER, base.c_str(), outApp);
}

bool IsBluetoothSystemNoise(const std::wstring& name) {
    if (name.empty()) return true;
    static const wchar_t* kNoise[] = {
        L"Enumerator", L"Adapter", L"Radio", L"Protocol", L"Transport",
        L"RFCOMM", L"Avrcp", L"Intel(R) Wireless Bluetooth", L"Generic Bluetooth",
        L"Microsoft Bluetooth", L"Personal Area"
    };
    for (const wchar_t* pat : kNoise) {
        if (wcsstr(name.c_str(), pat) != nullptr) return true;
    }
    return false;
}

std::vector<BluetoothDeviceSnapshot> ScanBluetoothDevices() {
    std::vector<BluetoothDeviceSnapshot> result;
    using GetDevPropFn = BOOL(WINAPI*)(HDEVINFO, PSP_DEVINFO_DATA, const LocalDevPropKey*, ULONG*, PBYTE, DWORD, PDWORD, DWORD);
    HMODULE hSetup = GetModuleHandleW(L"setupapi.dll");
    auto fnGetProp = hSetup ? reinterpret_cast<GetDevPropFn>(GetProcAddress(hSetup, "SetupDiGetDevicePropertyW")) : nullptr;

    HDEVINFO hInfo = SetupDiGetClassDevsW(&kGuidDevClassBluetooth, nullptr, nullptr, DIGCF_PRESENT);
    if (hInfo == INVALID_HANDLE_VALUE) return result;

    SP_DEVINFO_DATA dd = {};
    dd.cbSize = sizeof(dd);
    std::unordered_map<std::wstring, BluetoothDeviceSnapshot> byName;

    for (DWORD i = 0; SetupDiEnumDeviceInfo(hInfo, i, &dd); ++i) {
        wchar_t buf[256] = {};
        if (!SetupDiGetDeviceRegistryPropertyW(hInfo, &dd, SPDRP_FRIENDLYNAME, nullptr, reinterpret_cast<PBYTE>(buf), sizeof(buf), nullptr)) {
            SetupDiGetDeviceRegistryPropertyW(hInfo, &dd, SPDRP_DEVICEDESC, nullptr, reinterpret_cast<PBYTE>(buf), sizeof(buf), nullptr);
        }
        std::wstring name = buf;
        if (IsBluetoothSystemNoise(name)) continue;
        size_t p = name.find(L" Hands-Free"); if (p != std::wstring::npos) name = name.substr(0, p);
        p = name.find(L" Avrcp"); if (p != std::wstring::npos) name = name.substr(0, p);
        if (name.empty()) continue;

        bool conn = false;
        int bat = -1;
        if (fnGetProp) {
            ULONG pt = 0;
            BYTE bv = 0, btv = 0;
            if (fnGetProp(hInfo, &dd, &kDevPkeyIsConnected, &pt, &bv, sizeof(bv), nullptr, 0)) conn = (bv != 0);
            if (fnGetProp(hInfo, &dd, &kDevPkeyBtBattery, &pt, &btv, sizeof(btv), nullptr, 0) && btv <= 100) bat = static_cast<int>(btv);
        }
        auto& e = byName[name];
        e.id = name; e.name = name;
        if (conn) e.connected = true;
        if (bat >= 0) e.battery = bat;
    }
    SetupDiDestroyDeviceInfoList(hInfo);
    for (auto& kv : byName) result.push_back(kv.second);
    return result;
}

inline ULONGLONG FileTimeToU64(const FILETIME& ft) {
    return (static_cast<ULONGLONG>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
}

DWORD WINAPI SystemMonitorThreadProc(LPVOID) {
    BrightnessBackend brightness;

    bool initDone = false;
    HKL lastHkl = nullptr;
    bool lastCaps = (GetKeyState(VK_CAPITAL) & 1) != 0;
    bool lastNum = (GetKeyState(VK_NUMLOCK) & 1) != 0;
    bool lastScroll = (GetKeyState(VK_SCROLL) & 1) != 0;
    bool lastMicActive = false, lastCamActive = false;
    std::wstring lastMicApp, lastCamApp;

    int lastBrightness = 100, initB = 100;
    BrightnessMode bMode = brightness.Detect(initB);
    bool brightSupported = (bMode != BrightnessMode::None);
    bool isLaptop = (bMode == BrightnessMode::LaptopIoctl);
    if (brightSupported) lastBrightness = initB;

    {
        std::lock_guard<std::mutex> lock(g_sysMutex);
        g_sys.brightnessSupported = brightSupported;
        g_sys.brightnessIsLaptop = isLaptop;
        if (brightSupported) g_sys.brightnessLevel = static_cast<float>(lastBrightness) / 100.0f;
    }

    std::unordered_map<std::wstring, bool> btPrev;
    {
        auto devs = ScanBluetoothDevices();
        std::lock_guard<std::mutex> lock(g_sysMutex);
        g_sys.connectedBtDevices.clear();
        for (const auto& d : devs) {
            btPrev[d.name] = d.connected;
            if (d.connected) g_sys.connectedBtDevices.push_back(d);
        }
    }

    FILETIME prevIdle = {}, prevKernel = {}, prevUser = {};
    GetSystemTimes(&prevIdle, &prevKernel, &prevUser);

    // Dynamic iphlpapi.dll loader for live Network Speed
    using GetIfTableFn = DWORD(WINAPI*)(PMIB_IFTABLE, PULONG, BOOL);
    HMODULE hIphlp = LoadLibraryExW(L"iphlpapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    auto fnGetIfTable = hIphlp ? reinterpret_cast<GetIfTableFn>(GetProcAddress(hIphlp, "GetIfTable")) : nullptr;
    std::unordered_map<DWORD, std::pair<DWORD, DWORD>> prevIfOctets;
    bool prevNetValid = false;

    // Dynamic NVML loader for live NVIDIA GPU telemetry (64-bit only; absolute system paths only)
    struct NvmlUtil { unsigned int gpu; unsigned int memory; };
    struct NvmlMem  { unsigned long long total; unsigned long long free; unsigned long long used; };
    using NvmlInitFn    = int(*)(void);
    using NvmlShutFn    = int(*)(void);
    using NvmlGetDevFn  = int(*)(unsigned int, void**);
    using NvmlNameFn    = int(*)(void*, char*, unsigned int);
    using NvmlUtilFn    = int(*)(void*, NvmlUtil*);
    using NvmlMemFn     = int(*)(void*, NvmlMem*);
    using NvmlTempFn    = int(*)(void*, unsigned int, unsigned int*);
    using NvmlPowerFn   = int(*)(void*, unsigned int*);

    HMODULE hNvml = nullptr;
#ifdef _WIN64
    {
        wchar_t nvPath[MAX_PATH] = {};
        if (ExpandEnvironmentStringsW(L"%SystemRoot%\\System32\\nvml.dll", nvPath, MAX_PATH) > 0) {
            hNvml = LoadLibraryExW(nvPath, nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
        }
        if (!hNvml && ExpandEnvironmentStringsW(L"%ProgramW6432%\\NVIDIA Corporation\\NVSMI\\nvml.dll", nvPath, MAX_PATH) > 0) {
            hNvml = LoadLibraryExW(nvPath, nullptr, LOAD_WITH_ALTERED_SEARCH_PATH);
        }
    }
#endif
    void* nvDev = nullptr;
    NvmlShutFn fnNvShut = nullptr;
    NvmlUtilFn fnNvUtil = nullptr;
    NvmlMemFn  fnNvMem  = nullptr;
    NvmlTempFn fnNvTemp = nullptr;
    NvmlPowerFn fnNvPow = nullptr;
    std::wstring detectedGpuName;
    if (hNvml) {
        auto fnInit   = reinterpret_cast<NvmlInitFn>(GetProcAddress(hNvml, "nvmlInit_v2"));
        if (!fnInit) fnInit = reinterpret_cast<NvmlInitFn>(GetProcAddress(hNvml, "nvmlInit"));
        fnNvShut      = reinterpret_cast<NvmlShutFn>(GetProcAddress(hNvml, "nvmlShutdown"));
        auto fnGetDev = reinterpret_cast<NvmlGetDevFn>(GetProcAddress(hNvml, "nvmlDeviceGetHandleByIndex_v2"));
        if (!fnGetDev) fnGetDev = reinterpret_cast<NvmlGetDevFn>(GetProcAddress(hNvml, "nvmlDeviceGetHandleByIndex"));
        auto fnName   = reinterpret_cast<NvmlNameFn>(GetProcAddress(hNvml, "nvmlDeviceGetName"));
        fnNvUtil      = reinterpret_cast<NvmlUtilFn>(GetProcAddress(hNvml, "nvmlDeviceGetUtilizationRates"));
        fnNvMem       = reinterpret_cast<NvmlMemFn>(GetProcAddress(hNvml, "nvmlDeviceGetMemoryInfo"));
        fnNvTemp      = reinterpret_cast<NvmlTempFn>(GetProcAddress(hNvml, "nvmlDeviceGetTemperature"));
        fnNvPow       = reinterpret_cast<NvmlPowerFn>(GetProcAddress(hNvml, "nvmlDeviceGetPowerUsage"));
        if (fnInit && fnGetDev && fnInit() == 0 && fnGetDev(0, &nvDev) == 0 && nvDev) {
            if (fnName) {
                char nb[96] = {};
                if (fnName(nvDev, nb, sizeof(nb)) == 0) detectedGpuName = Utf8ToWide(nb);
            }
        } else {
            nvDev = nullptr;
        }
    }
    if (detectedGpuName.empty()) {
        DISPLAY_DEVICEW dd = {};
        dd.cb = sizeof(dd);
        if (EnumDisplayDevicesW(nullptr, 0, &dd, 0) && dd.DeviceString[0]) {
            detectedGpuName = dd.DeviceString;
        }
    }
    DWORD tickDisks = 0;
    DWORD lastDriveMask = 0;
    uint32_t cachedUsbBusMask = 0;
    std::vector<DiskDriveInfo> cachedDisks;

    // Downloads folder watcher using KnownFolderPath + FindFirstChangeNotificationW (event-driven!)
    std::wstring dlDir = GetKnownFolderPathSafe(kFolderIdDownloads, L"%USERPROFILE%\\Downloads");
    HANDLE hDlChange = INVALID_HANDLE_VALUE;
    if (!dlDir.empty()) {
        hDlChange = FindFirstChangeNotificationW(
            dlDir.c_str(), FALSE,
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE);
    }
    bool wasDlActive = false;
    uint64_t prevDlBytes = 0;
    std::wstring prevDlFile;
    std::unordered_set<std::wstring> knownDlFiles;
    bool knownDlInit = false;

    DWORD tickBright = GetTickCount();
    DWORD tickPrivacy = GetTickCount() - 1900;
    DWORD tickBt = GetTickCount();
    DWORD tickPerf = GetTickCount();
    DWORD tickBat = GetTickCount();

    while (!g_stopRequested.load()) {
        DWORD now = GetTickCount();
        HWND hwnd = g_overlayHwnd.load();
        ModSettings cfg = GetSettingsSnapshot();

        int reqB = g_pendingBrightnessSet.exchange(-1);
        if (reqB >= 0 && brightSupported) {
            if (brightness.SetCurrent(reqB)) {
                lastBrightness = reqB;
                std::lock_guard<std::mutex> lock(g_sysMutex);
                g_sys.brightnessLevel = static_cast<float>(reqB) / 100.0f;
            }
        }

        if (cfg.enableKeyboardHud) {
            HWND fg = GetForegroundWindow();
            if (fg) {
                HKL hkl = GetKeyboardLayout(GetWindowThreadProcessId(fg, nullptr));
                if (hkl && hkl != lastHkl) {
                    bool notify = initDone && (lastHkl != nullptr);
                    lastHkl = hkl;
                    LCID lcid = MAKELCID(LOWORD(reinterpret_cast<UINT_PTR>(hkl)), SORT_DEFAULT);
                    wchar_t iso[16] = L"EN", fullName[64] = L"English";
                    if (GetLocaleInfoW(lcid, LOCALE_SISO639LANGNAME, iso, 16) > 0) {
                        for (wchar_t* p = iso; *p; ++p) if (*p >= L'a' && *p <= L'z') *p = static_cast<wchar_t>(*p - L'a' + L'A');
                    }
                    GetLocaleInfoW(lcid, LOCALE_SNATIVELANGNAME, fullName, 64);
                    if (fullName[0] >= L'a' && fullName[0] <= L'z') fullName[0] = static_cast<wchar_t>(fullName[0] - L'a' + L'A');
                    {
                        std::lock_guard<std::mutex> lock(g_sysMutex);
                        g_sys.layoutCode = iso;
                        g_sys.layoutName = fullName;
                    }
                    if (notify && hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_LAYOUT_CHANGED, 0);
                }
            }

            bool caps = (GetKeyState(VK_CAPITAL) & 1) != 0;
            bool num = (GetKeyState(VK_NUMLOCK) & 1) != 0;
            bool scr = (GetKeyState(VK_SCROLL) & 1) != 0;
            auto notifyLock = [&](const wchar_t* name, bool st) {
                {
                    std::lock_guard<std::mutex> lock(g_sysMutex);
                    g_sys.lastLockName = name;
                    g_sys.lastLockState = st;
                }
                if (initDone && hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_LOCK_KEY_CHANGED, 0);
            };
            if (caps != lastCaps) { lastCaps = caps; notifyLock(L"Caps Lock", caps); }
            if (num != lastNum) { lastNum = num; notifyLock(L"Num Lock", num); }
            if (scr != lastScroll) { lastScroll = scr; notifyLock(L"Scroll Lock", scr); }
        }

        if (cfg.enableBrightnessHud && brightSupported && isLaptop && (now - tickBright >= 500)) {
            tickBright = now;
            int curB = 0;
            if (brightness.QueryCurrent(curB) && curB != lastBrightness) {
                lastBrightness = curB;
                {
                    std::lock_guard<std::mutex> lock(g_sysMutex);
                    g_sys.brightnessLevel = static_cast<float>(curB) / 100.0f;
                }
                if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_BRIGHTNESS_CHANGED, 0);
            }
        }

        if (cfg.enablePrivacyIndicators && (now - tickPrivacy >= 2000)) {
            tickPrivacy = now;
            std::wstring mApp, cApp;
            bool mAct = QueryCapabilityActive(L"microphone", mApp);
            bool cAct = QueryCapabilityActive(L"webcam", cApp);
            if (mAct != lastMicActive || cAct != lastCamActive || mApp != lastMicApp || cApp != lastCamApp) {
                bool newAct = (!lastMicActive && mAct) || (!lastCamActive && cAct);
                lastMicActive = mAct; lastCamActive = cAct; lastMicApp = mApp; lastCamApp = cApp;
                {
                    std::lock_guard<std::mutex> lock(g_sysMutex);
                    g_sys.micActive = mAct; g_sys.camActive = cAct; g_sys.micApp = mApp; g_sys.camApp = cApp;
                }
                if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_PRIVACY_CHANGED, newAct ? 1 : 0);
            }
        }

        bool btForced = g_btRescanRequested.exchange(false);
        if (cfg.enableBluetoothHud && (btForced || (now - tickBt >= 6000))) {
            if (btForced && WaitStopMs(450)) break;
            tickBt = GetTickCount();
            auto devs = ScanBluetoothDevices();
            std::wstring cName; bool cConn = false; int cBat = -1; bool found = false;
            {
                std::lock_guard<std::mutex> lock(g_sysMutex);
                g_sys.connectedBtDevices.clear();
                for (const auto& d : devs) {
                    if (d.connected) g_sys.connectedBtDevices.push_back(d);
                    auto it = btPrev.find(d.name);
                    bool prev = (it != btPrev.end()) ? it->second : false;
                    if (d.connected != prev && !found) { cName = d.name; cConn = d.connected; cBat = d.battery; found = true; }
                    btPrev[d.name] = d.connected;
                }
                if (found) { g_sys.lastBtName = cName; g_sys.lastBtConnected = cConn; g_sys.lastBtBattery = cBat; }
            }
            if (found && initDone && hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_BLUETOOTH_CHANGED, 0);
        }

        if (now - tickPerf >= 1000) {
            tickPerf = now;
            FILETIME idle = {}, kern = {}, usr = {};
            float cpu = 0.0f;
            if (GetSystemTimes(&idle, &kern, &usr)) {
                ULONGLONG dIdle = FileTimeToU64(idle) - FileTimeToU64(prevIdle);
                ULONGLONG dTot = (FileTimeToU64(kern) - FileTimeToU64(prevKernel)) + (FileTimeToU64(usr) - FileTimeToU64(prevUser));
                if (dTot > 0) cpu = ClampF(1.0f - static_cast<float>(dIdle) / static_cast<float>(dTot), 0.0f, 1.0f);
                prevIdle = idle; prevKernel = kern; prevUser = usr;
            }
            MEMORYSTATUSEX ms = {};
            ms.dwLength = sizeof(ms);
            float ram = 0.0f, ramUsed = 0.0f, ramTotal = 0.0f;
            if (GlobalMemoryStatusEx(&ms)) {
                ram = ClampF(static_cast<float>(ms.dwMemoryLoad) / 100.0f, 0.0f, 1.0f);
                constexpr double kGb = 1024.0 * 1024.0 * 1024.0;
                ramTotal = static_cast<float>(static_cast<double>(ms.ullTotalPhys) / kGb);
                ramUsed  = static_cast<float>(static_cast<double>(ms.ullTotalPhys - ms.ullAvailPhys) / kGb);
            }

            // Live Network Speed via GetIfTable (MIB_IFTABLE / MIB_IFROW)
            double netDown = 0.0, netUp = 0.0;
            if (fnGetIfTable) {
                ULONG bufSz = 0;
                if (fnGetIfTable(nullptr, &bufSz, FALSE) == ERROR_INSUFFICIENT_BUFFER && bufSz > 0 && bufSz < 4 * 1024 * 1024) {
                    std::vector<BYTE> tblBuf(bufSz);
                    auto* tbl = reinterpret_cast<PMIB_IFTABLE>(tblBuf.data());
                    if (fnGetIfTable(tbl, &bufSz, FALSE) == NO_ERROR) {
                        uint64_t deltaIn = 0, deltaOut = 0;
                        std::unordered_map<DWORD, std::pair<DWORD, DWORD>> curIfOctets;
                        for (DWORD i = 0; i < tbl->dwNumEntries; ++i) {
                            const MIB_IFROW& row = tbl->table[i];
                            if (row.dwOperStatus < 4) continue; // Only Connected / Operational
                            if (row.dwType == 24) continue;     // Skip Software Loopback

                            // Track physical Ethernet (6) and Wi-Fi (71) interfaces to avoid double-counting virtual filters
                            if (row.dwType == 6 || row.dwType == 71) {
                                curIfOctets[row.dwIndex] = { row.dwInOctets, row.dwOutOctets };
                                if (prevNetValid) {
                                    auto it = prevIfOctets.find(row.dwIndex);
                                    if (it != prevIfOctets.end()) {
                                        deltaIn  += static_cast<uint32_t>(row.dwInOctets  - it->second.first);
                                        deltaOut += static_cast<uint32_t>(row.dwOutOctets - it->second.second);
                                    }
                                }
                            }
                        }
                        prevIfOctets = std::move(curIfOctets);
                        if (prevNetValid) {
                            netDown = static_cast<double>(deltaIn);
                            netUp   = static_cast<double>(deltaOut);
                        }
                        prevNetValid = true;
                    }
                }
            }

            // Event-driven Browser Downloads watcher (only enumerates on directory change or active transfer!)
            bool dlAct = wasDlActive;
            std::wstring dlName = prevDlFile;
            uint64_t dlSz = prevDlBytes;
            double dlSpd = 0.0;
            bool dlJustFinished = false;
            std::wstring doneName, donePath;
            uint64_t doneSz = 0;

            bool dlChanged = false;
            if (hDlChange != INVALID_HANDLE_VALUE && WaitForSingleObject(hDlChange, 0) == WAIT_OBJECT_0) {
                dlChanged = true;
                while (FindNextChangeNotification(hDlChange) && WaitForSingleObject(hDlChange, 0) == WAIT_OBJECT_0) {}
            }

            if (!dlDir.empty() && (!knownDlInit || dlChanged || wasDlActive)) {
                dlAct = false;
                dlName.clear();
                dlSz = 0;
                WIN32_FIND_DATAW fd = {};
                HANDLE hFind = FindFirstFileW((dlDir + L"\\*").c_str(), &fd);
                if (hFind != INVALID_HANDLE_VALUE) {
                    ULONGLONG newestTime = 0;
                    std::wstring newestName;
                    uint64_t newestSz = 0;
                    ULONGLONG nowFt = static_cast<ULONGLONG>(GetUtcNow100ns());

                    do {
                        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
                        std::wstring fn(fd.cFileName);
                        if (fn.empty() || fn[0] == L'.') continue;
                        uint64_t fsz = (static_cast<uint64_t>(fd.nFileSizeHigh) << 32) | fd.nFileSizeLow;

                        auto endsWithI = [](const std::wstring& s, const wchar_t* suf) -> bool {
                            size_t sl = wcslen(suf);
                            return s.size() > sl && _wcsicmp(s.c_str() + s.size() - sl, suf) == 0;
                        };

                        if (endsWithI(fn, L".crdownload") || endsWithI(fn, L".part") || endsWithI(fn, L".opdownload")) {
                            dlAct = true;
                            dlName = fn;
                            size_t dot = dlName.rfind(L'.');
                            if (dot != std::wstring::npos && dot > 1) dlName.resize(dot);
                            dlSz = fsz;
                        } else if (!endsWithI(fn, L".tmp") && !endsWithI(fn, L".ini")) {
                            if (!knownDlInit) {
                                knownDlFiles.insert(fn);
                            } else if (fsz > 0 && knownDlFiles.find(fn) == knownDlFiles.end()) {
                                knownDlFiles.insert(fn);
                                ULONGLONG wt = FileTimeToU64(fd.ftLastWriteTime);
                                if (wt >= newestTime) {
                                    newestTime = wt;
                                    newestName = fn;
                                    newestSz = fsz;
                                }
                            } else {
                                ULONGLONG wt = FileTimeToU64(fd.ftLastWriteTime);
                                if (nowFt > wt && (nowFt - wt) < 120000000ULL && wt > newestTime && wasDlActive) {
                                    newestTime = wt;
                                    newestName = fn;
                                    newestSz = fsz;
                                }
                            }
                        }
                    } while (FindNextFileW(hFind, &fd));
                    FindClose(hFind);
                    knownDlInit = true;

                    if (dlAct) {
                        if (dlName == prevDlFile && dlSz >= prevDlBytes) dlSpd = static_cast<double>(dlSz - prevDlBytes);
                        prevDlFile = dlName;
                        prevDlBytes = dlSz;
                    } else if (!newestName.empty()) {
                        dlJustFinished = true;
                        doneName = newestName;
                        donePath = dlDir + L"\\" + newestName;
                        doneSz = newestSz;
                        prevDlFile.clear();
                        prevDlBytes = 0;
                    }
                    wasDlActive = dlAct;
                }
            }

            // Live GPU Telemetry (NVML)
            bool gpuOk = false;
            float gpuUse = 0.0f, vramUsed = 0.0f, vramTot = 0.0f;
            int gpuT = -1, gpuW = -1;
            if (nvDev) {
                gpuOk = true;
                if (fnNvUtil) {
                    NvmlUtil u = {};
                    if (fnNvUtil(nvDev, &u) == 0) gpuUse = ClampF(static_cast<float>(u.gpu) / 100.0f, 0.0f, 1.0f);
                }
                if (fnNvMem) {
                    NvmlMem m = {};
                    if (fnNvMem(nvDev, &m) == 0 && m.total > 0) {
                        constexpr double kGb = 1024.0 * 1024.0 * 1024.0;
                        vramTot  = static_cast<float>(static_cast<double>(m.total) / kGb);
                        vramUsed = static_cast<float>(static_cast<double>(m.used)  / kGb);
                    }
                }
                if (fnNvTemp) {
                    unsigned int t = 0;
                    if (fnNvTemp(nvDev, 0, &t) == 0) gpuT = static_cast<int>(t);
                }
                if (fnNvPow) {
                    unsigned int mw = 0;
                    if (fnNvPow(nvDev, &mw) == 0) gpuW = static_cast<int>(mw / 1000u);
                }
            }

            // Logical Disks: event-driven via WM_DEVICECHANGE / drive bitmask change, or every 15s for free space
            bool diskForced = g_diskRescanRequested.exchange(false);
            DWORD curMask = GetLogicalDrives();
            bool maskChanged = (curMask != lastDriveMask);
            if (tickDisks == 0 || diskForced || maskChanged || (now - tickDisks >= 15000)) {
                tickDisks = now;
                cachedDisks.clear();
                auto isDriveUsbBus = [](wchar_t letter) -> bool {
                    wchar_t volPath[16] = {};
                    swprintf_s(volPath, L"\\\\.\\%c:", letter);
                    HANDLE h = CreateFileW(volPath, 0, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING, 0, nullptr);
                    if (h == INVALID_HANDLE_VALUE) return false;
                    struct LocalStoragePropQuery { DWORD propId; DWORD queryType; BYTE extra[1]; } q = { 0, 0, { 0 } };
                    BYTE outBuf[1024] = {};
                    DWORD br = 0;
                    bool isUsb = false;
                    constexpr DWORD kIoctlStorageQueryProperty = 0x002D1400;
                    if (DeviceIoControl(h, kIoctlStorageQueryProperty, &q, sizeof(q), outBuf, sizeof(outBuf), &br, nullptr) && br >= 32) {
                        DWORD busType = *reinterpret_cast<const DWORD*>(outBuf + 28);
                        if (busType == 7) isUsb = true;
                    }
                    CloseHandle(h);
                    return isUsb;
                };
                if (maskChanged || diskForced) {
                    cachedUsbBusMask = 0;
                    for (int d = 0; d < 26; ++d) {
                        if (!(curMask & (1u << d))) continue;
                        wchar_t letter = static_cast<wchar_t>(L'A' + d);
                        wchar_t root[4] = { letter, L':', L'\\', L'\0' };
                        UINT dt = GetDriveTypeW(root);
                        if (dt == DRIVE_REMOVABLE || (dt == DRIVE_FIXED && isDriveUsbBus(letter))) {
                            cachedUsbBusMask |= (1u << d);
                        }
                    }
                    lastDriveMask = curMask;
                }
                for (int d = 0; d < 26 && cachedDisks.size() < 8; ++d) {
                    if (!(curMask & (1u << d))) continue;
                    wchar_t letter = static_cast<wchar_t>(L'A' + d);
                    wchar_t root[4] = { letter, L':', L'\\', L'\0' };
                    UINT dt = GetDriveTypeW(root);
                    if (dt != DRIVE_FIXED && dt != DRIVE_REMOVABLE) continue;
                    ULARGE_INTEGER avail = {}, tot = {}, fr = {};
                    if (!GetDiskFreeSpaceExW(root, &avail, &tot, &fr) || tot.QuadPart == 0) continue;
                    wchar_t lbl[64] = {}, fs[32] = {};
                    GetVolumeInformationW(root, lbl, 64, nullptr, nullptr, nullptr, fs, 32);
                    constexpr double kGb = 1024.0 * 1024.0 * 1024.0;
                    bool usbBus = (cachedUsbBusMask & (1u << d)) != 0;
                    DiskDriveInfo di;
                    di.letter = letter;
                    di.label = lbl[0] ? lbl : (usbBus ? LText(L"USB Drive", L"USB-диск") : LText(L"Local Disk", L"Локальный"));
                    di.fsName = fs;
                    di.totalGb = static_cast<double>(tot.QuadPart) / kGb;
                    di.freeGb  = static_cast<double>(fr.QuadPart) / kGb;
                    di.usedFrac = ClampF(static_cast<float>((di.totalGb - di.freeGb) / di.totalGb), 0.0f, 1.0f);
                    di.isUsbOrRemovable = usbBus;
                    cachedDisks.push_back(std::move(di));
                }
            }

            {
                std::lock_guard<std::mutex> lock(g_sysMutex);
                g_sys.cpuUsage = cpu;
                g_sys.ramUsage = ram;
                g_sys.ramUsedGb = ramUsed;
                g_sys.ramTotalGb = ramTotal;
                g_sys.gpuValid = gpuOk;
                g_sys.gpuName = detectedGpuName;
                g_sys.gpuUsage = gpuUse;
                g_sys.gpuTempC = gpuT;
                g_sys.gpuVramUsedGb = vramUsed;
                g_sys.gpuVramTotalGb = vramTot;
                g_sys.gpuPowerW = gpuW;
                g_sys.disks = cachedDisks;
                g_sys.netDownBps = netDown;
                g_sys.netUpBps = netUp;
                g_sys.dlActive = dlAct;
                g_sys.dlFileName = dlName;
                g_sys.dlBytes = dlSz;
                g_sys.dlSpeedBps = dlSpd;
                if (dlJustFinished) {
                    g_sys.lastDoneDlName = doneName;
                    g_sys.lastDoneDlPath = donePath;
                    g_sys.lastDoneDlBytes = doneSz;
                }
            }
            if (dlJustFinished && hwnd && IsWindow(hwnd)) {
                PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_DOWNLOAD_DONE, 0);
            }
        }

        if (cfg.enableBatteryHud && (now - tickBat >= 20000)) {
            tickBat = now;
            if (initDone && hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_BATTERY_POLL, 0);
        }

        initDone = true;
        if (g_sysWakeEvent && g_stopEvent) {
            HANDLE waits[2] = { g_sysWakeEvent, g_stopEvent };
            WaitForMultipleObjects(2, waits, FALSE, 150);
        } else {
            WaitStopMs(150);
        }
    }
    if (hDlChange != INVALID_HANDLE_VALUE) FindCloseChangeNotification(hDlChange);
    if (nvDev && fnNvShut) fnNvShut();
    if (hNvml) FreeLibrary(hNvml);
    if (hIphlp) FreeLibrary(hIphlp);
    return 0;
}

// ============================================================================
// Windows Toast Notification Listener (Native Win32 UI Automation — zero UWP!)
// ============================================================================
struct ToastEnumCtx {
    HWND found = nullptr;
};

static BOOL CALLBACK EnumToastWindowProc(HWND hwnd, LPARAM lp) {
    if (!IsWindowVisible(hwnd)) return TRUE;
    wchar_t cls[64] = {};
    if (GetClassNameW(hwnd, cls, 64) <= 0) return TRUE;
    if (wcscmp(cls, L"Windows.UI.Core.CoreWindow") != 0) return TRUE;

    wchar_t title[128] = {};
    if (GetWindowTextW(hwnd, title, 128) <= 0) return TRUE;
    // Explicitly exclude Notification Center / Action Center panels!
    if (wcsstr(title, L"Center") != nullptr || wcsstr(title, L"center") != nullptr ||
        wcsstr(title, L"Центр") != nullptr || wcsstr(title, L"центр") != nullptr) {
        return TRUE;
    }
    if (wcsstr(title, L"уведомлени") == nullptr && wcsstr(title, L"Уведомлени") == nullptr &&
        wcsstr(title, L"Notification") == nullptr && wcsstr(title, L"notification") == nullptr) {
        return TRUE;
    }

    // Restrict to compact toast banner geometry (excludes tall Notification Center sidebars)
    RECT rc = {};
    if (!GetWindowRect(hwnd, &rc)) return TRUE;
    int ww = rc.right - rc.left;
    int wh = rc.bottom - rc.top;
    HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    int monH = 1080;
    if (hMon && GetMonitorInfoW(hMon, &mi)) monH = mi.rcMonitor.bottom - mi.rcMonitor.top;
    if (ww < 180 || ww > 900 || wh < 40 || wh > 520 || wh > (monH * 45) / 100) return TRUE;

    // Verify owner process is ShellExperienceHost.exe (Windows toast host)
    DWORD pid = 0;
    GetWindowThreadProcessId(hwnd, &pid);
    if (pid == 0) return TRUE;
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) return TRUE;
    wchar_t imgPath[MAX_PATH] = {};
    DWORD sz = MAX_PATH;
    bool isShellHost = false;
    if (QueryFullProcessImageNameW(hProc, 0, imgPath, &sz) && sz > 0) {
        const wchar_t* base = wcsrchr(imgPath, L'\\');
        base = base ? (base + 1) : imgPath;
        isShellHost = (_wcsicmp(base, L"ShellExperienceHost.exe") == 0);
    }
    CloseHandle(hProc);
    if (!isShellHost) return TRUE;

    auto* ctx = reinterpret_cast<ToastEnumCtx*>(lp);
    ctx->found = hwnd;
    return FALSE;
}

static bool ExtractIconToPbgra(HICON hIcon, int size, std::vector<BYTE>& outPx, int& outW, int& outH) {
    if (!hIcon || size <= 0) return false;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;

    void* bits = nullptr;
    HDC sdc = GetDC(nullptr);
    HDC mdc = CreateCompatibleDC(sdc);
    if (sdc) ReleaseDC(nullptr, sdc);
    if (!mdc) return false;

    HBITMAP hBmp = CreateDIBSection(mdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (!hBmp || !bits) {
        if (hBmp) DeleteObject(hBmp);
        DeleteDC(mdc);
        return false;
    }
    memset(bits, 0, static_cast<size_t>(size) * static_cast<size_t>(size) * 4);
    HGDIOBJ old = SelectObject(mdc, hBmp);
    DrawIconEx(mdc, 0, 0, hIcon, size, size, 0, nullptr, DI_NORMAL);
    SelectObject(mdc, old);

    std::vector<BYTE> px(static_cast<size_t>(size) * static_cast<size_t>(size) * 4);
    memcpy(px.data(), bits, px.size());
    DeleteObject(hBmp);
    DeleteDC(mdc);

    bool anyAlpha = false, anyColor = false;
    for (size_t i = 0; i < px.size(); i += 4) {
        if (px[i + 3] > 0) anyAlpha = true;
        if (px[i] > 0 || px[i + 1] > 0 || px[i + 2] > 0) anyColor = true;
    }
    if (!anyColor && !anyAlpha) return false;
    if (!anyAlpha) {
        for (size_t i = 0; i < px.size(); i += 4) {
            px[i + 3] = (px[i] > 0 || px[i + 1] > 0 || px[i + 2] > 0) ? 255 : 0;
        }
    } else {
        // Premultiply RGB by Alpha for Direct2D PREMULTIPLIED bitmap
        for (size_t i = 0; i < px.size(); i += 4) {
            BYTE a = px[i + 3];
            px[i]     = static_cast<BYTE>((static_cast<unsigned int>(px[i])     * a + 127) / 255);
            px[i + 1] = static_cast<BYTE>((static_cast<unsigned int>(px[i + 1]) * a + 127) / 255);
            px[i + 2] = static_cast<BYTE>((static_cast<unsigned int>(px[i + 2]) * a + 127) / 255);
        }
    }
    outPx = std::move(px);
    outW = size;
    outH = size;
    return true;
}

static bool ExtractFileIconPbgra(const std::wstring& path, std::vector<BYTE>& outPx, int& outW, int& outH) {
    SHFILEINFOW sfi = {};
    if (!SHGetFileInfoW(path.c_str(), 0, &sfi, sizeof(sfi), SHGFI_ICON | SHGFI_LARGEICON) || !sfi.hIcon) {
        return false;
    }
    bool ok = ExtractIconToPbgra(sfi.hIcon, 32, outPx, outW, outH);
    DestroyIcon(sfi.hIcon);
    return ok;
}

static std::wstring NormalizeAppKey(const std::wstring& raw) {
    std::wstring low = raw;
    CharLowerBuffW(low.data(), static_cast<DWORD>(low.size()));
    std::wstring out;
    for (wchar_t c : low) {
        if ((c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') || (c >= 0x0430 && c <= 0x044F)) {
            out.push_back(c);
        }
    }
    return out;
}

static bool SearchStartMenuLnkIcon(const std::wstring& dir, const std::wstring& appKey, int depth,
                                   std::vector<BYTE>& outPx, int& outW, int& outH) {
    if (depth > 2 || appKey.size() < 3) return false;
    WIN32_FIND_DATAW fd = {};
    HANDLE hFind = FindFirstFileW((dir + L"\\*").c_str(), &fd);
    if (hFind == INVALID_HANDLE_VALUE) return false;
    bool found = false;
    do {
        if (wcscmp(fd.cFileName, L".") == 0 || wcscmp(fd.cFileName, L"..") == 0) continue;
        std::wstring full = dir + L"\\" + fd.cFileName;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (SearchStartMenuLnkIcon(full, appKey, depth + 1, outPx, outW, outH)) { found = true; break; }
        } else {
            std::wstring fn(fd.cFileName);
            if (fn.size() > 4 && _wcsicmp(fn.c_str() + fn.size() - 4, L".lnk") == 0) {
                std::wstring stemKey = NormalizeAppKey(fn.substr(0, fn.size() - 4));
                if (stemKey.size() >= 3 && (stemKey.find(appKey) != std::wstring::npos || appKey.find(stemKey) != std::wstring::npos)) {
                    if (ExtractFileIconPbgra(full, outPx, outW, outH)) { found = true; break; }
                }
            }
        }
    } while (FindNextFileW(hFind, &fd));
    FindClose(hFind);
    return found;
}

static bool ResolveAppIconPbgra(const std::wstring& appName, HWND toastHwnd, IUIAutomation* uia,
                                IUIAutomationElement* root, std::vector<BYTE>& outPx, int& outW, int& outH) {
    static std::unordered_map<std::wstring, std::tuple<std::vector<BYTE>, int, int>> s_rawIconCache;
    std::wstring key = NormalizeAppKey(appName);
    if (!key.empty()) {
        auto it = s_rawIconCache.find(key);
        if (it != s_rawIconCache.end()) {
            outPx = std::get<0>(it->second);
            outW  = std::get<1>(it->second);
            outH  = std::get<2>(it->second);
            return !outPx.empty();
        }
    }

    auto matchAlias = [&](const std::wstring& exeKey) -> bool {
        if (exeKey.size() < 3 || key.size() < 3) return false;
        if (exeKey == key || exeKey.find(key) != std::wstring::npos || key.find(exeKey) != std::wstring::npos) return true;
        if (key.find(L"chrome") != std::wstring::npos && exeKey == L"chrome") return true;
        if (key.find(L"edge") != std::wstring::npos && exeKey == L"msedge") return true;
        if ((key.find(L"yandex") != std::wstring::npos || key.find(L"яндекс") != std::wstring::npos) && exeKey == L"browser") return true;
        if (key.find(L"ayugram") != std::wstring::npos && exeKey.find(L"ayugram") != std::wstring::npos) return true;
        if (key.find(L"telegram") != std::wstring::npos && exeKey.find(L"telegram") != std::wstring::npos) return true;
        if (key.find(L"discord") != std::wstring::npos && exeKey.find(L"discord") != std::wstring::npos) return true;
        if (key.find(L"armoury") != std::wstring::npos && exeKey.find(L"armoury") != std::wstring::npos) return true;
        if (key.find(L"vscode") != std::wstring::npos && exeKey == L"code") return true;
        return false;
    };

    bool ok = false;

    // Priority 1: Running Processes (.exe icon via SHGetFileInfoW)
    if (!key.empty()) {
        HANDLE hSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (hSnap != INVALID_HANDLE_VALUE) {
            PROCESSENTRY32W pe = {};
            pe.dwSize = sizeof(pe);
            if (Process32FirstW(hSnap, &pe)) {
                do {
                    std::wstring exe(pe.szExeFile);
                    if (exe.size() > 4 && _wcsicmp(exe.c_str() + exe.size() - 4, L".exe") == 0) exe.resize(exe.size() - 4);
                    std::wstring exeKey = NormalizeAppKey(exe);
                    if (matchAlias(exeKey)) {
                        HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pe.th32ProcessID);
                        if (hProc) {
                            wchar_t imgPath[MAX_PATH] = {};
                            DWORD sz = MAX_PATH;
                            if (QueryFullProcessImageNameW(hProc, 0, imgPath, &sz) && sz > 0) {
                                if (ExtractFileIconPbgra(imgPath, outPx, outW, outH)) ok = true;
                            }
                            CloseHandle(hProc);
                        }
                        if (ok) break;
                    }
                } while (Process32NextW(hSnap, &pe));
            }
            CloseHandle(hSnap);
        }
    }

    // Priority 2: Start Menu shortcuts (.lnk)
    if (!ok && !key.empty()) {
        const wchar_t* roots[2] = {
            L"%APPDATA%\\Microsoft\\Windows\\Start Menu\\Programs",
            L"%ProgramData%\\Microsoft\\Windows\\Start Menu\\Programs"
        };
        for (const wchar_t* r : roots) {
            wchar_t expanded[MAX_PATH] = {};
            if (ExpandEnvironmentStringsW(r, expanded, MAX_PATH) > 0) {
                if (SearchStartMenuLnkIcon(expanded, key, 0, outPx, outW, outH)) { ok = true; break; }
            }
        }
    }

    // Priority 3: Live capture of the app icon from the Windows toast banner (UWP / Store apps)
    if (!ok && toastHwnd && uia && root) {
        RECT winR = {};
        if (GetWindowRect(toastHwnd, &winR)) {
            int ww = winR.right - winR.left, wh = winR.bottom - winR.top;
            if (ww > 40 && wh > 30 && ww <= 1200 && wh <= 800) {
                VARIANT vtImg; VariantInit(&vtImg); vtImg.vt = VT_I4; vtImg.lVal = UIA_ImageControlTypeId;
                ComPtr<IUIAutomationCondition> imgCond;
                if (SUCCEEDED(uia->CreatePropertyCondition(UIA_ControlTypePropertyId, vtImg, imgCond.Put())) && imgCond) {
                    ComPtr<IUIAutomationElement> imgEl;
                    if (SUCCEEDED(root->FindFirst(TreeScope_Subtree, imgCond.Get(), imgEl.Put())) && imgEl) {
                        RECT ir = {};
                        if (SUCCEEDED(imgEl->get_CurrentBoundingRectangle(&ir))) {
                            int ix = ir.left - winR.left, iy = ir.top - winR.top;
                            int iw = ir.right - ir.left, ih = ir.bottom - ir.top;
                            if (ix >= 0 && iy >= 0 && iw >= 12 && ih >= 12 && iw <= 96 && ih <= 96 && ix + iw <= ww && iy + ih <= wh) {
                                BITMAPINFO bi = {};
                                bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                                bi.bmiHeader.biWidth = ww; bi.bmiHeader.biHeight = -wh;
                                bi.bmiHeader.biPlanes = 1; bi.bmiHeader.biBitCount = 32; bi.bmiHeader.biCompression = BI_RGB;
                                void* bits = nullptr;
                                HDC sdc = GetDC(nullptr);
                                HDC mdc = CreateCompatibleDC(sdc);
                                if (sdc) ReleaseDC(nullptr, sdc);
                                if (mdc) {
                                    HBITMAP hBmp = CreateDIBSection(mdc, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
                                    if (hBmp && bits) {
                                        HGDIOBJ old = SelectObject(mdc, hBmp);
                                        BOOL printed = PrintWindow(toastHwnd, mdc, 0x00000002 /* PW_RENDERFULLCONTENT */);
                                        SelectObject(mdc, old);
                                        if (printed) {
                                            std::vector<BYTE> crop(static_cast<size_t>(iw) * static_cast<size_t>(ih) * 4);
                                            const BYTE* src = static_cast<const BYTE*>(bits);
                                            bool nonZero = false;
                                            for (int y = 0; y < ih; ++y) {
                                                const BYTE* sRow = src + (static_cast<size_t>(iy + y) * ww + ix) * 4;
                                                BYTE* dRow = crop.data() + static_cast<size_t>(y) * iw * 4;
                                                for (int x = 0; x < iw; ++x) {
                                                    dRow[x * 4 + 0] = sRow[x * 4 + 0];
                                                    dRow[x * 4 + 1] = sRow[x * 4 + 1];
                                                    dRow[x * 4 + 2] = sRow[x * 4 + 2];
                                                    dRow[x * 4 + 3] = 255;
                                                    if (sRow[x * 4 + 0] > 8 || sRow[x * 4 + 1] > 8 || sRow[x * 4 + 2] > 8) nonZero = true;
                                                }
                                            }
                                            if (nonZero) {
                                                outPx = std::move(crop);
                                                outW = iw; outH = ih;
                                                ok = true;
                                            }
                                        }
                                        DeleteObject(hBmp);
                                    }
                                    DeleteDC(mdc);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    if (!key.empty() && s_rawIconCache.size() < 64) {
        if (ok) s_rawIconCache[key] = { outPx, outW, outH };
        else s_rawIconCache[key] = { {}, 0, 0 };
    }
    return ok;
}

DWORD WINAPI NotificationMonitorThreadProc(LPVOID) {
    HRESULT comHr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    ComPtr<IUIAutomation> uia;
    CoCreateInstance(kCLSID_CUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                     kIID_IUIAutomation, reinterpret_cast<void**>(uia.Put()));

    std::wstring lastSig;
    DWORD noToastSinceTick = 0;

    while (!g_stopRequested.load()) {
        ModSettings cfg = GetSettingsSnapshot();
        if (!cfg.enableNotifications || !uia) {
            WaitStopMs(1000);
            continue;
        }

        ToastEnumCtx ctx;
        EnumWindows(EnumToastWindowProc, reinterpret_cast<LPARAM>(&ctx));
        if (ctx.found) {
            noToastSinceTick = 0;
            ComPtr<IUIAutomationElement> root;
            if (SUCCEEDED(uia->ElementFromHandle(ctx.found, root.Put())) && root) {
                VARIANT vt;
                VariantInit(&vt);
                vt.vt = VT_I4;
                vt.lVal = UIA_TextControlTypeId;
                ComPtr<IUIAutomationCondition> cond;
                if (SUCCEEDED(uia->CreatePropertyCondition(UIA_ControlTypePropertyId, vt, cond.Put())) && cond) {
                    ComPtr<IUIAutomationElementArray> arr;
                    if (SUCCEEDED(root->FindAll(TreeScope_Subtree, cond.Get(), arr.Put())) && arr) {
                        int len = 0;
                        arr->get_Length(&len);
                        std::vector<std::wstring> texts;
                        for (int i = 0; i < len && texts.size() < 6; ++i) {
                            ComPtr<IUIAutomationElement> el;
                            if (FAILED(arr->GetElement(i, el.Put())) || !el) continue;
                            BSTR nameBstr = nullptr;
                            if (SUCCEEDED(el->get_CurrentName(&nameBstr)) && nameBstr) {
                                std::wstring s(nameBstr);
                                SysFreeString(nameBstr);
                                while (!s.empty() && (s.front() == L' ' || s.front() == L'\r' || s.front() == L'\n')) s.erase(s.begin());
                                while (!s.empty() && (s.back() == L' ' || s.back() == L'\r' || s.back() == L'\n')) s.pop_back();
                                if (s.empty()) continue;
                                if (_wcsicmp(s.c_str(), L"Закрыть") == 0 || _wcsicmp(s.c_str(), L"Close") == 0 ||
                                    _wcsicmp(s.c_str(), L"Параметры") == 0 || _wcsicmp(s.c_str(), L"Settings") == 0 ||
                                    _wcsicmp(s.c_str(), L"Отклонить") == 0 || _wcsicmp(s.c_str(), L"Dismiss") == 0) continue;
                                if (texts.empty() || texts.back() != s) texts.push_back(std::move(s));
                            }
                        }

                        if (!texts.empty()) {
                            std::wstring app, ttl, bdy;
                            if (texts.size() >= 3) {
                                app = texts[0];
                                ttl = texts[1];
                                bdy = texts[2];
                            } else if (texts.size() == 2) {
                                app = LText(L"Notification", L"Уведомление");
                                ttl = texts[0];
                                bdy = texts[1];
                            } else {
                                app = L"Windows";
                                ttl = texts[0];
                            }
                            if (app.size() > 28) app.resize(28);
                            if (ttl.size() > 64) ttl.resize(64);
                            if (bdy.size() > 110) bdy.resize(110);

                            std::wstring sig = app + L"|" + ttl + L"|" + bdy;
                            if (sig != lastSig) {
                                lastSig = sig;
                                std::vector<BYTE> icPx;
                                int icW = 0, icH = 0;
                                ResolveAppIconPbgra(app, ctx.found, uia.Get(), root.Get(), icPx, icW, icH);
                                {
                                    std::lock_guard<std::mutex> lk(g_notifMutex);
                                    g_lastNotif = { app, ttl, bdy, L"", std::move(icPx), icW, icH };
                                }
                                HWND hwnd = g_overlayHwnd.load();
                                if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_NOTIFICATION, 0, 0);
                            }

                            // Optional: hide Windows corner toast banner without ever invoking app action buttons
                            if (g_hideWinToasts.load()) {
                                ShowWindowAsync(ctx.found, SW_HIDE);
                            }
                        }
                    }
                }
            }
        } else if (!lastSig.empty()) {
            DWORD now = GetTickCount();
            if (noToastSinceTick == 0) noToastSinceTick = now;
            else if (now - noToastSinceTick > 1500) lastSig.clear();
        }

        WaitStopMs(g_hideWinToasts.load() ? 250 : 500);
    }

    uia.Reset();
    if (SUCCEEDED(comHr)) CoUninitialize();
    return 0;
}

// ============================================================================
// Veil Local Bridge API v1 Client & Background Worker Thread
// ============================================================================
struct VeilBridgeConfig {
    bool found = false;
    bool running = false;
    std::wstring host = L"127.0.0.1";
    INTERNET_PORT port = 41957;
    std::wstring token;
    std::wstring exePath;
    std::wstring version;
};

static VeilBridgeConfig ReadVeilBridgeFile() {
    VeilBridgeConfig cfg;
    wchar_t pathBuf[MAX_PATH] = {};
    if (ExpandEnvironmentStringsW(L"%LocalAppData%\\Veil.Windows\\bridge.json", pathBuf, MAX_PATH) == 0) return cfg;
    HANDLE h = CreateFileW(pathBuf, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                           nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return cfg;
    DWORD sz = GetFileSize(h, nullptr);
    if (sz > 0 && sz < 128 * 1024) {
        std::string json(sz, '\0');
        DWORD read = 0;
        if (ReadFile(h, json.data(), sz, &read, nullptr) && read > 0) {
            json.resize(read);
            cfg.found = true;
            cfg.running = JsonExtractBool(json, "running", false);
            std::string hStr = JsonExtractString(json, "host");
            if (!hStr.empty()) {
                std::wstring candidate = Utf8ToWide(hStr);
                bool isLoopback = (_wcsicmp(candidate.c_str(), L"127.0.0.1") == 0 ||
                                   _wcsicmp(candidate.c_str(), L"localhost") == 0 ||
                                   _wcsicmp(candidate.c_str(), L"::1") == 0);
                if (isLoopback) {
                    cfg.host = std::move(candidate);
                } else {
                    // Reject non-loopback hosts so X-Veil-Token is never sent over plain HTTP off-box
                    cfg.host = L"127.0.0.1";
                    cfg.running = false;
                }
            }
            double pVal = 41957.0;
            if (JsonExtractDouble(json, "port", pVal) && pVal >= 1.0 && pVal <= 65535.0) {
                cfg.port = static_cast<INTERNET_PORT>(static_cast<int>(pVal));
            }
            cfg.token = Utf8ToWide(JsonExtractString(json, "token"));
            cfg.exePath = Utf8ToWide(JsonExtractString(json, "exePath"));
            cfg.version = Utf8ToWide(JsonExtractString(json, "version"));
        }
    }
    CloseHandle(h);
    return cfg;
}

static std::wstring StripRegionalFlagEmojis(const std::wstring& in, std::wstring* outExtractedCc = nullptr) {
    std::wstring res;
    res.reserve(in.size());
    for (size_t i = 0; i < in.size(); ) {
        // Regional Indicator Symbol Letter A..Z = U+1F1E6..U+1F1FF -> UTF-16: 0xD83C, 0xDDE6..0xDDFF
        if (i + 3 < in.size() &&
            in[i] == 0xD83C && in[i + 1] >= 0xDDE6 && in[i + 1] <= 0xDDFF &&
            in[i + 2] == 0xD83C && in[i + 3] >= 0xDDE6 && in[i + 3] <= 0xDDFF) {
            if (outExtractedCc && outExtractedCc->empty()) {
                wchar_t c1 = static_cast<wchar_t>(L'A' + (in[i + 1] - 0xDDE6));
                wchar_t c2 = static_cast<wchar_t>(L'A' + (in[i + 3] - 0xDDE6));
                outExtractedCc->push_back(c1);
                outExtractedCc->push_back(c2);
            }
            i += 4;
            while (i < in.size() && (in[i] == L' ' || in[i] == 0xFE0F)) ++i;
            continue;
        }
        res.push_back(in[i++]);
    }
    while (!res.empty() && res.front() == L' ') res.erase(res.begin());
    while (!res.empty() && res.back() == L' ') res.pop_back();
    return res;
}

static VeilServerInfo ParseVeilServerObj(const std::string& obj) {
    VeilServerInfo s;
    s.id = JsonExtractString(obj, "id");
    s.name = Utf8ToWide(JsonExtractString(obj, "name"));
    s.displayName = Utf8ToWide(JsonExtractString(obj, "displayName"));
    if (s.displayName.empty()) s.displayName = s.name;
    std::wstring inferredCc;
    StripRegionalFlagEmojis(s.name, &inferredCc);
    s.displayName = StripRegionalFlagEmojis(s.displayName, &inferredCc);
    if (s.displayName.empty()) s.displayName = s.name;
    s.protocol = Utf8ToWide(JsonExtractString(obj, "protocol"));
    for (wchar_t& ch : s.protocol) if (ch >= L'a' && ch <= L'z') ch = static_cast<wchar_t>(ch - L'a' + L'A');
    s.countryCode = Utf8ToWide(JsonExtractString(obj, "countryCode"));
    if (s.countryCode.empty() && !inferredCc.empty()) s.countryCode = inferredCc;
    for (wchar_t& ch : s.countryCode) if (ch >= L'a' && ch <= L'z') ch = static_cast<wchar_t>(ch - L'a' + L'A');
    s.subscriptionId = JsonExtractString(obj, "subscriptionId");
    s.subscriptionTitle = Utf8ToWide(JsonExtractString(obj, "subscriptionTitle"));
    s.groupTitle = Utf8ToWide(JsonExtractString(obj, "groupTitle"));
    double pm = -1.0;
    if (JsonExtractDouble(obj, "pingMs", pm) && pm >= 0.0) s.pingMs = static_cast<int>(round(pm));
    s.pingFailed = JsonExtractBool(obj, "pingFailed", false);
    s.pingPending = JsonExtractBool(obj, "pingPending", false);
    std::string exIp = JsonExtractString(obj, "exitIp");
    std::string rawIp = JsonExtractString(obj, "ip");
    std::string srvAddr = JsonExtractString(obj, "serverAddress");
    if (!exIp.empty()) {
        s.exitIp = Utf8ToWide(exIp);
    } else if (s.pingMs >= 0 && !rawIp.empty() && rawIp != srvAddr) {
        s.exitIp = Utf8ToWide(rawIp);
    }
    s.ip = Utf8ToWide(!exIp.empty() ? exIp : (!rawIp.empty() ? rawIp : srvAddr));
    s.location = Utf8ToWide(JsonExtractString(obj, "location"));
    s.isFavorite = JsonExtractBool(obj, "isFavorite", false);
    s.isSelected = JsonExtractBool(obj, "isSelected", false);
    s.isActive = JsonExtractBool(obj, "isActive", false);
    return s;
}

static bool ParseVeilStatusJson(const std::string& json, VeilSnapshot& dst) {
    if (json.empty() || !JsonExtractBool(json, "ok", false)) return false;
    dst.running = true;
    dst.connected = JsonExtractBool(json, "connected", false);
    dst.connecting = JsonExtractBool(json, "connecting", false);
    dst.trafficBlocked = JsonExtractBool(json, "trafficBlocked", false);
    dst.isAdmin = JsonExtractBool(json, "isAdmin", false);
    double up = 0.0;
    if (JsonExtractDouble(json, "uptimeSec", up)) dst.uptimeSec = static_cast<int>(up);
    dst.engine = Utf8ToWide(JsonExtractString(json, "engine"));

    std::string spdObj = JsonExtractObject(json, "speed");
    if (!spdObj.empty()) {
        double v = 0.0;
        if (JsonExtractDouble(spdObj, "downBps", v)) dst.downBps = v;
        if (JsonExtractDouble(spdObj, "upBps", v)) dst.upBps = v;
        if (JsonExtractDouble(spdObj, "sessionDownBytes", v)) dst.sessionDownBytes = v;
        if (JsonExtractDouble(spdObj, "sessionUpBytes", v)) dst.sessionUpBytes = v;
    }

    std::string actObj = JsonExtractObject(json, "activeServer");
    if (!actObj.empty()) {
        dst.hasActiveServer = true;
        dst.activeServer = ParseVeilServerObj(actObj);
    } else {
        dst.hasActiveServer = false;
    }

    std::string selObj = JsonExtractObject(json, "selectedServer");
    if (!selObj.empty()) {
        dst.hasSelectedServer = true;
        dst.selectedServer = ParseVeilServerObj(selObj);
    } else {
        dst.hasSelectedServer = false;
    }

    std::string ipObj = JsonExtractObject(json, "currentIp");
    if (!ipObj.empty()) {
        dst.exitIp = Utf8ToWide(JsonExtractString(ipObj, "ip"));
        dst.exitCountry = Utf8ToWide(JsonExtractString(ipObj, "country"));
        dst.exitCountryCode = Utf8ToWide(JsonExtractString(ipObj, "countryCode"));
        dst.exitCity = Utf8ToWide(JsonExtractString(ipObj, "city"));
        dst.viaVpn = JsonExtractBool(ipObj, "viaVpn", false);
    }

    std::string modeObj = JsonExtractObject(json, "mode");
    if (!modeObj.empty()) {
        std::string mv = JsonExtractString(modeObj, "value");
        if (!mv.empty()) dst.modeValue = Utf8ToWide(mv);
        dst.systemProxy = JsonExtractBool(modeObj, "systemProxy", false);
        std::string ce = JsonExtractString(modeObj, "coreEngine");
        if (!ce.empty()) dst.coreEngine = Utf8ToWide(ce);
    }

    std::string setObj = JsonExtractObject(json, "settings");
    if (!setObj.empty()) {
        dst.routingEnabled = JsonExtractBool(setObj, "routingEnabled", true);
        dst.activeRoutingProfileId = JsonExtractString(setObj, "activeRoutingProfileId");
        dst.activeRoutingProfileName = Utf8ToWide(JsonExtractString(setObj, "activeRoutingProfileName"));
        dst.killSwitch = JsonExtractBool(setObj, "killSwitch", false);
        double pam = 0.0;
        if (JsonExtractDouble(setObj, "perAppMode", pam)) dst.perAppMode = static_cast<int>(pam);
        dst.autoPingEnabled = JsonExtractBool(setObj, "autoPingEnabled", false);
        dst.autoFailoverEnabled = JsonExtractBool(setObj, "autoFailoverEnabled", false);
        dst.fragmentationEnabled = JsonExtractBool(setObj, "fragmentationEnabled", false);
        dst.showPingLocation = JsonExtractBool(setObj, "showPingLocation", true);
    }

    auto rpArr = JsonExtractObjectArray(json, "routingProfiles", 32);
    dst.routingProfiles.clear();
    for (const auto& o : rpArr) {
        std::string id = JsonExtractString(o, "id");
        std::wstring nm = Utf8ToWide(JsonExtractString(o, "name"));
        if (!id.empty() && !nm.empty()) dst.routingProfiles.push_back({ id, nm });
    }

    dst.pingBusy = JsonExtractBool(json, "pingBusy", false);
    dst.updatingSubs = JsonExtractBool(json, "updatingSubs", false);

    std::string cntObj = JsonExtractObject(json, "counts");
    if (!cntObj.empty()) {
        double v = 0.0;
        if (JsonExtractDouble(cntObj, "subscriptions", v)) dst.subCount = static_cast<int>(v);
        if (JsonExtractDouble(cntObj, "servers", v)) dst.serverCount = static_cast<int>(v);
        if (JsonExtractDouble(cntObj, "favorites", v)) dst.favCount = static_cast<int>(v);
    }
    double rev = -1.0;
    if (JsonExtractDouble(json, "catalogRevision", rev)) dst.catalogRevision = static_cast<int>(rev);
    return true;
}

static bool ParseVeilServersJson(const std::string& json, std::vector<VeilSubInfo>& outSubs, std::vector<VeilServerInfo>& outServers) {
    if (json.empty() || !JsonExtractBool(json, "ok", false)) return false;
    outSubs.clear();
    for (const auto& o : JsonExtractObjectArray(json, "subscriptions", 32)) {
        VeilSubInfo sub;
        sub.id = JsonExtractString(o, "id");
        sub.title = Utf8ToWide(JsonExtractString(o, "title"));
        double sc = 0.0;
        if (JsonExtractDouble(o, "serverCount", sc)) sub.serverCount = static_cast<int>(sc);
        sub.updating = JsonExtractBool(o, "updating", false);
        sub.pingBusy = JsonExtractBool(o, "pingBusy", false);
        if (!sub.id.empty()) outSubs.push_back(std::move(sub));
    }
    outServers.clear();
    for (const auto& o : JsonExtractObjectArray(json, "servers", 300)) {
        VeilServerInfo srv = ParseVeilServerObj(o);
        if (!srv.id.empty()) outServers.push_back(std::move(srv));
    }
    return true;
}

static void EnqueueVeilCmd(const wchar_t* path, const std::string& jsonBody, bool reloadServersAfter = false) {
    {
        std::lock_guard<std::mutex> lk(g_veilCmdMutex);
        if (g_veilCmdQueue.size() < 12) {
            g_veilCmdQueue.push_back({ path, jsonBody, reloadServersAfter });
        }
    }
    if (g_veilWakeEvent) SetEvent(g_veilWakeEvent);
}

DWORD WINAPI VeilMonitorThreadProc(LPVOID) {
    VeilBridgeConfig bridge;
    int lastCatalogRev = -1;
    bool prevConnected = false;
    bool prevConnInit = false;
    DWORD lastBridgeCheck = 0;
    DWORD lastStatusPoll = 0;

    auto syncBridgeIntoSnapshot = [&](bool isRunning, const std::wstring& errMsg = L"") {
        std::lock_guard<std::mutex> lk(g_veilMutex);
        g_veil.bridgeFound = bridge.found;
        g_veil.running = isRunning;
        g_veil.exePath = bridge.exePath;
        g_veil.version = bridge.version;
        if (!isRunning) {
            g_veil.connected = false;
            g_veil.connecting = false;
            g_veil.downBps = 0.0;
            g_veil.upBps = 0.0;
        }
        if (!errMsg.empty()) g_veil.lastError = errMsg;
    };

    syncBridgeIntoSnapshot(false);

    while (!g_stopRequested.load()) {
        ModSettings modCfg = GetSettingsSnapshot();
        if (!modCfg.enableVeilIntegration) {
            {
                std::lock_guard<std::mutex> lk(g_veilCmdMutex);
                g_veilCmdQueue.clear();
            }
            if (bridge.running || bridge.found) {
                bridge = VeilBridgeConfig{};
                prevConnected = false;
                prevConnInit = false;
                syncBridgeIntoSnapshot(false);
            }
            if (g_veilWakeEvent && g_stopEvent) {
                HANDLE waits[2] = { g_veilWakeEvent, g_stopEvent };
                WaitForMultipleObjects(2, waits, FALSE, INFINITE);
            } else {
                WaitStopMs(1000);
            }
            continue;
        }

        DWORD now = GetTickCount();
        bool forceRefresh = g_veilRefreshNow.exchange(false);

        // Drain any queued user commands first!
        VeilCmd pendingCmd;
        bool hasCmd = false;
        {
            std::lock_guard<std::mutex> lk(g_veilCmdMutex);
            if (!g_veilCmdQueue.empty()) {
                pendingCmd = std::move(g_veilCmdQueue.front());
                g_veilCmdQueue.pop_front();
                hasCmd = true;
            }
        }

        // Back off bridge.json reads to 15s when Veil is not installed/running (instant on user click/wake)
        DWORD bridgeRecheckMs = (bridge.found && bridge.running && !bridge.token.empty()) ? 5000 : 15000;
        if (hasCmd || forceRefresh || lastBridgeCheck == 0 || (now - lastBridgeCheck >= bridgeRecheckMs)) {
            bridge = ReadVeilBridgeFile();
            lastBridgeCheck = now;
        }

        if (hasCmd && bridge.running && !bridge.token.empty()) {
            DWORD code = 0;
            int cmdTimeout = (pendingCmd.path == L"/api/v1/ping" || pendingCmd.path == L"/api/v1/ip/check" ||
                              pendingCmd.path == L"/api/v1/subscriptions/refresh") ? 8000 : 2500;
            std::string resp = HttpRequestLocalUtf8(bridge.host.c_str(), bridge.port, L"POST",
                                                    pendingCmd.path.c_str(), bridge.token,
                                                    &pendingCmd.jsonBody, cmdTimeout, &code);
            if (code == 401 || code == 0) {
                bridge = ReadVeilBridgeFile();
                if (bridge.running && !bridge.token.empty()) {
                    resp = HttpRequestLocalUtf8(bridge.host.c_str(), bridge.port, L"POST",
                                                pendingCmd.path.c_str(), bridge.token,
                                                &pendingCmd.jsonBody, cmdTimeout, &code);
                }
            }
            std::wstring errStr;
            if (code != 200 && !resp.empty()) {
                std::string msg = JsonExtractString(resp, "message");
                if (msg.empty()) msg = JsonExtractString(resp, "error");
                if (!msg.empty()) errStr = Utf8ToWide(msg);
            }
            if (!errStr.empty()) {
                std::lock_guard<std::mutex> lk(g_veilMutex);
                g_veil.lastError = errStr;
            } else {
                std::lock_guard<std::mutex> lk(g_veilMutex);
                g_veil.lastError.clear();
            }
            if (pendingCmd.reloadServersAfter) lastCatalogRev = -1;
            forceRefresh = true;
        }

        DWORD pollInterval = (!bridge.found || !bridge.running || bridge.token.empty()) ? 15000
                           : ((g_veilFastPoll.load() || prevConnected) ? 1000 : 3500);
        if (forceRefresh || lastStatusPoll == 0 || (now - lastStatusPoll >= pollInterval)) {
            lastStatusPoll = now;
            if (!bridge.found || !bridge.running || bridge.token.empty()) {
                syncBridgeIntoSnapshot(false);
                HWND hwnd = g_overlayHwnd.load();
                if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_VEIL_UPDATED, 0, 0);
            } else {
                DWORD code = 0;
                std::string stJson = HttpRequestLocalUtf8(bridge.host.c_str(), bridge.port, L"GET",
                                                          L"/api/v1/status", bridge.token, nullptr, 1200, &code);
                if (code == 401 || code == 0) {
                    bridge = ReadVeilBridgeFile();
                    if (bridge.running && !bridge.token.empty()) {
                        stJson = HttpRequestLocalUtf8(bridge.host.c_str(), bridge.port, L"GET",
                                                      L"/api/v1/status", bridge.token, nullptr, 1200, &code);
                    }
                }
                if (code == 200 && !stJson.empty()) {
                    VeilSnapshot next;
                    {
                        std::lock_guard<std::mutex> lk(g_veilMutex);
                        next = g_veil;
                    }
                    next.bridgeFound = true;
                    next.exePath = bridge.exePath;
                    next.version = bridge.version;
                    if (ParseVeilStatusJson(stJson, next)) {
                        bool needServers = (next.catalogRevision != lastCatalogRev) || next.servers.empty();
                        if (needServers) {
                            DWORD scode = 0;
                            std::string svJson = HttpRequestLocalUtf8(bridge.host.c_str(), bridge.port, L"GET",
                                                                      L"/api/v1/servers", bridge.token, nullptr, 1500, &scode);
                            if (scode == 200 && !svJson.empty()) {
                                if (ParseVeilServersJson(svJson, next.subscriptions, next.servers)) {
                                    lastCatalogRev = next.catalogRevision;
                                }
                            }
                        }

                        bool connChanged = prevConnInit && (next.connected != prevConnected);
                        prevConnected = next.connected;
                        prevConnInit = true;

                        {
                            std::lock_guard<std::mutex> lk(g_veilMutex);
                            g_veil = std::move(next);
                        }
                        HWND hwnd = g_overlayHwnd.load();
                        if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_VEIL_UPDATED, connChanged ? 1 : 0, 0);
                    }
                } else {
                    syncBridgeIntoSnapshot(false);
                    HWND hwnd = g_overlayHwnd.load();
                    if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_VEIL_UPDATED, 0, 0);
                }
            }
        }

        DWORD waitMs = (!bridge.found || !bridge.running || bridge.token.empty()) ? 15000
                     : (g_veilFastPoll.load() ? 900 : 3000);
        if (g_veilWakeEvent && g_stopEvent) {
            HANDLE waits[2] = { g_veilWakeEvent, g_stopEvent };
            WaitForMultipleObjects(2, waits, FALSE, waitMs);
        } else {
            WaitStopMs(waitMs);
        }
    }
    return 0;
}

// ============================================================================
// Smart Clipboard Helpers (#HEX color, Simple Calculator, PNG Screenshot Save)
// ============================================================================
bool TryParseHexColor(const std::wstring& raw, D2D1_COLOR_F& outCol) {
    std::wstring s = raw;
    while (!s.empty() && s.front() == L' ') s.erase(s.begin());
    while (!s.empty() && s.back() == L' ') s.pop_back();
    if (s.size() != 4 && s.size() != 7) return false;
    if (s[0] != L'#') return false;
    auto hexVal = [](wchar_t c) -> int {
        if (c >= L'0' && c <= L'9') return c - L'0';
        if (c >= L'a' && c <= L'f') return c - L'a' + 10;
        if (c >= L'A' && c <= L'F') return c - L'A' + 10;
        return -1;
    };
    int r = 0, g = 0, b = 0;
    if (s.size() == 4) {
        int h1 = hexVal(s[1]), h2 = hexVal(s[2]), h3 = hexVal(s[3]);
        if (h1 < 0 || h2 < 0 || h3 < 0) return false;
        r = h1 * 17; g = h2 * 17; b = h3 * 17;
    } else {
        int h[6];
        for (int i = 0; i < 6; ++i) { h[i] = hexVal(s[i + 1]); if (h[i] < 0) return false; }
        r = h[0] * 16 + h[1]; g = h[2] * 16 + h[3]; b = h[4] * 16 + h[5];
    }
    outCol = MakeColor(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
    return true;
}

bool TryEvalSimpleMath(const std::wstring& raw, std::wstring& outResult) {
    std::string expr;
    bool hasOp = false;
    for (wchar_t c : raw) {
        if (c == L' ' || c == L'\t') continue;
        if (c == L',') { expr.push_back('.'); continue; }
        if (c == L'×') { expr.push_back('*'); hasOp = true; continue; }
        if (c == L'÷') { expr.push_back('/'); hasOp = true; continue; }
        if ((c >= L'0' && c <= L'9') || c == L'.' || c == L'(' || c == L')') {
            expr.push_back(static_cast<char>(c));
        } else if (c == L'+' || c == L'-' || c == L'*' || c == L'/') {
            expr.push_back(static_cast<char>(c));
            hasOp = true;
        } else {
            return false;
        }
    }
    if (!hasOp || expr.size() < 3 || expr.size() > 48) return false;

    size_t pos = 0;
    bool ok = true;
    struct Parser {
        const std::string& s;
        size_t& p;
        bool& ok;
        double parseExpr() {
            double v = parseTerm();
            while (ok && p < s.size() && (s[p] == '+' || s[p] == '-')) {
                char op = s[p++];
                double r = parseTerm();
                v = (op == '+') ? (v + r) : (v - r);
            }
            return v;
        }
        double parseTerm() {
            double v = parseFactor();
            while (ok && p < s.size() && (s[p] == '*' || s[p] == '/')) {
                char op = s[p++];
                double r = parseFactor();
                if (op == '/') { if (fabs(r) < 1e-12) { ok = false; return 0.0; } v /= r; }
                else v *= r;
            }
            return v;
        }
        double parseFactor() {
            if (!ok || p >= s.size()) { ok = false; return 0.0; }
            if (s[p] == '-') { ++p; return -parseFactor(); }
            if (s[p] == '+') { ++p; return parseFactor(); }
            if (s[p] == '(') {
                ++p;
                double v = parseExpr();
                if (p < s.size() && s[p] == ')') ++p;
                else ok = false;
                return v;
            }
            char* endP = nullptr;
            double v = strtod(s.c_str() + p, &endP);
            if (endP == s.c_str() + p) { ok = false; return 0.0; }
            p = static_cast<size_t>(endP - s.c_str());
            return v;
        }
    } parser{ expr, pos, ok };

    double val = parser.parseExpr();
    if (!ok || pos != expr.size() || !std::isfinite(val)) return false;

    wchar_t buf[64];
    if (fabs(val - round(val)) < 1e-9 && fabs(val) < 1e14) {
        swprintf_s(buf, L"%.0f", round(val));
    } else {
        swprintf_s(buf, L"%.4f", val);
        size_t l = wcslen(buf);
        while (l > 1 && buf[l - 1] == L'0') buf[--l] = L'\0';
        if (l > 1 && buf[l - 1] == L'.') buf[--l] = L'\0';
    }
    outResult = buf;
    return true;
}

std::wstring SanitizePlainText(const std::wstring& raw, int* removedCount = nullptr) {
    int removed = 0;
    std::wstring tmp;
    tmp.reserve(raw.size());

    for (size_t i = 0; i < raw.size(); ++i) {
        wchar_t ch = raw[i];
        // Normalize line endings (\r\n or \r -> \n for line cleanup)
        if (ch == L'\r') {
            if (i + 1 < raw.size() && raw[i + 1] == L'\n') ++i;
            tmp.push_back(L'\n');
            continue;
        }
        if (ch == L'\n') {
            tmp.push_back(L'\n');
            continue;
        }
        if (ch == L'\t') {
            tmp.push_back(L' ');
            continue;
        }

        // Strip invisible, zero-width, soft-hyphen, BiDi, BOM, and control chars
        bool isInvisible =
            (ch < 0x0020) ||
            (ch >= 0x007F && ch <= 0x009F) ||
            (ch == 0x00AD) || // Soft hyphen
            (ch == 0x034F) || // Combining grapheme joiner
            (ch == 0x061C) || // Arabic letter mark
            (ch == 0x180E) || // Mongolian vowel separator
            (ch >= 0x200B && ch <= 0x200F) || // ZWSP, ZWNJ, ZWJ, LRM, RLM
            (ch >= 0x202A && ch <= 0x202E) || // BiDi embeddings/overrides
            (ch >= 0x2060 && ch <= 0x2069) || // Word joiner, invisible math, BiDi isolates
            (ch == 0xFEFF) || // BOM / ZWNBSP
            (ch == 0xFFFC);   // Object replacement character
        if (isInvisible) {
            ++removed;
            continue;
        }

        // Line / paragraph separators -> newline
        if (ch == 0x2028 || ch == 0x2029) {
            tmp.push_back(L'\n');
            ++removed;
            continue;
        }

        // Non-standard Unicode spaces (NBSP, thin/em/en/ideographic spaces) -> ASCII space
        bool isExoticSpace =
            (ch == 0x00A0) || // NBSP
            (ch == 0x1680) ||
            (ch >= 0x2000 && ch <= 0x200A) ||
            (ch == 0x202F) || // Narrow NBSP
            (ch == 0x205F) || // Medium math space
            (ch == 0x3000);   // Ideographic space
        if (isExoticSpace) {
            tmp.push_back(L' ');
            ++removed;
            continue;
        }

        tmp.push_back(ch);
    }

    // Trim trailing spaces on each line and convert \n -> \r\n for Windows apps
    std::wstring out;
    out.reserve(tmp.size() + 16);
    size_t lineStart = 0;
    while (lineStart <= tmp.size()) {
        size_t nl = tmp.find(L'\n', lineStart);
        size_t lineEnd = (nl == std::wstring::npos) ? tmp.size() : nl;
        while (lineEnd > lineStart && tmp[lineEnd - 1] == L' ') --lineEnd;
        out.append(tmp, lineStart, lineEnd - lineStart);
        if (nl == std::wstring::npos) break;
        out.append(L"\r\n");
        lineStart = nl + 1;
    }

    // Trim leading/trailing whitespace & blank newlines
    size_t a = out.find_first_not_of(L" \r\n");
    if (a == std::wstring::npos) {
        out.clear();
    } else {
        size_t b = out.find_last_not_of(L" \r\n");
        out = out.substr(a, b - a + 1);
    }

    if (removedCount) *removedCount = removed;
    return out;
}

static void SendCtrlVPasteInput() {
    INPUT inputs[4] = {};
    inputs[0].type = INPUT_KEYBOARD;
    inputs[0].ki.wVk = VK_CONTROL;
    inputs[1].type = INPUT_KEYBOARD;
    inputs[1].ki.wVk = 'V';
    inputs[2].type = INPUT_KEYBOARD;
    inputs[2].ki.wVk = 'V';
    inputs[2].ki.dwFlags = KEYEVENTF_KEYUP;
    inputs[3].type = INPUT_KEYBOARD;
    inputs[3].ki.wVk = VK_CONTROL;
    inputs[3].ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(4, inputs, sizeof(INPUT));
}

// Compact pure-C++ QR Code Generator (Byte mode, ECC Level L, Versions 1..6 up to 134 UTF-8 bytes)
bool GenerateQrCode(const std::string& data, int& outSize, std::vector<uint8_t>& outModules) {
    if (data.empty() || data.size() > 134) return false;
    // Version table (ECC L): total codewords, ec codewords per block (single block for v1..v5, 2 blocks for v6)
    struct QrVerInfo { int ver; int dim; int dataCw; int ecCw; int blocks; int alignPos; };
    static constexpr QrVerInfo kVers[6] = {
        { 1, 21,  19,  7, 1,  0 },
        { 2, 25,  34, 10, 1, 18 },
        { 3, 29,  55, 15, 1, 22 },
        { 4, 33,  80, 20, 1, 26 },
        { 5, 37, 108, 26, 1, 30 },
        { 6, 41, 136, 18, 2, 34 }
    };
    const QrVerInfo* vi = nullptr;
    for (int i = 0; i < 6; ++i) {
        if (static_cast<int>(data.size()) + 2 <= kVers[i].dataCw) { vi = &kVers[i]; break; }
    }
    if (!vi) return false;

    int N = vi->dim;
    outSize = N;
    outModules.assign(static_cast<size_t>(N * N), 0);
    std::vector<uint8_t> isFunc(static_cast<size_t>(N * N), 0);
    auto setFunc = [&](int x, int y, bool dark) {
        if (x >= 0 && y >= 0 && x < N && y < N) {
            outModules[y * N + x] = dark ? 1 : 0;
            isFunc[y * N + x] = 1;
        }
    };

    // Finder patterns (3 corners) + separators
    auto drawFinder = [&](int cx, int cy) {
        for (int dy = -4; dy <= 4; ++dy) {
            for (int dx = -4; dx <= 4; ++dx) {
                int ax = abs(dx), ay = abs(dy);
                int m = ax > ay ? ax : ay;
                setFunc(cx + dx, cy + dy, (m != 2 && m != 4));
            }
        }
    };
    drawFinder(3, 3);
    drawFinder(N - 4, 3);
    drawFinder(3, N - 4);

    // Timing patterns
    for (int i = 8; i < N - 8; ++i) {
        setFunc(i, 6, (i % 2) == 0);
        setFunc(6, i, (i % 2) == 0);
    }

    // Alignment pattern (v2..v6)
    if (vi->alignPos > 0) {
        int a = vi->alignPos;
        for (int dy = -2; dy <= 2; ++dy) {
            for (int dx = -2; dx <= 2; ++dx) {
                int m = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
                setFunc(a + dx, a + dy, m != 1);
            }
        }
    }

    // Dark module & reserve format info strips
    setFunc(8, N - 8, true);
    for (int i = 0; i <= 8; ++i) {
        if (!isFunc[8 * N + i]) isFunc[8 * N + i] = 1;
        if (!isFunc[i * N + 8]) isFunc[i * N + 8] = 1;
    }
    for (int i = 0; i < 8; ++i) {
        isFunc[8 * N + (N - 1 - i)] = 1;
        isFunc[(N - 1 - i) * N + 8] = 1;
    }

    // Build byte-mode data bitstream
    std::vector<uint8_t> bits;
    auto pushBits = [&](uint32_t val, int len) {
        for (int i = len - 1; i >= 0; --i) bits.push_back(static_cast<uint8_t>((val >> i) & 1));
    };
    pushBits(0b0100, 4); // Byte mode
    pushBits(static_cast<uint32_t>(data.size()), 8);
    for (unsigned char c : data) pushBits(c, 8);
    int totalDataBits = vi->dataCw * 8;
    for (int i = 0; i < 4 && static_cast<int>(bits.size()) < totalDataBits; ++i) bits.push_back(0);
    while (bits.size() % 8 != 0) bits.push_back(0);
    std::vector<uint8_t> dataBytes;
    for (size_t i = 0; i < bits.size(); i += 8) {
        uint8_t b = 0;
        for (int k = 0; k < 8; ++k) b = static_cast<uint8_t>((b << 1) | bits[i + k]);
        dataBytes.push_back(b);
    }
    uint8_t pad[2] = { 0xEC, 0x11 };
    int pi = 0;
    while (static_cast<int>(dataBytes.size()) < vi->dataCw) {
        dataBytes.push_back(pad[pi & 1]); ++pi;
    }

    // GF(256) Reed-Solomon ECC
    auto gfMul = [](uint8_t a, uint8_t b) -> uint8_t {
        uint8_t r = 0;
        for (int i = 0; i < 8; ++i) {
            if (b & 1) r ^= a;
            bool hi = (a & 0x80) != 0;
            a <<= 1;
            if (hi) a ^= 0x1D;
            b >>= 1;
        }
        return r;
    };
    std::vector<uint8_t> gen = { 1 };
    uint8_t root = 1;
    for (int i = 0; i < vi->ecCw; ++i) {
        std::vector<uint8_t> next(gen.size() + 1, 0);
        for (size_t j = 0; j < gen.size(); ++j) {
            next[j] ^= gen[j];
            next[j + 1] ^= gfMul(gen[j], root);
        }
        gen = std::move(next);
        root = gfMul(root, 2);
    }

    int blkDataLen = vi->dataCw / vi->blocks;
    std::vector<std::vector<uint8_t>> dBlocks(vi->blocks), eBlocks(vi->blocks);
    for (int b = 0; b < vi->blocks; ++b) {
        dBlocks[b].assign(dataBytes.begin() + b * blkDataLen, dataBytes.begin() + (b + 1) * blkDataLen);
        std::vector<uint8_t> rem(vi->ecCw, 0);
        for (uint8_t db : dBlocks[b]) {
            uint8_t factor = db ^ rem[0];
            rem.erase(rem.begin());
            rem.push_back(0);
            for (int j = 0; j < vi->ecCw; ++j) rem[j] ^= gfMul(gen[j + 1], factor);
        }
        eBlocks[b] = std::move(rem);
    }

    std::vector<uint8_t> finalBytes;
    for (int i = 0; i < blkDataLen; ++i)
        for (int b = 0; b < vi->blocks; ++b) finalBytes.push_back(dBlocks[b][i]);
    for (int i = 0; i < vi->ecCw; ++i)
        for (int b = 0; b < vi->blocks; ++b) finalBytes.push_back(eBlocks[b][i]);

    // Place data bits in zigzag columns + apply Mask 0 ((x + y) % 2 == 0)
    size_t bitIdx = 0;
    size_t totalBits = finalBytes.size() * 8;
    bool upward = true;
    for (int right = N - 1; right >= 1; right -= 2) {
        if (right == 6) right = 5;
        for (int vert = 0; vert < N; ++vert) {
            int y = upward ? (N - 1 - vert) : vert;
            for (int j = 0; j < 2; ++j) {
                int x = right - j;
                if (!isFunc[y * N + x]) {
                    bool dark = false;
                    if (bitIdx < totalBits) {
                        dark = ((finalBytes[bitIdx >> 3] >> (7 - (bitIdx & 7))) & 1) != 0;
                        ++bitIdx;
                    }
                    if (((x + y) & 1) == 0) dark = !dark; // Mask 0
                    outModules[y * N + x] = dark ? 1 : 0;
                }
            }
        }
        upward = !upward;
    }

    // Format info for ECC L (01) + Mask 0 (000) -> 15-bit BCH + XOR 0x5412 = 0x77C4
    static constexpr uint16_t kFmtLMask0 = 0x77C4;
    for (int i = 0; i <= 5; ++i) outModules[8 * N + i] = (kFmtLMask0 >> (14 - i)) & 1;
    outModules[8 * N + 7] = (kFmtLMask0 >> 8) & 1;
    outModules[8 * N + 8] = (kFmtLMask0 >> 7) & 1;
    outModules[7 * N + 8] = (kFmtLMask0 >> 6) & 1;
    for (int i = 9; i < 15; ++i) outModules[(14 - i) * N + 8] = (kFmtLMask0 >> (14 - i)) & 1;
    for (int i = 0; i < 8; ++i) outModules[8 * N + (N - 1 - i)] = (kFmtLMask0 >> i) & 1;
    for (int i = 0; i < 7; ++i) outModules[(N - 1 - i) * N + 8] = (kFmtLMask0 >> (14 - i)) & 1;
    return true;
}

uint64_t ComputePbgraHash(const std::vector<BYTE>& px, int w, int h) {
    uint64_t hVal = 14695981039346656037ULL;
    auto mix = [&](uint64_t v) { hVal ^= v; hVal *= 1099511628211ULL; };
    mix(static_cast<uint64_t>(w));
    mix(static_cast<uint64_t>(h));
    if (px.empty()) return hVal;
    size_t step = px.size() / 4096;
    if (step < 4) step = 4;
    step &= ~static_cast<size_t>(3);
    for (size_t i = 0; i + 3 < px.size(); i += step) {
        uint32_t pix = static_cast<uint32_t>(px[i]) |
                       (static_cast<uint32_t>(px[i + 1]) << 8) |
                       (static_cast<uint32_t>(px[i + 2]) << 16);
        mix(pix);
    }
    return hVal;
}

D2D1_RECT_F ComputeAspectFitRect(float imgW, float imgH, const D2D1_RECT_F& box) {
    float bw = box.right - box.left, bh = box.bottom - box.top;
    if (imgW < 1.0f || imgH < 1.0f || bw < 2.0f || bh < 2.0f) return box;
    float scale = (bw / imgW < bh / imgH) ? (bw / imgW) : (bh / imgH);
    float dw = imgW * scale, dh = imgH * scale;
    float cx = (box.left + box.right) * 0.5f, cy = (box.top + box.bottom) * 0.5f;
    return { cx - dw * 0.5f, cy - dh * 0.5f, cx + dw * 0.5f, cy + dh * 0.5f };
}

std::vector<BYTE> BakeShotEditsToPbgra(const std::vector<BYTE>& src, int w, int h, const std::vector<ShotEditOp>& ops) {
    std::vector<BYTE> out = src;
    if (ops.empty() || w <= 0 || h <= 0 || out.size() < static_cast<size_t>(w) * static_cast<size_t>(h) * 4) return out;

    float minDim = static_cast<float>(w < h ? w : h);
    auto blendPixel = [&](int x, int y, float r, float g, float b, float a) {
        if (x < 0 || y < 0 || x >= w || y >= h || a <= 0.001f) return;
        size_t idx = (static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)) * 4;
        float inv = 1.0f - a;
        out[idx + 0] = static_cast<BYTE>(ClampF(out[idx + 0] * inv + b * 255.0f * a, 0.0f, 255.0f));
        out[idx + 1] = static_cast<BYTE>(ClampF(out[idx + 1] * inv + g * 255.0f * a, 0.0f, 255.0f));
        out[idx + 2] = static_cast<BYTE>(ClampF(out[idx + 2] * inv + r * 255.0f * a, 0.0f, 255.0f));
        out[idx + 3] = 255;
    };

    auto drawSegment = [&](float ax, float ay, float bx, float by, float radius, const D2D1_COLOR_F& col, float alpha) {
        float dx = bx - ax, dy = by - ay;
        float len = sqrtf(dx * dx + dy * dy);
        float pad = radius + 1.5f;
        int xMin = std::max<int>(0, static_cast<int>(floorf((ax < bx ? ax : bx) - pad)));
        int xMax = std::min<int>(w - 1, static_cast<int>(ceilf((ax > bx ? ax : bx) + pad)));
        int yMin = std::max<int>(0, static_cast<int>(floorf((ay < by ? ay : by) - pad)));
        int yMax = std::min<int>(h - 1, static_cast<int>(ceilf((ay > by ? ay : by) + pad)));
        float lenSq = len * len;
        for (int py = yMin; py <= yMax; ++py) {
            for (int px = xMin; px <= xMax; ++px) {
                float t = (lenSq > 1e-4f) ? ClampF(((px - ax) * dx + (py - ay) * dy) / lenSq, 0.0f, 1.0f) : 0.0f;
                float cx = ax + t * dx, cy = ay + t * dy;
                float d = sqrtf((px - cx) * (px - cx) + (py - cy) * (py - cy));
                if (d <= radius + 1.0f) {
                    float cov = ClampF(radius + 0.5f - d, 0.0f, 1.0f);
                    blendPixel(px, py, col.r, col.g, col.b, alpha * cov);
                }
            }
        }
    };

    for (const auto& op : ops) {
        float strokePx = std::max<float>(1.5f, op.thickness * (minDim / 600.0f));
        if (op.tool == ShotEditTool::Blur) {
            int x0 = std::max<int>(0, static_cast<int>(floorf((op.x0 < op.x1 ? op.x0 : op.x1) * w)));
            int x1 = std::min<int>(w, static_cast<int>(ceilf((op.x0 > op.x1 ? op.x0 : op.x1) * w)));
            int y0 = std::max<int>(0, static_cast<int>(floorf((op.y0 < op.y1 ? op.y0 : op.y1) * h)));
            int y1 = std::min<int>(h, static_cast<int>(ceilf((op.y0 > op.y1 ? op.y0 : op.y1) * h)));
            if (x1 <= x0 || y1 <= y0) continue;

            if (op.blurMode == ShotBlurMode::SolidBlack) {
                for (int py = y0; py < y1; ++py) {
                    for (int px = x0; px < x1; ++px) {
                        size_t idx = (static_cast<size_t>(py) * static_cast<size_t>(w) + static_cast<size_t>(px)) * 4;
                        out[idx + 0] = 16; out[idx + 1] = 14; out[idx + 2] = 14; out[idx + 3] = 255;
                    }
                }
            } else if (op.blurMode == ShotBlurMode::Gaussian) {
                // Fast 3-pass separable box blur (smooth Gaussian approximation) inside [x0..x1, y0..y1]
                int rw = x1 - x0, rh = y1 - y0;
                int rad = std::max<int>(5, static_cast<int>(minDim / 60.0f));
                if (rad > 28) rad = 28;
                std::vector<BYTE> tmp(static_cast<size_t>(rw) * static_cast<size_t>(rh) * 4);
                for (int pass = 0; pass < 3; ++pass) {
                    // Horizontal pass: out -> tmp
                    for (int py = 0; py < rh; ++py) {
                        int sy = y0 + py;
                        for (int px = 0; px < rw; ++px) {
                            int l = std::max<int>(0, px - rad);
                            int r = std::min<int>(rw - 1, px + rad);
                            uint32_t sb = 0, sg = 0, sr = 0, cnt = static_cast<uint32_t>(r - l + 1);
                            for (int kx = l; kx <= r; ++kx) {
                                size_t si = (static_cast<size_t>(sy) * static_cast<size_t>(w) + static_cast<size_t>(x0 + kx)) * 4;
                                sb += out[si + 0]; sg += out[si + 1]; sr += out[si + 2];
                            }
                            size_t ti = (static_cast<size_t>(py) * static_cast<size_t>(rw) + static_cast<size_t>(px)) * 4;
                            tmp[ti + 0] = static_cast<BYTE>(sb / cnt);
                            tmp[ti + 1] = static_cast<BYTE>(sg / cnt);
                            tmp[ti + 2] = static_cast<BYTE>(sr / cnt);
                            tmp[ti + 3] = 255;
                        }
                    }
                    // Vertical pass: tmp -> out
                    for (int py = 0; py < rh; ++py) {
                        int t = std::max<int>(0, py - rad);
                        int b = std::min<int>(rh - 1, py + rad);
                        uint32_t cnt = static_cast<uint32_t>(b - t + 1);
                        for (int px = 0; px < rw; ++px) {
                            uint32_t sb = 0, sg = 0, sr = 0;
                            for (int ky = t; ky <= b; ++ky) {
                                size_t ti = (static_cast<size_t>(ky) * static_cast<size_t>(rw) + static_cast<size_t>(px)) * 4;
                                sb += tmp[ti + 0]; sg += tmp[ti + 1]; sr += tmp[ti + 2];
                            }
                            size_t di = (static_cast<size_t>(y0 + py) * static_cast<size_t>(w) + static_cast<size_t>(x0 + px)) * 4;
                            out[di + 0] = static_cast<BYTE>(sb / cnt);
                            out[di + 1] = static_cast<BYTE>(sg / cnt);
                            out[di + 2] = static_cast<BYTE>(sr / cnt);
                            out[di + 3] = 255;
                        }
                    }
                }
            } else {
                // Mosaic pixelation
                int block = std::max<int>(8, static_cast<int>(minDim / 44.0f));
                for (int by = y0; by < y1; by += block) {
                    for (int bx = x0; bx < x1; bx += block) {
                        int bx1 = std::min<int>(bx + block, x1);
                        int by1 = std::min<int>(by + block, y1);
                        uint64_t sb = 0, sg = 0, sr = 0, cnt = 0;
                        for (int py = by; py < by1; ++py) {
                            for (int px = bx; px < bx1; ++px) {
                                size_t idx = (static_cast<size_t>(py) * static_cast<size_t>(w) + static_cast<size_t>(px)) * 4;
                                sb += out[idx + 0]; sg += out[idx + 1]; sr += out[idx + 2]; ++cnt;
                            }
                        }
                        if (cnt == 0) continue;
                        BYTE ab = static_cast<BYTE>(sb / cnt), ag = static_cast<BYTE>(sg / cnt), ar = static_cast<BYTE>(sr / cnt);
                        for (int py = by; py < by1; ++py) {
                            for (int px = bx; px < bx1; ++px) {
                                size_t idx = (static_cast<size_t>(py) * static_cast<size_t>(w) + static_cast<size_t>(px)) * 4;
                                out[idx + 0] = ab; out[idx + 1] = ag; out[idx + 2] = ar; out[idx + 3] = 255;
                            }
                        }
                    }
                }
            }
        } else if (op.tool == ShotEditTool::Pen || op.tool == ShotEditTool::Marker) {
            float rad = (op.tool == ShotEditTool::Marker) ? (strokePx * 2.2f) : (strokePx * 0.55f);
            float al = (op.tool == ShotEditTool::Marker) ? 0.34f : 1.0f;
            if (op.pts.size() == 1) {
                float px = op.pts[0].x * w, py = op.pts[0].y * h;
                drawSegment(px, py, px, py, rad, op.color, al);
            } else {
                for (size_t i = 1; i < op.pts.size(); ++i) {
                    drawSegment(op.pts[i - 1].x * w, op.pts[i - 1].y * h, op.pts[i].x * w, op.pts[i].y * h, rad, op.color, al);
                }
            }
        } else if (op.tool == ShotEditTool::Rect) {
            float x0 = (op.x0 < op.x1 ? op.x0 : op.x1) * w, x1 = (op.x0 > op.x1 ? op.x0 : op.x1) * w;
            float y0 = (op.y0 < op.y1 ? op.y0 : op.y1) * h, y1 = (op.y0 > op.y1 ? op.y0 : op.y1) * h;
            float rad = strokePx * 0.55f;
            drawSegment(x0, y0, x1, y0, rad, op.color, 1.0f);
            drawSegment(x1, y0, x1, y1, rad, op.color, 1.0f);
            drawSegment(x1, y1, x0, y1, rad, op.color, 1.0f);
            drawSegment(x0, y1, x0, y0, rad, op.color, 1.0f);
        } else if (op.tool == ShotEditTool::Arrow) {
            float ax = op.x0 * w, ay = op.y0 * h, bx = op.x1 * w, by = op.y1 * h;
            float rad = strokePx * 0.55f;
            float ang = atan2f(by - ay, bx - ax);
            float headLen = std::max<float>(16.0f, strokePx * 4.2f);
            float shaftEndX = bx - cosf(ang) * (headLen * 0.65f);
            float shaftEndY = by - sinf(ang) * (headLen * 0.65f);
            drawSegment(ax, ay, shaftEndX, shaftEndY, rad, op.color, 1.0f);

            // Filled triangular arrowhead
            float h1x = bx + cosf(ang + 2.68f) * headLen, h1y = by + sinf(ang + 2.68f) * headLen;
            float h2x = bx + cosf(ang - 2.68f) * headLen, h2y = by + sinf(ang - 2.68f) * headLen;
            int minX = std::max<int>(0, static_cast<int>(floorf(std::min<float>(bx, std::min<float>(h1x, h2x)))));
            int maxX = std::min<int>(w - 1, static_cast<int>(ceilf(std::max<float>(bx, std::max<float>(h1x, h2x)))));
            int minY = std::max<int>(0, static_cast<int>(floorf(std::min<float>(by, std::min<float>(h1y, h2y)))));
            int maxY = std::min<int>(h - 1, static_cast<int>(ceilf(std::max<float>(by, std::max<float>(h1y, h2y)))));
            auto edgeFn = [](float x0, float y0, float x1, float y1, float px, float py) {
                return (px - x0) * (y1 - y0) - (py - y0) * (x1 - x0);
            };
            for (int py = minY; py <= maxY; ++py) {
                for (int px = minX; px <= maxX; ++px) {
                    float e0 = edgeFn(bx, by, h1x, h1y, static_cast<float>(px), static_cast<float>(py));
                    float e1 = edgeFn(h1x, h1y, h2x, h2y, static_cast<float>(px), static_cast<float>(py));
                    float e2 = edgeFn(h2x, h2y, bx, by, static_cast<float>(px), static_cast<float>(py));
                    if ((e0 >= 0 && e1 >= 0 && e2 >= 0) || (e0 <= 0 && e1 <= 0 && e2 <= 0)) {
                        blendPixel(px, py, op.color.r, op.color.g, op.color.b, 1.0f);
                    }
                }
            }
            drawSegment(bx, by, h1x, h1y, 0.8f, op.color, 1.0f);
            drawSegment(bx, by, h2x, h2y, 0.8f, op.color, 1.0f);
        }
    }
    return out;
}

bool SavePbgraToPngFile(const std::vector<BYTE>& pbgra, int w, int h, const std::wstring& filePath) {
    if (pbgra.empty() || w <= 0 || h <= 0 || filePath.empty()) return false;
    ComPtr<IWICImagingFactory> wic;
    if (FAILED(CoCreateInstance(kCLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                kIID_IWICImagingFactory, reinterpret_cast<void**>(wic.Put()))) || !wic) return false;
    ComPtr<IWICStream> stream;
    if (FAILED(wic->CreateStream(stream.Put())) || !stream) return false;
    if (FAILED(stream->InitializeFromFilename(filePath.c_str(), GENERIC_WRITE))) return false;
    ComPtr<IWICBitmapEncoder> enc;
    if (FAILED(wic->CreateEncoder(kGuidContainerFormatPng, nullptr, enc.Put())) || !enc) return false;
    if (FAILED(enc->Initialize(stream.Get(), WICBitmapEncoderNoCache))) return false;
    ComPtr<IWICBitmapFrameEncode> frame;
    if (FAILED(enc->CreateNewFrame(frame.Put(), nullptr)) || !frame) return false;
    if (FAILED(frame->Initialize(nullptr))) return false;
    if (FAILED(frame->SetSize(static_cast<UINT>(w), static_cast<UINT>(h)))) return false;
    WICPixelFormatGUID pf = kGuidWic32bppPBGRA;
    if (FAILED(frame->SetPixelFormat(&pf))) return false;
    if (FAILED(frame->WritePixels(static_cast<UINT>(h), static_cast<UINT>(w * 4),
                                  static_cast<UINT>(pbgra.size()), const_cast<BYTE*>(pbgra.data())))) return false;
    if (FAILED(frame->Commit())) return false;
    return SUCCEEDED(enc->Commit());
}

bool SavePbgraToDesktopPng(const std::vector<BYTE>& pbgra, int w, int h, std::wstring& outSavedPath,
                           const wchar_t* prefix = L"Screenshot") {
    std::wstring deskDir = GetKnownFolderPathSafe(kFolderIdDesktop, L"%USERPROFILE%\\Desktop");
    if (deskDir.empty()) return false;
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    wchar_t baseBuf[96] = {};
    _snwprintf_s(baseBuf, _TRUNCATE, L"\\%s_%04u%02u%02u_%02u%02u%02u",
                 prefix ? prefix : L"Screenshot",
                 st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
    std::wstring candidate = deskDir + baseBuf + L".png";
    for (int suffix = 1; suffix <= 99 && GetFileAttributesW(candidate.c_str()) != INVALID_FILE_ATTRIBUTES; ++suffix) {
        wchar_t sBuf[16] = {};
        swprintf_s(sBuf, L"_%d.png", suffix);
        candidate = deskDir + baseBuf + sBuf;
    }
    outSavedPath = candidate;
    return SavePbgraToPngFile(pbgra, w, h, outSavedPath);
}

// ============================================================================
// WASAPI Callbacks
// ============================================================================
class VolumeNotifyCallback final : public IAudioEndpointVolumeCallback {
public:
    explicit VolumeNotifyCallback(UINT notifyMsg) : m_msg(notifyMsg) {}
    ULONG STDMETHODCALLTYPE AddRef() override { return static_cast<ULONG>(InterlockedIncrement(&m_ref)); }
    ULONG STDMETHODCALLTYPE Release() override { ULONG r = static_cast<ULONG>(InterlockedDecrement(&m_ref)); if (r == 0) delete this; return r; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, VOID** ppv) override {
        if (!ppv) return E_POINTER;
        if (GuidEquals(riid, kIID_IUnknown) || GuidEquals(riid, kIID_IAudioEndpointVolumeCallback)) {
            AddRef(); *ppv = static_cast<IAudioEndpointVolumeCallback*>(this); return S_OK;
        }
        *ppv = nullptr; return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA pNotify) override {
        if (!pNotify) return S_OK;
        HWND hwnd = g_overlayHwnd.load();
        if (hwnd && IsWindow(hwnd)) {
            WPARAM volInt = static_cast<WPARAM>(roundf(ClampF(pNotify->fMasterVolume, 0.0f, 1.0f) * 1000.0f));
            PostMessageW(hwnd, m_msg, volInt, pNotify->bMuted ? 1 : 0);
        }
        return S_OK;
    }
private:
    LONG m_ref = 1;
    UINT m_msg;
};

class AudioDeviceNotifyClient final : public IMMNotificationClient {
public:
    ULONG STDMETHODCALLTYPE AddRef() override { return static_cast<ULONG>(InterlockedIncrement(&m_ref)); }
    ULONG STDMETHODCALLTYPE Release() override { ULONG r = static_cast<ULONG>(InterlockedDecrement(&m_ref)); if (r == 0) delete this; return r; }
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, VOID** ppv) override {
        if (!ppv) return E_POINTER;
        if (GuidEquals(riid, kIID_IUnknown) || GuidEquals(riid, kIID_IMMNotificationClient)) {
            AddRef(); *ppv = static_cast<IMMNotificationClient*>(this); return S_OK;
        }
        *ppv = nullptr; return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR, DWORD) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR, const PROPERTYKEY) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(EDataFlow flow, ERole role, LPCWSTR) override {
        if (role == eConsole) {
            if (flow == eRender) g_loopbackReinitRequested.store(true);
            HWND hwnd = g_overlayHwnd.load();
            if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_AUDIO_DEVICE_CHANGED, 0, 0);
        }
        return S_OK;
    }
private:
    LONG m_ref = 1;
};

// ============================================================================
// Island States & Expanded Tabs
// ============================================================================
enum class IslandState {
    Idle = 0,          // Resting pill (Clock/Date/Weather OR Compact Media when playing!)
    VolumeHud,
    BrightnessHud,
    KeyboardLayout,
    LockKey,
    PrivacyToast,
    BluetoothToast,
    UsbToast,
    BatteryToast,
    TimerDoneToast,
    CalendarEventToast,
    ClipboardToast,
    DownloadToast,
    NotificationToast,
    ScreenshotToast,
    ColorPickerHud,
    VeilToast,
    Expanded,          // Full multi-tab Dynamic Island + ⚙ Settings!
    Count
};

enum class ExpandedTab {
    Media = 0,
    Weather = 1,
    System = 2,
    Audio = 3,
    Monitor = 4,
    Shelf = 5,
    Veil = 6,
    Settings = 7
};

UINT GetWindowDpiSafe(HWND hwnd) {
    HMODULE user32 = GetModuleHandleW(L"user32.dll");
    if (user32) {
        using Fn = UINT(WINAPI*)(HWND);
        auto fn = reinterpret_cast<Fn>(GetProcAddress(user32, "GetDpiForWindow"));
        if (fn && hwnd) { UINT dpi = fn(hwnd); if (dpi > 0) return dpi; }
    }
    HDC hdc = GetDC(nullptr);
    UINT dpi = hdc ? static_cast<UINT>(GetDeviceCaps(hdc, LOGPIXELSX)) : 96;
    if (hdc) ReleaseDC(nullptr, hdc);
    return dpi > 0 ? dpi : 96;
}

// ============================================================================
// Dynamic Island Complete Application
// ============================================================================
class DynamicIslandApp {
public:
    bool Init();
    void RunMessageLoop();
    void Shutdown();

private:
    // Theme-reactive color helpers (smoothly crossfade Dark <-> Light!)
    D2D1_COLOR_F PrimaryText(float alpha) const {
        return LerpColor(MakeColor(0.98f, 0.99f, 1.00f, alpha), MakeColor(0.06f, 0.08f, 0.13f, alpha), m_springTheme.value);
    }
    D2D1_COLOR_F SecondaryText(float alpha) const {
        return LerpColor(MakeColor(0.74f, 0.78f, 0.85f, alpha), MakeColor(0.32f, 0.36f, 0.44f, alpha), m_springTheme.value);
    }
    D2D1_COLOR_F SurfaceFill(float darkAlpha, float lightAlpha, float alpha) const {
        return LerpColor(MakeColor(1.0f, 1.0f, 1.0f, darkAlpha * alpha), MakeColor(0.06f, 0.09f, 0.16f, lightAlpha * alpha), m_springTheme.value);
    }

    // Lifecycle & Window
    static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
    LRESULT HandleMessage(UINT msg, WPARAM wp, LPARAM lp);
    bool CreateOverlayWindow();
    bool InitD2DResources();
    void ReleaseD2DResources();
    bool RecreateBackBuffer();
    void UpdateWindowPositionAndDpi();
    void ApplySettings();
    void ConfigureSpringsForPreset(AnimPreset preset);
    AnimPreset GetEffectivePreset() const;
    int GetEffectiveVolumeStep() const;
    int GetEffectiveBrightnessStep() const;
    WeatherProvider GetEffectiveWeatherProvider() const;
    AccentTheme GetEffectiveAccentTheme() const;
    int GetEffectiveGlassOpacity() const;
    int GetEffectiveScalePercent() const;
    int GetEffectiveTopMargin() const;
    int GetEffectiveOffsetX() const;
    bool GetEffectiveHideWinToasts() const;
    HMONITOR GetTargetMonitor(int* outCount = nullptr) const;
    void UpdateGlobalHotkeyRegistration();
    bool IsTabVisible(int tabIdx) const;
    ExpandedTab GetFirstVisibleTab() const;

    // Audio
    void InitAudioEndpoints();
    void ReleaseAudioEndpoints();
    void RebindAudioEndpoints();
    void SetSystemVolume(float scalar);
    void ToggleSystemMute();
    void ToggleMicMute();
    void ToggleCaffeine();
    void RefreshAudioMixerAndDevices();
    void SetAppSessionVolume(int idx, float scalar);
    void ToggleAppSessionMute(int idx);
    void SwitchDefaultAudioDevice(const std::wstring& deviceId);

    // Events & Clipboard / Drop Shelf
    void HandleDeviceChange(WPARAM wp, LPARAM lp);
    void HandlePowerBroadcast(WPARAM wp);
    void HandleSystemEvent(WPARAM eventCode, LPARAM extra);
    void HandleMediaUpdated(bool artChanged);
    void HandleClipboardUpdate();
    void HandleDropFiles(HDROP hDrop);
    void CopyTextToClipboard(const std::wstring& text);
    void PasteWithoutFormatting();
    void OpenQrForClipboard();
    void SelectWeatherCityIdx(int idx);
    void AddWeatherCity(const std::wstring& name);
    void AddWeatherCityFromClipboard();
    void RemoveWeatherCity(int savedIdx);
    void RebuildAlbumArtBitmap();
    void RebuildShotBitmaps();
    void StartColorPicker();
    void UpdateColorPicker();
    void SaveScreenshotByIndex(int idx, bool openExternally);
    void OpenScreenshotInPaint(int idx);
    void CopyScreenshotToClipboard(int idx);
    void DrawShotEditOp(const ShotEditOp& op, const ScreenshotEntry& src, const D2D1_RECT_F& imgRect, float alpha);
    void LaunchSnippingTool();

    // Input & State Machine
    void SetState(IslandState newState, float autoReturnSec = 0.0f, bool kickVelocity = true);
    void SwitchExpandedTab(ExpandedTab newTab);
    void DrawSingleExpandedTab(ExpandedTab tab, const D2D1_RECT_F& pillRect, float alpha);
    void HandleLeftClick(float dipX, float dipY);
    void HandleRightClick();
    void HandleMouseWheel(int delta, bool ctrlHeld, bool shiftHeld);
    void HandleDragSlider(float dipX);
    void SetCitySearchFocus(bool focus);
    void CloseCityPicker();
    void TriggerCitySearchNow();
    void SetVeilSearchFocus(bool focus);
    void PinAppFromPath(const std::wstring& rawTarget);
    void PinAppFromClipboard();
    void OpenCalendarPopup();
    void CloseCalendarPopup();
    void CheckCalendarEvents();
    void PlaySoftAlertSound();
    void OpenTranslatorModal();
    void PasteClipboardIntoTranslator();
    void CloseTranslatorModal();
    void TriggerTranslateNow();
    void CopyTranslationToClipboard();
    void CheckOutsideClickToClose();
    bool HitTestMainPill(float dipX, float dipY) const;
    bool HitTestSatBubble(float dipX, float dipY) const;
    bool HitTestIsland(float dipX, float dipY) const;
    bool CheckFullscreenActive() const;
    double GetInterpolatedMediaPos() const;
    int GetActiveLyricIndex(double posSec) const;
    float ComputeLyricLineProgress(int idx, double curPos) const;

    // Physics & Rendering
    static bool IsSpringMoving(const Spring& s);
    bool IsIslandCompletelyHidden() const;
    DWORD GetDesiredFrameIntervalMs() const;
    ID2D1SolidColorBrush* GetSolidBrush(const D2D1_COLOR_F& col);
    ID2D1SolidColorBrush* GetSolidBrush2(const D2D1_COLOR_F& col);
    ID2D1LinearGradientBrush* GetLinearGradBrush2(const D2D1_COLOR_F& c0, const D2D1_COLOR_F& c1,
                                                  D2D1_POINT_2F startPt, D2D1_POINT_2F endPt);
    IDWriteTextLayout* GetCachedTextLayout(const wchar_t* text, IDWriteTextFormat* fmt, float w, float h,
                                           DWRITE_TEXT_ALIGNMENT hAlign, bool wrap);
    void UpdatePhysics(float dt);
    void RenderFrame();
    void PresentFrame();

    // Layered Effects
    void DrawSoftShadow(const D2D1_RECT_F& pillRect, float radius, float alphaMul);
    void DrawAmbientAura(const D2D1_RECT_F& pillRect, float alphaMul);
    void DrawLiquidBridge(float mx, float sx, float cy, float r1, float r2, float stretchT,
                          ID2D1Brush* fillBrush, ID2D1Brush* rimBrush);
    void DrawPillBody(const D2D1_RECT_F& rect, float radius, float alphaMul,
                      bool withSpecular, bool withShimmer);

    // Content Renderers
    void DrawStateContent(IslandState state, const D2D1_RECT_F& pillRect, float alpha);
    void DrawRestingContent(const D2D1_RECT_F& pillRect, float alpha);
    std::wstring FormatIdleSlot(int slotType) const;
    void DrawSatelliteContent(const D2D1_RECT_F& satRect, float alpha);
    void DrawSideHudContent(const D2D1_RECT_F& sideRect, float alpha);
    void DrawMiniMediaBarContent(const D2D1_RECT_F& barRect, float alpha);
    void DrawVolumeHudContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawBrightnessHudContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawKeyboardLayoutContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawLockKeyContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawPrivacyToastContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawBluetoothToastContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawUsbToastContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawBatteryToastContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawDownloadToastContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawSimpleToastContent(const D2D1_RECT_F& pillRect, const wchar_t* title, const wchar_t* sub,
                                const D2D1_COLOR_F& col, float alpha);
    void DrawNotificationToastContent(const D2D1_RECT_F& pillRect, float alpha);
    ID2D1Bitmap* GetNotifIconBitmap(const ToastNotificationData& nf);
    void DrawNotifAppIcon(const ToastNotificationData& nf, const D2D1_RECT_F& rect, float radius, float alpha);
    void DrawScreenshotToastContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawColorPickerContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawVeilToastContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawBitmapFitRounded(ID2D1Bitmap* bmp, const D2D1_RECT_F& box, float radius, float alpha);

    // Expanded Multi-Tab Views
    void DrawExpandedContent(const D2D1_RECT_F& pillRect, float alpha);
    void DrawExpandedHeader(const D2D1_RECT_F& pillRect, float alpha);
    void DrawTabMedia(const D2D1_RECT_F& pillRect, float alpha);
    void DrawTabWeather(const D2D1_RECT_F& pillRect, float alpha);
    void DrawTabSystem(const D2D1_RECT_F& pillRect, float alpha);
    void DrawTabAudio(const D2D1_RECT_F& pillRect, float alpha);
    void DrawTabMonitor(const D2D1_RECT_F& pillRect, float alpha);
    void DrawTabShelf(const D2D1_RECT_F& pillRect, float alpha);
    void DrawTabVeil(const D2D1_RECT_F& pillRect, float alpha);
    void DrawTabSettings(const D2D1_RECT_F& pillRect, float alpha);
    std::vector<const VeilServerInfo*> GetFilteredVeilServers() const;
    void DrawShieldIcon(float cx, float cy, float scale, const D2D1_COLOR_F& color);
    void DrawVeilPowerButton(float cx, float cy, bool connected, bool connecting, bool hovered, float alpha);
    void DrawCountryFlag(const D2D1_RECT_F& rect, const std::wstring& cc, float alpha);

    // Vector Icons & Primitives
    void DrawToggleSwitch(float cx, float cy, bool on, float alpha);
    void DrawGearIcon(float cx, float cy, float radius, float angleRad, const D2D1_COLOR_F& col);
    void DrawEqualizer(float x, float cy, int bars, float barW, float gap, float maxH, float alpha);
    void DrawAlbumCover(const D2D1_RECT_F& rect, float radius, float alpha);
    void DrawWeatherIcon(float cx, float cy, float scale, int wmoCode, float alpha);
    void DrawSpeakerIcon(float cx, float cy, float level, bool muted, float alpha);
    void DrawSunIcon(float cx, float cy, float level, float alpha);
    void DrawMicIcon(float cx, float cy, float scale, bool muted, const D2D1_COLOR_F& color);
    void DrawCameraIcon(float cx, float cy, float scale, const D2D1_COLOR_F& color);
    void DrawBluetoothIcon(float cx, float cy, float scale, const D2D1_COLOR_F& color);
    void DrawUsbIcon(float cx, float cy, float scale, const D2D1_COLOR_F& color);
    void DrawBatteryGlyph(float cx, float cy, float level, bool charging, float alpha);
    void DrawCircularRing(float cx, float cy, float radius, float frac, const D2D1_COLOR_F& col, float alpha);
    void DrawTextAligned(const wchar_t* text, IDWriteTextFormat* fmt, const D2D1_RECT_F& rect,
                         const D2D1_COLOR_F& color, DWRITE_TEXT_ALIGNMENT hAlign = DWRITE_TEXT_ALIGNMENT_LEADING);
    void DrawTextWrapped(const wchar_t* text, IDWriteTextFormat* fmt, const D2D1_RECT_F& rect,
                         const D2D1_COLOR_F& color);
    void DrawKaraokeLine(const wchar_t* text, IDWriteTextFormat* fmt, const D2D1_RECT_F& rect,
                         float progress01, float alpha);

    // Win32 / D2D
    static constexpr UINT_PTR kTimerPastePlain = 1;
    HWND m_hwnd = nullptr;
    HWND m_pasteTargetHwnd = nullptr;
    HDC m_memDC = nullptr;
    HBITMAP m_dibBitmap = nullptr;
    HBITMAP m_oldBitmap = nullptr;
    void* m_dibBits = nullptr;
    int m_pixelW = 0, m_pixelH = 0;
    int m_winX = 0, m_winY = 0;
    float m_dpiScale = 1.0f, m_totalScale = 1.0f;

    ComPtr<ID2D1Factory> m_d2dFactory;
    ComPtr<ID2D1DCRenderTarget> m_rt;
    ComPtr<ID2D1SolidColorBrush> m_solidBrushPool[8];
    int m_solidBrushNext = 0;
    ComPtr<ID2D1RoundedRectangleGeometry> m_cachedClipGeo;
    D2D1_RECT_F m_cachedClipRect = {};
    float m_cachedClipR = -1.0f;
    ComPtr<ID2D1RoundedRectangleGeometry> m_artClipGeo;
    D2D1_RECT_F m_artClipRect = {};
    float m_artClipR = -1.0f;
    struct LinGrad2Entry {
        D2D1_COLOR_F c0 = {}, c1 = {};
        ComPtr<ID2D1LinearGradientBrush> brush;
    };
    std::vector<LinGrad2Entry> m_linGrad2Cache;
    ComPtr<ID2D1LinearGradientBrush> m_pillBodyBrush;
    D2D1_COLOR_F m_pillBodyC0 = {}, m_pillBodyC1 = {}, m_pillBodyC2 = {};
    ComPtr<ID2D1RadialGradientBrush> m_pillSpecBrush;
    float m_pillSpecA = -1.0f;
    ComPtr<ID2D1LinearGradientBrush> m_pillRimBrush;
    D2D1_COLOR_F m_pillRimC0 = {}, m_pillRimC1 = {}, m_pillRimC2 = {};
    ComPtr<ID2D1RadialGradientBrush> m_auraBrush;
    D2D1_COLOR_F m_auraC0 = {}, m_auraC1 = {};
    ComPtr<ID2D1LinearGradientBrush> m_karaokeBrush;
    D2D1_COLOR_F m_karaokeC0 = {}, m_karaokeC1 = {}, m_karaokeC2 = {};
    float m_karaokeP = -1.0f;
    ComPtr<ID2D1Layer> m_clipLayer;
    ComPtr<ID2D1Layer> m_flagClipLayer;
    ComPtr<ID2D1Layer> m_artClipLayer;
    ComPtr<ID2D1StrokeStyle> m_roundStroke;
    ComPtr<ID2D1Bitmap> m_artBitmap;
    uint32_t m_uploadedArtGen = 0;

    struct TextLayoutCacheEntry {
        IDWriteTextFormat* fmt = nullptr;
        int wQ = 0;
        int hQ = 0;
        int align = 0;
        bool wrap = false;
        std::wstring text;
        ComPtr<IDWriteTextLayout> layout;
    };
    std::vector<TextLayoutCacheEntry> m_textLayoutCache;
    bool m_needsRepaint = true;
    bool m_deviceLost = false;
    DWORD m_deviceLostRetryTick = 0;

    ComPtr<IDWriteFactory> m_dwriteFactory;
    ComPtr<IDWriteTextFormat> m_fmtTitle;
    ComPtr<IDWriteTextFormat> m_fmtSubtitle;
    ComPtr<IDWriteTextFormat> m_fmtSmall;
    ComPtr<IDWriteTextFormat> m_fmtHud;
    ComPtr<IDWriteTextFormat> m_fmtBadge;
    ComPtr<IDWriteTextFormat> m_fmtBigTemp;
    ComPtr<IDWriteTextFormat> m_fmtLyricActive;

    // WASAPI
    ComPtr<IMMDeviceEnumerator> m_mmEnum;
    ComPtr<IAudioEndpointVolume> m_renderVol;
    ComPtr<IAudioEndpointVolume> m_captureVol;
    VolumeNotifyCallback* m_renderCb = nullptr;
    VolumeNotifyCallback* m_captureCb = nullptr;
    AudioDeviceNotifyClient* m_devClient = nullptr;

    // Config & Quick In-Island Preferences
    ModSettings m_cfg;
    QuickPrefs m_prefs;
    ThemePalette m_palette;

    // State & Tabs
    IslandState m_state = IslandState::Idle;
    IslandState m_renderedState = IslandState::Idle;
    ExpandedTab m_activeTab = ExpandedTab::Media;
    ExpandedTab m_prevTabBeforeSettings = ExpandedTab::Media;
    bool m_showLyricsMode = false;
    bool m_weatherDetailsMode = false;
    bool m_weatherCityPickerOpen = false;
    bool m_citySearchFocused = false;
    std::wstring m_citySearchQuery;
    std::vector<CitySearchItem> m_citySearchResults;
    bool m_citySearchLoading = false;
    float m_citySearchDebounce = 0.0f;
    uint32_t m_citySearchSeq = 0;
    bool m_systemMixerMode = false;
    float m_mixerRefreshTimer = 0.0f;
    int m_hoveredMixerIdx = -1;
    std::vector<AudioOutputDeviceInfo> m_audioDevices;
    std::vector<AppAudioSessionInfo> m_appSessions;
    double m_lyricsOffsetSec = 0.0;
    float m_autoReturnTimer = 0.0f;

    // Input & Outside Click Detection
    bool m_isHovered = false;
    bool m_isPressed = false;
    bool m_trackingMouse = false;
    bool m_prevGlobalLmb = false;
    bool m_prevGlobalRmb = false;
    int m_hoveredSlider = 0;  // 0 none, 1 vol, 2 bright, 3 media seek
    int m_draggingSlider = 0; // 0 none, 1 vol, 2 bright, 3 media seek
    float m_rawMouseDipX = kCanvasW * 0.5f;
    float m_rawMouseDipY = kBaseTopPad + 18.0f;
    bool m_ignoreNextClipUpdate = false;

    // Live Data Mirrors
    float m_volume = 0.65f;
    bool m_volumeMuted = false;
    bool m_micMuted = false;
    bool m_audioInitialized = false;
    float m_brightness = 0.75f;
    bool m_brightnessSupported = false;

    std::wstring m_layoutCode = L"EN", m_layoutName = L"English";
    std::wstring m_lockName = L"Caps Lock";
    bool m_lockOn = false;

    bool m_micActive = false, m_camActive = false;
    std::wstring m_privacyTitle = LText(L"Microphone", L"Микрофон"), m_privacySub = LText(L"Active", L"Активен");
    bool m_privacyIsMicMuteToast = false;

    std::wstring m_btName = L"Bluetooth";
    bool m_btConnected = true;
    int m_btBattery = -1;
    std::vector<BluetoothDeviceSnapshot> m_connectedBt;

    std::wstring m_usbDrivePath, m_usbTitle = LText(L"USB Drive", L"USB-диск"), m_usbSub = LText(L"Connected", L"Подключён");
    bool m_usbInserted = true;

    bool m_hasBattery = false, m_isCharging = false;
    int m_batteryPercent = 100;
    bool m_lowBatWarn20 = false, m_lowBatWarn10 = false;
    std::wstring m_batTitle = LText(L"Charging", L"Зарядка"), m_batSub = LText(L"On AC Power", L"От сети");

    MediaSnapshot m_mediaSnap;
    WeatherSnapshot m_weatherSnap;
    float m_cpuUsage = 0.0f, m_ramUsage = 0.0f;
    float m_ramUsedGb = 0.0f, m_ramTotalGb = 0.0f;
    bool m_gpuValid = false;
    std::wstring m_gpuName;
    float m_gpuUsage = 0.0f;
    int m_gpuTempC = -1;
    float m_gpuVramUsedGb = 0.0f, m_gpuVramTotalGb = 0.0f;
    int m_gpuPowerW = -1;
    std::vector<DiskDriveInfo> m_disks;
    float m_histSampleTimer = 0.0f;
    std::deque<float> m_histCpu, m_histRam, m_histGpu, m_histNetDown, m_histNetUp;
    double m_netDownBps = 0.0, m_netUpBps = 0.0;
    bool m_caffeineOn = false;
    bool m_dlActive = false;
    std::wstring m_dlFileName;
    uint64_t m_dlBytes = 0;
    double m_dlSpeedBps = 0.0;
    std::wstring m_doneDlName, m_doneDlPath;
    uint64_t m_doneDlBytes = 0;
    float m_bands[8] = {};
    bool m_realAudioActive = false;

    // Timer (Extended H:M:S) & Calendar Events
    bool m_timerRunning = false;
    bool m_timerPopupOpen = false;
    bool m_appAddMenuOpen = false;
    int m_timerSetH = 0;
    int m_timerSetM = 5;
    int m_timerSetS = 0;
    float m_timerTotalSec = 300.0f;
    float m_timerRemSec = 0.0f;

    bool m_calPopupOpen = false;
    int m_calViewYear = 2026;
    int m_calViewMonth = 1;
    int m_calSelDay = 1;
    int m_calEvHour = 12;
    int m_calEvMin = 0;
    std::wstring m_calEvText;
    bool m_calInputFocused = false;
    float m_calCheckTimer = 0.0f;
    std::wstring m_calAlertTitle = LText(L"Calendar Reminder", L"Событие календаря");
    std::wstring m_calAlertBody;

    // Shelf (Clipboard History, Screenshot Studio, Color Picker & Dropped Files)
    std::deque<std::wstring> m_clipHistory;
    std::deque<std::wstring> m_droppedFiles;
    std::wstring m_clipToastTitle = LText(L"Copied to clipboard", L"Скопировано в буфер");
    std::wstring m_clipToastSub = LText(L"Text copied to clipboard", L"Текст сохранён в буфер");
    D2D1_COLOR_F m_clipToastColor = MakeColor(0.24f, 0.86f, 0.64f);
    std::deque<ScreenshotEntry> m_shotHistory;
    int m_selectedShotIdx = 0;
    bool m_shelfShotMode = false;
    int m_copiedShotIdx = -1;
    float m_copiedShotTimer = 0.0f;
    int m_sysConfirmAction = 0;   // 0 = none, 1 = Sleep, 2 = Empty Recycle Bin
    float m_sysConfirmTimer = 0.0f;
    int m_idleSlotMenuIdx = -1;   // -1 = closed, 0..5 = Idle slot dropdown in Settings
    int m_settingsPage = 0;       // 0 = Основные, 1 = Вид и экран
    ShotEditTool m_shotTool = ShotEditTool::Pen;
    ShotBlurMode m_shotBlurMode = ShotBlurMode::Mosaic;
    bool m_shotBlurMenuOpen = false;
    int m_shotColorIdx = 0;
    int m_shotThickIdx = 1;
    std::vector<ShotEditOp> m_shotEditOps;
    ShotEditOp m_activeEditOp;
    bool m_drawingShotEdit = false;
    D2D1_RECT_F m_shotCanvasImgRect = {};
    bool m_shelfQrOpen = false;
    int m_qrSize = 0;
    std::vector<uint8_t> m_qrModules;
    std::wstring m_qrLabel;

    // Quick Translator Modal on Shelf (Google Translate + MyMemory fallback)
    bool m_shelfTranslateOpen = false;
    bool m_trInputFocused = false;
    std::wstring m_trSourceText;
    std::wstring m_trResultText;
    std::wstring m_trDetectedLang;
    int m_trTargetIdx = 0; // 0=Авто (RU<->EN), 1=RU, 2=EN, 3=DE, 4=FR, 5=ES
    bool m_trLoading = false;
    float m_trDebounce = 0.0f;
    uint32_t m_trSeq = 0;
    float m_trCopiedTimer = 0.0f;

    // Veil VPN Local API v1 State
    VeilSnapshot m_veilSnap;
    int m_veilScrollOffset = 0;
    bool m_veilFavOnly = false;
    bool m_veilSortByPing = false;
    int m_veilSubFilterIdx = -1; // -1 = All subscriptions, 0..N-1 = specific subscription
    bool m_veilSearchFocused = false;
    std::wstring m_veilSearchQuery;
    std::wstring m_veilToastTitle;
    std::wstring m_veilToastSub;
    bool m_veilToastConnected = false;

    // Windows Toast Notification & Color Picker
    ToastNotificationData m_notifData;
    std::deque<ToastNotificationData> m_notifHistory;
    std::unordered_map<std::wstring, ComPtr<ID2D1Bitmap>> m_notifIconCache;
    int m_openNotifIdx = -1;
    bool m_colorPickerActive = false;
    D2D1_COLOR_F m_pickedColor = MakeColor(0.24f, 0.78f, 1.0f);
    std::wstring m_pickedHex = L"#3DC7FF";

    // Timers
    float m_elapsedTime = 0.0f;
    float m_shimmerPhase = 2.0f;
    float m_fullscreenCheckTimer = 0.0f;
    bool m_isFullscreenHidden = false;
    bool m_topEdgePeekActive = false;
    float m_topEdgePeekHoldTimer = 0.0f;
    LARGE_INTEGER m_qpcFreq = {};
    LARGE_INTEGER m_lastFrameTime = {};

    // Springs
    Spring m_springW, m_springH, m_springR, m_springY;
    Spring m_springScaleX, m_springScaleY;
    Spring m_springBubbleSep, m_springBubbleSize;
    Spring m_springHover, m_springContentAlpha, m_springContentScale;
    Spring m_springVolVal, m_springBrightVal, m_springHudStretch;
    Spring m_springVisibility, m_springAura;
    Spring m_springTheme;     // 0 = Dark, 1 = Light
    Spring m_springGearSpin;  // Rotates gear on Settings toggle
    Spring m_springTabAnim;   // 0..1 tab transition spring
    ExpandedTab m_prevTab = ExpandedTab::Media;
    float m_tabAnimDir = 1.0f; // +1 when switching right, -1 when switching left
    Spring m_springArtScale;  // Cover art spring bounce on Play/Pause
    Spring m_springSliderHover[2];
    Spring m_springLyricScroll;   // Apple-Music style continuous vertical scroll index
    Spring m_springCompactSlide;  // Smooth vertical slide-in for compact lyric/title changes
    Spring m_springSideHudVis;    // 0 = hidden, 1 = floating vertical side volume/brightness pill
    Spring m_springMiniBarVis;    // 0 = hidden, 1 = floating 1-line mini lyrics/music pill under Expanded island
    Spring m_springMiniSlide;     // Smooth vertical slide-in for mini bar lyric changes
    float m_sideHudTimer = 0.0f;
    bool m_sideHudIsBrightness = false;
    bool m_miniBarKeepWhilePaused = false;
    std::wstring m_compactPrevLabel;
    std::wstring m_compactCurrLabel;
    std::wstring m_miniPrevLine;
    std::wstring m_miniCurrLine;
    std::wstring m_lastLyricTrackKey;

    D2D1_COLOR_F m_currAccentA = MakeColor(0.56f, 0.44f, 1.00f);
    D2D1_COLOR_F m_currAccentB = MakeColor(0.22f, 0.76f, 1.00f);

    D2D1_RECT_F m_pillRect = {};
    D2D1_RECT_F m_satRect = {};
    D2D1_RECT_F m_sideHudRect = {};
    D2D1_RECT_F m_miniBarRect = {};
    bool m_satVisible = false;
    bool m_sideHudVisible = false;
    bool m_miniBarVisible = false;
};

// ============================================================================
// DynamicIslandApp Implementation
// ============================================================================
AnimPreset DynamicIslandApp::GetEffectivePreset() const {
    if (m_prefs.presetOverride >= 0 && m_prefs.presetOverride <= 3) {
        return static_cast<AnimPreset>(m_prefs.presetOverride);
    }
    return m_cfg.animPreset;
}

int DynamicIslandApp::GetEffectiveVolumeStep() const {
    if (m_prefs.volumeStepOverride >= 1 && m_prefs.volumeStepOverride <= 25) {
        return m_prefs.volumeStepOverride;
    }
    return static_cast<int>(ClampF(static_cast<float>(m_cfg.volumeScrollStep), 1.0f, 25.0f));
}

int DynamicIslandApp::GetEffectiveBrightnessStep() const {
    if (m_prefs.brightnessStepOverride >= 1 && m_prefs.brightnessStepOverride <= 25) {
        return m_prefs.brightnessStepOverride;
    }
    return static_cast<int>(ClampF(static_cast<float>(m_cfg.brightnessScrollStep), 1.0f, 25.0f));
}

WeatherProvider DynamicIslandApp::GetEffectiveWeatherProvider() const {
    if (m_prefs.weatherProviderOverride >= 0 && m_prefs.weatherProviderOverride <= 2) {
        return static_cast<WeatherProvider>(m_prefs.weatherProviderOverride);
    }
    return m_cfg.weatherProvider;
}

AccentTheme DynamicIslandApp::GetEffectiveAccentTheme() const {
    if (m_prefs.accentOverride >= 0 && m_prefs.accentOverride <= 4) {
        return static_cast<AccentTheme>(m_prefs.accentOverride);
    }
    return m_cfg.accentTheme;
}

int DynamicIslandApp::GetEffectiveGlassOpacity() const {
    if (m_prefs.glassOpacityOverride >= 70 && m_prefs.glassOpacityOverride <= 100) {
        return m_prefs.glassOpacityOverride;
    }
    return static_cast<int>(ClampF(static_cast<float>(m_cfg.glassOpacity), 70.0f, 100.0f));
}

int DynamicIslandApp::GetEffectiveScalePercent() const {
    if (m_prefs.scaleOverride >= 80 && m_prefs.scaleOverride <= 130) {
        return m_prefs.scaleOverride;
    }
    return static_cast<int>(ClampF(static_cast<float>(m_cfg.scalePercent), 80.0f, 130.0f));
}

int DynamicIslandApp::GetEffectiveTopMargin() const {
    if (m_prefs.topMarginOverride >= 0 && m_prefs.topMarginOverride <= 80) {
        return m_prefs.topMarginOverride;
    }
    return static_cast<int>(ClampF(static_cast<float>(m_cfg.topMargin), 0.0f, 80.0f));
}

int DynamicIslandApp::GetEffectiveOffsetX() const {
    return static_cast<int>(ClampF(static_cast<float>(m_cfg.offsetX + m_prefs.offsetXOverride), -600.0f, 600.0f));
}

bool DynamicIslandApp::GetEffectiveHideWinToasts() const {
    if (m_prefs.hideWinToastsOverride >= 0) {
        return m_prefs.hideWinToastsOverride != 0;
    }
    return m_cfg.hideWindowsToasts;
}

struct MonEnumEntry {
    HMONITOR hMon;
    RECT rc;
    bool isPrimary;
};

static BOOL CALLBACK EnumMonProc(HMONITOR hMon, HDC, LPRECT, LPARAM lp) {
    auto* list = reinterpret_cast<std::vector<MonEnumEntry>*>(lp);
    MONITORINFO mi = {};
    mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMon, &mi)) {
        list->push_back({ hMon, mi.rcMonitor, (mi.dwFlags & MONITORINFOF_PRIMARY) != 0 });
    }
    return TRUE;
}

HMONITOR DynamicIslandApp::GetTargetMonitor(int* outCount) const {
    std::vector<MonEnumEntry> mons;
    EnumDisplayMonitors(nullptr, nullptr, EnumMonProc, reinterpret_cast<LPARAM>(&mons));
    std::sort(mons.begin(), mons.end(), [](const MonEnumEntry& a, const MonEnumEntry& b) {
        if (a.isPrimary != b.isPrimary) return a.isPrimary;
        if (a.rc.left != b.rc.left) return a.rc.left < b.rc.left;
        return a.rc.top < b.rc.top;
    });
    if (outCount) *outCount = static_cast<int>(mons.size());
    if (mons.empty()) return MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY);
    int idx = m_prefs.monitorIdx;
    if (idx < 0 || idx >= static_cast<int>(mons.size())) idx = 0;
    return mons[idx].hMon;
}

void DynamicIslandApp::UpdateGlobalHotkeyRegistration() {
    if (!m_hwnd || !IsWindow(m_hwnd)) return;
    UnregisterHotKey(m_hwnd, 103);
    if (m_prefs.enableGlobalHotkey) {
        RegisterHotKey(m_hwnd, 103, MOD_ALT | MOD_NOREPEAT, VK_SPACE);
    }
}

bool DynamicIslandApp::IsTabVisible(int tabIdx) const {
    if (tabIdx < 0 || tabIdx > 6) return false;
    if (tabIdx == static_cast<int>(ExpandedTab::Veil) && !m_cfg.enableVeilIntegration) return false;
    uint32_t m = m_prefs.visibleTabsMask & 0x7Fu;
    if (m == 0) m = 0x7Fu;
    return (m & (1u << tabIdx)) != 0;
}

ExpandedTab DynamicIslandApp::GetFirstVisibleTab() const {
    for (int i = 0; i < 7; ++i) {
        if (IsTabVisible(i)) return static_cast<ExpandedTab>(i);
    }
    return ExpandedTab::System;
}

bool DynamicIslandApp::Init() {
    QueryPerformanceFrequency(&m_qpcFreq);
    QueryPerformanceCounter(&m_lastFrameTime);

    m_cfg = GetSettingsSnapshot();
    LoadQuickPrefs(m_prefs);
    g_hideWinToasts.store(GetEffectiveHideWinToasts());
    g_weatherProviderOverride.store(m_prefs.weatherProviderOverride);
    if (m_prefs.activeCityIdx > 0 && m_prefs.activeCityIdx <= static_cast<int>(m_prefs.savedCities.size())) {
        std::lock_guard<std::mutex> clk(g_weatherCityMutex);
        g_weatherCityOverrideActive = true;
        g_weatherCityOverride = m_prefs.savedCities[m_prefs.activeCityIdx - 1];
    }
    WakeWeatherThread();
    m_palette = GetThemePalette(GetEffectiveAccentTheme());
    m_currAccentA = m_palette.primary;
    m_currAccentB = m_palette.secondary;
    {
        std::lock_guard<std::mutex> vlk(g_veilMutex);
        m_veilSnap = g_veil;
    }

    SYSTEM_POWER_STATUS sps = {};
    if (GetSystemPowerStatus(&sps) && sps.BatteryFlag != 128 && sps.BatteryLifePercent <= 100) {
        m_hasBattery = true;
        m_isCharging = (sps.ACLineStatus == 1);
        m_batteryPercent = static_cast<int>(sps.BatteryLifePercent);
    }

    if (!CreateOverlayWindow()) return false;
    if (!InitD2DResources()) return false;

    InitAudioEndpoints();
    UpdateWindowPositionAndDpi();
    ConfigureSpringsForPreset(GetEffectivePreset());

    m_springW.Snap(176.0f);
    m_springH.Snap(34.0f);
    m_springR.Snap(17.0f);
    m_springY.Snap(-48.0f);
    m_springY.target = 0.0f;
    m_springScaleX.Snap(0.88f); m_springScaleX.target = 1.0f;
    m_springScaleY.Snap(0.88f); m_springScaleY.target = 1.0f;
    m_springBubbleSep.Snap(0.0f);
    m_springBubbleSize.Snap(34.0f);
    m_springHover.Snap(0.0f);
    m_springContentAlpha.Snap(1.0f);
    m_springContentScale.Snap(1.0f);
    m_springVolVal.Snap(m_volume);
    m_springBrightVal.Snap(m_brightness);
    m_springHudStretch.Snap(0.0f);
    m_springVisibility.Snap(1.0f);
    m_springAura.Snap(0.08f);
    m_springTheme.Configure(280.0f, 30.0f);
    m_springTheme.Snap(m_prefs.lightTheme ? 1.0f : 0.0f);
    m_springGearSpin.Configure(300.0f, 22.0f);
    m_springGearSpin.Snap(0.0f);
    m_springTabAnim.Configure(290.0f, 26.0f);
    m_springTabAnim.Snap(1.0f);
    m_springArtScale.Configure(400.0f, 24.0f);
    m_springArtScale.Snap(1.0f);
    for (int i = 0; i < 2; ++i) {
        m_springSliderHover[i].Configure(420.0f, 30.0f);
        m_springSliderHover[i].Snap(0.0f);
    }
    m_springLyricScroll.Configure(185.0f, 22.0f);
    m_springLyricScroll.Snap(0.0f);
    m_springCompactSlide.Configure(260.0f, 26.0f);
    m_springCompactSlide.Snap(1.0f);
    m_springSideHudVis.Configure(360.0f, 26.0f);
    m_springSideHudVis.Snap(0.0f);
    m_springMiniBarVis.Configure(360.0f, 27.0f);
    m_springMiniBarVis.Snap(0.0f);
    m_springMiniSlide.Configure(260.0f, 26.0f);
    m_springMiniSlide.Snap(1.0f);

    m_shimmerPhase = 0.0f;
    UpdatePhysics(0.001f);
    RenderFrame();
    PresentFrame();

    ShowWindow(m_hwnd, SW_SHOWNOACTIVATE);
    return true;
}

bool DynamicIslandApp::CreateOverlayWindow() {
    HINSTANCE hInst = GetModModuleHandle();
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_DBLCLKS;
    wc.lpfnWndProc = StaticWndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kWindowClassName;

    ATOM atom = RegisterClassExW(&wc);
    if (!atom) return false;

    DWORD exStyle = WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE;
    m_hwnd = CreateWindowExW(exStyle, kWindowClassName, L"Dynamic Island", WS_POPUP,
                             0, 0, 100, 100, nullptr, nullptr, hInst, this);
    if (!m_hwnd) {
        UnregisterClassW(kWindowClassName, hInst);
        return false;
    }

    AddClipboardFormatListener(m_hwnd);
    DragAcceptFiles(m_hwnd, TRUE);
    // Global hotkeys: Alt+Shift+E -> Screenshot Editor, Alt+Shift+S -> Shelf, Alt+Space -> Toggle Island
    RegisterHotKey(m_hwnd, 101, MOD_ALT | MOD_SHIFT | MOD_NOREPEAT, 'E');
    RegisterHotKey(m_hwnd, 102, MOD_ALT | MOD_SHIFT | MOD_NOREPEAT, 'S');
    UpdateGlobalHotkeyRegistration();
    g_overlayHwnd.store(m_hwnd);
    return true;
}

bool DynamicIslandApp::InitD2DResources() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, kIID_ID2D1Factory, nullptr,
                                 reinterpret_cast<void**>(m_d2dFactory.Put()))) || !m_d2dFactory) return false;

    D2D1_RENDER_TARGET_PROPERTIES rtProps = {};
    rtProps.type = D2D1_RENDER_TARGET_TYPE_DEFAULT;
    rtProps.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
    rtProps.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
    rtProps.dpiX = 96.0f; rtProps.dpiY = 96.0f;
    if (FAILED(m_d2dFactory->CreateDCRenderTarget(&rtProps, m_rt.Put())) || !m_rt) return false;

    m_rt->SetAntialiasMode(D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    m_rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    D2D1_COLOR_F white = MakeColor(1.0f, 1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 8; ++i) {
        m_rt->CreateSolidColorBrush(&white, nullptr, m_solidBrushPool[i].Put());
    }
    m_solidBrushNext = 0;
    m_rt->CreateLayer(nullptr, m_clipLayer.Put());
    m_rt->CreateLayer(nullptr, m_flagClipLayer.Put());
    m_rt->CreateLayer(nullptr, m_artClipLayer.Put());

    D2D1_STROKE_STYLE_PROPERTIES sp = {};
    sp.startCap = D2D1_CAP_STYLE_ROUND; sp.endCap = D2D1_CAP_STYLE_ROUND;
    sp.dashCap = D2D1_CAP_STYLE_ROUND; sp.lineJoin = D2D1_LINE_JOIN_ROUND;
    sp.miterLimit = 10.0f; sp.dashStyle = D2D1_DASH_STYLE_SOLID;
    m_d2dFactory->CreateStrokeStyle(&sp, nullptr, 0, m_roundStroke.Put());

    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, kIID_IDWriteFactory,
                                   reinterpret_cast<IUnknown**>(m_dwriteFactory.Put()))) || !m_dwriteFactory) return false;

    auto makeFmt = [&](const wchar_t* font, DWRITE_FONT_WEIGHT w, float sz, ComPtr<IDWriteTextFormat>& out, bool wrap = false) {
        m_dwriteFactory->CreateTextFormat(font, nullptr, w, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL, sz, L"", out.Put());
        if (out) {
            out->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            out->SetWordWrapping(wrap ? DWRITE_WORD_WRAPPING_WRAP : DWRITE_WORD_WRAPPING_NO_WRAP);
            if (!wrap) {
                DWRITE_TRIMMING tr = { DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0 };
                ComPtr<IDWriteInlineObject> el;
                m_dwriteFactory->CreateEllipsisTrimmingSign(out.Get(), el.Put());
                out->SetTrimming(&tr, el.Get());
            }
        }
    };

    makeFmt(L"Segoe UI Variable Display", DWRITE_FONT_WEIGHT_SEMI_BOLD, 14.0f, m_fmtTitle);
    makeFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_NORMAL, 11.8f, m_fmtSubtitle);
    makeFmt(L"Segoe UI Variable Text", DWRITE_FONT_WEIGHT_SEMI_BOLD, 10.5f, m_fmtSmall);
    makeFmt(L"Segoe UI Variable Display", DWRITE_FONT_WEIGHT_SEMI_BOLD, 12.8f, m_fmtHud);
    makeFmt(L"Segoe UI Variable Display", DWRITE_FONT_WEIGHT_BOLD, 11.5f, m_fmtBadge);
    makeFmt(L"Segoe UI Variable Display", DWRITE_FONT_WEIGHT_BOLD, 30.0f, m_fmtBigTemp);
    makeFmt(L"Segoe UI Variable Display", DWRITE_FONT_WEIGHT_SEMI_BOLD, 14.5f, m_fmtLyricActive, true);
    return true;
}

void DynamicIslandApp::ReleaseD2DResources() {
    m_textLayoutCache.clear();
    m_artBitmap.Reset();
    m_notifIconCache.clear();
    for (auto& s : m_shotHistory) s.bmp.Reset();
    m_fmtLyricActive.Reset(); m_fmtBigTemp.Reset(); m_fmtBadge.Reset();
    m_fmtHud.Reset(); m_fmtSmall.Reset(); m_fmtSubtitle.Reset(); m_fmtTitle.Reset();
    m_dwriteFactory.Reset(); m_roundStroke.Reset();
    m_artClipLayer.Reset(); m_flagClipLayer.Reset(); m_clipLayer.Reset();
    m_cachedClipGeo.Reset(); m_cachedClipR = -1.0f;
    m_artClipGeo.Reset(); m_artClipR = -1.0f;
    m_linGrad2Cache.clear();
    m_pillBodyBrush.Reset(); m_pillSpecBrush.Reset(); m_pillSpecA = -1.0f;
    m_pillRimBrush.Reset(); m_auraBrush.Reset(); m_karaokeBrush.Reset(); m_karaokeP = -1.0f;
    for (int i = 0; i < 8; ++i) m_solidBrushPool[i].Reset();
    m_solidBrushNext = 0;
    m_rt.Reset(); m_d2dFactory.Reset();
    if (m_memDC) {
        if (m_oldBitmap) { SelectObject(m_memDC, m_oldBitmap); m_oldBitmap = nullptr; }
        DeleteDC(m_memDC); m_memDC = nullptr;
    }
    if (m_dibBitmap) { DeleteObject(m_dibBitmap); m_dibBitmap = nullptr; }
    m_dibBits = nullptr;
}

bool DynamicIslandApp::RecreateBackBuffer() {
    int nw = static_cast<int>(ceilf(kCanvasW * m_totalScale));
    int nh = static_cast<int>(ceilf(kCanvasH * m_totalScale));
    if (nw < 64) nw = 64; if (nh < 64) nh = 64;
    if (m_memDC && m_dibBitmap && m_pixelW == nw && m_pixelH == nh) return true;

    if (m_memDC) {
        if (m_oldBitmap) { SelectObject(m_memDC, m_oldBitmap); m_oldBitmap = nullptr; }
        DeleteDC(m_memDC); m_memDC = nullptr;
    }
    if (m_dibBitmap) { DeleteObject(m_dibBitmap); m_dibBitmap = nullptr; }

    HDC sdc = GetDC(nullptr);
    m_memDC = CreateCompatibleDC(sdc);
    ReleaseDC(nullptr, sdc);
    if (!m_memDC) return false;

    BITMAPINFO bmi = {};
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = nw;
    bmi.bmiHeader.biHeight = -nh;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;
    bmi.bmiHeader.biCompression = BI_RGB;

    m_dibBitmap = CreateDIBSection(m_memDC, &bmi, DIB_RGB_COLORS, &m_dibBits, nullptr, 0);
    if (!m_dibBitmap || !m_dibBits) return false;

    m_oldBitmap = static_cast<HBITMAP>(SelectObject(m_memDC, m_dibBitmap));
    m_pixelW = nw; m_pixelH = nh;
    return true;
}

void DynamicIslandApp::UpdateWindowPositionAndDpi() {
    UINT dpi = GetWindowDpiSafe(m_hwnd);
    m_dpiScale = static_cast<float>(dpi) / 96.0f;
    m_totalScale = m_dpiScale * (static_cast<float>(GetEffectiveScalePercent()) / 100.0f);
    RecreateBackBuffer();

    HMONITOR hMon = GetTargetMonitor();
    MONITORINFO mi = {}; mi.cbSize = sizeof(mi);
    if (GetMonitorInfoW(hMon, &mi)) {
        int monW = mi.rcMonitor.right - mi.rcMonitor.left;
        int cx = mi.rcMonitor.left + monW / 2 + static_cast<int>(GetEffectiveOffsetX() * m_dpiScale);
        m_winX = cx - m_pixelW / 2;
        m_winY = mi.rcMonitor.top + static_cast<int>((GetEffectiveTopMargin() - kBaseTopPad) * m_totalScale);
    }
}

void DynamicIslandApp::ConfigureSpringsForPreset(AnimPreset preset) {
    float kM = 360.0f, cM = 26.5f, kH = 400.0f, cH = 29.0f, kB = 340.0f, cB = 24.0f, kMi = 460.0f, cMi = 31.0f;
    if (preset == AnimPreset::Snappy) { kM = 540; cM = 35; kH = 580; cH = 37; kB = 500; cB = 32; kMi = 620; cMi = 38; }
    else if (preset == AnimPreset::Bouncy) { kM = 340; cM = 19.5f; kH = 370; cH = 21; kB = 320; cB = 17.5f; kMi = 420; cMi = 23; }
    else if (preset == AnimPreset::Silky) { kM = 240; cM = 24; kH = 260; cH = 25.5f; kB = 225; cB = 22; kMi = 320; cMi = 28; }

    m_springW.Configure(kM, cM); m_springH.Configure(kH, cH);
    m_springR.Configure(kM, cM + 2.0f); m_springY.Configure(kH, cH);
    m_springScaleX.Configure(kMi, cMi); m_springScaleY.Configure(kMi, cMi);
    m_springBubbleSep.Configure(kB, cB); m_springBubbleSize.Configure(kH, cH);
    m_springHover.Configure(380, 30); m_springContentAlpha.Configure(380, 36);
    m_springContentScale.Configure(380, 28); m_springVolVal.Configure(460, 34);
    m_springBrightVal.Configure(420, 32); m_springHudStretch.Configure(380, 22);
    m_springVisibility.Configure(260, 26); m_springAura.Configure(180, 22);
}

void DynamicIslandApp::ApplySettings() {
    ModSettings oldCfg = m_cfg;
    m_cfg = GetSettingsSnapshot();

    // Only clear an in-island override when its corresponding Windhawk setting actually changed
    bool prefsDirty = false;
    auto clearInt = [&](int& ov, int defVal, bool changed) {
        if (changed && ov != defVal) { ov = defVal; prefsDirty = true; }
    };
    clearInt(m_prefs.topMarginOverride, -1, m_cfg.topMargin != oldCfg.topMargin);
    clearInt(m_prefs.offsetXOverride, 0, m_cfg.offsetX != oldCfg.offsetX);
    clearInt(m_prefs.scaleOverride, 0, m_cfg.scalePercent != oldCfg.scalePercent);
    clearInt(m_prefs.glassOpacityOverride, 0, m_cfg.glassOpacity != oldCfg.glassOpacity);
    clearInt(m_prefs.accentOverride, -1, m_cfg.accentTheme != oldCfg.accentTheme);
    clearInt(m_prefs.presetOverride, -1, m_cfg.animPreset != oldCfg.animPreset);
    clearInt(m_prefs.volumeStepOverride, 0, m_cfg.volumeScrollStep != oldCfg.volumeScrollStep);
    clearInt(m_prefs.brightnessStepOverride, 0, m_cfg.brightnessScrollStep != oldCfg.brightnessScrollStep);
    if (m_cfg.weatherProvider != oldCfg.weatherProvider && m_prefs.weatherProviderOverride != -1) {
        m_prefs.weatherProviderOverride = -1;
        g_weatherProviderOverride.store(-1);
        prefsDirty = true;
    }
    clearInt(m_prefs.hideWinToastsOverride, -1, m_cfg.hideWindowsToasts != oldCfg.hideWindowsToasts);
    g_hideWinToasts.store(GetEffectiveHideWinToasts());
    if (prefsDirty) SaveQuickPrefs(m_prefs);

    if (m_cfg.weatherProvider != oldCfg.weatherProvider ||
        m_cfg.yandexWeatherApiKey != oldCfg.yandexWeatherApiKey ||
        m_cfg.weatherCity != oldCfg.weatherCity) {
        WakeWeatherThread();
    }
    if (m_cfg.enableVeilIntegration != oldCfg.enableVeilIntegration) {
        if (g_veilWakeEvent) SetEvent(g_veilWakeEvent);
        if (!m_cfg.enableVeilIntegration && m_activeTab == ExpandedTab::Veil) {
            m_activeTab = GetFirstVisibleTab();
        }
    }
    m_palette = GetThemePalette(GetEffectiveAccentTheme());
    ConfigureSpringsForPreset(GetEffectivePreset());
    UpdateWindowPositionAndDpi();
    if (m_hwnd && m_prefs.alwaysOnTop) {
        SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
    }
}

// ============================================================================
// WASAPI Audio Management
// ============================================================================
void DynamicIslandApp::InitAudioEndpoints() {
    if (FAILED(CoCreateInstance(kCLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL,
                                kIID_IMMDeviceEnumerator, reinterpret_cast<void**>(m_mmEnum.Put()))) || !m_mmEnum) return;
    m_devClient = new AudioDeviceNotifyClient();
    m_mmEnum->RegisterEndpointNotificationCallback(m_devClient);
    RebindAudioEndpoints();
    m_audioInitialized = true;
}

void DynamicIslandApp::ReleaseAudioEndpoints() {
    if (m_renderVol && m_renderCb) m_renderVol->UnregisterControlChangeNotify(m_renderCb);
    if (m_renderCb) { m_renderCb->Release(); m_renderCb = nullptr; }
    m_renderVol.Reset();
    if (m_captureVol && m_captureCb) m_captureVol->UnregisterControlChangeNotify(m_captureCb);
    if (m_captureCb) { m_captureCb->Release(); m_captureCb = nullptr; }
    m_captureVol.Reset();
    if (m_mmEnum && m_devClient) m_mmEnum->UnregisterEndpointNotificationCallback(m_devClient);
    if (m_devClient) { m_devClient->Release(); m_devClient = nullptr; }
    m_mmEnum.Reset();
}

void DynamicIslandApp::RebindAudioEndpoints() {
    if (!m_mmEnum) return;
    if (m_renderVol && m_renderCb) m_renderVol->UnregisterControlChangeNotify(m_renderCb);
    if (m_renderCb) { m_renderCb->Release(); m_renderCb = nullptr; }
    m_renderVol.Reset();
    if (m_captureVol && m_captureCb) m_captureVol->UnregisterControlChangeNotify(m_captureCb);
    if (m_captureCb) { m_captureCb->Release(); m_captureCb = nullptr; }
    m_captureVol.Reset();

    ComPtr<IMMDevice> rDev;
    if (SUCCEEDED(m_mmEnum->GetDefaultAudioEndpoint(eRender, eConsole, rDev.Put())) && rDev) {
        if (SUCCEEDED(rDev->Activate(kIID_IAudioEndpointVolume, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(m_renderVol.Put()))) && m_renderVol) {
            float sc = 0.5f; BOOL mu = FALSE;
            if (SUCCEEDED(m_renderVol->GetMasterVolumeLevelScalar(&sc))) m_volume = ClampF(sc, 0.0f, 1.0f);
            if (SUCCEEDED(m_renderVol->GetMute(&mu))) m_volumeMuted = (mu != FALSE);
            m_renderCb = new VolumeNotifyCallback(WM_APP_VOLUME_CHANGED);
            m_renderVol->RegisterControlChangeNotify(m_renderCb);
        }
    }
    ComPtr<IMMDevice> cDev;
    if (SUCCEEDED(m_mmEnum->GetDefaultAudioEndpoint(eCapture, eConsole, cDev.Put())) && cDev) {
        if (SUCCEEDED(cDev->Activate(kIID_IAudioEndpointVolume, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(m_captureVol.Put()))) && m_captureVol) {
            BOOL mu = FALSE;
            if (SUCCEEDED(m_captureVol->GetMute(&mu))) m_micMuted = (mu != FALSE);
            m_captureCb = new VolumeNotifyCallback(WM_APP_MIC_MUTE_CHANGED);
            m_captureVol->RegisterControlChangeNotify(m_captureCb);
        }
    }
    if (m_systemMixerMode) RefreshAudioMixerAndDevices();
}

void DynamicIslandApp::SetSystemVolume(float scalar) {
    float c = ClampF(scalar, 0.0f, 1.0f);
    m_volume = c;
    if (m_renderVol) {
        if (c > 0.005f && m_volumeMuted) { m_renderVol->SetMute(FALSE, nullptr); m_volumeMuted = false; }
        m_renderVol->SetMasterVolumeLevelScalar(c, nullptr);
    }
}

void DynamicIslandApp::ToggleSystemMute() {
    m_volumeMuted = !m_volumeMuted;
    if (m_renderVol) m_renderVol->SetMute(m_volumeMuted ? TRUE : FALSE, nullptr);
}

void DynamicIslandApp::ToggleMicMute() {
    m_micMuted = !m_micMuted;
    if (m_captureVol) m_captureVol->SetMute(m_micMuted ? TRUE : FALSE, nullptr);
    m_privacyIsMicMuteToast = true;
    m_privacyTitle = m_micMuted ? LText(L"Microphone Muted", L"Микрофон выключен") : LText(L"Microphone Active", L"Микрофон включён");
    std::wstring app;
    { std::lock_guard<std::mutex> lk(g_sysMutex); app = g_sys.micApp; }
    m_privacySub = app.empty()
        ? std::wstring(m_micMuted ? LText(L"Global Mute", L"Глобальный Mute") : LText(L"Ready", L"Готов к работе"))
        : (LText(L"App: ", L"Приложение: ") + app);
    if (m_state != IslandState::Expanded) SetState(IslandState::PrivacyToast, 2.2f, true);
    m_shimmerPhase = 0.0f;
}

void DynamicIslandApp::ToggleCaffeine() {
    m_caffeineOn = !m_caffeineOn;
    if (m_caffeineOn) {
        SetThreadExecutionState(ES_CONTINUOUS | ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED);
    } else {
        SetThreadExecutionState(ES_CONTINUOUS);
    }
}

static std::wstring FriendlyAppNameFromPid(DWORD pid) {
    if (pid == 0) return LText(L"System", L"Система");
    HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
    if (!hProc) return LText(L"App", L"Приложение");
    wchar_t path[MAX_PATH] = {};
    DWORD sz = MAX_PATH;
    bool ok = (QueryFullProcessImageNameW(hProc, 0, path, &sz) != FALSE);
    CloseHandle(hProc);
    if (!ok || sz == 0) return LText(L"App", L"Приложение");

    std::wstring full(path);
    size_t sl = full.rfind(L'\\');
    std::wstring name = (sl != std::wstring::npos) ? full.substr(sl + 1) : full;
    if (name.size() > 4 && _wcsicmp(name.c_str() + name.size() - 4, L".exe") == 0) {
        name.resize(name.size() - 4);
    }
    if (_wcsicmp(name.c_str(), L"chrome") == 0) return L"Chrome";
    if (_wcsicmp(name.c_str(), L"msedge") == 0) return L"Edge";
    if (_wcsicmp(name.c_str(), L"firefox") == 0) return L"Firefox";
    if (_wcsicmp(name.c_str(), L"browser") == 0) return LText(L"Yandex Browser", L"Яндекс Браузер");
    if (_wcsicmp(name.c_str(), L"Discord") == 0) return L"Discord";
    if (_wcsicmp(name.c_str(), L"Telegram") == 0) return L"Telegram";
    if (_wcsicmp(name.c_str(), L"Spotify") == 0) return L"Spotify";
    if (_wcsicmp(name.c_str(), L"vlc") == 0) return L"VLC";
    if (!name.empty() && name[0] >= L'a' && name[0] <= L'z') {
        name[0] = static_cast<wchar_t>(name[0] - L'a' + L'A');
    }
    return name;
}

static std::wstring ShortAudioDeviceName(const std::wstring& full) {
    std::wstring s = full;
    size_t p = s.find(L" (");
    if (p != std::wstring::npos && p >= 3) s = s.substr(0, p);
    if (s.size() > 18) s.resize(18);
    return s.empty() ? LText(L"Output", L"Вывод") : s;
}

void DynamicIslandApp::RefreshAudioMixerAndDevices() {
    if (!m_mmEnum) return;

    // 1. Enumerate active playback devices
    std::wstring defId;
    {
        ComPtr<IMMDevice> defDev;
        if (SUCCEEDED(m_mmEnum->GetDefaultAudioEndpoint(eRender, eConsole, defDev.Put())) && defDev) {
            LPWSTR idStr = nullptr;
            if (SUCCEEDED(defDev->GetId(&idStr)) && idStr) {
                defId = idStr;
                CoTaskMemFree(idStr);
            }
        }
    }

    std::vector<AudioOutputDeviceInfo> devs;
    ComPtr<IMMDeviceCollection> coll;
    if (SUCCEEDED(m_mmEnum->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, coll.Put())) && coll) {
        UINT count = 0;
        coll->GetCount(&count);
        for (UINT i = 0; i < count && devs.size() < 4; ++i) {
            ComPtr<IMMDevice> dev;
            if (FAILED(coll->Item(i, dev.Put())) || !dev) continue;
            LPWSTR idStr = nullptr;
            if (FAILED(dev->GetId(&idStr)) || !idStr) continue;
            std::wstring id(idStr);
            CoTaskMemFree(idStr);

            std::wstring friendly = LText(L"Audio", L"Аудио");
            ComPtr<IPropertyStore> ps;
            if (SUCCEEDED(dev->OpenPropertyStore(STGM_READ, ps.Put())) && ps) {
                PROPVARIANT pv;
                PropVariantInit(&pv);
                if (SUCCEEDED(ps->GetValue(kPkeyDeviceFriendlyName, &pv)) && pv.vt == VT_LPWSTR && pv.pwszVal) {
                    friendly = pv.pwszVal;
                }
                PropVariantClear(&pv);
            }
            devs.push_back({ id, ShortAudioDeviceName(friendly), (!defId.empty() && id == defId) });
        }
    }
    m_audioDevices = std::move(devs);

    // 2. Enumerate per-app WASAPI audio sessions on the default render device
    std::vector<AppAudioSessionInfo> apps;
    ComPtr<IMMDevice> rDev;
    if (SUCCEEDED(m_mmEnum->GetDefaultAudioEndpoint(eRender, eConsole, rDev.Put())) && rDev) {
        ComPtr<IAudioSessionManager2> mgr;
        if (SUCCEEDED(rDev->Activate(kIID_IAudioSessionManager2, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(mgr.Put()))) && mgr) {
            ComPtr<IAudioSessionEnumerator> en;
            if (SUCCEEDED(mgr->GetSessionEnumerator(en.Put())) && en) {
                int sCount = 0;
                en->GetCount(&sCount);
                std::unordered_map<std::wstring, size_t> byName;
                for (int i = 0; i < sCount; ++i) {
                    ComPtr<IAudioSessionControl> ctrl;
                    if (FAILED(en->GetSession(i, ctrl.Put())) || !ctrl) continue;
                    AudioSessionState st = AudioSessionStateInactive;
                    if (FAILED(ctrl->GetState(&st)) || st == AudioSessionStateExpired) continue;

                    ComPtr<IAudioSessionControl2> ctrl2;
                    if (FAILED(ctrl->QueryInterface(kIID_IAudioSessionControl2, reinterpret_cast<void**>(ctrl2.Put()))) || !ctrl2) continue;
                    if (ctrl2->IsSystemSoundsSession() == S_OK) continue;
                    DWORD pid = 0;
                    ctrl2->GetProcessId(&pid);
                    if (pid == 0) continue;

                    ComPtr<ISimpleAudioVolume> vol;
                    if (FAILED(ctrl->QueryInterface(kIID_ISimpleAudioVolume, reinterpret_cast<void**>(vol.Put()))) || !vol) continue;
                    float lvl = 1.0f; BOOL mu = FALSE;
                    vol->GetMasterVolume(&lvl);
                    vol->GetMute(&mu);

                    std::wstring appName = FriendlyAppNameFromPid(pid);
                    auto it = byName.find(appName);
                    if (it == byName.end()) {
                        byName[appName] = apps.size();
                        apps.push_back({ appName, ClampF(lvl, 0.0f, 1.0f), mu != FALSE, st == AudioSessionStateActive });
                    } else {
                        auto& existing = apps[it->second];
                        if (st == AudioSessionStateActive) existing.active = true;
                        existing.volume = ClampF(lvl, 0.0f, 1.0f);
                        existing.muted = existing.muted && (mu != FALSE);
                    }
                }
            }
        }
    }

    std::sort(apps.begin(), apps.end(), [](const AppAudioSessionInfo& a, const AppAudioSessionInfo& b) {
        if (a.active != b.active) return a.active > b.active;
        return a.appName < b.appName;
    });
    if (apps.size() > 5) apps.resize(5);
    m_appSessions = std::move(apps);
}

void DynamicIslandApp::SetAppSessionVolume(int idx, float scalar) {
    if (idx < 0 || idx >= static_cast<int>(m_appSessions.size()) || !m_mmEnum) return;
    float c = ClampF(scalar, 0.0f, 1.0f);
    m_appSessions[idx].volume = c;
    if (c > 0.01f && m_appSessions[idx].muted) m_appSessions[idx].muted = false;
    const std::wstring& targetApp = m_appSessions[idx].appName;

    ComPtr<IMMDevice> rDev;
    if (FAILED(m_mmEnum->GetDefaultAudioEndpoint(eRender, eConsole, rDev.Put())) || !rDev) return;
    ComPtr<IAudioSessionManager2> mgr;
    if (FAILED(rDev->Activate(kIID_IAudioSessionManager2, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(mgr.Put()))) || !mgr) return;
    ComPtr<IAudioSessionEnumerator> en;
    if (FAILED(mgr->GetSessionEnumerator(en.Put())) || !en) return;

    int sCount = 0;
    en->GetCount(&sCount);
    for (int i = 0; i < sCount; ++i) {
        ComPtr<IAudioSessionControl> ctrl;
        if (FAILED(en->GetSession(i, ctrl.Put())) || !ctrl) continue;
        ComPtr<IAudioSessionControl2> ctrl2;
        if (FAILED(ctrl->QueryInterface(kIID_IAudioSessionControl2, reinterpret_cast<void**>(ctrl2.Put()))) || !ctrl2) continue;
        DWORD pid = 0;
        ctrl2->GetProcessId(&pid);
        if (pid == 0 || FriendlyAppNameFromPid(pid) != targetApp) continue;
        ComPtr<ISimpleAudioVolume> vol;
        if (SUCCEEDED(ctrl->QueryInterface(kIID_ISimpleAudioVolume, reinterpret_cast<void**>(vol.Put()))) && vol) {
            vol->SetMasterVolume(c, nullptr);
            if (c > 0.01f) vol->SetMute(FALSE, nullptr);
        }
    }
}

void DynamicIslandApp::ToggleAppSessionMute(int idx) {
    if (idx < 0 || idx >= static_cast<int>(m_appSessions.size()) || !m_mmEnum) return;
    bool newMute = !m_appSessions[idx].muted;
    m_appSessions[idx].muted = newMute;
    const std::wstring& targetApp = m_appSessions[idx].appName;

    ComPtr<IMMDevice> rDev;
    if (FAILED(m_mmEnum->GetDefaultAudioEndpoint(eRender, eConsole, rDev.Put())) || !rDev) return;
    ComPtr<IAudioSessionManager2> mgr;
    if (FAILED(rDev->Activate(kIID_IAudioSessionManager2, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(mgr.Put()))) || !mgr) return;
    ComPtr<IAudioSessionEnumerator> en;
    if (FAILED(mgr->GetSessionEnumerator(en.Put())) || !en) return;

    int sCount = 0;
    en->GetCount(&sCount);
    for (int i = 0; i < sCount; ++i) {
        ComPtr<IAudioSessionControl> ctrl;
        if (FAILED(en->GetSession(i, ctrl.Put())) || !ctrl) continue;
        ComPtr<IAudioSessionControl2> ctrl2;
        if (FAILED(ctrl->QueryInterface(kIID_IAudioSessionControl2, reinterpret_cast<void**>(ctrl2.Put()))) || !ctrl2) continue;
        DWORD pid = 0;
        ctrl2->GetProcessId(&pid);
        if (pid == 0 || FriendlyAppNameFromPid(pid) != targetApp) continue;
        ComPtr<ISimpleAudioVolume> vol;
        if (SUCCEEDED(ctrl->QueryInterface(kIID_ISimpleAudioVolume, reinterpret_cast<void**>(vol.Put()))) && vol) {
            vol->SetMute(newMute ? TRUE : FALSE, nullptr);
        }
    }
}

void DynamicIslandApp::SwitchDefaultAudioDevice(const std::wstring& deviceId) {
    if (deviceId.empty()) return;
    void* pPolicy = nullptr;
    if (FAILED(CoCreateInstance(kCLSID_PolicyConfigClient, nullptr, CLSCTX_ALL, kIID_IPolicyConfig, &pPolicy)) || !pPolicy) return;

    using SetDefaultEndpointFn = HRESULT(STDMETHODCALLTYPE*)(void*, PCWSTR, ERole);
    void** vtbl = *static_cast<void***>(pPolicy);
    auto fnSetDefault = reinterpret_cast<SetDefaultEndpointFn>(vtbl[13]);
    HRESULT hr1 = fnSetDefault(pPolicy, deviceId.c_str(), eConsole);
    HRESULT hr2 = fnSetDefault(pPolicy, deviceId.c_str(), eMultimedia);
    static_cast<IUnknown*>(pPolicy)->Release();

    if (SUCCEEDED(hr1) || SUCCEEDED(hr2)) {
        for (auto& d : m_audioDevices) d.isDefault = (d.id == deviceId);
        m_shimmerPhase = 0.0f;
    }
}

// ============================================================================
// Events, Clipboard, Drag & Drop Shelf, Album Art Upload
// ============================================================================
void DynamicIslandApp::RebuildAlbumArtBitmap() {
    m_artBitmap.Reset();
    if (!m_rt || m_mediaSnap.artPixels.empty() || m_mediaSnap.artW <= 0 || m_mediaSnap.artH <= 0) return;

    D2D1_BITMAP_PROPERTIES bp = {};
    bp.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
    bp.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
    bp.dpiX = 96.0f; bp.dpiY = 96.0f;

    D2D1_SIZE_U sz = { static_cast<UINT32>(m_mediaSnap.artW), static_cast<UINT32>(m_mediaSnap.artH) };
    m_rt->CreateBitmap(sz, m_mediaSnap.artPixels.data(), static_cast<UINT32>(m_mediaSnap.artW * 4), &bp, m_artBitmap.Put());
    m_uploadedArtGen = m_mediaSnap.artGeneration;
}

void DynamicIslandApp::RebuildShotBitmaps() {
    if (!m_rt) return;
    D2D1_BITMAP_PROPERTIES bp = {};
    bp.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
    bp.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
    bp.dpiX = 96.0f; bp.dpiY = 96.0f;
    for (auto& s : m_shotHistory) {
        if (!s.bmp && !s.pbgra.empty() && s.w > 0 && s.h > 0) {
            D2D1_SIZE_U sz = { static_cast<UINT32>(s.w), static_cast<UINT32>(s.h) };
            m_rt->CreateBitmap(sz, s.pbgra.data(), static_cast<UINT32>(s.w * 4), &bp, s.bmp.Put());
        }
    }
}

void DynamicIslandApp::LaunchSnippingTool() {
    SetState(IslandState::Idle, 0.0f, true);
    ShellExecuteW(nullptr, L"open", L"ms-screenclip:", nullptr, nullptr, SW_SHOWNORMAL);
}

void DynamicIslandApp::CopyScreenshotToClipboard(int idx) {
    if (idx < 0 || idx >= static_cast<int>(m_shotHistory.size())) return;
    const auto& s = m_shotHistory[idx];
    if (s.pbgra.empty() || s.w <= 0 || s.h <= 0) return;

    std::vector<BYTE> baked;
    const std::vector<BYTE>* srcPx = &s.pbgra;
    if (m_shelfShotMode && idx == m_selectedShotIdx && !m_shotEditOps.empty()) {
        baked = BakeShotEditsToPbgra(s.pbgra, s.w, s.h, m_shotEditOps);
        srcPx = &baked;
    }

    if (!OpenClipboard(m_hwnd)) return;

    size_t stride = static_cast<size_t>(s.w) * 4;
    size_t imgBytes = stride * static_cast<size_t>(s.h);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, sizeof(BITMAPINFOHEADER) + imgBytes);
    if (hMem) {
        BYTE* ptr = static_cast<BYTE*>(GlobalLock(hMem));
        if (ptr) {
            auto* bih = reinterpret_cast<BITMAPINFOHEADER*>(ptr);
            ZeroMemory(bih, sizeof(BITMAPINFOHEADER));
            bih->biSize = sizeof(BITMAPINFOHEADER);
            bih->biWidth = s.w;
            bih->biHeight = s.h; // Standard bottom-up DIB for maximum compatibility (Telegram/Discord/Paint/Chrome)
            bih->biPlanes = 1;
            bih->biBitCount = 32;
            bih->biCompression = BI_RGB;
            BYTE* dst = ptr + sizeof(BITMAPINFOHEADER);
            for (int y = 0; y < s.h; ++y) {
                memcpy(dst + static_cast<size_t>(s.h - 1 - y) * stride, srcPx->data() + static_cast<size_t>(y) * stride, stride);
            }
            GlobalUnlock(hMem);
            m_ignoreNextClipUpdate = true;
            EmptyClipboard();
            if (!SetClipboardData(CF_DIB, hMem)) {
                GlobalFree(hMem);
            }
        } else {
            GlobalFree(hMem);
        }
    }
    CloseClipboard();
    m_clipToastTitle = LText(L"Copied to clipboard", L"Скопировано в буфер");
    m_clipToastSub = LText(L"Screenshot copied", L"Скриншот скопирован в буфер");
    m_clipToastColor = MakeColor(0.28f, 0.74f, 1.0f);
    m_copiedShotIdx = idx;
    m_copiedShotTimer = 1.6f;
    m_shimmerPhase = 0.0f;
    if (m_state != IslandState::Expanded) {
        SetState(IslandState::ClipboardToast, 1.8f, true);
    }
}

void DynamicIslandApp::SaveScreenshotByIndex(int idx, bool openExternally) {
    if (idx < 0 || idx >= static_cast<int>(m_shotHistory.size())) return;
    const auto& s = m_shotHistory[idx];
    if (s.pbgra.empty()) return;

    std::vector<BYTE> baked;
    const std::vector<BYTE>* srcPx = &s.pbgra;
    if (m_shelfShotMode && idx == m_selectedShotIdx && !m_shotEditOps.empty()) {
        baked = BakeShotEditsToPbgra(s.pbgra, s.w, s.h, m_shotEditOps);
        srcPx = &baked;
    }

    if (openExternally) {
        std::wstring tmpDir = GetModTempDir();
        if (tmpDir.empty()) return;
        std::wstring tmpFile = tmpDir + L"\\DynamicIsland_Preview.png";
        if (SavePbgraToPngFile(*srcPx, s.w, s.h, tmpFile)) {
            ShellExecuteW(nullptr, L"open", tmpFile.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        }
        return;
    }

    std::wstring savedPath;
    if (SavePbgraToDesktopPng(*srcPx, s.w, s.h, savedPath)) {
        m_droppedFiles.push_front(savedPath);
        if (m_droppedFiles.size() > 5) m_droppedFiles.pop_back();
        m_clipToastTitle = LText(L"Screenshot Saved", L"Скриншот сохранён");
        m_clipToastSub = LText(L"Saved to Desktop", L"Сохранено на Рабочий стол");
        m_clipToastColor = MakeColor(0.20f, 0.88f, 0.56f);
        m_shimmerPhase = 0.0f;
        if (m_state != IslandState::Expanded) SetState(IslandState::ClipboardToast, 2.6f, true);
    }
}

void DynamicIslandApp::OpenScreenshotInPaint(int idx) {
    if (idx < 0 || idx >= static_cast<int>(m_shotHistory.size())) return;
    const auto& s = m_shotHistory[idx];
    if (s.pbgra.empty()) return;

    std::vector<BYTE> baked;
    const std::vector<BYTE>* srcPx = &s.pbgra;
    if (m_shelfShotMode && idx == m_selectedShotIdx && !m_shotEditOps.empty()) {
        baked = BakeShotEditsToPbgra(s.pbgra, s.w, s.h, m_shotEditOps);
        srcPx = &baked;
    }

    // Save the editable copy to Desktop so Ctrl+S edits in Paint persist after mod uninit
    std::wstring editFile;
    if (SavePbgraToDesktopPng(*srcPx, s.w, s.h, editFile, L"Screenshot_Edit")) {
        std::wstring quoted = L"\"" + editFile + L"\"";
        ShellExecuteW(nullptr, L"open", L"mspaint.exe", quoted.c_str(), nullptr, SW_SHOWNORMAL);
    }
}

void DynamicIslandApp::StartColorPicker() {
    m_colorPickerActive = true;
    m_prevGlobalLmb = true; // Ignore the click that started the picker
    m_prevGlobalRmb = true;
    SetState(IslandState::ColorPickerHud, 0.0f, true);
}

void DynamicIslandApp::UpdateColorPicker() {
    if (!m_colorPickerActive) return;
    POINT pt = {};
    if (GetCursorPos(&pt)) {
        HDC sdc = GetDC(nullptr);
        if (sdc) {
            COLORREF c = GetPixel(sdc, pt.x, pt.y);
            ReleaseDC(nullptr, sdc);
            if (c != CLR_INVALID) {
                BYTE r = GetRValue(c), g = GetGValue(c), b = GetBValue(c);
                m_pickedColor = MakeColor(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
                wchar_t hx[16];
                swprintf_s(hx, L"#%02X%02X%02X", r, g, b);
                m_pickedHex = hx;
            }
        }
    }

    bool lDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    bool rDown = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
    bool escDown = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
    bool lJust = lDown && !m_prevGlobalLmb;
    bool rJust = rDown && !m_prevGlobalRmb;
    m_prevGlobalLmb = lDown;
    m_prevGlobalRmb = rDown;

    if (rJust || escDown) {
        m_colorPickerActive = false;
        SetState(IslandState::Idle, 0.0f, true);
    } else if (lJust) {
        m_colorPickerActive = false;
        m_clipToastColor = m_pickedColor;
        CopyTextToClipboard(m_pickedHex);
        if (m_clipHistory.empty() || m_clipHistory.front() != m_pickedHex) {
            m_clipHistory.push_front(m_pickedHex);
            if (m_clipHistory.size() > 8) m_clipHistory.pop_back();
        }
        SetState(IslandState::ClipboardToast, 2.4f, true);
    }
}

void DynamicIslandApp::HandleMediaUpdated(bool artChanged) {
    std::wstring prevKey = m_mediaSnap.title + L"|" + m_mediaSnap.artist;
    {
        std::lock_guard<std::mutex> lock(g_mediaMutex);
        m_mediaSnap = g_media;
    }
    std::wstring curKey = m_mediaSnap.title + L"|" + m_mediaSnap.artist;
    bool trackSwitched = (curKey != prevKey);
    if ((artChanged || trackSwitched) && m_mediaSnap.artGeneration != m_uploadedArtGen) {
        RebuildAlbumArtBitmap();
    }
    if (trackSwitched) {
        m_lyricsOffsetSec = 0.0;
        m_miniBarKeepWhilePaused = false;
        m_shimmerPhase = 0.0f;
    }
}

static std::wstring ReadClipboardUnicodeSafe(HANDLE hData) {
    if (!hData) return {};
    SIZE_T bytes = GlobalSize(hData);
    size_t maxChars = bytes / sizeof(wchar_t);
    if (maxChars == 0) return {};
    if (maxChars > 65536) maxChars = 65536;
    const wchar_t* ptr = static_cast<const wchar_t*>(GlobalLock(hData));
    if (!ptr) return {};
    size_t len = wcsnlen(ptr, maxChars);
    std::wstring out(ptr, len);
    GlobalUnlock(hData);
    return out;
}

void DynamicIslandApp::HandleClipboardUpdate() {
    if (m_ignoreNextClipUpdate) { m_ignoreNextClipUpdate = false; return; }
    if (!OpenClipboard(m_hwnd)) return;

    // Respect password manager / OS privacy opt-out clipboard formats!
    static const UINT kFmtExclude = RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing");
    static const UINT kFmtIgnore  = RegisterClipboardFormatW(L"Clipboard Viewer Ignore");
    static const UINT kFmtCanHist = RegisterClipboardFormatW(L"CanIncludeInClipboardHistory");
    if ((kFmtExclude && IsClipboardFormatAvailable(kFmtExclude)) ||
        (kFmtIgnore && IsClipboardFormatAvailable(kFmtIgnore))) {
        CloseClipboard();
        return;
    }
    if (kFmtCanHist && IsClipboardFormatAvailable(kFmtCanHist)) {
        HANDLE hFlag = GetClipboardData(kFmtCanHist);
        if (hFlag && GlobalSize(hFlag) >= sizeof(DWORD)) {
            const DWORD* pVal = static_cast<const DWORD*>(GlobalLock(hFlag));
            bool disallow = (pVal && *pVal == 0);
            if (pVal) GlobalUnlock(hFlag);
            if (disallow) {
                CloseClipboard();
                return;
            }
        }
    }

    // 1. Check for Screenshot / Bitmap in Clipboard (Win+Shift+S / PrtSc)!
    if (IsClipboardFormatAvailable(CF_BITMAP)) {
        HBITMAP hBmp = static_cast<HBITMAP>(GetClipboardData(CF_BITMAP));
        if (hBmp) {
            BITMAP bm = {};
#ifdef _WIN64
            constexpr int kMaxShotDim = 4096;
            constexpr size_t kMaxShotCount = 4;
#else
            constexpr int kMaxShotDim = 2560;
            constexpr size_t kMaxShotCount = 2;
#endif
            if (GetObjectW(hBmp, sizeof(bm), &bm) > 0 && bm.bmWidth > 8 && bm.bmHeight > 8 &&
                bm.bmWidth <= kMaxShotDim && bm.bmHeight <= kMaxShotDim) {
                BITMAPINFO bi = {};
                bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
                bi.bmiHeader.biWidth = bm.bmWidth;
                bi.bmiHeader.biHeight = -bm.bmHeight;
                bi.bmiHeader.biPlanes = 1;
                bi.bmiHeader.biBitCount = 32;
                bi.bmiHeader.biCompression = BI_RGB;

                std::vector<BYTE> px;
                try {
                    px.resize(static_cast<size_t>(bm.bmWidth) * static_cast<size_t>(bm.bmHeight) * 4);
                } catch (const std::bad_alloc&) {
                    CloseClipboard();
                    return;
                }
                HDC sdc = GetDC(nullptr);
                int lines = sdc ? GetDIBits(sdc, hBmp, 0, static_cast<UINT>(bm.bmHeight), px.data(), &bi, DIB_RGB_COLORS) : 0;
                if (sdc) ReleaseDC(nullptr, sdc);
                if (lines > 0) {
                    // Force opaque alpha for standard GDI screenshots (premultiplied 32bpp PBGRA)
                    for (size_t i = 3; i < px.size(); i += 4) px[i] = 255;

                    // Deduplicate! Windows Snipping Tool often fires 2-3 WM_CLIPBOARDUPDATE events per snip
                    uint64_t pHash = ComputePbgraHash(px, bm.bmWidth, bm.bmHeight);
                    for (const auto& existing : m_shotHistory) {
                        if (existing.w == bm.bmWidth && existing.h == bm.bmHeight && existing.pixelHash == pHash) {
                            CloseClipboard();
                            return;
                        }
                    }

                    SYSTEMTIME st = {};
                    GetLocalTime(&st);
                    wchar_t tLbl[16];
                    swprintf_s(tLbl, L"%02u:%02u", st.wHour, st.wMinute);

                    ScreenshotEntry entry;
                    entry.pbgra = std::move(px);
                    entry.w = bm.bmWidth;
                    entry.h = bm.bmHeight;
                    entry.pixelHash = pHash;
                    entry.timeLabel = tLbl;
                    m_shotHistory.push_front(std::move(entry));
                    while (m_shotHistory.size() > kMaxShotCount) m_shotHistory.pop_back();
                    m_selectedShotIdx = 0;
                    m_shotEditOps.clear();
                    m_drawingShotEdit = false;

                    CloseClipboard();
                    RebuildShotBitmaps();
                    m_shimmerPhase = 0.0f;
                    if (m_state != IslandState::Expanded) SetState(IslandState::ScreenshotToast, 4.2f, true);
                    return;
                }
            }
        }
    }

    // 1b. Check for Copied Files in Clipboard (CF_HDROP from Explorer Ctrl+C)!
    if (IsClipboardFormatAvailable(CF_HDROP)) {
        HDROP hDrop = static_cast<HDROP>(GetClipboardData(CF_HDROP));
        if (hDrop) {
            UINT cnt = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
            if (cnt > 0) {
                std::wstring firstName;
                for (UINT i = 0; i < cnt && i < 5; ++i) {
                    wchar_t path[MAX_PATH] = {};
                    if (DragQueryFileW(hDrop, i, path, MAX_PATH) > 0) {
                        std::wstring full(path);
                        size_t sl = full.find_last_of(L"\\/");
                        std::wstring base = (sl != std::wstring::npos) ? full.substr(sl + 1) : full;
                        if (firstName.empty()) firstName = base;
                        auto it = std::find(m_droppedFiles.begin(), m_droppedFiles.end(), full);
                        if (it != m_droppedFiles.end()) m_droppedFiles.erase(it);
                        m_droppedFiles.push_front(full);
                        while (m_droppedFiles.size() > 6) m_droppedFiles.pop_back();
                    }
                }
                CloseClipboard();
                if (!firstName.empty()) {
                    std::wstring clipEntry = (cnt == 1) ? (L"📁 " + firstName) : (L"📁 " + std::to_wstring(cnt) + LText(L" files: ", L" файлов: ") + firstName);
                    auto it = std::find(m_clipHistory.begin(), m_clipHistory.end(), clipEntry);
                    if (it != m_clipHistory.end()) m_clipHistory.erase(it);
                    m_clipHistory.push_front(clipEntry);
                    while (m_clipHistory.size() > 8) m_clipHistory.pop_back();

                    m_clipToastTitle = (cnt == 1)
                        ? std::wstring(LText(L"File in clipboard", L"Файл в буфере"))
                        : (LText(L"Files in clipboard (", L"Файлы в буфере (") + std::to_wstring(cnt) + L")");
                    m_clipToastSub = firstName;
                    m_clipToastColor = MakeColor(0.24f, 0.78f, 1.0f);
                    m_shimmerPhase = 0.0f;
                    if (m_state != IslandState::Expanded) SetState(IslandState::ClipboardToast, 2.2f, true);
                }
                return;
            }
        }
    }

    if (!IsClipboardFormatAvailable(CF_UNICODETEXT)) {
        CloseClipboard();
        return;
    }

    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    if (hData) {
        std::wstring s = ReadClipboardUnicodeSafe(hData);
        if (!s.empty()) {
            for (wchar_t& ch : s) if (ch == L'\r' || ch == L'\n' || ch == L'\t') ch = L' ';
            size_t a = s.find_first_not_of(L' ');
            if (a != std::wstring::npos) {
                size_t b = s.find_last_not_of(L' ');
                s = s.substr(a, b - a + 1);
                if (s.size() > 140) s.resize(140);

                // Smart Clipboard: detect #HEX color or arithmetic expression!
                D2D1_COLOR_F parsedCol;
                std::wstring calcRes;
                if (TryParseHexColor(s, parsedCol)) {
                    m_clipToastTitle = LText(L"Copied to clipboard", L"Скопировано в буфер");
                    m_clipToastColor = parsedCol;
                    m_clipToastSub = LText(L"Color ", L"Цвет ") + s;
                    if (m_state != IslandState::Expanded) SetState(IslandState::ClipboardToast, 2.2f, true);
                } else if (TryEvalSimpleMath(s, calcRes)) {
                    s = s + L" = " + calcRes;
                    m_clipToastTitle = LText(L"Copied to clipboard", L"Скопировано в буфер");
                    m_clipToastColor = MakeColor(0.28f, 0.74f, 1.0f);
                    m_clipToastSub = s;
                    if (m_state != IslandState::Expanded) SetState(IslandState::ClipboardToast, 2.8f, true);
                }

                if (!s.empty() && (m_clipHistory.empty() || m_clipHistory.front() != s)) {
                    m_clipHistory.push_front(s);
                    if (m_clipHistory.size() > 8) m_clipHistory.pop_back();
                }
            }
        }
    }
    CloseClipboard();
}

void DynamicIslandApp::CopyTextToClipboard(const std::wstring& text) {
    if (text.empty()) return;
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!hMem) return;
    void* ptr = GlobalLock(hMem);
    if (!ptr) { GlobalFree(hMem); return; }
    memcpy(ptr, text.c_str(), bytes);
    GlobalUnlock(hMem);

    if (!OpenClipboard(m_hwnd)) { GlobalFree(hMem); return; }
    m_ignoreNextClipUpdate = true;
    EmptyClipboard();
    if (!SetClipboardData(CF_UNICODETEXT, hMem)) {
        GlobalFree(hMem);
    }
    CloseClipboard();

    m_clipToastTitle = LText(L"Copied to clipboard", L"Скопировано в буфер");
    m_clipToastSub = text;
    m_shimmerPhase = 0.0f;
    if (m_state != IslandState::Expanded) SetState(IslandState::ClipboardToast, 1.8f, true);
}

void DynamicIslandApp::PasteWithoutFormatting() {
    std::wstring rawText;
    if (OpenClipboard(m_hwnd)) {
        if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
            rawText = ReadClipboardUnicodeSafe(GetClipboardData(CF_UNICODETEXT));
        }
        CloseClipboard();
    }

    if (rawText.empty()) {
        for (const auto& item : m_clipHistory) {
            if (item.rfind(L"📁 ", 0) == 0) continue;
            size_t eq = item.rfind(L" = ");
            rawText = (eq != std::wstring::npos && eq + 3 < item.size()) ? item.substr(eq + 3) : item;
            break;
        }
    }

    if (rawText.empty()) {
        m_clipToastTitle = LText(L"Clipboard empty", L"Буфер пуст");
        m_clipToastSub = LText(L"No text to paste", L"Нет текста для вставки");
        m_clipToastColor = MakeColor(0.96f, 0.56f, 0.24f);
        m_shimmerPhase = 0.0f;
        SetState(IslandState::ClipboardToast, 1.8f, true);
        return;
    }

    int removedCount = 0;
    std::wstring clean = SanitizePlainText(rawText, &removedCount);
    if (clean.empty()) {
        m_clipToastTitle = LText(L"Plain Text", L"Без форматирования");
        m_clipToastSub = LText(L"No text after stripping", L"После очистки текст пуст");
        m_clipToastColor = MakeColor(0.96f, 0.56f, 0.24f);
        m_shimmerPhase = 0.0f;
        SetState(IslandState::ClipboardToast, 1.8f, true);
        return;
    }

    // Rewrite clipboard strictly as CF_UNICODETEXT (strips HTML/RTF/styles)
    {
        size_t bytes = (clean.size() + 1) * sizeof(wchar_t);
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
        if (hMem) {
            void* ptr = GlobalLock(hMem);
            if (ptr) {
                memcpy(ptr, clean.c_str(), bytes);
                GlobalUnlock(hMem);
                if (OpenClipboard(m_hwnd)) {
                    m_ignoreNextClipUpdate = true;
                    EmptyClipboard();
                    if (!SetClipboardData(CF_UNICODETEXT, hMem)) GlobalFree(hMem);
                    CloseClipboard();
                } else {
                    GlobalFree(hMem);
                }
            } else {
                GlobalFree(hMem);
            }
        }
    }

    // Update top history preview with cleaned single-line text
    std::wstring preview = clean;
    for (wchar_t& ch : preview) if (ch == L'\r' || ch == L'\n') ch = L' ';
    if (preview.size() > 140) preview.resize(140);
    if (!preview.empty() && (m_clipHistory.empty() || m_clipHistory.front() != preview)) {
        m_clipHistory.push_front(preview);
        if (m_clipHistory.size() > 8) m_clipHistory.pop_back();
    }

    m_clipToastTitle = LText(L"Plain Text", L"Без форматирования");
    if (removedCount > 0) {
        wchar_t subBuf[80];
        swprintf_s(subBuf, LText(L"Pasted • stripped chars: %d", L"Вставлено • убрано спецсимв.: %d"), removedCount);
        m_clipToastSub = subBuf;
    } else {
        m_clipToastSub = LText(L"Pasted as plain text", L"Вставлено чистым текстом");
    }
    m_clipToastColor = MakeColor(0.20f, 0.88f, 0.58f);
    m_shimmerPhase = 0.0f;
    SetState(IslandState::ClipboardToast, 2.2f, true);

    m_pasteTargetHwnd = GetForegroundWindow();
    if (m_hwnd && IsWindow(m_hwnd) && m_pasteTargetHwnd && m_pasteTargetHwnd != m_hwnd) {
        SetTimer(m_hwnd, kTimerPastePlain, 75, nullptr);
    }
}

void DynamicIslandApp::OpenQrForClipboard() {
    std::wstring txt;
    if (OpenClipboard(m_hwnd)) {
        if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
            txt = ReadClipboardUnicodeSafe(GetClipboardData(CF_UNICODETEXT));
        }
        CloseClipboard();
    }
    if (txt.empty()) {
        for (const auto& entry : m_clipHistory) {
            if (entry.rfind(L"📁 ", 0) != 0) { txt = entry; break; }
        }
    }
    txt = SanitizePlainText(txt);
    if (txt.empty()) {
        m_clipToastTitle = LText(L"QR Code", L"QR-код");
        m_clipToastSub = LText(L"Copy a link or text first", L"Скопируйте ссылку или текст");
        m_clipToastColor = MakeColor(0.96f, 0.56f, 0.24f);
        SetState(IslandState::ClipboardToast, 1.8f, true);
        return;
    }
    std::string utf8 = WideToUtf8(txt);
    if (utf8.size() > 134) utf8.resize(134);
    int sz = 0;
    std::vector<uint8_t> mods;
    if (GenerateQrCode(utf8, sz, mods)) {
        m_qrSize = sz;
        m_qrModules = std::move(mods);
        m_qrLabel = txt.size() > 42 ? (txt.substr(0, 40) + L"…") : txt;
        m_shelfQrOpen = true;
    }
}

void DynamicIslandApp::SelectWeatherCityIdx(int idx) {
    if (idx < 0 || idx > static_cast<int>(m_prefs.savedCities.size())) idx = 0;
    m_prefs.activeCityIdx = idx;
    SaveQuickPrefs(m_prefs);
    {
        std::lock_guard<std::mutex> clk(g_weatherCityMutex);
        g_weatherCityOverrideActive = true;
        g_weatherCityOverride = (idx == 0) ? L"" : m_prefs.savedCities[idx - 1];
    }
    m_weatherSnap.statusMessage = (idx == 0)
        ? std::wstring(LText(L"Detecting city by IP...", L"Определяем город по IP..."))
        : (LText(L"Loading weather: ", L"Загружаем погоду: ") + m_prefs.savedCities[idx - 1] + L"...");
    WakeWeatherThread();
    m_shimmerPhase = 0.0f;
}

static DWORD WINAPI CitySearchThreadProc(LPVOID param) {
    auto* ctx = reinterpret_cast<CitySearchCtx*>(param);
    if (!ctx) return 0;
    std::wstring query = ctx->query;
    uint32_t seq = ctx->seq;
    HWND hwnd = ctx->hwnd;
    delete ctx;

    std::vector<CitySearchItem> found;
    if (query.size() >= 2) {
        std::wstring gPath = std::wstring(L"/v1/search?name=") + UrlEncodeWide(query) +
                             (IsRussianUi() ? L"&count=8&language=ru&format=json" : L"&count=8&language=en&format=json");
        std::string gJson = HttpGetUtf8(L"geocoding-api.open-meteo.com", gPath.c_str());
        size_t resPos = gJson.find("\"results\"");
        if (resPos != std::string::npos) {
            size_t arrStart = gJson.find('[', resPos);
            if (arrStart != std::string::npos) {
                size_t i = arrStart + 1;
                size_t n = gJson.size();
                std::unordered_set<std::wstring> seen;
                while (i < n && found.size() < 6) {
                    while (i < n && gJson[i] != '{' && gJson[i] != ']') ++i;
                    if (i >= n || gJson[i] == ']') break;
                    size_t objStart = i;
                    int depth = 0;
                    bool inStr = false;
                    while (i < n) {
                        char c = gJson[i];
                        if (inStr) {
                            if (c == '\\' && i + 1 < n) { i += 2; continue; }
                            if (c == '"') inStr = false;
                        } else {
                            if (c == '"') inStr = true;
                            else if (c == '{') ++depth;
                            else if (c == '}') { --depth; if (depth == 0) { ++i; break; } }
                        }
                        ++i;
                    }
                    std::string obj = gJson.substr(objStart, i - objStart);
                    std::string nm = JsonExtractString(obj, "name");
                    if (!nm.empty()) {
                        CitySearchItem item;
                        item.name = Utf8ToWide(nm);
                        std::string a1 = JsonExtractString(obj, "admin1");
                        std::string co = JsonExtractString(obj, "country");
                        if (!a1.empty()) item.admin1 = Utf8ToWide(a1);
                        if (!co.empty()) item.country = Utf8ToWide(co);
                        std::wstring key = item.name + L"|" + item.admin1 + L"|" + item.country;
                        if (seen.insert(key).second) {
                            found.push_back(std::move(item));
                        }
                    }
                }
            }
        }
    }

    {
        std::lock_guard<std::mutex> lk(g_citySearchMutex);
        if (seq >= g_citySearchResultSeq) {
            g_citySearchResultSeq = seq;
            g_citySearchResults = std::move(found);
        }
    }
    if (hwnd && IsWindow(hwnd)) {
        PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_CITY_SEARCH_DONE, static_cast<LPARAM>(seq));
    }
    return 0;
}

void DynamicIslandApp::SetCitySearchFocus(bool focus) {
    m_citySearchFocused = focus;
    if (!m_hwnd || !IsWindow(m_hwnd)) return;
    LONG_PTR ex = GetWindowLongPtrW(m_hwnd, GWL_EXSTYLE);
    if (focus) {
        if (ex & WS_EX_NOACTIVATE) {
            SetWindowLongPtrW(m_hwnd, GWL_EXSTYLE, ex & ~WS_EX_NOACTIVATE);
        }
        SetForegroundWindow(m_hwnd);
        SetFocus(m_hwnd);
    } else {
        if (!(ex & WS_EX_NOACTIVATE)) {
            SetWindowLongPtrW(m_hwnd, GWL_EXSTYLE, ex | WS_EX_NOACTIVATE);
        }
    }
}

void DynamicIslandApp::CloseCityPicker() {
    m_weatherCityPickerOpen = false;
    SetCitySearchFocus(false);
    m_citySearchQuery.clear();
    m_citySearchResults.clear();
    m_citySearchLoading = false;
    m_citySearchDebounce = 0.0f;
}

void DynamicIslandApp::SetVeilSearchFocus(bool focus) {
    m_veilSearchFocused = focus;
    if (!m_hwnd || !IsWindow(m_hwnd)) return;
    LONG_PTR ex = GetWindowLongPtrW(m_hwnd, GWL_EXSTYLE);
    if (focus) {
        if (ex & WS_EX_NOACTIVATE) {
            SetWindowLongPtrW(m_hwnd, GWL_EXSTYLE, ex & ~WS_EX_NOACTIVATE);
        }
        SetForegroundWindow(m_hwnd);
        SetFocus(m_hwnd);
    } else if (!m_citySearchFocused && !m_calInputFocused && !m_trInputFocused) {
        if (!(ex & WS_EX_NOACTIVATE)) {
            SetWindowLongPtrW(m_hwnd, GWL_EXSTYLE, ex | WS_EX_NOACTIVATE);
        }
    }
}

static std::string DecodeJsonStringAt(const std::string& s, size_t& pos) {
    std::string out;
    if (pos >= s.size() || s[pos] != '"') return out;
    ++pos;
    auto parseHex4 = [&](size_t at, unsigned int& val) -> bool {
        if (at + 4 > s.size()) return false;
        unsigned int v = 0;
        for (int k = 0; k < 4; ++k) {
            char h = s[at + k];
            v <<= 4;
            if (h >= '0' && h <= '9') v |= static_cast<unsigned int>(h - '0');
            else if (h >= 'a' && h <= 'f') v |= static_cast<unsigned int>(h - 'a' + 10);
            else if (h >= 'A' && h <= 'F') v |= static_cast<unsigned int>(h - 'A' + 10);
            else return false;
        }
        val = v;
        return true;
    };
    while (pos < s.size()) {
        char c = s[pos++];
        if (c == '"') break;
        if (c == '\\' && pos < s.size()) {
            char e = s[pos++];
            switch (e) {
                case '"':  out.push_back('"'); break;
                case '\\': out.push_back('\\'); break;
                case '/':  out.push_back('/'); break;
                case 'n':  out.push_back('\n'); break;
                case 'r':  out.push_back('\r'); break;
                case 't':  out.push_back('\t'); break;
                case 'u': {
                    unsigned int cp = 0;
                    if (parseHex4(pos, cp)) {
                        pos += 4;
                        if (cp >= 0xD800 && cp <= 0xDBFF && pos + 6 <= s.size() && s[pos] == '\\' && s[pos + 1] == 'u') {
                            unsigned int low = 0;
                            if (parseHex4(pos + 2, low) && low >= 0xDC00 && low <= 0xDFFF) {
                                cp = 0x10000u + (((cp - 0xD800u) << 10) | (low - 0xDC00u));
                                pos += 6;
                            }
                        }
                        if (cp < 0x80) {
                            out.push_back(static_cast<char>(cp));
                        } else if (cp < 0x800) {
                            out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
                            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
                        } else if (cp < 0x10000) {
                            out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
                            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
                            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
                        } else {
                            out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
                            out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
                            out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
                            out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
                        }
                    }
                    break;
                }
                default: out.push_back(e); break;
            }
        } else {
            out.push_back(c);
        }
    }
    return out;
}

static DWORD WINAPI TranslateThreadProc(LPVOID param) {
    auto* ctx = reinterpret_cast<TranslateReqCtx*>(param);
    if (!ctx) return 0;
    std::wstring src = ctx->source;
    std::wstring tl = ctx->targetLang;
    uint32_t seq = ctx->seq;
    HWND hwnd = ctx->hwnd;
    delete ctx;

    std::wstring translated;
    std::wstring detLang;

    if (!src.empty()) {
        // 1. Primary: Google Translate keyless endpoint
        std::wstring path = L"/translate_a/single?client=gtx&sl=auto&tl=" + tl + L"&dt=t&q=" + UrlEncodeWide(src);
        std::string body = HttpGetUtf8(L"translate.googleapis.com", path.c_str());
        if (body.size() > 4 && body[0] == '[' && body[1] == '[') {
            std::string utf8Res;
            size_t pos = 2;
            size_t n = body.size();
            while (pos < n) {
                while (pos < n && (body[pos] == ' ' || body[pos] == ',' || body[pos] == '\n' || body[pos] == '\r')) ++pos;
                if (pos >= n || body[pos] == ']') { if (pos < n) ++pos; break; }
                if (body[pos] == '[') {
                    ++pos;
                    while (pos < n && body[pos] == ' ') ++pos;
                    if (pos < n && body[pos] == '"') {
                        utf8Res += DecodeJsonStringAt(body, pos);
                    }
                    int depth = 1;
                    bool inS = false;
                    while (pos < n && depth > 0) {
                        char c = body[pos++];
                        if (inS) {
                            if (c == '\\' && pos < n) ++pos;
                            else if (c == '"') inS = false;
                        } else {
                            if (c == '"') inS = true;
                            else if (c == '[') ++depth;
                            else if (c == ']') --depth;
                        }
                    }
                } else {
                    break;
                }
            }
            while (pos < n && body[pos] != '"') ++pos;
            if (pos < n && body[pos] == '"') {
                std::string dl = DecodeJsonStringAt(body, pos);
                if (dl.size() >= 2 && dl.size() <= 8) {
                    for (char& ch : dl) if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 'a' + 'A');
                    detLang = Utf8ToWide(dl);
                }
            }
            if (!utf8Res.empty()) translated = Utf8ToWide(utf8Res);
        }

        // 2. Fallback: MyMemory free API (keyless, auto-detected source language)
        if (translated.empty()) {
            std::wstring mmPath = L"/get?q=" + UrlEncodeWide(src) + L"&langpair=Autodetect|" + tl;
            std::string mmJson = HttpGetUtf8(L"api.mymemory.translated.net", mmPath.c_str());
            double mmStatus = 0.0;
            bool statusOk = JsonExtractDouble(mmJson, "responseStatus", mmStatus) &&
                            static_cast<int>(round(mmStatus)) == 200;
            std::string mmTr = statusOk ? JsonExtractString(mmJson, "translatedText") : std::string();
            bool mmErr = mmTr.find("MYMEMORY WARNING") != std::string::npos ||
                         mmTr.find("QUERY LENGTH LIMIT") != std::string::npos ||
                         mmTr.find("INVALID LANGUAGE") != std::string::npos ||
                         mmTr.find("PLEASE SELECT TWO DISTINCT") != std::string::npos ||
                         mmTr.find("NO QUERY SPECIFIED") != std::string::npos;
            if (!mmTr.empty() && !mmErr) translated = Utf8ToWide(mmTr);
        }
    }

    {
        std::lock_guard<std::mutex> lk(g_trMutex);
        if (seq >= g_trResultSeq) {
            g_trResultSeq = seq;
            g_trResultText = translated;
            g_trDetectedLang = detLang;
        }
    }
    if (hwnd && IsWindow(hwnd)) {
        PostMessageW(hwnd, WM_APP_SYS_EVENT, EVT_TRANSLATE_DONE, static_cast<LPARAM>(seq));
    }
    return 0;
}

void DynamicIslandApp::OpenTranslatorModal() {
    m_shelfQrOpen = false;
    m_openNotifIdx = -1;
    m_shelfTranslateOpen = true;
    m_trCopiedTimer = 0.0f;
    // Privacy: never read or transmit clipboard contents on modal open; wait for user typing, Ctrl+V, or Paste button!
    m_trInputFocused = true;
    SetCitySearchFocus(true);
    m_citySearchFocused = false;
}

void DynamicIslandApp::PasteClipboardIntoTranslator() {
    std::wstring txt;
    if (OpenClipboard(m_hwnd)) {
        if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
            txt = ReadClipboardUnicodeSafe(GetClipboardData(CF_UNICODETEXT));
        }
        CloseClipboard();
    }
    txt = SanitizePlainText(txt);
    if (txt.empty()) {
        for (const auto& entry : m_clipHistory) {
            if (entry.rfind(L"📁 ", 0) != 0) { txt = entry; break; }
        }
    }
    for (wchar_t& ch : txt) if (ch == L'\r' || ch == L'\n') ch = L' ';
    if (txt.size() > 360) txt.resize(360);

    m_trSourceText = txt;
    m_trResultText.clear();
    m_trDetectedLang.clear();
    m_trInputFocused = true;
    SetCitySearchFocus(true);
    m_citySearchFocused = false;
    if (!m_trSourceText.empty()) TriggerTranslateNow();
}

void DynamicIslandApp::CloseTranslatorModal() {
    m_shelfTranslateOpen = false;
    m_trInputFocused = false;
    m_trLoading = false;
    m_trDebounce = 0.0f;
    SetCitySearchFocus(false);
}

void DynamicIslandApp::TriggerTranslateNow() {
    m_trDebounce = 0.0f;
    std::wstring s = SanitizePlainText(m_trSourceText);
    size_t a = s.find_first_not_of(L' ');
    if (a == std::wstring::npos) {
        m_trResultText.clear();
        m_trLoading = false;
        return;
    }
    size_t b = s.find_last_not_of(L' ');
    s = s.substr(a, b - a + 1);

    static constexpr const wchar_t* kLangCodes[6] = { L"auto", L"ru", L"en", L"de", L"fr", L"es" };
    std::wstring tl = kLangCodes[m_trTargetIdx % 6];
    if (tl == L"auto") {
        if (IsRussianUi()) {
            int cyr = 0, lat = 0;
            for (wchar_t ch : s) {
                if (ch >= 0x0400 && ch <= 0x04FF) ++cyr;
                else if ((ch >= L'A' && ch <= L'Z') || (ch >= L'a' && ch <= L'z')) ++lat;
            }
            tl = (cyr > lat) ? L"en" : L"ru";
        } else {
            wchar_t uiIso[16] = {};
            std::wstring osLang;
            if (GetLocaleInfoW(MAKELCID(GetUserDefaultUILanguage(), SORT_DEFAULT),
                               LOCALE_SISO639LANGNAME, uiIso, ARRAYSIZE(uiIso)) > 0) {
                osLang = uiIso;
            }
            int nonAscii = 0, asciiLat = 0;
            for (wchar_t ch : s) {
                if (ch > 127) ++nonAscii;
                else if ((ch >= L'A' && ch <= L'Z') || (ch >= L'a' && ch <= L'z')) ++asciiLat;
            }
            if (!osLang.empty() && _wcsicmp(osLang.c_str(), L"en") != 0) {
                tl = (nonAscii > 0 || asciiLat == 0) ? L"en" : osLang;
            } else {
                tl = L"en";
            }
        }
    }

    ++m_trSeq;
    m_trLoading = true;
    uint32_t reqSeq = m_trSeq;
    HWND targetHwnd = m_hwnd;
    if (!EnqueueBgTask([s, tl, reqSeq, targetHwnd]() {
        auto* ctx = new TranslateReqCtx{ s, tl, reqSeq, targetHwnd };
        TranslateThreadProc(ctx);
    }, BgTaskSlot::Translate)) {
        m_trLoading = false;
    }
}

void DynamicIslandApp::CopyTranslationToClipboard() {
    if (m_trResultText.empty()) return;
    size_t bytes = (m_trResultText.size() + 1) * sizeof(wchar_t);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!hMem) return;
    void* dst = GlobalLock(hMem);
    if (!dst) { GlobalFree(hMem); return; }
    memcpy(dst, m_trResultText.c_str(), bytes);
    GlobalUnlock(hMem);

    if (OpenClipboard(m_hwnd)) {
        m_ignoreNextClipUpdate = true;
        EmptyClipboard();
        if (!SetClipboardData(CF_UNICODETEXT, hMem)) GlobalFree(hMem);
        CloseClipboard();
        m_trCopiedTimer = 1.8f;
    } else {
        GlobalFree(hMem);
    }
}

void DynamicIslandApp::PlaySoftAlertSound() {
    // Crisp, short, non-intrusive Windows notification chime
    MessageBeep(MB_ICONASTERISK);
}

void DynamicIslandApp::PinAppFromPath(const std::wstring& rawTarget) {
    std::wstring t = SanitizePlainText(rawTarget);
    for (wchar_t& ch : t) if (ch == L'\r' || ch == L'\n' || ch == L'\t') ch = L' ';
    size_t a = t.find_first_not_of(L" \"");
    if (a == std::wstring::npos) return;
    size_t b = t.find_last_not_of(L" \"");
    t = t.substr(a, b - a + 1);
    if (t.empty() || t.size() > kMaxPinTargetLen) return;

    for (const auto& item : m_prefs.pinnedApps) {
        if (_wcsicmp(item.target.c_str(), t.c_str()) == 0) return;
    }

    std::wstring nm = t;
    bool isUrl = (t.rfind(L"http://", 0) == 0 || t.rfind(L"https://", 0) == 0);
    if (isUrl) {
        size_t s = t.find(L"://");
        nm = (s != std::wstring::npos) ? t.substr(s + 3) : t;
        size_t sl = nm.find(L'/');
        if (sl != std::wstring::npos) nm = nm.substr(0, sl);
        if (nm.rfind(L"www.", 0) == 0) nm = nm.substr(4);
        nm = L"🌐 " + nm;
    } else {
        while (nm.size() > 3 && (nm.back() == L'\\' || nm.back() == L'/')) nm.pop_back();
        size_t sl = nm.find_last_of(L"\\/");
        if (sl != std::wstring::npos && sl + 1 < nm.size()) nm = nm.substr(sl + 1);
        size_t dot = nm.rfind(L'.');
        if (dot != std::wstring::npos && dot > 0) {
            std::wstring ext = nm.substr(dot);
            if (_wcsicmp(ext.c_str(), L".exe") == 0 || _wcsicmp(ext.c_str(), L".lnk") == 0) nm.resize(dot);
        }
        DWORD attrs = GetFileAttributesW(t.c_str());
        bool isDir = (attrs != INVALID_FILE_ATTRIBUTES) && ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0);
        nm = (isDir ? L"📁 " : L"⚡ ") + nm;
    }
    if (nm.size() > 22) nm.resize(22);
    if (m_prefs.pinnedApps.size() >= 8) m_prefs.pinnedApps.pop_back();
    m_prefs.pinnedApps.push_back({ nm, t });
    SaveQuickPrefs(m_prefs);
}

void DynamicIslandApp::PinAppFromClipboard() {
    std::wstring txt;
    if (OpenClipboard(m_hwnd)) {
        if (IsClipboardFormatAvailable(CF_HDROP)) {
            HDROP hDrop = static_cast<HDROP>(GetClipboardData(CF_HDROP));
            if (hDrop) {
                wchar_t path[MAX_PATH] = {};
                if (DragQueryFileW(hDrop, 0, path, MAX_PATH) > 0) txt = path;
            }
        } else if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
            txt = ReadClipboardUnicodeSafe(GetClipboardData(CF_UNICODETEXT));
        }
        CloseClipboard();
    }
    if (!txt.empty()) {
        std::wstring cand = SanitizePlainText(txt);
        for (wchar_t& ch : cand) if (ch == L'\r' || ch == L'\n' || ch == L'\t') ch = L' ';
        size_t a = cand.find_first_not_of(L" \"");
        if (a != std::wstring::npos) {
            size_t b = cand.find_last_not_of(L" \"");
            cand = cand.substr(a, b - a + 1);
            bool isUrl = (cand.rfind(L"http://", 0) == 0 || cand.rfind(L"https://", 0) == 0);
            bool exists = !isUrl && !cand.empty() && cand.size() <= kMaxPinTargetLen &&
                          (GetFileAttributesW(cand.c_str()) != INVALID_FILE_ATTRIBUTES);
            if ((isUrl && cand.size() <= kMaxPinTargetLen) || exists) {
                PinAppFromPath(cand);
            }
        }
    }
}

void DynamicIslandApp::OpenCalendarPopup() {
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    m_calViewYear = st.wYear;
    m_calViewMonth = st.wMonth;
    m_calSelDay = st.wDay;
    m_calEvHour = (st.wHour + (st.wMinute >= 55 ? 1 : 0)) % 24;
    m_calEvMin = ((st.wMinute / 5) * 5 + 5) % 60;
    m_calEvText.clear();
    m_timerPopupOpen = false;
    m_calPopupOpen = true;
    m_calInputFocused = true;
    SetCitySearchFocus(true);
    m_citySearchFocused = false;
}

void DynamicIslandApp::CloseCalendarPopup() {
    m_calPopupOpen = false;
    m_calInputFocused = false;
    SetCitySearchFocus(false);
    m_calEvText.clear();
}

void DynamicIslandApp::CheckCalendarEvents() {
    if (m_prefs.calEvents.empty()) return;
    SYSTEMTIME st = {};
    GetLocalTime(&st);
    bool dirty = false;
    for (auto& ev : m_prefs.calEvents) {
        if (ev.fired) continue;
        bool due = false;
        if (ev.year == st.wYear && ev.month == st.wMonth && ev.day == st.wDay) {
            int evMinTotal = ev.hour * 60 + ev.minute;
            int nowMinTotal = st.wHour * 60 + st.wMinute;
            if (nowMinTotal >= evMinTotal && nowMinTotal <= evMinTotal + 2) due = true;
        }
        if (due) {
            ev.fired = true;
            dirty = true;
            wchar_t hdr[64];
            swprintf_s(hdr, LText(L"📅 Event • %02d:%02d", L"📅 Событие • %02d:%02d"), ev.hour, ev.minute);
            m_calAlertTitle = hdr;
            m_calAlertBody = ev.text;
            PlaySoftAlertSound();
            m_shimmerPhase = 0.0f;
            SetState(IslandState::CalendarEventToast, 7.0f, true);
            break;
        }
    }
    if (dirty) SaveQuickPrefs(m_prefs);
}

void DynamicIslandApp::TriggerCitySearchNow() {
    m_citySearchDebounce = 0.0f;
    std::wstring q = SanitizePlainText(m_citySearchQuery);
    size_t a = q.find_first_not_of(L' ');
    if (a == std::wstring::npos || q.size() - a < 2) {
        m_citySearchResults.clear();
        m_citySearchLoading = false;
        return;
    }
    size_t b = q.find_last_not_of(L' ');
    q = q.substr(a, b - a + 1);
    if (q.size() < 2) {
        m_citySearchResults.clear();
        m_citySearchLoading = false;
        return;
    }
    ++m_citySearchSeq;
    m_citySearchLoading = true;
    uint32_t reqSeq = m_citySearchSeq;
    HWND targetHwnd = m_hwnd;
    if (!EnqueueBgTask([q, reqSeq, targetHwnd]() {
        auto* ctx = new CitySearchCtx{ q, reqSeq, targetHwnd };
        CitySearchThreadProc(ctx);
    }, BgTaskSlot::CitySearch)) {
        m_citySearchLoading = false;
    }
}

void DynamicIslandApp::AddWeatherCity(const std::wstring& rawName) {
    std::wstring name = SanitizePlainText(rawName);
    for (wchar_t& ch : name) if (ch == L'|' || ch == L'\r' || ch == L'\n') ch = L' ';
    size_t a = name.find_first_not_of(L' ');
    if (a == std::wstring::npos) return;
    size_t b = name.find_last_not_of(L' ');
    name = name.substr(a, b - a + 1);
    if (name.empty()) return;
    if (name.size() > 36) name.resize(36);

    for (size_t i = 0; i < m_prefs.savedCities.size(); ++i) {
        if (_wcsicmp(m_prefs.savedCities[i].c_str(), name.c_str()) == 0) {
            SelectWeatherCityIdx(static_cast<int>(i) + 1);
            return;
        }
    }
    if (m_prefs.savedCities.size() >= 7) {
        m_prefs.savedCities.pop_back();
    }
    m_prefs.savedCities.push_back(name);
    SelectWeatherCityIdx(static_cast<int>(m_prefs.savedCities.size()));
}

void DynamicIslandApp::AddWeatherCityFromClipboard() {
    std::wstring txt;
    if (OpenClipboard(m_hwnd)) {
        if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
            txt = ReadClipboardUnicodeSafe(GetClipboardData(CF_UNICODETEXT));
        }
        CloseClipboard();
    }
    if (txt.empty()) {
        for (const auto& entry : m_clipHistory) {
            if (entry.rfind(L"📁 ", 0) != 0) { txt = entry; break; }
        }
    }
    if (!txt.empty()) {
        AddWeatherCity(txt);
        m_weatherCityPickerOpen = false;
    }
}

void DynamicIslandApp::RemoveWeatherCity(int savedIdx) {
    if (savedIdx < 0 || savedIdx >= static_cast<int>(m_prefs.savedCities.size())) return;
    m_prefs.savedCities.erase(m_prefs.savedCities.begin() + savedIdx);
    if (m_prefs.activeCityIdx == savedIdx + 1) {
        SelectWeatherCityIdx(0);
    } else {
        if (m_prefs.activeCityIdx > savedIdx + 1) --m_prefs.activeCityIdx;
        SaveQuickPrefs(m_prefs);
    }
}

void DynamicIslandApp::HandleDropFiles(HDROP hDrop) {
    UINT count = DragQueryFileW(hDrop, 0xFFFFFFFF, nullptr, 0);
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::System) {
        for (UINT i = 0; i < count && i < 8; ++i) {
            wchar_t path[MAX_PATH] = {};
            if (DragQueryFileW(hDrop, i, path, MAX_PATH) > 0) {
                PinAppFromPath(path);
            }
        }
        DragFinish(hDrop);
        m_shimmerPhase = 0.0f;
        return;
    }
    for (UINT i = 0; i < count && i < 6; ++i) {
        wchar_t path[MAX_PATH] = {};
        if (DragQueryFileW(hDrop, i, path, MAX_PATH) > 0) {
            std::wstring p(path);
            auto it = std::find(m_droppedFiles.begin(), m_droppedFiles.end(), p);
            if (it == m_droppedFiles.end()) {
                m_droppedFiles.push_front(p);
                if (m_droppedFiles.size() > 5) m_droppedFiles.pop_back();
            }
        }
    }
    DragFinish(hDrop);
    m_activeTab = ExpandedTab::Shelf;
    m_shimmerPhase = 0.0f;
    SetState(IslandState::Expanded, 0.0f, true);
}

void DynamicIslandApp::HandleDeviceChange(WPARAM wp, LPARAM lp) {
    if (wp == DBT_DEVNODES_CHANGED && m_cfg.enableBluetoothHud) { g_btRescanRequested.store(true); WakeSysThread(); }
    if (wp == DBT_DEVICEARRIVAL || wp == DBT_DEVICEREMOVECOMPLETE) { g_diskRescanRequested.store(true); WakeSysThread(); }
    if (!m_cfg.enableUsbHud || !lp) return;
    auto* hdr = reinterpret_cast<DEV_BROADCAST_HDR*>(lp);
    if (hdr->dbch_devicetype != DBT_DEVTYP_VOLUME) return;

    auto* vol = reinterpret_cast<DEV_BROADCAST_VOLUME*>(lp);
    if ((vol->dbcv_flags & (DBTF_NET | DBTF_MEDIA)) != 0) return;
    wchar_t drive = 0;
    for (int i = 0; i < 26; ++i) if (vol->dbcv_unitmask & (1u << i)) { drive = static_cast<wchar_t>(L'A' + i); break; }
    if (!drive) return;

    wchar_t root[8] = { drive, L':', L'\\', L'\0' };
    if (wp == DBT_DEVICEARRIVAL) {
        UINT dt = GetDriveTypeW(root);
        if (dt != DRIVE_REMOVABLE && dt != DRIVE_FIXED) return;
        wchar_t lbl[64] = {};
        GetVolumeInformationW(root, lbl, 64, nullptr, nullptr, nullptr, nullptr, 0);
        std::wstring titleStr = std::wstring(lbl[0] ? lbl : LText(L"USB Drive", L"USB-диск")) + L" (" + drive + L":)";
        std::wstring subStr = LText(L"External storage connected", L"Внешний накопитель подключён");
        ULARGE_INTEGER fr = {}, tot = {};
        if (GetDiskFreeSpaceExW(root, &fr, &tot, nullptr) && tot.QuadPart > 0) {
            wchar_t sBuf[96] = {};
            _snwprintf_s(sBuf, _TRUNCATE, LText(L"%.1f / %.1f GB free", L"%.1f / %.1f ГБ свободно"),
                         static_cast<double>(fr.QuadPart) / 1073741824.0,
                         static_cast<double>(tot.QuadPart) / 1073741824.0);
            subStr = sBuf;
        }
        m_usbInserted = true; m_usbDrivePath = root; m_usbTitle = titleStr; m_usbSub = subStr;
        m_shimmerPhase = 0.0f;
        SetState(IslandState::UsbToast, 6.0f, true);
    } else if (wp == DBT_DEVICEREMOVECOMPLETE) {
        wchar_t tBuf[64] = {};
        _snwprintf_s(tBuf, _TRUNCATE, LText(L"Drive %c: disconnected", L"Диск %c: отключён"), drive);
        m_usbInserted = false; m_usbDrivePath.clear(); m_usbTitle = tBuf;
        m_usbSub = LText(L"Volume removed", L"Накопитель отключён");
        SetState(IslandState::UsbToast, 2.8f, true);
    }
}

void DynamicIslandApp::HandlePowerBroadcast(WPARAM wp) {
    if (wp != PBT_APMPOWERSTATUSCHANGE || !m_cfg.enableBatteryHud) return;
    SYSTEM_POWER_STATUS sps = {};
    if (!GetSystemPowerStatus(&sps) || sps.BatteryFlag == 128 || sps.BatteryLifePercent > 100) { m_hasBattery = false; return; }

    m_hasBattery = true;
    bool chg = (sps.ACLineStatus == 1);
    int pct = static_cast<int>(sps.BatteryLifePercent);
    bool changed = (chg != m_isCharging);
    m_isCharging = chg; m_batteryPercent = pct;
    if (chg) { m_lowBatWarn20 = false; m_lowBatWarn10 = false; }

    wchar_t remStr[48] = {};
    if (!chg && sps.BatteryLifeTime != static_cast<DWORD>(-1) && sps.BatteryLifeTime >= 60 && sps.BatteryLifeTime < 86400 * 3) {
        int hrs = static_cast<int>(sps.BatteryLifeTime / 3600);
        int mins = static_cast<int>((sps.BatteryLifeTime % 3600) / 60);
        if (hrs > 0) swprintf_s(remStr, LText(L" • ~%dh %dm", L" • ~%d ч %d мин"), hrs, mins);
        else swprintf_s(remStr, LText(L" • ~%dm", L" • ~%d мин"), mins);
    }

    wchar_t sub[96];
    if (changed) {
        m_batTitle = chg ? LText(L"Charger Connected", L"Зарядка подключена") : LText(L"On Battery Power", L"Питание от батареи");
        if (chg) swprintf_s(sub, LText(L"Battery level %d%%", L"Уровень заряда %d%%"), pct);
        else swprintf_s(sub, LText(L"%d%% remaining%s", L"Осталось %d%%%s"), pct, remStr);
        m_batSub = sub;
        if (chg) m_shimmerPhase = 0.0f;
        SetState(IslandState::BatteryToast, 3.6f, true);
    } else if (!chg && pct <= 10 && !m_lowBatWarn10) {
        m_lowBatWarn10 = true; m_batTitle = LText(L"Critical Battery", L"Критический заряд");
        swprintf_s(sub, LText(L"%d%%%s left • Plug in charger", L"Осталось %d%%%s • Подключите зарядку"), pct, remStr); m_batSub = sub;
        SetState(IslandState::BatteryToast, 4.5f, true);
    } else if (!chg && pct <= 20 && !m_lowBatWarn20) {
        m_lowBatWarn20 = true; m_batTitle = LText(L"Low Battery", L"Низкий заряд батареи");
        swprintf_s(sub, LText(L"%d%% remaining%s", L"Осталось %d%%%s"), pct, remStr); m_batSub = sub;
        SetState(IslandState::BatteryToast, 4.0f, true);
    }
}

void DynamicIslandApp::HandleSystemEvent(WPARAM eventCode, LPARAM extra) {
    SystemTelemetry snap;
    { std::lock_guard<std::mutex> lk(g_sysMutex); snap = g_sys; }
    m_brightnessSupported = snap.brightnessSupported;
    m_connectedBt = snap.connectedBtDevices;

    switch (eventCode) {
        case EVT_BRIGHTNESS_CHANGED:
            m_brightness = ClampF(snap.brightnessLevel, 0.0f, 1.0f);
            if (m_cfg.enableBrightnessHud) {
                if (m_state == IslandState::Expanded) {
                    m_sideHudIsBrightness = true;
                    m_sideHudTimer = 1.9f;
                } else {
                    SetState(IslandState::BrightnessHud, 2.2f, false);
                }
            }
            break;
        case EVT_LAYOUT_CHANGED:
            m_layoutCode = snap.layoutCode; m_layoutName = snap.layoutName;
            if (m_cfg.enableKeyboardHud && m_state != IslandState::Expanded) SetState(IslandState::KeyboardLayout, 1.4f, true);
            break;
        case EVT_LOCK_KEY_CHANGED:
            m_lockName = snap.lastLockName; m_lockOn = snap.lastLockState;
            if (m_cfg.enableKeyboardHud && m_state != IslandState::Expanded) SetState(IslandState::LockKey, 1.7f, true);
            break;
        case EVT_PRIVACY_CHANGED:
            m_micActive = snap.micActive; m_camActive = snap.camActive;
            if (m_cfg.enablePrivacyIndicators && extra == 1 && m_state != IslandState::Expanded) {
                m_privacyIsMicMuteToast = false;
                if (m_camActive && m_micActive) { m_privacyTitle = LText(L"Camera & Mic", L"Камера и микрофон"); m_privacySub = !snap.camApp.empty() ? snap.camApp : snap.micApp; }
                else if (m_camActive) { m_privacyTitle = LText(L"Camera Active", L"Камера активна"); m_privacySub = snap.camApp.empty() ? LText(L"Camera in use", L"Доступ к камере") : snap.camApp; }
                else { m_privacyTitle = LText(L"Microphone Active", L"Микрофон активен"); m_privacySub = snap.micApp.empty() ? LText(L"Mic in use", L"Доступ к микрофону") : snap.micApp; }
                SetState(IslandState::PrivacyToast, 2.4f, true);
            }
            break;
        case EVT_BLUETOOTH_CHANGED:
            m_btName = snap.lastBtName; m_btConnected = snap.lastBtConnected; m_btBattery = snap.lastBtBattery;
            if (m_cfg.enableBluetoothHud) {
                if (m_btConnected) m_shimmerPhase = 0.0f;
                SetState(IslandState::BluetoothToast, 3.6f, true);
            }
            break;
        case EVT_DOWNLOAD_DONE:
            m_doneDlName = snap.lastDoneDlName;
            m_doneDlPath = snap.lastDoneDlPath;
            m_doneDlBytes = snap.lastDoneDlBytes;
            if (!m_doneDlPath.empty()) {
                auto it = std::find(m_droppedFiles.begin(), m_droppedFiles.end(), m_doneDlPath);
                if (it == m_droppedFiles.end()) {
                    m_droppedFiles.push_front(m_doneDlPath);
                    if (m_droppedFiles.size() > 5) m_droppedFiles.pop_back();
                }
            }
            m_shimmerPhase = 0.0f;
            if (m_state != IslandState::Expanded) SetState(IslandState::DownloadToast, 5.5f, true);
            break;
        case EVT_USB_EJECT_RESULT: {
            wchar_t letter = static_cast<wchar_t>(extra >> 1);
            bool ok = (extra & 1) != 0;
            wchar_t tBuf[64];
            if (ok) {
                g_diskRescanRequested.store(true);
                swprintf_s(tBuf, LText(L"Drive %c: ejected", L"Диск %c: извлечён"), letter);
                m_usbInserted = false;
                m_usbDrivePath.clear();
                m_usbTitle = tBuf;
                m_usbSub = LText(L"Safe to remove hardware", L"Можно безопасно вытащить");
                SetState(IslandState::UsbToast, 3.0f, true);
            } else {
                swprintf_s(tBuf, LText(L"Drive %c: busy", L"Диск %c: занят"), letter);
                m_usbTitle = tBuf;
                m_usbSub = LText(L"Close open files on this drive", L"Закройте открытые файлы на диске");
                SetState(IslandState::UsbToast, 3.8f, true);
            }
            break;
        }
        case EVT_BATTERY_POLL:
            HandlePowerBroadcast(PBT_APMPOWERSTATUSCHANGE);
            break;
        case EVT_CITY_SEARCH_DONE: {
            uint32_t seq = static_cast<uint32_t>(extra);
            if (seq == m_citySearchSeq) {
                std::lock_guard<std::mutex> lk(g_citySearchMutex);
                if (g_citySearchResultSeq == seq) {
                    m_citySearchResults = g_citySearchResults;
                }
                m_citySearchLoading = false;
            }
            break;
        }
        case EVT_TRANSLATE_DONE: {
            uint32_t seq = static_cast<uint32_t>(extra);
            if (seq == m_trSeq) {
                std::lock_guard<std::mutex> lk(g_trMutex);
                if (g_trResultSeq == seq) {
                    m_trResultText = g_trResultText;
                    m_trDetectedLang = g_trDetectedLang;
                }
                m_trLoading = false;
            }
            break;
        }
        case EVT_APP_FILE_PICKED: {
            std::wstring picked = BrowseAppFileModal(m_hwnd);
            if (!picked.empty()) {
                PinAppFromPath(picked);
            }
            break;
        }
        default: break;
    }
}

// ============================================================================
// State Machine, Outside-Click Close & Input Handling
// ============================================================================
void DynamicIslandApp::SetState(IslandState newState, float autoReturnSec, bool kickVelocity) {
    m_autoReturnTimer = autoReturnSec;
    if (m_state == newState) return;
    if (newState != IslandState::Expanded) {
        if (m_weatherCityPickerOpen) CloseCityPicker();
        if (m_calPopupOpen) CloseCalendarPopup();
        if (m_shelfTranslateOpen) CloseTranslatorModal();
        if (m_veilSearchFocused) SetVeilSearchFocus(false);
        m_timerPopupOpen = false;
        m_appAddMenuOpen = false;
    }
    m_state = newState;
    g_veilFastPoll.store(m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Veil);
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Veil) {
        g_veilRefreshNow.store(true);
        if (g_veilWakeEvent) SetEvent(g_veilWakeEvent);
    }

    if (kickVelocity) {
        if (newState == IslandState::Expanded) m_springY.velocity += 75.0f;
        else if (newState == IslandState::BluetoothToast || newState == IslandState::UsbToast) m_springY.velocity += 60.0f;
        else if (newState == IslandState::KeyboardLayout || newState == IslandState::LockKey) m_springW.velocity += 120.0f;
    }

    if (m_renderedState != newState) {
        m_springContentAlpha.target = 0.0f;
        m_springContentScale.target = 0.92f;
    }
}

void DynamicIslandApp::CheckOutsideClickToClose() {
    bool lDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    bool rDown = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
    bool lJustPressed = lDown && !m_prevGlobalLmb;
    bool rJustPressed = rDown && !m_prevGlobalRmb;
    m_prevGlobalLmb = lDown;
    m_prevGlobalRmb = rDown;

    if (!m_prefs.closeOnOutsideClick) return;
    if (m_state != IslandState::Expanded) return;
    if (m_draggingSlider != 0) return;

    if (lJustPressed || rJustPressed) {
        POINT pt = {};
        if (GetCursorPos(&pt)) {
            float dipX = static_cast<float>(pt.x - m_winX) / m_totalScale;
            float dipY = static_cast<float>(pt.y - m_winY) / m_totalScale;
            if (!HitTestIsland(dipX, dipY)) {
                SetState(IslandState::Idle, 0.0f, true);
            }
        }
    }
}

bool DynamicIslandApp::HitTestMainPill(float dipX, float dipY) const {
    constexpr float pad = 4.0f;
    return (dipX >= m_pillRect.left - pad && dipX <= m_pillRect.right + pad &&
            dipY >= m_pillRect.top - pad && dipY <= m_pillRect.bottom + pad);
}

bool DynamicIslandApp::HitTestSatBubble(float dipX, float dipY) const {
    if (!m_satVisible) return false;
    constexpr float pad = 4.0f;
    return (dipX >= m_satRect.left - pad && dipX <= m_satRect.right + pad &&
            dipY >= m_satRect.top - pad && dipY <= m_satRect.bottom + pad);
}

bool DynamicIslandApp::HitTestIsland(float dipX, float dipY) const {
    if (HitTestMainPill(dipX, dipY) || HitTestSatBubble(dipX, dipY)) return true;
    constexpr float pad = 4.0f;
    if (m_sideHudVisible &&
        dipX >= m_sideHudRect.left - pad && dipX <= m_sideHudRect.right + pad &&
        dipY >= m_sideHudRect.top - pad && dipY <= m_sideHudRect.bottom + pad) {
        return true;
    }
    if (m_miniBarVisible &&
        dipX >= m_miniBarRect.left - pad && dipX <= m_miniBarRect.right + pad &&
        dipY >= m_miniBarRect.top - pad && dipY <= m_miniBarRect.bottom + pad) {
        return true;
    }
    return false;
}

double DynamicIslandApp::GetInterpolatedMediaPos() const {
    double pos = m_mediaSnap.positionSec;
    if (m_mediaSnap.isPlaying && m_mediaSnap.positionAnchorUtc100ns > 0) {
        double dt = static_cast<double>(GetUtcNow100ns() - m_mediaSnap.positionAnchorUtc100ns) / 10000000.0;
        if (dt > 0.0) pos += dt;
    }
    if (m_mediaSnap.durationSec > 0.0 && pos > m_mediaSnap.durationSec) pos = m_mediaSnap.durationSec;
    return pos;
}

int DynamicIslandApp::GetActiveLyricIndex(double posSec) const {
    if (!m_mediaSnap.hasSyncedLyrics || m_mediaSnap.syncedLyrics.empty()) return -1;
    double t = posSec + m_lyricsOffsetSec;
    int idx = -1;
    for (int i = 0; i < static_cast<int>(m_mediaSnap.syncedLyrics.size()); ++i) {
        if (m_mediaSnap.syncedLyrics[i].timeSec <= t) idx = i;
        else break;
    }
    return idx;
}

float DynamicIslandApp::ComputeLyricLineProgress(int idx, double curPos) const {
    int total = static_cast<int>(m_mediaSnap.syncedLyrics.size());
    if (idx < 0 || idx >= total) return 1.0f;
    const LyricLine& ln = m_mediaSnap.syncedLyrics[idx];
    double syncedNow = curPos + m_lyricsOffsetSec;
    if (!ln.words.empty() && !ln.text.empty()) {
        double lineEnd = (idx + 1 < total) ? m_mediaSnap.syncedLyrics[idx + 1].timeSec : (ln.timeSec + 4.0);
        size_t wCount = ln.words.size();
        size_t curChar = 0;
        for (size_t w = 0; w < wCount; ++w) {
            double wt0 = ln.words[w].timeSec;
            double wt1 = (w + 1 < wCount) ? ln.words[w + 1].timeSec : lineEnd;
            if (wt1 <= wt0 + 0.05) wt1 = wt0 + 0.35;
            if (syncedNow >= wt1) {
                curChar = ln.words[w].charEnd;
            } else if (syncedNow >= wt0) {
                float wf = ClampF(static_cast<float>((syncedNow - wt0) / (wt1 - wt0)), 0.0f, 1.0f);
                curChar = ln.words[w].charStart + static_cast<size_t>(wf * static_cast<float>(ln.words[w].charEnd - ln.words[w].charStart));
                break;
            } else {
                break;
            }
        }
        return ClampF(static_cast<float>(curChar) / static_cast<float>(ln.text.size()), 0.0f, 1.0f);
    }
    double nextT = (idx + 1 < total) ? m_mediaSnap.syncedLyrics[idx + 1].timeSec : (ln.timeSec + 4.0);
    double lineDur = ClampF(static_cast<float>(nextT - ln.timeSec), 0.8f, 9.0f);
    return ClampF(static_cast<float>((syncedNow - ln.timeSec) / (lineDur * 0.86)), 0.0f, 1.0f);
}

void DynamicIslandApp::HandleDragSlider(float dipX) {
    if (m_state != IslandState::Expanded) return;
    if (m_draggingSlider == 1 || m_draggingSlider == 2) {
        float barL = m_pillRect.left + 62.0f;
        float barR = m_pillRect.right - 68.0f;
        if (barR <= barL + 10.0f) return;
        float t = ClampF((dipX - barL) / (barR - barL), 0.0f, 1.0f);
        if (m_draggingSlider == 1) SetSystemVolume(t);
        else if (m_draggingSlider == 2 && m_brightnessSupported) {
            m_brightness = t;
            g_pendingBrightnessSet.store(static_cast<int>(roundf(t * 100.0f)));
            WakeSysThread();
        }
    } else if (m_draggingSlider == 3 && m_mediaSnap.durationSec > 1.0) {
        float barL = m_pillRect.left + 56.0f;
        float barR = m_pillRect.right - 56.0f;
        if (barR <= barL + 10.0f) return;
        float t = ClampF((dipX - barL) / (barR - barL), 0.0f, 1.0f);
        int targetSec = static_cast<int>(round(t * m_mediaSnap.durationSec));
        m_mediaSnap.positionSec = static_cast<double>(targetSec);
        m_mediaSnap.positionAnchorUtc100ns = GetUtcNow100ns();
        g_pendingMediaSeekSec.store(targetSec);
        g_pendingMediaCmd.store(MCMD_SEEK);
        WakeMediaThread();
    } else if (m_draggingSlider >= 10) {
        int appIdx = m_draggingSlider - 10;
        float barL = m_pillRect.left + 186.0f;
        float barR = m_pillRect.right - 74.0f;
        if (barR <= barL + 10.0f) return;
        float t = ClampF((dipX - barL) / (barR - barL), 0.0f, 1.0f);
        SetAppSessionVolume(appIdx, t);
    }
}

void DynamicIslandApp::HandleLeftClick(float dipX, float dipY) {
    // 1. Detached Split-Bubble click (Privacy Mute OR Timer Toggle)
    if (HitTestSatBubble(dipX, dipY)) {
        if (m_micActive || m_camActive) {
            ToggleMicMute();
        } else if (m_timerRemSec > 0.0f) {
            m_timerRunning = !m_timerRunning;
        }
        return;
    }

    // 1b. Vertical Side Volume/Brightness Bubble click (top icon toggles mute)
    if (m_sideHudVisible && dipX >= m_sideHudRect.left && dipX <= m_sideHudRect.right &&
        dipY >= m_sideHudRect.top && dipY <= m_sideHudRect.bottom) {
        if (!m_sideHudIsBrightness) {
            ToggleSystemMute();
            m_sideHudTimer = 2.0f;
        }
        return;
    }

    // 1c. Bottom 1-line Mini Media / Lyrics Bar click (right = Play/Pause, left/center = jump to Media tab)
    if (m_miniBarVisible && dipX >= m_miniBarRect.left && dipX <= m_miniBarRect.right &&
        dipY >= m_miniBarRect.top && dipY <= m_miniBarRect.bottom) {
        if (dipX >= m_miniBarRect.right - 44.0f) {
            g_pendingMediaCmd.store(MCMD_PLAY_PAUSE);
            WakeMediaThread();
            m_mediaSnap.isPlaying = !m_mediaSnap.isPlaying;
            m_miniBarKeepWhilePaused = !m_mediaSnap.isPlaying;
            m_springArtScale.velocity += m_mediaSnap.isPlaying ? 3.2f : -2.6f;
        } else {
            m_activeTab = ExpandedTab::Media;
            m_miniBarKeepWhilePaused = false;
        }
        return;
    }

    // 2. Volume HUD speaker icon mute toggle
    if (m_state == IslandState::VolumeHud && dipX <= m_pillRect.left + 44.0f) {
        ToggleSystemMute();
        m_autoReturnTimer = 2.4f;
        return;
    }

    // 3. USB Toast click: [Открыть] | [⏏ Извлечь], or click body to dismiss
    if (m_state == IslandState::UsbToast) {
        if (m_usbInserted && !m_usbDrivePath.empty()) {
            if (dipX >= m_pillRect.right - 98.0f) {
                wchar_t letter = m_usbDrivePath[0];
                m_usbSub = LText(L"Safely ejecting...", L"Безопасное извлечение...");
                m_autoReturnTimer = 5.0f;
                EjectDriveAsync(letter, m_hwnd);
                return;
            } else if (dipX >= m_pillRect.right - 178.0f) {
                ShellExecuteW(nullptr, L"open", m_usbDrivePath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                SetState(IslandState::Idle, 0.0f, true);
                return;
            }
        }
        SetState(IslandState::Idle, 0.0f, true);
        return;
    }

    // 3b. Completed Download Toast click: [Открыть] | [Папка], or click body to dismiss
    if (m_state == IslandState::DownloadToast) {
        if (!m_doneDlPath.empty()) {
            if (dipX >= m_pillRect.right - 88.0f) {
                std::wstring arg = L"/select,\"" + m_doneDlPath + L"\"";
                ShellExecuteW(nullptr, L"open", L"explorer.exe", arg.c_str(), nullptr, SW_SHOWNORMAL);
                SetState(IslandState::Idle, 0.0f, true);
                return;
            } else if (dipX >= m_pillRect.right - 168.0f) {
                ShellExecuteW(nullptr, L"open", m_doneDlPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                SetState(IslandState::Idle, 0.0f, true);
                return;
            }
        }
        SetState(IslandState::Idle, 0.0f, true);
        return;
    }

    // 3b2. Informational OS Toasts: click dismisses immediately
    if (m_state == IslandState::BluetoothToast || m_state == IslandState::BatteryToast ||
        m_state == IslandState::LockKey || m_state == IslandState::KeyboardLayout ||
        m_state == IslandState::PrivacyToast || m_state == IslandState::CalendarEventToast ||
        m_state == IslandState::TimerDoneToast) {
        SetState(IslandState::Idle, 0.0f, true);
        return;
    }

    // 3c. Screenshot Toast click: [✎ Редактор] [Полка] [PNG], or click preview -> copy to clipboard!
    if (m_state == IslandState::ScreenshotToast && !m_shotHistory.empty()) {
        if (dipX >= m_pillRect.right - 62.0f) {
            SaveScreenshotByIndex(0, false);
        } else if (dipX >= m_pillRect.right - 120.0f) {
            m_activeTab = ExpandedTab::Shelf;
            m_shelfShotMode = false;
            SetState(IslandState::Expanded, 0.0f, true);
        } else if (dipX >= m_pillRect.right - 202.0f) {
            m_activeTab = ExpandedTab::Shelf;
            m_selectedShotIdx = 0;
            m_shotEditOps.clear();
            m_drawingShotEdit = false;
            m_shotBlurMenuOpen = false;
            m_shelfShotMode = true;
            SetState(IslandState::Expanded, 0.0f, true);
        } else {
            CopyScreenshotToClipboard(0);
        }
        return;
    }

    // 3d. Notification Toast click: right [Перейти] pill opens full popup on Shelf; clicking anywhere else hides toast!
    if (m_state == IslandState::NotificationToast) {
        if (dipX >= m_pillRect.right - 88.0f && !m_notifHistory.empty()) {
            m_activeTab = ExpandedTab::Shelf;
            m_shelfShotMode = false;
            m_shelfQrOpen = false;
            m_openNotifIdx = 0;
            SetState(IslandState::Expanded, 0.0f, true);
        } else {
            SetState(IslandState::Idle, 0.0f, true);
        }
        return;
    }

    // 3e. Veil VPN Toast click: right [Veil] pill opens Veil tab; clicking body dismisses toast!
    if (m_state == IslandState::VeilToast) {
        if (dipX >= m_pillRect.right - 78.0f && IsTabVisible(static_cast<int>(ExpandedTab::Veil))) {
            m_activeTab = ExpandedTab::Veil;
            m_prevTab = ExpandedTab::Veil;
            m_springTabAnim.Snap(1.0f);
            SetState(IslandState::Expanded, 0.0f, true);
        } else {
            SetState(IslandState::Idle, 0.0f, true);
        }
        return;
    }

    // 4. Expanded Multi-Tab Island Interactions
    if (m_state == IslandState::Expanded) {
        float topY = m_pillRect.top;
        float leftX = m_pillRect.left;
        float rightX = m_pillRect.right;

        // Top-right ⚙ Settings Gear Button
        float gearX = rightX - 24.0f;
        float gearY = topY + 23.0f;
        if ((dipX - gearX) * (dipX - gearX) + (dipY - gearY) * (dipY - gearY) <= 17.0f * 17.0f) {
            if (m_activeTab == ExpandedTab::Settings) {
                SwitchExpandedTab(m_prevTabBeforeSettings);
                m_springGearSpin.target -= kPi * 0.5f;
            } else {
                m_prevTabBeforeSettings = m_activeTab;
                SwitchExpandedTab(ExpandedTab::Settings);
                m_springGearSpin.target += kPi * 0.5f;
            }
            return;
        }

        // Top Header Tab Pills (y = top + 10 .. top + 36) — dynamically laid out for visible tabs
        if (dipY >= topY + 8.0f && dipY <= topY + 38.0f) {
            static constexpr float kTabWidths[7] = { 52.0f, 56.0f, 62.0f, 46.0f, 62.0f, 50.0f, 46.0f };
            float curX = leftX + 14.0f;
            for (int i = 0; i < 7; ++i) {
                if (!IsTabVisible(i)) continue;
                float tL = curX, tR = curX + kTabWidths[i];
                if (dipX >= tL && dipX <= tR) {
                    SwitchExpandedTab(static_cast<ExpandedTab>(i));
                    return;
                }
                curX = tR + 3.0f;
            }
            return;
        }

        // Per-Tab Body Clicks
        if (m_activeTab == ExpandedTab::Media) {
            // Switch active media player (when 2+ players are open)
            if (m_mediaSnap.sessionCount > 1 && dipY >= topY + 46.0f && dipY <= topY + 76.0f &&
                dipX >= rightX - 142.0f && dipX < rightX - 88.0f) {
                g_mediaSessionSwitchDelta.fetch_add(1);
                WakeMediaThread();
                return;
            }
            // Toggle Lyrics / Player button (top-right inside media body)
            if (dipY >= topY + 46.0f && dipY <= topY + 76.0f && dipX >= rightX - 88.0f && dipX <= rightX - 14.0f) {
                m_showLyricsMode = !m_showLyricsMode;
                return;
            }
            if (!m_showLyricsMode) {
                // Transport controls (Prev / Play-Pause / Next)
                float cx = (leftX + rightX) * 0.5f;
                float btnY = m_pillRect.bottom - 30.0f;
                if (fabsf(dipY - btnY) <= 22.0f) {
                    if (fabsf(dipX - (cx - 58.0f)) <= 20.0f) { g_pendingMediaCmd.store(MCMD_PREV); WakeMediaThread(); return; }
                    if (fabsf(dipX - cx) <= 23.0f) {
                        g_pendingMediaCmd.store(MCMD_PLAY_PAUSE);
                        WakeMediaThread();
                        m_mediaSnap.isPlaying = !m_mediaSnap.isPlaying;
                        m_springArtScale.velocity += m_mediaSnap.isPlaying ? 3.2f : -2.6f;
                        return;
                    }
                    if (fabsf(dipX - (cx + 58.0f)) <= 20.0f) { g_pendingMediaCmd.store(MCMD_NEXT); WakeMediaThread(); return; }
                }
            }
        } else if (m_activeTab == ExpandedTab::Weather) {
            // City Picker Popup Overlay clicks (takes priority when open!)
            if (m_weatherCityPickerOpen) {
                float cx = (leftX + rightX) * 0.5f;
                float cy = (topY + 43.0f + m_pillRect.bottom - 4.0f) * 0.5f;
                float popW = 486.0f, popH = 322.0f;
                float pL = cx - popW * 0.5f, pR = cx + popW * 0.5f;
                float pT = cy - popH * 0.5f, pB = cy + popH * 0.5f;

                if (dipX < pL || dipX > pR || dipY < pT || dipY > pB) {
                    CloseCityPicker();
                    return;
                }
                // Header close button [✕]
                if (dipY >= pT + 10.0f && dipY <= pT + 36.0f && dipX >= pR - 38.0f) {
                    CloseCityPicker();
                    return;
                }
                // Search Input Box (pT + 40 .. pT + 72)
                if (dipY >= pT + 40.0f && dipY <= pT + 72.0f && dipX >= pL + 14.0f && dipX <= pR - 14.0f) {
                    if (!m_citySearchQuery.empty() && dipX >= pR - 42.0f) {
                        m_citySearchQuery.clear();
                        m_citySearchResults.clear();
                        m_citySearchLoading = false;
                        m_citySearchDebounce = 0.0f;
                    }
                    SetCitySearchFocus(true);
                    return;
                }

                // Mode A: Live Search Results (when search query is non-empty)
                if (!m_citySearchQuery.empty()) {
                    float resTop = pT + 96.0f, resRowH = 35.0f;
                    int visRes = static_cast<int>(m_citySearchResults.size()) > 6 ? 6 : static_cast<int>(m_citySearchResults.size());
                    if (visRes > 0 && dipY >= resTop && dipY < resTop + static_cast<float>(visRes) * resRowH &&
                        dipX >= pL + 14.0f && dipX <= pR - 14.0f) {
                        int idx = static_cast<int>((dipY - resTop) / resRowH);
                        if (idx >= 0 && idx < visRes) {
                            AddWeatherCity(m_citySearchResults[idx].name);
                            CloseCityPicker();
                        }
                    }
                    return;
                }

                // Mode B: Saved Cities Grid (2 cols x up to 4 rows, slot 0 = Auto)
                float myTop = pT + 95.0f, myRowH = 26.0f;
                int totalSlots = 1 + static_cast<int>(m_prefs.savedCities.size());
                int myRows = (totalSlots + 1) / 2;
                float myBot = myTop + static_cast<float>(myRows) * myRowH;
                if (dipY >= myTop && dipY < myBot && dipX >= pL + 14.0f && dipX <= pR - 14.0f) {
                    float cGap = 8.0f;
                    float cW = (popW - 28.0f - cGap) * 0.5f;
                    int col = (dipX >= pL + 14.0f + cW + cGap * 0.5f) ? 1 : 0;
                    int row = static_cast<int>((dipY - myTop) / myRowH);
                    int slotIdx = row * 2 + col;
                    if (slotIdx >= 0 && slotIdx < totalSlots) {
                        float cellR = pL + 14.0f + static_cast<float>(col) * (cW + cGap) + cW;
                        if (slotIdx > 0 && dipX >= cellR - 24.0f) {
                            RemoveWeatherCity(slotIdx - 1);
                        } else {
                            SelectWeatherCityIdx(slotIdx);
                            CloseCityPicker();
                        }
                    }
                    return;
                }
                // Quick Popular Cities (4 cols x 3 rows)
                static constexpr const wchar_t* kPopCitiesEn[12] = {
                    L"London", L"New York", L"Tokyo", L"Paris",
                    L"Berlin", L"Dubai", L"Sydney", L"Singapore",
                    L"Seoul", L"Toronto", L"Madrid", L"Moscow"
                };
                static constexpr const wchar_t* kPopCitiesRu[12] = {
                    L"Москва", L"Санкт-Петербург", L"Казань", L"Екатеринбург",
                    L"Новосибирск", L"Сочи", L"Краснодар", L"Минск",
                    L"Алматы", L"Дубай", L"Лондон", L"Токио"
                };
                const wchar_t* const* kPopCities = IsRussianUi() ? kPopCitiesRu : kPopCitiesEn;
                float popTop = pB - 92.0f, popRowH = 26.0f;
                if (dipY >= popTop && dipY <= popTop + 3.0f * popRowH && dipX >= pL + 14.0f && dipX <= pR - 14.0f) {
                    float qGap = 6.0f;
                    float qW = (popW - 28.0f - qGap * 3.0f) / 4.0f;
                    int col = static_cast<int>((dipX - (pL + 14.0f)) / (qW + qGap));
                    int row = static_cast<int>((dipY - popTop) / popRowH);
                    if (col >= 0 && col < 4 && row >= 0 && row < 3) {
                        AddWeatherCity(kPopCities[row * 4 + col]);
                        CloseCityPicker();
                    }
                    return;
                }
                return;
            }

            // Top-right buttons inside weather body: [📍 Город ▾], [Подробнее / ← Кратко] and [↻]
            if (dipY >= topY + 46.0f && dipY <= topY + 76.0f) {
                if (dipX >= rightX - 46.0f && dipX <= rightX - 14.0f) {
                    WakeWeatherThread();
                    m_shimmerPhase = 0.0f;
                    return;
                }
                if (m_weatherSnap.valid && dipX >= rightX - 126.0f && dipX < rightX - 46.0f) {
                    m_weatherDetailsMode = !m_weatherDetailsMode;
                    return;
                }
                if (dipX >= leftX + 148.0f && dipX < rightX - 128.0f) {
                    m_weatherCityPickerOpen = true;
                    m_citySearchQuery.clear();
                    m_citySearchResults.clear();
                    m_citySearchLoading = false;
                    m_citySearchDebounce = 0.0f;
                    SetCitySearchFocus(true);
                    return;
                }
            }
            // Quick switch provider button when weather failed / API key missing
            if (!m_weatherSnap.valid && dipY >= m_pillRect.bottom - 52.0f && dipY <= m_pillRect.bottom - 18.0f) {
                int nextWp = (static_cast<int>(GetEffectiveWeatherProvider()) + 1) % 3;
                m_prefs.weatherProviderOverride = nextWp;
                SaveQuickPrefs(m_prefs);
                g_weatherProviderOverride.store(nextWp);
                WakeWeatherThread();
                return;
            }
        } else if (m_activeTab == ExpandedTab::System) {
            float innerL = leftX + 18.0f, innerR = rightX - 18.0f;

            // ---- Priority 1: Extended Timer (H:M:S) Popup Overlay ----
            if (m_timerPopupOpen) {
                float cx = (leftX + rightX) * 0.5f;
                float cy = (topY + 44.0f + m_pillRect.bottom - 4.0f) * 0.5f;
                float popW = 432.0f, popH = 232.0f;
                float pL = cx - popW * 0.5f, pR = cx + popW * 0.5f;
                float pT = cy - popH * 0.5f, pB = cy + popH * 0.5f;
                if (dipX < pL || dipX > pR || dipY < pT || dipY > pB) {
                    m_timerPopupOpen = false;
                    return;
                }
                if (dipY <= pT + 34.0f && dipX >= pR - 36.0f) {
                    m_timerPopupOpen = false;
                    return;
                }
                // 3 columns (H | M | S): pT + 42 .. pT + 132
                if (dipY >= pT + 42.0f && dipY <= pT + 132.0f && dipX >= pL + 22.0f && dipX <= pR - 22.0f) {
                    float colW = (popW - 44.0f - 20.0f) / 3.0f;
                    int col = static_cast<int>((dipX - (pL + 22.0f)) / (colW + 10.0f));
                    if (col >= 0 && col < 3) {
                        int delta = (dipY < pT + 72.0f) ? +1 : ((dipY > pT + 102.0f) ? -1 : 0);
                        if (delta != 0) {
                            if (col == 0) m_timerSetH = (m_timerSetH + delta + 24) % 24;
                            else if (col == 1) m_timerSetM = (m_timerSetM + delta + 60) % 60;
                            else m_timerSetS = (m_timerSetS + delta + 60) % 60;
                        }
                    }
                    return;
                }
                // Quick presets row: pT + 140 .. pT + 168 (1м | 5м | 15м | 30м | 1ч | 2ч)
                if (dipY >= pT + 140.0f && dipY <= pT + 168.0f && dipX >= pL + 16.0f && dipX <= pR - 16.0f) {
                    static constexpr int kPresetSecs[6] = { 60, 300, 900, 1800, 3600, 7200 };
                    int idx = static_cast<int>(((dipX - (pL + 16.0f)) / (popW - 32.0f)) * 6.0f);
                    if (idx >= 0 && idx < 6) {
                        int s = kPresetSecs[idx];
                        m_timerSetH = s / 3600;
                        m_timerSetM = (s % 3600) / 60;
                        m_timerSetS = s % 60;
                    }
                    return;
                }
                // Bottom action buttons: pB - 42 .. pB - 12 ([▶ Старт] | [Сброс] | [Закрыть])
                if (dipY >= pB - 44.0f && dipY <= pB - 10.0f && dipX >= pL + 16.0f && dipX <= pR - 16.0f) {
                    float bW = (popW - 32.0f - 16.0f) / 3.0f;
                    int bi = static_cast<int>((dipX - (pL + 16.0f)) / (bW + 8.0f));
                    if (bi == 0) {
                        int total = m_timerSetH * 3600 + m_timerSetM * 60 + m_timerSetS;
                        if (total > 0) {
                            m_timerTotalSec = static_cast<float>(total);
                            m_timerRemSec = static_cast<float>(total);
                            m_timerRunning = true;
                            m_timerPopupOpen = false;
                        }
                    } else if (bi == 1) {
                        m_timerRunning = false;
                        m_timerRemSec = 0.0f;
                        m_timerSetH = 0; m_timerSetM = 5; m_timerSetS = 0;
                    } else {
                        m_timerPopupOpen = false;
                    }
                    return;
                }
                return;
            }

            // ---- Priority 2: Monthly Calendar + Timed Events Popup Overlay ----
            if (m_calPopupOpen) {
                float cx = (leftX + rightX) * 0.5f;
                float cy = (topY + 44.0f + m_pillRect.bottom - 4.0f) * 0.5f;
                float popW = 616.0f, popH = 380.0f;
                float pL = cx - popW * 0.5f, pR = cx + popW * 0.5f;
                float pT = cy - popH * 0.5f, pB = cy + popH * 0.5f;
                if (dipX < pL || dipX > pR || dipY < pT || dipY > pB) {
                    CloseCalendarPopup();
                    return;
                }
                // Header close [✕] and Month navigation [◂] [Сегодня] [▸]
                if (dipY >= pT + 10.0f && dipY <= pT + 36.0f) {
                    if (dipX >= pR - 36.0f) { CloseCalendarPopup(); return; }
                    if (dipX >= pL + 14.0f && dipX <= pL + 40.0f) {
                        if (--m_calViewMonth < 1) { m_calViewMonth = 12; --m_calViewYear; }
                        m_calSelDay = 1;
                        return;
                    }
                    if (dipX >= pL + 220.0f && dipX <= pL + 246.0f) {
                        if (++m_calViewMonth > 12) { m_calViewMonth = 1; ++m_calViewYear; }
                        m_calSelDay = 1;
                        return;
                    }
                    if (dipX >= pL + 252.0f && dipX <= pL + 320.0f) {
                        SYSTEMTIME st = {}; GetLocalTime(&st);
                        m_calViewYear = st.wYear; m_calViewMonth = st.wMonth; m_calSelDay = st.wDay;
                        return;
                    }
                }
                // Left side: Month grid (pL + 40 .. pL + 320, pT + 66 .. pB - 14)
                float gridL = pL + 40.0f, gridR = pL + 320.0f;
                float gridT = pT + 66.0f, gridB = pB - 16.0f;
                if (dipX >= gridL && dipX <= gridR && dipY >= gridT && dipY <= gridB) {
                    float cellW = (gridR - gridL) / 7.0f;
                    float cellH = (gridB - gridT) / 6.0f;
                    int col = static_cast<int>((dipX - gridL) / cellW);
                    int row = static_cast<int>((dipY - gridT) / cellH);
                    auto daysInMonth = [](int y, int m) -> int {
                        static constexpr int kDim[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
                        int d = kDim[(m - 1) % 12];
                        if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0))) d = 29;
                        return d;
                    };
                    SYSTEMTIME firstSt = {}; firstSt.wYear = static_cast<WORD>(m_calViewYear); firstSt.wMonth = static_cast<WORD>(m_calViewMonth); firstSt.wDay = 1;
                    FILETIME ft = {}; SystemTimeToFileTime(&firstSt, &ft); FileTimeToSystemTime(&ft, &firstSt);
                    int startDow = (firstSt.wDayOfWeek + 6) % 7;
                    int dayNum = row * 7 + col - startDow + 1;
                    int dim = daysInMonth(m_calViewYear, m_calViewMonth);
                    if (dayNum >= 1 && dayNum <= dim) {
                        m_calSelDay = dayNum;
                    }
                    return;
                }
                // Right side: Selected day's events & Add Event controls (pL + 334 .. pR - 14)
                float rL = pL + 334.0f, rR = pR - 14.0f;
                if (dipX >= rL && dipX <= rR) {
                    // Event list delete [✕] (pT + 66 .. pT + 228)
                    if (dipY >= pT + 66.0f && dipY <= pT + 228.0f) {
                        float rowH = 38.0f;
                        int visIdx = static_cast<int>((dipY - (pT + 66.0f)) / rowH);
                        int cur = 0;
                        for (size_t i = 0; i < m_prefs.calEvents.size(); ++i) {
                            const auto& ev = m_prefs.calEvents[i];
                            if (ev.year == m_calViewYear && ev.month == m_calViewMonth && ev.day == m_calSelDay) {
                                if (cur == visIdx && dipX >= rR - 30.0f) {
                                    m_prefs.calEvents.erase(m_prefs.calEvents.begin() + i);
                                    SaveQuickPrefs(m_prefs);
                                    return;
                                }
                                ++cur;
                            }
                        }
                        return;
                    }
                    // Time steppers row (pT + 252 .. pT + 282): [− HH +] : [− MM +]
                    if (dipY >= pT + 252.0f && dipY <= pT + 284.0f) {
                        float half = (rR - rL - 10.0f) * 0.5f;
                        if (dipX < rL + half) {
                            if (dipX < rL + 32.0f) m_calEvHour = (m_calEvHour + 23) % 24;
                            else if (dipX > rL + half - 32.0f) m_calEvHour = (m_calEvHour + 1) % 24;
                        } else if (dipX >= rL + half + 10.0f) {
                            float mL = rL + half + 10.0f;
                            if (dipX < mL + 32.0f) m_calEvMin = (m_calEvMin + 59) % 60;
                            else if (dipX > rR - 32.0f) m_calEvMin = (m_calEvMin + 1) % 60;
                        }
                        return;
                    }
                    // Text input box (pT + 290 .. pT + 322)
                    if (dipY >= pT + 290.0f && dipY <= pT + 322.0f) {
                        m_calInputFocused = true;
                        SetCitySearchFocus(true);
                        m_citySearchFocused = false;
                        return;
                    }
                    // Add event button (pT + 330 .. pB - 14)
                    if (dipY >= pT + 330.0f && dipY <= pB - 14.0f) {
                        std::wstring txt = SanitizePlainText(m_calEvText);
                        if (txt.empty()) txt = LText(L"Reminder", L"Напоминание");
                        if (m_prefs.calEvents.size() >= 32) m_prefs.calEvents.erase(m_prefs.calEvents.begin());
                        CalendarEventItem ev;
                        ev.year = m_calViewYear; ev.month = m_calViewMonth; ev.day = m_calSelDay;
                        ev.hour = m_calEvHour; ev.minute = m_calEvMin;
                        ev.text = txt; ev.fired = false;
                        m_prefs.calEvents.push_back(std::move(ev));
                        SaveQuickPrefs(m_prefs);
                        m_calEvText.clear();
                        return;
                    }
                }
                return;
            }

            // Volume mute icon click (inside Sliders Card)
            if (fabsf(dipY - (topY + 70.0f)) <= 16.0f && dipX >= innerL && dipX <= leftX + 58.0f) {
                ToggleSystemMute();
                return;
            }

            // Section 2: 4 Control Tiles Row (Mic | Keep Awake | Timer | Calendar)
            float ccTop = topY + 136.0f, ccBot = topY + 194.0f;
            if (dipY >= ccTop && dipY <= ccBot && dipX >= innerL && dipX <= innerR) {
                float tGap = 8.0f;
                float tW = (innerR - innerL - tGap * 3.0f) / 4.0f;
                int tile = static_cast<int>((dipX - innerL) / (tW + tGap));
                if (tile == 0) {
                    ToggleMicMute();
                } else if (tile == 1) {
                    ToggleCaffeine();
                } else if (tile == 2) {
                    float tileR = innerL + 2.0f * (tW + tGap) + tW;
                    if (m_timerRemSec <= 0.5f || (dipX >= tileR - 28.0f && dipY <= ccTop + 26.0f)) {
                        m_timerPopupOpen = true;
                    } else {
                        m_timerRunning = !m_timerRunning;
                    }
                } else if (tile == 3) {
                    OpenCalendarPopup();
                }
                return;
            }

            // Section 3: App Launcher (left) + Compact Connected USB Drives (right when present)
            std::vector<const DiskDriveInfo*> usbList;
            for (const auto& d : m_disks) {
                if (d.isUsbOrRemovable && usbList.size() < 4) usbList.push_back(&d);
            }
            bool hasUsb = !usbList.empty();
            float alTop = topY + 202.0f;
            float alBot = m_pillRect.bottom - 56.0f;
            float usbColW = 248.0f, colGap = 10.0f;
            float alL = innerL;
            float alR = hasUsb ? (innerR - usbColW - colGap) : innerR;

            // Open "+ пусто" Add App dropdown menu takes click priority!
            if (m_appAddMenuOpen) {
                float mCx = (alL + alR) * 0.5f;
                float mL = mCx - 102.0f, mR = mCx + 102.0f;
                float mT = alTop + 42.0f, mB = mT + 62.0f;
                if (dipX >= mL && dipX <= mR && dipY >= mT && dipY <= mB) {
                    m_appAddMenuOpen = false;
                    if (dipY < mT + 31.0f) {
                        PostMessageW(m_hwnd, WM_APP_SYS_EVENT, EVT_APP_FILE_PICKED, 0);
                    } else {
                        PinAppFromClipboard();
                    }
                    return;
                }
                m_appAddMenuOpen = false;
                return;
            }

            if (dipY >= alTop && dipY <= alBot && dipX >= alL && dipX <= alR) {
                if (dipY >= alTop + 28.0f) {
                    float gL = alL + 8.0f, gR = alR - 8.0f;
                    float gGap = 6.0f;
                    int cols = hasUsb ? 2 : 4;
                    float cW = (gR - gL - gGap * static_cast<float>(cols - 1)) / static_cast<float>(cols);
                    float rowH = hasUsb ? 28.5f : 34.0f;
                    int col = static_cast<int>((dipX - gL) / (cW + gGap));
                    int row = static_cast<int>((dipY - (alTop + 28.0f)) / rowH);
                    int maxRows = hasUsb ? 4 : 2;
                    if (col >= 0 && col < cols && row >= 0 && row < maxRows) {
                        int idx = row * cols + col;
                        if (idx >= 0 && idx < static_cast<int>(m_prefs.pinnedApps.size())) {
                            float cellR = gL + static_cast<float>(col) * (cW + gGap) + cW;
                            if (dipX >= cellR - 22.0f) {
                                m_prefs.pinnedApps.erase(m_prefs.pinnedApps.begin() + idx);
                                SaveQuickPrefs(m_prefs);
                            } else {
                                std::wstring launchTarget = m_prefs.pinnedApps[idx].target;
#ifndef _WIN64
                                // Under 32-bit WOW64, redirect explicit System32 paths to Sysnative so 64-bit tools work
                                wchar_t winDir[MAX_PATH] = {};
                                if (GetSystemWindowsDirectoryW(winDir, MAX_PATH) > 0) {
                                    std::wstring sys32 = std::wstring(winDir) + L"\\System32\\";
                                    if (launchTarget.size() > sys32.size() &&
                                        _wcsnicmp(launchTarget.c_str(), sys32.c_str(), sys32.size()) == 0) {
                                        std::wstring nativePath = std::wstring(winDir) + L"\\Sysnative\\" + launchTarget.substr(sys32.size());
                                        if (GetFileAttributesW(nativePath.c_str()) != INVALID_FILE_ATTRIBUTES) {
                                            launchTarget = std::move(nativePath);
                                        }
                                    }
                                }
#endif
                                ShellExecuteW(nullptr, L"open", launchTarget.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                                SetState(IslandState::Idle, 0.0f, true);
                            }
                        } else {
                            m_appAddMenuOpen = true;
                        }
                    }
                }
                return;
            }

            // Right compact panel: Connected USB Drives (when mounted)
            if (hasUsb) {
                float usbL = innerR - usbColW, usbR = innerR;
                if (dipY >= alTop + 25.0f && dipY <= alBot && dipX >= usbL && dipX <= usbR) {
                    float itemH = 56.0f;
                    int idx = static_cast<int>((dipY - (alTop + 25.0f)) / itemH);
                    if (idx >= 0 && idx < static_cast<int>(usbList.size())) {
                        const DiskDriveInfo* d = usbList[idx];
                        float itemY0 = alTop + 25.0f + static_cast<float>(idx) * itemH;
                        if (dipY >= itemY0 + 23.0f) {
                            float midBtn = (usbL + usbR) * 0.5f;
                            if (dipX >= midBtn) {
                                EjectDriveAsync(d->letter, m_hwnd);
                                g_diskRescanRequested.store(true);
                            } else {
                                wchar_t root[4] = { d->letter, L':', L'\\', L'\0' };
                                ShellExecuteW(nullptr, L"open", root, nullptr, nullptr, SW_SHOWNORMAL);
                                SetState(IslandState::Idle, 0.0f, true);
                            }
                        }
                    }
                    return;
                }
            }

            // Section 4: Bottom Row — 4 Quick System Actions (Lock | Sleep | Empty Bin | Task Manager)
            float uTop = m_pillRect.bottom - 46.0f;
            float uBot = m_pillRect.bottom - 14.0f;
            float uBtnW = (innerR - innerL - 24.0f) / 4.0f;
            if (dipY >= uTop && dipY <= uBot && dipX >= innerL && dipX <= innerR) {
                int uIdx = static_cast<int>((dipX - innerL) / (uBtnW + 8.0f));
                if (uIdx == 0) {
                    m_sysConfirmAction = 0; m_sysConfirmTimer = 0.0f;
                    SetState(IslandState::Idle, 0.0f, true);
                    LockWorkStation();
                    return;
                } else if (uIdx == 1) {
                    if (m_sysConfirmAction == 1 && m_sysConfirmTimer > 0.0f) {
                        m_sysConfirmAction = 0; m_sysConfirmTimer = 0.0f;
                        SetState(IslandState::Idle, 0.0f, true);
                        HMODULE hPowr = LoadLibraryExW(L"powrprof.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
                        if (hPowr) {
                            using SetSuspendFn = BOOLEAN(WINAPI*)(BOOLEAN, BOOLEAN, BOOLEAN);
                            auto fn = reinterpret_cast<SetSuspendFn>(GetProcAddress(hPowr, "SetSuspendState"));
                            if (fn) fn(FALSE, FALSE, FALSE);
                            FreeLibrary(hPowr);
                        }
                    } else {
                        m_sysConfirmAction = 1;
                        m_sysConfirmTimer = 3.5f;
                    }
                    return;
                } else if (uIdx == 2) {
                    if (m_sysConfirmAction == 2 && m_sysConfirmTimer > 0.0f) {
                        m_sysConfirmAction = 0; m_sysConfirmTimer = 0.0f;
                        SHEmptyRecycleBinW(nullptr, nullptr, SHERB_NOCONFIRMATION | SHERB_NOPROGRESSUI | SHERB_NOSOUND);
                        m_clipToastTitle = LText(L"Recycle Bin Emptied", L"Корзина очищена");
                        m_clipToastSub = LText(L"Deleted files cleared", L"Удалённые файлы очищены");
                        m_clipToastColor = MakeColor(0.20f, 0.88f, 0.58f);
                        m_shimmerPhase = 0.0f;
                        SetState(IslandState::ClipboardToast, 2.0f, true);
                    } else {
                        m_sysConfirmAction = 2;
                        m_sysConfirmTimer = 3.5f;
                    }
                    return;
                } else if (uIdx == 3) {
                    m_sysConfirmAction = 0; m_sysConfirmTimer = 0.0f;
                    ShellExecuteW(nullptr, L"open", L"taskmgr.exe", nullptr, nullptr, SW_SHOWNORMAL);
                    SetState(IslandState::Idle, 0.0f, true);
                    return;
                }
            }
        } else if (m_activeTab == ExpandedTab::Audio) {
            float innerL = leftX + 18.0f, innerR = rightX - 18.0f;

            // Top-right action pills inside Audio Output header: [Микрофон] and [↻]
            if (dipY >= topY + 52.0f && dipY <= topY + 76.0f) {
                if (dipX >= innerR - 34.0f) {
                    RefreshAudioMixerAndDevices();
                    m_shimmerPhase = 0.0f;
                    return;
                }
                if (dipX >= innerR - 134.0f && dipX < innerR - 38.0f) {
                    ToggleMicMute();
                    return;
                }
            }

            // Audio Output Devices 2x2 grid (y = topY + 80 .. topY + 148)
            float devGridTop = topY + 80.0f;
            float devRowH = 33.0f;
            if (!m_audioDevices.empty() && dipY >= devGridTop && dipY < devGridTop + 2.0f * devRowH &&
                dipX >= innerL + 8.0f && dipX <= innerR - 8.0f) {
                float dGap = 8.0f;
                float dW = (innerR - innerL - 16.0f - dGap) * 0.5f;
                int col = (dipX >= innerL + 8.0f + dW + dGap * 0.5f) ? 1 : 0;
                int row = static_cast<int>((dipY - devGridTop) / devRowH);
                int idx = row * 2 + col;
                if (idx >= 0 && idx < static_cast<int>(m_audioDevices.size())) {
                    SwitchDefaultAudioDevice(m_audioDevices[idx].id);
                    return;
                }
            }

            // Per-App Volume Mixer Mute icon click (left side of each row)
            float listTop = topY + 188.0f;
            float rowH = 34.0f;
            if (dipY >= listTop && dipY < listTop + static_cast<float>(m_appSessions.size()) * rowH) {
                int idx = static_cast<int>((dipY - listTop) / rowH);
                if (idx >= 0 && idx < static_cast<int>(m_appSessions.size()) && dipX <= leftX + 180.0f) {
                    ToggleAppSessionMute(idx);
                    return;
                }
            }
        } else if (m_activeTab == ExpandedTab::Monitor) {
            // Clicking any Disk row in Card (0,2) opens that drive in Explorer!
            float innerL = leftX + 18.0f, innerR = rightX - 18.0f;
            float innerW = innerR - innerL;
            float tY = topY + 50.0f, bY = m_pillRect.bottom - 14.0f;
            float gap = 10.0f;
            float cardW = (innerW - gap) * 0.5f;
            float cardH = (bY - tY - gap * 2.0f) / 3.0f;
            float dCardT = tY + 2.0f * (cardH + gap);
            float dCardB = dCardT + cardH;
            if (dipX >= innerL && dipX <= innerL + cardW && dipY >= dCardT + 26.0f && dipY <= dCardB - 6.0f && !m_disks.empty()) {
                int visD = static_cast<int>(m_disks.size()) > 4 ? 4 : static_cast<int>(m_disks.size());
                float rowH = (dCardB - 6.0f - (dCardT + 26.0f)) / static_cast<float>(visD);
                int idx = static_cast<int>((dipY - (dCardT + 26.0f)) / rowH);
                if (idx >= 0 && idx < visD) {
                    wchar_t root[4] = { m_disks[idx].letter, L':', L'\\', L'\0' };
                    ShellExecuteW(nullptr, L"open", root, nullptr, nullptr, SW_SHOWNORMAL);
                    SetState(IslandState::Idle, 0.0f, true);
                }
            }
            return;
        } else if (m_activeTab == ExpandedTab::Shelf) {
            // ---- BUILT-IN SCREENSHOT EDITOR CLICKS (820 x 540 px) ----
            if (m_shelfShotMode && !m_shotHistory.empty()) {
                if (m_selectedShotIdx >= static_cast<int>(m_shotHistory.size())) m_selectedShotIdx = 0;
                float tbTop = topY + 46.0f, tbBot = topY + 74.0f;
                const float toolWs[5] = { 64.0f, 74.0f, 68.0f, 74.0f, 74.0f };
                float blurBtnX = leftX + 16.0f + toolWs[0] + 4.0f + toolWs[1] + 4.0f + toolWs[2] + 4.0f;

                // Blur dropdown menu clicks (takes priority when open!)
                if (m_shotBlurMenuOpen) {
                    float mL = blurBtnX, mR = blurBtnX + 126.0f;
                    float mT = tbBot + 4.0f, mB = mT + 86.0f;
                    if (dipX >= mL && dipX <= mR && dipY >= mT && dipY <= mB) {
                        int opt = static_cast<int>((dipY - mT - 4.0f) / 26.0f);
                        if (opt >= 0 && opt <= 2) {
                            m_shotBlurMode = static_cast<ShotBlurMode>(opt);
                            m_shotTool = ShotEditTool::Blur;
                        }
                        m_shotBlurMenuOpen = false;
                        return;
                    }
                    // Clicking outside the dropdown closes it (unless clicking the Blur button itself below)
                    if (!(dipY >= tbTop && dipY <= tbBot && dipX >= blurBtnX && dipX <= blurBtnX + toolWs[3])) {
                        m_shotBlurMenuOpen = false;
                    }
                }

                // Top toolbar: 5 tools | 6 colors | 3 thicknesses | Undo | Clear | Back
                if (dipY >= tbTop && dipY <= tbBot) {
                    float curX = leftX + 16.0f;
                    for (int t = 0; t < 5; ++t) {
                        if (dipX >= curX && dipX <= curX + toolWs[t]) {
                            if (t == static_cast<int>(ShotEditTool::Blur)) {
                                m_shotTool = ShotEditTool::Blur;
                                m_shotBlurMenuOpen = !m_shotBlurMenuOpen;
                            } else {
                                m_shotTool = static_cast<ShotEditTool>(t);
                                m_shotBlurMenuOpen = false;
                            }
                            return;
                        }
                        curX += toolWs[t] + 4.0f;
                    }
                    curX += 6.0f;
                    // 6 color dots (each 20px step)
                    for (int c = 0; c < 6; ++c) {
                        if (dipX >= curX && dipX <= curX + 19.0f) {
                            m_shotColorIdx = c;
                            m_shotBlurMenuOpen = false;
                            return;
                        }
                        curX += 20.0f;
                    }
                    curX += 6.0f;
                    // 3 thickness pills (S / M / L, each 22px wide, gap 3px)
                    for (int k = 0; k < 3; ++k) {
                        if (dipX >= curX && dipX <= curX + 22.0f) {
                            m_shotThickIdx = k;
                            m_shotBlurMenuOpen = false;
                            return;
                        }
                        curX += 25.0f;
                    }
                    // Undo, Clear, Back on right side
                    if (dipX >= rightX - 156.0f && dipX < rightX - 126.0f) {
                        if (!m_shotEditOps.empty()) m_shotEditOps.pop_back();
                        return;
                    }
                    if (dipX >= rightX - 122.0f && dipX < rightX - 92.0f) {
                        m_shotEditOps.clear();
                        return;
                    }
                    if (dipX >= rightX - 88.0f) {
                        m_shelfShotMode = false;
                        m_shotBlurMenuOpen = false;
                        m_shotEditOps.clear();
                        m_drawingShotEdit = false;
                        return;
                    }
                }
                // Right vertical thumbnail strip (up to 4 shots)
                float stageTop = topY + 82.0f;
                float stripL = rightX - 102.0f, stripR = rightX - 16.0f;
                float thumbH = 68.0f;
                if (dipX >= stripL && dipX <= stripR && dipY >= stageTop && dipY < stageTop + static_cast<float>(m_shotHistory.size()) * thumbH) {
                    int idx = static_cast<int>((dipY - stageTop) / thumbH);
                    if (idx >= 0 && idx < static_cast<int>(m_shotHistory.size()) && idx != m_selectedShotIdx) {
                        m_selectedShotIdx = idx;
                        m_shotEditOps.clear();
                        m_drawingShotEdit = false;
                    }
                    return;
                }
                // Bottom 6 action buttons: Save PNG | Copy | Paint | View | New Snip | Delete
                float btnTop = m_pillRect.bottom - 44.0f, btnBot = m_pillRect.bottom - 14.0f;
                float innerL = leftX + 16.0f, innerR = rightX - 16.0f;
                if (dipY >= btnTop && dipY <= btnBot && dipX >= innerL && dipX <= innerR) {
                    int bIdx = static_cast<int>(((dipX - innerL) / (innerR - innerL)) * 6.0f);
                    if (bIdx == 0) { SaveScreenshotByIndex(m_selectedShotIdx, false); return; }
                    if (bIdx == 1) { CopyScreenshotToClipboard(m_selectedShotIdx); return; }
                    if (bIdx == 2) { OpenScreenshotInPaint(m_selectedShotIdx); return; }
                    if (bIdx == 3) { SaveScreenshotByIndex(m_selectedShotIdx, true); return; }
                    if (bIdx == 4) { LaunchSnippingTool(); return; }
                    if (bIdx == 5) {
                        m_shotHistory.erase(m_shotHistory.begin() + m_selectedShotIdx);
                        m_shotEditOps.clear();
                        if (m_shotHistory.empty()) { m_shelfShotMode = false; m_selectedShotIdx = 0; }
                        else if (m_selectedShotIdx >= static_cast<int>(m_shotHistory.size())) m_selectedShotIdx = static_cast<int>(m_shotHistory.size()) - 1;
                        return;
                    }
                }
                return;
            }

            float midX = (leftX + rightX) * 0.5f;
            float padX = 16.0f;
            // Notification Detail Popup click handling (takes priority over Shelf!)
            if (m_openNotifIdx >= 0 && m_openNotifIdx < static_cast<int>(m_notifHistory.size())) {
                float cx = (leftX + rightX) * 0.5f;
                float cy = (topY + 43.0f + m_pillRect.bottom - 4.0f) * 0.5f;
                float popW = 460.0f, popH = 252.0f;
                float pL = cx - popW * 0.5f, pR = cx + popW * 0.5f;
                float pT = cy - popH * 0.5f, pB = cy + popH * 0.5f;

                // Click outside popup -> close
                if (dipX < pL || dipX > pR || dipY < pT || dipY > pB) {
                    m_openNotifIdx = -1;
                    return;
                }
                // Top-right [✕] close button
                if (dipX >= pR - 36.0f && dipY <= pT + 38.0f) {
                    m_openNotifIdx = -1;
                    return;
                }
                // Bottom 3 buttons: [Копировать] [Удалить] [Закрыть]
                if (dipY >= pB - 42.0f && dipY <= pB - 12.0f && dipX >= pL + 16.0f && dipX <= pR - 16.0f) {
                    int bIdx = static_cast<int>(((dipX - (pL + 16.0f)) / (popW - 32.0f)) * 3.0f);
                    if (bIdx == 0) {
                        const auto& nf = m_notifHistory[m_openNotifIdx];
                        std::wstring full = nf.title;
                        if (!nf.body.empty()) {
                            if (!full.empty()) full += L"\r\n";
                            full += nf.body;
                        }
                        CopyTextToClipboard(full);
                        m_openNotifIdx = -1;
                    } else if (bIdx == 1) {
                        m_notifHistory.erase(m_notifHistory.begin() + m_openNotifIdx);
                        m_openNotifIdx = -1;
                    } else {
                        m_openNotifIdx = -1;
                    }
                }
                return;
            }
            // Translator Modal Overlay clicks (takes priority when open!)
            if (m_shelfTranslateOpen) {
                float cx = (leftX + rightX) * 0.5f;
                float cy = (topY + 44.0f + m_pillRect.bottom - 4.0f) * 0.5f;
                float popW = 604.0f, popH = 382.0f;
                float pL = cx - popW * 0.5f, pR = cx + popW * 0.5f;
                float pT = cy - popH * 0.5f, pB = cy + popH * 0.5f;
                if (dipX < pL || dipX > pR || dipY < pT || dipY > pB) {
                    CloseTranslatorModal();
                    return;
                }
                // Header: [✕]
                if (dipY >= pT + 10.0f && dipY <= pT + 36.0f && dipX >= pR - 38.0f) {
                    CloseTranslatorModal();
                    return;
                }
                // Language selector pills (pT + 42 .. pT + 68): Авто | RU | EN | DE | FR | ES
                if (dipY >= pT + 42.0f && dipY <= pT + 68.0f && dipX >= pL + 14.0f && dipX <= pR - 14.0f) {
                    int seg = static_cast<int>(((dipX - (pL + 14.0f)) / (popW - 28.0f)) * 6.0f);
                    if (seg >= 0 && seg < 6) {
                        m_trTargetIdx = seg;
                        TriggerTranslateNow();
                    }
                    return;
                }
                // Source text box (pT + 76 .. pT + 184)
                if (dipY >= pT + 76.0f && dipY <= pT + 184.0f && dipX >= pL + 14.0f && dipX <= pR - 14.0f) {
                    if (!m_trSourceText.empty() && dipY <= pT + 102.0f && dipX >= pR - 44.0f) {
                        m_trSourceText.clear();
                        m_trResultText.clear();
                        m_trLoading = false;
                    }
                    m_trInputFocused = true;
                    SetCitySearchFocus(true);
                    m_citySearchFocused = false;
                    return;
                }
                // Result box click copies translation
                if (dipY >= pT + 194.0f && dipY <= pB - 50.0f && dipX >= pL + 14.0f && dipX <= pR - 14.0f) {
                    if (!m_trResultText.empty()) CopyTranslationToClipboard();
                    return;
                }
                // Bottom action buttons (pB - 42 .. pB - 12): [📋 Копировать] | [⇄ Поменять] | [📋 Из буфера]
                if (dipY >= pB - 44.0f && dipY <= pB - 10.0f && dipX >= pL + 14.0f && dipX <= pR - 14.0f) {
                    float bW = (popW - 28.0f - 16.0f) / 3.0f;
                    int bi = static_cast<int>((dipX - (pL + 14.0f)) / (bW + 8.0f));
                    if (bi == 0) {
                        CopyTranslationToClipboard();
                    } else if (bi == 1) {
                        if (!m_trResultText.empty()) {
                            m_trSourceText = m_trResultText;
                            if (m_trSourceText.size() > 360) m_trSourceText.resize(360);
                        }
                        if (m_trTargetIdx == 1) m_trTargetIdx = 2;
                        else if (m_trTargetIdx == 2) m_trTargetIdx = 1;
                        TriggerTranslateNow();
                    } else if (bi == 2) {
                        PasteClipboardIntoTranslator();
                    }
                    return;
                }
                return;
            }
            // QR Overlay modal click closes it
            if (m_shelfQrOpen) {
                m_shelfQrOpen = false;
                return;
            }
            // Bottom Notification History Grid (2x2 large cards) clicks
            float notifTop = m_pillRect.bottom - 126.0f;
            if (dipY >= notifTop && dipY <= m_pillRect.bottom - 10.0f) {
                // Header "Очистить" button on right
                if (!m_notifHistory.empty() && dipY <= notifTop + 17.0f && dipX >= rightX - 78.0f) {
                    m_notifHistory.clear();
                    m_openNotifIdx = -1;
                    return;
                }
                // 2x2 large notification cards grid (up to 4 cards)
                float gridTop = notifTop + 20.0f;
                float nRowH = 48.0f;
                if (!m_notifHistory.empty() && dipY >= gridTop && dipX >= leftX + padX && dipX <= rightX - padX) {
                    int cnt = std::min<int>(static_cast<int>(m_notifHistory.size()), 4);
                    float nGap = 8.0f;
                    float nW = (rightX - leftX - padX * 2.0f - nGap) * 0.5f;
                    int col = (dipX >= leftX + padX + nW + nGap * 0.5f) ? 1 : 0;
                    int row = static_cast<int>((dipY - gridTop) / nRowH);
                    int idx = row * 2 + col;
                    if (row >= 0 && row < 2 && idx >= 0 && idx < cnt) {
                        m_openNotifIdx = idx;
                    }
                    return;
                }
                return;
            }
            // Top action buttons on Shelf: [🌐 Перевод] [QR] [Без формата] | [✂ Скрин] [💧 Цвет] [Очистить]
            if (dipY >= topY + 45.0f && dipY <= topY + 68.0f) {
                if (dipX >= midX - 222.0f && dipX < midX - 158.0f) {
                    OpenTranslatorModal();
                    return;
                }
                if (dipX >= midX - 154.0f && dipX < midX - 122.0f) {
                    OpenQrForClipboard();
                    return;
                }
                if (dipX >= midX - 118.0f && dipX <= midX - 10.0f) {
                    PasteWithoutFormatting();
                    return;
                }
                if (dipX >= midX + 10.0f && dipX <= midX + 82.0f) {
                    LaunchSnippingTool();
                    return;
                }
                if (dipX >= midX + 88.0f && dipX <= midX + 158.0f) {
                    StartColorPicker();
                    return;
                }
                if (!m_droppedFiles.empty() && dipX >= rightX - 76.0f) {
                    m_droppedFiles.clear();
                    return;
                }
            }
            float listTop = topY + 72.0f;
            float clipRowH = 36.0f;
            float fileRowH = 30.0f;

            // Right side: 2x2 Screenshot History Gallery with live previews
            if (dipX >= midX + 10.0f && !m_shotHistory.empty()) {
                float rightColL = midX + 10.0f;
                float rightColR = rightX - padX;
                float shotGap = 8.0f;
                float shotW = (rightColR - rightColL - shotGap) * 0.5f;
                float shotH = 98.0f;
                int shotCount = static_cast<int>(m_shotHistory.size());
                if (shotCount > 4) shotCount = 4;
                for (int i = 0; i < shotCount; ++i) {
                    int col = i % 2;
                    int row = i / 2;
                    float sx0 = rightColL + static_cast<float>(col) * (shotW + shotGap);
                    float sy0 = listTop + static_cast<float>(row) * (shotH + shotGap);
                    float sx1 = sx0 + shotW;
                    float sy1 = sy0 + shotH;
                    if (dipX >= sx0 && dipX <= sx1 && dipY >= sy0 && dipY <= sy1) {
                        // Dedicated bottom-right buttons: [✎ Edit] [PNG Save] [✕ Delete]
                        if (dipX >= sx1 - 26.0f && dipX <= sx1 - 4.0f && dipY >= sy1 - 23.0f) {
                            m_shotHistory.erase(m_shotHistory.begin() + i);
                            if (m_selectedShotIdx >= static_cast<int>(m_shotHistory.size())) {
                                m_selectedShotIdx = m_shotHistory.empty() ? 0 : static_cast<int>(m_shotHistory.size()) - 1;
                            }
                            if (m_copiedShotIdx == i) m_copiedShotTimer = 0.0f;
                        } else if (dipX >= sx1 - 66.0f && dipX < sx1 - 26.0f && dipY >= sy1 - 23.0f) {
                            // ONLY the dedicated PNG button saves to Desktop!
                            SaveScreenshotByIndex(i, false);
                        } else if (dipX >= sx1 - 92.0f && dipX < sx1 - 66.0f && dipY >= sy1 - 23.0f) {
                            m_selectedShotIdx = i;
                            m_shotEditOps.clear();
                            m_drawingShotEdit = false;
                            m_shotBlurMenuOpen = false;
                            m_shelfShotMode = true;
                        } else {
                            // Clicking anywhere else on the screenshot card copies it to clipboard!
                            CopyScreenshotToClipboard(i);
                        }
                        return;
                    }
                }
            }

            if (dipY >= listTop) {
                if (dipX < midX) {
                    int idx = static_cast<int>((dipY - listTop) / clipRowH);
                    if (idx >= 0 && idx < static_cast<int>(m_clipHistory.size())) {
                        const std::wstring& item = m_clipHistory[idx];
                        bool isUrl = (item.rfind(L"http://", 0) == 0 || item.rfind(L"https://", 0) == 0);
                        if (isUrl && dipX >= midX - 36.0f) {
                            ShellExecuteW(nullptr, L"open", item.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                        } else {
                            size_t eq = item.rfind(L" = ");
                            if (eq != std::wstring::npos && eq + 3 < item.size()) {
                                CopyTextToClipboard(item.substr(eq + 3));
                            } else {
                                CopyTextToClipboard(item);
                            }
                        }
                    }
                } else {
                    int shotRows = m_shotHistory.empty() ? 0 : (std::min<int>(static_cast<int>(m_shotHistory.size()), 4) + 1) / 2;
                    float filesTop = m_shotHistory.empty() ? listTop : (listTop + static_cast<float>(shotRows) * (98.0f + 8.0f) + 6.0f);
                    if (dipY >= filesTop) {
                        int idx = static_cast<int>((dipY - filesTop) / fileRowH);
                        if (idx >= 0 && idx < static_cast<int>(m_droppedFiles.size())) {
                            ShellExecuteW(nullptr, L"open", m_droppedFiles[idx].c_str(), nullptr, nullptr, SW_SHOWNORMAL);
                        }
                    }
                }
            }
        } else if (m_activeTab == ExpandedTab::Veil) {
            float padX = 16.0f;
            float innerL = leftX + padX;
            float innerR = rightX - padX;
            float bottomY = m_pillRect.bottom;

            if (!m_veilSnap.running) {
                if (m_veilSearchFocused) SetVeilSearchFocus(false);
                float bodyBot = bottomY - 16.0f;
                float cx = (leftX + rightX) * 0.5f;
                float btnT = bodyBot - 36.0f, btnB = bodyBot - 4.0f;
                if (dipY >= btnT && dipY <= btnB) {
                    if (!m_veilSnap.exePath.empty()) {
                        if (dipX >= cx - 146.0f && dipX <= cx + 18.0f) {
                            ShellExecuteW(nullptr, L"open", m_veilSnap.exePath.c_str(), L"--minimized", nullptr, SW_SHOWNORMAL);
                            g_veilRefreshNow.store(true);
                            if (g_veilWakeEvent) SetEvent(g_veilWakeEvent);
                        } else if (dipX >= cx + 26.0f && dipX <= cx + 146.0f) {
                            g_veilRefreshNow.store(true);
                            if (g_veilWakeEvent) SetEvent(g_veilWakeEvent);
                        }
                    } else if (dipX >= cx - 110.0f && dipX <= cx + 110.0f) {
                        g_veilRefreshNow.store(true);
                        if (g_veilWakeEvent) SetEvent(g_veilWakeEvent);
                    }
                }
                return;
            }

            // 1. Hero Card (top + 48 .. top + 122)
            float heroT = topY + 48.0f, heroB = topY + 122.0f;
            if (dipY >= heroT && dipY <= heroB && dipX >= innerL && dipX <= innerR) {
                if (m_veilSearchFocused) SetVeilSearchFocus(false);
                float pCx = innerL + 36.0f, pCy = heroT + 37.0f;
                float dx = dipX - pCx, dy = dipY - pCy;
                if (dx * dx + dy * dy <= 26.0f * 26.0f) {
                    EnqueueVeilCmd(L"/api/v1/toggle", "{\"promptAdmin\":true}", false);
                    m_veilSnap.connecting = !m_veilSnap.connected;
                    return;
                }
                // Right 2x2 Action Buttons
                if (dipY >= heroT + 9.0f && dipY <= heroT + 34.0f) {
                    if (dipX >= innerR - 190.0f && dipX <= innerR - 102.0f) {
                        if (m_veilSnap.pingBusy) {
                            EnqueueVeilCmd(L"/api/v1/ping", "{\"scope\":\"cancel\"}", true);
                        } else {
                            EnqueueVeilCmd(L"/api/v1/ping", "{\"scope\":\"selected\"}", true);
                        }
                        return;
                    }
                    if (dipX >= innerR - 96.0f && dipX <= innerR - 8.0f) {
                        // Open Veil main window AND collapse Dynamic Island!
                        EnqueueVeilCmd(L"/api/v1/window", "{\"action\":\"show\"}", false);
                        SetState(IslandState::Idle, 0.0f, true);
                        return;
                    }
                } else if (dipY >= heroT + 40.0f && dipY <= heroT + 65.0f) {
                    if (dipX >= innerR - 190.0f && dipX <= innerR - 102.0f) {
                        EnqueueVeilCmd(L"/api/v1/subscriptions/refresh", "{}", true);
                        m_veilSnap.updatingSubs = true;
                        return;
                    }
                    if (dipX >= innerR - 96.0f && dipX <= innerR - 8.0f) {
                        EnqueueVeilCmd(L"/api/v1/ip/check", "{}", false);
                        return;
                    }
                }
                return;
            }

            // 2. Compact Mode & Core Strip (top + 129 .. top + 165)
            float stripT = topY + 129.0f, stripB = topY + 165.0f;
            if (dipY >= stripT && dipY <= stripB && dipX >= innerL && dipX <= innerR) {
                if (m_veilSearchFocused) SetVeilSearchFocus(false);
                float mL = innerL, mR = innerL + 198.0f;
                float cL = innerL + 206.0f, cR = innerL + 402.0f;
                float sL = innerL + 410.0f, sR = innerR;
                if (dipX >= mL && dipX <= mR) {
                    static constexpr const char* kModes[3] = { "proxy", "tun", "mixed" };
                    static constexpr const wchar_t* kModesW[3] = { L"proxy", L"tun", L"mixed" };
                    int idx = static_cast<int>(((dipX - mL) / (mR - mL)) * 3.0f);
                    if (idx < 0) idx = 0; if (idx > 2) idx = 2;
                    m_veilSnap.modeValue = kModesW[idx];
                    std::string body = std::string("{\"mode\":\"") + kModes[idx] + "\",\"reconnectIfConnected\":true,\"promptAdmin\":true}";
                    EnqueueVeilCmd(L"/api/v1/mode", body, false);
                } else if (dipX >= cL && dipX <= cR) {
                    static constexpr const char* kCores[3] = { "Auto", "Xray", "SingBox" };
                    static constexpr const wchar_t* kCoresW[3] = { L"Auto", L"Xray", L"SingBox" };
                    int idx = static_cast<int>(((dipX - cL) / (cR - cL)) * 3.0f);
                    if (idx < 0) idx = 0; if (idx > 2) idx = 2;
                    m_veilSnap.coreEngine = kCoresW[idx];
                    std::string body = std::string("{\"coreEngine\":\"") + kCores[idx] + "\",\"reconnectIfConnected\":true,\"promptAdmin\":true}";
                    EnqueueVeilCmd(L"/api/v1/mode", body, false);
                } else if (dipX >= sL && dipX <= sR) {
                    m_veilSnap.systemProxy = !m_veilSnap.systemProxy;
                    std::string body = std::string("{\"systemProxy\":") + (m_veilSnap.systemProxy ? "true" : "false") +
                                       ",\"reconnectIfConnected\":true,\"promptAdmin\":false}";
                    EnqueueVeilCmd(L"/api/v1/mode", body, false);
                }
                return;
            }

            // 3. Full-Width Compact Server List Card (top + 173 .. bottom - 14)
            float bodyT = topY + 173.0f, bodyB = bottomY - 14.0f;
            if (dipY >= bodyT && dipY <= bodyB && dipX >= innerL && dipX <= innerR) {
                float fT = bodyT + 8.0f, fB = bodyT + 34.0f;
                float fx0 = innerL + 8.0f;
                if (dipY >= fT && dipY <= fB) {
                    // Search Input Box (fx0 .. fx0 + 186)
                    if (dipX >= fx0 && dipX <= fx0 + 186.0f) {
                        if (!m_veilSearchQuery.empty() && dipX >= fx0 + 164.0f) {
                            m_veilSearchQuery.clear();
                            m_veilScrollOffset = 0;
                        }
                        SetVeilSearchFocus(true);
                        return;
                    }
                    if (m_veilSearchFocused) SetVeilSearchFocus(false);
                    if (dipX >= fx0 + 191.0f && dipX <= fx0 + 257.0f) {
                        m_veilFavOnly = false;
                        m_veilScrollOffset = 0;
                    } else if (dipX >= fx0 + 262.0f && dipX <= fx0 + 312.0f) {
                        m_veilFavOnly = !m_veilFavOnly;
                        m_veilScrollOffset = 0;
                    } else if (dipX >= fx0 + 317.0f && dipX <= fx0 + 447.0f) {
                        if (!m_veilSnap.subscriptions.empty()) {
                            m_veilSubFilterIdx++;
                            if (m_veilSubFilterIdx >= static_cast<int>(m_veilSnap.subscriptions.size())) {
                                m_veilSubFilterIdx = -1;
                            }
                            m_veilScrollOffset = 0;
                        }
                    } else if (dipX >= fx0 + 452.0f && dipX <= fx0 + 518.0f) {
                        // Toggle Sort by Ping (fastest first!)
                        m_veilSortByPing = !m_veilSortByPing;
                        m_veilScrollOffset = 0;
                    } else if (dipX >= fx0 + 523.0f && dipX <= innerR - 8.0f) {
                        if (m_veilSnap.pingBusy) {
                            EnqueueVeilCmd(L"/api/v1/ping", "{\"scope\":\"cancel\"}", true);
                        } else if (m_veilSubFilterIdx >= 0 && m_veilSubFilterIdx < static_cast<int>(m_veilSnap.subscriptions.size())) {
                            std::string body = "{\"scope\":\"subscription\",\"subscriptionId\":\"" +
                                               JsonEscapeUtf8(m_veilSnap.subscriptions[m_veilSubFilterIdx].id) + "\"}";
                            EnqueueVeilCmd(L"/api/v1/ping", body, true);
                        } else {
                            EnqueueVeilCmd(L"/api/v1/ping", "{\"scope\":\"all\"}", true);
                        }
                    }
                    return;
                }

                if (m_veilSearchFocused) SetVeilSearchFocus(false);

                // Ultra-Compact Single-Line Server Rows (12 visible rows, 26 px tall, stride 29 px)
                float listT = bodyT + 40.0f;
                float rowH = 26.0f, rowStride = 29.0f;
                float rowL = innerL + 8.0f, rowR = innerR - 11.0f;
                if (dipY >= listT && dipX >= rowL && dipX <= rowR) {
                    int relIdx = static_cast<int>((dipY - listT) / rowStride);
                    float inRowY = (dipY - listT) - static_cast<float>(relIdx) * rowStride;
                    auto filtered = GetFilteredVeilServers();
                    int realIdx = m_veilScrollOffset + relIdx;
                    if (relIdx >= 0 && relIdx < 12 && inRowY <= rowH && realIdx >= 0 && realIdx < static_cast<int>(filtered.size())) {
                        const VeilServerInfo* srv = filtered[realIdx];
                        std::string escId = JsonEscapeUtf8(srv->id);
                        if (dipX >= rowR - 25.0f) {
                            bool newFav = !srv->isFavorite;
                            std::string body = std::string("{\"serverId\":\"") + escId + "\",\"favorite\":" + (newFav ? "true" : "false") + "}";
                            EnqueueVeilCmd(L"/api/v1/favorite", body, true);
                            for (auto& s : m_veilSnap.servers) {
                                if (s.id == srv->id) { s.isFavorite = newFav; break; }
                            }
                        } else if (dipX >= rowR - 84.0f && dipX < rowR - 28.0f) {
                            std::string body = std::string("{\"scope\":\"server\",\"serverId\":\"") + escId + "\"}";
                            EnqueueVeilCmd(L"/api/v1/ping", body, true);
                            for (auto& s : m_veilSnap.servers) {
                                if (s.id == srv->id) { s.pingPending = true; s.pingFailed = false; break; }
                            }
                        } else {
                            std::string body = std::string("{\"serverId\":\"") + escId + "\",\"reconnectIfConnected\":true,\"promptAdmin\":true}";
                            EnqueueVeilCmd(L"/api/v1/server/select", body, true);
                        }
                    }
                }
                return;
            }
            if (m_veilSearchFocused) SetVeilSearchFocus(false);
        } else if (m_activeTab == ExpandedTab::Settings) {
            float padX = 18.0f;
            float innerL = leftX + padX;
            float innerR = rightX - padX;
            float innerW = innerR - innerL;

            // Sub-page Switcher Pill (top + 46 .. top + 72): [⚙ Основные] | [🎨 Вид и экран]
            if (dipY >= topY + 46.0f && dipY <= topY + 72.0f && dipX >= innerL && dipX <= innerR) {
                int nextPage = (dipX < (innerL + innerR) * 0.5f) ? 0 : 1;
                if (nextPage != m_settingsPage) {
                    m_settingsPage = nextPage;
                    m_idleSlotMenuIdx = -1;
                }
                return;
            }

            if (m_settingsPage == 1) {
                // ============================================================
                // Settings Page 1: Вид и экран (Monitor, Position, Fullscreen, Accent, Opacity/Scale, Tabs)
                // ============================================================
                // Row 1: Monitor & Position (top + 80 .. top + 154)
                if (dipY >= topY + 80.0f && dipY <= topY + 154.0f && dipX >= innerL && dipX <= innerR) {
                    if (dipY < topY + 112.0f && dipX >= innerR - 156.0f) {
                        int monCnt = 1;
                        GetTargetMonitor(&monCnt);
                        if (monCnt > 1) {
                            m_prefs.monitorIdx = (m_prefs.monitorIdx + 1) % monCnt;
                            SaveQuickPrefs(m_prefs);
                            UpdateWindowPositionAndDpi();
                        }
                        return;
                    }
                    if (dipY >= topY + 112.0f) {
                        float midX = (innerL + innerR) * 0.5f;
                        if (dipX < midX) {
                            float sL = midX - 96.0f, sR = midX - 8.0f;
                            if (dipX >= sL && dipX < sL + 26.0f) m_prefs.offsetXOverride = static_cast<int>(ClampF(static_cast<float>(m_prefs.offsetXOverride - 10), -600.0f, 600.0f));
                            else if (dipX > sR - 26.0f && dipX <= sR) m_prefs.offsetXOverride = static_cast<int>(ClampF(static_cast<float>(m_prefs.offsetXOverride + 10), -600.0f, 600.0f));
                            else m_prefs.offsetXOverride = 0;
                        } else {
                            float sL = innerR - 96.0f, sR = innerR - 8.0f;
                            if (dipX >= sL && dipX < sL + 26.0f) m_prefs.topMarginOverride = static_cast<int>(ClampF(static_cast<float>(GetEffectiveTopMargin() - 2), 0.0f, 80.0f));
                            else if (dipX > sR - 26.0f && dipX <= sR) m_prefs.topMarginOverride = static_cast<int>(ClampF(static_cast<float>(GetEffectiveTopMargin() + 2), 0.0f, 80.0f));
                            else m_prefs.topMarginOverride = -1;
                        }
                        SaveQuickPrefs(m_prefs);
                        UpdateWindowPositionAndDpi();
                    }
                    return;
                }

                // Row 2: Fullscreen Auto-Hide | Global Hotkey Alt+Space (top + 162 .. top + 220)
                if (dipY >= topY + 162.0f && dipY <= topY + 220.0f && dipX >= innerL && dipX <= innerR) {
                    if (dipX < (innerL + innerR) * 0.5f) {
                        m_prefs.hideInFullscreen = !m_prefs.hideInFullscreen;
                        SaveQuickPrefs(m_prefs);
                    } else {
                        m_prefs.enableGlobalHotkey = !m_prefs.enableGlobalHotkey;
                        SaveQuickPrefs(m_prefs);
                        UpdateGlobalHotkeyRegistration();
                    }
                    return;
                }

                // Row 3: Accent Color 5-Segment Selector (top + 228 .. top + 286)
                if (dipY >= topY + 228.0f && dipY <= topY + 286.0f && dipX >= innerL + 8.0f && dipX <= innerR - 8.0f) {
                    int seg = static_cast<int>(((dipX - (innerL + 8.0f)) / (innerW - 16.0f)) * 5.0f);
                    if (seg < 0) seg = 0; if (seg > 4) seg = 4;
                    m_prefs.accentOverride = seg;
                    m_palette = GetThemePalette(GetEffectiveAccentTheme());
                    SaveQuickPrefs(m_prefs);
                    return;
                }

                // Row 4: Glass Opacity & UI Scale Steppers (top + 294 .. top + 356)
                if (dipY >= topY + 294.0f && dipY <= topY + 356.0f && dipX >= innerL && dipX <= innerR) {
                    float cardGap = 8.0f;
                    float cardW = (innerW - cardGap) * 0.5f;
                    float lx1 = innerL + cardW;
                    float rx0 = lx1 + cardGap;
                    if (dipX <= lx1) {
                        float sL = innerL + 10.0f, sR = lx1 - 10.0f;
                        int cur = GetEffectiveGlassOpacity();
                        if (dipX < sL + (sR - sL) * 0.34f) m_prefs.glassOpacityOverride = static_cast<int>(ClampF(static_cast<float>(cur - 5), 70.0f, 100.0f));
                        else if (dipX > sR - (sR - sL) * 0.34f) m_prefs.glassOpacityOverride = static_cast<int>(ClampF(static_cast<float>(cur + 5), 70.0f, 100.0f));
                        else m_prefs.glassOpacityOverride = 0;
                        SaveQuickPrefs(m_prefs);
                    } else if (dipX >= rx0) {
                        float sL = rx0 + 10.0f, sR = innerR - 10.0f;
                        int cur = GetEffectiveScalePercent();
                        if (dipX < sL + (sR - sL) * 0.34f) m_prefs.scaleOverride = static_cast<int>(ClampF(static_cast<float>(cur - 5), 80.0f, 130.0f));
                        else if (dipX > sR - (sR - sL) * 0.34f) m_prefs.scaleOverride = static_cast<int>(ClampF(static_cast<float>(cur + 5), 80.0f, 130.0f));
                        else m_prefs.scaleOverride = 0;
                        SaveQuickPrefs(m_prefs);
                        UpdateWindowPositionAndDpi();
                    }
                    return;
                }

                // Row 5: Visible Tabs 7-Chip Toggle Bar (top + 364 .. top + 424)
                if (dipY >= topY + 364.0f && dipY <= topY + 424.0f && dipX >= innerL + 8.0f && dipX <= innerR - 8.0f) {
                    int idx = static_cast<int>(((dipX - (innerL + 8.0f)) / (innerW - 16.0f)) * 7.0f);
                    if (idx >= 0 && idx < 7) {
                        if (idx == 6 && !m_cfg.enableVeilIntegration) return;
                        uint32_t cur = m_prefs.visibleTabsMask & 0x7Fu;
                        if (cur == 0) cur = 0x7Fu;
                        uint32_t bit = (1u << idx);
                        if ((cur & bit) != 0) {
                            if ((cur & ~bit) != 0) m_prefs.visibleTabsMask = cur & ~bit;
                        } else {
                            m_prefs.visibleTabsMask = cur | bit;
                        }
                        if (!IsTabVisible(static_cast<int>(m_prevTabBeforeSettings))) {
                            m_prevTabBeforeSettings = GetFirstVisibleTab();
                        }
                        SaveQuickPrefs(m_prefs);
                    }
                    return;
                }
                return;
            }

            // ============================================================
            // Settings Page 0: Основные (shifted by +30 px for sub-page bar)
            // ============================================================
            float yOff = 30.0f;
            int slotCnt = static_cast<int>(ClampF(static_cast<float>(m_prefs.idleSlotCount), 1.0f, 6.0f));
            float row5ExtraH = (slotCnt > 3) ? 32.0f : 0.0f;
            if (m_idleSlotMenuIdx >= 0 && m_idleSlotMenuIdx < slotCnt) {
                float iSegL = innerL + 8.0f, iSegR = innerR - 8.0f;
                float iGap = 6.0f;
                int cols = (slotCnt < 3) ? slotCnt : 3;
                float iSegW = (iSegR - iSegL - iGap * static_cast<float>(cols - 1)) / static_cast<float>(cols);
                int col = m_idleSlotMenuIdx % 3;
                int row = m_idleSlotMenuIdx / 3;
                float mL = iSegL + static_cast<float>(col) * (iSegW + iGap);
                float mR = mL + std::max<float>(iSegW, 118.0f);
                if (mR > innerR - 4.0f) { mR = innerR - 4.0f; mL = mR - std::max<float>(iSegW, 118.0f); }
                float mB = topY + yOff + 365.0f + static_cast<float>(row) * 32.0f;
                float mT = mB - (10.0f * 21.0f + 8.0f);
                if (dipX >= mL && dipX <= mR && dipY >= mT && dipY <= mB) {
                    int opt = static_cast<int>((dipY - mT - 4.0f) / 21.0f);
                    if (opt >= 0 && opt <= 9) {
                        m_prefs.idleSlots[m_idleSlotMenuIdx] = opt;
                        SaveQuickPrefs(m_prefs);
                    }
                    m_idleSlotMenuIdx = -1;
                    return;
                }
                if (dipY < topY + yOff + 342.0f || dipY > topY + yOff + 404.0f + row5ExtraH) {
                    m_idleSlotMenuIdx = -1;
                    return;
                }
            }

            // Row 1: 4 Control Center toggle tiles (Theme | Click Outside | Always on Top | Default System)
            float row1Top = topY + yOff + 50.0f, row1Bot = topY + yOff + 114.0f;
            if (dipY >= row1Top && dipY <= row1Bot && dipX >= innerL && dipX <= innerR) {
                float tileGap = 7.0f;
                float tileW = (innerW - tileGap * 3.0f) / 4.0f;
                int tileIdx = static_cast<int>((dipX - innerL) / (tileW + tileGap));
                if (tileIdx == 0) {
                    m_prefs.lightTheme = !m_prefs.lightTheme;
                    SaveQuickPrefs(m_prefs);
                } else if (tileIdx == 1) {
                    m_prefs.closeOnOutsideClick = !m_prefs.closeOnOutsideClick;
                    SaveQuickPrefs(m_prefs);
                } else if (tileIdx == 2) {
                    m_prefs.alwaysOnTop = !m_prefs.alwaysOnTop;
                    SaveQuickPrefs(m_prefs);
                    if (m_prefs.alwaysOnTop && m_hwnd) {
                        SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
                    }
                } else if (tileIdx == 3) {
                    m_prefs.defaultToSystemTab = !m_prefs.defaultToSystemTab;
                    SaveQuickPrefs(m_prefs);
                }
                return;
            }

            // Row 2: Left = Scroll steppers (- / +) | Right = Weather Provider 3-segment control
            float row2Top = topY + yOff + 122.0f, row2Bot = topY + yOff + 194.0f;
            float cardGap = 8.0f;
            float cardW = (innerW - cardGap) * 0.5f;
            float lx0 = innerL, lx1 = lx0 + cardW;
            float rx0 = lx1 + cardGap, rx1 = innerR;
            if (dipY >= row2Top && dipY <= row2Bot) {
                if (dipX >= lx0 && dipX <= lx1) {
                    bool isVolRow = (dipY < row2Top + 45.5f);
                    float stepL = lx1 - 84.0f;
                    float stepR = lx1 - 8.0f;
                    int deltaStep = 0;
                    if (dipX >= stepL && dipX < stepL + 26.0f) deltaStep = -1;
                    else if (dipX > stepR - 26.0f && dipX <= stepR) deltaStep = +1;
                    else if (dipX >= lx0) {
                        static constexpr int kSteps[] = { 1, 2, 4, 5, 8, 10, 15, 20 };
                        int cur = isVolRow ? GetEffectiveVolumeStep() : GetEffectiveBrightnessStep();
                        int nextV = kSteps[0];
                        for (int v : kSteps) { if (v > cur) { nextV = v; break; } }
                        if (isVolRow) m_prefs.volumeStepOverride = nextV;
                        else m_prefs.brightnessStepOverride = nextV;
                        SaveQuickPrefs(m_prefs);
                        return;
                    }
                    if (deltaStep != 0) {
                        if (isVolRow) {
                            m_prefs.volumeStepOverride = static_cast<int>(ClampF(static_cast<float>(GetEffectiveVolumeStep() + deltaStep), 1.0f, 25.0f));
                        } else {
                            m_prefs.brightnessStepOverride = static_cast<int>(ClampF(static_cast<float>(GetEffectiveBrightnessStep() + deltaStep), 1.0f, 25.0f));
                        }
                        SaveQuickPrefs(m_prefs);
                    }
                    return;
                }
                if (dipX >= rx0 && dipX <= rx1) {
                    float segL = rx0 + 8.0f, segR = rx1 - 8.0f;
                    if (dipX >= segL && dipX <= segR) {
                        int seg = static_cast<int>(((dipX - segL) / (segR - segL)) * 3.0f);
                        if (seg < 0) seg = 0; if (seg > 2) seg = 2;
                        m_prefs.weatherProviderOverride = seg;
                        SaveQuickPrefs(m_prefs);
                        g_weatherProviderOverride.store(seg);
                        WakeWeatherThread();
                    }
                    return;
                }
            }

            // Row 3: 4-segment Spring Physics selector
            float row3Top = topY + yOff + 202.0f, row3Bot = topY + yOff + 264.0f;
            if (dipY >= row3Top && dipY <= row3Bot) {
                float segL = innerL + 8.0f, segR = innerR - 8.0f;
                if (dipX >= segL && dipX <= segR) {
                    int seg = static_cast<int>(((dipX - segL) / (segR - segL)) * 4.0f);
                    if (seg < 0) seg = 0; if (seg > 3) seg = 3;
                    m_prefs.presetOverride = seg;
                    ConfigureSpringsForPreset(static_cast<AnimPreset>(seg));
                    SaveQuickPrefs(m_prefs);
                    m_springY.velocity += 28.0f;
                }
                return;
            }

            // Row 4: 4-segment Tab Transition Animation selector
            float row4Top = topY + yOff + 272.0f, row4Bot = topY + yOff + 334.0f;
            if (dipY >= row4Top && dipY <= row4Bot) {
                float segL = innerL + 8.0f, segR = innerR - 8.0f;
                if (dipX >= segL && dipX <= segR) {
                    int seg = static_cast<int>(((dipX - segL) / (segR - segL)) * 4.0f);
                    if (seg < 0) seg = 0; if (seg > 3) seg = 3;
                    m_prefs.tabAnimStyle = seg;
                    SaveQuickPrefs(m_prefs);
                }
                return;
            }

            // Row 5: Idle Pill 1..6 Slot Configurator (stepper [- N +] in header + dropdown triggers)
            float row5Top = topY + yOff + 342.0f, row5Bot = topY + yOff + 404.0f + row5ExtraH;
            if (dipY >= row5Top && dipY <= row5Bot) {
                if (dipY < row5Top + 24.0f && dipX >= innerR - 92.0f && dipX <= innerR - 8.0f) {
                    if (dipX < innerR - 64.0f) {
                        if (m_prefs.idleSlotCount > 1) --m_prefs.idleSlotCount;
                    } else if (dipX > innerR - 34.0f) {
                        if (m_prefs.idleSlotCount < 6) ++m_prefs.idleSlotCount;
                    }
                    if (m_idleSlotMenuIdx >= m_prefs.idleSlotCount) m_idleSlotMenuIdx = -1;
                    SaveQuickPrefs(m_prefs);
                    return;
                }
                float segL = innerL + 8.0f, segR = innerR - 8.0f;
                float iGap = 6.0f;
                int cols = (slotCnt < 3) ? slotCnt : 3;
                float segW = (segR - segL - iGap * static_cast<float>(cols - 1)) / static_cast<float>(cols);
                if (dipY >= row5Top + 24.0f && dipX >= segL && dipX <= segR) {
                    int row = (dipY >= row5Top + 56.0f && slotCnt > 3) ? 1 : 0;
                    int col = static_cast<int>((dipX - segL) / (segW + iGap));
                    if (col >= 0 && col < cols) {
                        int slotIdx = row * 3 + col;
                        if (slotIdx >= 0 && slotIdx < slotCnt) {
                            m_idleSlotMenuIdx = (m_idleSlotMenuIdx == slotIdx) ? -1 : slotIdx;
                        }
                    }
                }
                return;
            }

            // Row 6: Notification Toast Duration (2s | 4s | 6s | 10s | 15s) + [Скрывать Windows] toggle
            float row6Top = topY + yOff + 412.0f + row5ExtraH, row6Bot = topY + yOff + 474.0f + row5ExtraH;
            if (dipY >= row6Top && dipY <= row6Bot) {
                if (dipY < row6Top + 24.0f && dipX >= innerR - 148.0f && dipX <= innerR - 8.0f) {
                    m_prefs.hideWinToastsOverride = GetEffectiveHideWinToasts() ? 0 : 1;
                    g_hideWinToasts.store(GetEffectiveHideWinToasts());
                    SaveQuickPrefs(m_prefs);
                    return;
                }
                float segL = innerL + 8.0f, segR = innerR - 8.0f;
                if (dipY >= row6Top + 24.0f && dipX >= segL && dipX <= segR) {
                    static constexpr int kDurOpts[5] = { 2, 4, 6, 10, 15 };
                    int seg = static_cast<int>(((dipX - segL) / (segR - segL)) * 5.0f);
                    if (seg < 0) seg = 0; if (seg > 4) seg = 4;
                    m_prefs.notifDurationSec = kDurOpts[seg];
                    SaveQuickPrefs(m_prefs);
                }
                return;
            }
        }
        return;
    }

    // 5. Clicking Idle opens Expanded (defaulting to Media if playing, else last tab)
    if (m_state == IslandState::Idle) {
        {
            std::lock_guard<std::mutex> lk(g_sysMutex);
            m_brightnessSupported = g_sys.brightnessSupported;
            if (m_brightnessSupported) m_brightness = g_sys.brightnessLevel;
            m_connectedBt = g_sys.connectedBtDevices;
            m_layoutCode = g_sys.layoutCode;
        }
        if (m_prefs.defaultToSystemTab && IsTabVisible(static_cast<int>(ExpandedTab::System))) {
            m_activeTab = ExpandedTab::System;
            m_prevTab = ExpandedTab::System;
            m_springTabAnim.Snap(1.0f);
        } else if (m_mediaSnap.hasSession && m_mediaSnap.isPlaying && m_activeTab == ExpandedTab::Settings && IsTabVisible(static_cast<int>(ExpandedTab::Media))) {
            m_activeTab = ExpandedTab::Media;
        } else if (m_activeTab != ExpandedTab::Settings && !IsTabVisible(static_cast<int>(m_activeTab))) {
            m_activeTab = GetFirstVisibleTab();
        }
        SetState(IslandState::Expanded, 0.0f, true);
    } else {
        SetState(IslandState::Idle, 0.0f, true);
    }
}

void DynamicIslandApp::HandleRightClick() {
    if (m_state == IslandState::Expanded) {
        if (m_activeTab == ExpandedTab::System && m_timerRemSec > 0.0f) {
            m_timerRunning = false;
            m_timerRemSec = 0.0f;
            return;
        }
        SetState(IslandState::Idle, 0.0f, true);
        return;
    }

    // In collapsed/Idle state: RMB toggles Volume HUD only (no cycling through old toasts)
    if (m_state == IslandState::Idle) {
        SetState(IslandState::VolumeHud, 2.8f, true);
    } else {
        SetState(IslandState::Idle, 0.0f, true);
    }
}

void DynamicIslandApp::HandleMouseWheel(int delta, bool ctrlHeld, bool shiftHeld) {
    int notches = delta / WHEEL_DELTA;
    if (notches == 0) notches = (delta > 0) ? 1 : -1;

    // Fine-tune scroll step (+/- 1%) right on the Scroll Step card of ⚙ Settings (Page 0)
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Settings &&
        m_settingsPage == 0 && HitTestMainPill(m_rawMouseDipX, m_rawMouseDipY)) {
        float row2Top = m_pillRect.top + 152.0f, row2Bot = m_pillRect.top + 224.0f;
        float midX = (m_pillRect.left + m_pillRect.right) * 0.5f;
        if (m_rawMouseDipY >= row2Top && m_rawMouseDipY <= row2Bot && m_rawMouseDipX < midX) {
            if (m_rawMouseDipY < row2Top + 45.5f) {
                int nv = static_cast<int>(ClampF(static_cast<float>(GetEffectiveVolumeStep() + notches), 1.0f, 25.0f));
                m_prefs.volumeStepOverride = nv;
            } else {
                int nb = static_cast<int>(ClampF(static_cast<float>(GetEffectiveBrightnessStep() + notches), 1.0f, 25.0f));
                m_prefs.brightnessStepOverride = nb;
            }
            SaveQuickPrefs(m_prefs);
            return;
        }
    }

    // Fine-tune Position / Opacity / Scale with wheel on ⚙ Settings (Page 1: Вид и экран)
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Settings &&
        m_settingsPage == 1 && HitTestMainPill(m_rawMouseDipX, m_rawMouseDipY)) {
        float midX = (m_pillRect.left + m_pillRect.right) * 0.5f;
        // Row 1 (Monitor & Position): Offset X (left) | Top Margin (right)
        if (m_rawMouseDipY >= m_pillRect.top + 112.0f && m_rawMouseDipY <= m_pillRect.top + 148.0f) {
            if (m_rawMouseDipX < midX) {
                m_prefs.offsetXOverride = static_cast<int>(ClampF(static_cast<float>(m_prefs.offsetXOverride + notches * 10), -600.0f, 600.0f));
            } else {
                m_prefs.topMarginOverride = static_cast<int>(ClampF(static_cast<float>(GetEffectiveTopMargin() + notches * 2), 0.0f, 80.0f));
            }
            SaveQuickPrefs(m_prefs);
            UpdateWindowPositionAndDpi();
            return;
        }
        // Row 4 (Opacity & Scale): Opacity (left) | Scale (right)
        if (m_rawMouseDipY >= m_pillRect.top + 292.0f && m_rawMouseDipY <= m_pillRect.top + 354.0f) {
            if (m_rawMouseDipX < midX) {
                m_prefs.glassOpacityOverride = static_cast<int>(ClampF(static_cast<float>(GetEffectiveGlassOpacity() + notches * 5), 70.0f, 100.0f));
                SaveQuickPrefs(m_prefs);
            } else {
                m_prefs.scaleOverride = static_cast<int>(ClampF(static_cast<float>(GetEffectiveScalePercent() + notches * 5), 80.0f, 130.0f));
                SaveQuickPrefs(m_prefs);
                UpdateWindowPositionAndDpi();
            }
            return;
        }
    }

    // Collapsed/Idle Gesture: Ctrl + Wheel switches tracks (Next / Prev)
    if (m_state != IslandState::Expanded && ctrlHeld && m_mediaSnap.hasSession) {
        g_pendingMediaCmd.store(notches > 0 ? MCMD_NEXT : MCMD_PREV);
        WakeMediaThread();
        m_springW.velocity += (notches > 0 ? 110.0f : -110.0f);
        return;
    }

    // Extended Timer Popup wheel control (H | M | S columns)
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::System && m_timerPopupOpen) {
        float cx = (m_pillRect.left + m_pillRect.right) * 0.5f;
        float cy = (m_pillRect.top + 44.0f + m_pillRect.bottom - 4.0f) * 0.5f;
        float popW = 432.0f, popH = 232.0f;
        float pL = cx - popW * 0.5f, pR = cx + popW * 0.5f;
        float pT = cy - popH * 0.5f;
        if (m_rawMouseDipY >= pT + 38.0f && m_rawMouseDipY <= pT + 136.0f &&
            m_rawMouseDipX >= pL + 20.0f && m_rawMouseDipX <= pR - 20.0f) {
            float colW = (popW - 44.0f - 20.0f) / 3.0f;
            int col = static_cast<int>((m_rawMouseDipX - (pL + 22.0f)) / (colW + 10.0f));
            if (col == 0) m_timerSetH = (m_timerSetH + notches + 24) % 24;
            else if (col == 1) m_timerSetM = (m_timerSetM + notches + 60) % 60;
            else if (col == 2) m_timerSetS = (m_timerSetS + notches + 60) % 60;
            return;
        }
    }

    // Calendar Popup wheel control (Event Hour / Minute)
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::System && m_calPopupOpen) {
        float cx = (m_pillRect.left + m_pillRect.right) * 0.5f;
        float cy = (m_pillRect.top + 44.0f + m_pillRect.bottom - 4.0f) * 0.5f;
        float popW = 616.0f, popH = 380.0f;
        float pL = cx - popW * 0.5f, pR = cx + popW * 0.5f;
        float pT = cy - popH * 0.5f;
        float rL = pL + 334.0f, rR = pR - 14.0f;
        if (m_rawMouseDipY >= pT + 248.0f && m_rawMouseDipY <= pT + 286.0f && m_rawMouseDipX >= rL && m_rawMouseDipX <= rR) {
            if (m_rawMouseDipX < (rL + rR) * 0.5f) m_calEvHour = (m_calEvHour + notches + 24) % 24;
            else m_calEvMin = (m_calEvMin + notches + 60) % 60;
            return;
        }
    }

    // Timer preset wheel control when hovering the Timer tile in System tab!
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::System && !m_timerPopupOpen && !m_calPopupOpen && m_timerRemSec <= 0.5f) {
        float ccTop = m_pillRect.top + 136.0f, ccBot = m_pillRect.top + 194.0f;
        float innerL = m_pillRect.left + 18.0f, innerR = m_pillRect.right - 18.0f;
        float tGap = 8.0f;
        float tW = (innerR - innerL - tGap * 3.0f) / 4.0f;
        float tL = innerL + (tW + tGap) * 2.0f;
        float tR = tL + tW;
        if (m_rawMouseDipY >= ccTop && m_rawMouseDipY <= ccBot && m_rawMouseDipX >= tL && m_rawMouseDipX <= tR) {
            int totalMin = m_timerSetH * 60 + m_timerSetM + (notches > 0 ? 1 : -1);
            if (totalMin < 1) totalMin = 1;
            if (totalMin > 23 * 60 + 59) totalMin = 23 * 60 + 59;
            m_timerSetH = totalMin / 60;
            m_timerSetM = totalMin % 60;
            m_timerSetS = 0;
            return;
        }
    }

    // Per-App Mixer wheel control when hovering an app row on the Audio tab!
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Audio &&
        m_hoveredMixerIdx >= 0 && m_hoveredMixerIdx < static_cast<int>(m_appSessions.size())) {
        float step = static_cast<float>(notches * GetEffectiveVolumeStep()) / 100.0f;
        SetAppSessionVolume(m_hoveredMixerIdx, m_appSessions[m_hoveredMixerIdx].volume + step);
        return;
    }

    // Veil VPN Server List wheel scrolling!
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Veil && m_veilSnap.running &&
        HitTestMainPill(m_rawMouseDipX, m_rawMouseDipY)) {
        float bodyT = m_pillRect.top + 173.0f;
        if (m_rawMouseDipY >= bodyT) {
            auto filtered = GetFilteredVeilServers();
            int maxScroll = std::max<int>(0, static_cast<int>(filtered.size()) - 12);
            m_veilScrollOffset -= notches * 3;
            if (m_veilScrollOffset < 0) m_veilScrollOffset = 0;
            if (m_veilScrollOffset > maxScroll) m_veilScrollOffset = maxScroll;
            return;
        }
    }

    bool targetBrightness = false;
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::System) {
        if (m_hoveredSlider == 2) targetBrightness = true;
        else if (m_hoveredSlider == 1) targetBrightness = false;
        else targetBrightness = shiftHeld || ctrlHeld;
    } else if (m_state == IslandState::BrightnessHud) {
        targetBrightness = true;
    } else {
        targetBrightness = shiftHeld;
    }

    if (targetBrightness && m_cfg.enableBrightnessHud) {
        float step = static_cast<float>(notches * GetEffectiveBrightnessStep()) / 100.0f;
        float next = m_brightness + step;
        if (next > 1.0f) {
            m_brightness = 1.0f;
            m_springHudStretch.velocity += 22.0f;
            if (m_state != IslandState::Expanded) m_springW.velocity += 130.0f;
        } else if (next < 0.0f) {
            m_brightness = 0.0f;
            m_springHudStretch.velocity -= 22.0f;
            if (m_state != IslandState::Expanded) m_springW.velocity -= 105.0f;
        } else {
            m_brightness = next;
        }
        if (m_brightnessSupported) { g_pendingBrightnessSet.store(static_cast<int>(roundf(m_brightness * 100.0f))); WakeSysThread(); }
        if (m_state == IslandState::Expanded) {
            m_sideHudIsBrightness = true;
            m_sideHudTimer = 1.9f;
        } else {
            SetState(IslandState::BrightnessHud, 2.3f, false);
        }
        return;
    }

    if (m_cfg.enableVolumeHud) {
        float step = static_cast<float>(notches * GetEffectiveVolumeStep()) / 100.0f;
        float next = m_volume + step;
        if (next > 1.0f) {
            next = 1.0f;
            m_springHudStretch.velocity += 22.0f;
            if (m_state != IslandState::Expanded) m_springW.velocity += 130.0f;
        } else if (next < 0.0f) {
            next = 0.0f;
            m_springHudStretch.velocity -= 22.0f;
            if (m_state != IslandState::Expanded) m_springW.velocity -= 105.0f;
        }
        SetSystemVolume(next);
        if (m_state == IslandState::Expanded) {
            m_sideHudIsBrightness = false;
            m_sideHudTimer = 1.9f;
        } else {
            SetState(IslandState::VolumeHud, 2.3f, false);
        }
    }
}

bool DynamicIslandApp::CheckFullscreenActive() const {
    // When "Always on Top" is OFF (Auto-Hide mode), ALWAYS tuck into the top-center lip (even on Desktop!)
    if (!m_prefs.alwaysOnTop) return true;
    if (!m_prefs.hideInFullscreen) return false;
    HWND fg = GetForegroundWindow();
    if (!fg || fg == m_hwnd) return false;
    wchar_t cls[64] = {};
    if (GetClassNameW(fg, cls, 64) > 0) {
        if (wcscmp(cls, L"Progman") == 0 || wcscmp(cls, L"WorkerW") == 0 ||
            wcscmp(cls, L"Shell_TrayWnd") == 0 || wcscmp(cls, L"Shell_SecondaryTrayWnd") == 0) return false;
    }
    RECT r = {};
    if (!GetWindowRect(fg, &r)) return false;
    HMONITOR hMon = GetTargetMonitor();
    MONITORINFO mi = {}; mi.cbSize = sizeof(mi);
    if (!GetMonitorInfoW(hMon, &mi)) return false;
    return (r.left <= mi.rcMonitor.left + 1 && r.top <= mi.rcMonitor.top + 1 &&
            r.right >= mi.rcMonitor.right - 1 && r.bottom >= mi.rcMonitor.bottom - 1);
}

// ============================================================================
// Physics Update
// ============================================================================
void DynamicIslandApp::UpdatePhysics(float dt) {
    m_elapsedTime += dt;

    if (m_weatherCityPickerOpen && m_citySearchDebounce > 0.0f) {
        m_citySearchDebounce -= dt;
        if (m_citySearchDebounce <= 0.0f) {
            TriggerCitySearchNow();
        }
    }
    if (m_shelfTranslateOpen && m_trDebounce > 0.0f) {
        m_trDebounce -= dt;
        if (m_trDebounce <= 0.0f) {
            TriggerTranslateNow();
        }
    }
    if (m_trCopiedTimer > 0.0f) {
        m_trCopiedTimer -= dt;
        if (m_trCopiedTimer < 0.0f) m_trCopiedTimer = 0.0f;
    }

    // Active Color Picker OR Outside-click-to-close check
    if (m_colorPickerActive) {
        UpdateColorPicker();
    } else {
        CheckOutsideClickToClose();
    }

    // Sync lightweight live telemetry mirrors
    {
        std::lock_guard<std::mutex> lk(g_spectrumMutex);
        for (int i = 0; i < 8; ++i) m_bands[i] = g_audioBands[i];
        m_realAudioActive = g_audioActive;
    }
    {
        std::lock_guard<std::mutex> lk(g_sysMutex);
        m_cpuUsage = g_sys.cpuUsage;
        m_ramUsage = g_sys.ramUsage;
        m_ramUsedGb = g_sys.ramUsedGb;
        m_ramTotalGb = g_sys.ramTotalGb;
        m_gpuValid = g_sys.gpuValid;
        m_gpuName = g_sys.gpuName;
        m_gpuUsage = g_sys.gpuUsage;
        m_gpuTempC = g_sys.gpuTempC;
        m_gpuVramUsedGb = g_sys.gpuVramUsedGb;
        m_gpuVramTotalGb = g_sys.gpuVramTotalGb;
        m_gpuPowerW = g_sys.gpuPowerW;
        m_disks = g_sys.disks;
        m_netDownBps = g_sys.netDownBps;
        m_netUpBps = g_sys.netUpBps;
        m_dlActive = g_sys.dlActive;
        m_dlFileName = g_sys.dlFileName;
        m_dlBytes = g_sys.dlBytes;
        m_dlSpeedBps = g_sys.dlSpeedBps;
    }

    // Record telemetry history sparklines (every 0.5s, 40 points) for Monitor tab
    m_histSampleTimer += dt;
    if (m_histSampleTimer >= 0.5f) {
        m_histSampleTimer = 0.0f;
        auto pushHist = [](std::deque<float>& q, float v) {
            q.push_back(v);
            while (q.size() > 40) q.pop_front();
        };
        pushHist(m_histCpu, m_cpuUsage);
        pushHist(m_histRam, m_ramUsage);
        pushHist(m_histGpu, m_gpuUsage);
        pushHist(m_histNetDown, static_cast<float>(m_netDownBps / (1024.0 * 1024.0)));
        pushHist(m_histNetUp,   static_cast<float>(m_netUpBps   / (1024.0 * 1024.0)));
    }

    // Timer countdown
    if (m_timerRunning && m_timerRemSec > 0.0f) {
        m_timerRemSec -= dt;
        if (m_timerRemSec <= 0.0f) {
            m_timerRemSec = 0.0f;
            m_timerRunning = false;
            m_shimmerPhase = 0.0f;
            PlaySoftAlertSound();
            SetState(IslandState::TimerDoneToast, 5.5f, true);
        }
    }

    // Check scheduled Calendar events every 2 seconds
    m_calCheckTimer += dt;
    if (m_calCheckTimer >= 2.0f) {
        m_calCheckTimer = 0.0f;
        CheckCalendarEvents();
    }

    // Refresh per-app audio mixer & playback devices periodically while Audio tab is open
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Audio && m_draggingSlider < 10) {
        m_mixerRefreshTimer += dt;
        if (m_mixerRefreshTimer >= 0.85f) {
            m_mixerRefreshTimer = 0.0f;
            RefreshAudioMixerAndDevices();
        }
    } else {
        m_mixerRefreshTimer = 0.0f;
    }

    if (m_copiedShotTimer > 0.0f) {
        m_copiedShotTimer -= dt;
        if (m_copiedShotTimer <= 0.0f) {
            m_copiedShotTimer = 0.0f;
            m_copiedShotIdx = -1;
        }
    }
    if (m_sysConfirmTimer > 0.0f) {
        m_sysConfirmTimer -= dt;
        if (m_sysConfirmTimer <= 0.0f || m_state != IslandState::Expanded || m_activeTab != ExpandedTab::System) {
            m_sysConfirmTimer = 0.0f;
            m_sysConfirmAction = 0;
        }
    }

    // Fullscreen / Auto-Hide check & Top-Center Edge Peek reveal
    m_fullscreenCheckTimer += dt;
    if (m_fullscreenCheckTimer >= 0.25f) {
        m_fullscreenCheckTimer = 0.0f;
        bool wasHidden = m_isFullscreenHidden;
        m_isFullscreenHidden = CheckFullscreenActive();
        if (wasHidden && !m_isFullscreenHidden && m_hwnd && m_prefs.alwaysOnTop) {
            SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                         SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
        }
    }

    // Top-center edge hover trigger when island is auto-hidden (!alwaysOnTop or fullscreen)
    if (m_isFullscreenHidden) {
        POINT pt = {};
        if (GetCursorPos(&pt)) {
            HMONITOR hMon = GetTargetMonitor();
            MONITORINFO mi = {}; mi.cbSize = sizeof(mi);
            if (GetMonitorInfoW(hMon, &mi)) {
                int monW = mi.rcMonitor.right - mi.rcMonitor.left;
                int centerX = mi.rcMonitor.left + monW / 2 + static_cast<int>(GetEffectiveOffsetX() * m_dpiScale);
                int halfZoneW = static_cast<int>(140.0f * m_dpiScale); // 280 DIP wide centered trigger zone
                int topEdgeY = mi.rcMonitor.top + static_cast<int>(10.0f * m_dpiScale); // Covers top edge + 7px peeking lip
                bool inTopCenterTrigger = (pt.x >= centerX - halfZoneW && pt.x <= centerX + halfZoneW &&
                                           pt.y >= mi.rcMonitor.top && pt.y <= topEdgeY);
                bool inTopCenterGrace   = (pt.x >= centerX - halfZoneW - 40 && pt.x <= centerX + halfZoneW + 40 &&
                                           pt.y >= mi.rcMonitor.top && pt.y <= mi.rcMonitor.top + static_cast<int>(54.0f * m_totalScale));

                if (inTopCenterTrigger || m_isHovered) {
                    if (!m_topEdgePeekActive && m_hwnd) {
                        SetWindowPos(m_hwnd, HWND_TOPMOST, 0, 0, 0, 0,
                                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
                    }
                    m_topEdgePeekActive = true;
                    m_topEdgePeekHoldTimer = 0.55f;
                } else if (m_topEdgePeekActive) {
                    if (m_state != IslandState::Idle || m_isHovered || inTopCenterGrace) {
                        m_topEdgePeekHoldTimer = 0.35f;
                    } else {
                        m_topEdgePeekHoldTimer -= dt;
                        if (m_topEdgePeekHoldTimer <= 0.0f) {
                            m_topEdgePeekActive = false;
                            m_topEdgePeekHoldTimer = 0.0f;
                        }
                    }
                }
            }
        }
    } else {
        m_topEdgePeekActive = false;
        m_topEdgePeekHoldTimer = 0.0f;
    }

    // Auto-return for transient HUDs
    if (m_state != IslandState::Idle && m_state != IslandState::Expanded &&
        m_autoReturnTimer > 0.0f && !m_isHovered) {
        m_autoReturnTimer -= dt;
        if (m_autoReturnTimer <= 0.0f) SetState(IslandState::Idle, 0.0f, true);
    }

    if (m_shimmerPhase < 1.35f) m_shimmerPhase += dt * 1.15f;

    bool showCompactMedia = (m_cfg.enableMedia && m_mediaSnap.hasSession && m_mediaSnap.isPlaying);
    bool showSatPrivacy = (m_state == IslandState::Idle && m_cfg.enablePrivacyIndicators && (m_micActive || m_camActive));
    bool showSatTimer = (m_state == IslandState::Idle && !showSatPrivacy && m_timerRemSec > 0.0f);
    bool showSatDl = (m_state == IslandState::Idle && !showSatPrivacy && !showSatTimer && m_dlActive);
    bool showSat = showSatPrivacy || showSatTimer || showSatDl;

    float targetW = 176.0f, targetH = 34.0f, targetR = 17.0f, targetY = 0.0f, targetAura = 0.08f;
    D2D1_COLOR_F tAccA = m_palette.primary, tAccB = m_palette.secondary;

    switch (m_state) {
        case IslandState::Idle:
            if (showCompactMedia) {
                targetW = 248.0f; targetH = 36.0f; targetR = 18.0f; targetY = 1.0f; targetAura = 0.32f;
                if (!m_mediaSnap.artPixels.empty()) { tAccA = m_mediaSnap.artColorA; tAccB = m_mediaSnap.artColorB; }
            } else {
                int slotCnt = static_cast<int>(ClampF(static_cast<float>(m_prefs.idleSlotCount), 1.0f, 6.0f));
                float totalUnits = 0.0f;
                int activeSlots = 0;
                for (int i = 0; i < slotCnt; ++i) {
                    int t = m_prefs.idleSlots[i];
                    std::wstring st = FormatIdleSlot(t);
                    if (!st.empty()) {
                        float u = (t == 1) ? 1.42f : ((t == 9) ? ClampF(static_cast<float>(st.size()) * 0.125f, 1.45f, 2.75f) : ((t == 3 || t == 4 || t == 5 || t == 6) ? 1.15f : 0.92f));
                        totalUnits += u;
                        ++activeSlots;
                    }
                }
                targetW = (activeSlots == 0) ? 112.0f : ClampF(32.0f + totalUnits * 68.0f, 118.0f, 580.0f);
                targetH = 34.0f; targetR = 17.0f; targetY = 0.0f; targetAura = 0.06f;
            }
            break;
        case IslandState::VolumeHud:
            targetW = 272.0f; targetH = 46.0f; targetR = 23.0f; targetY = 3.0f; targetAura = 0.42f;
            if (m_volumeMuted) { tAccA = MakeColor(1.0f, 0.36f, 0.42f); tAccB = MakeColor(0.86f, 0.22f, 0.36f); }
            break;
        case IslandState::BrightnessHud:
            targetW = 272.0f; targetH = 46.0f; targetR = 23.0f; targetY = 3.0f; targetAura = 0.48f;
            tAccA = MakeColor(1.0f, 0.78f, 0.22f); tAccB = MakeColor(1.0f, 0.52f, 0.14f);
            break;
        case IslandState::KeyboardLayout:
            targetW = 186.0f; targetH = 42.0f; targetR = 21.0f; targetY = 2.0f; targetAura = 0.34f;
            break;
        case IslandState::LockKey:
            targetW = 224.0f; targetH = 44.0f; targetR = 22.0f; targetY = 2.0f; targetAura = m_lockOn ? 0.44f : 0.20f;
            if (m_lockOn) { tAccA = MakeColor(0.18f, 0.88f, 0.56f); tAccB = MakeColor(0.10f, 0.72f, 0.76f); }
            break;
        case IslandState::PrivacyToast:
            targetW = 290.0f; targetH = 54.0f; targetR = 27.0f; targetY = 4.0f; targetAura = 0.50f;
            tAccA = (m_privacyIsMicMuteToast && m_micMuted) ? MakeColor(1.0f, 0.34f, 0.38f) : MakeColor(1.0f, 0.58f, 0.16f);
            tAccB = MakeColor(0.96f, 0.38f, 0.18f);
            break;
        case IslandState::BluetoothToast:
            targetW = 326.0f; targetH = 58.0f; targetR = 29.0f; targetY = 4.0f; targetAura = m_btConnected ? 0.56f : 0.22f;
            tAccA = MakeColor(0.24f, 0.58f, 1.0f); tAccB = MakeColor(0.18f, 0.80f, 1.0f);
            break;
        case IslandState::UsbToast:
            targetW = m_usbInserted ? 436.0f : 300.0f;
            targetH = m_usbInserted ? 60.0f : 54.0f;
            targetR = targetH * 0.5f;
            targetY = 4.0f;
            targetAura = m_usbInserted ? 0.50f : 0.22f;
            tAccA = MakeColor(0.16f, 0.88f, 0.64f);
            tAccB = MakeColor(0.12f, 0.70f, 0.92f);
            break;
        case IslandState::BatteryToast:
            targetW = 340.0f; targetH = 58.0f; targetR = 29.0f; targetY = 4.0f; targetAura = 0.52f;
            tAccA = m_isCharging ? MakeColor(0.18f, 0.92f, 0.50f) : (m_batteryPercent <= 15 ? MakeColor(0.98f, 0.28f, 0.36f) : MakeColor(1.0f, 0.74f, 0.24f));
            tAccB = m_isCharging ? MakeColor(0.10f, 0.76f, 0.66f) : MakeColor(0.96f, 0.46f, 0.16f);
            break;
        case IslandState::TimerDoneToast:
            targetW = 290.0f; targetH = 54.0f; targetR = 27.0f; targetY = 4.0f; targetAura = 0.58f;
            tAccA = MakeColor(0.22f, 0.92f, 0.56f); tAccB = MakeColor(0.14f, 0.78f, 0.96f);
            break;
        case IslandState::CalendarEventToast:
            targetW = 416.0f; targetH = 62.0f; targetR = 28.0f; targetY = 4.0f; targetAura = 0.62f;
            tAccA = MakeColor(1.00f, 0.74f, 0.22f); tAccB = MakeColor(0.98f, 0.44f, 0.26f);
            break;
        case IslandState::ClipboardToast:
            targetW = 276.0f; targetH = 48.0f; targetR = 24.0f; targetY = 3.0f; targetAura = 0.42f;
            tAccA = MakeColor(0.24f, 0.86f, 0.64f); tAccB = MakeColor(0.22f, 0.68f, 1.0f);
            break;
        case IslandState::DownloadToast:
            targetW = 448.0f; targetH = 62.0f; targetR = 30.0f; targetY = 4.0f; targetAura = 0.54f;
            tAccA = MakeColor(0.18f, 0.90f, 0.56f); tAccB = MakeColor(0.16f, 0.72f, 1.0f);
            break;
        case IslandState::NotificationToast:
            targetW = 432.0f; targetH = 66.0f; targetR = 28.0f; targetY = 5.0f; targetAura = 0.52f;
            tAccA = m_palette.primary; tAccB = m_palette.secondary;
            break;
        case IslandState::ScreenshotToast:
            targetW = 452.0f; targetH = 62.0f; targetR = 26.0f; targetY = 4.0f; targetAura = 0.48f;
            tAccA = MakeColor(0.28f, 0.74f, 1.0f); tAccB = MakeColor(0.56f, 0.44f, 1.0f);
            break;
        case IslandState::ColorPickerHud:
            targetW = 252.0f; targetH = 48.0f; targetR = 24.0f; targetY = 3.0f; targetAura = 0.55f;
            tAccA = m_pickedColor; tAccB = m_pickedColor;
            break;
        case IslandState::VeilToast:
            targetW = 368.0f; targetH = 58.0f; targetR = 29.0f; targetY = 4.0f;
            targetAura = m_veilToastConnected ? 0.56f : (m_veilSnap.trafficBlocked ? 0.44f : 0.22f);
            if (m_veilToastConnected) {
                tAccA = MakeColor(0.16f, 0.90f, 0.56f); tAccB = MakeColor(0.14f, 0.72f, 0.96f);
            } else if (m_veilSnap.trafficBlocked) {
                tAccA = MakeColor(0.98f, 0.36f, 0.38f); tAccB = MakeColor(0.96f, 0.62f, 0.20f);
            } else {
                tAccA = MakeColor(0.56f, 0.64f, 0.78f); tAccB = MakeColor(0.42f, 0.48f, 0.62f);
            }
            break;
        case IslandState::Expanded:
            if (m_activeTab == ExpandedTab::Weather && m_weatherDetailsMode && m_weatherSnap.valid) {
                targetW = 720.0f;
                targetH = 496.0f;
            } else if (m_activeTab == ExpandedTab::Weather && m_weatherCityPickerOpen) {
                targetW = 528.0f;
                targetH = 386.0f;
            } else if (m_activeTab == ExpandedTab::Weather && m_weatherSnap.valid) {
                targetW = 480.0f;
                targetH = 226.0f;
            } else if (m_activeTab == ExpandedTab::System) {
                if (m_calPopupOpen) {
                    targetW = 660.0f;
                    targetH = 446.0f;
                } else {
                    int usbCnt = 0;
                    for (const auto& d : m_disks) { if (d.isUsbOrRemovable && usbCnt < 4) ++usbCnt; }
                    if (usbCnt > 0) {
                        targetW = 680.0f;
                        float usbCardH = 26.0f + static_cast<float>(usbCnt) * 56.0f + 4.0f;
                        float sec3H = std::max<float>(144.0f, usbCardH);
                        targetH = 258.0f + sec3H;
                    } else {
                        targetW = 640.0f;
                        targetH = 364.0f;
                    }
                }
            } else if (m_activeTab == ExpandedTab::Audio) {
                int visApps = m_appSessions.empty() ? 1 : (static_cast<int>(m_appSessions.size()) > 6 ? 6 : static_cast<int>(m_appSessions.size()));
                targetW = 640.0f;
                targetH = std::max<float>(340.0f, 214.0f + static_cast<float>(visApps) * 34.0f);
            } else if (m_activeTab == ExpandedTab::Monitor) {
                targetW = 740.0f;
                targetH = 504.0f;
            } else if (m_activeTab == ExpandedTab::Shelf) {
                if (m_shelfShotMode && !m_shotHistory.empty()) {
                    targetW = 820.0f;
                    targetH = 540.0f;
                } else {
                    targetW = 680.0f;
                    targetH = 512.0f;
                }
            } else if (m_activeTab == ExpandedTab::Veil) {
                if (m_veilSnap.running) {
                    targetW = 640.0f;
                    targetH = 584.0f;
                } else {
                    targetW = 500.0f;
                    targetH = 228.0f;
                }
            } else if (m_activeTab == ExpandedTab::Settings) {
                targetW = 516.0f;
                if (m_settingsPage == 0) {
                    targetH = 516.0f + (m_prefs.idleSlotCount > 3 ? 32.0f : 0.0f);
                } else {
                    targetH = 486.0f;
                }
            } else {
                targetW = 468.0f;
                targetH = 212.0f;
            }
            targetW = ClampF(targetW, 160.0f, kMaxExpandedW);
            targetH = ClampF(targetH, 120.0f, kMaxExpandedH);
            targetR = 30.0f; targetY = 6.0f; targetAura = 0.40f;
            if (m_activeTab == ExpandedTab::Media && !m_mediaSnap.artPixels.empty()) {
                tAccA = m_mediaSnap.artColorA; tAccB = m_mediaSnap.artColorB;
            }
            break;
        default: break;
    }

    float hoverW = 0.0f, hoverH = 0.0f, hoverY = 0.0f;
    if (m_isHovered) {
        if (m_state == IslandState::Idle) { hoverW = 10.0f; hoverH = 3.0f; hoverY = 1.5f; }
        else if (m_state == IslandState::Expanded) { hoverW = 3.0f; hoverH = 1.5f; hoverY = 0.8f; }
        else { hoverW = 7.0f; hoverH = 2.0f; hoverY = 1.2f; }
    }

    // Auto-tuck ONLY in Idle when not hovered/peeking; ANY toast, notification, HUD, or Expanded view slides it right down!
    bool effectivelyHidden = m_isFullscreenHidden && !m_topEdgePeekActive && (m_state == IslandState::Idle);
    m_springVisibility.target = effectivelyHidden ? 0.0f : 1.0f;
    float topM = static_cast<float>(GetEffectiveTopMargin());
    float tuckSlideY = -(topM + targetH - 7.0f); // Leaves a sleek 7 DIP rounded lip peeking at top-center
    float hideSlideY = (1.0f - ClampF(m_springVisibility.value, 0.0f, 1.0f)) * tuckSlideY;

    m_springW.target = targetW + hoverW + fabsf(m_springHudStretch.value) * 0.45f;
    m_springH.target = targetH + hoverH;
    m_springR.target = (m_state == IslandState::Expanded) ? targetR : ((targetH + hoverH) * 0.5f);
    m_springY.target = targetY + hoverY + hideSlideY;
    m_springScaleX.target = 1.0f;
    m_springScaleY.target = 1.0f;
    m_springBubbleSep.target = showSat ? 1.0f : 0.0f;
    m_springBubbleSize.target = (showCompactMedia ? 36.0f : 34.0f) + (m_isHovered && showSat ? 3.0f : 0.0f);
    m_springHover.target = m_isHovered ? 1.0f : 0.0f;
    m_springVolVal.target = m_volume;
    m_springBrightVal.target = m_brightness;
    m_springHudStretch.target = 0.0f;
    m_springAura.target = targetAura * (1.0f - 0.55f * m_springTheme.value);
    m_springTheme.target = m_prefs.lightTheme ? 1.0f : 0.0f;
    m_springArtScale.target = m_mediaSnap.isPlaying ? 1.0f : 0.86f;

    if (m_renderedState != m_state) {
        m_springContentAlpha.target = 0.0f;
        m_springContentScale.target = 0.92f;
        if (m_springContentAlpha.value <= 0.08f) {
            m_renderedState = m_state;
            m_springContentAlpha.value = 0.0f;
            m_springContentScale.value = 0.93f;
            m_springContentAlpha.target = 1.0f;
            m_springContentScale.target = 1.0f;
        }
    } else {
        m_springContentAlpha.target = 1.0f;
        m_springContentScale.target = 1.0f;
    }

    m_springW.Step(dt); m_springH.Step(dt); m_springR.Step(dt); m_springY.Step(dt);
    m_springScaleX.Step(dt); m_springScaleY.Step(dt);
    m_springBubbleSep.Step(dt); m_springBubbleSize.Step(dt);
    m_springHover.Step(dt); m_springContentAlpha.Step(dt); m_springContentScale.Step(dt);
    m_springVolVal.Step(dt); m_springBrightVal.Step(dt); m_springHudStretch.Step(dt);
    m_springVisibility.Step(dt); m_springAura.Step(dt);
    m_springTheme.Step(dt); m_springGearSpin.Step(dt); m_springArtScale.Step(dt); m_springTabAnim.Step(dt);

    for (int i = 0; i < 2; ++i) {
        bool act = (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::System) &&
                   (m_hoveredSlider == (i + 1) || m_draggingSlider == (i + 1));
        m_springSliderHover[i].target = act ? 1.0f : 0.0f;
        m_springSliderHover[i].Step(dt);
    }

    // Continuous spring scrolling for synced lyrics (Expanded karaoke + Compact slide)
    if (m_mediaSnap.hasSession && m_mediaSnap.hasSyncedLyrics && !m_mediaSnap.syncedLyrics.empty()) {
        int activeIdx = GetActiveLyricIndex(GetInterpolatedMediaPos());
        // -1.0 = Apple Music intro dots before vocals start!
        float targetIdx = (activeIdx < 0) ? -1.0f : static_cast<float>(activeIdx);
        std::wstring trKey = m_mediaSnap.title + L"|" + m_mediaSnap.artist;
        if (m_lastLyricTrackKey != trKey || fabsf(targetIdx - m_springLyricScroll.value) > 4.0f) {
            m_springLyricScroll.Snap(targetIdx);
            m_lastLyricTrackKey = trKey;
        } else {
            m_springLyricScroll.target = targetIdx;
        }
    } else {
        m_springLyricScroll.Snap(-1.0f);
    }
    m_springLyricScroll.Step(dt);

    // Track compact media text changes (lyrics or track title) for vertical slide animation
    if (m_cfg.enableMedia && m_mediaSnap.hasSession && m_mediaSnap.isPlaying) {
        std::wstring desired = m_mediaSnap.title;
        if (m_cfg.showLyricsInCompact && m_mediaSnap.hasSyncedLyrics) {
            int li = GetActiveLyricIndex(GetInterpolatedMediaPos());
            if (li >= 0 && li < static_cast<int>(m_mediaSnap.syncedLyrics.size())) {
                desired = m_mediaSnap.syncedLyrics[li].text;
            }
        }
        if (desired != m_compactCurrLabel) {
            m_compactPrevLabel = m_compactCurrLabel;
            m_compactCurrLabel = desired;
            m_springCompactSlide.Snap(0.0f);
            m_springCompactSlide.target = 1.0f;
        }
    }
    m_springCompactSlide.Step(dt);

    // Bottom 1-line Mini Media / Lyrics Bar when on another tab while music is playing
    if (m_state != IslandState::Expanded || m_activeTab == ExpandedTab::Media || !m_mediaSnap.hasSession) {
        m_miniBarKeepWhilePaused = false;
    }
    bool showMiniBar = (m_state == IslandState::Expanded &&
                        m_activeTab != ExpandedTab::Media &&
                        m_cfg.enableMedia &&
                        m_mediaSnap.hasSession &&
                        (m_mediaSnap.isPlaying || m_miniBarKeepWhilePaused));
    m_springMiniBarVis.target = showMiniBar ? 1.0f : 0.0f;
    m_springMiniBarVis.Step(dt);

    if (showMiniBar) {
        std::wstring desiredMini = m_mediaSnap.title;
        if (m_mediaSnap.hasSyncedLyrics) {
            int li = GetActiveLyricIndex(GetInterpolatedMediaPos());
            if (li >= 0 && li < static_cast<int>(m_mediaSnap.syncedLyrics.size())) {
                desiredMini = m_mediaSnap.syncedLyrics[li].text;
            }
        }
        if (desiredMini != m_miniCurrLine) {
            m_miniPrevLine = m_miniCurrLine;
            m_miniCurrLine = desiredMini;
            m_springMiniSlide.Snap(0.0f);
            m_springMiniSlide.target = 1.0f;
        }
    }
    m_springMiniSlide.Step(dt);

    // Floating Vertical Side Volume / Brightness Pill (next to Expanded island, except System tab which already has sliders!)
    // Hide side volume/brightness bubble on System and Audio tabs (they have direct sliders/mixer)
    bool allowSideHud = (m_state == IslandState::Expanded && m_activeTab != ExpandedTab::System && m_activeTab != ExpandedTab::Audio);
    if (allowSideHud && m_sideHudTimer > 0.0f) {
        m_sideHudTimer -= dt;
        if (m_sideHudTimer < 0.0f) m_sideHudTimer = 0.0f;
    } else if (!allowSideHud) {
        m_sideHudTimer = 0.0f;
    }
    m_springSideHudVis.target = (allowSideHud && m_sideHudTimer > 0.0f) ? 1.0f : 0.0f;
    m_springSideHudVis.Step(dt);

    float colLerp = ClampF(dt * 7.0f, 0.0f, 1.0f);
    m_currAccentA = LerpColor(m_currAccentA, tAccA, colLerp);
    m_currAccentB = LerpColor(m_currAccentB, tAccB, colLerp);

    float w = ClampF(m_springW.value, 60.0f, kMaxExpandedW) * m_springScaleX.value;
    float h = ClampF(m_springH.value, 22.0f, kMaxExpandedH) * m_springScaleY.value;
    float sep = ClampF(m_springBubbleSep.value, 0.0f, 1.35f);
    float satD = ClampF(m_springBubbleSize.value, 22.0f, 48.0f) * m_springScaleY.value;
    float satGap = 9.0f;
    float totalExtra = sep * (satGap + satD);
    float hudShiftX = (m_state == IslandState::Expanded) ? 0.0f : (m_springHudStretch.value * 0.35f);
    float cx = kCanvasW * 0.5f - totalExtra * 0.5f + hudShiftX;
    float topY = kBaseTopPad + m_springY.value;

    m_pillRect = { cx - w * 0.5f, topY, cx + w * 0.5f, topY + h };
    float mainRC = m_pillRect.right - h * 0.5f;
    float satTC = m_pillRect.right + satGap + satD * 0.5f;
    float satCX = LerpF(mainRC, satTC, sep);
    float satCY = (m_pillRect.top + m_pillRect.bottom) * 0.5f;
    float satR = satD * 0.5f * SmoothStep(0.0f, 0.28f, sep);

    m_satRect = { satCX - satR, satCY - satR, satCX + satR, satCY + satR };
    m_satVisible = (sep > 0.02f && satR > 2.0f);

    // Compute floating vertical side bubble on the right of the Expanded card
    float sv = ClampF(m_springSideHudVis.value, 0.0f, 1.25f);
    m_sideHudVisible = (sv > 0.02f);
    if (m_sideHudVisible) {
        float sideW = 38.0f;
        float sideH = 148.0f + fabsf(m_springHudStretch.value) * 0.35f;
        float sideL = LerpF(m_pillRect.right - 22.0f, m_pillRect.right + 12.0f, sv);
        float sideCY = (m_pillRect.top + m_pillRect.bottom) * 0.5f - m_springHudStretch.value * 0.25f;
        m_sideHudRect = { sideL, sideCY - sideH * 0.5f, sideL + sideW, sideCY + sideH * 0.5f };
    }

    // Compute floating 1-line mini music/lyrics pill below the Expanded card
    float mv = ClampF(m_springMiniBarVis.value, 0.0f, 1.20f);
    m_miniBarVisible = (mv > 0.02f);
    if (m_miniBarVisible) {
        float miniW = (m_pillRect.right - m_pillRect.left) - 16.0f;
        if (miniW < 240.0f) miniW = 240.0f;
        float miniH = 42.0f;
        float miniCX = (m_pillRect.left + m_pillRect.right) * 0.5f;
        float miniTop = LerpF(m_pillRect.bottom - 30.0f, m_pillRect.bottom + 8.0f, mv);
        m_miniBarRect = { miniCX - miniW * 0.5f, miniTop, miniCX + miniW * 0.5f, miniTop + miniH };
    }
}

// ============================================================================
// Direct2D Cached Brushes, Layouts & Rendering Pipeline
// ============================================================================
static inline bool ColorNearlyEq(const D2D1_COLOR_F& a, const D2D1_COLOR_F& b) {
    return fabsf(a.r - b.r) < 0.002f && fabsf(a.g - b.g) < 0.002f &&
           fabsf(a.b - b.b) < 0.002f && fabsf(a.a - b.a) < 0.002f;
}

ID2D1SolidColorBrush* DynamicIslandApp::GetSolidBrush(const D2D1_COLOR_F& col) {
    ID2D1SolidColorBrush* b = m_solidBrushPool[m_solidBrushNext & 7].Get();
    m_solidBrushNext = (m_solidBrushNext + 1) & 7;
    if (b) b->SetColor(&col);
    return b;
}

ID2D1SolidColorBrush* DynamicIslandApp::GetSolidBrush2(const D2D1_COLOR_F& col) {
    return GetSolidBrush(col);
}

ID2D1LinearGradientBrush* DynamicIslandApp::GetLinearGradBrush2(const D2D1_COLOR_F& c0, const D2D1_COLOR_F& c1,
                                                                D2D1_POINT_2F startPt, D2D1_POINT_2F endPt) {
    if (!m_rt) return nullptr;
    for (auto& e : m_linGrad2Cache) {
        if (e.brush && ColorNearlyEq(e.c0, c0) && ColorNearlyEq(e.c1, c1)) {
            e.brush->SetStartPoint(startPt);
            e.brush->SetEndPoint(endPt);
            return e.brush.Get();
        }
    }
    D2D1_GRADIENT_STOP stops[2] = { { 0.0f, c0 }, { 1.0f, c1 } };
    ComPtr<ID2D1GradientStopCollection> sc;
    if (FAILED(m_rt->CreateGradientStopCollection(stops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, sc.Put())) || !sc) {
        return nullptr;
    }
    D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES lg = { startPt, endPt };
    ComPtr<ID2D1LinearGradientBrush> b;
    if (FAILED(m_rt->CreateLinearGradientBrush(&lg, nullptr, sc.Get(), b.Put())) || !b) return nullptr;
    if (m_linGrad2Cache.size() >= 16) m_linGrad2Cache.erase(m_linGrad2Cache.begin());
    ID2D1LinearGradientBrush* raw = b.Get();
    LinGrad2Entry entry; entry.c0 = c0; entry.c1 = c1; entry.brush = std::move(b);
    m_linGrad2Cache.push_back(std::move(entry));
    return raw;
}

IDWriteTextLayout* DynamicIslandApp::GetCachedTextLayout(const wchar_t* text, IDWriteTextFormat* fmt, float w, float h,
                                                         DWRITE_TEXT_ALIGNMENT hAlign, bool wrap) {
    if (!text || !fmt || !m_dwriteFactory) return nullptr;
    int wQ = static_cast<int>(roundf(w));
    int hQ = static_cast<int>(roundf(h));
    int align = static_cast<int>(hAlign);
    for (auto& entry : m_textLayoutCache) {
        if (entry.fmt == fmt && entry.wQ == wQ && entry.hQ == hQ &&
            entry.align == align && entry.wrap == wrap && entry.text == text) {
            return entry.layout.Get();
        }
    }
    UINT32 len = static_cast<UINT32>(wcslen(text));
    if (len == 0) return nullptr;
    ComPtr<IDWriteTextLayout> layout;
    if (FAILED(m_dwriteFactory->CreateTextLayout(text, len, fmt, w, h, layout.Put())) || !layout) return nullptr;
    if (wrap) {
        layout->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP);
        layout->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
        layout->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    } else {
        layout->SetTextAlignment(hAlign);
    }
    if (m_textLayoutCache.size() >= 128) {
        m_textLayoutCache.erase(m_textLayoutCache.begin(), m_textLayoutCache.begin() + 32);
    }
    IDWriteTextLayout* raw = layout.Get();
    TextLayoutCacheEntry e;
    e.fmt = fmt; e.wQ = wQ; e.hQ = hQ; e.align = align; e.wrap = wrap;
    e.text = text;
    e.layout = std::move(layout);
    m_textLayoutCache.push_back(std::move(e));
    return raw;
}

bool DynamicIslandApp::IsSpringMoving(const Spring& s) {
    return fabsf(s.value - s.target) > 0.0025f || fabsf(s.velocity) > 0.015f;
}

bool DynamicIslandApp::IsIslandCompletelyHidden() const {
    return m_isFullscreenHidden && !m_topEdgePeekActive && m_state == IslandState::Idle &&
           m_springVisibility.value < 0.01f && !IsSpringMoving(m_springVisibility) && !IsSpringMoving(m_springY);
}

DWORD DynamicIslandApp::GetDesiredFrameIntervalMs() const {
    if (m_needsRepaint || m_deviceLost) return 0;
    if (IsSpringMoving(m_springW) || IsSpringMoving(m_springH) ||
        IsSpringMoving(m_springR) || IsSpringMoving(m_springY) ||
        IsSpringMoving(m_springScaleX) || IsSpringMoving(m_springScaleY) ||
        IsSpringMoving(m_springBubbleSep) || IsSpringMoving(m_springBubbleSize) ||
        IsSpringMoving(m_springHover) || IsSpringMoving(m_springContentAlpha) ||
        IsSpringMoving(m_springContentScale) || IsSpringMoving(m_springVolVal) ||
        IsSpringMoving(m_springBrightVal) || IsSpringMoving(m_springHudStretch) ||
        IsSpringMoving(m_springVisibility) || IsSpringMoving(m_springAura) ||
        IsSpringMoving(m_springTheme) || IsSpringMoving(m_springGearSpin) ||
        IsSpringMoving(m_springTabAnim) || IsSpringMoving(m_springArtScale) ||
        IsSpringMoving(m_springSliderHover[0]) || IsSpringMoving(m_springSliderHover[1]) ||
        IsSpringMoving(m_springLyricScroll) || IsSpringMoving(m_springCompactSlide) ||
        IsSpringMoving(m_springSideHudVis) || IsSpringMoving(m_springMiniBarVis) ||
        IsSpringMoving(m_springMiniSlide)) {
        return 0;
    }
    if (m_shimmerPhase < 1.35f) return 0;
    if (m_colorPickerActive || m_draggingSlider != 0 || m_drawingShotEdit) return 0;
    if (m_state != IslandState::Idle && m_state != IslandState::Expanded) return 0;
    if (m_sideHudTimer > 0.0f || m_copiedShotTimer > 0.0f || m_sysConfirmTimer > 0.0f ||
        m_trCopiedTimer > 0.0f || m_citySearchDebounce > 0.0f || m_trDebounce > 0.0f ||
        (m_topEdgePeekHoldTimer > 0.0f && m_state == IslandState::Idle && !m_isHovered)) return 0;

    // Never animate when completely tucked away or hidden behind fullscreen apps
    if (IsIslandCompletelyHidden()) return INFINITE;

    // Cap steady playback / spinner / rain / caret redraws so GPU/CPU stay low!
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Veil && m_veilSnap.connecting) return 33;
    if (m_cfg.enableMedia && m_mediaSnap.hasSession && m_mediaSnap.isPlaying) {
        if (m_state == IslandState::Idle || m_activeTab == ExpandedTab::Media || m_miniBarVisible) return 33;
    }
    if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Weather && m_weatherSnap.valid && m_weatherSnap.wmoCode >= 51) return 50;
    if (m_state == IslandState::Expanded && (m_citySearchFocused || m_calInputFocused || m_trInputFocused || m_veilSearchFocused)) return 450;
    return INFINITE;
}

void DynamicIslandApp::RenderFrame() {
    if (!m_rt || !m_memDC) return;
    RECT bindRect = { 0, 0, m_pixelW, m_pixelH };
    if (FAILED(m_rt->BindDC(m_memDC, &bindRect))) return;

    m_rt->BeginDraw();
    D2D1_MATRIX_3X2_F baseT = MatrixScale(m_totalScale, m_totalScale);
    m_rt->SetTransform(&baseT);

    D2D1_COLOR_F zero = MakeColor(0, 0, 0, 0);
    m_rt->Clear(&zero);

    float vis = ClampF(m_springVisibility.value, 0.0f, 1.0f);
    float masterA = LerpF(0.88f, 1.0f, vis);
    float topClipY = kBaseTopPad - static_cast<float>(GetEffectiveTopMargin());
    if (masterA > 0.01f) {
        m_rt->PushAxisAlignedClip({ 0.0f, topClipY, kCanvasW, kCanvasH }, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
        float pillH = m_pillRect.bottom - m_pillRect.top;
        float pillR = ClampF(m_springR.value, 8.0f, pillH * 0.5f);

        if (vis > 0.05f) {
            DrawSoftShadow(m_pillRect, pillR, vis);
            if (m_satVisible) {
                float satR = (m_satRect.right - m_satRect.left) * 0.5f;
                DrawSoftShadow(m_satRect, satR, vis * SmoothStep(0.05f, 0.65f, m_springBubbleSep.value));
            }
            if (m_sideHudVisible) {
                float sideR = (m_sideHudRect.right - m_sideHudRect.left) * 0.5f;
                DrawSoftShadow(m_sideHudRect, sideR, vis * SmoothStep(0.05f, 0.70f, m_springSideHudVis.value));
            }
            if (m_miniBarVisible) {
                float miniR = (m_miniBarRect.bottom - m_miniBarRect.top) * 0.5f;
                DrawSoftShadow(m_miniBarRect, miniR, vis * SmoothStep(0.05f, 0.70f, m_springMiniBarVis.value));
            }
            DrawAmbientAura(m_pillRect, vis);
        }

        // Draw bottom mini-bar BEFORE main pill so it slides smoothly out from behind the bottom edge!
        if (m_miniBarVisible) {
            float miniR = (m_miniBarRect.bottom - m_miniBarRect.top) * 0.5f;
            float miniA = masterA * SmoothStep(0.04f, 0.65f, m_springMiniBarVis.value);
            DrawPillBody(m_miniBarRect, miniR, miniA, true, false);
            float miniCA = miniA * SmoothStep(0.35f, 0.85f, m_springMiniBarVis.value);
            if (miniCA > 0.01f) DrawMiniMediaBarContent(m_miniBarRect, miniCA);
        }

        if (m_satVisible) {
            float mx = m_pillRect.right - pillH * 0.5f;
            float sx = (m_satRect.left + m_satRect.right) * 0.5f;
            float cy = (m_pillRect.top + m_pillRect.bottom) * 0.5f;
            float r1 = pillH * 0.5f, r2 = (m_satRect.right - m_satRect.left) * 0.5f;
            float dist = sx - mx, maxD = (r1 + r2) * 1.46f;
            if (dist > 1.0f && dist < maxD) {
                float st = ClampF(dist / maxD, 0.0f, 1.0f);
                float bgA = (static_cast<float>(GetEffectiveGlassOpacity()) / 100.0f) * masterA;
                D2D1_COLOR_F cFill = LerpColor(MakeColor(0.004f, 0.004f, 0.006f, bgA), MakeColor(0.95f, 0.96f, 0.98f, bgA), m_springTheme.value);
                D2D1_COLOR_F cRim = LerpColor(MakeColor(1, 1, 1, 0.14f * masterA * (1.0f - st)),
                                              MakeColor(0.08f, 0.12f, 0.20f, 0.14f * masterA * (1.0f - st)), m_springTheme.value);
                ID2D1SolidColorBrush* bf = GetSolidBrush(cFill);
                ID2D1SolidColorBrush* br = GetSolidBrush2(cRim);
                if (bf && br) DrawLiquidBridge(mx, sx, cy, r1, r2, st, bf, br);
            }
        }

        DrawPillBody(m_pillRect, pillR, masterA, true, true);

        if (m_satVisible) {
            float satR = (m_satRect.right - m_satRect.left) * 0.5f;
            float satA = masterA * SmoothStep(0.04f, 0.45f, m_springBubbleSep.value);
            DrawPillBody(m_satRect, satR, satA, true, false);
            float satCA = satA * SmoothStep(0.45f, 0.90f, m_springBubbleSep.value);
            if (satCA > 0.01f) DrawSatelliteContent(m_satRect, satCA);
        }

        if (m_sideHudVisible) {
            float sideR = (m_sideHudRect.right - m_sideHudRect.left) * 0.5f;
            float sideA = masterA * SmoothStep(0.04f, 0.65f, m_springSideHudVis.value);
            DrawPillBody(m_sideHudRect, sideR, sideA, true, false);
            float sideCA = sideA * SmoothStep(0.35f, 0.85f, m_springSideHudVis.value);
            if (sideCA > 0.01f) DrawSideHudContent(m_sideHudRect, sideCA);
        }

        float cAlpha = ClampF(m_springContentAlpha.value, 0.0f, 1.0f) * SmoothStep(0.28f, 0.88f, vis);
        if (cAlpha > 0.01f) {
            bool clipChanged = !m_cachedClipGeo ||
                               fabsf(m_cachedClipRect.left - m_pillRect.left) > 0.05f ||
                               fabsf(m_cachedClipRect.top - m_pillRect.top) > 0.05f ||
                               fabsf(m_cachedClipRect.right - m_pillRect.right) > 0.05f ||
                               fabsf(m_cachedClipRect.bottom - m_pillRect.bottom) > 0.05f ||
                               fabsf(m_cachedClipR - pillR) > 0.05f;
            if (clipChanged) {
                D2D1_ROUNDED_RECT clipRR = { m_pillRect, pillR, pillR };
                m_d2dFactory->CreateRoundedRectangleGeometry(&clipRR, m_cachedClipGeo.Put());
                m_cachedClipRect = m_pillRect;
                m_cachedClipR = pillR;
            }
            if (m_cachedClipGeo && m_clipLayer) {
                D2D1_LAYER_PARAMETERS lp = {};
                lp.contentBounds = { -1e6f, -1e6f, 1e6f, 1e6f };
                lp.geometricMask = m_cachedClipGeo.Get();
                lp.maskAntialiasMode = D2D1_ANTIALIAS_MODE_PER_PRIMITIVE;
                lp.maskTransform = MatrixIdentity();
                lp.opacity = 1.0f;
                m_rt->PushLayer(&lp, m_clipLayer.Get());

                float cx = (m_pillRect.left + m_pillRect.right) * 0.5f;
                float cy = (m_pillRect.top + m_pillRect.bottom) * 0.5f;
                float cs = ClampF(m_springContentScale.value, 0.85f, 1.06f);
                D2D1_MATRIX_3X2_F cm = MatrixMultiply(MatrixScale(cs, cs, cx, cy), baseT);
                m_rt->SetTransform(&cm);
                DrawStateContent(m_renderedState, m_pillRect, cAlpha);
                m_rt->SetTransform(&baseT);
                m_rt->PopLayer();
            }
        }
        m_rt->PopAxisAlignedClip();
    }

    HRESULT endHr = m_rt->EndDraw();
    if (endHr == D2DERR_RECREATE_TARGET) {
        m_deviceLost = true;
    }
}

void DynamicIslandApp::PresentFrame() {
    if (!m_hwnd || !m_memDC) return;
    POINT ptSrc = { 0, 0 }, ptDst = { m_winX, m_winY };
    SIZE szWnd = { m_pixelW, m_pixelH };
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA };
    UpdateLayeredWindow(m_hwnd, nullptr, &ptDst, &szWnd, m_memDC, &ptSrc, 0, &bf, ULW_ALPHA);
}

// ============================================================================
// Layered Visual Effects (Gaussian Shadow, Aura, Liquid Bridge, Dual-Theme Body)
// ============================================================================
void DynamicIslandApp::DrawSoftShadow(const D2D1_RECT_F& pillRect, float radius, float alphaMul) {
    float strength = (static_cast<float>(m_cfg.shadowStrength) / 100.0f) * alphaMul;
    if (strength <= 0.01f) return;
    float pillH = pillRect.bottom - pillRect.top;
    float elev = ClampF((pillH - 34.0f) / 170.0f, 0.0f, 1.0f);
    float hoverLift = m_springHover.value * 2.0f;

    constexpr int kPasses = 18;
    float maxSpread = 12.0f + elev * 10.0f + hoverLift;
    float baseOffY = 2.0f + elev * 5.0f + hoverLift * 0.6f;

    for (int i = kPasses - 1; i >= 0; --i) {
        float t = static_cast<float>(i + 1) / static_cast<float>(kPasses);
        float expand = t * maxSpread;
        float offsetY = baseOffY * (0.35f + 0.85f * t);
        float shellA = 0.040f * expf(-t * t * 3.4f) * strength;
        if (shellA < 0.0015f) continue;

        D2D1_COLOR_F col = MakeColor(0, 0, 0, ClampF(shellA, 0.0f, 0.16f));
        ID2D1SolidColorBrush* b = GetSolidBrush(col);
        if (!b) continue;
        D2D1_ROUNDED_RECT rr = {
            { pillRect.left - expand, pillRect.top - expand * 0.35f + offsetY,
              pillRect.right + expand, pillRect.bottom + expand * 0.72f + offsetY },
            radius + expand * 0.75f, radius + expand * 0.75f
        };
        m_rt->FillRoundedRectangle(&rr, b);
    }
}

void DynamicIslandApp::DrawAmbientAura(const D2D1_RECT_F& pillRect, float alphaMul) {
    float auraS = ClampF(m_springAura.value, 0.0f, 1.0f) * alphaMul;
    if (auraS <= 0.02f) return;
    float breathe = 0.88f + 0.12f * sinf(m_elapsedTime * 2.0f);
    float cx = (pillRect.left + pillRect.right) * 0.5f;
    float cy = (pillRect.top + pillRect.bottom) * 0.5f + 4.0f;
    float rx = (pillRect.right - pillRect.left) * 0.55f + 18.0f;
    float ry = (pillRect.bottom - pillRect.top) * 0.58f + 12.0f;

    D2D1_COLOR_F c0 = WithAlpha(m_currAccentA, 0.17f * auraS * breathe);
    D2D1_COLOR_F c1 = WithAlpha(m_currAccentB, 0.06f * auraS * breathe);
    if (!m_auraBrush || !ColorNearlyEq(c0, m_auraC0) || !ColorNearlyEq(c1, m_auraC1)) {
        D2D1_GRADIENT_STOP stops[3] = { { 0.0f, c0 }, { 0.55f, c1 }, { 1.0f, WithAlpha(m_currAccentB, 0.0f) } };
        ComPtr<ID2D1GradientStopCollection> sc;
        m_rt->CreateGradientStopCollection(stops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, sc.Put());
        if (!sc) return;
        D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES rg = { { cx, cy }, { 0.0f, 0.0f }, rx, ry };
        m_rt->CreateRadialGradientBrush(&rg, nullptr, sc.Get(), m_auraBrush.Put());
        m_auraC0 = c0; m_auraC1 = c1;
    }
    if (!m_auraBrush) return;
    m_auraBrush->SetCenter({ cx, cy });
    m_auraBrush->SetRadiusX(rx);
    m_auraBrush->SetRadiusY(ry);
    D2D1_ELLIPSE el = { { cx, cy }, rx, ry };
    m_rt->FillEllipse(&el, m_auraBrush.Get());
}

void DynamicIslandApp::DrawLiquidBridge(float mx, float sx, float cy, float r1, float r2, float stretchT,
                                        ID2D1Brush* fillBrush, ID2D1Brush* rimBrush) {
    ComPtr<ID2D1PathGeometry> path;
    if (FAILED(m_d2dFactory->CreatePathGeometry(path.Put())) || !path) return;
    ComPtr<ID2D1GeometrySink> sink;
    if (FAILED(path->Open(sink.Put())) || !sink) return;

    float pinch = 1.0f - SmoothStep(0.12f, 0.96f, stretchT);
    float midX = (mx + sx) * 0.5f;
    float neckH = ClampF(r2 * 0.88f * pinch, 1.2f, r1 * 0.92f);
    float cp = (sx - mx) * 0.36f;

    sink->BeginFigure({ mx, cy - r1 * 0.98f }, D2D1_FIGURE_BEGIN_FILLED);
    D2D1_BEZIER_SEGMENT b1 = { { mx + cp, cy - r1 * 0.92f }, { midX - cp * 0.45f, cy - neckH }, { midX, cy - neckH } };
    D2D1_BEZIER_SEGMENT b2 = { { midX + cp * 0.45f, cy - neckH }, { sx - cp, cy - r2 * 0.92f }, { sx, cy - r2 * 0.98f } };
    sink->AddBezier(&b1); sink->AddBezier(&b2);
    sink->AddLine({ sx, cy + r2 * 0.98f });
    D2D1_BEZIER_SEGMENT b3 = { { sx - cp, cy + r2 * 0.92f }, { midX + cp * 0.45f, cy + neckH }, { midX, cy + neckH } };
    D2D1_BEZIER_SEGMENT b4 = { { midX - cp * 0.45f, cy + neckH }, { mx + cp, cy + r1 * 0.92f }, { mx, cy + r1 * 0.98f } };
    sink->AddBezier(&b3); sink->AddBezier(&b4);
    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
    sink->Close();

    m_rt->FillGeometry(path.Get(), fillBrush, nullptr);
    m_rt->DrawGeometry(path.Get(), rimBrush, 0.9f, m_roundStroke.Get());
}

void DynamicIslandApp::DrawPillBody(const D2D1_RECT_F& rect, float radius, float alphaMul,
                                    bool withSpecular, bool withShimmer) {
    float bgA = (static_cast<float>(GetEffectiveGlassOpacity()) / 100.0f) * alphaMul;
    float rimMul = (static_cast<float>(m_cfg.rimBrightness) / 100.0f) * alphaMul;
    float lt = ClampF(m_springTheme.value, 0.0f, 1.0f);
    D2D1_ROUNDED_RECT rr = { rect, radius, radius };

    // 1. Smoothly crossfading Dark (Pure Black) <-> Light (Frosted Pearl White) body (cached brush!)
    {
        D2D1_COLOR_F topC = LerpColor(MakeColor(0.022f, 0.022f, 0.026f, bgA), MakeColor(0.99f, 0.99f, 1.00f, bgA), lt);
        D2D1_COLOR_F midC = LerpColor(MakeColor(0.000f, 0.000f, 0.000f, bgA), MakeColor(0.94f, 0.95f, 0.97f, bgA), lt);
        D2D1_COLOR_F botC = LerpColor(MakeColor(0.008f, 0.008f, 0.010f, bgA), MakeColor(0.96f, 0.97f, 0.99f, bgA), lt);
        if (!m_pillBodyBrush || !ColorNearlyEq(topC, m_pillBodyC0) || !ColorNearlyEq(midC, m_pillBodyC1) || !ColorNearlyEq(botC, m_pillBodyC2)) {
            D2D1_GRADIENT_STOP stops[3] = { { 0.0f, topC }, { 0.40f, midC }, { 1.0f, botC } };
            ComPtr<ID2D1GradientStopCollection> sc;
            m_rt->CreateGradientStopCollection(stops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, sc.Put());
            if (sc) {
                D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES lg = { { rect.left, rect.top }, { rect.left, rect.bottom } };
                m_rt->CreateLinearGradientBrush(&lg, nullptr, sc.Get(), m_pillBodyBrush.Put());
                m_pillBodyC0 = topC; m_pillBodyC1 = midC; m_pillBodyC2 = botC;
            }
        }
        if (m_pillBodyBrush) {
            m_pillBodyBrush->SetStartPoint({ rect.left, rect.top });
            m_pillBodyBrush->SetEndPoint({ rect.left, rect.bottom });
            m_rt->FillRoundedRectangle(&rr, m_pillBodyBrush.Get());
        }
    }

    // 2. Delicate top specular reflection (dark theme only, cached brush!)
    if (withSpecular && rimMul > 0.01f && lt < 0.95f) {
        float cx = (rect.left + rect.right) * 0.5f, w = rect.right - rect.left, h = rect.bottom - rect.top;
        float specA = 0.026f * rimMul * (1.0f - lt);
        if (!m_pillSpecBrush || fabsf(specA - m_pillSpecA) > 0.001f) {
            D2D1_GRADIENT_STOP stops[2] = { { 0.0f, MakeColor(1, 1, 1, specA) }, { 1.0f, MakeColor(1, 1, 1, 0.0f) } };
            ComPtr<ID2D1GradientStopCollection> sc;
            m_rt->CreateGradientStopCollection(stops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, sc.Put());
            if (sc) {
                D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES rg = { { cx, rect.top - h * 0.15f }, { 0, 0 }, w * 0.55f, h * 0.65f };
                m_rt->CreateRadialGradientBrush(&rg, nullptr, sc.Get(), m_pillSpecBrush.Put());
                m_pillSpecA = specA;
            }
        }
        if (m_pillSpecBrush) {
            m_pillSpecBrush->SetCenter({ cx, rect.top - h * 0.15f });
            m_pillSpecBrush->SetRadiusX(w * 0.55f);
            m_pillSpecBrush->SetRadiusY(h * 0.65f);
            m_rt->FillRoundedRectangle(&rr, m_pillSpecBrush.Get());
        }
    }

    // 3. Shimmer sweep on events
    if (withShimmer && m_shimmerPhase >= 0.0f && m_shimmerPhase <= 1.25f) {
        float w = rect.right - rect.left;
        float sweepX = LerpF(rect.left - w * 0.35f, rect.right + w * 0.35f, EaseOutCubic(m_shimmerPhase / 1.25f));
        float env = sinf(ClampF(m_shimmerPhase / 1.25f, 0.0f, 1.0f) * kPi);
        D2D1_GRADIENT_STOP stops[3] = {
            { 0.0f, MakeColor(1, 1, 1, 0.0f) },
            { 0.5f, WithAlpha(m_currAccentA, 0.22f * env * alphaMul) },
            { 1.0f, MakeColor(1, 1, 1, 0.0f) }
        };
        ComPtr<ID2D1GradientStopCollection> sc;
        m_rt->CreateGradientStopCollection(stops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, sc.Put());
        if (sc) {
            D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES lg = { { sweepX - 50.0f, rect.top }, { sweepX + 50.0f, rect.bottom } };
            ComPtr<ID2D1LinearGradientBrush> sb;
            m_rt->CreateLinearGradientBrush(&lg, nullptr, sc.Get(), sb.Put());
            if (sb) m_rt->FillRoundedRectangle(&rr, sb.Get());
        }
    }

    // 4. Crisp 1px Rim (cached brush!)
    if (rimMul > 0.01f) {
        D2D1_ROUNDED_RECT rimRR = {
            { rect.left + 0.5f, rect.top + 0.5f, rect.right - 0.5f, rect.bottom - 0.5f },
            (radius > 0.5f) ? (radius - 0.5f) : radius, (radius > 0.5f) ? (radius - 0.5f) : radius
        };
        D2D1_COLOR_F rTop = LerpColor(MakeColor(1, 1, 1, ClampF(0.22f * rimMul, 0, 0.6f)), MakeColor(0.08f, 0.12f, 0.22f, ClampF(0.14f * rimMul, 0, 0.35f)), lt);
        D2D1_COLOR_F rMid = LerpColor(MakeColor(1, 1, 1, ClampF(0.07f * rimMul, 0, 0.25f)), MakeColor(0.08f, 0.12f, 0.22f, ClampF(0.12f * rimMul, 0, 0.30f)), lt);
        D2D1_COLOR_F rBot = LerpColor(MakeColor(1, 1, 1, ClampF(0.12f * rimMul, 0, 0.35f)), MakeColor(0.08f, 0.12f, 0.22f, ClampF(0.18f * rimMul, 0, 0.40f)), lt);
        if (!m_pillRimBrush || !ColorNearlyEq(rTop, m_pillRimC0) || !ColorNearlyEq(rMid, m_pillRimC1) || !ColorNearlyEq(rBot, m_pillRimC2)) {
            D2D1_GRADIENT_STOP stops[3] = { { 0.0f, rTop }, { 0.5f, rMid }, { 1.0f, rBot } };
            ComPtr<ID2D1GradientStopCollection> sc;
            m_rt->CreateGradientStopCollection(stops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, sc.Put());
            if (sc) {
                D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES lg = { { rect.left, rect.top }, { rect.left, rect.bottom } };
                m_rt->CreateLinearGradientBrush(&lg, nullptr, sc.Get(), m_pillRimBrush.Put());
                m_pillRimC0 = rTop; m_pillRimC1 = rMid; m_pillRimC2 = rBot;
            }
        }
        if (m_pillRimBrush) {
            m_pillRimBrush->SetStartPoint({ rect.left, rect.top });
            m_pillRimBrush->SetEndPoint({ rect.left, rect.bottom });
            m_rt->DrawRoundedRectangle(&rimRR, m_pillRimBrush.Get(), 1.0f, nullptr);
        }
    }
}

// ============================================================================
// State & Resting Content Renderers
// ============================================================================
void DynamicIslandApp::DrawStateContent(IslandState state, const D2D1_RECT_F& pillRect, float alpha) {
    switch (state) {
        case IslandState::Idle:            DrawRestingContent(pillRect, alpha); break;
        case IslandState::VolumeHud:       DrawVolumeHudContent(pillRect, alpha); break;
        case IslandState::BrightnessHud:   DrawBrightnessHudContent(pillRect, alpha); break;
        case IslandState::KeyboardLayout:  DrawKeyboardLayoutContent(pillRect, alpha); break;
        case IslandState::LockKey:         DrawLockKeyContent(pillRect, alpha); break;
        case IslandState::PrivacyToast:    DrawPrivacyToastContent(pillRect, alpha); break;
        case IslandState::BluetoothToast:  DrawBluetoothToastContent(pillRect, alpha); break;
        case IslandState::UsbToast:        DrawUsbToastContent(pillRect, alpha); break;
        case IslandState::BatteryToast:    DrawBatteryToastContent(pillRect, alpha); break;
        case IslandState::TimerDoneToast:  DrawSimpleToastContent(pillRect, LText(L"Timer Finished!", L"Таймер завершён!"), LText(L"Time is up", L"Время вышло"), MakeColor(0.20f, 0.92f, 0.56f), alpha); break;
        case IslandState::CalendarEventToast: DrawSimpleToastContent(pillRect, m_calAlertTitle.c_str(), m_calAlertBody.c_str(), MakeColor(1.00f, 0.74f, 0.22f), alpha); break;
        case IslandState::ClipboardToast:  DrawSimpleToastContent(pillRect, m_clipToastTitle.c_str(), m_clipToastSub.c_str(), m_clipToastColor, alpha); break;
        case IslandState::DownloadToast:   DrawDownloadToastContent(pillRect, alpha); break;
        case IslandState::NotificationToast: DrawNotificationToastContent(pillRect, alpha); break;
        case IslandState::ScreenshotToast:   DrawScreenshotToastContent(pillRect, alpha); break;
        case IslandState::ColorPickerHud:    DrawColorPickerContent(pillRect, alpha); break;
        case IslandState::VeilToast:         DrawVeilToastContent(pillRect, alpha); break;
        case IslandState::Expanded:        DrawExpandedContent(pillRect, alpha); break;
        default: break;
    }
}

std::wstring DynamicIslandApp::FormatIdleSlot(int slotType) const {
    static constexpr const wchar_t* kDaysEn[7] = { L"Sun", L"Mon", L"Tue", L"Wed", L"Thu", L"Fri", L"Sat" };
    static constexpr const wchar_t* kDaysRu[7] = { L"Вс", L"Пн", L"Вт", L"Ср", L"Чт", L"Пт", L"Сб" };
    static constexpr const wchar_t* kMonthsEn[12] = { L"Jan", L"Feb", L"Mar", L"Apr", L"May", L"Jun", L"Jul", L"Aug", L"Sep", L"Oct", L"Nov", L"Dec" };
    static constexpr const wchar_t* kMonthsRu[12] = { L"янв", L"фев", L"мар", L"апр", L"май", L"июн", L"июл", L"авг", L"сен", L"окт", L"ноя", L"дек" };
    const wchar_t* const* kDays = IsRussianUi() ? kDaysRu : kDaysEn;
    const wchar_t* const* kMonths = IsRussianUi() ? kMonthsRu : kMonthsEn;
    wchar_t buf[32] = {};
    switch (slotType) {
        case 0: { // Time
            SYSTEMTIME st = {}; GetLocalTime(&st);
            swprintf_s(buf, L"%02u:%02u", st.wHour, st.wMinute);
            return buf;
        }
        case 1: { // Date
            SYSTEMTIME st = {}; GetLocalTime(&st);
            swprintf_s(buf, L"%s, %u %s", kDays[st.wDayOfWeek < 7 ? st.wDayOfWeek : 0], st.wDay,
                       kMonths[(st.wMonth >= 1 && st.wMonth <= 12) ? (st.wMonth - 1) : 0]);
            return buf;
        }
        case 2: { // Weather
            if (m_cfg.enableWeather && m_weatherSnap.valid) {
                swprintf_s(buf, L"%d°", static_cast<int>(round(m_weatherSnap.tempC)));
                return buf;
            }
            return L"—°";
        }
        case 3: // CPU
            swprintf_s(buf, L"CPU %d%%", static_cast<int>(roundf(m_cpuUsage * 100.0f)));
            return buf;
        case 4: // RAM
            swprintf_s(buf, L"RAM %d%%", static_cast<int>(roundf(m_ramUsage * 100.0f)));
            return buf;
        case 5: // Network Down
            if (m_netDownBps >= 1024.0 * 1024.0) swprintf_s(buf, LText(L"↓%.1fM", L"↓%.1fМ"), m_netDownBps / (1024.0 * 1024.0));
            else if (m_netDownBps >= 1024.0) swprintf_s(buf, LText(L"↓%.0fK", L"↓%.0fК"), m_netDownBps / 1024.0);
            else wcscpy_s(buf, LText(L"↓0K", L"↓0К"));
            return buf;
        case 6: // Network Up
            if (m_netUpBps >= 1024.0 * 1024.0) swprintf_s(buf, LText(L"↑%.1fM", L"↑%.1fМ"), m_netUpBps / (1024.0 * 1024.0));
            else if (m_netUpBps >= 1024.0) swprintf_s(buf, LText(L"↑%.0fK", L"↑%.0fК"), m_netUpBps / 1024.0);
            else wcscpy_s(buf, LText(L"↑0K", L"↑0К"));
            return buf;
        case 7: // Keyboard Layout
            return m_layoutCode.empty() ? L"EN" : m_layoutCode;
        case 9: { // Veil VPN: ON/OFF status + server name
            auto cleanCompactName = [](const std::wstring& raw) -> std::wstring {
                size_t i = 0;
                // Skip leading decorative emoji/symbols so the actual server name fits cleanly
                while (i < raw.size()) {
                    wchar_t c = raw[i];
                    bool isLetterOrDigit = (c >= L'0' && c <= L'9') || (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') ||
                                           (c >= 0x0400 && c <= 0x04FF);
                    if (isLetterOrDigit) break;
                    ++i;
                }
                std::wstring out = (i < raw.size()) ? raw.substr(i) : raw;
                while (!out.empty() && out.front() == L' ') out.erase(out.begin());
                while (!out.empty() && out.back() == L' ') out.pop_back();
                if (out.size() > 18) { out.resize(17); out += L"…"; }
                return out;
            };
            const VeilServerInfo* srv = m_veilSnap.hasActiveServer ? &m_veilSnap.activeServer
                                      : (m_veilSnap.hasSelectedServer ? &m_veilSnap.selectedServer : nullptr);
            std::wstring srvName = (srv && !srv->displayName.empty()) ? cleanCompactName(srv->displayName) : L"";
            if (!m_veilSnap.running) return LText(L"○ Veil off", L"○ Veil выкл");
            if (m_veilSnap.connecting) {
                return srvName.empty() ? std::wstring(LText(L"◌ Conn...", L"◌ Подкл...")) : (L"◌ " + srvName);
            }
            if (m_veilSnap.connected) {
                return srvName.empty() ? std::wstring(LText(L"● On", L"● Вкл")) : (LText(L"● On · ", L"● Вкл · ") + srvName);
            }
            return srvName.empty() ? std::wstring(LText(L"○ Off", L"○ Выкл")) : (LText(L"○ Off · ", L"○ Выкл · ") + srvName);
        }
        default: // 8 = Empty
            return L"";
    }
}

void DynamicIslandApp::DrawRestingContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;

    // Compact Live Media Pill when music is playing!
    if (m_cfg.enableMedia && m_mediaSnap.hasSession && m_mediaSnap.isPlaying) {
        float artAspect = (m_mediaSnap.artH > 0) ? (static_cast<float>(m_mediaSnap.artW) / static_cast<float>(m_mediaSnap.artH)) : 1.0f;
        bool isWideArt = (artAspect > 1.24f);
        float artW = isWideArt ? 32.0f : 22.0f;
        float artH = isWideArt ? 20.0f : 22.0f;
        D2D1_RECT_F artR = { pillRect.left + 8.0f, cy - artH * 0.5f, pillRect.left + 8.0f + artW, cy + artH * 0.5f };
        DrawAlbumCover(artR, isWideArt ? 5.0f : 6.0f, alpha);

        D2D1_RECT_F clipR = { artR.right + 9.0f, pillRect.top + 2.0f, pillRect.right - 44.0f, pillRect.bottom - 2.0f };
        m_rt->PushAxisAlignedClip(&clipR, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

        float slideT = ClampF(m_springCompactSlide.value, 0.0f, 1.0f);
        float shift = 14.0f;

        if (slideT < 0.98f && !m_compactPrevLabel.empty()) {
            float outY = -shift * slideT;
            D2D1_RECT_F prevR = { clipR.left, pillRect.top + outY, clipR.right, pillRect.bottom + outY };
            DrawTextAligned(m_compactPrevLabel.c_str(), m_fmtSubtitle.Get(), prevR, PrimaryText((1.0f - slideT) * 0.90f * alpha));
        }

        const std::wstring& curText = m_compactCurrLabel.empty() ? m_mediaSnap.title : m_compactCurrLabel;
        float inY = shift * (1.0f - slideT);
        D2D1_RECT_F currR = { clipR.left, pillRect.top + inY, clipR.right, pillRect.bottom + inY };
        DrawTextAligned(curText.c_str(), m_fmtSubtitle.Get(), currR, PrimaryText(SmoothStep(0.0f, 0.85f, slideT) * 0.94f * alpha));

        m_rt->PopAxisAlignedClip();

        DrawEqualizer(pillRect.right - 36.0f, cy, 5, 2.8f, 2.4f, 15.0f, alpha);
        return;
    }

    // Customizable Idle Pill: 1..6 configurable slots!
    struct SlotItem { std::wstring text; int type; };
    std::vector<SlotItem> items;
    int slotCnt = static_cast<int>(ClampF(static_cast<float>(m_prefs.idleSlotCount), 1.0f, 6.0f));
    for (int i = 0; i < slotCnt; ++i) {
        std::wstring s = FormatIdleSlot(m_prefs.idleSlots[i]);
        if (!s.empty()) items.push_back({ s, m_prefs.idleSlots[i] });
    }
    if (items.empty()) return;

    float padL = 12.0f, padR = 12.0f;
    float usableW = (pillRect.right - padR) - (pillRect.left + padL);
    float weights[6] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
    float totalW = 0.0f;
    for (size_t i = 0; i < items.size(); ++i) {
        int t = items[i].type;
        weights[i] = (t == 1) ? 1.42f : ((t == 9) ? ClampF(static_cast<float>(items[i].text.size()) * 0.125f, 1.45f, 2.75f) : ((t == 3 || t == 4 || t == 5 || t == 6) ? 1.15f : 0.92f));
        totalW += weights[i];
    }

    D2D1_COLOR_F divCol = SurfaceFill(0.18f, 0.16f, alpha);

    float curX = pillRect.left + padL;
    for (size_t i = 0; i < items.size(); ++i) {
        float w = usableW * (weights[i] / totalW);
        bool isPrimary = (items[i].type == 0 || items[i].type == 2);
        IDWriteTextFormat* fmt = isPrimary ? m_fmtHud.Get() : m_fmtSubtitle.Get();
        D2D1_COLOR_F col = isPrimary ? PrimaryText(0.95f * alpha) : SecondaryText(0.90f * alpha);
        if (items[i].type == 9) {
            if (m_veilSnap.connected) col = MakeColor(0.20f, 0.92f, 0.56f, 0.96f * alpha);
            else if (m_veilSnap.connecting) col = MakeColor(1.00f, 0.74f, 0.22f, 0.96f * alpha);
            else if (m_veilSnap.trafficBlocked) col = MakeColor(0.98f, 0.36f, 0.40f, 0.96f * alpha);
        }
        DrawTextAligned(items[i].text.c_str(), fmt, { curX + 2.0f, pillRect.top, curX + w - 2.0f, pillRect.bottom }, col, DWRITE_TEXT_ALIGNMENT_CENTER);
        curX += w;
        if (i + 1 < items.size()) {
            if (auto* db = GetSolidBrush(divCol)) {
                m_rt->DrawLine({ curX, cy - 6.5f }, { curX, cy + 6.5f }, db, 1.0f, m_roundStroke.Get());
            }
        }
    }
}

void DynamicIslandApp::DrawSatelliteContent(const D2D1_RECT_F& satRect, float alpha) {
    float cx = (satRect.left + satRect.right) * 0.5f;
    float cy = (satRect.top + satRect.bottom) * 0.5f;
    float pulse = 0.72f + 0.28f * sinf(m_elapsedTime * 3.6f);

    if (m_micActive || m_camActive) {
        if (m_camActive && !m_micActive) {
            D2D1_COLOR_F g = MakeColor(0.18f, 0.90f, 0.48f, 0.26f * pulse * alpha);
            ID2D1SolidColorBrush* gb = GetSolidBrush(g);
            if (gb) { D2D1_ELLIPSE el = { { cx, cy }, 11.0f, 11.0f }; m_rt->FillEllipse(&el, gb); }
            DrawCameraIcon(cx, cy, 0.92f, MakeColor(0.18f, 0.92f, 0.50f, alpha));
        } else {
            D2D1_COLOR_F c = m_micMuted ? MakeColor(0.96f, 0.32f, 0.38f, alpha) : MakeColor(1.0f, 0.58f, 0.14f, alpha);
            D2D1_COLOR_F g = WithAlpha(c, (m_micMuted ? 0.20f : 0.26f * pulse) * alpha);
            ID2D1SolidColorBrush* gb = GetSolidBrush(g);
            if (gb) { D2D1_ELLIPSE el = { { cx, cy }, 11.0f, 11.0f }; m_rt->FillEllipse(&el, gb); }
            DrawMicIcon(cx, cy, 0.92f, m_micMuted, c);
            if (m_camActive) {
                D2D1_COLOR_F cd = MakeColor(0.18f, 0.92f, 0.50f, alpha);
                ID2D1SolidColorBrush* cb = GetSolidBrush(cd);
                if (cb) { D2D1_ELLIPSE d = { { cx + 8.5f, cy - 8.5f }, 2.7f, 2.7f }; m_rt->FillEllipse(&d, cb); }
            }
        }
        return;
    }

    // Active Timer Countdown Ring inside detached Split-Bubble!
    if (m_timerRemSec > 0.0f) {
        float frac = (m_timerTotalSec > 1.0f) ? (m_timerRemSec / m_timerTotalSec) : 0.0f;
        DrawCircularRing(cx, cy, 12.0f, frac, m_timerRunning ? m_palette.primary : MakeColor(1.0f, 0.72f, 0.24f), alpha);
        int totS = static_cast<int>(ceilf(m_timerRemSec));
        wchar_t tBuf[12];
        if (totS >= 3600) swprintf_s(tBuf, LText(L"%dh", L"%dч"), totS / 3600);
        else if (totS >= 60) swprintf_s(tBuf, LText(L"%dm", L"%dм"), totS / 60);
        else swprintf_s(tBuf, L"%d", totS);
        DrawTextAligned(tBuf, m_fmtSmall.Get(), { cx - 12.0f, cy - 9.0f, cx + 12.0f, cy + 9.0f }, PrimaryText(0.95f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        return;
    }

    // Active Browser Download indicator inside detached Split-Bubble!
    if (m_dlActive) {
        D2D1_COLOR_F dc = MakeColor(0.22f, 0.78f, 1.0f, alpha);
        D2D1_COLOR_F bg = WithAlpha(dc, 0.24f * pulse * alpha);
        ID2D1SolidColorBrush* gb = GetSolidBrush(bg);
        if (gb) { D2D1_ELLIPSE el = { { cx, cy }, 11.5f, 11.5f }; m_rt->FillEllipse(&el, gb); }
        float bob = sinf(m_elapsedTime * 5.0f) * 2.0f;
        ID2D1SolidColorBrush* ab = GetSolidBrush(dc);
        if (ab) {
            m_rt->DrawLine({ cx, cy - 6.0f + bob }, { cx, cy + 4.5f + bob }, ab, 2.0f, m_roundStroke.Get());
            m_rt->DrawLine({ cx - 4.0f, cy + 1.0f + bob }, { cx, cy + 5.2f + bob }, ab, 2.0f, m_roundStroke.Get());
            m_rt->DrawLine({ cx + 4.0f, cy + 1.0f + bob }, { cx, cy + 5.2f + bob }, ab, 2.0f, m_roundStroke.Get());
        }
    }
}

void DynamicIslandApp::DrawSideHudContent(const D2D1_RECT_F& sideRect, float alpha) {
    float cx = (sideRect.left + sideRect.right) * 0.5f;
    bool isBr = m_sideHudIsBrightness;
    float lvl = isBr
        ? ClampF(m_springBrightVal.value, 0.0f, 1.0f)
        : (m_volumeMuted ? 0.0f : ClampF(m_springVolVal.value, 0.0f, 1.0f));

    // Top icon: Sun (Brightness) or Speaker (Volume)
    if (isBr) {
        DrawSunIcon(cx, sideRect.top + 19.0f, lvl, alpha);
    } else {
        DrawSpeakerIcon(cx - 1.5f, sideRect.top + 19.0f, lvl, m_volumeMuted, alpha);
    }

    // Center vertical glowing level bar (fills bottom -> top)
    float barW = 8.0f;
    float barTop = sideRect.top + 36.0f;
    float barBot = sideRect.bottom - 28.0f;
    D2D1_ROUNDED_RECT bgRR = { { cx - barW * 0.5f, barTop, cx + barW * 0.5f, barBot }, barW * 0.5f, barW * 0.5f };
    {
        D2D1_COLOR_F bg = SurfaceFill(0.16f, 0.14f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&bgRR, b);
    }

    if (lvl > 0.005f) {
        float fillTop = LerpF(barBot - barW, barTop, lvl);
        D2D1_ROUNDED_RECT fgRR = { { cx - barW * 0.5f, fillTop, cx + barW * 0.5f, barBot }, barW * 0.5f, barW * 0.5f };
        D2D1_COLOR_F cTop = isBr ? MakeColor(1.00f, 0.80f, 0.24f, alpha) : WithAlpha(m_palette.primary, alpha);
        D2D1_COLOR_F cBot = isBr ? MakeColor(0.98f, 0.52f, 0.14f, alpha) : WithAlpha(m_palette.secondary, alpha);
        if (auto* fg = GetLinearGradBrush2(cTop, cBot, { cx, barTop }, { cx, barBot })) {
            m_rt->FillRoundedRectangle(&fgRR, fg);
        }
    }

    // Bottom compact percentage
    wchar_t pctBuf[12];
    if (!isBr && m_volumeMuted) wcscpy_s(pctBuf, L"×");
    else swprintf_s(pctBuf, L"%d", static_cast<int>(roundf(lvl * 100.0f)));
    D2D1_COLOR_F txtCol = (!isBr && m_volumeMuted) ? MakeColor(0.96f, 0.34f, 0.40f, alpha) : PrimaryText(0.92f * alpha);
    DrawTextAligned(pctBuf, m_fmtSmall.Get(), { sideRect.left + 2.0f, barBot + 3.0f, sideRect.right - 2.0f, sideRect.bottom - 5.0f }, txtCol, DWRITE_TEXT_ALIGNMENT_CENTER);
}

void DynamicIslandApp::DrawMiniMediaBarContent(const D2D1_RECT_F& barRect, float alpha) {
    float cy = (barRect.top + barRect.bottom) * 0.5f;

    // 1. Left: Adaptive song album art (16:9 widescreen OR 1:1 square)
    float artAspect = (m_mediaSnap.artH > 0) ? (static_cast<float>(m_mediaSnap.artW) / static_cast<float>(m_mediaSnap.artH)) : 1.0f;
    bool isWideArt = (artAspect > 1.24f);
    float artW = isWideArt ? 38.0f : 26.0f;
    float artH = isWideArt ? 24.0f : 26.0f;
    D2D1_RECT_F artR = { barRect.left + 10.0f, cy - artH * 0.5f, barRect.left + 10.0f + artW, cy + artH * 0.5f };
    DrawAlbumCover(artR, isWideArt ? 6.0f : 7.0f, alpha);

    // 2. Right: Compact Pause / Play circular button
    float btnCX = barRect.right - 22.0f;
    {
        D2D1_COLOR_F bg = SurfaceFill(0.14f, 0.10f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) { D2D1_ELLIPSE el = { { btnCX, cy }, 13.5f, 13.5f }; m_rt->FillEllipse(&el, b); }

        D2D1_COLOR_F fg = PrimaryText(0.94f * alpha);
        ID2D1SolidColorBrush* fb = GetSolidBrush(fg);
        if (fb) {
            if (m_mediaSnap.isPlaying) {
                D2D1_ROUNDED_RECT l1 = { { btnCX - 4.0f, cy - 5.2f, btnCX - 1.2f, cy + 5.2f }, 1.2f, 1.2f };
                D2D1_ROUNDED_RECT l2 = { { btnCX + 1.2f, cy - 5.2f, btnCX + 4.0f, cy + 5.2f }, 1.2f, 1.2f };
                m_rt->FillRoundedRectangle(&l1, fb);
                m_rt->FillRoundedRectangle(&l2, fb);
            } else {
                ComPtr<ID2D1PathGeometry> tri;
                if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(tri.Put())) && tri) {
                    ComPtr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(tri->Open(sink.Put())) && sink) {
                        sink->BeginFigure({ btnCX - 3.2f, cy - 5.4f }, D2D1_FIGURE_BEGIN_FILLED);
                        sink->AddLine({ btnCX + 5.4f, cy });
                        sink->AddLine({ btnCX - 3.2f, cy + 5.4f });
                        sink->EndFigure(D2D1_FIGURE_END_CLOSED); sink->Close();
                        m_rt->FillGeometry(tri.Get(), fb, nullptr);
                    }
                }
            }
        }
    }

    // 3. Center: Single-line current lyric (with smooth slide & karaoke highlight) or track title fallback
    D2D1_RECT_F clipR = { artR.right + 10.0f, barRect.top + 2.0f, btnCX - 18.0f, barRect.bottom - 2.0f };
    m_rt->PushAxisAlignedClip(&clipR, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

    double curPos = GetInterpolatedMediaPos();
    int activeIdx = m_mediaSnap.hasSyncedLyrics ? GetActiveLyricIndex(curPos) : -1;
    bool hasActiveLyric = (activeIdx >= 0 && activeIdx < static_cast<int>(m_mediaSnap.syncedLyrics.size()));

    float slideT = ClampF(m_springMiniSlide.value, 0.0f, 1.0f);
    float shift = 16.0f;

    if (slideT < 0.98f && !m_miniPrevLine.empty()) {
        float outY = -shift * slideT;
        D2D1_RECT_F prevR = { clipR.left, barRect.top + outY, clipR.right, barRect.bottom + outY };
        DrawTextAligned(m_miniPrevLine.c_str(), m_fmtHud.Get(), prevR, SecondaryText((1.0f - slideT) * 0.85f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    float inY = shift * (1.0f - slideT);
    D2D1_RECT_F currR = { clipR.left, barRect.top + inY, clipR.right, barRect.bottom + inY };
    float inAlpha = SmoothStep(0.0f, 0.85f, slideT) * alpha;
    if (hasActiveLyric) {
        float prog = ComputeLyricLineProgress(activeIdx, curPos);
        DrawKaraokeLine(m_mediaSnap.syncedLyrics[activeIdx].text.c_str(), m_fmtHud.Get(), currR, prog, inAlpha);
    } else {
        const std::wstring& fallback = m_miniCurrLine.empty() ? m_mediaSnap.title : m_miniCurrLine;
        DrawTextAligned(fallback.c_str(), m_fmtHud.Get(), currR, PrimaryText(0.92f * inAlpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    m_rt->PopAxisAlignedClip();
}

// ============================================================================
// Transient HUD Renderers
// ============================================================================
void DynamicIslandApp::DrawVolumeHudContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;
    float lvl = m_volumeMuted ? 0.0f : ClampF(m_springVolVal.value, 0.0f, 1.0f);
    DrawSpeakerIcon(pillRect.left + 23.0f, cy, lvl, m_volumeMuted, alpha);

    float barL = pillRect.left + 48.0f, barR = pillRect.right - 56.0f, barH = 7.5f;
    D2D1_ROUNDED_RECT bgRR = { { barL, cy - barH * 0.5f, barR, cy + barH * 0.5f }, barH * 0.5f, barH * 0.5f };
    D2D1_COLOR_F bg = SurfaceFill(0.14f, 0.12f, alpha);
    ID2D1SolidColorBrush* b = GetSolidBrush(bg);
    if (b) m_rt->FillRoundedRectangle(&bgRR, b);

    if (lvl > 0.005f) {
        float fillR = LerpF(barL + barH, barR, lvl);
        D2D1_ROUNDED_RECT fgRR = { { barL, cy - barH * 0.5f, fillR, cy + barH * 0.5f }, barH * 0.5f, barH * 0.5f };
        if (auto* fg = GetLinearGradBrush2(WithAlpha(m_palette.primary, alpha), WithAlpha(m_palette.secondary, alpha), { barL, cy }, { barR, cy })) {
            m_rt->FillRoundedRectangle(&fgRR, fg);
        }
    }

    wchar_t buf[16];
    if (m_volumeMuted) wcscpy_s(buf, L"MUTE"); else swprintf_s(buf, L"%d%%", static_cast<int>(roundf(lvl * 100.0f)));
    DrawTextAligned(buf, m_fmtHud.Get(), { barR + 4.0f, pillRect.top, pillRect.right - 13.0f, pillRect.bottom },
                    m_volumeMuted ? MakeColor(0.96f, 0.34f, 0.40f, alpha) : PrimaryText(0.95f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
}

void DynamicIslandApp::DrawBrightnessHudContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;
    float lvl = ClampF(m_springBrightVal.value, 0.0f, 1.0f);
    DrawSunIcon(pillRect.left + 24.0f, cy, lvl, alpha);

    float barL = pillRect.left + 48.0f, barR = pillRect.right - 56.0f, barH = 7.5f;
    D2D1_ROUNDED_RECT bgRR = { { barL, cy - barH * 0.5f, barR, cy + barH * 0.5f }, barH * 0.5f, barH * 0.5f };
    D2D1_COLOR_F bg = SurfaceFill(0.14f, 0.12f, alpha);
    ID2D1SolidColorBrush* b = GetSolidBrush(bg);
    if (b) m_rt->FillRoundedRectangle(&bgRR, b);

    if (lvl > 0.005f) {
        float fillR = LerpF(barL + barH, barR, lvl);
        D2D1_ROUNDED_RECT fgRR = { { barL, cy - barH * 0.5f, fillR, cy + barH * 0.5f }, barH * 0.5f, barH * 0.5f };
        if (auto* fg = GetLinearGradBrush2(MakeColor(1.0f, 0.78f, 0.22f, alpha), MakeColor(0.98f, 0.52f, 0.12f, alpha), { barL, cy }, { barR, cy })) {
            m_rt->FillRoundedRectangle(&fgRR, fg);
        }
    }

    wchar_t buf[16]; swprintf_s(buf, L"%d%%", static_cast<int>(roundf(lvl * 100.0f)));
    DrawTextAligned(buf, m_fmtHud.Get(), { barR + 4.0f, pillRect.top, pillRect.right - 13.0f, pillRect.bottom }, PrimaryText(0.95f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
}

void DynamicIslandApp::DrawKeyboardLayoutContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;
    D2D1_RECT_F br = { pillRect.left + 10.0f, cy - 12.0f, pillRect.left + 44.0f, cy + 12.0f };
    D2D1_ROUNDED_RECT rr = { br, 8.0f, 8.0f };
    if (auto* bb = GetLinearGradBrush2(WithAlpha(m_palette.primary, alpha), WithAlpha(m_palette.secondary, alpha), { br.left, br.top }, { br.right, br.bottom })) {
        m_rt->FillRoundedRectangle(&rr, bb);
    }
    DrawTextAligned(m_layoutCode.c_str(), m_fmtBadge.Get(), br, MakeColor(1, 1, 1, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    DrawTextAligned(m_layoutName.c_str(), m_fmtTitle.Get(), { br.right + 11.0f, pillRect.top, pillRect.right - 14.0f, pillRect.bottom }, PrimaryText(0.95f * alpha));
}

void DynamicIslandApp::DrawLockKeyContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;
    D2D1_COLOR_F scCol = m_lockOn ? MakeColor(0.16f, 0.86f, 0.52f, alpha) : SecondaryText(alpha);

    D2D1_RECT_F kr = { pillRect.left + 12.0f, cy - 11.5f, pillRect.left + 38.0f, cy + 11.5f };
    D2D1_ROUNDED_RECT krr = { kr, 6.5f, 6.5f };
    D2D1_COLOR_F bg = WithAlpha(scCol, (m_lockOn ? 0.22f : 0.14f) * alpha);
    ID2D1SolidColorBrush* bb = GetSolidBrush(bg);
    ID2D1SolidColorBrush* rb = GetSolidBrush(scCol);
    if (bb) m_rt->FillRoundedRectangle(&krr, bb);
    if (rb) {
        m_rt->DrawRoundedRectangle(&krr, rb, 1.3f, nullptr);
        float kx = (kr.left + kr.right) * 0.5f;
        if (m_lockName.find(L"Num") != std::wstring::npos) {
            DrawTextAligned(L"123", m_fmtSmall.Get(), kr, scCol, DWRITE_TEXT_ALIGNMENT_CENTER);
        } else if (m_lockName.find(L"Scroll") != std::wstring::npos) {
            m_rt->DrawLine({ kx, cy - 4.5f }, { kx, cy + 4.0f }, rb, 1.6f, m_roundStroke.Get());
            m_rt->DrawLine({ kx, cy + 4.2f }, { kx - 3.2f, cy + 0.8f }, rb, 1.6f, m_roundStroke.Get());
            m_rt->DrawLine({ kx, cy + 4.2f }, { kx + 3.2f, cy + 0.8f }, rb, 1.6f, m_roundStroke.Get());
        } else {
            m_rt->DrawLine({ kx, cy - 4.5f }, { kx - 3.6f, cy + 0.5f }, rb, 1.6f, m_roundStroke.Get());
            m_rt->DrawLine({ kx, cy - 4.5f }, { kx + 3.6f, cy + 0.5f }, rb, 1.6f, m_roundStroke.Get());
            m_rt->DrawLine({ kx - 3.2f, cy + 4.2f }, { kx + 3.2f, cy + 4.2f }, rb, 1.6f, m_roundStroke.Get());
        }
    }

    DrawTextAligned(m_lockName.c_str(), m_fmtTitle.Get(), { kr.right + 10.0f, pillRect.top, pillRect.right - 56.0f, pillRect.bottom }, PrimaryText(0.95f * alpha));

    D2D1_RECT_F sr = { pillRect.right - 54.0f, cy - 10.5f, pillRect.right - 12.0f, cy + 10.5f };
    D2D1_ROUNDED_RECT srr = { sr, 10.5f, 10.5f };
    if (auto* sb2 = GetSolidBrush(bg)) m_rt->FillRoundedRectangle(&srr, sb2);
    DrawTextAligned(m_lockOn ? LText(L"ON", L"ВКЛ") : LText(L"OFF", L"ВЫКЛ"), m_fmtSmall.Get(), sr, scCol, DWRITE_TEXT_ALIGNMENT_CENTER);
}

void DynamicIslandApp::DrawPrivacyToastContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f, ix = pillRect.left + 27.0f;
    D2D1_COLOR_F col = (m_privacyIsMicMuteToast && m_micMuted) ? MakeColor(0.96f, 0.32f, 0.38f, alpha)
                     : (m_camActive && !m_privacyIsMicMuteToast ? MakeColor(0.16f, 0.88f, 0.48f, alpha) : MakeColor(1.0f, 0.58f, 0.14f, alpha));
    D2D1_COLOR_F bg = WithAlpha(col, 0.20f * alpha);
    ID2D1SolidColorBrush* b = GetSolidBrush(bg);
    if (b) { D2D1_ELLIPSE el = { { ix, cy }, 16.5f, 16.5f }; m_rt->FillEllipse(&el, b); }
    if (m_camActive && !m_privacyIsMicMuteToast && !m_micActive) DrawCameraIcon(ix, cy, 1.0f, col);
    else DrawMicIcon(ix, cy, 1.0f, m_micMuted, col);

    DrawTextAligned(m_privacyTitle.c_str(), m_fmtTitle.Get(), { ix + 24.0f, pillRect.top + 8.0f, pillRect.right - 16.0f, cy + 1.0f }, PrimaryText(0.96f * alpha));
    DrawTextAligned(m_privacySub.c_str(), m_fmtSubtitle.Get(), { ix + 24.0f, cy - 1.0f, pillRect.right - 16.0f, pillRect.bottom - 8.0f }, SecondaryText(0.88f * alpha));
}

void DynamicIslandApp::DrawBluetoothToastContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f, ix = pillRect.left + 29.0f;
    D2D1_COLOR_F col = m_btConnected ? MakeColor(0.24f, 0.62f, 1.0f, alpha) : SecondaryText(alpha);
    if (m_btConnected) {
        float pulse = 0.5f + 0.5f * sinf(m_elapsedTime * 4.5f);
        D2D1_COLOR_F ringC = WithAlpha(col, (0.28f - 0.16f * pulse) * alpha);
        ID2D1SolidColorBrush* prb = GetSolidBrush(ringC);
        if (prb) { D2D1_ELLIPSE pel = { { ix, cy }, 17.5f + 3.5f * pulse, 17.5f + 3.5f * pulse }; m_rt->DrawEllipse(&pel, prb, 1.4f, nullptr); }
    }
    D2D1_COLOR_F bg = WithAlpha(col, 0.22f * alpha);
    ID2D1SolidColorBrush* b = GetSolidBrush(bg);
    if (b) { D2D1_ELLIPSE el = { { ix, cy }, 17.5f, 17.5f }; m_rt->FillEllipse(&el, b); }
    DrawBluetoothIcon(ix, cy, 1.0f, col);

    bool showRing = (m_btConnected && m_btBattery >= 0 && m_btBattery <= 100);
    float tr = showRing ? (pillRect.right - 56.0f) : (pillRect.right - 18.0f);
    DrawTextAligned(m_btName.c_str(), m_fmtTitle.Get(), { ix + 26.0f, pillRect.top + 9.0f, tr, cy + 1.0f }, PrimaryText(0.96f * alpha));
    wchar_t btSub[64];
    if (m_btConnected) {
        if (showRing) swprintf_s(btSub, LText(L"Connected • %d%%", L"Подключено • %d%%"), m_btBattery);
        else wcscpy_s(btSub, LText(L"Bluetooth connected", L"Подключено по Bluetooth"));
    } else {
        wcscpy_s(btSub, LText(L"Off", L"Отключено"));
    }
    DrawTextAligned(btSub, m_fmtSubtitle.Get(), { ix + 26.0f, cy - 1.0f, tr, pillRect.bottom - 9.0f }, SecondaryText(0.88f * alpha));

    if (showRing) {
        float rx = pillRect.right - 29.0f;
        D2D1_COLOR_F rc = (m_btBattery > 40) ? MakeColor(0.18f, 0.88f, 0.50f) : (m_btBattery > 20 ? MakeColor(1.0f, 0.72f, 0.20f) : MakeColor(0.96f, 0.30f, 0.36f));
        DrawCircularRing(rx, cy, 14.5f, static_cast<float>(m_btBattery) / 100.0f, rc, alpha);
        wchar_t bb[12]; swprintf_s(bb, L"%d", m_btBattery);
        DrawTextAligned(bb, m_fmtSmall.Get(), { rx - 14.0f, cy - 10.0f, rx + 14.0f, cy + 10.0f }, PrimaryText(0.95f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }
}

void DynamicIslandApp::DrawUsbToastContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f, ix = pillRect.left + 29.0f;
    D2D1_COLOR_F col = m_usbInserted ? MakeColor(0.16f, 0.86f, 0.60f, alpha) : SecondaryText(alpha);
    D2D1_COLOR_F bg = WithAlpha(col, 0.20f * alpha);
    ID2D1SolidColorBrush* b = GetSolidBrush(bg);
    if (b) { D2D1_ELLIPSE el = { { ix, cy }, 17.5f, 17.5f }; m_rt->FillEllipse(&el, b); }
    DrawUsbIcon(ix, cy, 1.0f, col);

    bool showBtns = m_usbInserted && !m_usbDrivePath.empty();
    float textR = showBtns ? (pillRect.right - 184.0f) : (pillRect.right - 16.0f);
    DrawTextAligned(m_usbTitle.c_str(), m_fmtTitle.Get(), { ix + 25.0f, pillRect.top + 9.0f, textR, cy + 1.0f }, PrimaryText(0.96f * alpha));
    DrawTextAligned(m_usbSub.c_str(), m_fmtSubtitle.Get(), { ix + 25.0f, cy - 1.0f, textR, pillRect.bottom - 9.0f }, SecondaryText(0.88f * alpha));

    if (showBtns) {
        auto isHov = [&](const D2D1_RECT_F& r) -> bool {
            return m_isHovered && m_rawMouseDipX >= r.left && m_rawMouseDipX <= r.right &&
                   m_rawMouseDipY >= r.top && m_rawMouseDipY <= r.bottom;
        };
        D2D1_RECT_F openR  = { pillRect.right - 178.0f, cy - 14.0f, pillRect.right - 104.0f, cy + 14.0f };
        D2D1_RECT_F ejectR = { pillRect.right - 98.0f,  cy - 14.0f, pillRect.right - 14.0f,  cy + 14.0f };
        bool hO = isHov(openR), hE = isHov(ejectR);

        D2D1_ROUNDED_RECT orr = { openR, 14.0f, 14.0f };
        D2D1_COLOR_F obg = MakeColor(0.16f, 0.86f, 0.60f, (hO ? 0.34f : 0.22f) * alpha);
        ID2D1SolidColorBrush* ob = GetSolidBrush(obg);
        if (ob) m_rt->FillRoundedRectangle(&orr, ob);
        DrawTextAligned(LText(L"Open", L"Открыть"), m_fmtSmall.Get(), openR, MakeColor(0.24f, 0.94f, 0.68f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

        D2D1_ROUNDED_RECT err = { ejectR, 14.0f, 14.0f };
        D2D1_COLOR_F ebg = hE ? MakeColor(1.0f, 0.66f, 0.20f, 0.30f * alpha) : SurfaceFill(0.12f, 0.10f, alpha);
        ID2D1SolidColorBrush* eb = GetSolidBrush(ebg);
        if (eb) m_rt->FillRoundedRectangle(&err, eb);
        DrawTextAligned(LText(L"⏏ Eject", L"⏏ Извлечь"), m_fmtSmall.Get(), ejectR, hE ? MakeColor(1.0f, 0.78f, 0.32f, alpha) : PrimaryText(0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }
}

void DynamicIslandApp::DrawBatteryToastContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;
    DrawBatteryGlyph(pillRect.left + 32.0f, cy, static_cast<float>(m_batteryPercent) / 100.0f, m_isCharging, alpha);
    DrawTextAligned(m_batTitle.c_str(), m_fmtTitle.Get(), { pillRect.left + 62.0f, pillRect.top + 9.0f, pillRect.right - 58.0f, cy + 1.0f }, PrimaryText(0.96f * alpha));
    DrawTextAligned(m_batSub.c_str(), m_fmtSubtitle.Get(), { pillRect.left + 62.0f, cy - 1.0f, pillRect.right - 58.0f, pillRect.bottom - 9.0f }, SecondaryText(0.88f * alpha));
    wchar_t pb[16]; swprintf_s(pb, L"%d%%", m_batteryPercent);
    D2D1_COLOR_F pc = m_isCharging ? MakeColor(0.18f, 0.88f, 0.50f, alpha)
                    : (m_batteryPercent <= 15 ? MakeColor(0.98f, 0.32f, 0.38f, alpha) : PrimaryText(0.95f * alpha));
    DrawTextAligned(pb, m_fmtTitle.Get(), { pillRect.right - 58.0f, pillRect.top, pillRect.right - 16.0f, pillRect.bottom }, pc, DWRITE_TEXT_ALIGNMENT_TRAILING);
}

void DynamicIslandApp::DrawDownloadToastContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;
    float ix = pillRect.left + 30.0f;
    D2D1_COLOR_F col = MakeColor(0.18f, 0.90f, 0.56f, alpha);
    D2D1_COLOR_F bg = WithAlpha(col, 0.20f * alpha);
    ID2D1SolidColorBrush* bb = GetSolidBrush(bg);
    ID2D1SolidColorBrush* ib = GetSolidBrush(col);
    if (bb) { D2D1_ELLIPSE el = { { ix, cy }, 17.5f, 17.5f }; m_rt->FillEllipse(&el, bb); }
    if (ib) {
        // Download arrow + tray glyph
        m_rt->DrawLine({ ix, cy - 7.0f }, { ix, cy + 3.0f }, ib, 2.1f, m_roundStroke.Get());
        m_rt->DrawLine({ ix, cy + 3.2f }, { ix - 4.4f, cy - 1.2f }, ib, 2.1f, m_roundStroke.Get());
        m_rt->DrawLine({ ix, cy + 3.2f }, { ix + 4.4f, cy - 1.2f }, ib, 2.1f, m_roundStroke.Get());
        m_rt->DrawLine({ ix - 6.0f, cy + 7.0f }, { ix + 6.0f, cy + 7.0f }, ib, 2.1f, m_roundStroke.Get());
    }

    float textR = pillRect.right - 174.0f;
    DrawTextAligned(m_doneDlName.empty() ? LText(L"Download Complete", L"Файл загружен") : m_doneDlName.c_str(),
                    m_fmtTitle.Get(), { ix + 25.0f, pillRect.top + 10.0f, textR, cy + 1.0f }, PrimaryText(0.96f * alpha));

    wchar_t sub[64];
    if (m_doneDlBytes >= 1024ULL * 1024ULL * 1024ULL) {
        swprintf_s(sub, LText(L"%.2f GB • Downloads", L"%.2f ГБ • Загрузки"), static_cast<double>(m_doneDlBytes) / 1073741824.0);
    } else if (m_doneDlBytes >= 1024ULL * 1024ULL) {
        swprintf_s(sub, LText(L"%.1f MB • Downloads", L"%.1f МБ • Загрузки"), static_cast<double>(m_doneDlBytes) / 1048576.0);
    } else if (m_doneDlBytes >= 1024ULL) {
        swprintf_s(sub, LText(L"%.0f KB • Downloads", L"%.0f КБ • Загрузки"), static_cast<double>(m_doneDlBytes) / 1024.0);
    } else {
        wcscpy_s(sub, LText(L"Download finished", L"Загрузка завершена"));
    }
    DrawTextAligned(sub, m_fmtSubtitle.Get(), { ix + 25.0f, cy - 1.0f, textR, pillRect.bottom - 10.0f }, SecondaryText(0.88f * alpha));

    auto isHov = [&](const D2D1_RECT_F& r) -> bool {
        return m_isHovered && m_rawMouseDipX >= r.left && m_rawMouseDipX <= r.right &&
               m_rawMouseDipY >= r.top && m_rawMouseDipY <= r.bottom;
    };
    D2D1_RECT_F openR   = { pillRect.right - 168.0f, cy - 14.0f, pillRect.right - 94.0f, cy + 14.0f };
    D2D1_RECT_F folderR = { pillRect.right - 88.0f,  cy - 14.0f, pillRect.right - 14.0f, cy + 14.0f };
    bool hO = isHov(openR), hF = isHov(folderR);

    D2D1_ROUNDED_RECT orr = { openR, 14.0f, 14.0f };
    D2D1_COLOR_F obg = MakeColor(0.18f, 0.90f, 0.56f, (hO ? 0.34f : 0.22f) * alpha);
    ID2D1SolidColorBrush* ob = GetSolidBrush(obg);
    if (ob) m_rt->FillRoundedRectangle(&orr, ob);
    DrawTextAligned(LText(L"Open", L"Открыть"), m_fmtSmall.Get(), openR, MakeColor(0.24f, 0.96f, 0.66f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

    D2D1_ROUNDED_RECT frr = { folderR, 14.0f, 14.0f };
    D2D1_COLOR_F fbg = SurfaceFill(hF ? 0.18f : 0.11f, hF ? 0.16f : 0.09f, alpha);
    ID2D1SolidColorBrush* fb = GetSolidBrush(fbg);
    if (fb) m_rt->FillRoundedRectangle(&frr, fb);
    DrawTextAligned(LText(L"📁 Folder", L"📁 Папка"), m_fmtSmall.Get(), folderR, PrimaryText(0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
}

void DynamicIslandApp::DrawSimpleToastContent(const D2D1_RECT_F& pillRect, const wchar_t* title, const wchar_t* sub,
                                              const D2D1_COLOR_F& col, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f, ix = pillRect.left + 26.0f;
    D2D1_COLOR_F bg = WithAlpha(col, 0.22f * alpha);
    ID2D1SolidColorBrush* b = GetSolidBrush(bg);
    D2D1_COLOR_F cc = WithAlpha(col, alpha);
    ID2D1SolidColorBrush* c = GetSolidBrush(cc);
    if (b) { D2D1_ELLIPSE el = { { ix, cy }, 14.0f, 14.0f }; m_rt->FillEllipse(&el, b); }
    if (c) { D2D1_ELLIPSE d = { { ix, cy }, 5.0f, 5.0f }; m_rt->FillEllipse(&d, c); }
    DrawTextAligned(title, m_fmtTitle.Get(), { ix + 22.0f, pillRect.top + 7.0f, pillRect.right - 16.0f, cy + 1.0f }, PrimaryText(0.96f * alpha));
    DrawTextAligned(sub, m_fmtSubtitle.Get(), { ix + 22.0f, cy - 1.0f, pillRect.right - 16.0f, pillRect.bottom - 7.0f }, SecondaryText(0.86f * alpha));
}

ID2D1Bitmap* DynamicIslandApp::GetNotifIconBitmap(const ToastNotificationData& nf) {
    if (!m_rt || nf.iconPbgra.empty() || nf.iconW <= 0 || nf.iconH <= 0) return nullptr;
    std::wstring key = nf.appName.empty() ? L"app" : nf.appName;
    auto it = m_notifIconCache.find(key);
    if (it != m_notifIconCache.end() && it->second) return it->second.Get();

    D2D1_BITMAP_PROPERTIES props = {};
    props.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
    props.pixelFormat.alphaMode = D2D1_ALPHA_MODE_PREMULTIPLIED;
    props.dpiX = 96.0f; props.dpiY = 96.0f;
    ComPtr<ID2D1Bitmap> bmp;
    D2D1_SIZE_U sz = { static_cast<UINT32>(nf.iconW), static_cast<UINT32>(nf.iconH) };
    if (SUCCEEDED(m_rt->CreateBitmap(sz, nf.iconPbgra.data(), static_cast<UINT32>(nf.iconW * 4), &props, bmp.Put())) && bmp) {
        if (m_notifIconCache.size() > 32) m_notifIconCache.clear();
        ID2D1Bitmap* raw = bmp.Get();
        m_notifIconCache[key] = std::move(bmp);
        return raw;
    }
    return nullptr;
}

void DynamicIslandApp::DrawNotifAppIcon(const ToastNotificationData& nf, const D2D1_RECT_F& rect, float radius, float alpha) {
    ID2D1Bitmap* bmp = GetNotifIconBitmap(nf);
    if (bmp) {
        DrawBitmapFitRounded(bmp, rect, radius, alpha);
        return;
    }
    // Clean monogram fallback badge with deterministic per-app accent color
    float cx = (rect.left + rect.right) * 0.5f, cy = (rect.top + rect.bottom) * 0.5f;
    float r = std::min<float>(rect.right - rect.left, rect.bottom - rect.top) * 0.5f;
    static const D2D1_COLOR_F kMonogramCols[6] = {
        MakeColor(0.24f, 0.72f, 1.00f), MakeColor(0.20f, 0.88f, 0.58f),
        MakeColor(0.68f, 0.46f, 1.00f), MakeColor(1.00f, 0.68f, 0.22f),
        MakeColor(0.96f, 0.36f, 0.54f), MakeColor(0.18f, 0.84f, 0.84f)
    };
    size_t h = 0;
    for (wchar_t c : nf.appName) h = h * 31 + static_cast<size_t>(c);
    D2D1_COLOR_F col = kMonogramCols[h % 6];
    D2D1_COLOR_F bg = WithAlpha(col, 0.24f * alpha);
    ID2D1SolidColorBrush* bb = GetSolidBrush(bg);
    if (bb) { D2D1_ELLIPSE el = { { cx, cy }, r, r }; m_rt->FillEllipse(&el, bb); }
    wchar_t ch[2] = { nf.appName.empty() ? L'•' : nf.appName[0], L'\0' };
    CharUpperBuffW(ch, 1);
    DrawTextAligned(ch, m_fmtHud.Get(), rect, WithAlpha(col, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
}

void DynamicIslandApp::DrawNotificationToastContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;
    float ix = pillRect.left + 28.0f;

    // Real App Icon (32x32 rounded) or colored monogram fallback
    D2D1_RECT_F iconR = { ix - 16.0f, cy - 16.0f, ix + 16.0f, cy + 16.0f };
    DrawNotifAppIcon(m_notifData, iconR, 8.0f, alpha);

    // Right [Перейти] pill button (opens full notification popup on Shelf)
    D2D1_RECT_F openBtn = { pillRect.right - 84.0f, cy - 14.0f, pillRect.right - 14.0f, cy + 14.0f };
    {
        bool hov = m_isHovered && m_rawMouseDipX >= openBtn.left && m_rawMouseDipX <= openBtn.right &&
                   m_rawMouseDipY >= openBtn.top && m_rawMouseDipY <= openBtn.bottom;
        D2D1_ROUNDED_RECT rr = { openBtn, 12.0f, 12.0f };
        D2D1_COLOR_F bbg = WithAlpha(m_palette.primary, (hov ? 0.36f : 0.24f) * alpha);
        ID2D1SolidColorBrush* ob = GetSolidBrush(bbg);
        if (ob) m_rt->FillRoundedRectangle(&rr, ob);
        DrawTextAligned(LText(L"View", L"Перейти"), m_fmtSmall.Get(), openBtn, WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    float txtL = ix + 24.0f, txtR = openBtn.left - 8.0f;
    DrawTextAligned(m_notifData.appName.c_str(), m_fmtSmall.Get(), { txtL, pillRect.top + 6.0f, txtR, pillRect.top + 19.0f }, WithAlpha(m_palette.primary, 0.92f * alpha));
    DrawTextAligned(m_notifData.title.c_str(), m_fmtHud.Get(), { txtL, pillRect.top + 20.0f, txtR, pillRect.top + 39.0f }, PrimaryText(0.97f * alpha));
    if (!m_notifData.body.empty()) {
        DrawTextAligned(m_notifData.body.c_str(), m_fmtSmall.Get(), { txtL, pillRect.top + 39.0f, txtR, pillRect.bottom - 7.0f }, SecondaryText(0.86f * alpha));
    }
}

void DynamicIslandApp::DrawBitmapFitRounded(ID2D1Bitmap* bmp, const D2D1_RECT_F& box, float radius, float alpha) {
    if (!bmp) return;
    D2D1_SIZE_F sz = bmp->GetSize();
    float bw = box.right - box.left, bh = box.bottom - box.top;
    if (sz.width < 1.0f || sz.height < 1.0f || bw < 2.0f || bh < 2.0f) return;

    float scale = (bw / sz.width < bh / sz.height) ? (bw / sz.width) : (bh / sz.height);
    float dw = sz.width * scale, dh = sz.height * scale;
    float cx = (box.left + box.right) * 0.5f, cy = (box.top + box.bottom) * 0.5f;
    D2D1_RECT_F dst = { cx - dw * 0.5f, cy - dh * 0.5f, cx + dw * 0.5f, cy + dh * 0.5f };

    D2D1_ROUNDED_RECT rr = { dst, radius, radius };
    ComPtr<ID2D1RoundedRectangleGeometry> cg;
    m_d2dFactory->CreateRoundedRectangleGeometry(&rr, cg.Put());
    if (cg) {
        ComPtr<ID2D1Layer> lyr;
        m_rt->CreateLayer(nullptr, lyr.Put());
        if (lyr) {
            D2D1_LAYER_PARAMETERS lp = {};
            lp.contentBounds = dst; lp.geometricMask = cg.Get();
            lp.maskAntialiasMode = D2D1_ANTIALIAS_MODE_PER_PRIMITIVE;
            lp.maskTransform = MatrixIdentity(); lp.opacity = alpha;
            m_rt->PushLayer(&lp, lyr.Get());
            m_rt->DrawBitmap(bmp, &dst, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
            m_rt->PopLayer();
            return;
        }
    }
    m_rt->DrawBitmap(bmp, &dst, alpha, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
}

void DynamicIslandApp::DrawScreenshotToastContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;
    D2D1_RECT_F thumbBox = { pillRect.left + 12.0f, cy - 18.0f, pillRect.left + 64.0f, cy + 18.0f };
    {
        D2D1_ROUNDED_RECT bg = { thumbBox, 7.0f, 7.0f };
        D2D1_COLOR_F bc = SurfaceFill(0.12f, 0.10f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bc);
        if (b) m_rt->FillRoundedRectangle(&bg, b);
    }
    if (!m_shotHistory.empty() && m_shotHistory[0].bmp) {
        DrawBitmapFitRounded(m_shotHistory[0].bmp.Get(), thumbBox, 6.0f, alpha);
    }

    D2D1_RECT_F editBtn = { pillRect.right - 200.0f, cy - 13.0f, pillRect.right - 122.0f, cy + 13.0f };
    {
        bool hov = m_isHovered && m_rawMouseDipX >= editBtn.left && m_rawMouseDipX <= editBtn.right && m_rawMouseDipY >= editBtn.top && m_rawMouseDipY <= editBtn.bottom;
        D2D1_ROUNDED_RECT rr = { editBtn, 11.0f, 11.0f };
        D2D1_COLOR_F bg = WithAlpha(m_palette.primary, (hov ? 0.36f : 0.24f) * alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(LText(L"✎ Edit", L"✎ Редактор"), m_fmtSmall.Get(), editBtn, WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    D2D1_RECT_F shelfBtn = { pillRect.right - 118.0f, cy - 13.0f, pillRect.right - 64.0f, cy + 13.0f };
    {
        bool hov = m_isHovered && m_rawMouseDipX >= shelfBtn.left && m_rawMouseDipX <= shelfBtn.right && m_rawMouseDipY >= shelfBtn.top && m_rawMouseDipY <= shelfBtn.bottom;
        D2D1_ROUNDED_RECT rr = { shelfBtn, 11.0f, 11.0f };
        D2D1_COLOR_F bg = SurfaceFill(hov ? 0.20f : 0.13f, hov ? 0.16f : 0.10f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(LText(L"Shelf", L"Полка"), m_fmtSmall.Get(), shelfBtn, PrimaryText(0.94f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    D2D1_RECT_F saveBtn = { pillRect.right - 60.0f, cy - 13.0f, pillRect.right - 14.0f, cy + 13.0f };
    {
        bool hov = m_isHovered && m_rawMouseDipX >= saveBtn.left && m_rawMouseDipX <= saveBtn.right && m_rawMouseDipY >= saveBtn.top && m_rawMouseDipY <= saveBtn.bottom;
        D2D1_ROUNDED_RECT rr = { saveBtn, 11.0f, 11.0f };
        D2D1_COLOR_F bg = MakeColor(0.18f, 0.86f, 0.56f, (hov ? 0.38f : 0.26f) * alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(L"PNG", m_fmtSmall.Get(), saveBtn, MakeColor(0.24f, 0.92f, 0.60f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    wchar_t sub[64] = {};
    wcscpy_s(sub, LText(L"Alt+Shift+E — Editor", L"Alt+Shift+E — редактор"));
    if (!m_shotHistory.empty()) {
        swprintf_s(sub, L"%d×%d • Alt+Shift+E", m_shotHistory[0].w, m_shotHistory[0].h);
    }
    DrawTextAligned(LText(L"Screenshot Ready", L"Скриншот готов"), m_fmtTitle.Get(), { thumbBox.right + 10.0f, pillRect.top + 9.0f, editBtn.left - 6.0f, cy + 1.0f }, PrimaryText(0.96f * alpha));
    DrawTextAligned(sub, m_fmtSmall.Get(), { thumbBox.right + 10.0f, cy, editBtn.left - 6.0f, pillRect.bottom - 9.0f }, SecondaryText(0.86f * alpha));
}

void DynamicIslandApp::DrawColorPickerContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;
    float ix = pillRect.left + 26.0f;

    // Live color swatch circle with crisp white rim
    D2D1_COLOR_F swCol = WithAlpha(m_pickedColor, alpha);
    ID2D1SolidColorBrush* sb = GetSolidBrush(swCol);
    if (sb) { D2D1_ELLIPSE el = { { ix, cy }, 13.0f, 13.0f }; m_rt->FillEllipse(&el, sb); }
    D2D1_COLOR_F rim = MakeColor(1.0f, 1.0f, 1.0f, 0.85f * alpha);
    ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
    if (rb) { D2D1_ELLIPSE el = { { ix, cy }, 13.0f, 13.0f }; m_rt->DrawEllipse(&el, rb, 1.8f, nullptr); }

    DrawTextAligned(m_pickedHex.c_str(), m_fmtTitle.Get(), { ix + 22.0f, pillRect.top + 6.0f, pillRect.right - 14.0f, cy + 2.0f }, PrimaryText(0.98f * alpha));
    DrawTextAligned(LText(L"LMB — copy • RMB — cancel", L"ЛКМ — копировать • ПКМ — выход"), m_fmtSmall.Get(), { ix + 22.0f, cy, pillRect.right - 14.0f, pillRect.bottom - 6.0f }, SecondaryText(0.82f * alpha));
}

void DynamicIslandApp::DrawVeilToastContent(const D2D1_RECT_F& pillRect, float alpha) {
    float cy = (pillRect.top + pillRect.bottom) * 0.5f;
    float ix = pillRect.left + 30.0f;
    float pulse = 0.78f + 0.22f * sinf(m_elapsedTime * 5.0f);

    D2D1_COLOR_F col = m_veilToastConnected
        ? MakeColor(0.18f, 0.92f, 0.56f, alpha)
        : (m_veilSnap.trafficBlocked ? MakeColor(0.98f, 0.36f, 0.40f, alpha) : MakeColor(0.66f, 0.72f, 0.84f, alpha));
    D2D1_COLOR_F halo = WithAlpha(col, (m_veilToastConnected ? 0.24f * pulse : 0.16f) * alpha);
    ID2D1SolidColorBrush* hb = GetSolidBrush(halo);
    if (hb) { D2D1_ELLIPSE el = { { ix, cy }, 16.5f, 16.5f }; m_rt->FillEllipse(&el, hb); }
    if (m_veilToastConnected && m_veilSnap.hasActiveServer && !m_veilSnap.activeServer.countryCode.empty()) {
        DrawCountryFlag({ ix - 13.0f, cy - 13.0f, ix + 13.0f, cy + 13.0f }, m_veilSnap.activeServer.countryCode, alpha);
    } else {
        DrawShieldIcon(ix, cy, 1.05f, col);
    }

    D2D1_RECT_F btnR = { pillRect.right - 74.0f, cy - 13.0f, pillRect.right - 12.0f, cy + 13.0f };
    {
        bool hov = m_isHovered && m_rawMouseDipX >= btnR.left && m_rawMouseDipX <= btnR.right &&
                   m_rawMouseDipY >= btnR.top && m_rawMouseDipY <= btnR.bottom;
        D2D1_ROUNDED_RECT rr = { btnR, 13.0f, 13.0f };
        D2D1_COLOR_F bg = WithAlpha(col, (hov ? 0.34f : 0.20f) * alpha);
        ID2D1SolidColorBrush* bb = GetSolidBrush(bg);
        if (bb) m_rt->FillRoundedRectangle(&rr, bb);
        DrawTextAligned(L"Veil", m_fmtSmall.Get(), btnR, col, DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    DrawTextAligned(m_veilToastTitle.c_str(), m_fmtTitle.Get(), { ix + 24.0f, pillRect.top + 8.0f, btnR.left - 8.0f, cy + 1.0f }, PrimaryText(0.98f * alpha));
    DrawTextAligned(m_veilToastSub.c_str(), m_fmtSubtitle.Get(), { ix + 24.0f, cy - 1.0f, btnR.left - 8.0f, pillRect.bottom - 8.0f }, SecondaryText(0.86f * alpha));
}

// ============================================================================
// Expanded Multi-Tab Dynamic Island + ⚙ Settings Panel
// ============================================================================
void DynamicIslandApp::SwitchExpandedTab(ExpandedTab newTab) {
    if (newTab == m_activeTab) return;
    m_idleSlotMenuIdx = -1;
    m_openNotifIdx = -1;
    if (m_weatherCityPickerOpen) CloseCityPicker();
    if (m_calPopupOpen) CloseCalendarPopup();
    if (m_shelfTranslateOpen) CloseTranslatorModal();
    if (m_veilSearchFocused) SetVeilSearchFocus(false);
    m_timerPopupOpen = false;
    m_appAddMenuOpen = false;
    if (newTab == ExpandedTab::Audio) RefreshAudioMixerAndDevices();
    ExpandedTab oldTab = m_activeTab;
    m_prevTab = oldTab;
    m_activeTab = newTab;
    g_veilFastPoll.store(m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Veil);
    if (newTab == ExpandedTab::Veil) {
        g_veilRefreshNow.store(true);
        if (g_veilWakeEvent) SetEvent(g_veilWakeEvent);
    }
    m_tabAnimDir = (static_cast<int>(newTab) > static_cast<int>(oldTab)) ? 1.0f : -1.0f;

    if (m_prefs.tabAnimStyle == 3 || m_state != IslandState::Expanded) {
        m_springTabAnim.Snap(1.0f);
    } else {
        m_springTabAnim.value = 0.0f;
        m_springTabAnim.target = 1.0f;
        m_springTabAnim.velocity = 0.6f;
    }
}

void DynamicIslandApp::DrawSingleExpandedTab(ExpandedTab tab, const D2D1_RECT_F& pillRect, float alpha) {
    if (alpha <= 0.01f) return;
    switch (tab) {
        case ExpandedTab::Media:    DrawTabMedia(pillRect, alpha); break;
        case ExpandedTab::Weather:  DrawTabWeather(pillRect, alpha); break;
        case ExpandedTab::System:   DrawTabSystem(pillRect, alpha); break;
        case ExpandedTab::Audio:    DrawTabAudio(pillRect, alpha); break;
        case ExpandedTab::Monitor:  DrawTabMonitor(pillRect, alpha); break;
        case ExpandedTab::Shelf:    DrawTabShelf(pillRect, alpha); break;
        case ExpandedTab::Veil:     DrawTabVeil(pillRect, alpha); break;
        case ExpandedTab::Settings: DrawTabSettings(pillRect, alpha); break;
    }
}

void DynamicIslandApp::DrawExpandedContent(const D2D1_RECT_F& pillRect, float alpha) {
    DrawExpandedHeader(pillRect, alpha);

    // Subtle header separator hairline
    D2D1_COLOR_F sepCol = SurfaceFill(0.10f, 0.10f, alpha);
    ID2D1SolidColorBrush* sb = GetSolidBrush(sepCol);
    if (sb) m_rt->DrawLine({ pillRect.left + 16.0f, pillRect.top + 42.0f }, { pillRect.right - 16.0f, pillRect.top + 42.0f }, sb, 1.0f);

    float t = m_springTabAnim.value;
    bool animating = (m_prefs.tabAnimStyle != 3) && (m_prevTab != m_activeTab) && (fabsf(1.0f - t) > 0.004f || fabsf(m_springTabAnim.velocity) > 0.02f);

    if (!animating) {
        DrawSingleExpandedTab(m_activeTab, pillRect, alpha);
        return;
    }

    D2D1_RECT_F bodyClip = { pillRect.left + 2.0f, pillRect.top + 43.0f, pillRect.right - 2.0f, pillRect.bottom - 2.0f };
    m_rt->PushAxisAlignedClip(bodyClip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

    D2D1_MATRIX_3X2_F savedMat = MatrixIdentity();
    m_rt->GetTransform(&savedMat);

    float t01 = ClampF(t, 0.0f, 1.0f);
    float pillW = pillRect.right - pillRect.left;
    float pillH = bodyClip.bottom - bodyClip.top;
    float cx = (bodyClip.left + bodyClip.right) * 0.5f;
    float cy = (bodyClip.top + bodyClip.bottom) * 0.5f;

    // Settings (⚙) ALWAYS slides cleanly from the TOP (down on open, up on close)!
    if (m_activeTab == ExpandedTab::Settings || m_prevTab == ExpandedTab::Settings) {
        float oldAlpha = alpha * powf(1.0f - t01, 1.45f);
        float newAlpha = alpha * ClampF(t01 * 1.25f, 0.0f, 1.0f);
        if (m_activeTab == ExpandedTab::Settings) {
            if (oldAlpha > 0.01f) {
                m_rt->SetTransform(savedMat);
                DrawSingleExpandedTab(m_prevTab, pillRect, oldAlpha);
            }
            float inDy = -pillH * 0.65f * (1.0f - t);
            m_rt->SetTransform(MatrixMultiply(MatrixTranslation(0.0f, inDy), savedMat));
            DrawSingleExpandedTab(ExpandedTab::Settings, pillRect, newAlpha);
        } else {
            m_rt->SetTransform(savedMat);
            DrawSingleExpandedTab(m_activeTab, pillRect, newAlpha);
            if (oldAlpha > 0.01f) {
                float outDy = -pillH * 0.65f * t;
                m_rt->SetTransform(MatrixMultiply(MatrixTranslation(0.0f, outDy), savedMat));
                DrawSingleExpandedTab(ExpandedTab::Settings, pillRect, oldAlpha);
            }
        }
    } else if (m_prefs.tabAnimStyle == 0) {
        // 0: Carousel (default) — selecting a tab to the RIGHT slides current tab LEFT and brings new tab in from RIGHT!
        float slideW = pillW * 0.88f;
        float oldAlpha = alpha * powf(1.0f - t01, 1.55f);
        float newAlpha = alpha * ClampF(t01 * 1.25f, 0.0f, 1.0f);

        if (oldAlpha > 0.01f) {
            float oldDx = -m_tabAnimDir * slideW * t;
            m_rt->SetTransform(MatrixMultiply(MatrixTranslation(oldDx, 0.0f), savedMat));
            DrawSingleExpandedTab(m_prevTab, pillRect, oldAlpha);
        }
        float newDx = m_tabAnimDir * slideW * (1.0f - t);
        m_rt->SetTransform(MatrixMultiply(MatrixTranslation(newDx, 0.0f), savedMat));
        DrawSingleExpandedTab(m_activeTab, pillRect, newAlpha);
    } else if (m_prefs.tabAnimStyle == 1) {
        // 1: Zoom / Depth
        float oldAlpha = alpha * powf(1.0f - t01, 1.4f);
        float newAlpha = alpha * ClampF(t01 * 1.2f, 0.0f, 1.0f);
        if (oldAlpha > 0.01f) {
            float sOld = 1.0f - 0.10f * t01;
            m_rt->SetTransform(MatrixMultiply(MatrixScale(sOld, sOld, cx, cy), savedMat));
            DrawSingleExpandedTab(m_prevTab, pillRect, oldAlpha);
        }
        float sNew = 1.08f - 0.08f * t;
        m_rt->SetTransform(MatrixMultiply(MatrixScale(sNew, sNew, cx, cy), savedMat));
        DrawSingleExpandedTab(m_activeTab, pillRect, newAlpha);
    } else {
        // 2: Soft Crossfade + subtle vertical float
        float oldAlpha = alpha * powf(1.0f - t01, 1.3f);
        float newAlpha = alpha * ClampF(t01 * 1.15f, 0.0f, 1.0f);
        if (oldAlpha > 0.01f) {
            m_rt->SetTransform(MatrixMultiply(MatrixTranslation(0.0f, -10.0f * t01), savedMat));
            DrawSingleExpandedTab(m_prevTab, pillRect, oldAlpha);
        }
        m_rt->SetTransform(MatrixMultiply(MatrixTranslation(0.0f, 12.0f * (1.0f - t)), savedMat));
        DrawSingleExpandedTab(m_activeTab, pillRect, newAlpha);
    }

    m_rt->SetTransform(savedMat);
    m_rt->PopAxisAlignedClip();
}

void DynamicIslandApp::DrawExpandedHeader(const D2D1_RECT_F& pillRect, float alpha) {
    static constexpr const wchar_t* kTabNamesEn[7] = { L"Media", L"Weather", L"System", L"Audio", L"Monitor", L"Shelf", L"Veil" };
    static constexpr const wchar_t* kTabNamesRu[7] = { L"Медиа", L"Погода", L"Система", L"Звук", L"Монитор", L"Полка", L"Veil" };
    const wchar_t* const* kTabNames = IsRussianUi() ? kTabNamesRu : kTabNamesEn;
    static constexpr float kTabWidths[7] = { 52.0f, 56.0f, 62.0f, 46.0f, 62.0f, 50.0f, 46.0f };
    float leftX = pillRect.left, topY = pillRect.top;
    float curX = leftX + 14.0f;

    for (int i = 0; i < 7; ++i) {
        if (!IsTabVisible(i)) continue;
        bool active = (static_cast<int>(m_activeTab) == i);
        D2D1_RECT_F r = { curX, topY + 11.0f, curX + kTabWidths[i], topY + 35.0f };
        if (active) {
            D2D1_ROUNDED_RECT rr = { r, 12.0f, 12.0f };
            D2D1_COLOR_F bg = (i == 6 && m_veilSnap.connected)
                ? MakeColor(0.16f, 0.88f, 0.54f, 0.24f * alpha)
                : SurfaceFill(0.14f, 0.11f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
        }
        if (i == 6 && (m_veilSnap.connected || m_veilSnap.connecting || m_veilSnap.trafficBlocked)) {
            D2D1_COLOR_F dotCol = m_veilSnap.connected
                ? MakeColor(0.18f, 0.92f, 0.56f, alpha)
                : (m_veilSnap.connecting ? MakeColor(1.00f, 0.74f, 0.22f, alpha) : MakeColor(0.98f, 0.36f, 0.40f, alpha));
            ID2D1SolidColorBrush* db = GetSolidBrush(dotCol);
            if (db) { D2D1_ELLIPSE el = { { r.left + 8.5f, (r.top + r.bottom) * 0.5f }, 2.7f, 2.7f }; m_rt->FillEllipse(&el, db); }
            DrawTextAligned(kTabNames[i], m_fmtSmall.Get(), { r.left + 8.0f, r.top, r.right - 2.0f, r.bottom },
                            active ? PrimaryText(0.98f * alpha) : WithAlpha(dotCol, 0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        } else {
            DrawTextAligned(kTabNames[i], m_fmtSmall.Get(), r, active ? PrimaryText(0.98f * alpha) : SecondaryText(0.80f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        curX += kTabWidths[i] + 3.0f;
    }

    // Top-right ⚙ Settings Gear Button!
    float gx = pillRect.right - 24.0f, gy = topY + 23.0f;
    bool isSettings = (m_activeTab == ExpandedTab::Settings);
    {
        D2D1_COLOR_F bg = isSettings ? WithAlpha(m_palette.primary, 0.28f * alpha) : SurfaceFill(0.10f, 0.08f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) { D2D1_ELLIPSE el = { { gx, gy }, 13.0f, 13.0f }; m_rt->FillEllipse(&el, b); }
    }
    D2D1_COLOR_F gearCol = isSettings ? WithAlpha(m_palette.primary, alpha) : PrimaryText(0.85f * alpha);
    DrawGearIcon(gx, gy, 7.2f, m_springGearSpin.value, gearCol);
}

void DynamicIslandApp::DrawTabMedia(const D2D1_RECT_F& pillRect, float alpha) {
    float padX = 18.0f, bodyTop = pillRect.top + 50.0f;

    // Top-right Lyrics / Player toggle pill (+ Player Switcher pill when 2+ players are active!)
    D2D1_RECT_F lyrBtn = { pillRect.right - 84.0f, bodyTop + 1.0f, pillRect.right - padX, bodyTop + 23.0f };
    {
        D2D1_ROUNDED_RECT rr = { lyrBtn, 11.0f, 11.0f };
        D2D1_COLOR_F bg = m_showLyricsMode ? WithAlpha(m_currAccentA, 0.28f * alpha) : SurfaceFill(0.12f, 0.10f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(m_showLyricsMode ? LText(L"Player", L"Плеер") : LText(L"♪ Lyrics", L"♪ Текст"), m_fmtSmall.Get(), lyrBtn,
                        m_showLyricsMode ? WithAlpha(m_currAccentA, alpha) : PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }
    D2D1_RECT_F swSessBtn = { lyrBtn.left - 54.0f, bodyTop + 1.0f, lyrBtn.left - 6.0f, bodyTop + 23.0f };
    if (m_mediaSnap.sessionCount > 1) {
        D2D1_ROUNDED_RECT rr = { swSessBtn, 11.0f, 11.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.12f, 0.10f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        wchar_t sBuf[16];
        swprintf_s(sBuf, L"⇄ %d/%d", m_mediaSnap.activeSessionIdx + 1, m_mediaSnap.sessionCount);
        DrawTextAligned(sBuf, m_fmtSmall.Get(), swSessBtn, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }
    float titleRightLimit = (m_mediaSnap.sessionCount > 1) ? (swSessBtn.left - 8.0f) : (lyrBtn.left - 8.0f);

    if (!m_mediaSnap.hasSession) {
        DrawTextAligned(LText(L"Nothing playing right now", L"Сейчас ничего не играет"), m_fmtTitle.Get(),
                        { pillRect.left + 20.0f, bodyTop + 36.0f, pillRect.right - 20.0f, bodyTop + 66.0f },
                        PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        DrawTextAligned(LText(L"Play music or video in Spotify, YouTube Music, or browser", L"Включите YouTube Music, Spotify, Яндекс или видео в браузере"), m_fmtSubtitle.Get(),
                        { pillRect.left + 20.0f, bodyTop + 68.0f, pillRect.right - 20.0f, bodyTop + 96.0f },
                        SecondaryText(0.80f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        return;
    }

    double curPos = GetInterpolatedMediaPos();

    // ---- LYRICS KARAOKE MODE ----
    if (m_showLyricsMode) {
        // Track mini-header (+ subtle duration mismatch badge for Official Music Videos with long intros!)
        D2D1_RECT_F miniArt = { pillRect.left + padX, bodyTop, pillRect.left + padX + 24.0f, bodyTop + 24.0f };
        DrawAlbumCover(miniArt, 6.0f, alpha);
        bool durMismatch = (m_mediaSnap.hasSyncedLyrics && m_mediaSnap.durationSec > 10.0 &&
                            m_mediaSnap.lyricsDurationSec > 10.0 &&
                            fabs(m_mediaSnap.durationSec - m_mediaSnap.lyricsDurationSec) > 8.0);
        if (durMismatch) {
            wchar_t durBuf[64] = {};
            int vd = static_cast<int>(round(m_mediaSnap.durationSec));
            int ld = static_cast<int>(round(m_mediaSnap.lyricsDurationSec));
            _snwprintf_s(durBuf, _TRUNCATE, LText(L"  •  Video %d:%02d / Lyrics %d:%02d", L"  •  Клип %d:%02d / Текст %d:%02d"),
                         vd / 60, vd % 60, ld / 60, ld % 60);
            std::wstring hdrStr = m_mediaSnap.title + durBuf;
            DrawTextAligned(hdrStr.c_str(), m_fmtSmall.Get(),
                            { miniArt.right + 8.0f, bodyTop, titleRightLimit, bodyTop + 24.0f }, PrimaryText(0.92f * alpha));
        } else {
            DrawTextAligned(m_mediaSnap.title.c_str(), m_fmtHud.Get(),
                            { miniArt.right + 8.0f, bodyTop, titleRightLimit, bodyTop + 24.0f }, PrimaryText(0.92f * alpha));
        }

        float stageTop = bodyTop + 30.0f, stageBot = pillRect.bottom - 14.0f;
        if (m_mediaSnap.lyricsLoading) {
            DrawTextAligned(LText(L"Fetching synced lyrics (LRCLIB)...", L"Загружаем синхронизированный текст (LRCLIB)..."), m_fmtSubtitle.Get(),
                            { pillRect.left + 20.0f, stageTop, pillRect.right - 20.0f, stageBot }, SecondaryText(0.85f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        } else if (m_mediaSnap.hasSyncedLyrics && !m_mediaSnap.syncedLyrics.empty()) {
            int total = static_cast<int>(m_mediaSnap.syncedLyrics.size());
            float scrollPos = m_springLyricScroll.value;
            int centerIdx = static_cast<int>(roundf(scrollPos));
            float stageCY = (stageTop + stageBot) * 0.5f;
            float stageCX = (pillRect.left + pillRect.right) * 0.5f;
            float rowSpacing = 33.0f;

            D2D1_RECT_F stageClip = { pillRect.left + 12.0f, stageTop, pillRect.right - 12.0f, stageBot };
            m_rt->PushAxisAlignedClip(&stageClip, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);

            // Subtle ambient highlight band behind the active centered lyric line
            {
                D2D1_ROUNDED_RECT bandRR = {
                    { pillRect.left + 20.0f, stageCY - 17.0f, pillRect.right - 20.0f, stageCY + 17.0f },
                    12.0f, 12.0f
                };
                D2D1_COLOR_F bandCol = WithAlpha(m_currAccentA, (0.09f + 0.03f * (1.0f - m_springTheme.value)) * alpha);
                ID2D1SolidColorBrush* bb = GetSolidBrush(bandCol);
                if (bb) m_rt->FillRoundedRectangle(&bandRR, bb);
            }

            D2D1_MATRIX_3X2_F savedMat = MatrixIdentity();
            m_rt->GetTransform(&savedMat);

            for (int i = centerIdx - 2; i <= centerIdx + 2; ++i) {
                if (i < -1 || i >= total) continue;

                float rel = static_cast<float>(i) - scrollPos;
                float absRel = fabsf(rel);
                float focus = 1.0f - SmoothStep(0.0f, 1.0f, absRel);
                float edgeFade = 1.0f - SmoothStep(1.05f, 1.85f, absRel);
                float baseAlpha = LerpF(rel < 0.0f ? 0.34f : 0.48f, 1.0f, focus);
                float finalAlpha = baseAlpha * edgeFade * alpha;
                if (finalAlpha <= 0.015f) continue;

                float lineCY = stageCY + rel * rowSpacing;

                // Row -1: Apple Music style 3 pulsing instrumental intro dots!
                if (i == -1) {
                    for (int d = 0; d < 3; ++d) {
                        float pulse = 0.45f + 0.55f * (0.5f + 0.5f * sinf(m_elapsedTime * 3.4f - d * 0.85f));
                        float r = 3.2f + 1.2f * pulse;
                        D2D1_COLOR_F dc = PrimaryText(finalAlpha * pulse);
                        ID2D1SolidColorBrush* db = GetSolidBrush(dc);
                        if (db) {
                            D2D1_ELLIPSE el = { { stageCX + (d - 1) * 14.0f, lineCY }, r, r };
                            m_rt->FillEllipse(&el, db);
                        }
                    }
                    continue;
                }

                float lineScale = LerpF(0.84f, 1.04f, focus);
                D2D1_MATRIX_3X2_F lineMat = MatrixMultiply(MatrixScale(lineScale, lineScale, stageCX, lineCY), savedMat);
                m_rt->SetTransform(&lineMat);

                D2D1_COLOR_F col = LerpColor(SecondaryText(finalAlpha), PrimaryText(finalAlpha), focus);
                D2D1_RECT_F lineR = { pillRect.left + 20.0f, lineCY - 19.0f, pillRect.right - 20.0f, lineCY + 19.0f };
                if (focus > 0.72f) {
                    // Active line: silky karaoke word-sweep illumination!
                    float prog = ComputeLyricLineProgress(i, curPos);
                    DrawKaraokeLine(m_mediaSnap.syncedLyrics[i].text.c_str(), m_fmtLyricActive.Get(), lineR, prog, finalAlpha);
                } else {
                    IDWriteTextFormat* fmt = (focus > 0.45f) ? m_fmtLyricActive.Get() : m_fmtSubtitle.Get();
                    DrawTextAligned(m_mediaSnap.syncedLyrics[i].text.c_str(), fmt, lineR, col, DWRITE_TEXT_ALIGNMENT_CENTER);
                }
            }

            m_rt->SetTransform(&savedMat);
            m_rt->PopAxisAlignedClip();
        } else if (!m_mediaSnap.plainLyricsPreview.empty()) {
            DrawTextAligned(m_mediaSnap.plainLyricsPreview.c_str(), m_fmtSubtitle.Get(),
                            { pillRect.left + 20.0f, stageTop, pillRect.right - 20.0f, stageBot }, PrimaryText(0.85f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        } else {
            DrawTextAligned(LText(L"No synced lyrics found", L"Синхронизированный текст не найден"), m_fmtSubtitle.Get(),
                            { pillRect.left + 20.0f, stageTop, pillRect.right - 20.0f, stageBot }, SecondaryText(0.80f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        return;
    }

    // ---- MAIN MEDIA PLAYER VIEW ----
    // Adaptive cover format: 16:9 widescreen card for YouTube videos, 1:1 square for studio albums!
    float artAspect = (m_mediaSnap.artH > 0) ? (static_cast<float>(m_mediaSnap.artW) / static_cast<float>(m_mediaSnap.artH)) : 1.0f;
    bool isWideArt = (artAspect > 1.24f);
    float baseArtH = isWideArt ? 54.0f : 58.0f;
    float baseArtW = isWideArt ? ClampF(baseArtH * artAspect, 78.0f, 96.0f) : 58.0f;
    float scaleMul = ClampF(m_springArtScale.value, 0.84f, 1.05f);
    float scW = baseArtW * scaleMul;
    float scH = baseArtH * scaleMul;
    float artCX = pillRect.left + padX + baseArtW * 0.5f;
    float artCY = bodyTop + 31.0f;
    D2D1_RECT_F artR = { artCX - scW * 0.5f, artCY - scH * 0.5f, artCX + scW * 0.5f, artCY + scH * 0.5f };
    DrawAlbumCover(artR, isWideArt ? 10.0f : 13.0f, alpha);

    float txtL = pillRect.left + padX + baseArtW + 12.0f;
    DrawTextAligned(m_mediaSnap.title.c_str(), m_fmtTitle.Get(), { txtL, bodyTop + 2.0f, titleRightLimit, bodyTop + 24.0f }, PrimaryText(0.97f * alpha));
    std::wstring sub = m_mediaSnap.artist.empty() ? m_mediaSnap.sourceApp : (m_mediaSnap.artist + L" • " + m_mediaSnap.sourceApp);
    DrawTextAligned(sub.c_str(), m_fmtSubtitle.Get(), { txtL, bodyTop + 24.0f, pillRect.right - padX - 46.0f, bodyTop + 44.0f }, SecondaryText(0.86f * alpha));

    // Real WASAPI Loopback 6-bar equalizer
    DrawEqualizer(pillRect.right - padX - 38.0f, bodyTop + 44.0f, 6, 3.0f, 2.6f, 20.0f, alpha);

    // Interactive Progress Timeline Bar
    float progY = bodyTop + 78.0f;
    float trL = pillRect.left + 56.0f, trR = pillRect.right - 56.0f;
    float frac = (m_mediaSnap.durationSec > 1.0) ? ClampF(static_cast<float>(curPos / m_mediaSnap.durationSec), 0.0f, 1.0f) : 0.0f;
    float fillX = LerpF(trL, trR, frac);

    int cSec = static_cast<int>(curPos);
    int dSec = static_cast<int>(m_mediaSnap.durationSec);
    wchar_t cBuf[16], dBuf[16];
    swprintf_s(cBuf, L"%d:%02d", cSec / 60, cSec % 60);
    if (dSec > 0) swprintf_s(dBuf, L"%d:%02d", dSec / 60, dSec % 60); else wcscpy_s(dBuf, L"--:--");
    DrawTextAligned(cBuf, m_fmtSmall.Get(), { pillRect.left + padX, progY - 9.0f, trL - 6.0f, progY + 9.0f }, SecondaryText(0.82f * alpha));
    DrawTextAligned(dBuf, m_fmtSmall.Get(), { trR + 6.0f, progY - 9.0f, pillRect.right - padX, progY + 9.0f }, SecondaryText(0.82f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

    D2D1_COLOR_F trBg = SurfaceFill(0.16f, 0.14f, alpha);
    ID2D1SolidColorBrush* tb = GetSolidBrush(trBg);
    if (tb) m_rt->DrawLine({ trL, progY }, { trR, progY }, tb, 4.5f, m_roundStroke.Get());

    if (auto* fb = GetLinearGradBrush2(WithAlpha(m_currAccentA, alpha), WithAlpha(m_currAccentB, alpha), { trL, progY }, { trR, progY })) {
        m_rt->DrawLine({ trL, progY }, { fillX, progY }, fb, 4.5f, m_roundStroke.Get());
    }
    D2D1_COLOR_F knCol = PrimaryText(0.96f * alpha);
    ID2D1SolidColorBrush* kb = GetSolidBrush(knCol);
    if (kb) { D2D1_ELLIPSE k = { { fillX, progY }, 4.2f, 4.2f }; m_rt->FillEllipse(&k, kb); }

    // Real Transport Controls (Prev / Play-Pause / Next)
    float cx = (pillRect.left + pillRect.right) * 0.5f, btnY = pillRect.bottom - 30.0f;
    float bx[3] = { cx - 58.0f, cx, cx + 58.0f };
    for (int i = 0; i < 3; ++i) {
        if (i == 1) {
            D2D1_COLOR_F bg = SurfaceFill(0.14f, 0.10f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) { D2D1_ELLIPSE el = { { bx[i], btnY }, 19.0f, 19.0f }; m_rt->FillEllipse(&el, b); }
        }
        D2D1_COLOR_F fg = PrimaryText(0.92f * alpha);
        ID2D1SolidColorBrush* fb = GetSolidBrush(fg);
        if (!fb) continue;
        if (i == 0 || i == 2) {
            float dir = (i == 2) ? 1.0f : -1.0f;
            for (int t = 0; t < 2; ++t) {
                float ox = (t == 0 ? -3.0f : 3.6f) * dir;
                ComPtr<ID2D1PathGeometry> tri;
                if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(tri.Put())) && tri) {
                    ComPtr<ID2D1GeometrySink> sink;
                    if (SUCCEEDED(tri->Open(sink.Put())) && sink) {
                        sink->BeginFigure({ bx[i] + ox - 3.8f * dir, btnY - 5.0f }, D2D1_FIGURE_BEGIN_FILLED);
                        sink->AddLine({ bx[i] + ox + 3.4f * dir, btnY });
                        sink->AddLine({ bx[i] + ox - 3.8f * dir, btnY + 5.0f });
                        sink->EndFigure(D2D1_FIGURE_END_CLOSED); sink->Close();
                        m_rt->FillGeometry(tri.Get(), fb, nullptr);
                    }
                }
            }
        } else if (m_mediaSnap.isPlaying) {
            D2D1_ROUNDED_RECT l1 = { { bx[i] - 5.2f, btnY - 7.0f, bx[i] - 1.6f, btnY + 7.0f }, 1.5f, 1.5f };
            D2D1_ROUNDED_RECT l2 = { { bx[i] + 1.6f, btnY - 7.0f, bx[i] + 5.2f, btnY + 7.0f }, 1.5f, 1.5f };
            m_rt->FillRoundedRectangle(&l1, fb);
            m_rt->FillRoundedRectangle(&l2, fb);
        } else {
            ComPtr<ID2D1PathGeometry> tri;
            if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(tri.Put())) && tri) {
                ComPtr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(tri->Open(sink.Put())) && sink) {
                    sink->BeginFigure({ bx[i] - 4.2f, btnY - 7.4f }, D2D1_FIGURE_BEGIN_FILLED);
                    sink->AddLine({ bx[i] + 7.0f, btnY });
                    sink->AddLine({ bx[i] - 4.2f, btnY + 7.4f });
                    sink->EndFigure(D2D1_FIGURE_END_CLOSED); sink->Close();
                    m_rt->FillGeometry(tri.Get(), fb, nullptr);
                }
            }
        }
    }
}

void DynamicIslandApp::DrawTabWeather(const D2D1_RECT_F& pillRect, float alpha) {
    float padX = 20.0f, bodyTop = pillRect.top + 50.0f;

    // Top-right action pills: [Подробнее / ← Кратко] and [↻]
    D2D1_RECT_F refBtn = { pillRect.right - 44.0f, bodyTop + 1.0f, pillRect.right - padX, bodyTop + 23.0f };
    {
        D2D1_ROUNDED_RECT rr = { refBtn, 11.0f, 11.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(L"↻", m_fmtHud.Get(), refBtn, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    D2D1_RECT_F detBtn = { pillRect.right - 122.0f, bodyTop + 1.0f, refBtn.left - 5.0f, bodyTop + 23.0f };
    if (m_weatherSnap.valid) {
        D2D1_ROUNDED_RECT rr = { detBtn, 11.0f, 11.0f };
        D2D1_COLOR_F bg = m_weatherDetailsMode ? WithAlpha(m_palette.primary, 0.24f * alpha) : SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(m_weatherDetailsMode ? LText(L"← Compact", L"← Кратко") : LText(L"Details", L"Подробнее"), m_fmtSmall.Get(), detBtn,
                        m_weatherDetailsMode ? WithAlpha(m_palette.primary, alpha) : PrimaryText(0.90f * alpha),
                        DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    if (!m_weatherSnap.valid) {
        std::wstring msg = m_weatherSnap.statusMessage.empty()
            ? (std::wstring(LText(L"Loading weather (", L"Загружаем погоду (")) + WeatherProviderDisplayName(GetEffectiveWeatherProvider()) + L")...")
            : m_weatherSnap.statusMessage;
        DrawTextAligned(msg.c_str(), m_fmtSubtitle.Get(),
                        { pillRect.left + 20.0f, bodyTop + 34.0f, pillRect.right - 20.0f, bodyTop + 102.0f },
                        SecondaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

        // Quick switch provider pill
        float cx = (pillRect.left + pillRect.right) * 0.5f;
        D2D1_RECT_F swBtn = { cx - 96.0f, pillRect.bottom - 44.0f, cx + 96.0f, pillRect.bottom - 18.0f };
        D2D1_ROUNDED_RECT rr = { swBtn, 12.0f, 12.0f };
        D2D1_COLOR_F bg = WithAlpha(m_palette.primary, 0.22f * alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(LText(L"Switch weather provider", L"Сменить провайдер погоды"), m_fmtSmall.Get(), swBtn, WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        return;
    }

    // Main icon + Big Temperature + City & Condition
    DrawWeatherIcon(pillRect.left + 44.0f, bodyTop + 28.0f, 1.50f, m_weatherSnap.wmoCode, alpha);
    wchar_t tBuf[16]; swprintf_s(tBuf, L"%d°", static_cast<int>(round(m_weatherSnap.tempC)));
    DrawTextAligned(tBuf, m_fmtBigTemp.Get(), { pillRect.left + 74.0f, bodyTop + 1.0f, pillRect.left + 150.0f, bodyTop + 52.0f }, PrimaryText(0.98f * alpha));

    // Clickable City Picker Pill [📍 Город ▾]
    {
        D2D1_RECT_F cityBtn = { pillRect.left + 150.0f, bodyTop + 1.0f, detBtn.left - 8.0f, bodyTop + 25.0f };
        bool cHov = !m_weatherCityPickerOpen && m_isHovered &&
                    m_rawMouseDipX >= cityBtn.left && m_rawMouseDipX <= cityBtn.right &&
                    m_rawMouseDipY >= cityBtn.top && m_rawMouseDipY <= cityBtn.bottom;
        if (cHov || m_weatherCityPickerOpen) {
            D2D1_ROUNDED_RECT crr = { cityBtn, 9.0f, 9.0f };
            D2D1_COLOR_F cbg = SurfaceFill(0.12f, 0.10f, alpha);
            ID2D1SolidColorBrush* cb = GetSolidBrush(cbg);
            if (cb) m_rt->FillRoundedRectangle(&crr, cb);
        }
        std::wstring cityLbl = L"📍 " + m_weatherSnap.city + L" ▾";
        DrawTextAligned(cityLbl.c_str(), m_fmtTitle.Get(), { cityBtn.left + 4.0f, cityBtn.top, cityBtn.right - 4.0f, cityBtn.bottom }, PrimaryText(0.96f * alpha));
    }
    std::wstring condLine = m_weatherSnap.condition;
    if (!m_weatherSnap.providerName.empty()) {
        condLine += L"  •  " + m_weatherSnap.providerName;
    }
    DrawTextAligned(condLine.c_str(), m_fmtSubtitle.Get(), { pillRect.left + 152.0f, bodyTop + 24.0f, pillRect.right - padX, bodyTop + 44.0f }, SecondaryText(0.88f * alpha));

    // ---- COMPACT WEATHER VIEW (480 x 226 px, 6-Hour Strip) ----
    if (!m_weatherDetailsMode) {
        wchar_t statBuf[160] = {};
        if (m_weatherSnap.pressureMmHg > 0) {
            _snwprintf_s(statBuf, _TRUNCATE,
                         LText(L"Feels %d°   •   Hum %d%%   •   Wind %.0f km/h   •   %d mm",
                               L"Ощущ. %d°   •   Влажн. %d%%   •   Ветер %.0f км/ч   •   %d мм"),
                         static_cast<int>(round(m_weatherSnap.feelsLikeC)), m_weatherSnap.humidity, m_weatherSnap.windKmh, m_weatherSnap.pressureMmHg);
        } else {
            _snwprintf_s(statBuf, _TRUNCATE,
                         LText(L"Feels %d°   •   Hum %d%%   •   Wind %.0f km/h",
                               L"Ощущ. %d°   •   Влажн. %d%%   •   Ветер %.0f км/ч"),
                         static_cast<int>(round(m_weatherSnap.feelsLikeC)), m_weatherSnap.humidity, m_weatherSnap.windKmh);
        }
        DrawTextAligned(statBuf, m_fmtSmall.Get(), { pillRect.left + padX, bodyTop + 56.0f, pillRect.right - padX, bodyTop + 74.0f }, SecondaryText(0.86f * alpha));

        float hGap = 6.0f;
        float cardW = (pillRect.right - pillRect.left - padX * 2.0f - hGap * 5.0f) / 6.0f;
        float cardTop = bodyTop + 82.0f, cardBot = pillRect.bottom - 14.0f;
        for (int i = 0; i < 6; ++i) {
            float x0 = pillRect.left + padX + i * (cardW + hGap);
            D2D1_RECT_F cr = { x0, cardTop, x0 + cardW, cardBot };
            D2D1_ROUNDED_RECT rr = { cr, 12.0f, 12.0f };
            D2D1_COLOR_F bg = SurfaceFill(0.08f, 0.07f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);

            wchar_t hBuf[12], htBuf[12];
            swprintf_s(hBuf, L"%02d:00", m_weatherSnap.hourlyHour[i]);
            swprintf_s(htBuf, L"%d°", static_cast<int>(round(m_weatherSnap.hourlyTemp[i])));
            DrawTextAligned(hBuf, m_fmtSmall.Get(), { x0, cardTop + 5.0f, x0 + cardW, cardTop + 20.0f }, SecondaryText(0.82f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawWeatherIcon(x0 + cardW * 0.5f, (cardTop + cardBot) * 0.5f + 1.0f, 0.72f, m_weatherSnap.hourlyCode[i], alpha);
            DrawTextAligned(htBuf, m_fmtHud.Get(), { x0, cardBot - 21.0f, x0 + cardW, cardBot - 4.0f }, PrimaryText(0.95f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        if (!m_weatherCityPickerOpen) return;
    }

    if (m_weatherDetailsMode) {

    // ---- EXPANDED DETAILED WEATHER DASHBOARD (720 x 496 px) ----
    // 1. 10-Hour Forecast Strip
    float hTop = bodyTop + 56.0f, hBot = bodyTop + 124.0f;
    float hGap = 5.0f;
    float hCardW = (pillRect.right - pillRect.left - padX * 2.0f - hGap * 9.0f) / 10.0f;
    for (int i = 0; i < 10; ++i) {
        float x0 = pillRect.left + padX + i * (hCardW + hGap);
        D2D1_RECT_F cr = { x0, hTop, x0 + hCardW, hBot };
        D2D1_ROUNDED_RECT rr = { cr, 11.0f, 11.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.075f, 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);

        wchar_t hBuf[12], htBuf[12];
        swprintf_s(hBuf, L"%02d:00", m_weatherSnap.hourlyHour[i]);
        swprintf_s(htBuf, L"%d°", static_cast<int>(round(m_weatherSnap.hourlyTemp[i])));
        DrawTextAligned(hBuf, m_fmtSmall.Get(), { x0, hTop + 4.0f, x0 + hCardW, hTop + 18.0f }, SecondaryText(0.82f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        DrawWeatherIcon(x0 + hCardW * 0.5f, hTop + 31.0f, 0.62f, m_weatherSnap.hourlyCode[i], alpha);
        if (m_weatherSnap.hourlyPrecipProb[i] >= 15) {
            wchar_t pBuf[12]; swprintf_s(pBuf, L"%d%%", m_weatherSnap.hourlyPrecipProb[i]);
            DrawTextAligned(pBuf, m_fmtSmall.Get(), { x0, hTop + 38.0f, x0 + hCardW, hTop + 50.0f }, MakeColor(0.36f, 0.78f, 1.0f, 0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        DrawTextAligned(htBuf, m_fmtHud.Get(), { x0, hBot - 20.0f, x0 + hCardW, hBot - 3.0f }, PrimaryText(0.95f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    // 2. Two-Column Dashboard: Left = 7-Day Forecast | Right = 6 Metric Cards (2x3) + Daylight Bar
    float dashTop = bodyTop + 132.0f;
    float dashBot = pillRect.bottom - 14.0f;
    float colGap = 12.0f;
    float colW = (pillRect.right - pillRect.left - padX * 2.0f - colGap) * 0.5f;
    float leftColL = pillRect.left + padX, leftColR = leftColL + colW;
    float rightColL = leftColR + colGap, rightColR = pillRect.right - padX;

    // ---- LEFT COLUMN: 7-Day Forecast Card ----
    D2D1_RECT_F dCard = { leftColL, dashTop, leftColR, dashBot };
    {
        D2D1_ROUNDED_RECT rr = { dCard, 14.0f, 14.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.075f, 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
    }
    DrawTextAligned(LText(L"7-Day Forecast", L"Прогноз на неделю"), m_fmtSmall.Get(), { dCard.left + 12.0f, dashTop + 6.0f, dCard.right - 12.0f, dashTop + 22.0f }, SecondaryText(0.80f * alpha));

    double globMin = 1e9, globMax = -1e9;
    int validDays = 0;
    for (int i = 0; i < 7; ++i) {
        if (m_weatherSnap.daily[i].valid) {
            if (m_weatherSnap.daily[i].minTempC < globMin) globMin = m_weatherSnap.daily[i].minTempC;
            if (m_weatherSnap.daily[i].maxTempC > globMax) globMax = m_weatherSnap.daily[i].maxTempC;
            ++validDays;
        }
    }
    if (validDays > 0) {
        double span = globMax - globMin;
        if (span < 1.0) span = 1.0;
        float innerTop = dashTop + 26.0f;
        float rowH = (dashBot - innerTop - 6.0f) / static_cast<float>(validDays);
        float barL = dCard.left + 158.0f;
        float barR = dCard.right - 44.0f;

        int rowIdx = 0;
        for (int i = 0; i < 7; ++i) {
            if (!m_weatherSnap.daily[i].valid) continue;
            float ry = innerTop + rowIdx * rowH + rowH * 0.5f;
            ++rowIdx;
            const auto& d = m_weatherSnap.daily[i];

            DrawTextAligned(d.dayLabel.c_str(), m_fmtSmall.Get(),
                            { dCard.left + 12.0f, ry - 9.0f, dCard.left + 74.0f, ry + 9.0f }, PrimaryText(0.92f * alpha));
            DrawWeatherIcon(dCard.left + 88.0f, ry, 0.54f, d.wmoCode, alpha);
            if (d.precipProb >= 15) {
                wchar_t pp[12]; swprintf_s(pp, L"%d%%", d.precipProb);
                DrawTextAligned(pp, m_fmtSmall.Get(), { dCard.left + 100.0f, ry - 8.0f, dCard.left + 128.0f, ry + 8.0f }, MakeColor(0.36f, 0.78f, 1.0f, 0.88f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }

            wchar_t minB[12], maxB[12];
            swprintf_s(minB, L"%d°", static_cast<int>(round(d.minTempC)));
            swprintf_s(maxB, L"%d°", static_cast<int>(round(d.maxTempC)));
            DrawTextAligned(minB, m_fmtSmall.Get(), { dCard.left + 124.0f, ry - 9.0f, barL - 6.0f, ry + 9.0f }, SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
            DrawTextAligned(maxB, m_fmtSmall.Get(), { barR + 6.0f, ry - 9.0f, dCard.right - 10.0f, ry + 9.0f }, PrimaryText(0.94f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

            D2D1_COLOR_F trBg = SurfaceFill(0.14f, 0.12f, alpha);
            ID2D1SolidColorBrush* tb = GetSolidBrush(trBg);
            if (tb) m_rt->DrawLine({ barL, ry }, { barR, ry }, tb, 4.2f, m_roundStroke.Get());

            float f0 = ClampF(static_cast<float>((d.minTempC - globMin) / span), 0.0f, 1.0f);
            float f1 = ClampF(static_cast<float>((d.maxTempC - globMin) / span), 0.0f, 1.0f);
            float x0 = LerpF(barL, barR, f0);
            float x1 = LerpF(barL, barR, f1);
            if (x1 < x0 + 6.0f) x1 = (x0 + 6.0f <= barR) ? (x0 + 6.0f) : barR;

            if (auto* fb = GetLinearGradBrush2(MakeColor(0.28f, 0.72f, 1.00f, alpha), MakeColor(1.00f, 0.72f, 0.24f, alpha), { barL, ry }, { barR, ry })) {
                m_rt->DrawLine({ x0, ry }, { x1, ry }, fb, 4.2f, m_roundStroke.Get());
            }
        }
    } else {
        DrawTextAligned(LText(L"7-day forecast unavailable\nfor this provider", L"Недельный прогноз недоступен\nдля выбранного провайдера"), m_fmtSmall.Get(),
                        dCard, SecondaryText(0.75f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    // ---- RIGHT COLUMN: 6 Metric Cards (2x3) + Daylight Strip ----
    float mGap = 8.0f;
    float sunBarH = 44.0f;
    float gridBot = dashBot - sunBarH - mGap;
    float mCardW = (rightColR - rightColL - mGap) * 0.5f;
    float mCardH = (gridBot - dashTop - mGap * 2.0f) / 3.0f;

    auto drawGridMetric = [&](int col, int row, const wchar_t* label, const wchar_t* mainVal, const wchar_t* subVal, const D2D1_COLOR_F& valCol) {
        float x0 = rightColL + col * (mCardW + mGap);
        float y0 = dashTop + row * (mCardH + mGap);
        D2D1_RECT_F cr = { x0, y0, x0 + mCardW, y0 + mCardH };
        D2D1_ROUNDED_RECT rr = { cr, 12.0f, 12.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.075f, 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);

        DrawTextAligned(label, m_fmtSmall.Get(), { x0 + 10.0f, y0 + 7.0f, x0 + mCardW - 8.0f, y0 + 21.0f }, SecondaryText(0.76f * alpha));
        DrawTextAligned(mainVal, m_fmtTitle.Get(), { x0 + 10.0f, y0 + 24.0f, x0 + mCardW - 8.0f, y0 + 48.0f }, valCol);
        DrawTextAligned(subVal, m_fmtSmall.Get(), { x0 + 10.0f, y0 + mCardH - 22.0f, x0 + mCardW - 8.0f, y0 + mCardH - 6.0f }, SecondaryText(0.82f * alpha));
    };

    // 1. Wind + Gusts
    wchar_t wMain[64] = {}, wSub[64] = {};
    if (!m_weatherSnap.windDir.empty()) _snwprintf_s(wMain, _TRUNCATE, LText(L"%.0f km/h %s", L"%.0f км/ч %s"), m_weatherSnap.windKmh, m_weatherSnap.windDir.c_str());
    else _snwprintf_s(wMain, _TRUNCATE, LText(L"%.0f km/h", L"%.0f км/ч"), m_weatherSnap.windKmh);
    if (m_weatherSnap.windGustKmh > m_weatherSnap.windKmh + 2.0) _snwprintf_s(wSub, _TRUNCATE, LText(L"Gusts %.0f km/h", L"Порывы до %.0f км/ч"), m_weatherSnap.windGustKmh);
    else _snwprintf_s(wSub, _TRUNCATE, LText(L"Feels like %d°", L"Ощущается как %d°"), static_cast<int>(round(m_weatherSnap.feelsLikeC)));
    drawGridMetric(0, 0, LText(L"Wind", L"Ветер"), wMain, wSub, PrimaryText(0.96f * alpha));

    // 2. Pressure
    wchar_t pMain[40] = {}, pSub[48] = {};
    if (m_weatherSnap.pressureMmHg > 0) {
        _snwprintf_s(pMain, _TRUNCATE, LText(L"%d mmHg", L"%d мм рт."), m_weatherSnap.pressureMmHg);
        const wchar_t* pState = (m_weatherSnap.pressureMmHg < 746) ? LText(L"Low", L"Пониженное")
                              : (m_weatherSnap.pressureMmHg > 764 ? LText(L"High", L"Повышенное") : LText(L"Normal", L"Нормальное"));
        wcscpy_s(pSub, pState);
    } else {
        wcscpy_s(pMain, L"—");
        wcscpy_s(pSub, LText(L"No data", L"Нет данных"));
    }
    drawGridMetric(1, 0, LText(L"Pressure", L"Давление"), pMain, pSub, PrimaryText(0.96f * alpha));

    // 3. Humidity & Dew Point
    wchar_t hMain[24] = {}, hSub[48] = {};
    _snwprintf_s(hMain, _TRUNCATE, L"%d%%", m_weatherSnap.humidity);
    if (m_weatherSnap.dewPointC > -100.0) _snwprintf_s(hSub, _TRUNCATE, LText(L"Dew point %d°", L"Точка росы %d°"), static_cast<int>(round(m_weatherSnap.dewPointC)));
    else _snwprintf_s(hSub, _TRUNCATE, LText(L"Feels %d°", L"Ощущается %d°"), static_cast<int>(round(m_weatherSnap.feelsLikeC)));
    drawGridMetric(0, 1, LText(L"Humidity", L"Влажность"), hMain, hSub, MakeColor(0.36f, 0.78f, 1.0f, alpha));

    // 4. UV Index & Cloud Cover
    wchar_t uMain[48] = {}, uSub[48] = {};
    D2D1_COLOR_F uvCol = PrimaryText(0.96f * alpha);
    if (m_weatherSnap.uvIndex >= 0.0) {
        int uvi = static_cast<int>(round(m_weatherSnap.uvIndex));
        const wchar_t* uvLvl = (uvi <= 2) ? LText(L"Low", L"Низкий")
                             : (uvi <= 5 ? LText(L"Mod.", L"Умер.")
                             : (uvi <= 7 ? LText(L"High", L"Высокий") : LText(L"Very High", L"Очень выс.")));
        _snwprintf_s(uMain, _TRUNCATE, L"%d • %s", uvi, uvLvl);
        if (uvi >= 6) uvCol = MakeColor(1.00f, 0.54f, 0.24f, alpha);
        else if (uvi >= 3) uvCol = MakeColor(1.00f, 0.78f, 0.26f, alpha);
        else uvCol = MakeColor(0.26f, 0.88f, 0.56f, alpha);
    } else if (m_weatherSnap.cloudCover >= 0) {
        _snwprintf_s(uMain, _TRUNCATE, L"%d%%", m_weatherSnap.cloudCover);
    } else {
        wcscpy_s(uMain, L"—");
    }
    if (m_weatherSnap.cloudCover >= 0 && m_weatherSnap.uvIndex >= 0.0) _snwprintf_s(uSub, _TRUNCATE, LText(L"Clouds %d%%", L"Облачность %d%%"), m_weatherSnap.cloudCover);
    else wcscpy_s(uSub, LText(L"Atmosphere", L"Атмосфера"));
    drawGridMetric(1, 1, (m_weatherSnap.uvIndex >= 0.0) ? LText(L"UV Index", L"УФ-индекс") : LText(L"Clouds", L"Облачность"), uMain, uSub, uvCol);

    // 5. Visibility & Precipitation
    wchar_t vMain[40] = {}, vSub[48] = {};
    if (m_weatherSnap.visibilityKm > 0.0) _snwprintf_s(vMain, _TRUNCATE, LText(L"%.1f km", L"%.1f км"), m_weatherSnap.visibilityKm);
    else wcscpy_s(vMain, L"—");
    if (m_weatherSnap.precipMm >= 0.0) _snwprintf_s(vSub, _TRUNCATE, LText(L"Precip %.1f mm/h", L"Осадки %.1f мм/ч"), m_weatherSnap.precipMm);
    else wcscpy_s(vSub, LText(L"Precip: —", L"Осадки: —"));
    drawGridMetric(0, 2, LText(L"Visibility", L"Видимость"), vMain, vSub, PrimaryText(0.96f * alpha));

    // 6. Air Quality (AQI + PM2.5)
    wchar_t aMain[48] = {}, aSub[48] = {};
    D2D1_COLOR_F aqCol = PrimaryText(0.96f * alpha);
    if (m_weatherSnap.aqi >= 0) {
        const wchar_t* aqTxt = (m_weatherSnap.aqi <= 20) ? LText(L"Great", L"Отлично")
                             : (m_weatherSnap.aqi <= 40 ? LText(L"Good", L"Хорошо")
                             : (m_weatherSnap.aqi <= 60 ? LText(L"Fair", L"Умер.") : LText(L"Poor", L"Плохо")));
        _snwprintf_s(aMain, _TRUNCATE, L"%d • %s", m_weatherSnap.aqi, aqTxt);
        if (m_weatherSnap.aqi <= 40) aqCol = MakeColor(0.22f, 0.90f, 0.56f, alpha);
        else if (m_weatherSnap.aqi <= 60) aqCol = MakeColor(1.00f, 0.78f, 0.24f, alpha);
        else aqCol = MakeColor(0.98f, 0.36f, 0.40f, alpha);
        if (m_weatherSnap.pm25 >= 0.0) _snwprintf_s(aSub, _TRUNCATE, LText(L"PM2.5: %.1f µg/m³", L"PM2.5: %.1f мкг/м³"), m_weatherSnap.pm25);
        else wcscpy_s(aSub, LText(L"EAQI Index", L"Индекс EAQI"));
    } else {
        wcscpy_s(aMain, L"—");
        wcscpy_s(aSub, LText(L"Open-Meteo only", L"Доступно в Open-M"));
    }
    drawGridMetric(1, 2, LText(L"Air Quality", L"Качество воздуха"), aMain, aSub, aqCol);

    // Daylight Strip (Sunrise | Daylight Duration | Sunset)
    D2D1_RECT_F sunCard = { rightColL, dashBot - sunBarH, rightColR, dashBot };
    {
        D2D1_ROUNDED_RECT rr = { sunCard, 12.0f, 12.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.075f, 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
    }
    std::wstring srTxt = L"☀ " + m_weatherSnap.sunrise;
    std::wstring ssTxt = L"☾ " + m_weatherSnap.sunset;
    std::wstring dayLenTxt = LText(L"Daylight", L"Световой день");
    int srH = 0, srM = 0, ssH = 0, ssM = 0;
    if (swscanf(m_weatherSnap.sunrise.c_str(), L"%d:%d", &srH, &srM) == 2 &&
        swscanf(m_weatherSnap.sunset.c_str(), L"%d:%d", &ssH, &ssM) == 2) {
        int mins = (ssH * 60 + ssM) - (srH * 60 + srM);
        if (mins > 0) {
            wchar_t dl[32]; swprintf_s(dl, LText(L"Day: %dh %02dm", L"День: %dч %02dм"), mins / 60, mins % 60);
            dayLenTxt = dl;
        }
    }
    DrawTextAligned(srTxt.c_str(), m_fmtHud.Get(), { sunCard.left + 12.0f, sunCard.top, sunCard.left + 100.0f, sunCard.bottom }, MakeColor(1.00f, 0.80f, 0.30f, alpha));
    DrawTextAligned(dayLenTxt.c_str(), m_fmtSmall.Get(), { sunCard.left + 96.0f, sunCard.top, sunCard.right - 96.0f, sunCard.bottom }, SecondaryText(0.86f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    DrawTextAligned(ssTxt.c_str(), m_fmtHud.Get(), { sunCard.right - 100.0f, sunCard.top, sunCard.right - 12.0f, sunCard.bottom }, MakeColor(0.64f, 0.72f, 1.00f, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
    } // end if (m_weatherDetailsMode)

    // ---- FLOATING CITY PICKER POPUP OVERLAY (WITH LIVE GLOBAL SEARCH) ----
    if (m_weatherCityPickerOpen) {
        D2D1_RECT_F dimR = { pillRect.left + 4.0f, pillRect.top + 43.0f, pillRect.right - 4.0f, pillRect.bottom - 4.0f };
        D2D1_ROUNDED_RECT drr = { dimR, 22.0f, 22.0f };
        D2D1_COLOR_F dbg = MakeColor(0.02f, 0.02f, 0.04f, 0.74f * alpha);
        ID2D1SolidColorBrush* db2 = GetSolidBrush(dbg);
        if (db2) m_rt->FillRoundedRectangle(&drr, db2);

        float cx = (dimR.left + dimR.right) * 0.5f;
        float cy = (dimR.top + dimR.bottom) * 0.5f;
        float popW = 486.0f, popH = 322.0f;
        D2D1_RECT_F popR = { cx - popW * 0.5f, cy - popH * 0.5f, cx + popW * 0.5f, cy + popH * 0.5f };
        D2D1_ROUNDED_RECT prr = { popR, 18.0f, 18.0f };
        D2D1_COLOR_F pbg = m_prefs.lightTheme ? MakeColor(0.97f, 0.97f, 0.99f, 0.99f * alpha) : MakeColor(0.09f, 0.09f, 0.11f, 0.99f * alpha);
        ID2D1SolidColorBrush* pb = GetSolidBrush(pbg);
        if (pb) m_rt->FillRoundedRectangle(&prr, pb);
        D2D1_COLOR_F prim = SurfaceFill(0.24f, 0.20f, alpha);
        ID2D1SolidColorBrush* prb = GetSolidBrush(prim);
        if (prb) m_rt->DrawRoundedRectangle(&prr, prb, 1.2f);

        // Header: Title + [✕]
        DrawTextAligned(LText(L"Search & Select City", L"Поиск и выбор города"), m_fmtHud.Get(), { popR.left + 16.0f, popR.top + 11.0f, popR.right - 46.0f, popR.top + 33.0f }, PrimaryText(0.96f * alpha));

        D2D1_RECT_F closeBtn = { popR.right - 36.0f, popR.top + 11.0f, popR.right - 12.0f, popR.top + 33.0f };
        {
            D2D1_ROUNDED_RECT crr = { closeBtn, 9.0f, 9.0f };
            D2D1_COLOR_F cbg = SurfaceFill(0.14f, 0.12f, alpha);
            ID2D1SolidColorBrush* cb = GetSolidBrush(cbg);
            if (cb) m_rt->FillRoundedRectangle(&crr, cb);
            DrawTextAligned(L"✕", m_fmtSmall.Get(), closeBtn, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Live Search Input Box (popR.top + 40 .. popR.top + 72)
        D2D1_RECT_F sBox = { popR.left + 14.0f, popR.top + 40.0f, popR.right - 14.0f, popR.top + 72.0f };
        {
            D2D1_ROUNDED_RECT srr = { sBox, 10.0f, 10.0f };
            D2D1_COLOR_F sbg = SurfaceFill(m_citySearchFocused ? 0.13f : 0.08f, m_citySearchFocused ? 0.11f : 0.07f, alpha);
            ID2D1SolidColorBrush* sb = GetSolidBrush(sbg);
            if (sb) m_rt->FillRoundedRectangle(&srr, sb);
            D2D1_COLOR_F srim = m_citySearchFocused ? WithAlpha(m_palette.primary, 0.78f * alpha) : SurfaceFill(0.18f, 0.15f, alpha);
            ID2D1SolidColorBrush* srb = GetSolidBrush(srim);
            if (srb) m_rt->DrawRoundedRectangle(&srr, srb, m_citySearchFocused ? 1.5f : 1.0f);

            DrawTextAligned(L"🔍", m_fmtSmall.Get(), { sBox.left + 8.0f, sBox.top, sBox.left + 30.0f, sBox.bottom }, SecondaryText(0.82f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

            bool caretVis = m_citySearchFocused && (fmodf(m_elapsedTime, 1.0f) < 0.55f);
            if (m_citySearchQuery.empty()) {
                std::wstring ph = caretVis ? LText(L"| Type a city name...", L"| Введите название города...") : LText(L"Type a city name...", L"Введите название города...");
                DrawTextAligned(ph.c_str(), m_fmtSubtitle.Get(), { sBox.left + 32.0f, sBox.top, sBox.right - 14.0f, sBox.bottom }, SecondaryText(0.62f * alpha));
            } else {
                std::wstring shown = m_citySearchQuery + (caretVis ? L"|" : L"");
                DrawTextAligned(shown.c_str(), m_fmtSubtitle.Get(), { sBox.left + 32.0f, sBox.top, sBox.right - 36.0f, sBox.bottom }, PrimaryText(0.96f * alpha));
                D2D1_RECT_F clrR = { sBox.right - 30.0f, sBox.top + 5.0f, sBox.right - 8.0f, sBox.bottom - 5.0f };
                D2D1_ROUNDED_RECT clrr = { clrR, 7.0f, 7.0f };
                D2D1_COLOR_F clbg = SurfaceFill(0.16f, 0.14f, alpha);
                ID2D1SolidColorBrush* clb = GetSolidBrush(clbg);
                if (clb) m_rt->FillRoundedRectangle(&clrr, clb);
                DrawTextAligned(L"✕", m_fmtSmall.Get(), clrR, SecondaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
        }

        if (!m_citySearchQuery.empty()) {
            // Mode A: Live Global City Search Results
            DrawTextAligned(LText(L"Search Results", L"Результаты поиска"), m_fmtSmall.Get(), { popR.left + 16.0f, popR.top + 78.0f, popR.right - 16.0f, popR.top + 93.0f }, SecondaryText(0.78f * alpha));
            float resTop = popR.top + 96.0f, resRowH = 35.0f;
            if (m_citySearchQuery.size() < 2) {
                DrawTextAligned(LText(L"Type at least 2 characters to search...", L"Введите минимум 2 буквы для поиска города..."), m_fmtSubtitle.Get(),
                                { popR.left + 16.0f, resTop + 20.0f, popR.right - 16.0f, resTop + 56.0f }, SecondaryText(0.72f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            } else if (m_citySearchLoading && m_citySearchResults.empty()) {
                DrawTextAligned(LText(L"Searching cities...", L"Ищем города..."), m_fmtSubtitle.Get(),
                                { popR.left + 16.0f, resTop + 20.0f, popR.right - 16.0f, resTop + 56.0f }, SecondaryText(0.80f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            } else if (m_citySearchResults.empty()) {
                DrawTextAligned(LText(L"No cities found — check spelling", L"Ничего не найдено — проверьте написание"), m_fmtSubtitle.Get(),
                                { popR.left + 16.0f, resTop + 20.0f, popR.right - 16.0f, resTop + 56.0f }, SecondaryText(0.74f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            } else {
                int visRes = static_cast<int>(m_citySearchResults.size()) > 6 ? 6 : static_cast<int>(m_citySearchResults.size());
                for (int i = 0; i < visRes; ++i) {
                    float y0 = resTop + static_cast<float>(i) * resRowH;
                    D2D1_RECT_F rr = { popR.left + 14.0f, y0, popR.right - 14.0f, y0 + 31.0f };
                    bool hov = m_isHovered && m_rawMouseDipX >= rr.left && m_rawMouseDipX <= rr.right && m_rawMouseDipY >= rr.top && m_rawMouseDipY <= rr.bottom;
                    D2D1_ROUNDED_RECT rrr = { rr, 9.0f, 9.0f };
                    D2D1_COLOR_F rbg = hov ? WithAlpha(m_palette.primary, 0.24f * alpha) : SurfaceFill(0.08f, 0.07f, alpha);
                    ID2D1SolidColorBrush* rb = GetSolidBrush(rbg);
                    if (rb) m_rt->FillRoundedRectangle(&rrr, rb);

                    const auto& item = m_citySearchResults[i];
                    std::wstring sub;
                    if (!item.admin1.empty() && _wcsicmp(item.admin1.c_str(), item.name.c_str()) != 0) sub = item.admin1;
                    if (!item.country.empty()) {
                        if (!sub.empty()) sub += L", ";
                        sub += item.country;
                    }
                    if (!sub.empty()) {
                        DrawTextAligned(item.name.c_str(), m_fmtSmall.Get(), { rr.left + 10.0f, rr.top + 2.0f, rr.right - 84.0f, rr.top + 16.5f }, PrimaryText(0.96f * alpha));
                        DrawTextAligned(sub.c_str(), m_fmtSmall.Get(), { rr.left + 10.0f, rr.top + 15.5f, rr.right - 84.0f, rr.bottom - 1.5f }, SecondaryText(0.72f * alpha));
                    } else {
                        DrawTextAligned(item.name.c_str(), m_fmtSubtitle.Get(), { rr.left + 10.0f, rr.top, rr.right - 84.0f, rr.bottom }, PrimaryText(0.96f * alpha));
                    }

                    D2D1_RECT_F addR = { rr.right - 76.0f, rr.top + 5.0f, rr.right - 8.0f, rr.bottom - 5.0f };
                    D2D1_ROUNDED_RECT arr = { addR, 10.0f, 10.0f };
                    D2D1_COLOR_F abg = MakeColor(0.20f, 0.88f, 0.58f, (hov ? 0.34f : 0.20f) * alpha);
                    ID2D1SolidColorBrush* ab = GetSolidBrush(abg);
                    if (ab) m_rt->FillRoundedRectangle(&arr, ab);
                    DrawTextAligned(LText(L"+ Select", L"+ Выбрать"), m_fmtSmall.Get(), addR, MakeColor(0.24f, 0.94f, 0.64f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
                }
            }
        } else {
            // Mode B: My Saved Cities + Quick Popular Cities
            DrawTextAligned(LText(L"Saved Cities", L"Мои города"), m_fmtSmall.Get(), { popR.left + 16.0f, popR.top + 78.0f, popR.right - 16.0f, popR.top + 93.0f }, SecondaryText(0.78f * alpha));
            float myTop = popR.top + 95.0f, myRowH = 26.0f;
            float cGap = 8.0f;
            float cW = (popW - 28.0f - cGap) * 0.5f;
            int totalSlots = 1 + static_cast<int>(m_prefs.savedCities.size());
            for (int i = 0; i < totalSlots; ++i) {
                int col = i % 2, row = i / 2;
                float x0 = popR.left + 14.0f + static_cast<float>(col) * (cW + cGap);
                float y0 = myTop + static_cast<float>(row) * myRowH;
                D2D1_RECT_F cr = { x0, y0, x0 + cW, y0 + 22.0f };
                bool sel = (m_prefs.activeCityIdx == i);
                bool hov = m_isHovered && m_rawMouseDipX >= cr.left && m_rawMouseDipX <= cr.right && m_rawMouseDipY >= cr.top && m_rawMouseDipY <= cr.bottom;
                D2D1_ROUNDED_RECT crr = { cr, 8.0f, 8.0f };
                D2D1_COLOR_F cbg = sel ? WithAlpha(m_palette.primary, 0.28f * alpha) : SurfaceFill(hov ? 0.14f : 0.08f, hov ? 0.12f : 0.07f, alpha);
                ID2D1SolidColorBrush* cb = GetSolidBrush(cbg);
                if (cb) m_rt->FillRoundedRectangle(&crr, cb);

                std::wstring lbl = (i == 0) ? std::wstring(LText(L"📍 Auto (IP)", L"📍 Авто (по IP)")) : m_prefs.savedCities[i - 1];
                if (sel) lbl = L"✓ " + lbl;
                DrawTextAligned(lbl.c_str(), m_fmtSmall.Get(), { cr.left + 8.0f, cr.top, cr.right - (i > 0 ? 24.0f : 8.0f), cr.bottom },
                                sel ? WithAlpha(m_palette.primary, alpha) : PrimaryText(0.92f * alpha));
                if (i > 0) {
                    DrawTextAligned(L"✕", m_fmtSmall.Get(), { cr.right - 22.0f, cr.top, cr.right - 4.0f, cr.bottom },
                                    MakeColor(0.96f, 0.42f, 0.46f, 0.85f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
                }
            }

            // Quick Popular Cities (4 x 3)
            static constexpr const wchar_t* kPopShortEn[12] = {
                L"London", L"New York", L"Tokyo", L"Paris",
                L"Berlin", L"Dubai", L"Sydney", L"Singapore",
                L"Seoul", L"Toronto", L"Madrid", L"Moscow"
            };
            static constexpr const wchar_t* kPopShortRu[12] = {
                L"Москва", L"СПб", L"Казань", L"Екб",
                L"Новосиб.", L"Сочи", L"Краснодар", L"Минск",
                L"Алматы", L"Дубай", L"Лондон", L"Токио"
            };
            const wchar_t* const* kPopShort = IsRussianUi() ? kPopShortRu : kPopShortEn;
            float popTop = popR.bottom - 92.0f, popRowH = 26.0f;
            DrawTextAligned(LText(L"Quick Add", L"Быстро добавить"), m_fmtSmall.Get(), { popR.left + 16.0f, popTop - 16.0f, popR.right - 16.0f, popTop - 1.0f }, SecondaryText(0.78f * alpha));
            float qGap = 6.0f;
            float qW = (popW - 28.0f - qGap * 3.0f) / 4.0f;
            for (int i = 0; i < 12; ++i) {
                int col = i % 4, row = i / 4;
                float x0 = popR.left + 14.0f + static_cast<float>(col) * (qW + qGap);
                float y0 = popTop + static_cast<float>(row) * popRowH;
                D2D1_RECT_F qr = { x0, y0, x0 + qW, y0 + 22.0f };
                bool hov = m_isHovered && m_rawMouseDipX >= qr.left && m_rawMouseDipX <= qr.right && m_rawMouseDipY >= qr.top && m_rawMouseDipY <= qr.bottom;
                D2D1_ROUNDED_RECT qrr = { qr, 7.5f, 7.5f };
                D2D1_COLOR_F qbg = SurfaceFill(hov ? 0.16f : 0.08f, hov ? 0.14f : 0.07f, alpha);
                ID2D1SolidColorBrush* qb = GetSolidBrush(qbg);
                if (qb) m_rt->FillRoundedRectangle(&qrr, qb);
                DrawTextAligned(kPopShort[i], m_fmtSmall.Get(), qr, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
        }
    }
}

void DynamicIslandApp::DrawTabSystem(const D2D1_RECT_F& pillRect, float alpha) {
    float padX = 18.0f;
    float innerL = pillRect.left + padX;
    float innerR = pillRect.right - padX;
    float innerW = innerR - innerL;

    auto isHov = [&](const D2D1_RECT_F& r) -> bool {
        return m_isHovered && m_rawMouseDipX >= r.left && m_rawMouseDipX <= r.right &&
               m_rawMouseDipY >= r.top && m_rawMouseDipY <= r.bottom;
    };

    // ========================================================================
    // Section 1: Sound & Display Sliders Card (top + 50 .. top + 128)
    // ========================================================================
    D2D1_RECT_F slCard = { innerL, pillRect.top + 50.0f, innerR, pillRect.top + 128.0f };
    {
        D2D1_ROUNDED_RECT rr = { slCard, 15.0f, 15.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.075f, 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        D2D1_COLOR_F rim = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
        if (rb) m_rt->DrawRoundedRectangle(&rr, rb, 1.0f);
    }

    float barL = pillRect.left + 62.0f, barR = pillRect.right - 68.0f;

    // Row 1: Hover-Aware Volume Slider
    float r1Y = pillRect.top + 70.0f;
    float hV = ClampF(m_springSliderHover[0].value, 0.0f, 1.0f);
    if (hV > 0.01f) {
        D2D1_ROUNDED_RECT rb = { { innerL + 6.0f, r1Y - 15.5f, innerR - 6.0f, r1Y + 15.5f }, 11.0f, 11.0f };
        D2D1_COLOR_F rc = SurfaceFill(0.07f * hV, 0.06f * hV, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(rc);
        if (b) m_rt->FillRoundedRectangle(&rb, b);
    }
    float vLvl = m_volumeMuted ? 0.0f : ClampF(m_springVolVal.value, 0.0f, 1.0f);
    float bh1 = 8.0f + 2.5f * hV;
    DrawSpeakerIcon(pillRect.left + 38.0f, r1Y, vLvl, m_volumeMuted, alpha);
    {
        D2D1_ROUNDED_RECT bgRR = { { barL, r1Y - bh1 * 0.5f, barR, r1Y + bh1 * 0.5f }, bh1 * 0.5f, bh1 * 0.5f };
        D2D1_COLOR_F bg = SurfaceFill(0.14f, 0.12f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&bgRR, b);
        if (vLvl > 0.005f) {
            float fillR = LerpF(barL + bh1, barR, vLvl);
            D2D1_ROUNDED_RECT fgRR = { { barL, r1Y - bh1 * 0.5f, fillR, r1Y + bh1 * 0.5f }, bh1 * 0.5f, bh1 * 0.5f };
            if (auto* fg = GetLinearGradBrush2(WithAlpha(m_palette.primary, alpha), WithAlpha(m_palette.secondary, alpha), { barL, r1Y }, { barR, r1Y })) {
                m_rt->FillRoundedRectangle(&fgRR, fg);
            }
            if (hV > 0.05f) {
                D2D1_COLOR_F tc = PrimaryText(0.95f * hV * alpha);
                ID2D1SolidColorBrush* tb = GetSolidBrush(tc);
                if (tb) { D2D1_ELLIPSE el = { { fillR - bh1 * 0.35f, r1Y }, (bh1 * 0.5f + 1.5f) * hV, (bh1 * 0.5f + 1.5f) * hV }; m_rt->FillEllipse(&el, tb); }
            }
        }
        wchar_t vb[16]; if (m_volumeMuted) wcscpy_s(vb, L"MUTE"); else swprintf_s(vb, L"%d%%", static_cast<int>(roundf(vLvl * 100.0f)));
        DrawTextAligned(vb, m_fmtHud.Get(), { barR + 6.0f, r1Y - 11.0f, innerR - 10.0f, r1Y + 11.0f }, m_volumeMuted ? MakeColor(0.96f, 0.34f, 0.40f, alpha) : PrimaryText(0.94f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
    }

    // Row 2: Hover-Aware Brightness Slider
    float r2Y = pillRect.top + 106.0f;
    float hB = ClampF(m_springSliderHover[1].value, 0.0f, 1.0f);
    if (hB > 0.01f && m_brightnessSupported) {
        D2D1_ROUNDED_RECT rb = { { innerL + 6.0f, r2Y - 15.5f, innerR - 6.0f, r2Y + 15.5f }, 11.0f, 11.0f };
        D2D1_COLOR_F rc = MakeColor(1.0f, 0.80f, 0.30f, 0.08f * hB * alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(rc);
        if (b) m_rt->FillRoundedRectangle(&rb, b);
    }
    float bLvl = ClampF(m_springBrightVal.value, 0.0f, 1.0f);
    float bh2 = 8.0f + 2.5f * hB;
    DrawSunIcon(pillRect.left + 38.0f, r2Y, bLvl, m_brightnessSupported ? alpha : alpha * 0.45f);
    {
        D2D1_ROUNDED_RECT bgRR = { { barL, r2Y - bh2 * 0.5f, barR, r2Y + bh2 * 0.5f }, bh2 * 0.5f, bh2 * 0.5f };
        D2D1_COLOR_F bg = SurfaceFill(0.14f, 0.12f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&bgRR, b);
        if (m_brightnessSupported && bLvl > 0.005f) {
            float fillR = LerpF(barL + bh2, barR, bLvl);
            D2D1_ROUNDED_RECT fgRR = { { barL, r2Y - bh2 * 0.5f, fillR, r2Y + bh2 * 0.5f }, bh2 * 0.5f, bh2 * 0.5f };
            if (auto* fg = GetLinearGradBrush2(MakeColor(1.0f, 0.78f, 0.22f, alpha), MakeColor(0.98f, 0.52f, 0.14f, alpha), { barL, r2Y }, { barR, r2Y })) {
                m_rt->FillRoundedRectangle(&fgRR, fg);
            }
            if (hB > 0.05f) {
                D2D1_COLOR_F tc = PrimaryText(0.95f * hB * alpha);
                ID2D1SolidColorBrush* tb = GetSolidBrush(tc);
                if (tb) { D2D1_ELLIPSE el = { { fillR - bh2 * 0.35f, r2Y }, (bh2 * 0.5f + 1.5f) * hB, (bh2 * 0.5f + 1.5f) * hB }; m_rt->FillEllipse(&el, tb); }
            }
        }
        wchar_t bb[16]; if (m_brightnessSupported) swprintf_s(bb, L"%d%%", static_cast<int>(roundf(bLvl * 100.0f))); else wcscpy_s(bb, L"—");
        DrawTextAligned(bb, m_fmtHud.Get(), { barR + 6.0f, r2Y - 11.0f, innerR - 10.0f, r2Y + 11.0f }, PrimaryText(0.94f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
    }

    // ========================================================================
    // Section 2: 4 Control Center Tiles (Mic | Keep Awake | Timer | Calendar)
    // ========================================================================
    float ccTop = pillRect.top + 136.0f, ccBot = pillRect.top + 194.0f;
    float tGap = 8.0f;
    float tW = (innerW - tGap * 3.0f) / 4.0f;
    float tH = ccBot - ccTop;

    auto drawCtrlTile = [&](int idx, const wchar_t* title, const wchar_t* sub, bool active, const D2D1_COLOR_F& accent, bool isMic = false) {
        float x0 = innerL + static_cast<float>(idx) * (tW + tGap);
        D2D1_RECT_F tr = { x0, ccTop, x0 + tW, ccBot };
        bool hov = !m_timerPopupOpen && !m_calPopupOpen && isHov(tr);
        D2D1_ROUNDED_RECT rr = { tr, 14.0f, 14.0f };
        D2D1_COLOR_F bg = active ? WithAlpha(accent, (hov ? 0.28f : 0.20f) * alpha)
                                 : SurfaceFill(hov ? 0.12f : 0.075f, hov ? 0.10f : 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        D2D1_COLOR_F rim = active ? WithAlpha(accent, 0.45f * alpha) : SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
        if (rb) m_rt->DrawRoundedRectangle(&rr, rb, 1.0f);

        float textL = x0 + 11.0f;
        if (isMic) {
            D2D1_COLOR_F ic = active ? WithAlpha(accent, alpha) : PrimaryText(0.90f * alpha);
            DrawMicIcon(x0 + 21.0f, ccTop + tH * 0.5f, 0.84f, m_micMuted, ic);
            textL = x0 + 35.0f;
        }
        DrawTextAligned(title, m_fmtHud.Get(), { textL, ccTop + 9.0f, x0 + tW - 8.0f, ccTop + 30.0f },
                        active ? WithAlpha(accent, alpha) : PrimaryText(0.95f * alpha));
        DrawTextAligned(sub, m_fmtSmall.Get(), { textL, ccTop + 31.0f, x0 + tW - 8.0f, ccBot - 8.0f },
                        active ? WithAlpha(accent, 0.88f * alpha) : SecondaryText(0.76f * alpha));
    };

    drawCtrlTile(0, LText(L"Microphone", L"Микрофон"), m_micMuted ? LText(L"Muted", L"Выключен") : LText(L"Active", L"Включён"), m_micMuted, MakeColor(0.96f, 0.34f, 0.40f), true);
    drawCtrlTile(1, LText(L"Keep Awake", L"Не засыпать"), m_caffeineOn ? LText(L"Active ✓", L"Активен ✓") : LText(L"Off", L"Выкл."), m_caffeineOn, MakeColor(1.00f, 0.76f, 0.24f));

    wchar_t tSub[32];
    if (m_timerRemSec > 0.5f) {
        int tot = static_cast<int>(ceilf(m_timerRemSec));
        int hh = tot / 3600, mm = (tot % 3600) / 60, ss = tot % 60;
        if (hh > 0) swprintf_s(tSub, L"%d:%02d:%02d", hh, mm, ss);
        else swprintf_s(tSub, L"%s %02d:%02d", m_timerRunning ? L"▶" : L"⏸", mm, ss);
    } else {
        if (m_timerSetH > 0) swprintf_s(tSub, LText(L"%dh %02dm • set", L"%dч %02dм • настр."), m_timerSetH, m_timerSetM);
        else swprintf_s(tSub, LText(L"%02d:%02d • set", L"%02d:%02d • настр."), m_timerSetM, m_timerSetS);
    }
    drawCtrlTile(2, LText(L"⏱ Timer", L"⏱ Таймер"), tSub, m_timerRunning, m_palette.primary);

    SYSTEMTIME cst = {};
    GetLocalTime(&cst);
    int todayEvCount = 0;
    for (const auto& ev : m_prefs.calEvents) {
        if (!ev.fired && ev.year == cst.wYear && ev.month == cst.wMonth && ev.day == cst.wDay) ++todayEvCount;
    }
    static constexpr const wchar_t* kShortMonEn[12] = { L"Jan", L"Feb", L"Mar", L"Apr", L"May", L"Jun", L"Jul", L"Aug", L"Sep", L"Oct", L"Nov", L"Dec" };
    static constexpr const wchar_t* kShortMonRu[12] = { L"янв", L"фев", L"мар", L"апр", L"май", L"июн", L"июл", L"авг", L"сен", L"окт", L"ноя", L"дек" };
    const wchar_t* const* kShortMon = IsRussianUi() ? kShortMonRu : kShortMonEn;
    wchar_t cSub[40] = {};
    if (todayEvCount > 0) _snwprintf_s(cSub, _TRUNCATE, LText(L"%u %s • %d ev.", L"%u %s • %d соб."), cst.wDay, kShortMon[(cst.wMonth - 1) % 12], todayEvCount);
    else _snwprintf_s(cSub, _TRUNCATE, LText(L"%u %s • open", L"%u %s • открыть"), cst.wDay, kShortMon[(cst.wMonth - 1) % 12]);
    drawCtrlTile(3, LText(L"📅 Calendar", L"📅 Календарь"), cSub, todayEvCount > 0, MakeColor(0.24f, 0.80f, 1.00f));

    // ========================================================================
    // Section 3: App Launcher (left) + Compact Connected USB Drives (right)
    // ========================================================================
    std::vector<const DiskDriveInfo*> usbList;
    for (const auto& d : m_disks) {
        if (d.isUsbOrRemovable && usbList.size() < 4) usbList.push_back(&d);
    }
    bool hasUsb = !usbList.empty();
    float alTop = pillRect.top + 202.0f;
    float alBot = pillRect.bottom - 56.0f;
    float usbColW = 248.0f, colGap = 10.0f;
    float alL = innerL;
    float alR = hasUsb ? (innerR - usbColW - colGap) : innerR;

    // Left Card: App Launcher
    {
        D2D1_RECT_F alCard = { alL, alTop, alR, alBot };
        D2D1_ROUNDED_RECT rr = { alCard, 14.0f, 14.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.075f, 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        D2D1_COLOR_F rim = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
        if (rb) m_rt->DrawRoundedRectangle(&rr, rb, 1.0f);

        DrawTextAligned(hasUsb ? LText(L"Quick Launch", L"Быстрый запуск") : LText(L"Quick Launch  •  drop a file or folder", L"Быстрый запуск  •  перетащите файл/папку"), m_fmtSmall.Get(),
                        { alL + 12.0f, alTop + 5.0f, alR - 12.0f, alTop + 23.0f }, SecondaryText(0.78f * alpha));

        float gL = alL + 8.0f, gR = alR - 8.0f;
        float gGap = 6.0f;
        int cols = hasUsb ? 2 : 4;
        float cW = (gR - gL - gGap * static_cast<float>(cols - 1)) / static_cast<float>(cols);
        float rowH = hasUsb ? 28.5f : 34.0f;
        float cellH = hasUsb ? 24.5f : 29.0f;
        for (int i = 0; i < 8; ++i) {
            int col = i % cols, row = i / cols;
            float x0 = gL + static_cast<float>(col) * (cW + gGap);
            float y0 = alTop + 28.0f + static_cast<float>(row) * rowH;
            if (y0 + cellH > alBot - 3.0f) break;
            D2D1_RECT_F cr = { x0, y0, x0 + cW, y0 + cellH };
            D2D1_ROUNDED_RECT crr = { cr, 8.5f, 8.5f };
            if (i < static_cast<int>(m_prefs.pinnedApps.size())) {
                bool hov = !m_timerPopupOpen && !m_calPopupOpen && !m_appAddMenuOpen && isHov(cr);
                D2D1_COLOR_F cbg = SurfaceFill(hov ? 0.16f : 0.095f, hov ? 0.14f : 0.08f, alpha);
                ID2D1SolidColorBrush* cb = GetSolidBrush(cbg);
                if (cb) m_rt->FillRoundedRectangle(&crr, cb);
                DrawTextAligned(m_prefs.pinnedApps[i].name.c_str(), m_fmtSmall.Get(),
                                { cr.left + 8.0f, cr.top, cr.right - (hov ? 22.0f : 8.0f), cr.bottom }, PrimaryText(0.94f * alpha));
                if (hov) {
                    DrawTextAligned(L"✕", m_fmtSmall.Get(), { cr.right - 20.0f, cr.top, cr.right - 4.0f, cr.bottom },
                                    MakeColor(0.96f, 0.40f, 0.44f, 0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
                }
            } else {
                bool hov = !m_timerPopupOpen && !m_calPopupOpen && !m_appAddMenuOpen && isHov(cr);
                D2D1_COLOR_F cbg = SurfaceFill(hov ? 0.08f : 0.035f, hov ? 0.07f : 0.03f, alpha);
                ID2D1SolidColorBrush* cb = GetSolidBrush(cbg);
                if (cb) m_rt->FillRoundedRectangle(&crr, cb);
                DrawTextAligned(LText(L"+ empty", L"+ пусто"), m_fmtSmall.Get(), cr, SecondaryText((hov ? 0.62f : 0.32f) * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
        }
    }

    // Right Card (compact): Connected USB / Removable Drives
    if (hasUsb) {
        float usbL = innerR - usbColW, usbR = innerR;
        D2D1_RECT_F uCard = { usbL, alTop, usbR, alBot };
        D2D1_ROUNDED_RECT rr = { uCard, 14.0f, 14.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.075f, 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        D2D1_COLOR_F rim = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
        if (rb) m_rt->DrawRoundedRectangle(&rr, rb, 1.0f);

        DrawTextAligned(LText(L"🔌 USB Drives", L"🔌 USB-диски"), m_fmtSmall.Get(),
                        { usbL + 10.0f, alTop + 5.0f, usbR - 10.0f, alTop + 22.0f }, SecondaryText(0.82f * alpha));

        float itemH = 56.0f;
        for (size_t i = 0; i < usbList.size(); ++i) {
            const DiskDriveInfo* d = usbList[i];
            float ry0 = alTop + 25.0f + static_cast<float>(i) * itemH;
            D2D1_RECT_F itemR = { usbL + 7.0f, ry0, usbR - 7.0f, ry0 + 52.0f };
            D2D1_ROUNDED_RECT itemRR = { itemR, 10.0f, 10.0f };
            D2D1_COLOR_F ibg = SurfaceFill(0.065f, 0.055f, alpha);
            ID2D1SolidColorBrush* ibb = GetSolidBrush(ibg);
            if (ibb) m_rt->FillRoundedRectangle(&itemRR, ibb);

            DrawUsbIcon(itemR.left + 12.0f, ry0 + 13.0f, 0.66f, MakeColor(0.18f, 0.88f, 0.62f, alpha));
            std::wstring dTitle = d->label + L" (" + d->letter + L":)";
            wchar_t dFree[40] = {};
            _snwprintf_s(dFree, _TRUNCATE, LText(L"%.0f/%.0f GB", L"%.0f/%.0f ГБ"), d->freeGb, d->totalGb);
            DrawTextAligned(dTitle.c_str(), m_fmtSmall.Get(), { itemR.left + 24.0f, ry0 + 3.0f, itemR.right - 66.0f, ry0 + 22.0f }, PrimaryText(0.95f * alpha));
            DrawTextAligned(dFree, m_fmtSmall.Get(),  { itemR.right - 68.0f, ry0 + 3.0f, itemR.right - 6.0f, ry0 + 22.0f }, SecondaryText(0.70f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

            float btnGap = 5.0f;
            float bW = (itemR.right - itemR.left - 12.0f - btnGap) * 0.5f;
            D2D1_RECT_F openR  = { itemR.left + 6.0f, ry0 + 25.0f, itemR.left + 6.0f + bW, ry0 + 47.0f };
            D2D1_RECT_F ejectR = { openR.right + btnGap, ry0 + 25.0f, itemR.right - 6.0f, ry0 + 47.0f };
            bool hO = !m_timerPopupOpen && !m_calPopupOpen && !m_appAddMenuOpen && isHov(openR);
            bool hE = !m_timerPopupOpen && !m_calPopupOpen && !m_appAddMenuOpen && isHov(ejectR);

            D2D1_ROUNDED_RECT orr = { openR, 9.5f, 9.5f };
            D2D1_COLOR_F obg = MakeColor(0.16f, 0.86f, 0.60f, (hO ? 0.34f : 0.22f) * alpha);
            ID2D1SolidColorBrush* ob = GetSolidBrush(obg);
            if (ob) m_rt->FillRoundedRectangle(&orr, ob);
            DrawTextAligned(LText(L"Open", L"Открыть"), m_fmtSmall.Get(), openR, MakeColor(0.24f, 0.94f, 0.68f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

            D2D1_ROUNDED_RECT err = { ejectR, 9.5f, 9.5f };
            D2D1_COLOR_F ebg = hE ? MakeColor(1.0f, 0.66f, 0.20f, 0.30f * alpha) : SurfaceFill(0.12f, 0.10f, alpha);
            ID2D1SolidColorBrush* eb = GetSolidBrush(ebg);
            if (eb) m_rt->FillRoundedRectangle(&err, eb);
            DrawTextAligned(LText(L"⏏ Eject", L"⏏ Извлечь"), m_fmtSmall.Get(), ejectR, hE ? MakeColor(1.0f, 0.78f, 0.32f, alpha) : PrimaryText(0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    }

    // Dropdown Menu for [+ пусто] in App Launcher (2 options: Browse file | From clipboard)
    if (m_appAddMenuOpen && !m_timerPopupOpen && !m_calPopupOpen) {
        float mCx = (alL + alR) * 0.5f;
        float mL = mCx - 102.0f, mR = mCx + 102.0f;
        float mT = alTop + 42.0f, mB = mT + 62.0f;
        D2D1_RECT_F mRect = { mL, mT, mR, mB };
        D2D1_ROUNDED_RECT mrr = { mRect, 11.0f, 11.0f };
        D2D1_COLOR_F mbg = m_prefs.lightTheme ? MakeColor(0.97f, 0.97f, 0.99f, 0.99f * alpha) : MakeColor(0.10f, 0.10f, 0.13f, 0.99f * alpha);
        ID2D1SolidColorBrush* mb = GetSolidBrush(mbg);
        if (mb) m_rt->FillRoundedRectangle(&mrr, mb);
        D2D1_COLOR_F mrim = SurfaceFill(0.26f, 0.22f, alpha);
        ID2D1SolidColorBrush* mrb = GetSolidBrush(mrim);
        if (mrb) m_rt->DrawRoundedRectangle(&mrr, mrb, 1.1f);

        const wchar_t* optLbls[2] = { LText(L"📁 Browse file...", L"📁 Выбрать файл..."), LText(L"📋 From clipboard", L"📋 Из буфера обмена") };
        for (int o = 0; o < 2; ++o) {
            D2D1_RECT_F orr = { mL + 4.0f, mT + 4.0f + o * 27.0f, mR - 4.0f, mT + 30.0f + o * 27.0f };
            bool hov = isHov(orr);
            if (hov) {
                D2D1_ROUNDED_RECT hrr = { orr, 7.5f, 7.5f };
                D2D1_COLOR_F hbg = WithAlpha(m_palette.primary, 0.26f * alpha);
                ID2D1SolidColorBrush* hb = GetSolidBrush(hbg);
                if (hb) m_rt->FillRoundedRectangle(&hrr, hb);
            }
            DrawTextAligned(optLbls[o], m_fmtSmall.Get(), { orr.left + 8.0f, orr.top, orr.right - 6.0f, orr.bottom }, PrimaryText(0.95f * alpha));
        }
    }

    // ========================================================================
    // Section 4: Bottom Row — 4 Quick System Utilities (with 2-step confirms)
    // ========================================================================
    float uTop = pillRect.bottom - 46.0f, uBot = pillRect.bottom - 14.0f;
    float uGap = 8.0f;
    float uBtnW = (innerW - uGap * 3.0f) / 4.0f;
    static constexpr const wchar_t* kUtilLabelsEn[4] = { L"🔒 Lock", L"🌙 Sleep", L"🗑 Trash", L"⚡ Task Mgr" };
    static constexpr const wchar_t* kUtilLabelsRu[4] = { L"🔒 Блокировка", L"🌙 Сон", L"🗑 Корзина", L"⚡ Диспетчер задач" };
    const wchar_t* const* kUtilLabels = IsRussianUi() ? kUtilLabelsRu : kUtilLabelsEn;
    for (int i = 0; i < 4; ++i) {
        float x0 = innerL + static_cast<float>(i) * (uBtnW + uGap);
        D2D1_RECT_F ur = { x0, uTop, x0 + uBtnW, uBot };
        bool hov = !m_timerPopupOpen && !m_calPopupOpen && isHov(ur);
        bool armed = (m_sysConfirmTimer > 0.0f) && ((i == 1 && m_sysConfirmAction == 1) || (i == 2 && m_sysConfirmAction == 2));
        D2D1_ROUNDED_RECT rr = { ur, 11.0f, 11.0f };
        D2D1_COLOR_F bg = armed
            ? (i == 1 ? MakeColor(1.00f, 0.62f, 0.18f, 0.30f * alpha) : MakeColor(0.96f, 0.30f, 0.36f, 0.30f * alpha))
            : SurfaceFill(hov ? 0.14f : 0.075f, hov ? 0.12f : 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        const wchar_t* lbl = armed ? (i == 1 ? LText(L"Sleep now?", L"Точно сон?") : LText(L"Empty?", L"Очистить?")) : kUtilLabels[i];
        D2D1_COLOR_F tc = armed
            ? (i == 1 ? MakeColor(1.00f, 0.78f, 0.28f, alpha) : MakeColor(1.00f, 0.44f, 0.48f, alpha))
            : SecondaryText((hov ? 0.96f : 0.86f) * alpha);
        DrawTextAligned(lbl, m_fmtSmall.Get(), ur, tc, DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    // ========================================================================
    // Floating Overlay A: Extended H:M:S Timer Popup
    // ========================================================================
    if (m_timerPopupOpen) {
        D2D1_RECT_F dimR = { pillRect.left + 4.0f, pillRect.top + 43.0f, pillRect.right - 4.0f, pillRect.bottom - 4.0f };
        D2D1_ROUNDED_RECT drr = { dimR, 22.0f, 22.0f };
        D2D1_COLOR_F dbg = MakeColor(0.02f, 0.02f, 0.04f, 0.76f * alpha);
        ID2D1SolidColorBrush* db2 = GetSolidBrush(dbg);
        if (db2) m_rt->FillRoundedRectangle(&drr, db2);

        float cx = (dimR.left + dimR.right) * 0.5f, cy = (dimR.top + dimR.bottom) * 0.5f;
        float popW = 432.0f, popH = 232.0f;
        D2D1_RECT_F popR = { cx - popW * 0.5f, cy - popH * 0.5f, cx + popW * 0.5f, cy + popH * 0.5f };
        D2D1_ROUNDED_RECT prr = { popR, 18.0f, 18.0f };
        D2D1_COLOR_F pbg = m_prefs.lightTheme ? MakeColor(0.97f, 0.97f, 0.99f, 0.99f * alpha) : MakeColor(0.09f, 0.09f, 0.11f, 0.99f * alpha);
        ID2D1SolidColorBrush* pb = GetSolidBrush(pbg);
        if (pb) m_rt->FillRoundedRectangle(&prr, pb);
        D2D1_COLOR_F prim = SurfaceFill(0.24f, 0.20f, alpha);
        ID2D1SolidColorBrush* prb = GetSolidBrush(prim);
        if (prb) m_rt->DrawRoundedRectangle(&prr, prb, 1.2f);

        DrawTextAligned(LText(L"⏱ Extended Timer (wheel / arrows)", L"⏱ Расширенный таймер (колесо / стрелки)"), m_fmtHud.Get(), { popR.left + 16.0f, popR.top + 10.0f, popR.right - 42.0f, popR.top + 32.0f }, PrimaryText(0.96f * alpha));
        D2D1_RECT_F xBtn = { popR.right - 34.0f, popR.top + 10.0f, popR.right - 12.0f, popR.top + 32.0f };
        DrawTextAligned(L"✕", m_fmtSmall.Get(), xBtn, SecondaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

        // 3 Columns: Hours | Minutes | Seconds
        const wchar_t* colNames[3] = { LText(L"Hours", L"Часы"), LText(L"Minutes", L"Минуты"), LText(L"Seconds", L"Секунды") };
        int colVals[3] = { m_timerSetH, m_timerSetM, m_timerSetS };
        float colW = (popW - 44.0f - 20.0f) / 3.0f;
        for (int c = 0; c < 3; ++c) {
            float x0 = popR.left + 22.0f + static_cast<float>(c) * (colW + 10.0f);
            D2D1_RECT_F cr = { x0, popR.top + 42.0f, x0 + colW, popR.top + 132.0f };
            D2D1_ROUNDED_RECT crr = { cr, 12.0f, 12.0f };
            D2D1_COLOR_F cbg = SurfaceFill(0.10f, 0.085f, alpha);
            ID2D1SolidColorBrush* cb = GetSolidBrush(cbg);
            if (cb) m_rt->FillRoundedRectangle(&crr, cb);

            DrawTextAligned(L"▲", m_fmtSmall.Get(), { cr.left, cr.top + 2.0f, cr.right, cr.top + 24.0f }, WithAlpha(m_palette.primary, 0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            wchar_t vb[16]; swprintf_s(vb, L"%02d", colVals[c]);
            DrawTextAligned(vb, m_fmtBigTemp.Get(), { cr.left, cr.top + 22.0f, cr.right, cr.top + 62.0f }, PrimaryText(0.98f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawTextAligned(colNames[c], m_fmtSmall.Get(), { cr.left, cr.top + 56.0f, cr.right, cr.top + 72.0f }, SecondaryText(0.72f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawTextAligned(L"▼", m_fmtSmall.Get(), { cr.left, cr.bottom - 22.0f, cr.right, cr.bottom - 2.0f }, WithAlpha(m_palette.primary, 0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Quick Presets Row: 1m | 5m | 15m | 30m | 1h | 2h
        static constexpr const wchar_t* kPreLblEn[6] = { L"1m", L"5m", L"15m", L"30m", L"1h", L"2h" };
        static constexpr const wchar_t* kPreLblRu[6] = { L"1м", L"5м", L"15м", L"30м", L"1ч", L"2ч" };
        const wchar_t* const* kPreLbl = IsRussianUi() ? kPreLblRu : kPreLblEn;
        float pW = (popW - 32.0f) / 6.0f;
        for (int i = 0; i < 6; ++i) {
            D2D1_RECT_F pr = { popR.left + 16.0f + i * pW + 2.0f, popR.top + 140.0f, popR.left + 16.0f + (i + 1) * pW - 2.0f, popR.top + 166.0f };
            bool hov = isHov(pr);
            D2D1_ROUNDED_RECT rrr = { pr, 8.0f, 8.0f };
            D2D1_COLOR_F bg = SurfaceFill(hov ? 0.16f : 0.09f, hov ? 0.14f : 0.08f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rrr, b);
            DrawTextAligned(kPreLbl[i], m_fmtSmall.Get(), pr, PrimaryText(0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Bottom Actions: [▶ Старт] | [Сброс] | [Закрыть]
        float bW = (popW - 32.0f - 16.0f) / 3.0f;
        const wchar_t* bLbl[3] = { LText(L"▶ Start", L"▶ Старт"), LText(L"Reset", L"Сброс"), LText(L"Close", L"Закрыть") };
        for (int i = 0; i < 3; ++i) {
            D2D1_RECT_F br = { popR.left + 16.0f + i * (bW + 8.0f), popR.bottom - 42.0f, popR.left + 16.0f + i * (bW + 8.0f) + bW, popR.bottom - 12.0f };
            bool hov = isHov(br);
            D2D1_ROUNDED_RECT brr = { br, 10.0f, 10.0f };
            D2D1_COLOR_F bg = (i == 0) ? MakeColor(0.18f, 0.88f, 0.56f, (hov ? 0.36f : 0.24f) * alpha)
                                       : SurfaceFill(hov ? 0.16f : 0.10f, hov ? 0.14f : 0.08f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&brr, b);
            DrawTextAligned(bLbl[i], m_fmtSmall.Get(), br, (i == 0) ? MakeColor(0.24f, 0.96f, 0.66f, alpha) : PrimaryText(0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    }

    // ========================================================================
    // Floating Overlay B: Monthly Calendar + Timed Events Popup
    // ========================================================================
    if (m_calPopupOpen) {
        D2D1_RECT_F dimR = { pillRect.left + 4.0f, pillRect.top + 43.0f, pillRect.right - 4.0f, pillRect.bottom - 4.0f };
        D2D1_ROUNDED_RECT drr = { dimR, 22.0f, 22.0f };
        D2D1_COLOR_F dbg = MakeColor(0.02f, 0.02f, 0.04f, 0.78f * alpha);
        ID2D1SolidColorBrush* db2 = GetSolidBrush(dbg);
        if (db2) m_rt->FillRoundedRectangle(&drr, db2);

        float cx = (dimR.left + dimR.right) * 0.5f, cy = (dimR.top + dimR.bottom) * 0.5f;
        float popW = 616.0f, popH = 380.0f;
        D2D1_RECT_F popR = { cx - popW * 0.5f, cy - popH * 0.5f, cx + popW * 0.5f, cy + popH * 0.5f };
        D2D1_ROUNDED_RECT prr = { popR, 18.0f, 18.0f };
        D2D1_COLOR_F pbg = m_prefs.lightTheme ? MakeColor(0.97f, 0.97f, 0.99f, 0.99f * alpha) : MakeColor(0.09f, 0.09f, 0.11f, 0.99f * alpha);
        ID2D1SolidColorBrush* pb = GetSolidBrush(pbg);
        if (pb) m_rt->FillRoundedRectangle(&prr, pb);
        D2D1_COLOR_F prim = SurfaceFill(0.24f, 0.20f, alpha);
        ID2D1SolidColorBrush* prb = GetSolidBrush(prim);
        if (prb) m_rt->DrawRoundedRectangle(&prr, prb, 1.2f);

        static constexpr const wchar_t* kFullMonthsEn[12] = {
            L"January", L"February", L"March", L"April", L"May", L"June",
            L"July", L"August", L"September", L"October", L"November", L"December"
        };
        static constexpr const wchar_t* kFullMonthsRu[12] = {
            L"Январь", L"Февраль", L"Март", L"Апрель", L"Май", L"Июнь",
            L"Июль", L"Август", L"Сентябрь", L"Октябрь", L"Ноябрь", L"Декабрь"
        };
        const wchar_t* const* kFullMonths = IsRussianUi() ? kFullMonthsRu : kFullMonthsEn;
        wchar_t mHdr[48];
        swprintf_s(mHdr, L"%s %d", kFullMonths[(m_calViewMonth - 1) % 12], m_calViewYear);

        // Header: [◂] Month Year [▸] [Сегодня] ... [✕]
        D2D1_RECT_F prevB = { popR.left + 14.0f, popR.top + 11.0f, popR.left + 40.0f, popR.top + 35.0f };
        D2D1_RECT_F nextB = { popR.left + 220.0f, popR.top + 11.0f, popR.left + 246.0f, popR.top + 35.0f };
        D2D1_RECT_F todB  = { popR.left + 252.0f, popR.top + 11.0f, popR.left + 320.0f, popR.top + 35.0f };
        D2D1_RECT_F clsB  = { popR.right - 36.0f, popR.top + 11.0f, popR.right - 12.0f, popR.top + 35.0f };
        auto drawSmallBtn = [&](const D2D1_RECT_F& r, const wchar_t* lbl) {
            D2D1_ROUNDED_RECT rr = { r, 8.0f, 8.0f };
            D2D1_COLOR_F bg = SurfaceFill(isHov(r) ? 0.18f : 0.11f, isHov(r) ? 0.16f : 0.09f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
            DrawTextAligned(lbl, m_fmtSmall.Get(), r, PrimaryText(0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        };
        drawSmallBtn(prevB, L"◂");
        DrawTextAligned(mHdr, m_fmtHud.Get(), { prevB.right + 4.0f, popR.top + 11.0f, nextB.left - 4.0f, popR.top + 35.0f }, PrimaryText(0.96f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        drawSmallBtn(nextB, L"▸");
        drawSmallBtn(todB, LText(L"Today", L"Сегодня"));
        drawSmallBtn(clsB, L"✕");

        // Left: Month Grid with Week Numbers (Нед + Пн..Вс)
        float wkColL = popR.left + 12.0f, wkColR = popR.left + 36.0f;
        float gridL = popR.left + 40.0f, gridR = popR.left + 320.0f;
        float gridT = popR.top + 66.0f, gridB = popR.bottom - 16.0f;
        float cellW = (gridR - gridL) / 7.0f;
        float cellH = (gridB - gridT) / 6.0f;

        DrawTextAligned(L"№", m_fmtSmall.Get(), { wkColL, popR.top + 44.0f, wkColR, gridT - 2.0f }, SecondaryText(0.55f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        static constexpr const wchar_t* kDowEn[7] = { L"Mo", L"Tu", L"We", L"Th", L"Fr", L"Sa", L"Su" };
        static constexpr const wchar_t* kDowRu[7] = { L"Пн", L"Вт", L"Ср", L"Чт", L"Пт", L"Сб", L"Вс" };
        const wchar_t* const* kDow = IsRussianUi() ? kDowRu : kDowEn;
        for (int c = 0; c < 7; ++c) {
            D2D1_COLOR_F dc = (c >= 5) ? MakeColor(0.96f, 0.52f, 0.48f, 0.85f * alpha) : SecondaryText(0.76f * alpha);
            DrawTextAligned(kDow[c], m_fmtSmall.Get(), { gridL + c * cellW, popR.top + 44.0f, gridL + (c + 1) * cellW, gridT - 2.0f }, dc, DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        auto daysInMonth = [](int y, int m) -> int {
            static constexpr int kDim[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
            int d = kDim[(m - 1) % 12];
            if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || (y % 400 == 0))) d = 29;
            return d;
        };
        SYSTEMTIME firstSt = {}; firstSt.wYear = static_cast<WORD>(m_calViewYear); firstSt.wMonth = static_cast<WORD>(m_calViewMonth); firstSt.wDay = 1;
        FILETIME ft = {}; SystemTimeToFileTime(&firstSt, &ft); FileTimeToSystemTime(&ft, &firstSt);
        int startDow = (firstSt.wDayOfWeek + 6) % 7;
        int dim = daysInMonth(m_calViewYear, m_calViewMonth);

        // Compute day-of-year for week number display
        int doyBase = 0;
        for (int m = 1; m < m_calViewMonth; ++m) doyBase += daysInMonth(m_calViewYear, m);

        for (int row = 0; row < 6; ++row) {
            int firstDayInRow = row * 7 - startDow + 1;
            int refDay = ClampF(static_cast<float>(firstDayInRow + 3), 1.0f, static_cast<float>(dim));
            if (firstDayInRow <= dim) {
                int wkNum = (doyBase + refDay - 1) / 7 + 1;
                wchar_t wb[8]; swprintf_s(wb, L"%d", wkNum);
                DrawTextAligned(wb, m_fmtSmall.Get(), { wkColL, gridT + row * cellH, wkColR, gridT + (row + 1) * cellH }, SecondaryText(0.45f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
            for (int col = 0; col < 7; ++col) {
                int dayNum = row * 7 + col - startDow + 1;
                if (dayNum < 1 || dayNum > dim) continue;
                D2D1_RECT_F cr = { gridL + col * cellW + 2.0f, gridT + row * cellH + 2.0f, gridL + (col + 1) * cellW - 2.0f, gridT + (row + 1) * cellH - 2.0f };
                bool isToday = (m_calViewYear == cst.wYear && m_calViewMonth == cst.wMonth && dayNum == cst.wDay);
                bool isSel = (dayNum == m_calSelDay);
                bool hov = isHov(cr);
                bool hasEv = false;
                for (const auto& ev : m_prefs.calEvents) {
                    if (ev.year == m_calViewYear && ev.month == m_calViewMonth && ev.day == dayNum) { hasEv = true; break; }
                }

                if (isSel || isToday || hov) {
                    D2D1_ROUNDED_RECT crr = { cr, 9.0f, 9.0f };
                    D2D1_COLOR_F cbg = isSel ? WithAlpha(m_palette.primary, 0.34f * alpha)
                                             : (isToday ? MakeColor(0.20f, 0.88f, 0.58f, 0.22f * alpha) : SurfaceFill(0.12f, 0.10f, alpha));
                    ID2D1SolidColorBrush* cb = GetSolidBrush(cbg);
                    if (cb) m_rt->FillRoundedRectangle(&crr, cb);
                    if (isToday) {
                        D2D1_COLOR_F rim = MakeColor(0.20f, 0.88f, 0.58f, 0.72f * alpha);
                        ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
                        if (rb) m_rt->DrawRoundedRectangle(&crr, rb, 1.2f);
                    }
                }
                wchar_t db[8]; swprintf_s(db, L"%d", dayNum);
                D2D1_COLOR_F tc = isSel ? PrimaryText(0.99f * alpha)
                                : (col >= 5 ? MakeColor(0.98f, 0.58f, 0.54f, 0.90f * alpha) : PrimaryText(0.90f * alpha));
                DrawTextAligned(db, m_fmtSmall.Get(), { cr.left, cr.top, cr.right, cr.bottom - (hasEv ? 6.0f : 0.0f) }, tc, DWRITE_TEXT_ALIGNMENT_CENTER);
                if (hasEv) {
                    D2D1_COLOR_F dc = MakeColor(1.00f, 0.74f, 0.22f, alpha);
                    ID2D1SolidColorBrush* dbDot = GetSolidBrush(dc);
                    if (dbDot) { D2D1_ELLIPSE el = { { (cr.left + cr.right) * 0.5f, cr.bottom - 6.0f }, 2.6f, 2.6f }; m_rt->FillEllipse(&el, dbDot); }
                }
            }
        }

        // Vertical Divider
        {
            D2D1_COLOR_F divC = SurfaceFill(0.14f, 0.12f, alpha);
            ID2D1SolidColorBrush* dbDiv = GetSolidBrush(divC);
            if (dbDiv) m_rt->DrawLine({ popR.left + 327.0f, popR.top + 44.0f }, { popR.left + 327.0f, popR.bottom - 14.0f }, dbDiv, 1.0f);
        }

        // Right Side: Events for Selected Day + Add New Event
        float rL = popR.left + 334.0f, rR = popR.right - 14.0f;
        wchar_t evHdr[48];
        swprintf_s(evHdr, LText(L"Events on %d %s", L"События на %d %s"), m_calSelDay, kShortMon[(m_calViewMonth - 1) % 12]);
        DrawTextAligned(evHdr, m_fmtHud.Get(), { rL, popR.top + 42.0f, rR, popR.top + 62.0f }, PrimaryText(0.94f * alpha));

        float evTop = popR.top + 66.0f, evRowH = 38.0f;
        int drawnEv = 0;
        for (const auto& ev : m_prefs.calEvents) {
            if (ev.year == m_calViewYear && ev.month == m_calViewMonth && ev.day == m_calSelDay && drawnEv < 4) {
                float y0 = evTop + drawnEv * evRowH;
                D2D1_RECT_F er = { rL, y0, rR, y0 + 34.0f };
                D2D1_ROUNDED_RECT err = { er, 9.0f, 9.0f };
                D2D1_COLOR_F ebg = ev.fired ? SurfaceFill(0.06f, 0.05f, alpha) : MakeColor(1.00f, 0.74f, 0.22f, 0.14f * alpha);
                ID2D1SolidColorBrush* eb = GetSolidBrush(ebg);
                if (eb) m_rt->FillRoundedRectangle(&err, eb);
                wchar_t tmB[16]; swprintf_s(tmB, L"%02d:%02d", ev.hour, ev.minute);
                DrawTextAligned(tmB, m_fmtSmall.Get(), { er.left + 8.0f, er.top, er.left + 48.0f, er.bottom },
                                ev.fired ? SecondaryText(0.55f * alpha) : MakeColor(1.00f, 0.78f, 0.28f, alpha));
                DrawTextAligned(ev.text.c_str(), m_fmtSmall.Get(), { er.left + 50.0f, er.top, er.right - 26.0f, er.bottom },
                                ev.fired ? SecondaryText(0.55f * alpha) : PrimaryText(0.94f * alpha));
                DrawTextAligned(L"✕", m_fmtSmall.Get(), { er.right - 24.0f, er.top, er.right - 4.0f, er.bottom },
                                MakeColor(0.96f, 0.42f, 0.46f, 0.85f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
                ++drawnEv;
            }
        }
        if (drawnEv == 0) {
            DrawTextAligned(LText(L"No events on this day", L"На этот день событий нет"), m_fmtSmall.Get(), { rL, evTop + 26.0f, rR, evTop + 56.0f }, SecondaryText(0.60f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Add New Event Section (bottom-right)
        DrawTextAligned(LText(L"New reminder (time + text)", L"Новое напоминание (время + текст)"), m_fmtSmall.Get(), { rL, popR.top + 234.0f, rR, popR.top + 250.0f }, SecondaryText(0.76f * alpha));
        float half = (rR - rL - 10.0f) * 0.5f;
        auto drawTimeStep = [&](float l, float r, int val, const wchar_t* unit) {
            D2D1_RECT_F sr = { l, popR.top + 252.0f, r, popR.top + 282.0f };
            D2D1_ROUNDED_RECT srr = { sr, 9.0f, 9.0f };
            D2D1_COLOR_F sbg = SurfaceFill(0.11f, 0.09f, alpha);
            ID2D1SolidColorBrush* sb = GetSolidBrush(sbg);
            if (sb) m_rt->FillRoundedRectangle(&srr, sb);
            wchar_t vb[16]; swprintf_s(vb, L"%02d %s", val, unit);
            DrawTextAligned(L"−", m_fmtHud.Get(), { sr.left, sr.top, sr.left + 30.0f, sr.bottom }, PrimaryText(0.88f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawTextAligned(vb, m_fmtSmall.Get(), { sr.left + 28.0f, sr.top, sr.right - 28.0f, sr.bottom }, WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawTextAligned(L"+", m_fmtHud.Get(), { sr.right - 30.0f, sr.top, sr.right, sr.bottom }, PrimaryText(0.88f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        };
        drawTimeStep(rL, rL + half, m_calEvHour, LText(L"h", L"ч"));
        drawTimeStep(rL + half + 10.0f, rR, m_calEvMin, LText(L"m", L"м"));

        D2D1_RECT_F inR = { rL, popR.top + 290.0f, rR, popR.top + 322.0f };
        {
            D2D1_ROUNDED_RECT irr = { inR, 9.0f, 9.0f };
            D2D1_COLOR_F ibg = SurfaceFill(m_calInputFocused ? 0.13f : 0.08f, m_calInputFocused ? 0.11f : 0.07f, alpha);
            ID2D1SolidColorBrush* ib = GetSolidBrush(ibg);
            if (ib) m_rt->FillRoundedRectangle(&irr, ib);
            D2D1_COLOR_F irim = m_calInputFocused ? WithAlpha(m_palette.primary, 0.78f * alpha) : SurfaceFill(0.18f, 0.15f, alpha);
            ID2D1SolidColorBrush* irb = GetSolidBrush(irim);
            if (irb) m_rt->DrawRoundedRectangle(&irr, irb, m_calInputFocused ? 1.4f : 1.0f);
            bool caret = m_calInputFocused && (fmodf(m_elapsedTime, 1.0f) < 0.55f);
            if (m_calEvText.empty()) {
                DrawTextAligned(caret ? LText(L"| Reminder text...", L"| Текст напоминания...") : LText(L"Reminder text...", L"Текст напоминания..."), m_fmtSmall.Get(), { inR.left + 10.0f, inR.top, inR.right - 10.0f, inR.bottom }, SecondaryText(0.58f * alpha));
            } else {
                std::wstring shown = m_calEvText + (caret ? L"|" : L"");
                DrawTextAligned(shown.c_str(), m_fmtSmall.Get(), { inR.left + 10.0f, inR.top, inR.right - 10.0f, inR.bottom }, PrimaryText(0.96f * alpha));
            }
        }

        D2D1_RECT_F addBtn = { rL, popR.top + 330.0f, rR, popR.bottom - 14.0f };
        {
            bool hov = isHov(addBtn);
            D2D1_ROUNDED_RECT arr = { addBtn, 10.0f, 10.0f };
            D2D1_COLOR_F abg = MakeColor(0.18f, 0.88f, 0.56f, (hov ? 0.36f : 0.24f) * alpha);
            ID2D1SolidColorBrush* ab = GetSolidBrush(abg);
            if (ab) m_rt->FillRoundedRectangle(&arr, ab);
            DrawTextAligned(LText(L"+ Add Event (Enter)", L"+ Добавить событие (Enter)"), m_fmtSmall.Get(), addBtn, MakeColor(0.24f, 0.96f, 0.66f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    }
}

void DynamicIslandApp::DrawTabAudio(const D2D1_RECT_F& pillRect, float alpha) {
    float padX = 18.0f;
    float innerL = pillRect.left + padX;
    float innerR = pillRect.right - padX;
    float innerW = innerR - innerL;

    auto isHov = [&](const D2D1_RECT_F& r) -> bool {
        return m_isHovered && m_rawMouseDipX >= r.left && m_rawMouseDipX <= r.right &&
               m_rawMouseDipY >= r.top && m_rawMouseDipY <= r.bottom;
    };

    // ========================================================================
    // Section 1: Audio Output Devices Card (top + 50 .. top + 152)
    // ========================================================================
    D2D1_RECT_F devCard = { innerL, pillRect.top + 50.0f, innerR, pillRect.top + 152.0f };
    {
        D2D1_ROUNDED_RECT rr = { devCard, 14.0f, 14.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.075f, 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        D2D1_COLOR_F rim = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
        if (rb) m_rt->DrawRoundedRectangle(&rr, rb, 1.0f);
    }

    DrawTextAligned(LText(L"Audio Output Devices", L"Устройства вывода звука"), m_fmtSmall.Get(), { devCard.left + 12.0f, devCard.top + 6.0f, devCard.right - 140.0f, devCard.top + 24.0f }, SecondaryText(0.82f * alpha));

    // Quick Mic Mute pill + Refresh pill inside card header
    D2D1_RECT_F micBtn = { devCard.right - 134.0f, devCard.top + 4.0f, devCard.right - 38.0f, devCard.top + 25.0f };
    {
        bool hov = isHov(micBtn);
        D2D1_ROUNDED_RECT rr = { micBtn, 10.0f, 10.0f };
        D2D1_COLOR_F bg = m_micMuted ? MakeColor(0.96f, 0.30f, 0.36f, (hov ? 0.34f : 0.24f) * alpha)
                                     : SurfaceFill(hov ? 0.16f : 0.10f, hov ? 0.14f : 0.08f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        D2D1_COLOR_F ic = m_micMuted ? MakeColor(0.98f, 0.42f, 0.46f, alpha) : PrimaryText(0.90f * alpha);
        DrawMicIcon(micBtn.left + 13.0f, (micBtn.top + micBtn.bottom) * 0.5f, 0.72f, m_micMuted, ic);
        DrawTextAligned(m_micMuted ? LText(L"Mic Muted", L"Микр. выкл") : LText(L"Mic On", L"Микр. вкл"), m_fmtSmall.Get(), { micBtn.left + 22.0f, micBtn.top, micBtn.right - 4.0f, micBtn.bottom }, ic);
    }
    D2D1_RECT_F refBtn = { devCard.right - 33.0f, devCard.top + 4.0f, devCard.right - 8.0f, devCard.top + 25.0f };
    {
        bool hov = isHov(refBtn);
        D2D1_ROUNDED_RECT rr = { refBtn, 10.0f, 10.0f };
        D2D1_COLOR_F bg = SurfaceFill(hov ? 0.16f : 0.10f, hov ? 0.14f : 0.08f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(L"↻", m_fmtHud.Get(), refBtn, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    if (m_audioDevices.empty()) {
        DrawTextAligned(LText(L"No output devices found", L"Устройства вывода не найдены"), m_fmtSmall.Get(), { devCard.left + 12.0f, devCard.top + 32.0f, devCard.right - 12.0f, devCard.bottom - 8.0f }, SecondaryText(0.65f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    } else {
        float devGridTop = pillRect.top + 80.0f;
        float devRowH = 33.0f;
        float dGap = 8.0f;
        float dW = (innerW - 16.0f - dGap) * 0.5f;
        int cnt = std::min<int>(static_cast<int>(m_audioDevices.size()), 4);
        for (int i = 0; i < cnt; ++i) {
            int col = i % 2, row = i / 2;
            float x0 = devCard.left + 8.0f + static_cast<float>(col) * (dW + dGap);
            float y0 = devGridTop + static_cast<float>(row) * devRowH;
            D2D1_RECT_F dr = { x0, y0, x0 + dW, y0 + 28.0f };
            bool def = m_audioDevices[i].isDefault;
            bool hov = isHov(dr);
            D2D1_ROUNDED_RECT rr = { dr, 9.5f, 9.5f };
            D2D1_COLOR_F bg = def ? WithAlpha(m_palette.primary, 0.26f * alpha) : SurfaceFill(hov ? 0.13f : 0.075f, hov ? 0.11f : 0.065f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
            if (def) {
                D2D1_COLOR_F rim = WithAlpha(m_palette.primary, 0.50f * alpha);
                ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
                if (rb) m_rt->DrawRoundedRectangle(&rr, rb, 1.0f);
            }
            D2D1_COLOR_F dotC = def ? WithAlpha(m_palette.primary, alpha) : SecondaryText(0.45f * alpha);
            ID2D1SolidColorBrush* db2 = GetSolidBrush(dotC);
            if (db2) { D2D1_ELLIPSE el = { { dr.left + 12.0f, (dr.top + dr.bottom) * 0.5f }, 3.4f, 3.4f }; m_rt->FillEllipse(&el, db2); }

            DrawTextAligned(m_audioDevices[i].shortName.c_str(), m_fmtSmall.Get(),
                            { dr.left + 22.0f, dr.top, dr.right - 24.0f, dr.bottom },
                            def ? PrimaryText(0.98f * alpha) : SecondaryText(0.86f * alpha));
            if (def) {
                DrawTextAligned(L"✓", m_fmtSmall.Get(), { dr.right - 24.0f, dr.top, dr.right - 6.0f, dr.bottom },
                                WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
        }
    }

    // ========================================================================
    // Section 2: Always-Open Full-Width Per-App Volume Mixer
    // ========================================================================
    float mixTop = pillRect.top + 160.0f;
    float mixBot = pillRect.bottom - 14.0f;
    D2D1_RECT_F mixCard = { innerL, mixTop, innerR, mixBot };
    {
        D2D1_ROUNDED_RECT rr = { mixCard, 14.0f, 14.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.075f, 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        D2D1_COLOR_F rim = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
        if (rb) m_rt->DrawRoundedRectangle(&rr, rb, 1.0f);
    }

    wchar_t mixHdr[64];
    swprintf_s(mixHdr, LText(L"App Volume Mixer (%d)", L"Микшер приложений (%d)"), static_cast<int>(m_appSessions.size()));
    DrawTextAligned(mixHdr, m_fmtSmall.Get(), { mixCard.left + 12.0f, mixTop + 6.0f, mixCard.left + 210.0f, mixTop + 22.0f }, SecondaryText(0.82f * alpha));
    DrawTextAligned(LText(L"Click left — Mute • wheel/drag — volume", L"Клик слева — Mute • колесо/тянуть — громкость"), m_fmtSmall.Get(), { mixCard.left + 210.0f, mixTop + 6.0f, mixCard.right - 12.0f, mixTop + 22.0f }, SecondaryText(0.64f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

    if (m_appSessions.empty()) {
        DrawTextAligned(LText(L"No active app audio streams", L"Нет активных аудиопотоков приложений"), m_fmtSubtitle.Get(),
                        { mixCard.left + 12.0f, mixTop + 30.0f, mixCard.right - 12.0f, mixBot - 8.0f }, SecondaryText(0.66f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    } else {
        float listTop = pillRect.top + 188.0f;
        float rowH = 34.0f;
        float mBarL = pillRect.left + 186.0f, mBarR = pillRect.right - 74.0f;
        int visApps = std::min<int>(static_cast<int>(m_appSessions.size()), 6);
        for (int i = 0; i < visApps; ++i) {
            const auto& app = m_appSessions[i];
            float ry = listTop + static_cast<float>(i) * rowH + rowH * 0.5f;
            bool hov = (m_hoveredMixerIdx == i || m_draggingSlider == (10 + i));
            if (hov) {
                D2D1_ROUNDED_RECT hrr = { { mixCard.left + 6.0f, ry - 14.5f, mixCard.right - 6.0f, ry + 14.5f }, 9.0f, 9.0f };
                D2D1_COLOR_F hc = SurfaceFill(0.09f, 0.08f, alpha);
                ID2D1SolidColorBrush* hb = GetSolidBrush(hc);
                if (hb) m_rt->FillRoundedRectangle(&hrr, hb);
            }

            DrawSpeakerIcon(mixCard.left + 18.0f, ry, app.muted ? 0.0f : app.volume, app.muted, alpha * 0.90f);
            if (app.active && !app.muted) {
                D2D1_COLOR_F ac = MakeColor(0.20f, 0.88f, 0.52f, alpha);
                ID2D1SolidColorBrush* ab = GetSolidBrush(ac);
                if (ab) { D2D1_ELLIPSE el = { { mixCard.left + 34.0f, ry }, 2.8f, 2.8f }; m_rt->FillEllipse(&el, ab); }
            }

            DrawTextAligned(app.appName.c_str(), m_fmtSmall.Get(),
                            { mixCard.left + 42.0f, ry - 10.0f, mBarL - 10.0f, ry + 10.0f },
                            app.muted ? SecondaryText(0.55f * alpha) : PrimaryText(0.93f * alpha));

            float bh = hov ? 8.5f : 6.2f;
            float lvl = app.muted ? 0.0f : ClampF(app.volume, 0.0f, 1.0f);
            D2D1_ROUNDED_RECT bgRR = { { mBarL, ry - bh * 0.5f, mBarR, ry + bh * 0.5f }, bh * 0.5f, bh * 0.5f };
            D2D1_COLOR_F bg = SurfaceFill(0.14f, 0.12f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&bgRR, b);
            if (lvl > 0.005f) {
                float fillR = LerpF(mBarL + bh, mBarR, lvl);
                D2D1_ROUNDED_RECT fgRR = { { mBarL, ry - bh * 0.5f, fillR, ry + bh * 0.5f }, bh * 0.5f, bh * 0.5f };
                D2D1_COLOR_F fc = app.active ? WithAlpha(m_palette.primary, alpha) : SecondaryText(0.75f * alpha);
                ID2D1SolidColorBrush* fb = GetSolidBrush(fc);
                if (fb) m_rt->FillRoundedRectangle(&fgRR, fb);
            }

            wchar_t pb[16];
            if (app.muted) wcscpy_s(pb, L"MUTE");
            else swprintf_s(pb, L"%d%%", static_cast<int>(roundf(lvl * 100.0f)));
            DrawTextAligned(pb, m_fmtSmall.Get(), { mBarR + 6.0f, ry - 10.0f, mixCard.right - 10.0f, ry + 10.0f },
                            app.muted ? MakeColor(0.96f, 0.34f, 0.40f, alpha) : PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
        }
    }
}

void DynamicIslandApp::DrawTabMonitor(const D2D1_RECT_F& pillRect, float alpha) {
    float padX = 18.0f;
    float innerL = pillRect.left + padX;
    float innerR = pillRect.right - padX;
    float innerW = innerR - innerL;
    float topY = pillRect.top + 50.0f;
    float botY = pillRect.bottom - 14.0f;
    float gap = 10.0f;
    float cardW = (innerW - gap) * 0.5f;
    float cardH = (botY - topY - gap * 2.0f) / 3.0f;

    auto drawCardShell = [&](int col, int row) -> D2D1_RECT_F {
        float x0 = innerL + static_cast<float>(col) * (cardW + gap);
        float y0 = topY + static_cast<float>(row) * (cardH + gap);
        D2D1_RECT_F r = { x0, y0, x0 + cardW, y0 + cardH };
        D2D1_ROUNDED_RECT rr = { r, 14.0f, 14.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.075f, 0.065f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        D2D1_COLOR_F rim = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
        if (rb) m_rt->DrawRoundedRectangle(&rr, rb, 1.0f);
        return r;
    };

    auto drawSparkline = [&](const D2D1_RECT_F& box, const std::deque<float>& data, float maxVal, const D2D1_COLOR_F& col, bool fillArea = true) {
        if (data.size() < 2 || maxVal <= 0.0001f) return;
        float w = box.right - box.left, h = box.bottom - box.top;
        D2D1_COLOR_F lc = WithAlpha(col, 0.92f * alpha);

        size_t n = data.size();
        auto ptAt = [&](size_t i) -> D2D1_POINT_2F {
            float fx = static_cast<float>(i) / static_cast<float>(n - 1);
            float fy = ClampF(data[i] / maxVal, 0.0f, 1.0f);
            return { box.left + fx * w, box.bottom - fy * h };
        };

        if (fillArea) {
            ComPtr<ID2D1PathGeometry> pg;
            if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(pg.Put())) && pg) {
                ComPtr<ID2D1GeometrySink> sink;
                if (SUCCEEDED(pg->Open(sink.Put())) && sink) {
                    D2D1_POINT_2F p0 = ptAt(0);
                    sink->BeginFigure({ p0.x, box.bottom }, D2D1_FIGURE_BEGIN_FILLED);
                    sink->AddLine(p0);
                    for (size_t i = 1; i < n; ++i) sink->AddLine(ptAt(i));
                    D2D1_POINT_2F pLast = ptAt(n - 1);
                    sink->AddLine({ pLast.x, box.bottom });
                    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                    sink->Close();
                    D2D1_COLOR_F fc = WithAlpha(col, 0.16f * alpha);
                    ID2D1SolidColorBrush* fb = GetSolidBrush(fc);
                    if (fb) m_rt->FillGeometry(pg.Get(), fb);
                }
            }
        }
        ID2D1SolidColorBrush* lb = GetSolidBrush(lc);
        if (!lb) return;
        for (size_t i = 1; i < n; ++i) {
            m_rt->DrawLine(ptAt(i - 1), ptAt(i), lb, 2.0f, m_roundStroke.Get());
        }
    };

    // Card (0,0): CPU Live Sparkline
    {
        D2D1_RECT_F r = drawCardShell(0, 0);
        wchar_t val[24]; swprintf_s(val, L"%d%%", static_cast<int>(roundf(m_cpuUsage * 100.0f)));
        DrawTextAligned(LText(L"Processor (CPU)", L"Процессор (CPU)"), m_fmtSmall.Get(), { r.left + 12.0f, r.top + 8.0f, r.right - 80.0f, r.top + 24.0f }, SecondaryText(0.80f * alpha));
        DrawTextAligned(val, m_fmtTitle.Get(), { r.right - 86.0f, r.top + 6.0f, r.right - 12.0f, r.top + 28.0f }, MakeColor(0.28f, 0.74f, 1.0f, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
        D2D1_RECT_F gBox = { r.left + 12.0f, r.top + 36.0f, r.right - 12.0f, r.bottom - 10.0f };
        drawSparkline(gBox, m_histCpu, 1.0f, MakeColor(0.28f, 0.74f, 1.0f));
    }

    // Card (1,0): RAM Live Sparkline + GB Used / Total
    {
        D2D1_RECT_F r = drawCardShell(1, 0);
        wchar_t val[24], sub[40];
        swprintf_s(val, L"%d%%", static_cast<int>(roundf(m_ramUsage * 100.0f)));
        if (m_ramTotalGb > 0.1f) swprintf_s(sub, LText(L"%.1f / %.1f GB", L"%.1f / %.1f ГБ"), m_ramUsedGb, m_ramTotalGb);
        else wcscpy_s(sub, LText(L"System Memory", L"Оперативная память"));
        DrawTextAligned(LText(L"Memory (RAM)", L"Память (RAM)"), m_fmtSmall.Get(), { r.left + 12.0f, r.top + 8.0f, r.right - 80.0f, r.top + 22.0f }, SecondaryText(0.80f * alpha));
        DrawTextAligned(sub, m_fmtSmall.Get(), { r.left + 12.0f, r.top + 22.0f, r.right - 80.0f, r.top + 36.0f }, SecondaryText(0.66f * alpha));
        DrawTextAligned(val, m_fmtTitle.Get(), { r.right - 86.0f, r.top + 6.0f, r.right - 12.0f, r.top + 28.0f }, MakeColor(0.68f, 0.48f, 1.0f, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
        D2D1_RECT_F gBox = { r.left + 12.0f, r.top + 40.0f, r.right - 12.0f, r.bottom - 10.0f };
        drawSparkline(gBox, m_histRam, 1.0f, MakeColor(0.68f, 0.48f, 1.0f));
    }

    // Card (0,1): GPU Live Sparkline + Temp + VRAM + Power
    {
        D2D1_RECT_F r = drawCardShell(0, 1);
        std::wstring title = m_gpuName.empty() ? std::wstring(LText(L"Graphics (GPU)", L"Видеокарта (GPU)")) : m_gpuName;
        DrawTextAligned(title.c_str(), m_fmtSmall.Get(), { r.left + 12.0f, r.top + 7.0f, r.right - 96.0f, r.top + 22.0f }, SecondaryText(0.82f * alpha));
        if (m_gpuValid) {
            wchar_t val[32];
            if (m_gpuTempC >= 0) swprintf_s(val, L"%d%% • %d°C", static_cast<int>(roundf(m_gpuUsage * 100.0f)), m_gpuTempC);
            else swprintf_s(val, L"%d%%", static_cast<int>(roundf(m_gpuUsage * 100.0f)));
            D2D1_COLOR_F gpuCol = (m_gpuTempC >= 82) ? MakeColor(0.98f, 0.34f, 0.36f, alpha) : MakeColor(0.20f, 0.90f, 0.64f, alpha);
            DrawTextAligned(val, m_fmtHud.Get(), { r.right - 104.0f, r.top + 6.0f, r.right - 12.0f, r.top + 26.0f }, gpuCol, DWRITE_TEXT_ALIGNMENT_TRAILING);

            wchar_t sub[64];
            if (m_gpuVramTotalGb > 0.1f && m_gpuPowerW >= 0) {
                swprintf_s(sub, LText(L"VRAM %.1f / %.1f GB • %dW", L"VRAM %.1f / %.1f ГБ • %d Вт"), m_gpuVramUsedGb, m_gpuVramTotalGb, m_gpuPowerW);
            } else if (m_gpuVramTotalGb > 0.1f) {
                swprintf_s(sub, LText(L"VRAM %.1f / %.1f GB", L"VRAM %.1f / %.1f ГБ"), m_gpuVramUsedGb, m_gpuVramTotalGb);
            } else {
                wcscpy_s(sub, L"NVIDIA NVML");
            }
            DrawTextAligned(sub, m_fmtSmall.Get(), { r.left + 12.0f, r.top + 22.0f, r.right - 12.0f, r.top + 36.0f }, SecondaryText(0.68f * alpha));
            D2D1_RECT_F gBox = { r.left + 12.0f, r.top + 40.0f, r.right - 12.0f, r.bottom - 10.0f };
            drawSparkline(gBox, m_histGpu, 1.0f, MakeColor(0.20f, 0.90f, 0.64f));
        } else {
            DrawTextAligned(LText(L"NVML sensors unavailable", L"Датчики NVML не найдены"), m_fmtSmall.Get(), { r.left + 12.0f, r.top + 42.0f, r.right - 12.0f, r.bottom - 12.0f }, SecondaryText(0.66f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    }

    // Card (1,1): Network Dual Live Sparkline (Download ↓ + Upload ↑)
    {
        D2D1_RECT_F r = drawCardShell(1, 1);
        wchar_t dlStr[28], ulStr[28];
        if (m_netDownBps >= 1024.0 * 1024.0) swprintf_s(dlStr, LText(L"↓ %.1f MB/s", L"↓ %.1f МБ/с"), m_netDownBps / (1024.0 * 1024.0));
        else if (m_netDownBps >= 1024.0) swprintf_s(dlStr, LText(L"↓ %.0f KB/s", L"↓ %.0f КБ/с"), m_netDownBps / 1024.0);
        else wcscpy_s(dlStr, LText(L"↓ 0 KB/s", L"↓ 0 КБ/с"));

        if (m_netUpBps >= 1024.0 * 1024.0) swprintf_s(ulStr, LText(L"↑ %.1f MB/s", L"↑ %.1f МБ/с"), m_netUpBps / (1024.0 * 1024.0));
        else if (m_netUpBps >= 1024.0) swprintf_s(ulStr, LText(L"↑ %.0f KB/s", L"↑ %.0f КБ/с"), m_netUpBps / 1024.0);
        else wcscpy_s(ulStr, LText(L"↑ 0 KB/s", L"↑ 0 КБ/с"));

        DrawTextAligned(LText(L"Network (Down / Up)", L"Сеть (Скач. / Разд.)"), m_fmtSmall.Get(), { r.left + 12.0f, r.top + 7.0f, r.right - 12.0f, r.top + 21.0f }, SecondaryText(0.80f * alpha));
        DrawTextAligned(dlStr, m_fmtHud.Get(), { r.left + 12.0f, r.top + 21.0f, r.left + cardW * 0.52f, r.top + 38.0f }, MakeColor(0.18f, 0.90f, 0.56f, alpha));
        DrawTextAligned(ulStr, m_fmtHud.Get(), { r.left + cardW * 0.50f, r.top + 21.0f, r.right - 12.0f, r.top + 38.0f }, MakeColor(1.00f, 0.64f, 0.22f, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

        float maxNet = 1.0f;
        for (float v : m_histNetDown) if (v > maxNet) maxNet = v;
        for (float v : m_histNetUp)   if (v > maxNet) maxNet = v;
        D2D1_RECT_F gBox = { r.left + 12.0f, r.top + 43.0f, r.right - 12.0f, r.bottom - 10.0f };
        drawSparkline(gBox, m_histNetDown, maxNet, MakeColor(0.18f, 0.90f, 0.56f), true);
        drawSparkline(gBox, m_histNetUp,   maxNet, MakeColor(1.00f, 0.64f, 0.22f), false);
    }

    // Card (0,2): Logical Disks (C:, D:, ...) with click-to-open & fill bars
    {
        D2D1_RECT_F r = drawCardShell(0, 2);
        DrawTextAligned(LText(L"Drives (click to open)", L"Диски (клик — открыть)"), m_fmtSmall.Get(), { r.left + 12.0f, r.top + 7.0f, r.right - 12.0f, r.top + 22.0f }, SecondaryText(0.80f * alpha));
        if (m_disks.empty()) {
            DrawTextAligned(LText(L"Loading drive list...", L"Загрузка списка дисков..."), m_fmtSmall.Get(), { r.left + 12.0f, r.top + 42.0f, r.right - 12.0f, r.bottom - 10.0f }, SecondaryText(0.65f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        } else {
            int visD = static_cast<int>(m_disks.size()) > 4 ? 4 : static_cast<int>(m_disks.size());
            float listTop = r.top + 26.0f;
            float rowH = (r.bottom - 6.0f - listTop) / static_cast<float>(visD);
            for (int i = 0; i < visD; ++i) {
                const auto& d = m_disks[i];
                float y0 = listTop + static_cast<float>(i) * rowH;
                D2D1_RECT_F rr = { r.left + 8.0f, y0, r.right - 8.0f, y0 + rowH - 2.0f };
                bool hov = m_isHovered && m_rawMouseDipX >= rr.left && m_rawMouseDipX <= rr.right && m_rawMouseDipY >= rr.top && m_rawMouseDipY <= rr.bottom;
                if (hov) {
                    D2D1_ROUNDED_RECT hrr = { rr, 7.0f, 7.0f };
                    D2D1_COLOR_F hbg = SurfaceFill(0.12f, 0.10f, alpha);
                    ID2D1SolidColorBrush* hb = GetSolidBrush(hbg);
                    if (hb) m_rt->FillRoundedRectangle(&hrr, hb);
                }
                std::wstring leftTxt = std::wstring(1, d.letter) + L": " + d.label;
                wchar_t rightTxt[56] = {};
                _snwprintf_s(rightTxt, _TRUNCATE, LText(L"%.0f / %.0f GB (%d%%)", L"%.0f / %.0f ГБ (%d%%)"),
                             d.freeGb, d.totalGb, static_cast<int>(roundf(d.usedFrac * 100.0f)));
                DrawTextAligned(leftTxt.c_str(), m_fmtSmall.Get(), { rr.left + 4.0f, rr.top + 1.0f, rr.left + (rr.right - rr.left) * 0.44f, rr.top + 15.0f }, PrimaryText(0.94f * alpha));
                DrawTextAligned(rightTxt, m_fmtSmall.Get(), { rr.left + (rr.right - rr.left) * 0.42f, rr.top + 1.0f, rr.right - 4.0f, rr.top + 15.0f }, SecondaryText(0.78f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

                float by = rr.bottom - 4.5f;
                float bl = rr.left + 5.0f, br = rr.right - 5.0f;
                D2D1_COLOR_F tb = SurfaceFill(0.15f, 0.13f, alpha);
                D2D1_COLOR_F fc = (d.usedFrac >= 0.92f) ? MakeColor(0.96f, 0.30f, 0.36f, alpha)
                                : (d.usedFrac >= 0.80f ? MakeColor(1.00f, 0.72f, 0.20f, alpha) : MakeColor(0.24f, 0.76f, 1.00f, alpha));
                ID2D1SolidColorBrush* tbr = GetSolidBrush(tb);
                ID2D1SolidColorBrush* fbr = GetSolidBrush(fc);
                if (tbr) m_rt->DrawLine({ bl, by }, { br, by }, tbr, 3.6f, m_roundStroke.Get());
                if (fbr) m_rt->DrawLine({ bl, by }, { LerpF(bl, br, ClampF(d.usedFrac, 0.03f, 1.0f)), by }, fbr, 3.6f, m_roundStroke.Get());
            }
        }
    }

    // Card (1,2): System Uptime, Power & Devices Summary
    {
        D2D1_RECT_F r = drawCardShell(1, 2);
        DrawTextAligned(LText(L"System Status", L"Состояние системы"), m_fmtSmall.Get(), { r.left + 12.0f, r.top + 7.0f, r.right - 12.0f, r.top + 22.0f }, SecondaryText(0.80f * alpha));

        ULONGLONG upSec = GetTickCount64() / 1000ULL;
        ULONGLONG upHrs = upSec / 3600ULL;
        ULONGLONG upMin = (upSec % 3600ULL) / 60ULL;
        wchar_t upBuf[48];
        if (upHrs >= 24) swprintf_s(upBuf, LText(L"Uptime: %llud %lluh %llum", L"Аптайм: %llud %lluч %lluм"), upHrs / 24, upHrs % 24, upMin);
        else swprintf_s(upBuf, LText(L"Uptime: %lluh %02llum", L"Аптайм: %lluч %02lluм"), upHrs, upMin);

        wchar_t pwrBuf[48];
        if (m_hasBattery) swprintf_s(pwrBuf, LText(L"Battery: %d%%%s", L"Батарея: %d%%%s"), m_batteryPercent, m_isCharging ? LText(L" (chg)", L" (зарядка)") : L"");
        else wcscpy_s(pwrBuf, LText(L"Power: AC", L"Питание: от сети"));

        std::wstring btLine = LText(L"Bluetooth: none", L"Bluetooth: нет подключений");
        if (!m_connectedBt.empty()) {
            btLine = L"BT: " + m_connectedBt[0].name;
            if (m_connectedBt[0].battery >= 0) {
                wchar_t sb[16]; swprintf_s(sb, L" (%d%%)", m_connectedBt[0].battery); btLine += sb;
            }
        }
        std::wstring layBuf = std::wstring(LText(L"Layout: ", L"Раскладка: ")) + m_layoutCode;

        DrawTextAligned(upBuf, m_fmtSubtitle.Get(),  { r.left + 12.0f, r.top + 28.0f, r.right - 12.0f, r.top + 50.0f }, PrimaryText(0.94f * alpha));
        DrawTextAligned(pwrBuf, m_fmtSmall.Get(),    { r.left + 12.0f, r.top + 54.0f, r.right - 12.0f, r.top + 72.0f }, SecondaryText(0.88f * alpha));
        DrawTextAligned(btLine.c_str(), m_fmtSmall.Get(), { r.left + 12.0f, r.top + 76.0f, r.right - 12.0f, r.top + 94.0f }, SecondaryText(0.88f * alpha));
        DrawTextAligned(layBuf.c_str(), m_fmtSmall.Get(), { r.left + 12.0f, r.top + 98.0f, r.right - 12.0f, r.top + 116.0f }, SecondaryText(0.84f * alpha));
    }
}

void DynamicIslandApp::DrawShotEditOp(const ShotEditOp& op, const ScreenshotEntry& src, const D2D1_RECT_F& imgRect, float alpha) {
    float rw = imgRect.right - imgRect.left;
    float rh = imgRect.bottom - imgRect.top;
    if (rw < 2.0f || rh < 2.0f) return;

    float minD = (rw < rh) ? rw : rh;
    float stroke = std::max<float>(1.5f, op.thickness * (minD / 420.0f));

    if (op.tool == ShotEditTool::Blur) {
        float x0 = imgRect.left + (op.x0 < op.x1 ? op.x0 : op.x1) * rw;
        float x1 = imgRect.left + (op.x0 > op.x1 ? op.x0 : op.x1) * rw;
        float y0 = imgRect.top + (op.y0 < op.y1 ? op.y0 : op.y1) * rh;
        float y1 = imgRect.top + (op.y0 > op.y1 ? op.y0 : op.y1) * rh;
        if (x1 - x0 < 2.0f || y1 - y0 < 2.0f) return;

        if (op.blurMode == ShotBlurMode::SolidBlack) {
            ID2D1SolidColorBrush* bb = GetSolidBrush(MakeColor(0.06f, 0.06f, 0.07f, 0.98f * alpha));
            if (bb) { D2D1_RECT_F rr = { x0, y0, x1, y1 }; m_rt->FillRectangle(&rr, bb); }
            return;
        }

        // Sample real screenshot colors for authentic live Mosaic / Gaussian preview (reusing 1 cached brush!)
        float cell = (op.blurMode == ShotBlurMode::Gaussian) ? std::max<float>(5.0f, minD / 64.0f) : std::max<float>(8.0f, minD / 42.0f);
        bool hasPx = (!src.pbgra.empty() && src.w > 0 && src.h > 0);
        for (float cy = y0; cy < y1; cy += cell) {
            for (float cx = x0; cx < x1; cx += cell) {
                float cw = (cx + cell < x1) ? cell : (x1 - cx);
                float ch = (cy + cell < y1) ? cell : (y1 - cy);
                D2D1_COLOR_F mc = MakeColor(0.24f, 0.26f, 0.30f, 0.92f * alpha);
                if (hasPx) {
                    float u = ClampF((cx + cw * 0.5f - imgRect.left) / rw, 0.0f, 0.999f);
                    float v = ClampF((cy + ch * 0.5f - imgRect.top) / rh, 0.0f, 0.999f);
                    int sx = static_cast<int>(u * src.w);
                    int sy = static_cast<int>(v * src.h);
                    size_t idx = (static_cast<size_t>(sy) * static_cast<size_t>(src.w) + static_cast<size_t>(sx)) * 4;
                    if (idx + 2 < src.pbgra.size()) {
                        float r = src.pbgra[idx + 2] / 255.0f;
                        float g = src.pbgra[idx + 1] / 255.0f;
                        float b = src.pbgra[idx + 0] / 255.0f;
                        if (op.blurMode == ShotBlurMode::Gaussian) {
                            mc = MakeColor(r * 0.82f + 0.14f, g * 0.82f + 0.14f, b * 0.82f + 0.16f, 0.86f * alpha);
                        } else {
                            mc = MakeColor(r, g, b, 0.98f * alpha);
                        }
                    }
                }
                ID2D1SolidColorBrush* mb = GetSolidBrush(mc);
                if (mb) {
                    D2D1_RECT_F cr = { cx, cy, cx + cw, cy + ch };
                    m_rt->FillRectangle(&cr, mb);
                }
            }
        }
        ID2D1SolidColorBrush* rb = GetSolidBrush(MakeColor(1.0f, 1.0f, 1.0f, 0.38f * alpha));
        if (rb) { D2D1_RECT_F rr = { x0, y0, x1, y1 }; m_rt->DrawRectangle(&rr, rb, 1.0f); }
        return;
    }

    float opAlpha = (op.tool == ShotEditTool::Marker) ? (0.36f * alpha) : alpha;
    ID2D1SolidColorBrush* br = GetSolidBrush(WithAlpha(op.color, opAlpha));
    if (!br) return;

    if (op.tool == ShotEditTool::Pen || op.tool == ShotEditTool::Marker) {
        float wLine = (op.tool == ShotEditTool::Marker) ? (stroke * 3.8f) : stroke;
        if (op.pts.size() == 1) {
            D2D1_ELLIPSE el = { { imgRect.left + op.pts[0].x * rw, imgRect.top + op.pts[0].y * rh }, wLine * 0.5f, wLine * 0.5f };
            m_rt->FillEllipse(&el, br);
        } else {
            for (size_t i = 1; i < op.pts.size(); ++i) {
                D2D1_POINT_2F p0 = { imgRect.left + op.pts[i - 1].x * rw, imgRect.top + op.pts[i - 1].y * rh };
                D2D1_POINT_2F p1 = { imgRect.left + op.pts[i].x * rw, imgRect.top + op.pts[i].y * rh };
                m_rt->DrawLine(p0, p1, br, wLine);
            }
        }
    } else if (op.tool == ShotEditTool::Rect) {
        float x0 = imgRect.left + (op.x0 < op.x1 ? op.x0 : op.x1) * rw;
        float x1 = imgRect.left + (op.x0 > op.x1 ? op.x0 : op.x1) * rw;
        float y0 = imgRect.top + (op.y0 < op.y1 ? op.y0 : op.y1) * rh;
        float y1 = imgRect.top + (op.y0 > op.y1 ? op.y0 : op.y1) * rh;
        D2D1_ROUNDED_RECT rr = { { x0, y0, x1, y1 }, 4.0f, 4.0f };
        m_rt->DrawRoundedRectangle(&rr, br, stroke);
    } else if (op.tool == ShotEditTool::Arrow) {
        D2D1_POINT_2F p0 = { imgRect.left + op.x0 * rw, imgRect.top + op.y0 * rh };
        D2D1_POINT_2F p1 = { imgRect.left + op.x1 * rw, imgRect.top + op.y1 * rh };
        float ang = atan2f(p1.y - p0.y, p1.x - p0.x);
        float headLen = std::max<float>(13.0f, stroke * 4.2f);
        D2D1_POINT_2F shaftEnd = { p1.x - cosf(ang) * (headLen * 0.65f), p1.y - sinf(ang) * (headLen * 0.65f) };
        m_rt->DrawLine(p0, shaftEnd, br, stroke);

        // Filled triangular arrowhead
        D2D1_POINT_2F h1 = { p1.x + cosf(ang + 2.68f) * headLen, p1.y + sinf(ang + 2.68f) * headLen };
        D2D1_POINT_2F h2 = { p1.x + cosf(ang - 2.68f) * headLen, p1.y + sinf(ang - 2.68f) * headLen };
        ComPtr<ID2D1PathGeometry> pg;
        if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(pg.Put())) && pg) {
            ComPtr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(pg->Open(sink.Put())) && sink) {
                sink->BeginFigure(p1, D2D1_FIGURE_BEGIN_FILLED);
                sink->AddLine(h1);
                sink->AddLine(h2);
                sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                sink->Close();
                m_rt->FillGeometry(pg.Get(), br);
            }
        }
    }
}

void DynamicIslandApp::DrawTabShelf(const D2D1_RECT_F& pillRect, float alpha) {
    float padX = 16.0f, topY = pillRect.top + 48.0f;

    // ---- BUILT-IN SCREENSHOT EDITOR (820 x 540 px) ----
    if (m_shelfShotMode && !m_shotHistory.empty()) {
        if (m_selectedShotIdx >= static_cast<int>(m_shotHistory.size())) m_selectedShotIdx = 0;
        const auto& cur = m_shotHistory[m_selectedShotIdx];

        // Top Editor Toolbar: [5 Tools] [6 Colors] [S/M/L] [↶] [✕] [← Назад]
        float tbTop = topY - 2.0f, tbBot = topY + 24.0f;
        float curX = pillRect.left + padX;
        const float toolWs[5] = { 64.0f, 74.0f, 68.0f, 74.0f, 74.0f };
        const wchar_t* toolLabels[5] = { LText(L"✎ Pen", L"✎ Кисть"), LText(L"→ Arrow", L"→ Стрелка"), LText(L"▭ Rect", L"▭ Рамка"), LText(L"▓ Blur ▾", L"▓ Блюр ▾"), LText(L"🖍 Mark", L"🖍 Маркер") };
        float blurBtnX = curX;
        for (int t = 0; t < 5; ++t) {
            if (t == 3) blurBtnX = curX;
            D2D1_RECT_F tr = { curX, tbTop, curX + toolWs[t], tbBot };
            bool active = (static_cast<int>(m_shotTool) == t);
            bool hov = m_isHovered && m_rawMouseDipX >= tr.left && m_rawMouseDipX <= tr.right && m_rawMouseDipY >= tr.top && m_rawMouseDipY <= tr.bottom;
            D2D1_ROUNDED_RECT rr = { tr, 8.0f, 8.0f };
            D2D1_COLOR_F bg = active ? WithAlpha(m_palette.primary, 0.30f * alpha) : SurfaceFill(hov ? 0.14f : 0.08f, hov ? 0.12f : 0.07f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
            DrawTextAligned(toolLabels[t], m_fmtSmall.Get(), tr, active ? WithAlpha(m_palette.primary, alpha) : PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            curX += toolWs[t] + 4.0f;
        }
        curX += 6.0f;

        // 6 Color Swatches
        float dotCy = (tbTop + tbBot) * 0.5f;
        for (int c = 0; c < 6; ++c) {
            float dotCx = curX + 9.0f;
            D2D1_COLOR_F sc = WithAlpha(kShotEditorColors[c], alpha);
            ID2D1SolidColorBrush* sb = GetSolidBrush(sc);
            if (sb) {
                D2D1_ELLIPSE el = { { dotCx, dotCy }, (c == m_shotColorIdx ? 7.2f : 5.8f), (c == m_shotColorIdx ? 7.2f : 5.8f) };
                m_rt->FillEllipse(&el, sb);
            }
            if (c == m_shotColorIdx) {
                D2D1_COLOR_F rim = MakeColor(1.0f, 1.0f, 1.0f, 0.92f * alpha);
                ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
                if (rb) { D2D1_ELLIPSE el = { { dotCx, dotCy }, 9.0f, 9.0f }; m_rt->DrawEllipse(&el, rb, 1.5f); }
            }
            curX += 20.0f;
        }
        curX += 6.0f;

        // 3 Thickness pills (S / M / L)
        const wchar_t* thLbl[3] = { L"S", L"M", L"L" };
        for (int k = 0; k < 3; ++k) {
            D2D1_RECT_F kr = { curX, tbTop, curX + 22.0f, tbBot };
            bool active = (m_shotThickIdx == k);
            D2D1_ROUNDED_RECT rr = { kr, 7.0f, 7.0f };
            D2D1_COLOR_F bg = active ? WithAlpha(m_palette.primary, 0.28f * alpha) : SurfaceFill(0.08f, 0.07f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
            DrawTextAligned(thLbl[k], m_fmtSmall.Get(), kr, active ? WithAlpha(m_palette.primary, alpha) : SecondaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            curX += 25.0f;
        }

        // Undo [↶], Clear [✕], Back [← Назад]
        D2D1_RECT_F undoBtn = { pillRect.right - 156.0f, tbTop, pillRect.right - 128.0f, tbBot };
        {
            D2D1_ROUNDED_RECT rr = { undoBtn, 8.0f, 8.0f };
            D2D1_COLOR_F bg = SurfaceFill(m_shotEditOps.empty() ? 0.05f : 0.12f, m_shotEditOps.empty() ? 0.04f : 0.10f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
            DrawTextAligned(L"↶", m_fmtSmall.Get(), undoBtn, PrimaryText((m_shotEditOps.empty() ? 0.35f : 0.94f) * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        D2D1_RECT_F clrBtn = { pillRect.right - 124.0f, tbTop, pillRect.right - 96.0f, tbBot };
        {
            D2D1_ROUNDED_RECT rr = { clrBtn, 8.0f, 8.0f };
            D2D1_COLOR_F bg = SurfaceFill(m_shotEditOps.empty() ? 0.05f : 0.12f, m_shotEditOps.empty() ? 0.04f : 0.10f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
            DrawTextAligned(L"✕", m_fmtSmall.Get(), clrBtn, MakeColor(0.96f, 0.42f, 0.46f, (m_shotEditOps.empty() ? 0.35f : 0.94f) * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        D2D1_RECT_F backBtn = { pillRect.right - 90.0f, tbTop, pillRect.right - padX, tbBot };
        {
            D2D1_ROUNDED_RECT rr = { backBtn, 9.0f, 9.0f };
            D2D1_COLOR_F bg = SurfaceFill(0.12f, 0.10f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
            DrawTextAligned(LText(L"← Back", L"← Назад"), m_fmtSmall.Get(), backBtn, PrimaryText(0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Main Drawing Canvas (left)
        float stageTop = topY + 34.0f, stageBot = pillRect.bottom - 52.0f;
        float stripL = pillRect.right - 102.0f;
        D2D1_RECT_F stageBox = { pillRect.left + padX, stageTop, stripL - 10.0f, stageBot };
        {
            D2D1_ROUNDED_RECT rr = { stageBox, 12.0f, 12.0f };
            D2D1_COLOR_F bg = SurfaceFill(0.06f, 0.055f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
        }
        D2D1_RECT_F imgPad = { stageBox.left + 8.0f, stageBox.top + 8.0f, stageBox.right - 8.0f, stageBox.bottom - 8.0f };
        m_shotCanvasImgRect = ComputeAspectFitRect(static_cast<float>(cur.w), static_cast<float>(cur.h), imgPad);
        if (cur.bmp) DrawBitmapFitRounded(cur.bmp.Get(), imgPad, 6.0f, alpha);

        // Render all completed + active editor strokes clipped cleanly to the image rect!
        if (!m_shotEditOps.empty() || m_drawingShotEdit) {
            m_rt->PushAxisAlignedClip(m_shotCanvasImgRect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            for (const auto& op : m_shotEditOps) {
                DrawShotEditOp(op, cur, m_shotCanvasImgRect, alpha);
            }
            if (m_drawingShotEdit) {
                DrawShotEditOp(m_activeEditOp, cur, m_shotCanvasImgRect, alpha);
            }
            m_rt->PopAxisAlignedClip();
        }

        // Blur Mode Dropdown Menu (floating cleanly over the canvas when open!)
        if (m_shotBlurMenuOpen) {
            D2D1_RECT_F menuR = { blurBtnX, tbBot + 4.0f, blurBtnX + 126.0f, tbBot + 90.0f };
            D2D1_ROUNDED_RECT mrr = { menuR, 10.0f, 10.0f };
            D2D1_COLOR_F mbg = m_prefs.lightTheme ? MakeColor(0.96f, 0.96f, 0.98f, 0.98f * alpha) : MakeColor(0.11f, 0.11f, 0.13f, 0.98f * alpha);
            ID2D1SolidColorBrush* mb = GetSolidBrush(mbg);
            if (mb) m_rt->FillRoundedRectangle(&mrr, mb);
            D2D1_COLOR_F mrim = SurfaceFill(0.22f, 0.18f, alpha);
            ID2D1SolidColorBrush* mrb = GetSolidBrush(mrim);
            if (mrb) m_rt->DrawRoundedRectangle(&mrr, mrb, 1.0f);

            const wchar_t* blurLabels[3] = { LText(L"▓ Mosaic", L"▓ Мозаика"), LText(L"◌ Blur", L"◌ Размытие"), LText(L"■ Blackout", L"■ Замазать") };
            for (int o = 0; o < 3; ++o) {
                D2D1_RECT_F orr = { menuR.left + 4.0f, menuR.top + 4.0f + o * 26.0f, menuR.right - 4.0f, menuR.top + 28.0f + o * 26.0f };
                bool sel = (static_cast<int>(m_shotBlurMode) == o);
                bool hov = m_isHovered && m_rawMouseDipX >= orr.left && m_rawMouseDipX <= orr.right && m_rawMouseDipY >= orr.top && m_rawMouseDipY <= orr.bottom;
                if (sel || hov) {
                    D2D1_ROUNDED_RECT hrr = { orr, 7.0f, 7.0f };
                    D2D1_COLOR_F hbg = sel ? WithAlpha(m_palette.primary, 0.24f * alpha) : SurfaceFill(0.14f, 0.12f, alpha);
                    ID2D1SolidColorBrush* hb = GetSolidBrush(hbg);
                    if (hb) m_rt->FillRoundedRectangle(&hrr, hb);
                }
                DrawTextAligned(blurLabels[o], m_fmtSmall.Get(), { orr.left + 8.0f, orr.top, orr.right - 18.0f, orr.bottom }, sel ? WithAlpha(m_palette.primary, alpha) : PrimaryText(0.92f * alpha));
                if (sel) {
                    DrawTextAligned(L"✓", m_fmtSmall.Get(), { orr.right - 18.0f, orr.top, orr.right - 4.0f, orr.bottom }, WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
                }
            }
        }

        if (m_copiedShotIdx == m_selectedShotIdx && m_copiedShotTimer > 0.0f) {
            float bAlpha = ClampF(m_copiedShotTimer * 2.0f, 0.0f, 1.0f) * alpha;
            float cx = (stageBox.left + stageBox.right) * 0.5f;
            float cy = (stageBox.top + stageBox.bottom) * 0.5f;
            D2D1_RECT_F badge = { cx - 78.0f, cy - 16.0f, cx + 78.0f, cy + 16.0f };
            D2D1_ROUNDED_RECT brr = { badge, 12.0f, 12.0f };
            D2D1_COLOR_F bbg = MakeColor(0.08f, 0.14f, 0.12f, 0.88f * bAlpha);
            ID2D1SolidColorBrush* bb = GetSolidBrush(bbg);
            if (bb) m_rt->FillRoundedRectangle(&brr, bb);
            DrawTextAligned(LText(L"✓ Copied to clipboard", L"✓ Скопировано в буфер"), m_fmtSmall.Get(), badge, MakeColor(0.24f, 0.94f, 0.62f, bAlpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Right vertical thumbnail history strip (up to 4 screenshots)
        float thumbH = 62.0f, thumbGap = 6.0f;
        for (int i = 0; i < static_cast<int>(m_shotHistory.size()); ++i) {
            float ty0 = stageTop + static_cast<float>(i) * (thumbH + thumbGap);
            D2D1_RECT_F tr = { stripL, ty0, pillRect.right - padX, ty0 + thumbH };
            D2D1_ROUNDED_RECT rr = { tr, 9.0f, 9.0f };
            bool sel = (i == m_selectedShotIdx);
            D2D1_COLOR_F bg = sel ? WithAlpha(m_palette.primary, 0.22f * alpha) : SurfaceFill(0.08f, 0.07f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
            if (m_shotHistory[i].bmp) {
                D2D1_RECT_F inR = { tr.left + 4.0f, tr.top + 4.0f, tr.right - 4.0f, tr.bottom - 4.0f };
                DrawBitmapFitRounded(m_shotHistory[i].bmp.Get(), inR, 6.0f, alpha);
            }
            if (sel) {
                D2D1_COLOR_F rim = WithAlpha(m_palette.primary, 0.85f * alpha);
                ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
                if (rb) m_rt->DrawRoundedRectangle(&rr, rb, 1.6f, nullptr);
            }
        }

        // Bottom 6 action buttons: Save PNG | Copy | Paint | Open | New Snip | Delete
        float btnTop = pillRect.bottom - 44.0f, btnBot = pillRect.bottom - 14.0f;
        float innerL = pillRect.left + padX, innerR = pillRect.right - padX;
        float btnGap = 6.0f;
        float btnW = (innerR - innerL - btnGap * 5.0f) / 6.0f;
        const wchar_t* labels[6] = { LText(L"Save PNG", L"Сохранить PNG"), LText(L"Copy", L"В буфер"), L"🎨 Paint", LText(L"Preview", L"Просмотр"), LText(L"✂ Snip", L"✂ Новый"), LText(L"Delete", L"Удалить") };
        D2D1_COLOR_F tints[6] = {
            MakeColor(0.18f, 0.86f, 0.56f),
            m_palette.primary,
            MakeColor(0.64f, 0.52f, 1.00f),
            MakeColor(0.28f, 0.74f, 1.00f),
            MakeColor(1.00f, 0.74f, 0.22f),
            MakeColor(0.96f, 0.34f, 0.40f)
        };
        for (int i = 0; i < 6; ++i) {
            float x0 = innerL + static_cast<float>(i) * (btnW + btnGap);
            D2D1_RECT_F br = { x0, btnTop, x0 + btnW, btnBot };
            bool hov = m_isHovered && m_rawMouseDipX >= br.left && m_rawMouseDipX <= br.right && m_rawMouseDipY >= br.top && m_rawMouseDipY <= br.bottom;
            D2D1_ROUNDED_RECT rr = { br, 11.0f, 11.0f };
            D2D1_COLOR_F bg = WithAlpha(tints[i], ((i == 0 ? 0.24f : 0.16f) + (hov ? 0.10f : 0.0f)) * alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
            DrawTextAligned(labels[i], m_fmtSmall.Get(), br, WithAlpha(tints[i], alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        return;
    }

    float midX = (pillRect.left + pillRect.right) * 0.5f;

    // Column Headers + QR + Plain Paste + Snip + Color Picker + Clear Files buttons
    DrawTextAligned(LText(L"Smart Clipboard", L"Умный буфер"), m_fmtSmall.Get(), { pillRect.left + padX, topY, midX - 226.0f, topY + 19.0f }, SecondaryText(0.86f * alpha));

    D2D1_RECT_F trBtn = { midX - 222.0f, topY - 1.0f, midX - 158.0f, topY + 19.0f };
    {
        bool hov = !m_shelfTranslateOpen && m_isHovered && m_rawMouseDipX >= trBtn.left && m_rawMouseDipX <= trBtn.right &&
                   m_rawMouseDipY >= trBtn.top && m_rawMouseDipY <= trBtn.bottom;
        D2D1_ROUNDED_RECT rr = { trBtn, 9.5f, 9.5f };
        D2D1_COLOR_F bg = MakeColor(0.24f, 0.72f, 1.00f, (hov ? 0.34f : 0.20f) * alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(LText(L"🌐 Trans.", L"🌐 Перевод"), m_fmtSmall.Get(), trBtn, MakeColor(0.38f, 0.80f, 1.00f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    D2D1_RECT_F qrBtn = { midX - 154.0f, topY - 1.0f, midX - 122.0f, topY + 19.0f };
    {
        bool hov = m_isHovered && m_rawMouseDipX >= qrBtn.left && m_rawMouseDipX <= qrBtn.right &&
                   m_rawMouseDipY >= qrBtn.top && m_rawMouseDipY <= qrBtn.bottom;
        D2D1_ROUNDED_RECT rr = { qrBtn, 9.5f, 9.5f };
        D2D1_COLOR_F bg = WithAlpha(m_palette.primary, (hov ? 0.34f : 0.20f) * alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(L"QR", m_fmtSmall.Get(), qrBtn, WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    D2D1_RECT_F plainBtn = { midX - 118.0f, topY - 1.0f, midX - 10.0f, topY + 19.0f };
    {
        bool hov = m_isHovered && m_rawMouseDipX >= plainBtn.left && m_rawMouseDipX <= plainBtn.right &&
                   m_rawMouseDipY >= plainBtn.top && m_rawMouseDipY <= plainBtn.bottom;
        D2D1_ROUNDED_RECT rr = { plainBtn, 9.5f, 9.5f };
        D2D1_COLOR_F bg = MakeColor(0.20f, 0.88f, 0.58f, (hov ? 0.30f : 0.20f) * alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(LText(L"Plain Paste", L"Без формата"), m_fmtSmall.Get(), plainBtn, MakeColor(0.24f, 0.92f, 0.62f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    D2D1_RECT_F snipBtn = { midX + 10.0f, topY - 1.0f, midX + 82.0f, topY + 19.0f };
    {
        bool hov = m_isHovered && m_rawMouseDipX >= snipBtn.left && m_rawMouseDipX <= snipBtn.right &&
                   m_rawMouseDipY >= snipBtn.top && m_rawMouseDipY <= snipBtn.bottom;
        D2D1_ROUNDED_RECT rr = { snipBtn, 9.5f, 9.5f };
        D2D1_COLOR_F bg = MakeColor(1.00f, 0.74f, 0.22f, (hov ? 0.30f : 0.20f) * alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(LText(L"✂ Snip", L"✂ Скрин"), m_fmtSmall.Get(), snipBtn, MakeColor(1.00f, 0.78f, 0.28f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    D2D1_RECT_F pickBtn = { midX + 88.0f, topY - 1.0f, midX + 158.0f, topY + 19.0f };
    {
        bool hov = m_isHovered && m_rawMouseDipX >= pickBtn.left && m_rawMouseDipX <= pickBtn.right &&
                   m_rawMouseDipY >= pickBtn.top && m_rawMouseDipY <= pickBtn.bottom;
        D2D1_ROUNDED_RECT rr = { pickBtn, 9.5f, 9.5f };
        D2D1_COLOR_F bg = WithAlpha(m_palette.primary, (hov ? 0.32f : 0.22f) * alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        DrawTextAligned(LText(L"💧 Color", L"💧 Цвет"), m_fmtSmall.Get(), pickBtn, WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }
    if (!m_droppedFiles.empty()) {
        DrawTextAligned(LText(L"Clear", L"Очистить"), m_fmtSmall.Get(), { pillRect.right - 74.0f, topY, pillRect.right - padX, topY + 19.0f }, MakeColor(0.96f, 0.42f, 0.46f, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
    }

    // Center divider (stops cleanly above the bottom Notification History 2x2 grid)
    float notifTop = pillRect.bottom - 126.0f;
    D2D1_COLOR_F dc = SurfaceFill(0.10f, 0.10f, alpha);
    ID2D1SolidColorBrush* db = GetSolidBrush(dc);
    if (db) {
        m_rt->DrawLine({ midX, topY + 2.0f }, { midX, notifTop - 8.0f }, db, 1.0f);
        m_rt->DrawLine({ pillRect.left + padX, notifTop - 5.0f }, { pillRect.right - padX, notifTop - 5.0f }, db, 1.0f);
    }

    float listTop = topY + 24.0f;
    float clipRowH = 36.0f;
    float fileRowH = 30.0f;

    // Left: Smart Clipboard History (up to 8 spacious rows, with #HEX color dots, math results & URL opener!)
    if (m_clipHistory.empty()) {
        DrawTextAligned(LText(L"Copy text,\n#color or math", L"Скопируйте текст,\n#цвет или пример"), m_fmtSmall.Get(), { pillRect.left + padX, listTop + 48.0f, midX - 12.0f, listTop + 100.0f }, SecondaryText(0.65f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    } else {
        int maxRows = 8;
        for (int i = 0; i < maxRows && i < static_cast<int>(m_clipHistory.size()); ++i) {
            D2D1_RECT_F r = { pillRect.left + padX, listTop + i * clipRowH, midX - 10.0f, listTop + i * clipRowH + 30.0f };
            bool hov = m_isHovered && m_rawMouseDipX >= r.left && m_rawMouseDipX <= r.right &&
                       m_rawMouseDipY >= r.top && m_rawMouseDipY <= r.bottom;
            D2D1_ROUNDED_RECT rr = { r, 9.0f, 9.0f };
            D2D1_COLOR_F bg = SurfaceFill(hov ? 0.13f : 0.08f, hov ? 0.11f : 0.07f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);

            const std::wstring& txt = m_clipHistory[i];
            D2D1_COLOR_F hexCol;
            float txtL = r.left + 10.0f;
            float txtR = r.right - 10.0f;
            if (TryParseHexColor(txt, hexCol)) {
                D2D1_COLOR_F hc = WithAlpha(hexCol, alpha);
                ID2D1SolidColorBrush* hb = GetSolidBrush(hc);
                if (hb) { D2D1_ELLIPSE el = { { r.left + 15.0f, (r.top + r.bottom) * 0.5f }, 5.5f, 5.5f }; m_rt->FillEllipse(&el, hb); }
                txtL = r.left + 26.0f;
            }
            bool isUrl = (txt.rfind(L"http://", 0) == 0 || txt.rfind(L"https://", 0) == 0);
            if (isUrl) {
                txtR = r.right - 26.0f;
                DrawTextAligned(L"↗", m_fmtSmall.Get(), { r.right - 26.0f, r.top, r.right - 6.0f, r.bottom }, WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
            DrawTextAligned(txt.c_str(), m_fmtSmall.Get(), { txtL, r.top, txtR, r.bottom }, PrimaryText(0.92f * alpha));
        }
    }

    // Right: ALL Screenshot History Items in 2x2 Preview Grid + Dropped Files below
    float rightColL = midX + 10.0f;
    float rightColR = pillRect.right - padX;
    float filesTop = listTop;

    if (!m_shotHistory.empty()) {
        float shotGap = 8.0f;
        float shotW = (rightColR - rightColL - shotGap) * 0.5f;
        float shotH = 98.0f;
        int shotCount = static_cast<int>(m_shotHistory.size());
        if (shotCount > 4) shotCount = 4;

        for (int i = 0; i < shotCount; ++i) {
            const auto& sh = m_shotHistory[i];
            int col = i % 2;
            int row = i / 2;
            float sx0 = rightColL + static_cast<float>(col) * (shotW + shotGap);
            float sy0 = listTop + static_cast<float>(row) * (shotH + shotGap);
            D2D1_RECT_F sCard = { sx0, sy0, sx0 + shotW, sy0 + shotH };

            bool cardHov = m_isHovered && m_rawMouseDipX >= sCard.left && m_rawMouseDipX <= sCard.right &&
                           m_rawMouseDipY >= sCard.top && m_rawMouseDipY <= sCard.bottom;
            D2D1_ROUNDED_RECT srr = { sCard, 10.0f, 10.0f };
            D2D1_COLOR_F sbg = SurfaceFill(cardHov ? 0.12f : 0.08f, cardHov ? 0.10f : 0.07f, alpha);
            ID2D1SolidColorBrush* sb = GetSolidBrush(sbg);
            if (sb) m_rt->FillRoundedRectangle(&srr, sb);

            // Live thumbnail preview (clicking copies to clipboard!)
            D2D1_RECT_F imgR = { sCard.left + 5.0f, sCard.top + 5.0f, sCard.right - 5.0f, sCard.bottom - 25.0f };
            if (sh.bmp) DrawBitmapFitRounded(sh.bmp.Get(), imgR, 6.0f, alpha);

            // Brief green overlay badge when copied to clipboard
            if (m_copiedShotIdx == i && m_copiedShotTimer > 0.0f) {
                float bAlpha = ClampF(m_copiedShotTimer * 2.0f, 0.0f, 1.0f) * alpha;
                D2D1_RECT_F badge = { imgR.left + 8.0f, (imgR.top + imgR.bottom) * 0.5f - 11.0f, imgR.right - 8.0f, (imgR.top + imgR.bottom) * 0.5f + 11.0f };
                D2D1_ROUNDED_RECT brr = { badge, 9.0f, 9.0f };
                D2D1_COLOR_F bbg = MakeColor(0.08f, 0.14f, 0.12f, 0.86f * bAlpha);
                ID2D1SolidColorBrush* bb = GetSolidBrush(bbg);
                if (bb) m_rt->FillRoundedRectangle(&brr, bb);
                DrawTextAligned(LText(L"✓ Copied", L"✓ В буфере"), m_fmtSmall.Get(), badge, MakeColor(0.24f, 0.94f, 0.62f, bAlpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }

            // Bottom bar: resolution on left, [✎] editor, [PNG] save & [✕] delete buttons on right
            wchar_t meta[32];
            swprintf_s(meta, L"%d×%d", sh.w, sh.h);
            DrawTextAligned(meta, m_fmtSmall.Get(), { sCard.left + 6.0f, sCard.bottom - 22.0f, sCard.right - 94.0f, sCard.bottom - 3.0f }, SecondaryText(0.82f * alpha));

            D2D1_RECT_F viewPill = { sCard.right - 92.0f, sCard.bottom - 22.0f, sCard.right - 69.0f, sCard.bottom - 4.0f };
            bool vHov = m_isHovered && m_rawMouseDipX >= viewPill.left && m_rawMouseDipX <= viewPill.right &&
                        m_rawMouseDipY >= viewPill.top && m_rawMouseDipY <= viewPill.bottom;
            {
                D2D1_ROUNDED_RECT vrr = { viewPill, 6.0f, 6.0f };
                D2D1_COLOR_F vbg = WithAlpha(m_palette.primary, (vHov ? 0.34f : 0.20f) * alpha);
                ID2D1SolidColorBrush* vb = GetSolidBrush(vbg);
                if (vb) m_rt->FillRoundedRectangle(&vrr, vb);
                DrawTextAligned(L"✎", m_fmtSmall.Get(), viewPill, WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }

            D2D1_RECT_F savePill = { sCard.right - 66.0f, sCard.bottom - 22.0f, sCard.right - 29.0f, sCard.bottom - 4.0f };
            bool pHov = m_isHovered && m_rawMouseDipX >= savePill.left && m_rawMouseDipX <= savePill.right &&
                        m_rawMouseDipY >= savePill.top && m_rawMouseDipY <= savePill.bottom;
            {
                D2D1_ROUNDED_RECT sprr = { savePill, 6.0f, 6.0f };
                D2D1_COLOR_F spbg = MakeColor(0.18f, 0.86f, 0.56f, (pHov ? 0.38f : 0.24f) * alpha);
                ID2D1SolidColorBrush* spb = GetSolidBrush(spbg);
                if (spb) m_rt->FillRoundedRectangle(&sprr, spb);
                DrawTextAligned(L"PNG", m_fmtSmall.Get(), savePill, MakeColor(0.24f, 0.92f, 0.60f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }

            D2D1_RECT_F delPill = { sCard.right - 26.0f, sCard.bottom - 22.0f, sCard.right - 5.0f, sCard.bottom - 4.0f };
            bool dHov = m_isHovered && m_rawMouseDipX >= delPill.left && m_rawMouseDipX <= delPill.right &&
                        m_rawMouseDipY >= delPill.top && m_rawMouseDipY <= delPill.bottom;
            {
                D2D1_ROUNDED_RECT drr = { delPill, 6.0f, 6.0f };
                D2D1_COLOR_F dbg = MakeColor(0.96f, 0.34f, 0.40f, (dHov ? 0.38f : 0.20f) * alpha);
                ID2D1SolidColorBrush* db2 = GetSolidBrush(dbg);
                if (db2) m_rt->FillRoundedRectangle(&drr, db2);
                DrawTextAligned(L"✕", m_fmtSmall.Get(), delPill, MakeColor(0.98f, 0.42f, 0.48f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
        }

        int shotRows = (shotCount + 1) / 2;
        filesTop = listTop + static_cast<float>(shotRows) * (shotH + shotGap) + 6.0f;
    }

    if (m_droppedFiles.empty()) {
        float emptyTop = filesTop + (m_shotHistory.empty() ? 48.0f : 12.0f);
        DrawTextAligned(LText(L"Drop files directly\nonto the island", L"Перетащите файлы\nпрямо на остров"), m_fmtSmall.Get(), { rightColL, emptyTop, rightColR, emptyTop + 48.0f }, SecondaryText(0.65f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    } else {
        int maxFiles = static_cast<int>((notifTop - 10.0f - filesTop) / fileRowH);
        if (maxFiles < 1) maxFiles = 1;
        for (int i = 0; i < maxFiles && i < static_cast<int>(m_droppedFiles.size()); ++i) {
            D2D1_RECT_F r = { rightColL, filesTop + i * fileRowH, rightColR, filesTop + i * fileRowH + 25.0f };
            bool hov = m_isHovered && m_rawMouseDipX >= r.left && m_rawMouseDipX <= r.right &&
                       m_rawMouseDipY >= r.top && m_rawMouseDipY <= r.bottom;
            D2D1_ROUNDED_RECT rr = { r, 8.0f, 8.0f };
            D2D1_COLOR_F bg = SurfaceFill(hov ? 0.13f : 0.08f, hov ? 0.11f : 0.07f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&rr, b);
            const std::wstring& full = m_droppedFiles[i];
            size_t sl = full.rfind(L'\\');
            std::wstring base = (sl != std::wstring::npos) ? full.substr(sl + 1) : full;
            DrawTextAligned(base.c_str(), m_fmtSmall.Get(), { r.left + 8.0f, r.top, r.right - 8.0f, r.bottom }, PrimaryText(0.92f * alpha));
        }
    }

    // Bottom Compact Notification History Strip (up to 4 cards, click to open full popup!)
    {
        wchar_t nhHdr[40];
        if (!m_notifHistory.empty()) swprintf_s(nhHdr, LText(L"Notifications (%d)", L"Уведомления (%d)"), static_cast<int>(m_notifHistory.size()));
        else wcscpy_s(nhHdr, LText(L"Notifications", L"Уведомления"));
        DrawTextAligned(nhHdr, m_fmtSmall.Get(), { pillRect.left + padX, notifTop, pillRect.right - 90.0f, notifTop + 16.0f }, SecondaryText(0.84f * alpha));
        if (!m_notifHistory.empty()) {
            DrawTextAligned(LText(L"Clear", L"Очистить"), m_fmtSmall.Get(), { pillRect.right - 76.0f, notifTop, pillRect.right - padX, notifTop + 16.0f },
                            MakeColor(0.96f, 0.42f, 0.46f, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
        }

        float rowTop = notifTop + 20.0f, rowBot = pillRect.bottom - 12.0f;
        if (m_notifHistory.empty()) {
            D2D1_RECT_F er = { pillRect.left + padX, rowTop, pillRect.right - padX, rowBot };
            D2D1_ROUNDED_RECT err = { er, 12.0f, 12.0f };
            D2D1_COLOR_F ebg = SurfaceFill(0.055f, 0.05f, alpha);
            ID2D1SolidColorBrush* eb = GetSolidBrush(ebg);
            if (eb) m_rt->FillRoundedRectangle(&err, eb);
            DrawTextAligned(LText(L"New Windows notifications will appear here", L"Новые уведомления Windows появятся здесь"), m_fmtSmall.Get(), er, SecondaryText(0.62f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        } else {
            int cnt = std::min<int>(static_cast<int>(m_notifHistory.size()), 4);
            float nGap = 8.0f;
            float nW = (pillRect.right - pillRect.left - padX * 2.0f - nGap) * 0.5f;
            float nCardH = 44.0f;
            float nRowH = 48.0f;
            for (int i = 0; i < cnt; ++i) {
                const auto& nf = m_notifHistory[i];
                int col = i % 2, row = i / 2;
                float nx0 = pillRect.left + padX + static_cast<float>(col) * (nW + nGap);
                float ny0 = rowTop + static_cast<float>(row) * nRowH;
                D2D1_RECT_F nr = { nx0, ny0, nx0 + nW, ny0 + nCardH };
                bool hov = (m_openNotifIdx < 0) && m_isHovered &&
                           m_rawMouseDipX >= nr.left && m_rawMouseDipX <= nr.right &&
                           m_rawMouseDipY >= nr.top && m_rawMouseDipY <= nr.bottom;
                D2D1_ROUNDED_RECT nrr = { nr, 11.0f, 11.0f };
                D2D1_COLOR_F nbg = SurfaceFill(hov ? 0.14f : 0.08f, hov ? 0.12f : 0.07f, alpha);
                ID2D1SolidColorBrush* nb = GetSolidBrush(nbg);
                if (nb) m_rt->FillRoundedRectangle(&nrr, nb);

                // Real App Icon (24x24) + app name + time + preview
                D2D1_RECT_F cardIconR = { nr.left + 8.0f, nr.top + 10.0f, nr.left + 32.0f, nr.top + 34.0f };
                DrawNotifAppIcon(nf, cardIconR, 6.0f, alpha);

                DrawTextAligned(nf.appName.c_str(), m_fmtSmall.Get(), { nr.left + 38.0f, nr.top + 4.0f, nr.right - 44.0f, nr.top + 19.0f },
                                WithAlpha(m_palette.primary, 0.95f * alpha));
                if (!nf.timeLabel.empty()) {
                    DrawTextAligned(nf.timeLabel.c_str(), m_fmtSmall.Get(), { nr.right - 46.0f, nr.top + 4.0f, nr.right - 8.0f, nr.top + 19.0f },
                                    SecondaryText(0.72f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
                }
                std::wstring previewTxt = nf.title;
                if (!nf.body.empty()) {
                    if (!previewTxt.empty()) previewTxt += L" — ";
                    previewTxt += nf.body;
                }
                DrawTextAligned(previewTxt.c_str(), m_fmtSubtitle.Get(), { nr.left + 38.0f, nr.top + 20.0f, nr.right - 10.0f, nr.bottom - 4.0f },
                                PrimaryText(0.92f * alpha));
            }
        }
    }

    // Floating Full Notification Popup Modal (dims the main island slightly behind it!)
    if (m_openNotifIdx >= 0 && m_openNotifIdx < static_cast<int>(m_notifHistory.size())) {
        const auto& nf = m_notifHistory[m_openNotifIdx];
        D2D1_RECT_F dimR = { pillRect.left + 4.0f, pillRect.top + 43.0f, pillRect.right - 4.0f, pillRect.bottom - 4.0f };
        D2D1_ROUNDED_RECT drr = { dimR, 22.0f, 22.0f };
        D2D1_COLOR_F dbg = MakeColor(0.02f, 0.02f, 0.04f, 0.72f * alpha);
        ID2D1SolidColorBrush* db2 = GetSolidBrush(dbg);
        if (db2) m_rt->FillRoundedRectangle(&drr, db2);

        float cx = (dimR.left + dimR.right) * 0.5f;
        float cy = (dimR.top + dimR.bottom) * 0.5f;
        float popW = 460.0f, popH = 252.0f;
        D2D1_RECT_F popR = { cx - popW * 0.5f, cy - popH * 0.5f, cx + popW * 0.5f, cy + popH * 0.5f };
        D2D1_ROUNDED_RECT prr = { popR, 18.0f, 18.0f };
        D2D1_COLOR_F pbg = m_prefs.lightTheme ? MakeColor(0.97f, 0.97f, 0.99f, 0.99f * alpha) : MakeColor(0.09f, 0.09f, 0.11f, 0.99f * alpha);
        ID2D1SolidColorBrush* pb = GetSolidBrush(pbg);
        if (pb) m_rt->FillRoundedRectangle(&prr, pb);
        D2D1_COLOR_F prim = SurfaceFill(0.24f, 0.20f, alpha);
        ID2D1SolidColorBrush* prb = GetSolidBrush(prim);
        if (prb) m_rt->DrawRoundedRectangle(&prr, prb, 1.2f);

        // Popup Header: Real App Icon + Name + Time + [✕]
        D2D1_RECT_F popIconR = { popR.left + 14.0f, popR.top + 12.0f, popR.left + 40.0f, popR.top + 38.0f };
        DrawNotifAppIcon(nf, popIconR, 7.0f, alpha);

        std::wstring hdr = nf.appName;
        if (!nf.timeLabel.empty()) hdr += L"   •   " + nf.timeLabel;
        DrawTextAligned(hdr.c_str(), m_fmtSmall.Get(), { popR.left + 48.0f, popR.top + 15.0f, popR.right - 44.0f, popR.top + 35.0f }, WithAlpha(m_palette.primary, 0.95f * alpha));

        D2D1_RECT_F closeBtn = { popR.right - 34.0f, popR.top + 13.0f, popR.right - 12.0f, popR.top + 35.0f };
        {
            D2D1_ROUNDED_RECT crr = { closeBtn, 9.0f, 9.0f };
            D2D1_COLOR_F cbg = SurfaceFill(0.14f, 0.12f, alpha);
            ID2D1SolidColorBrush* cb = GetSolidBrush(cbg);
            if (cb) m_rt->FillRoundedRectangle(&crr, cb);
            DrawTextAligned(L"✕", m_fmtSmall.Get(), closeBtn, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Divider
        D2D1_COLOR_F sep = SurfaceFill(0.12f, 0.10f, alpha);
        ID2D1SolidColorBrush* spb = GetSolidBrush(sep);
        if (spb) m_rt->DrawLine({ popR.left + 16.0f, popR.top + 44.0f }, { popR.right - 16.0f, popR.top + 44.0f }, spb, 1.0f);

        // Full Title & Full Body (wrapped multi-line!)
        DrawTextWrapped(nf.title.c_str(), m_fmtTitle.Get(), { popR.left + 18.0f, popR.top + 52.0f, popR.right - 18.0f, popR.top + 96.0f }, PrimaryText(0.97f * alpha));
        if (!nf.body.empty()) {
            DrawTextWrapped(nf.body.c_str(), m_fmtSubtitle.Get(), { popR.left + 18.0f, popR.top + 98.0f, popR.right - 18.0f, popR.bottom - 48.0f }, SecondaryText(0.92f * alpha));
        }

        // Bottom 3 Buttons: [Копировать] [Удалить] [Закрыть]
        float bTop = popR.bottom - 42.0f, bBot = popR.bottom - 14.0f;
        float bGap = 8.0f;
        float bW = (popW - 32.0f - bGap * 2.0f) / 3.0f;
        const wchar_t* bLabels[3] = { LText(L"Copy", L"Копировать"), LText(L"Delete", L"Удалить"), LText(L"Close", L"Закрыть") };
        D2D1_COLOR_F bCols[3] = { m_palette.primary, MakeColor(0.96f, 0.34f, 0.40f), PrimaryText(0.90f) };
        for (int i = 0; i < 3; ++i) {
            D2D1_RECT_F br = { popR.left + 16.0f + i * (bW + bGap), bTop, popR.left + 16.0f + i * (bW + bGap) + bW, bBot };
            bool hov = m_isHovered && m_rawMouseDipX >= br.left && m_rawMouseDipX <= br.right && m_rawMouseDipY >= br.top && m_rawMouseDipY <= br.bottom;
            D2D1_ROUNDED_RECT brr = { br, 10.0f, 10.0f };
            D2D1_COLOR_F bbg = (i == 2) ? SurfaceFill(hov ? 0.18f : 0.11f, hov ? 0.15f : 0.09f, alpha)
                                        : WithAlpha(bCols[i], (hov ? 0.30f : 0.18f) * alpha);
            ID2D1SolidColorBrush* bb = GetSolidBrush(bbg);
            if (bb) m_rt->FillRoundedRectangle(&brr, bb);
            DrawTextAligned(bLabels[i], m_fmtSmall.Get(), br, WithAlpha(bCols[i], alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    }

    // Floating QR Code Overlay (when user clicked [QR] on Shelf)
    if (m_shelfQrOpen && m_qrSize > 0 && static_cast<int>(m_qrModules.size()) == m_qrSize * m_qrSize) {
        D2D1_RECT_F dimR = { pillRect.left + 4.0f, pillRect.top + 43.0f, pillRect.right - 4.0f, pillRect.bottom - 4.0f };
        D2D1_ROUNDED_RECT drr = { dimR, 22.0f, 22.0f };
        D2D1_COLOR_F dbg = MakeColor(0.03f, 0.03f, 0.05f, 0.86f * alpha);
        ID2D1SolidColorBrush* db2 = GetSolidBrush(dbg);
        if (db2) m_rt->FillRoundedRectangle(&drr, db2);

        float cx = (dimR.left + dimR.right) * 0.5f;
        float cy = (dimR.top + dimR.bottom) * 0.5f - 10.0f;
        float boxS = 206.0f;
        D2D1_RECT_F qBox = { cx - boxS * 0.5f, cy - boxS * 0.5f, cx + boxS * 0.5f, cy + boxS * 0.5f };
        D2D1_ROUNDED_RECT qrr = { qBox, 14.0f, 14.0f };
        D2D1_COLOR_F wCol = MakeColor(1.0f, 1.0f, 1.0f, alpha);
        ID2D1SolidColorBrush* wb = GetSolidBrush(wCol);
        if (wb) m_rt->FillRoundedRectangle(&qrr, wb);

        float quiet = 14.0f;
        float cell = (boxS - quiet * 2.0f) / static_cast<float>(m_qrSize);
        D2D1_COLOR_F kCol = MakeColor(0.05f, 0.05f, 0.07f, alpha);
        ID2D1SolidColorBrush* kb = GetSolidBrush(kCol);
        if (kb) {
            for (int y = 0; y < m_qrSize; ++y) {
                for (int x = 0; x < m_qrSize; ++x) {
                    if (m_qrModules[y * m_qrSize + x]) {
                        D2D1_RECT_F mr = {
                            qBox.left + quiet + x * cell,
                            qBox.top + quiet + y * cell,
                            qBox.left + quiet + (x + 1) * cell + 0.35f,
                            qBox.top + quiet + (y + 1) * cell + 0.35f
                        };
                        m_rt->FillRectangle(&mr, kb);
                    }
                }
            }
        }
        DrawTextAligned(m_qrLabel.c_str(), m_fmtHud.Get(), { dimR.left + 24.0f, qBox.bottom + 8.0f, dimR.right - 24.0f, qBox.bottom + 28.0f }, MakeColor(1.0f, 1.0f, 1.0f, 0.94f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        DrawTextAligned(LText(L"Scan with phone camera • click to close", L"Наведите камеру телефона • клик — закрыть"), m_fmtSmall.Get(), { dimR.left + 24.0f, qBox.bottom + 27.0f, dimR.right - 24.0f, qBox.bottom + 45.0f }, MakeColor(0.75f, 0.78f, 0.85f, 0.82f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    // Floating Quick Translator Modal Overlay (Google Translate + MyMemory fallback)
    if (m_shelfTranslateOpen) {
        D2D1_RECT_F dimR = { pillRect.left + 4.0f, pillRect.top + 43.0f, pillRect.right - 4.0f, pillRect.bottom - 4.0f };
        D2D1_ROUNDED_RECT drr = { dimR, 22.0f, 22.0f };
        D2D1_COLOR_F dbg = MakeColor(0.02f, 0.02f, 0.04f, 0.78f * alpha);
        ID2D1SolidColorBrush* db2 = GetSolidBrush(dbg);
        if (db2) m_rt->FillRoundedRectangle(&drr, db2);

        float cx = (dimR.left + dimR.right) * 0.5f, cy = (dimR.top + dimR.bottom) * 0.5f;
        float popW = 604.0f, popH = 382.0f;
        D2D1_RECT_F popR = { cx - popW * 0.5f, cy - popH * 0.5f, cx + popW * 0.5f, cy + popH * 0.5f };
        D2D1_ROUNDED_RECT prr = { popR, 18.0f, 18.0f };
        D2D1_COLOR_F pbg = m_prefs.lightTheme ? MakeColor(0.97f, 0.97f, 0.99f, 0.99f * alpha) : MakeColor(0.09f, 0.09f, 0.11f, 0.99f * alpha);
        ID2D1SolidColorBrush* pb = GetSolidBrush(pbg);
        if (pb) m_rt->FillRoundedRectangle(&prr, pb);
        D2D1_COLOR_F prim = SurfaceFill(0.24f, 0.20f, alpha);
        ID2D1SolidColorBrush* prb = GetSolidBrush(prim);
        if (prb) m_rt->DrawRoundedRectangle(&prr, prb, 1.2f);

        auto isHovT = [&](const D2D1_RECT_F& r) -> bool {
            return m_isHovered && m_rawMouseDipX >= r.left && m_rawMouseDipX <= r.right &&
                   m_rawMouseDipY >= r.top && m_rawMouseDipY <= r.bottom;
        };

        // Header
        std::wstring hdrTitle = LText(L"🌐 Inline Translator", L"🌐 Google Переводчик");
        if (!m_trDetectedLang.empty()) hdrTitle += L"  •  " + m_trDetectedLang;
        DrawTextAligned(hdrTitle.c_str(), m_fmtHud.Get(), { popR.left + 16.0f, popR.top + 11.0f, popR.right - 46.0f, popR.top + 33.0f }, PrimaryText(0.96f * alpha));

        D2D1_RECT_F xBtn = { popR.right - 36.0f, popR.top + 11.0f, popR.right - 12.0f, popR.top + 33.0f };
        {
            D2D1_ROUNDED_RECT xrr = { xBtn, 8.5f, 8.5f };
            D2D1_COLOR_F xbg = SurfaceFill(isHovT(xBtn) ? 0.20f : 0.12f, isHovT(xBtn) ? 0.18f : 0.10f, alpha);
            ID2D1SolidColorBrush* xb = GetSolidBrush(xbg);
            if (xb) m_rt->FillRoundedRectangle(&xrr, xb);
            DrawTextAligned(L"✕", m_fmtSmall.Get(), xBtn, PrimaryText(0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Target Language Selector Bar (popR.top + 42 .. popR.top + 68)
        static constexpr const wchar_t* kTrLblsEn[6] = { L"Auto → EN", L"Russian", L"English", L"Deutsch", L"Français", L"Español" };
        static constexpr const wchar_t* kTrLblsRu[6] = { L"Авто (RU↔EN)", L"Русский", L"English", L"Deutsch", L"Français", L"Español" };
        const wchar_t* const* kTrLbls = IsRussianUi() ? kTrLblsRu : kTrLblsEn;
        D2D1_RECT_F lBar = { popR.left + 14.0f, popR.top + 42.0f, popR.right - 14.0f, popR.top + 68.0f };
        float lW = (lBar.right - lBar.left) / 6.0f;
        for (int i = 0; i < 6; ++i) {
            D2D1_RECT_F lr = { lBar.left + i * lW + 2.0f, lBar.top, lBar.left + (i + 1) * lW - 2.0f, lBar.bottom };
            bool act = (m_trTargetIdx == i);
            bool hov = isHovT(lr);
            D2D1_ROUNDED_RECT lrr = { lr, 8.5f, 8.5f };
            D2D1_COLOR_F lbg = act ? WithAlpha(m_palette.primary, 0.30f * alpha) : SurfaceFill(hov ? 0.14f : 0.08f, hov ? 0.12f : 0.07f, alpha);
            ID2D1SolidColorBrush* lb = GetSolidBrush(lbg);
            if (lb) m_rt->FillRoundedRectangle(&lrr, lb);
            DrawTextAligned(kTrLbls[i], m_fmtSmall.Get(), lr, act ? PrimaryText(0.98f * alpha) : SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Source Text Input Box (popR.top + 76 .. popR.top + 184)
        D2D1_RECT_F srcBox = { popR.left + 14.0f, popR.top + 76.0f, popR.right - 14.0f, popR.top + 184.0f };
        {
            D2D1_ROUNDED_RECT srr = { srcBox, 12.0f, 12.0f };
            D2D1_COLOR_F sbg = SurfaceFill(0.10f, 0.085f, alpha);
            ID2D1SolidColorBrush* sb = GetSolidBrush(sbg);
            if (sb) m_rt->FillRoundedRectangle(&srr, sb);
            D2D1_COLOR_F srim = m_trInputFocused ? WithAlpha(m_palette.primary, 0.65f * alpha) : SurfaceFill(0.16f, 0.14f, alpha);
            ID2D1SolidColorBrush* srb = GetSolidBrush(srim);
            if (srb) m_rt->DrawRoundedRectangle(&srr, srb, 1.2f);

            DrawTextAligned(LText(L"Source text (type or press Ctrl+V)", L"Исходный текст (печатайте или Ctrl+V)"), m_fmtSmall.Get(), { srcBox.left + 12.0f, srcBox.top + 6.0f, srcBox.right - 40.0f, srcBox.top + 22.0f }, SecondaryText(0.68f * alpha));
            if (!m_trSourceText.empty()) {
                DrawTextAligned(L"✕", m_fmtSmall.Get(), { srcBox.right - 32.0f, srcBox.top + 5.0f, srcBox.right - 8.0f, srcBox.top + 24.0f }, SecondaryText(0.82f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
            bool caret = m_trInputFocused && (fmodf(m_elapsedTime, 1.0f) < 0.55f);
            D2D1_RECT_F stR = { srcBox.left + 12.0f, srcBox.top + 24.0f, srcBox.right - 12.0f, srcBox.bottom - 8.0f };
            if (m_trSourceText.empty()) {
                DrawTextWrapped(caret ? LText(L"| Type or paste text to translate...", L"| Введите фразу для перевода...") : LText(L"Type or paste text to translate...", L"Введите фразу для перевода..."), m_fmtSubtitle.Get(), stR, SecondaryText(0.55f * alpha));
            } else {
                std::wstring shown = m_trSourceText + (caret ? L"|" : L"");
                DrawTextWrapped(shown.c_str(), m_fmtSubtitle.Get(), stR, PrimaryText(0.95f * alpha));
            }
        }

        // Translation Result Box (popR.top + 194 .. popR.bottom - 50)
        D2D1_RECT_F resBox = { popR.left + 14.0f, popR.top + 194.0f, popR.right - 14.0f, popR.bottom - 50.0f };
        {
            D2D1_ROUNDED_RECT rrr = { resBox, 12.0f, 12.0f };
            D2D1_COLOR_F rbg = MakeColor(0.18f, 0.72f, 1.00f, 0.11f * alpha);
            ID2D1SolidColorBrush* rb = GetSolidBrush(rbg);
            if (rb) m_rt->FillRoundedRectangle(&rrr, rb);
            D2D1_COLOR_F rrim = MakeColor(0.24f, 0.76f, 1.00f, 0.30f * alpha);
            ID2D1SolidColorBrush* rrb = GetSolidBrush(rrim);
            if (rrb) m_rt->DrawRoundedRectangle(&rrr, rrb, 1.0f);

            const wchar_t* resHdr = (m_trCopiedTimer > 0.0f) ? LText(L"✓ Translation copied!", L"✓ Перевод скопирован в буфер!")
                                  : (m_trLoading ? LText(L"Translating...", L"Переводим...") : LText(L"Translation (click to copy)", L"Перевод (клик — скопировать)"));
            D2D1_COLOR_F rhCol = (m_trCopiedTimer > 0.0f) ? MakeColor(0.22f, 0.94f, 0.62f, alpha) : MakeColor(0.42f, 0.82f, 1.00f, 0.90f * alpha);
            DrawTextAligned(resHdr, m_fmtSmall.Get(), { resBox.left + 12.0f, resBox.top + 6.0f, resBox.right - 12.0f, resBox.top + 22.0f }, rhCol);

            D2D1_RECT_F rtR = { resBox.left + 12.0f, resBox.top + 25.0f, resBox.right - 12.0f, resBox.bottom - 8.0f };
            if (m_trLoading && m_trResultText.empty()) {
                DrawTextAligned(LText(L"Requesting translation...", L"Запрос к Google Translate..."), m_fmtSubtitle.Get(), rtR, SecondaryText(0.72f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            } else if (!m_trResultText.empty()) {
                DrawTextWrapped(m_trResultText.c_str(), m_fmtTitle.Get(), rtR, PrimaryText(0.98f * alpha));
            } else if (!m_trSourceText.empty()) {
                DrawTextAligned(LText(L"Press Enter to translate", L"Нажмите Enter для перевода"), m_fmtSmall.Get(), rtR, SecondaryText(0.60f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
        }

        // Bottom Actions (popR.bottom - 42 .. popR.bottom - 12)
        float bW = (popW - 28.0f - 16.0f) / 3.0f;
        const wchar_t* bLbls[3] = {
            (m_trCopiedTimer > 0.0f) ? LText(L"✓ Copied", L"✓ Скопировано") : LText(L"📋 Copy result", L"📋 Копировать перевод"),
            LText(L"⇄ Swap lang", L"⇄ Поменять язык"),
            LText(L"📋 Paste clip", L"📋 Взять из буфера")
        };
        for (int i = 0; i < 3; ++i) {
            D2D1_RECT_F br = { popR.left + 14.0f + i * (bW + 8.0f), popR.bottom - 42.0f, popR.left + 14.0f + i * (bW + 8.0f) + bW, popR.bottom - 12.0f };
            bool hov = isHovT(br);
            D2D1_ROUNDED_RECT brr = { br, 10.0f, 10.0f };
            D2D1_COLOR_F bbg = (i == 0) ? MakeColor(0.18f, 0.88f, 0.56f, (hov ? 0.36f : 0.24f) * alpha)
                                        : SurfaceFill(hov ? 0.16f : 0.10f, hov ? 0.14f : 0.08f, alpha);
            ID2D1SolidColorBrush* bb = GetSolidBrush(bbg);
            if (bb) m_rt->FillRoundedRectangle(&brr, bb);
            DrawTextAligned(bLbls[i], m_fmtSmall.Get(), br,
                            (i == 0) ? MakeColor(0.24f, 0.96f, 0.66f, alpha) : PrimaryText(0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    }
}

std::vector<const VeilServerInfo*> DynamicIslandApp::GetFilteredVeilServers() const {
    std::vector<const VeilServerInfo*> out;
    std::string subId;
    if (m_veilSubFilterIdx >= 0 && m_veilSubFilterIdx < static_cast<int>(m_veilSnap.subscriptions.size())) {
        subId = m_veilSnap.subscriptions[m_veilSubFilterIdx].id;
    }
    std::wstring qLow = m_veilSearchQuery;
    if (!qLow.empty()) CharLowerBuffW(qLow.data(), static_cast<DWORD>(qLow.size()));
    for (const auto& s : m_veilSnap.servers) {
        if (m_veilFavOnly && !s.isFavorite) continue;
        if (!subId.empty() && s.subscriptionId != subId) continue;
        if (!qLow.empty()) {
            std::wstring hay = s.displayName + L" " + s.name + L" " + s.location + L" " + s.countryCode + L" " + s.protocol;
            CharLowerBuffW(hay.data(), static_cast<DWORD>(hay.size()));
            if (hay.find(qLow) == std::wstring::npos) continue;
        }
        out.push_back(&s);
    }
    if (m_veilSortByPing) {
        auto pingRank = [](const VeilServerInfo* s) -> int {
            if (!s->pingFailed && s->pingMs >= 0) return s->pingMs;
            if (s->pingPending) return 1000000;
            if (!s->pingFailed) return 2000000; // Not yet pinged
            return 3000000;                     // Failed ping at very bottom
        };
        std::stable_sort(out.begin(), out.end(), [&](const VeilServerInfo* a, const VeilServerInfo* b) {
            return pingRank(a) < pingRank(b);
        });
    }
    return out;
}

void DynamicIslandApp::DrawTabVeil(const D2D1_RECT_F& pillRect, float alpha) {
    float padX = 16.0f;
    float innerL = pillRect.left + padX;
    float innerR = pillRect.right - padX;
    float topY = pillRect.top;
    float bottomY = pillRect.bottom;

    auto isHover = [&](const D2D1_RECT_F& r) -> bool {
        return m_isHovered && m_rawMouseDipX >= r.left && m_rawMouseDipX <= r.right &&
               m_rawMouseDipY >= r.top && m_rawMouseDipY <= r.bottom;
    };
    auto drawCard = [&](const D2D1_RECT_F& r, float rad, const D2D1_COLOR_F& tintCol, float tintA, bool hov = false) {
        D2D1_ROUNDED_RECT rr = { r, rad, rad };
        D2D1_COLOR_F bg = (tintA > 0.001f)
            ? WithAlpha(tintCol, (tintA + (hov ? 0.05f : 0.0f)) * alpha)
            : SurfaceFill(hov ? 0.095f : 0.068f, hov ? 0.085f : 0.058f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
        D2D1_COLOR_F rim = (tintA > 0.001f)
            ? WithAlpha(tintCol, 0.36f * alpha)
            : SurfaceFill(hov ? 0.18f : 0.11f, hov ? 0.16f : 0.10f, alpha);
        ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
        if (rb) m_rt->DrawRoundedRectangle(&rr, rb, 1.0f);
    };
    auto fmtSpeed = [](double bps) -> std::wstring {
        if (!std::isfinite(bps) || bps < 0.0) bps = 0.0;
        if (bps > 1e15) bps = 1e15;
        wchar_t b[32] = {};
        if (bps >= 1024.0 * 1024.0) _snwprintf_s(b, _TRUNCATE, LText(L"%.1f MB/s", L"%.1f МБ/с"), bps / (1024.0 * 1024.0));
        else if (bps >= 1024.0) _snwprintf_s(b, _TRUNCATE, LText(L"%.0f KB/s", L"%.0f КБ/с"), bps / 1024.0);
        else _snwprintf_s(b, _TRUNCATE, LText(L"%.0f B/s", L"%.0f Б/с"), bps);
        return b;
    };
    auto fmtUptime = [](int sec) -> std::wstring {
        if (sec < 0) sec = 0;
        int h = sec / 3600, m = (sec % 3600) / 60, s = sec % 60;
        wchar_t b[24];
        if (h > 0) swprintf_s(b, L"%d:%02d:%02d", h, m, s);
        else swprintf_s(b, L"%02d:%02d", m, s);
        return b;
    };

    // Offline / Not Running State
    if (!m_veilSnap.running) {
        float bodyTop = topY + 50.0f;
        float bodyBot = bottomY - 16.0f;
        float cx = (pillRect.left + pillRect.right) * 0.5f;

        D2D1_COLOR_F accentCol = m_veilSnap.bridgeFound ? MakeColor(0.24f, 0.72f, 1.00f, alpha) : MakeColor(0.62f, 0.68f, 0.80f, alpha);
        D2D1_COLOR_F halo = WithAlpha(accentCol, 0.16f * alpha);
        ID2D1SolidColorBrush* hb = GetSolidBrush(halo);
        if (hb) { D2D1_ELLIPSE el = { { cx, bodyTop + 30.0f }, 22.0f, 22.0f }; m_rt->FillEllipse(&el, hb); }
        DrawShieldIcon(cx, bodyTop + 30.0f, 1.35f, accentCol);

        const wchar_t* title = m_veilSnap.bridgeFound ? LText(L"Veil VPN Not Running", L"Veil VPN не запущен") : LText(L"Veil VPN Not Found", L"Veil VPN не найден");
        const wchar_t* sub = (m_veilSnap.bridgeFound && !m_veilSnap.exePath.empty())
            ? LText(L"Launch Veil to control servers and modes right from the island", L"Запустите Veil, чтобы управлять серверами и режимами прямо из острова")
            : LText(L"Launch Veil for Windows — the local bridge will connect automatically", L"Запустите Veil для Windows — локальный мост подключится автоматически");
        DrawTextAligned(title, m_fmtTitle.Get(), { innerL, bodyTop + 58.0f, innerR, bodyTop + 80.0f }, PrimaryText(0.96f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        DrawTextAligned(sub, m_fmtSmall.Get(), { innerL + 10.0f, bodyTop + 80.0f, innerR - 10.0f, bodyTop + 102.0f }, SecondaryText(0.78f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

        float btnT = bodyBot - 36.0f, btnB = bodyBot - 4.0f;
        if (!m_veilSnap.exePath.empty()) {
            D2D1_RECT_F runR = { cx - 146.0f, btnT, cx + 18.0f, btnB };
            D2D1_RECT_F refR = { cx + 26.0f, btnT, cx + 146.0f, btnB };
            drawCard(runR, 11.0f, MakeColor(0.18f, 0.88f, 0.56f), 0.24f, isHover(runR));
            DrawTextAligned(LText(L"▶ Launch Veil", L"▶ Запустить Veil"), m_fmtHud.Get(), runR, MakeColor(0.24f, 0.96f, 0.66f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            drawCard(refR, 11.0f, m_palette.primary, 0.0f, isHover(refR));
            DrawTextAligned(LText(L"↻ Refresh", L"↻ Обновить"), m_fmtSmall.Get(), refR, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        } else {
            D2D1_RECT_F chkR = { cx - 110.0f, btnT, cx + 110.0f, btnB };
            drawCard(chkR, 11.0f, m_palette.primary, 0.18f, isHover(chkR));
            DrawTextAligned(LText(L"↻ Check Connection", L"↻ Проверить подключение"), m_fmtSmall.Get(), chkR, PrimaryText(0.94f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
        return;
    }

    // Running State: Streamlined Compact Veil Hub (640 x 514)
    D2D1_COLOR_F greenCol = MakeColor(0.18f, 0.90f, 0.56f);
    D2D1_COLOR_F amberCol = MakeColor(1.00f, 0.74f, 0.22f);
    D2D1_COLOR_F redCol   = MakeColor(0.98f, 0.36f, 0.40f);
    D2D1_COLOR_F stateCol = m_veilSnap.connected ? greenCol : (m_veilSnap.connecting ? amberCol : (m_veilSnap.trafficBlocked ? redCol : m_palette.primary));

    // 1. Top Hero Card (top + 48 .. top + 122)
    float heroT = topY + 48.0f, heroB = topY + 122.0f;
    D2D1_RECT_F heroR = { innerL, heroT, innerR, heroB };
    drawCard(heroR, 16.0f, stateCol, m_veilSnap.connected ? 0.12f : (m_veilSnap.connecting ? 0.10f : 0.0f), false);

    // Left Power Toggle Button
    float pCx = innerL + 36.0f, pCy = heroT + 37.0f;
    {
        float dx = m_rawMouseDipX - pCx, dy = m_rawMouseDipY - pCy;
        bool pHov = m_isHovered && (dx * dx + dy * dy <= 26.0f * 26.0f);
        DrawVeilPowerButton(pCx, pCy, m_veilSnap.connected, m_veilSnap.connecting, pHov, alpha);
    }

    // Center Hero Status Info
    float infoL = innerL + 70.0f, infoR = innerR - 196.0f;
    const VeilServerInfo* curSrv = m_veilSnap.hasActiveServer ? &m_veilSnap.activeServer
                                 : (m_veilSnap.hasSelectedServer ? &m_veilSnap.selectedServer : nullptr);
    float titleX = infoL;
    if (curSrv && !curSrv->countryCode.empty()) {
        DrawCountryFlag({ infoL, heroT + 8.0f, infoL + 18.0f, heroT + 26.0f }, curSrv->countryCode, alpha);
        titleX = infoL + 24.0f;
    }
    std::wstring line1 = (curSrv && !curSrv->displayName.empty())
        ? curSrv->displayName
        : std::wstring(m_veilSnap.connected ? LText(L"Connected", L"Подключён") : (m_veilSnap.connecting ? LText(L"Connecting...", L"Подключение...") : LText(L"Disconnected", L"Отключён")));
    DrawTextAligned(line1.c_str(), m_fmtTitle.Get(), { titleX, heroT + 7.0f, infoR - 104.0f, heroT + 27.0f }, PrimaryText(0.98f * alpha));

    if (m_veilSnap.trafficBlocked) {
        DrawTextAligned(L"Kill Switch!", m_fmtSmall.Get(), { infoR - 102.0f, heroT + 8.0f, infoR, heroT + 26.0f }, WithAlpha(redCol, alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);
    } else if (curSrv) {
        std::wstring meta = curSrv->protocol;
        if (curSrv->pingMs >= 0) {
            wchar_t pb[24]; swprintf_s(pb, LText(L"%s%d ms", L"%s%d мс"), meta.empty() ? L"" : L" • ", curSrv->pingMs);
            meta += pb;
        }
        D2D1_COLOR_F mCol = (curSrv->pingMs >= 0 && curSrv->pingMs < 120) ? WithAlpha(greenCol, alpha)
                          : ((curSrv->pingMs >= 120 && curSrv->pingMs < 240) ? WithAlpha(amberCol, alpha) : SecondaryText(0.84f * alpha));
        DrawTextAligned(meta.c_str(), m_fmtSmall.Get(), { infoR - 104.0f, heroT + 8.0f, infoR, heroT + 26.0f }, mCol, DWRITE_TEXT_ALIGNMENT_TRAILING);
    }

    // Line 2: Live Speed + Uptime + Engine OR Summary
    std::wstring line2;
    if (m_veilSnap.connected) {
        line2 = L"↓ " + fmtSpeed(m_veilSnap.downBps) + L"  ↑ " + fmtSpeed(m_veilSnap.upBps) +
                L"  •  " + fmtUptime(m_veilSnap.uptimeSec);
        if (!m_veilSnap.engine.empty()) line2 += L"  •  " + m_veilSnap.engine;
    } else {
        wchar_t sBuf[96];
        swprintf_s(sBuf, LText(L"Off  •  %s  •  Servers: %d", L"Отключён  •  %s  •  Серверов: %d"),
                   m_veilSnap.isAdmin ? LText(L"Admin ✓", L"Админ ✓") : LText(L"No Admin", L"Без админа"),
                   m_veilSnap.serverCount > 0 ? m_veilSnap.serverCount : static_cast<int>(m_veilSnap.servers.size()));
        line2 = sBuf;
    }
    DrawTextAligned(line2.c_str(), m_fmtSubtitle.Get(), { infoL, heroT + 29.0f, infoR, heroT + 48.0f },
                    m_veilSnap.connected ? PrimaryText(0.88f * alpha) : SecondaryText(0.84f * alpha));

    // Line 3: Error Banner OR Exit IP + Location
    if (!m_veilSnap.lastError.empty()) {
        std::wstring errLine = L"⚠ " + m_veilSnap.lastError;
        DrawTextAligned(errLine.c_str(), m_fmtSmall.Get(), { infoL, heroT + 49.0f, infoR, heroT + 68.0f }, WithAlpha(amberCol, 0.96f * alpha));
    } else if (!m_veilSnap.exitIp.empty()) {
        std::wstring ipLine = L"IP: " + m_veilSnap.exitIp;
        if (!m_veilSnap.exitCountry.empty()) {
            ipLine += L"  •  " + m_veilSnap.exitCountry;
            if (!m_veilSnap.exitCity.empty()) ipLine += L", " + m_veilSnap.exitCity;
        }
        if (m_veilSnap.viaVpn) ipLine += L"  [VPN]";
        DrawTextAligned(ipLine.c_str(), m_fmtSmall.Get(), { infoL, heroT + 49.0f, infoR, heroT + 68.0f },
                        m_veilSnap.viaVpn ? WithAlpha(greenCol, 0.90f * alpha) : SecondaryText(0.76f * alpha));
    } else {
        DrawTextAligned(LText(L"Click the power button on the left to connect", L"Нажмите кнопку слева для подключения VPN"), m_fmtSmall.Get(), { infoL, heroT + 49.0f, infoR, heroT + 68.0f }, SecondaryText(0.66f * alpha));
    }

    // Right 2x2 Action Buttons
    auto drawHeroBtn = [&](const D2D1_RECT_F& r, const wchar_t* lbl, bool accent, const D2D1_COLOR_F& ac) {
        bool hov = isHover(r);
        drawCard(r, 9.0f, ac, accent ? 0.24f : 0.0f, hov);
        DrawTextAligned(lbl, m_fmtSmall.Get(), r, accent ? WithAlpha(ac, alpha) : PrimaryText(0.92f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    };
    drawHeroBtn({ innerR - 190.0f, heroT + 9.0f,  innerR - 102.0f, heroT + 34.0f },
                m_veilSnap.pingBusy ? LText(L"✕ Stop", L"✕ Стоп") : LText(L"⚡ Ping", L"⚡ Пинг"), m_veilSnap.pingBusy, amberCol);
    drawHeroBtn({ innerR - 96.0f,  heroT + 9.0f,  innerR - 8.0f,   heroT + 34.0f },
                LText(L"↗ App", L"↗ Окно"), false, m_palette.primary);
    drawHeroBtn({ innerR - 190.0f, heroT + 40.0f, innerR - 102.0f, heroT + 65.0f },
                m_veilSnap.updatingSubs ? LText(L"↻ Sync...", L"↻ Обновл.") : LText(L"↻ Subs", L"↻ Подписки"), m_veilSnap.updatingSubs, m_palette.primary);
    drawHeroBtn({ innerR - 96.0f,  heroT + 40.0f, innerR - 8.0f,   heroT + 65.0f },
                L"🌐 IP", false, m_palette.primary);

    // 2. Compact Mode & Core Horizontal Strip (top + 129 .. top + 165)
    float stripT = topY + 129.0f, stripB = topY + 165.0f;
    auto drawSeg3Box = [&](float x0, float x1, const wchar_t* const labels[3], int activeIdx, const D2D1_COLOR_F& ac) {
        D2D1_RECT_F bgR = { x0, stripT, x1, stripB };
        drawCard(bgR, 11.0f, m_palette.primary, 0.0f, false);
        float sw = (x1 - x0 - 6.0f) / 3.0f;
        for (int i = 0; i < 3; ++i) {
            D2D1_RECT_F sr = { x0 + 3.0f + i * sw + 1.5f, stripT + 3.5f, x0 + 3.0f + (i + 1) * sw - 1.5f, stripB - 3.5f };
            bool act = (i == activeIdx);
            bool hov = isHover(sr);
            if (act || hov) {
                D2D1_ROUNDED_RECT srr = { sr, 8.0f, 8.0f };
                D2D1_COLOR_F sc = act ? WithAlpha(ac, 0.30f * alpha) : SurfaceFill(0.11f, 0.09f, alpha);
                ID2D1SolidColorBrush* sb = GetSolidBrush(sc);
                if (sb) m_rt->FillRoundedRectangle(&srr, sb);
            }
            DrawTextAligned(labels[i], m_fmtSmall.Get(), sr, act ? PrimaryText(0.98f * alpha) : SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    };
    int modeIdx = (m_veilSnap.modeValue == L"proxy") ? 0 : ((m_veilSnap.modeValue == L"tun") ? 1 : 2);
    static constexpr const wchar_t* kModeLbls[3] = { L"Proxy", L"TUN", L"Mixed" };
    drawSeg3Box(innerL, innerL + 198.0f, kModeLbls, modeIdx, greenCol);

    int coreIdx = (m_veilSnap.coreEngine == L"Xray") ? 1 : ((m_veilSnap.coreEngine == L"SingBox") ? 2 : 0);
    static constexpr const wchar_t* kCoreLbls[3] = { L"Auto", L"Xray", L"Sing-Box" };
    drawSeg3Box(innerL + 206.0f, innerL + 402.0f, kCoreLbls, coreIdx, m_palette.primary);

    D2D1_RECT_F spR = { innerL + 410.0f, stripT, innerR, stripB };
    drawCard(spR, 11.0f, greenCol, m_veilSnap.systemProxy ? 0.14f : 0.0f, isHover(spR));
    DrawTextAligned(LText(L"Sys Proxy", L"Сист. прокси"), m_fmtSmall.Get(), { spR.left + 11.0f, spR.top, spR.right - 48.0f, spR.bottom }, PrimaryText(0.92f * alpha));
    DrawToggleSwitch(spR.right - 26.0f, (spR.top + spR.bottom) * 0.5f, m_veilSnap.systemProxy, alpha);

    // 3. Full-Width Compact Server List Card (top + 173 .. bottom - 14)
    float bodyT = topY + 173.0f, bodyB = bottomY - 14.0f;
    D2D1_RECT_F srvCard = { innerL, bodyT, innerR, bodyB };
    drawCard(srvCard, 16.0f, m_palette.primary, 0.0f, false);

    // Toolbar: Search Input + Filter Pills + Ping All
    float fT = bodyT + 8.0f, fB = bodyT + 34.0f;
    float fx0 = innerL + 8.0f;
    auto filtered = GetFilteredVeilServers();
    int totalSrv = static_cast<int>(m_veilSnap.servers.size());
    int favCnt = 0;
    for (const auto& s : m_veilSnap.servers) if (s.isFavorite) ++favCnt;

    // Search Input Box (fx0 .. fx0 + 186)
    D2D1_RECT_F searchR = { fx0, fT, fx0 + 186.0f, fB };
    {
        D2D1_ROUNDED_RECT srr = { searchR, 9.0f, 9.0f };
        D2D1_COLOR_F sbg = SurfaceFill(m_veilSearchFocused ? 0.14f : 0.085f, m_veilSearchFocused ? 0.12f : 0.07f, alpha);
        ID2D1SolidColorBrush* sb = GetSolidBrush(sbg);
        if (sb) m_rt->FillRoundedRectangle(&srr, sb);
        D2D1_COLOR_F srim = m_veilSearchFocused ? WithAlpha(m_palette.primary, 0.78f * alpha) : SurfaceFill(0.16f, 0.14f, alpha);
        ID2D1SolidColorBrush* srb = GetSolidBrush(srim);
        if (srb) m_rt->DrawRoundedRectangle(&srr, srb, m_veilSearchFocused ? 1.4f : 1.0f);

        bool caret = m_veilSearchFocused && (fmodf(m_elapsedTime, 1.0f) < 0.55f);
        if (m_veilSearchQuery.empty()) {
            DrawTextAligned(caret ? L"🔍 |" : LText(L"🔍 Search...", L"🔍 Поиск..."), m_fmtSmall.Get(),
                            { searchR.left + 8.0f, searchR.top, searchR.right - 6.0f, searchR.bottom },
                            SecondaryText(0.68f * alpha));
        } else {
            std::wstring shown = L"🔍 " + m_veilSearchQuery + (caret ? L"|" : L"");
            DrawTextAligned(shown.c_str(), m_fmtSmall.Get(),
                            { searchR.left + 8.0f, searchR.top, searchR.right - 22.0f, searchR.bottom },
                            PrimaryText(0.96f * alpha));
            D2D1_RECT_F clrR = { searchR.right - 22.0f, searchR.top, searchR.right - 2.0f, searchR.bottom };
            DrawTextAligned(L"✕", m_fmtSmall.Get(), clrR,
                            isHover(clrR) ? PrimaryText(0.96f * alpha) : SecondaryText(0.74f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    }

    wchar_t allLbl[28], favLbl[24];
    swprintf_s(allLbl, LText(L"All (%d)", L"Все (%d)"), totalSrv);
    swprintf_s(favLbl, L"★ (%d)", favCnt);

    D2D1_RECT_F fAllR  = { fx0 + 191.0f, fT, fx0 + 257.0f, fB };
    D2D1_RECT_F fFavR  = { fx0 + 262.0f, fT, fx0 + 312.0f, fB };
    D2D1_RECT_F fSubR  = { fx0 + 317.0f, fT, fx0 + 447.0f, fB };
    D2D1_RECT_F fSortR = { fx0 + 452.0f, fT, fx0 + 518.0f, fB };
    D2D1_RECT_F fPngR  = { fx0 + 523.0f, fT, innerR - 8.0f, fB };

    drawCard(fAllR, 9.0f, m_palette.primary, !m_veilFavOnly ? 0.24f : 0.0f, isHover(fAllR));
    DrawTextAligned(allLbl, m_fmtSmall.Get(), fAllR, !m_veilFavOnly ? PrimaryText(0.98f * alpha) : SecondaryText(0.82f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

    drawCard(fFavR, 9.0f, amberCol, m_veilFavOnly ? 0.24f : 0.0f, isHover(fFavR));
    DrawTextAligned(favLbl, m_fmtSmall.Get(), fFavR, m_veilFavOnly ? WithAlpha(amberCol, alpha) : SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

    std::wstring subLbl = LText(L"📂 All subs ▾", L"📂 Все подписки ▾");
    if (m_veilSubFilterIdx >= 0 && m_veilSubFilterIdx < static_cast<int>(m_veilSnap.subscriptions.size())) {
        subLbl = L"📂 " + m_veilSnap.subscriptions[m_veilSubFilterIdx].title + L" ▾";
    }
    drawCard(fSubR, 9.0f, m_palette.primary, (m_veilSubFilterIdx >= 0) ? 0.20f : 0.0f, isHover(fSubR));
    DrawTextAligned(subLbl.c_str(), m_fmtSmall.Get(), { fSubR.left + 6.0f, fSubR.top, fSubR.right - 6.0f, fSubR.bottom },
                    (m_veilSubFilterIdx >= 0) ? PrimaryText(0.96f * alpha) : SecondaryText(0.86f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

    drawCard(fSortR, 9.0f, m_palette.primary, m_veilSortByPing ? 0.26f : 0.0f, isHover(fSortR));
    DrawTextAligned(m_veilSortByPing ? LText(L"↑ Ping", L"↑ Пинг") : LText(L"↕ Ping", L"↕ Пинг"), m_fmtSmall.Get(), fSortR,
                    m_veilSortByPing ? WithAlpha(m_palette.primary, alpha) : SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

    drawCard(fPngR, 9.0f, m_veilSnap.pingBusy ? amberCol : greenCol, m_veilSnap.pingBusy ? 0.24f : 0.14f, isHover(fPngR));
    DrawTextAligned(m_veilSnap.pingBusy ? LText(L"✕ Stop", L"✕ Стоп") : LText(L"⚡ All", L"⚡ Всех"), m_fmtSmall.Get(), fPngR,
                    m_veilSnap.pingBusy ? WithAlpha(amberCol, alpha) : WithAlpha(greenCol, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

    // Ultra-Compact Single-Line Server Rows (12 visible rows, 26 px tall)
    float listT = bodyT + 40.0f;
    float rowH = 26.0f, rowStride = 29.0f;
    float rowL = innerL + 8.0f, rowR = innerR - 11.0f;

    if (filtered.empty()) {
        const wchar_t* emptyMsg = !m_veilSearchQuery.empty() ? LText(L"No matching servers found", L"По запросу ничего не найдено")
                                : (m_veilFavOnly ? LText(L"No favorite servers", L"Нет избранных серверов") : LText(L"Server list is empty", L"Список серверов пуст"));
        DrawTextAligned(emptyMsg, m_fmtSubtitle.Get(),
                        { rowL, listT + 140.0f, rowR, listT + 170.0f }, SecondaryText(0.72f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    } else {
        int maxScroll = std::max<int>(0, static_cast<int>(filtered.size()) - 12);
        int startIdx = static_cast<int>(ClampF(static_cast<float>(m_veilScrollOffset), 0.0f, static_cast<float>(maxScroll)));
        int drawCnt = std::min<int>(12, static_cast<int>(filtered.size()) - startIdx);

        for (int i = 0; i < drawCnt; ++i) {
            const VeilServerInfo* srv = filtered[startIdx + i];
            float y0 = listT + static_cast<float>(i) * rowStride;
            float y1 = y0 + rowH;
            D2D1_RECT_F rr = { rowL, y0, rowR, y1 };
            bool hov = isHover(rr);
            bool isAct = srv->isActive || (m_veilSnap.connected && m_veilSnap.hasActiveServer && m_veilSnap.activeServer.id == srv->id);
            bool isSel = srv->isSelected || (m_veilSnap.hasSelectedServer && m_veilSnap.selectedServer.id == srv->id);

            D2D1_COLOR_F rowTint = isAct ? greenCol : m_palette.primary;
            float tintA = isAct ? 0.18f : (isSel ? 0.11f : 0.0f);
            drawCard(rr, 8.0f, rowTint, tintA, hov);

            if (isAct) {
                D2D1_ROUNDED_RECT bar = { { rr.left + 2.0f, y0 + 5.0f, rr.left + 4.6f, y1 - 5.0f }, 1.3f, 1.3f };
                D2D1_COLOR_F bc = WithAlpha(greenCol, alpha);
                ID2D1SolidColorBrush* bb = GetSolidBrush(bc);
                if (bb) m_rt->FillRoundedRectangle(&bar, bb);
            }

            // Compact Circular Vector Flag (18 x 18 px)
            DrawCountryFlag({ rr.left + 8.0f, y0 + 4.0f, rr.left + 26.0f, y0 + 22.0f }, srv->countryCode, alpha);

            // Server Name
            DrawTextAligned(srv->displayName.c_str(), (isAct || isSel) ? m_fmtSmall.Get() : m_fmtSubtitle.Get(),
                            { rr.left + 33.0f, y0, rr.right - 270.0f, y1 }, PrimaryText(0.96f * alpha));

            // Compact Right-Aligned Meta: post-ping Exit IP + City (or Location/Sub + Protocol before ping)
            std::wstring metaText;
            bool hasPostPingIp = !srv->exitIp.empty();
            if (hasPostPingIp) {
                metaText = srv->exitIp;
                if (!srv->location.empty()) {
                    size_t comma = srv->location.find(L',');
                    std::wstring city = (comma != std::wstring::npos && comma + 1 < srv->location.size())
                        ? srv->location.substr(comma + 1) : srv->location;
                    while (!city.empty() && city.front() == L' ') city.erase(city.begin());
                    if (!city.empty()) metaText += L" · " + city;
                } else if (!srv->protocol.empty()) {
                    metaText += L" · " + srv->protocol;
                }
            } else {
                metaText = !srv->location.empty() ? srv->location : srv->subscriptionTitle;
                if (!srv->protocol.empty()) {
                    if (!metaText.empty()) metaText += L" · ";
                    metaText += srv->protocol;
                }
            }
            DrawTextAligned(metaText.c_str(), m_fmtSmall.Get(),
                            { rr.right - 266.0f, y0, rr.right - 90.0f, y1 },
                            hasPostPingIp ? SecondaryText(0.84f * alpha) : SecondaryText(0.66f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

            // Compact Ping Pill (clicking ping value or dash pings this individual server!)
            D2D1_RECT_F pR = { rr.right - 84.0f, y0 + 4.0f, rr.right - 28.0f, y1 - 4.0f };
            {
                bool pHov = isHover(pR);
                D2D1_ROUNDED_RECT prr = { pR, 6.5f, 6.5f };
                wchar_t pBuf[20] = L"—";
                D2D1_COLOR_F pCol = SecondaryText(0.76f * alpha);
                D2D1_COLOR_F pBg  = SurfaceFill(pHov ? 0.16f : 0.08f, pHov ? 0.14f : 0.07f, alpha);
                if (srv->pingPending) {
                    wcscpy_s(pBuf, L"...");
                    pCol = MakeColor(0.32f, 0.76f, 1.00f, alpha);
                    pBg  = MakeColor(0.24f, 0.68f, 1.00f, 0.18f * alpha);
                } else if (srv->pingFailed) {
                    wcscpy_s(pBuf, pHov ? L"⚡ ✕" : L"✕");
                    pCol = WithAlpha(redCol, alpha);
                    pBg  = WithAlpha(redCol, (pHov ? 0.24f : 0.16f) * alpha);
                } else if (srv->pingMs >= 0) {
                    swprintf_s(pBuf, LText(L"%d ms", L"%d мс"), srv->pingMs);
                    float bgA = pHov ? 0.26f : 0.16f;
                    if (srv->pingMs < 110) { pCol = WithAlpha(greenCol, alpha); pBg = WithAlpha(greenCol, bgA * alpha); }
                    else if (srv->pingMs < 230) { pCol = WithAlpha(amberCol, alpha); pBg = WithAlpha(amberCol, bgA * alpha); }
                    else { pCol = WithAlpha(redCol, alpha); pBg = WithAlpha(redCol, bgA * alpha); }
                } else if (pHov) {
                    wcscpy_s(pBuf, LText(L"⚡ ping", L"⚡ пинг"));
                    pCol = WithAlpha(m_palette.primary, alpha);
                    pBg  = WithAlpha(m_palette.primary, 0.20f * alpha);
                }
                ID2D1SolidColorBrush* pb = GetSolidBrush(pBg);
                if (pb) m_rt->FillRoundedRectangle(&prr, pb);
                if (pHov) {
                    D2D1_COLOR_F pRim = WithAlpha(pCol, 0.55f * alpha);
                    ID2D1SolidColorBrush* prb = GetSolidBrush(pRim);
                    if (prb) m_rt->DrawRoundedRectangle(&prr, prb, 1.0f);
                }
                DrawTextAligned(pBuf, m_fmtSmall.Get(), pR, pCol, DWRITE_TEXT_ALIGNMENT_CENTER);
            }

            // Favorite Star
            D2D1_RECT_F stR = { rr.right - 25.0f, y0 + 1.0f, rr.right - 3.0f, y1 - 1.0f };
            DrawTextAligned(srv->isFavorite ? L"★" : L"☆", m_fmtSmall.Get(), stR,
                            srv->isFavorite ? WithAlpha(amberCol, alpha) : SecondaryText(isHover(stR) ? 0.90f * alpha : 0.48f * alpha),
                            DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Scrollbar thumb when list exceeds 12 items
        if (filtered.size() > 12) {
            float trackT = listT + 2.0f, trackB = bodyB - 8.0f;
            float trackH = trackB - trackT;
            float thumbH = std::max<float>(26.0f, trackH * (12.0f / static_cast<float>(filtered.size())));
            float frac = (maxScroll > 0) ? (static_cast<float>(startIdx) / static_cast<float>(maxScroll)) : 0.0f;
            float thumbY = trackT + frac * (trackH - thumbH);
            D2D1_ROUNDED_RECT th = { { innerR - 6.5f, thumbY, innerR - 3.0f, thumbY + thumbH }, 1.8f, 1.8f };
            D2D1_COLOR_F tc = SurfaceFill(0.28f, 0.24f, alpha);
            ID2D1SolidColorBrush* tb = GetSolidBrush(tc);
            if (tb) m_rt->FillRoundedRectangle(&th, tb);
        }
    }
}

void DynamicIslandApp::DrawTabSettings(const D2D1_RECT_F& pillRect, float alpha) {
    float padX = 18.0f;
    float innerL = pillRect.left + padX;
    float innerR = pillRect.right - padX;
    float innerW = innerR - innerL;

    auto isHover = [&](const D2D1_RECT_F& r) -> bool {
        return m_isHovered && m_rawMouseDipX >= r.left && m_rawMouseDipX <= r.right &&
               m_rawMouseDipY >= r.top && m_rawMouseDipY <= r.bottom;
    };

    auto drawCardBg = [&](const D2D1_RECT_F& r, float radius, bool active, const D2D1_COLOR_F& accent, bool hovered) {
        D2D1_ROUNDED_RECT rr = { r, radius, radius };
        D2D1_COLOR_F fill = active
            ? WithAlpha(accent, (hovered ? 0.21f : 0.16f) * alpha)
            : SurfaceFill(hovered ? 0.105f : 0.072f, hovered ? 0.095f : 0.062f, alpha);
        ID2D1SolidColorBrush* fb = GetSolidBrush(fill);
        if (fb) m_rt->FillRoundedRectangle(&rr, fb);

        D2D1_COLOR_F rim = active
            ? WithAlpha(accent, (hovered ? 0.50f : 0.34f) * alpha)
            : SurfaceFill(hovered ? 0.18f : 0.10f, hovered ? 0.16f : 0.09f, alpha);
        ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
        if (rb) {
            D2D1_ROUNDED_RECT rIn = { { r.left + 0.5f, r.top + 0.5f, r.right - 0.5f, r.bottom - 0.5f }, radius - 0.5f, radius - 0.5f };
            m_rt->DrawRoundedRectangle(&rIn, rb, 1.0f, nullptr);
        }
    };

    // ========================================================================
    // Sub-page Switcher Bar: [⚙ Основные] | [🎨 Вид и экран] (top + 46 .. top + 72)
    // ========================================================================
    {
        D2D1_RECT_F subBg = { innerL, pillRect.top + 46.0f, innerR, pillRect.top + 72.0f };
        D2D1_ROUNDED_RECT srr = { subBg, 10.0f, 10.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.09f, 0.08f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&srr, b);

        float halfW = (subBg.right - subBg.left) * 0.5f;
        const wchar_t* pageLbls[2] = { LText(L"⚙ General", L"⚙ Основные"), LText(L"🎨 Display & UI", L"🎨 Вид и экран") };
        for (int p = 0; p < 2; ++p) {
            D2D1_RECT_F pr = { subBg.left + p * halfW + 2.5f, subBg.top + 2.5f, subBg.left + (p + 1) * halfW - 2.5f, subBg.bottom - 2.5f };
            bool act = (m_settingsPage == p);
            bool hov = isHover(pr);
            if (act || hov) {
                D2D1_ROUNDED_RECT prr = { pr, 8.0f, 8.0f };
                D2D1_COLOR_F pbg = act ? WithAlpha(m_palette.primary, 0.30f * alpha) : SurfaceFill(0.10f, 0.08f, alpha);
                ID2D1SolidColorBrush* pb = GetSolidBrush(pbg);
                if (pb) m_rt->FillRoundedRectangle(&prr, pb);
            }
            DrawTextAligned(pageLbls[p], m_fmtSmall.Get(), pr,
                            act ? PrimaryText(0.98f * alpha) : SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }
    }

    if (m_settingsPage == 1) {
        // ====================================================================
        // Settings Page 1: Вид и экран (Monitor, Position, Fullscreen, Accent, Opacity/Scale, Tabs)
        // ====================================================================
        // Row 1: Monitor & Position Card (top + 80 .. top + 154)
        float r1T = pillRect.top + 80.0f, r1B = pillRect.top + 154.0f;
        D2D1_RECT_F monCard = { innerL, r1T, innerR, r1B };
        drawCardBg(monCard, 14.0f, false, m_palette.primary, isHover(monCard));
        DrawTextAligned(LText(L"Monitor & Position", L"Монитор и позиция"), m_fmtSmall.Get(), { innerL + 12.0f, r1T + 6.0f, innerR - 162.0f, r1T + 26.0f }, SecondaryText(0.86f * alpha));

        int monCnt = 1;
        GetTargetMonitor(&monCnt);
        int curMon = (m_prefs.monitorIdx >= 0 && m_prefs.monitorIdx < monCnt) ? m_prefs.monitorIdx : 0;
        D2D1_RECT_F monBtn = { innerR - 154.0f, r1T + 6.0f, innerR - 8.0f, r1T + 28.0f };
        {
            bool hov = isHover(monBtn);
            D2D1_ROUNDED_RECT mrr = { monBtn, 9.0f, 9.0f };
            D2D1_COLOR_F mbg = WithAlpha(m_palette.primary, (hov ? 0.32f : 0.20f) * alpha);
            ID2D1SolidColorBrush* mb = GetSolidBrush(mbg);
            if (mb) m_rt->FillRoundedRectangle(&mrr, mb);
            wchar_t mLbl[32];
            if (monCnt > 1) swprintf_s(mLbl, LText(L"🖥 Display %d/%d ↻", L"🖥 Монитор %d/%d ↻"), curMon + 1, monCnt);
            else wcscpy_s(mLbl, LText(L"🖥 Display 1 (Main)", L"🖥 Монитор 1 (осн.)"));
            DrawTextAligned(mLbl, m_fmtSmall.Get(), monBtn, PrimaryText(0.95f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        float midX = (innerL + innerR) * 0.5f;
        auto drawMiniStepper = [&](float l, float r, float y0, const wchar_t* lbl, const wchar_t* valStr, const D2D1_COLOR_F& col) {
            DrawTextAligned(lbl, m_fmtSmall.Get(), { l + 10.0f, y0, r - 98.0f, y0 + 26.0f }, PrimaryText(0.90f * alpha));
            D2D1_RECT_F sr = { r - 96.0f, y0 + 2.0f, r - 8.0f, y0 + 24.0f };
            D2D1_ROUNDED_RECT srr = { sr, 9.0f, 9.0f };
            D2D1_COLOR_F sbg = SurfaceFill(0.11f, 0.09f, alpha);
            ID2D1SolidColorBrush* sb = GetSolidBrush(sbg);
            if (sb) m_rt->FillRoundedRectangle(&srr, sb);
            DrawTextAligned(L"−", m_fmtHud.Get(), { sr.left, sr.top, sr.left + 24.0f, sr.bottom }, PrimaryText(0.88f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawTextAligned(valStr, m_fmtSmall.Get(), { sr.left + 22.0f, sr.top, sr.right - 22.0f, sr.bottom }, WithAlpha(col, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawTextAligned(L"+", m_fmtHud.Get(), { sr.right - 24.0f, sr.top, sr.right, sr.bottom }, PrimaryText(0.88f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        };
        wchar_t oxBuf[16], tmBuf[16];
        swprintf_s(oxBuf, L"%+dpx", m_prefs.offsetXOverride);
        swprintf_s(tmBuf, L"%dpx", GetEffectiveTopMargin());
        drawMiniStepper(innerL, midX, r1T + 38.0f, LText(L"Offset X", L"Смещение X"), oxBuf, m_palette.primary);
        drawMiniStepper(midX, innerR, r1T + 38.0f, LText(L"Margin", L"Отступ"), tmBuf, MakeColor(0.24f, 0.86f, 0.62f));

        // Row 2: Fullscreen Auto-Hide & Global Hotkey Alt+Space (top + 162 .. top + 220)
        float r2T = pillRect.top + 162.0f, r2B = pillRect.top + 220.0f;
        float cGap = 8.0f;
        float halfCardW = (innerW - cGap) * 0.5f;
        D2D1_RECT_F fsTile = { innerL, r2T, innerL + halfCardW, r2B };
        D2D1_RECT_F hkTile = { innerL + halfCardW + cGap, r2T, innerR, r2B };
        drawCardBg(fsTile, 14.0f, m_prefs.hideInFullscreen, MakeColor(0.96f, 0.56f, 0.22f), isHover(fsTile));
        DrawTextAligned(LText(L"Hide in Fullscreen", L"Скрывать в играх / видео"), m_fmtHud.Get(), { fsTile.left + 12.0f, r2T + 9.0f, fsTile.right - 12.0f, r2T + 29.0f }, PrimaryText(0.96f * alpha));
        DrawTextAligned(m_prefs.hideInFullscreen ? LText(L"Auto-hide in fullscreen ✓", L"Автоскрытие в полноэкранном ✓") : LText(L"Stay visible in fullscreen", L"Всегда поверх игр и видео"), m_fmtSmall.Get(), { fsTile.left + 12.0f, r2T + 30.0f, fsTile.right - 12.0f, r2B - 8.0f },
                        m_prefs.hideInFullscreen ? MakeColor(1.0f, 0.72f, 0.34f, alpha) : SecondaryText(0.76f * alpha));

        drawCardBg(hkTile, 14.0f, m_prefs.enableGlobalHotkey, MakeColor(0.26f, 0.74f, 1.0f), isHover(hkTile));
        DrawTextAligned(LText(L"Hotkey Alt + Space", L"Клавиша Alt + Space"), m_fmtHud.Get(), { hkTile.left + 12.0f, r2T + 9.0f, hkTile.right - 12.0f, r2T + 29.0f }, PrimaryText(0.96f * alpha));
        DrawTextAligned(m_prefs.enableGlobalHotkey ? LText(L"Toggle island visibility ✓", L"Открыть / свернуть остров ✓") : LText(L"Off", L"Отключено"), m_fmtSmall.Get(), { hkTile.left + 12.0f, r2T + 30.0f, hkTile.right - 12.0f, r2B - 8.0f },
                        m_prefs.enableGlobalHotkey ? MakeColor(0.36f, 0.80f, 1.0f, alpha) : SecondaryText(0.76f * alpha));

        // Row 3: Accent Color 5-Segment Selector (top + 228 .. top + 286)
        float r3T = pillRect.top + 228.0f, r3B = pillRect.top + 286.0f;
        D2D1_RECT_F accCard = { innerL, r3T, innerR, r3B };
        drawCardBg(accCard, 14.0f, false, m_palette.primary, isHover(accCard));
        DrawTextAligned(LText(L"Accent Color", L"Акцентный цвет"), m_fmtSmall.Get(), { accCard.left + 12.0f, r3T + 5.0f, accCard.right - 12.0f, r3T + 19.0f }, SecondaryText(0.84f * alpha));

        static constexpr const wchar_t* kAccNames[5] = { L"Aurora", L"Emerald", L"Amber", L"Rose", L"Mono" };
        D2D1_COLOR_F kAccDots[5] = {
            MakeColor(0.46f, 0.52f, 1.00f), MakeColor(0.18f, 0.88f, 0.62f),
            MakeColor(1.00f, 0.72f, 0.22f), MakeColor(0.96f, 0.34f, 0.56f), MakeColor(0.82f, 0.84f, 0.88f)
        };
        int curAcc = static_cast<int>(GetEffectiveAccentTheme());
        D2D1_RECT_F aSeg = { accCard.left + 8.0f, r3T + 23.0f, accCard.right - 8.0f, r3B - 7.0f };
        float aW = (aSeg.right - aSeg.left) / 5.0f;
        for (int i = 0; i < 5; ++i) {
            D2D1_RECT_F sr = { aSeg.left + i * aW + 2.0f, aSeg.top, aSeg.left + (i + 1) * aW - 2.0f, aSeg.bottom };
            bool act = (curAcc == i);
            bool hov = isHover(sr);
            D2D1_ROUNDED_RECT srr = { sr, 8.5f, 8.5f };
            D2D1_COLOR_F sbg = act ? WithAlpha(kAccDots[i], 0.30f * alpha) : SurfaceFill(hov ? 0.14f : 0.08f, hov ? 0.12f : 0.07f, alpha);
            ID2D1SolidColorBrush* sb = GetSolidBrush(sbg);
            if (sb) m_rt->FillRoundedRectangle(&srr, sb);
            D2D1_COLOR_F dc = WithAlpha(kAccDots[i], alpha);
            ID2D1SolidColorBrush* db = GetSolidBrush(dc);
            if (db) { D2D1_ELLIPSE el = { { sr.left + 13.0f, (sr.top + sr.bottom) * 0.5f }, 4.2f, 4.2f }; m_rt->FillEllipse(&el, db); }
            DrawTextAligned(kAccNames[i], m_fmtSmall.Get(), { sr.left + 20.0f, sr.top, sr.right - 4.0f, sr.bottom },
                            act ? PrimaryText(0.98f * alpha) : SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Row 4: Glass Opacity & UI Scale Cards (top + 294 .. top + 356)
        float r4T = pillRect.top + 294.0f, r4B = pillRect.top + 356.0f;
        D2D1_RECT_F opCard = { innerL, r4T, innerL + halfCardW, r4B };
        D2D1_RECT_F scCard = { innerL + halfCardW + cGap, r4T, innerR, r4B };
        auto drawBigStepperCard = [&](const D2D1_RECT_F& cr, const wchar_t* title, int valPct, const D2D1_COLOR_F& col) {
            drawCardBg(cr, 14.0f, false, col, isHover(cr));
            DrawTextAligned(title, m_fmtSmall.Get(), { cr.left + 12.0f, cr.top + 6.0f, cr.right - 12.0f, cr.top + 20.0f }, SecondaryText(0.84f * alpha));
            D2D1_RECT_F sr = { cr.left + 10.0f, cr.top + 25.0f, cr.right - 10.0f, cr.bottom - 9.0f };
            D2D1_ROUNDED_RECT srr = { sr, 9.5f, 9.5f };
            D2D1_COLOR_F sbg = SurfaceFill(0.11f, 0.09f, alpha);
            ID2D1SolidColorBrush* sb = GetSolidBrush(sbg);
            if (sb) m_rt->FillRoundedRectangle(&srr, sb);
            wchar_t vBuf[16]; swprintf_s(vBuf, L"%d%%", valPct);
            float third = (sr.right - sr.left) / 3.0f;
            DrawTextAligned(L"−", m_fmtTitle.Get(), { sr.left, sr.top, sr.left + third, sr.bottom }, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawTextAligned(vBuf, m_fmtHud.Get(), { sr.left + third, sr.top, sr.right - third, sr.bottom }, WithAlpha(col, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            DrawTextAligned(L"+", m_fmtTitle.Get(), { sr.right - third, sr.top, sr.right, sr.bottom }, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        };
        drawBigStepperCard(opCard, LText(L"Background Opacity", L"Прозрачность фона"), GetEffectiveGlassOpacity(), m_palette.primary);
        drawBigStepperCard(scCard, LText(L"Island Scale", L"Масштаб острова"),   GetEffectiveScalePercent(), MakeColor(0.20f, 0.86f, 0.58f));

        // Row 5: Visible Tabs 7-Chip Toggle Bar (top + 364 .. top + 424)
        float r5T = pillRect.top + 364.0f, r5B = pillRect.top + 424.0f;
        D2D1_RECT_F tabCard = { innerL, r5T, innerR, r5B };
        drawCardBg(tabCard, 14.0f, false, m_palette.primary, isHover(tabCard));
        DrawTextAligned(LText(L"Visible Tabs", L"Видимые вкладки"), m_fmtSmall.Get(), { tabCard.left + 12.0f, r5T + 6.0f, tabCard.right - 12.0f, r5T + 20.0f }, SecondaryText(0.84f * alpha));

        static constexpr const wchar_t* kVisTabNamesEn[7] = { L"Media", L"Weather", L"System", L"Audio", L"Mon.", L"Shelf", L"Veil" };
        static constexpr const wchar_t* kVisTabNamesRu[7] = { L"Медиа", L"Погода", L"Система", L"Звук", L"Монит.", L"Полка", L"Veil" };
        const wchar_t* const* kVisTabNames = IsRussianUi() ? kVisTabNamesRu : kVisTabNamesEn;
        D2D1_RECT_F tSeg = { tabCard.left + 8.0f, r5T + 24.0f, tabCard.right - 8.0f, r5B - 8.0f };
        float tW = (tSeg.right - tSeg.left) / 7.0f;
        for (int i = 0; i < 7; ++i) {
            D2D1_RECT_F tr = { tSeg.left + i * tW + 1.5f, tSeg.top, tSeg.left + (i + 1) * tW - 1.5f, tSeg.bottom };
            bool on = IsTabVisible(i);
            bool hov = isHover(tr);
            D2D1_ROUNDED_RECT trr = { tr, 8.0f, 8.0f };
            D2D1_COLOR_F tbg = on ? WithAlpha(m_palette.primary, (hov ? 0.34f : 0.24f) * alpha)
                                  : SurfaceFill(hov ? 0.12f : 0.06f, hov ? 0.10f : 0.05f, alpha);
            ID2D1SolidColorBrush* tb = GetSolidBrush(tbg);
            if (tb) m_rt->FillRoundedRectangle(&trr, tb);
            DrawTextAligned(kVisTabNames[i], m_fmtSmall.Get(), tr,
                            on ? PrimaryText(0.96f * alpha) : SecondaryText(0.50f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        }

        // Row 6: Gestures & Hotkeys Cheat-Sheet (top + 432 .. top + 474)
        float r6T = pillRect.top + 432.0f, r6B = pillRect.top + 474.0f;
        D2D1_RECT_F hintCard = { innerL, r6T, innerR, r6B };
        drawCardBg(hintCard, 12.0f, false, m_palette.primary, false);
        DrawTextAligned(LText(L"Gestures: Wheel = Vol • Shift+Wheel = Bright • Ctrl+Wheel = Track", L"Жесты: Колесо — громкость • Shift+колесо — яркость • Ctrl+колесо — трек"),
                        m_fmtSmall.Get(), { hintCard.left + 10.0f, r6T + 4.0f, hintCard.right - 10.0f, r6T + 20.0f }, SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        DrawTextAligned(LText(L"Mid-Click = Play/Pause • Alt+Space = Island • Alt+Shift+S = Shelf", L"СКМ — пауза музыки • Alt+Space — остров • Alt+Shift+S — полка"),
                        m_fmtSmall.Get(), { hintCard.left + 10.0f, r6T + 21.0f, hintCard.right - 10.0f, r6B - 4.0f }, SecondaryText(0.68f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        return;
    }

    // ========================================================================
    // Settings Page 0: Основные (shifted down by +30 px for sub-page bar)
    // ========================================================================
    float yOff = 30.0f;
    // Row 1: 4 Apple Control Center-style Toggle Tiles
    float row1Top = pillRect.top + yOff + 50.0f, row1Bot = pillRect.top + yOff + 114.0f;
    float tileGap = 7.0f;
    float tileW = (innerW - tileGap * 3.0f) / 4.0f;

    struct TileInfo {
        const wchar_t* title;
        const wchar_t* sub;
        bool active;
        D2D1_COLOR_F accent;
    };
    TileInfo tiles[4] = {
        { LText(L"Theme", L"Тема"), m_prefs.lightTheme ? LText(L"Light", L"Светлая") : LText(L"Dark", L"Тёмная"), m_prefs.lightTheme,
          m_prefs.lightTheme ? MakeColor(1.00f, 0.72f, 0.20f) : MakeColor(0.56f, 0.46f, 1.00f) },
        { LText(L"Outside Click", L"Клик снаружи"), m_prefs.closeOnOutsideClick ? LText(L"Collapses", L"Сворачивает") : LText(L"Off", L"Отключено"), m_prefs.closeOnOutsideClick,
          MakeColor(0.20f, 0.84f, 0.56f) },
        { LText(L"Always on Top", L"Поверх окон"), m_prefs.alwaysOnTop ? LText(L"Pinned Top", L"Всегда сверху") : LText(L"Auto-Hide", L"Автоскрытие"), m_prefs.alwaysOnTop,
          MakeColor(0.26f, 0.68f, 1.00f) },
        { LText(L"Start Tab", L"Старт"), m_prefs.defaultToSystemTab ? LText(L"System", L"Система") : LText(L"Last Tab", L"Последняя"), m_prefs.defaultToSystemTab,
          MakeColor(0.96f, 0.54f, 0.26f) }
    };

    for (int i = 0; i < 4; ++i) {
        float x0 = innerL + i * (tileW + tileGap);
        D2D1_RECT_F tr = { x0, row1Top, x0 + tileW, row1Bot };
        bool hov = isHover(tr);
        bool highlight = (i == 0) ? true : tiles[i].active;
        drawCardBg(tr, 14.0f, highlight, tiles[i].accent, hov);

        // Circular icon badge (top-left)
        float icx = x0 + 20.0f, icy = row1Top + 20.0f;
        D2D1_COLOR_F badgeBg = highlight ? WithAlpha(tiles[i].accent, 0.26f * alpha) : SurfaceFill(0.14f, 0.12f, alpha);
        ID2D1SolidColorBrush* bb = GetSolidBrush(badgeBg);
        if (bb) { D2D1_ELLIPSE el = { { icx, icy }, 11.5f, 11.5f }; m_rt->FillEllipse(&el, bb); }

        D2D1_COLOR_F iconCol = highlight ? WithAlpha(tiles[i].accent, alpha) : SecondaryText(0.82f * alpha);
        ID2D1SolidColorBrush* ib = GetSolidBrush(iconCol);
        if (i == 0) {
            if (m_prefs.lightTheme) {
                DrawSunIcon(icx, icy, 0.45f, alpha);
            } else if (ib) {
                // Crisp crescent moon icon
                D2D1_ELLIPSE m1 = { { icx, icy }, 5.6f, 5.6f };
                m_rt->DrawEllipse(&m1, ib, 1.8f, nullptr);
                D2D1_ELLIPSE m2 = { { icx + 2.4f, icy - 1.6f }, 3.4f, 3.4f };
                D2D1_COLOR_F cut = MakeColor(0.08f, 0.08f, 0.14f, 0.85f * alpha);
                ID2D1SolidColorBrush* cb = GetSolidBrush(cut);
                if (cb) m_rt->FillEllipse(&m2, cb);
            }
        } else if (i == 1 && ib) {
            // Outside-click window + pointer glyph
            D2D1_ROUNDED_RECT winR = { { icx - 5.5f, icy - 4.5f, icx + 5.5f, icy + 4.5f }, 2.0f, 2.0f };
            m_rt->DrawRoundedRectangle(&winR, ib, 1.5f, nullptr);
            m_rt->DrawLine({ icx - 2.0f, icy }, { icx + 2.0f, icy }, ib, 1.5f, m_roundStroke.Get());
        } else if (i == 2 && ib) {
            // Stacked layers (Always-on-Top) glyph
            m_rt->DrawLine({ icx - 5.5f, icy - 1.5f }, { icx, icy - 5.0f }, ib, 1.5f, m_roundStroke.Get());
            m_rt->DrawLine({ icx, icy - 5.0f }, { icx + 5.5f, icy - 1.5f }, ib, 1.5f, m_roundStroke.Get());
            m_rt->DrawLine({ icx + 5.5f, icy - 1.5f }, { icx, icy + 2.0f }, ib, 1.5f, m_roundStroke.Get());
            m_rt->DrawLine({ icx, icy + 2.0f }, { icx - 5.5f, icy - 1.5f }, ib, 1.5f, m_roundStroke.Get());
            m_rt->DrawLine({ icx - 4.8f, icy + 2.4f }, { icx, icy + 5.4f }, ib, 1.5f, m_roundStroke.Get());
            m_rt->DrawLine({ icx, icy + 5.4f }, { icx + 4.8f, icy + 2.4f }, ib, 1.5f, m_roundStroke.Get());
        } else if (i == 3 && ib) {
            // Home / Start on System glyph
            m_rt->DrawLine({ icx - 5.2f, icy + 0.5f }, { icx, icy - 4.8f }, ib, 1.5f, m_roundStroke.Get());
            m_rt->DrawLine({ icx, icy - 4.8f }, { icx + 5.2f, icy + 0.5f }, ib, 1.5f, m_roundStroke.Get());
            D2D1_RECT_F hBox = { icx - 3.6f, icy + 0.5f, icx + 3.6f, icy + 5.0f };
            m_rt->DrawRectangle(&hBox, ib, 1.4f);
        }

        // Top-right status dot
        D2D1_COLOR_F dotCol = (i == 0 || tiles[i].active) ? WithAlpha(tiles[i].accent, 0.95f * alpha) : SurfaceFill(0.24f, 0.22f, alpha);
        ID2D1SolidColorBrush* db = GetSolidBrush(dotCol);
        if (db) { D2D1_ELLIPSE d = { { tr.right - 13.0f, row1Top + 14.0f }, 3.2f, 3.2f }; m_rt->FillEllipse(&d, db); }

        // Title & status subtitle
        DrawTextAligned(tiles[i].title, m_fmtHud.Get(), { x0 + 10.0f, row1Top + 33.0f, tr.right - 8.0f, row1Top + 48.0f }, PrimaryText(0.96f * alpha));
        DrawTextAligned(tiles[i].sub, m_fmtSmall.Get(), { x0 + 10.0f, row1Top + 47.0f, tr.right - 8.0f, row1Bot - 4.0f }, SecondaryText(0.82f * alpha));
    }

    // ========================================================================
    // Row 2: Left Card (Scroll Steppers) | Right Card (Weather Provider)
    // ========================================================================
    float row2Top = pillRect.top + yOff + 122.0f, row2Bot = pillRect.top + yOff + 194.0f;
    float cardGap = 8.0f;
    float cardW = (innerW - cardGap) * 0.5f;
    D2D1_RECT_F leftCard  = { innerL, row2Top, innerL + cardW, row2Bot };
    D2D1_RECT_F rightCard = { innerL + cardW + cardGap, row2Top, innerR, row2Bot };

    // Left Card: Volume & Brightness Scroll Steppers
    drawCardBg(leftCard, 14.0f, false, m_palette.primary, isHover(leftCard));
    DrawTextAligned(LText(L"Scroll Step", L"Шаг прокрута"), m_fmtSmall.Get(), { leftCard.left + 10.0f, row2Top + 5.0f, leftCard.right - 46.0f, row2Top + 19.0f }, SecondaryText(0.84f * alpha));
    DrawTextAligned(LText(L"wheel", L"колесо"), m_fmtSmall.Get(), { leftCard.right - 56.0f, row2Top + 5.0f, leftCard.right - 10.0f, row2Top + 19.0f }, SecondaryText(0.56f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

    auto drawStepperRow = [&](float y0, const wchar_t* lbl, int valPct, const D2D1_COLOR_F& col) {
        float y1 = y0 + 20.0f, cy = (y0 + y1) * 0.5f;
        D2D1_COLOR_F dc = WithAlpha(col, alpha);
        ID2D1SolidColorBrush* db = GetSolidBrush(dc);
        if (db) { D2D1_ELLIPSE dot = { { leftCard.left + 14.0f, cy }, 3.0f, 3.0f }; m_rt->FillEllipse(&dot, db); }
        DrawTextAligned(lbl, m_fmtSmall.Get(), { leftCard.left + 22.0f, y0, leftCard.right - 88.0f, y1 }, PrimaryText(0.92f * alpha));

        D2D1_RECT_F sr = { leftCard.right - 84.0f, y0 + 1.0f, leftCard.right - 8.0f, y1 - 1.0f };
        D2D1_ROUNDED_RECT srr = { sr, 9.0f, 9.0f };
        D2D1_COLOR_F sbg = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* sb = GetSolidBrush(sbg);
        if (sb) m_rt->FillRoundedRectangle(&srr, sb);

        D2D1_RECT_F minusR = { sr.left, sr.top, sr.left + 24.0f, sr.bottom };
        D2D1_RECT_F valR   = { sr.left + 22.0f, sr.top, sr.right - 22.0f, sr.bottom };
        D2D1_RECT_F plusR  = { sr.right - 24.0f, sr.top, sr.right, sr.bottom };

        if (isHover(minusR) || isHover(plusR)) {
            D2D1_RECT_F hr = isHover(minusR) ? minusR : plusR;
            D2D1_ROUNDED_RECT hrr = { hr, 8.5f, 8.5f };
            D2D1_COLOR_F hbg = WithAlpha(col, 0.24f * alpha);
            ID2D1SolidColorBrush* hb = GetSolidBrush(hbg);
            if (hb) m_rt->FillRoundedRectangle(&hrr, hb);
        }

        wchar_t vBuf[12]; swprintf_s(vBuf, L"%d%%", valPct);
        DrawTextAligned(L"−", m_fmtHud.Get(), minusR, PrimaryText(0.88f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        DrawTextAligned(vBuf, m_fmtSmall.Get(), valR, WithAlpha(col, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        DrawTextAligned(L"+", m_fmtHud.Get(), plusR, PrimaryText(0.88f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    };
    drawStepperRow(row2Top + 23.0f, LText(L"Volume", L"Громкость"), GetEffectiveVolumeStep(), m_palette.primary);
    drawStepperRow(row2Top + 46.0f, LText(L"Brightness", L"Яркость"),   GetEffectiveBrightnessStep(), MakeColor(1.00f, 0.76f, 0.22f));

    // Right Card: Weather Provider Segmented Control
    WeatherProvider wp = GetEffectiveWeatherProvider();
    int wpIdx = static_cast<int>(wp);
    bool yandexMissingKey = (wp == WeatherProvider::Yandex && m_cfg.yandexWeatherApiKey.empty());
    drawCardBg(rightCard, 14.0f, false, m_palette.primary, isHover(rightCard));
    DrawTextAligned(LText(L"Weather", L"Погода"), m_fmtSmall.Get(), { rightCard.left + 10.0f, row2Top + 5.0f, rightCard.left + 76.0f, row2Top + 19.0f }, SecondaryText(0.84f * alpha));

    const wchar_t* stTxt = yandexMissingKey ? LText(L"Key needed", L"Нужен ключ") : (wp == WeatherProvider::Yandex ? LText(L"Key active", L"Ключ активен") : LText(L"No key", L"Без ключа"));
    D2D1_COLOR_F stCol = yandexMissingKey ? MakeColor(1.00f, 0.64f, 0.22f, alpha) : MakeColor(0.22f, 0.86f, 0.56f, alpha);
    DrawTextAligned(stTxt, m_fmtSmall.Get(), { rightCard.left + 72.0f, row2Top + 5.0f, rightCard.right - 10.0f, row2Top + 19.0f }, stCol, DWRITE_TEXT_ALIGNMENT_TRAILING);

    D2D1_RECT_F wSegBg = { rightCard.left + 8.0f, row2Top + 25.0f, rightCard.right - 8.0f, row2Top + 51.0f };
    {
        D2D1_ROUNDED_RECT rr = { wSegBg, 9.5f, 9.5f };
        D2D1_COLOR_F bg = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
    }
    const wchar_t* wpLabels[3] = { L"Open-M", LText(L"Yandex", L"Яндекс"), L"wttr" };
    float wSegW = (wSegBg.right - wSegBg.left) / 3.0f;
    for (int i = 0; i < 3; ++i) {
        D2D1_RECT_F sr = { wSegBg.left + i * wSegW + 2.0f, wSegBg.top + 2.0f, wSegBg.left + (i + 1) * wSegW - 2.0f, wSegBg.bottom - 2.0f };
        bool act = (i == wpIdx);
        bool hov = isHover(sr);
        if (act || hov) {
            D2D1_ROUNDED_RECT srr = { sr, 7.5f, 7.5f };
            D2D1_COLOR_F bg = act ? WithAlpha(m_palette.primary, 0.30f * alpha) : SurfaceFill(0.10f, 0.08f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&srr, b);
        }
        DrawTextAligned(wpLabels[i], m_fmtSmall.Get(), sr,
                        act ? PrimaryText(0.98f * alpha) : SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }
    const wchar_t* wpHint = yandexMissingKey ? LText(L"Add API key in Windhawk", L"Вставьте API-ключ в Windhawk")
        : (wp == WeatherProvider::Yandex ? LText(L"Yandex Weather (v3 / v2)", L"Яндекс Погода (v3 / v2)")
        : (wp == WeatherProvider::Wttr ? LText(L"wttr.in • fallback provider", L"wttr.in • резервный источник") : LText(L"Open-Meteo • forecast + AQI", L"Open-Meteo • точный прогноз")));
    DrawTextAligned(wpHint, m_fmtSmall.Get(), { rightCard.left + 8.0f, row2Top + 54.0f, rightCard.right - 8.0f, row2Bot - 3.0f }, SecondaryText(0.70f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);

    // ========================================================================
    // Row 3: Spring Physics 4-Segment Selector Card
    // ========================================================================
    float row3Top = pillRect.top + yOff + 202.0f, row3Bot = pillRect.top + yOff + 264.0f;
    D2D1_RECT_F physCard = { innerL, row3Top, innerR, row3Bot };
    drawCardBg(physCard, 14.0f, false, m_palette.primary, isHover(physCard));

    int pIdx = static_cast<int>(GetEffectivePreset());
    if (pIdx < 0 || pIdx > 3) pIdx = 0;
    const wchar_t* presetNames[4] = { L"Smooth", L"Snappy", L"Bouncy", L"Silky" };
    const wchar_t* presetDesc[4]  = { LText(L"Balanced iOS spring", L"Сбалансированный iOS"), LText(L"Fast & crisp response", L"Быстрый и чёткий"), LText(L"Playful elastic overshoot", L"Упругий с отскоком"), LText(L"Soft cinematic glide", L"Мягкий кинематографичный") };

    DrawTextAligned(LText(L"Spring Physics", L"Физика пружин"), m_fmtSmall.Get(), { physCard.left + 12.0f, row3Top + 6.0f, physCard.left + 140.0f, row3Top + 20.0f }, SecondaryText(0.84f * alpha));
    DrawTextAligned(presetDesc[pIdx], m_fmtSmall.Get(), { physCard.left + 140.0f, row3Top + 6.0f, physCard.right - 12.0f, row3Top + 20.0f }, WithAlpha(m_palette.primary, 0.92f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

    D2D1_RECT_F pSegBg = { physCard.left + 8.0f, row3Top + 25.0f, physCard.right - 8.0f, row3Bot - 8.0f };
    {
        D2D1_ROUNDED_RECT rr = { pSegBg, 10.0f, 10.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
    }
    float pSegW = (pSegBg.right - pSegBg.left) / 4.0f;
    for (int i = 0; i < 4; ++i) {
        D2D1_RECT_F sr = { pSegBg.left + i * pSegW + 2.5f, pSegBg.top + 2.5f, pSegBg.left + (i + 1) * pSegW - 2.5f, pSegBg.bottom - 2.5f };
        bool act = (i == pIdx);
        bool hov = isHover(sr);
        if (act || hov) {
            D2D1_ROUNDED_RECT srr = { sr, 8.0f, 8.0f };
            D2D1_COLOR_F bg = act ? WithAlpha(m_palette.primary, 0.30f * alpha) : SurfaceFill(0.10f, 0.08f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&srr, b);
        }
        DrawTextAligned(presetNames[i], m_fmtSmall.Get(), sr,
                        act ? PrimaryText(0.98f * alpha) : SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    // ========================================================================
    // Row 4: Tab Switch Animation 4-Segment Selector Card
    // ========================================================================
    float row4Top = pillRect.top + yOff + 272.0f, row4Bot = pillRect.top + yOff + 334.0f;
    D2D1_RECT_F animCard = { innerL, row4Top, innerR, row4Bot };
    drawCardBg(animCard, 14.0f, false, m_palette.primary, isHover(animCard));

    int aIdx = m_prefs.tabAnimStyle;
    if (aIdx < 0 || aIdx > 3) aIdx = 0;
    const wchar_t* animNames[4] = { LText(L"Carousel", L"Карусель"), LText(L"Zoom", L"Масштаб"), LText(L"Fade", L"Плавный"), LText(L"None", L"Нет") };
    const wchar_t* animDesc[4]  = { LText(L"Horizontal slide carousel", L"Выезд вкладок по кругу"), LText(L"Depth scale zoom", L"Глубина и зум"), LText(L"Smooth crossfade", L"Мягкое перетекание"), LText(L"Instant switch", L"Мгновенно") };

    DrawTextAligned(LText(L"Tab Transition", L"Анимация вкладок"), m_fmtSmall.Get(), { animCard.left + 12.0f, row4Top + 6.0f, animCard.left + 150.0f, row4Top + 20.0f }, SecondaryText(0.84f * alpha));
    DrawTextAligned(animDesc[aIdx], m_fmtSmall.Get(), { animCard.left + 150.0f, row4Top + 6.0f, animCard.right - 12.0f, row4Top + 20.0f }, WithAlpha(m_palette.primary, 0.92f * alpha), DWRITE_TEXT_ALIGNMENT_TRAILING);

    D2D1_RECT_F aSegBg = { animCard.left + 8.0f, row4Top + 25.0f, animCard.right - 8.0f, row4Bot - 8.0f };
    {
        D2D1_ROUNDED_RECT rr = { aSegBg, 10.0f, 10.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
    }
    float aSegW = (aSegBg.right - aSegBg.left) / 4.0f;
    for (int i = 0; i < 4; ++i) {
        D2D1_RECT_F sr = { aSegBg.left + i * aSegW + 2.5f, aSegBg.top + 2.5f, aSegBg.left + (i + 1) * aSegW - 2.5f, aSegBg.bottom - 2.5f };
        bool act = (i == aIdx);
        bool hov = isHover(sr);
        if (act || hov) {
            D2D1_ROUNDED_RECT srr = { sr, 8.0f, 8.0f };
            D2D1_COLOR_F bg = act ? WithAlpha(m_palette.primary, 0.30f * alpha) : SurfaceFill(0.10f, 0.08f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&srr, b);
        }
        DrawTextAligned(animNames[i], m_fmtSmall.Get(), sr,
                        act ? PrimaryText(0.98f * alpha) : SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    // ========================================================================
    // Row 5: Collapsed Idle Pill 1..6 Slot Configurator (stepper + dropdowns)
    // ========================================================================
    int slotCnt = static_cast<int>(ClampF(static_cast<float>(m_prefs.idleSlotCount), 1.0f, 6.0f));
    float row5ExtraH = (slotCnt > 3) ? 32.0f : 0.0f;
    float row5Top = pillRect.top + yOff + 342.0f, row5Bot = pillRect.top + yOff + 404.0f + row5ExtraH;
    D2D1_RECT_F idleCard = { innerL, row5Top, innerR, row5Bot };
    drawCardBg(idleCard, 14.0f, false, m_palette.primary, isHover(idleCard));

    DrawTextAligned(LText(L"Collapsed Pill", L"Свёрнутый остров"), m_fmtSmall.Get(), { idleCard.left + 12.0f, row5Top + 5.0f, idleCard.right - 100.0f, row5Top + 21.0f }, SecondaryText(0.84f * alpha));

    // Slot count stepper [− N +] (1..6) on top-right of card
    D2D1_RECT_F cntPill = { idleCard.right - 90.0f, row5Top + 4.0f, idleCard.right - 8.0f, row5Top + 22.0f };
    {
        D2D1_ROUNDED_RECT crr = { cntPill, 8.5f, 8.5f };
        D2D1_COLOR_F cbg = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* cb = GetSolidBrush(cbg);
        if (cb) m_rt->FillRoundedRectangle(&crr, cb);
        wchar_t cLbl[16]; swprintf_s(cLbl, LText(L"%d sl.", L"%d сл."), slotCnt);
        DrawTextAligned(L"−", m_fmtHud.Get(), { cntPill.left, cntPill.top, cntPill.left + 24.0f, cntPill.bottom }, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        DrawTextAligned(cLbl, m_fmtSmall.Get(), { cntPill.left + 22.0f, cntPill.top, cntPill.right - 22.0f, cntPill.bottom }, WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
        DrawTextAligned(L"+", m_fmtHud.Get(), { cntPill.right - 24.0f, cntPill.top, cntPill.right, cntPill.bottom }, PrimaryText(0.90f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    static constexpr const wchar_t* kSlotNamesEn[10] = { L"Time", L"Date", L"Weather", L"CPU", L"RAM", L"Net ↓", L"Net ↑", L"Lang", L"Empty", L"Veil" };
    static constexpr const wchar_t* kSlotNamesRu[10] = { L"Время", L"Дата", L"Погода", L"CPU", L"RAM", L"Сеть ↓", L"Сеть ↑", L"Язык", L"Пусто", L"Veil" };
    const wchar_t* const* kSlotNames = IsRussianUi() ? kSlotNamesRu : kSlotNamesEn;

    D2D1_RECT_F iSegBg = { idleCard.left + 8.0f, row5Top + 26.0f, idleCard.right - 8.0f, row5Bot - 8.0f };
    float iGap = 6.0f;
    int cols = (slotCnt < 3) ? slotCnt : 3;
    float iSegW = (iSegBg.right - iSegBg.left - iGap * static_cast<float>(cols - 1)) / static_cast<float>(cols);
    for (int i = 0; i < slotCnt; ++i) {
        int col = i % 3, row = i / 3;
        float sx0 = iSegBg.left + static_cast<float>(col) * (iSegW + iGap);
        float sy0 = iSegBg.top + static_cast<float>(row) * 32.0f;
        D2D1_RECT_F sr = { sx0, sy0, sx0 + iSegW, sy0 + 27.0f };
        bool hov = isHover(sr);
        bool open = (m_idleSlotMenuIdx == i);
        int curType = m_prefs.idleSlots[i];
        if (curType < 0 || curType > 9) curType = 0;
        bool empty = (curType == 8);
        D2D1_ROUNDED_RECT srr = { sr, 8.5f, 8.5f };
        D2D1_COLOR_F bg = open ? WithAlpha(m_palette.primary, 0.34f * alpha)
                               : (empty ? SurfaceFill(hov ? 0.12f : 0.07f, hov ? 0.10f : 0.06f, alpha)
                                        : WithAlpha(m_palette.primary, (hov ? 0.28f : 0.18f) * alpha));
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&srr, b);

        wchar_t lbl[40];
        swprintf_s(lbl, L"%d: %s %s", i + 1, kSlotNames[curType], open ? L"▴" : L"▾");
        DrawTextAligned(lbl, m_fmtSmall.Get(), sr,
                        empty ? SecondaryText(0.75f * alpha) : PrimaryText(0.95f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    // ========================================================================
    // Row 6: Notification Toast Auto-Dismiss Speed (2s | 4s | 6s | 10s | 15s)
    // ========================================================================
    float row6Top = pillRect.top + yOff + 412.0f + row5ExtraH, row6Bot = pillRect.top + yOff + 474.0f + row5ExtraH;
    D2D1_RECT_F notifDurCard = { innerL, row6Top, innerR, row6Bot };
    drawCardBg(notifDurCard, 14.0f, false, m_palette.primary, isHover(notifDurCard));

    wchar_t ndDesc[40];
    swprintf_s(ndDesc, LText(L"Notifications  •  %d sec", L"Уведомления  •  %d сек"), m_prefs.notifDurationSec);
    DrawTextAligned(ndDesc, m_fmtSmall.Get(), { notifDurCard.left + 12.0f, row6Top + 5.0f, notifDurCard.right - 152.0f, row6Top + 21.0f }, SecondaryText(0.84f * alpha));

    D2D1_RECT_F hideWinR = { notifDurCard.right - 146.0f, row6Top + 4.0f, notifDurCard.right - 8.0f, row6Top + 22.0f };
    {
        bool hideToasts = GetEffectiveHideWinToasts();
        bool hov = isHover(hideWinR);
        D2D1_ROUNDED_RECT hrr = { hideWinR, 8.5f, 8.5f };
        D2D1_COLOR_F hbg = hideToasts
            ? MakeColor(0.20f, 0.88f, 0.58f, (hov ? 0.34f : 0.22f) * alpha)
            : SurfaceFill(hov ? 0.16f : 0.10f, hov ? 0.14f : 0.08f, alpha);
        ID2D1SolidColorBrush* hb = GetSolidBrush(hbg);
        if (hb) m_rt->FillRoundedRectangle(&hrr, hb);
        DrawTextAligned(hideToasts ? LText(L"Hide Win ✓", L"Скрывать Windows ✓") : LText(L"Hide Win", L"Скрывать Windows"),
                        m_fmtSmall.Get(), hideWinR,
                        hideToasts ? MakeColor(0.24f, 0.94f, 0.64f, alpha) : SecondaryText(0.82f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    D2D1_RECT_F nSegBg = { notifDurCard.left + 8.0f, row6Top + 25.0f, notifDurCard.right - 8.0f, row6Bot - 8.0f };
    {
        D2D1_ROUNDED_RECT rr = { nSegBg, 10.0f, 10.0f };
        D2D1_COLOR_F bg = SurfaceFill(0.11f, 0.09f, alpha);
        ID2D1SolidColorBrush* b = GetSolidBrush(bg);
        if (b) m_rt->FillRoundedRectangle(&rr, b);
    }
    static constexpr int kDurOpts[5] = { 2, 4, 6, 10, 15 };
    static constexpr const wchar_t* kDurLabelsEn[5] = { L"2s", L"4s", L"6s", L"10s", L"15s" };
    static constexpr const wchar_t* kDurLabelsRu[5] = { L"2с", L"4с", L"6с", L"10с", L"15с" };
    const wchar_t* const* kDurLabels = IsRussianUi() ? kDurLabelsRu : kDurLabelsEn;
    float nSegW = (nSegBg.right - nSegBg.left) / 5.0f;
    for (int i = 0; i < 5; ++i) {
        D2D1_RECT_F sr = { nSegBg.left + i * nSegW + 2.5f, nSegBg.top + 2.5f, nSegBg.left + (i + 1) * nSegW - 2.5f, nSegBg.bottom - 2.5f };
        bool act = (m_prefs.notifDurationSec == kDurOpts[i]) || (i == 1 && m_prefs.notifDurationSec == 5);
        bool hov = isHover(sr);
        if (act || hov) {
            D2D1_ROUNDED_RECT srr = { sr, 8.0f, 8.0f };
            D2D1_COLOR_F bg = act ? WithAlpha(m_palette.primary, 0.30f * alpha) : SurfaceFill(0.10f, 0.08f, alpha);
            ID2D1SolidColorBrush* b = GetSolidBrush(bg);
            if (b) m_rt->FillRoundedRectangle(&srr, b);
        }
        DrawTextAligned(kDurLabels[i], m_fmtSmall.Get(), sr,
                        act ? PrimaryText(0.98f * alpha) : SecondaryText(0.84f * alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    }

    // Floating Dropdown Menu (opens upward above the clicked slot pill!)
    if (m_idleSlotMenuIdx >= 0 && m_idleSlotMenuIdx < slotCnt) {
        int col = m_idleSlotMenuIdx % 3, row = m_idleSlotMenuIdx / 3;
        float mW = std::max<float>(iSegW, 118.0f);
        float mL = iSegBg.left + static_cast<float>(col) * (iSegW + iGap);
        float mR = mL + mW;
        if (mR > innerR - 4.0f) { mR = innerR - 4.0f; mL = mR - mW; }
        float mB = iSegBg.top + static_cast<float>(row) * 32.0f - 3.0f;
        float mT = mB - (10.0f * 21.0f + 8.0f);
        D2D1_RECT_F menuR = { mL, mT, mR, mB };
        D2D1_ROUNDED_RECT mrr = { menuR, 11.0f, 11.0f };
        D2D1_COLOR_F mbg = m_prefs.lightTheme ? MakeColor(0.96f, 0.96f, 0.98f, 0.98f * alpha) : MakeColor(0.10f, 0.10f, 0.12f, 0.98f * alpha);
        ID2D1SolidColorBrush* mb = GetSolidBrush(mbg);
        if (mb) m_rt->FillRoundedRectangle(&mrr, mb);
        D2D1_COLOR_F mrim = SurfaceFill(0.24f, 0.20f, alpha);
        ID2D1SolidColorBrush* mrb = GetSolidBrush(mrim);
        if (mrb) m_rt->DrawRoundedRectangle(&mrr, mrb, 1.0f);

        int activeOpt = m_prefs.idleSlots[m_idleSlotMenuIdx];
        for (int o = 0; o < 10; ++o) {
            D2D1_RECT_F orr = { mL + 4.0f, mT + 4.0f + o * 21.0f, mR - 4.0f, mT + 24.0f + o * 21.0f };
            bool sel = (activeOpt == o);
            bool hov = isHover(orr);
            if (sel || hov) {
                D2D1_ROUNDED_RECT hrr = { orr, 6.5f, 6.5f };
                D2D1_COLOR_F hbg = sel ? WithAlpha(m_palette.primary, 0.26f * alpha) : SurfaceFill(0.14f, 0.12f, alpha);
                ID2D1SolidColorBrush* hb = GetSolidBrush(hbg);
                if (hb) m_rt->FillRoundedRectangle(&hrr, hb);
            }
            DrawTextAligned(kSlotNames[o], m_fmtSmall.Get(), { orr.left + 8.0f, orr.top, orr.right - 18.0f, orr.bottom },
                            sel ? WithAlpha(m_palette.primary, alpha) : PrimaryText(0.92f * alpha));
            if (sel) {
                DrawTextAligned(L"✓", m_fmtSmall.Get(), { orr.right - 18.0f, orr.top, orr.right - 4.0f, orr.bottom },
                                WithAlpha(m_palette.primary, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
            }
        }
    }
}

// ============================================================================
// Vector Icons & UI Primitives
// ============================================================================
void DynamicIslandApp::DrawVeilPowerButton(float cx, float cy, bool connected, bool connecting, bool hovered, float alpha) {
    float r = hovered ? 24.5f : 23.5f;
    float pulse = connecting ? (0.55f + 0.45f * sinf(m_elapsedTime * 6.5f)) : (0.82f + 0.18f * sinf(m_elapsedTime * 2.6f));

    // 1. Soft Ambient Radial Halo
    if (connected || connecting || hovered) {
        D2D1_COLOR_F haloBase = connected ? MakeColor(0.12f, 0.92f, 0.54f)
                              : (connecting ? MakeColor(1.00f, 0.72f, 0.18f) : MakeColor(0.24f, 0.86f, 0.58f));
        float haloA = connected ? (0.36f * pulse) : (connecting ? (0.34f * pulse) : 0.18f);
        D2D1_GRADIENT_STOP hStops[2] = {
            { 0.35f, WithAlpha(haloBase, haloA * alpha) },
            { 1.00f, WithAlpha(haloBase, 0.0f) }
        };
        ComPtr<ID2D1GradientStopCollection> hsc;
        if (SUCCEEDED(m_rt->CreateGradientStopCollection(hStops, 2, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, hsc.Put())) && hsc) {
            D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES rgp = { { cx, cy }, { 0.0f, 0.0f }, 33.0f, 33.0f };
            ComPtr<ID2D1RadialGradientBrush> hb;
            if (SUCCEEDED(m_rt->CreateRadialGradientBrush(&rgp, nullptr, hsc.Get(), hb.Put())) && hb) {
                D2D1_ELLIPSE he = { { cx, cy }, 33.0f, 33.0f };
                m_rt->FillEllipse(&he, hb.Get());
            }
        }
    }

    // 2. 3D Sculpted Orb Body (off-center radial gradient)
    D2D1_GRADIENT_STOP bStops[3];
    if (connected) {
        bStops[0] = { 0.00f, MakeColor(hovered ? 0.30f : 0.22f, hovered ? 0.99f : 0.95f, hovered ? 0.64f : 0.58f, alpha) };
        bStops[1] = { 0.58f, MakeColor(0.08f, 0.76f, 0.44f, alpha) };
        bStops[2] = { 1.00f, MakeColor(0.04f, 0.48f, 0.30f, alpha) };
    } else if (connecting) {
        bStops[0] = { 0.00f, MakeColor(1.00f, 0.84f, 0.34f, alpha) };
        bStops[1] = { 0.60f, MakeColor(0.94f, 0.58f, 0.12f, alpha) };
        bStops[2] = { 1.00f, MakeColor(0.68f, 0.34f, 0.06f, alpha) };
    } else if (m_prefs.lightTheme) {
        bStops[0] = { 0.00f, MakeColor(hovered ? 0.98f : 0.94f, hovered ? 0.99f : 0.95f, 1.00f, alpha) };
        bStops[1] = { 0.65f, MakeColor(0.84f, 0.87f, 0.92f, alpha) };
        bStops[2] = { 1.00f, MakeColor(0.74f, 0.78f, 0.85f, alpha) };
    } else {
        bStops[0] = { 0.00f, MakeColor(hovered ? 0.24f : 0.19f, hovered ? 0.28f : 0.22f, hovered ? 0.35f : 0.28f, alpha) };
        bStops[1] = { 0.65f, MakeColor(0.11f, 0.13f, 0.17f, alpha) };
        bStops[2] = { 1.00f, MakeColor(0.07f, 0.08f, 0.11f, alpha) };
    }
    ComPtr<ID2D1GradientStopCollection> bsc;
    if (SUCCEEDED(m_rt->CreateGradientStopCollection(bStops, 3, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, bsc.Put())) && bsc) {
        D2D1_RADIAL_GRADIENT_BRUSH_PROPERTIES rgp = { { cx, cy }, { -r * 0.28f, -r * 0.34f }, r * 1.18f, r * 1.18f };
        ComPtr<ID2D1RadialGradientBrush> bb;
        if (SUCCEEDED(m_rt->CreateRadialGradientBrush(&rgp, nullptr, bsc.Get(), bb.Put())) && bb) {
            D2D1_ELLIPSE be = { { cx, cy }, r, r };
            m_rt->FillEllipse(&be, bb.Get());
        }
    }

    // 3. Subtle Inner Top Specular Highlight + Outer Rim
    {
        D2D1_ELLIPSE topHi = { { cx, cy - r * 0.34f }, r * 0.62f, r * 0.30f };
        D2D1_COLOR_F hiCol = MakeColor(1.0f, 1.0f, 1.0f, (connected || connecting ? 0.22f : 0.11f) * alpha);
        ID2D1SolidColorBrush* hib = GetSolidBrush(hiCol);
        if (hib) m_rt->FillEllipse(&topHi, hib);

        D2D1_COLOR_F rimCol = connected ? MakeColor(0.54f, 1.00f, 0.76f, 0.62f * alpha)
                            : (connecting ? MakeColor(1.00f, 0.88f, 0.48f, 0.65f * alpha)
                            : (hovered ? MakeColor(0.22f, 0.90f, 0.58f, 0.52f * alpha) : SurfaceFill(0.22f, 0.20f, alpha)));
        ID2D1SolidColorBrush* rb = GetSolidBrush(rimCol);
        if (rb) { D2D1_ELLIPSE re = { { cx, cy }, r, r }; m_rt->DrawEllipse(&re, rb, 1.25f); }
    }

    // 4. Animated Rotating Arc Spinner when Connecting
    if (connecting && m_d2dFactory) {
        float ang0 = m_elapsedTime * 4.5f;
        float ang1 = ang0 + 2.05f;
        float sr = r + 2.2f;
        ComPtr<ID2D1PathGeometry> spinGeo;
        if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(spinGeo.Put())) && spinGeo) {
            ComPtr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(spinGeo->Open(sink.Put())) && sink) {
                sink->BeginFigure({ cx + sr * cosf(ang0), cy + sr * sinf(ang0) }, D2D1_FIGURE_BEGIN_HOLLOW);
                D2D1_ARC_SEGMENT seg = {};
                seg.point = { cx + sr * cosf(ang1), cy + sr * sinf(ang1) };
                seg.size = { sr, sr };
                seg.sweepDirection = D2D1_SWEEP_DIRECTION_CLOCKWISE;
                seg.arcSize = D2D1_ARC_SIZE_SMALL;
                sink->AddArc(&seg);
                sink->EndFigure(D2D1_FIGURE_END_OPEN);
                sink->Close();
                D2D1_COLOR_F sc = MakeColor(1.00f, 0.88f, 0.46f, 0.95f * alpha);
                ID2D1SolidColorBrush* sb = GetSolidBrush(sc);
                if (sb) m_rt->DrawGeometry(spinGeo.Get(), sb, 2.2f, m_roundStroke.Get());
            }
        }
    }

    // 5. True Open-Arc Power Icon (⏻) via ID2D1PathGeometry (84° open gap at top!)
    D2D1_COLOR_F iconCol = (connected || connecting)
        ? MakeColor(1.00f, 1.00f, 1.00f, 0.98f * alpha)
        : (hovered ? MakeColor(0.28f, 0.96f, 0.64f, alpha) : PrimaryText(0.86f * alpha));
    ID2D1SolidColorBrush* ib = GetSolidBrush(iconCol);
    if (ib && m_d2dFactory) {
        float ir = 8.4f;
        float icy = cy + 1.0f;
        // Start at top-right (-48 deg), sweep clockwise 276 deg to top-left (-132 deg)
        float aStart = -48.0f * (kPi / 180.0f);
        float aEnd   = 228.0f * (kPi / 180.0f);
        ComPtr<ID2D1PathGeometry> arcGeo;
        if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(arcGeo.Put())) && arcGeo) {
            ComPtr<ID2D1GeometrySink> sink;
            if (SUCCEEDED(arcGeo->Open(sink.Put())) && sink) {
                sink->BeginFigure({ cx + ir * cosf(aStart), icy + ir * sinf(aStart) }, D2D1_FIGURE_BEGIN_HOLLOW);
                D2D1_ARC_SEGMENT seg = {};
                seg.point = { cx + ir * cosf(aEnd), icy + ir * sinf(aEnd) };
                seg.size = { ir, ir };
                seg.sweepDirection = D2D1_SWEEP_DIRECTION_CLOCKWISE;
                seg.arcSize = D2D1_ARC_SIZE_LARGE;
                sink->AddArc(&seg);
                sink->EndFigure(D2D1_FIGURE_END_OPEN);
                sink->Close();
                m_rt->DrawGeometry(arcGeo.Get(), ib, 2.4f, m_roundStroke.Get());
            }
        }
        // Clean vertical power stem centered inside top gap
        m_rt->DrawLine({ cx, cy - 9.4f }, { cx, cy - 1.4f }, ib, 2.5f, m_roundStroke.Get());
    }
}

void DynamicIslandApp::DrawCountryFlag(const D2D1_RECT_F& rect, const std::wstring& cc, float alpha) {
    float cx = (rect.left + rect.right) * 0.5f;
    float cy = (rect.top + rect.bottom) * 0.5f;
    float r = std::min<float>(rect.right - rect.left, rect.bottom - rect.top) * 0.5f;
    float x = cx - r, y = cy - r, w = r * 2.0f, h = r * 2.0f;

    auto fillRect = [&](float rx0, float ry0, float rx1, float ry1, const D2D1_COLOR_F& c) {
        ID2D1SolidColorBrush* b = GetSolidBrush(WithAlpha(c, alpha));
        if (b) { D2D1_RECT_F dr = { x + rx0 * w, y + ry0 * h, x + rx1 * w, y + ry1 * h }; m_rt->FillRectangle(&dr, b); }
    };
    auto fillCirc = [&](float fcx, float fcy, float fr, const D2D1_COLOR_F& c) {
        ID2D1SolidColorBrush* b = GetSolidBrush(WithAlpha(c, alpha));
        if (b) { D2D1_ELLIPSE el = { { x + fcx * w, y + fcy * h }, fr * w, fr * h }; m_rt->FillEllipse(&el, b); }
    };
    auto fillTri = [&](float x0, float y0, float x1, float y1, float x2, float y2, const D2D1_COLOR_F& c) {
        if (!m_d2dFactory) return;
        ComPtr<ID2D1PathGeometry> geo;
        if (FAILED(m_d2dFactory->CreatePathGeometry(geo.Put())) || !geo) return;
        ComPtr<ID2D1GeometrySink> sink;
        if (FAILED(geo->Open(sink.Put())) || !sink) return;
        sink->BeginFigure({ x + x0 * w, y + y0 * h }, D2D1_FIGURE_BEGIN_FILLED);
        sink->AddLine({ x + x1 * w, y + y1 * h });
        sink->AddLine({ x + x2 * w, y + y2 * h });
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();
        ID2D1SolidColorBrush* b = GetSolidBrush(WithAlpha(c, alpha));
        if (b) m_rt->FillGeometry(geo.Get(), b, nullptr);
    };
    auto drawLineF = [&](float x0, float y0, float x1, float y1, float sw, const D2D1_COLOR_F& c) {
        ID2D1SolidColorBrush* b = GetSolidBrush(WithAlpha(c, alpha));
        if (b) m_rt->DrawLine({ x + x0 * w, y + y0 * h }, { x + x1 * w, y + y1 * h }, b, sw * w);
    };

    // Empty countryCode -> Crisp Vector Globe Badge
    if (cc.empty()) {
        ID2D1SolidColorBrush* bb = GetSolidBrush(SurfaceFill(0.14f, 0.11f, alpha));
        if (bb) { D2D1_ELLIPSE el = { { cx, cy }, r, r }; m_rt->FillEllipse(&el, bb); }
        ID2D1SolidColorBrush* gb = GetSolidBrush(SecondaryText(0.86f * alpha));
        if (gb) {
            float gr = r * 0.54f;
            D2D1_ELLIPSE o = { { cx, cy }, gr, gr };
            D2D1_ELLIPSE m = { { cx, cy }, gr * 0.48f, gr };
            m_rt->DrawEllipse(&o, gb, 1.15f);
            m_rt->DrawEllipse(&m, gb, 1.0f);
            m_rt->DrawLine({ cx - gr, cy }, { cx + gr, cy }, gb, 1.0f);
        }
        return;
    }

    // Standard flag palette colors
    const D2D1_COLOR_F cWht = MakeColor(0.97f, 0.98f, 0.99f);
    const D2D1_COLOR_F cBlk = MakeColor(0.10f, 0.11f, 0.13f);
    const D2D1_COLOR_F cRed = MakeColor(0.86f, 0.14f, 0.18f);
    const D2D1_COLOR_F cCri = MakeColor(0.76f, 0.08f, 0.18f);
    const D2D1_COLOR_F cBlu = MakeColor(0.06f, 0.34f, 0.78f);
    const D2D1_COLOR_F cNav = MakeColor(0.04f, 0.18f, 0.48f);
    const D2D1_COLOR_F cSky = MakeColor(0.24f, 0.66f, 0.92f);
    const D2D1_COLOR_F cYel = MakeColor(0.99f, 0.80f, 0.08f);
    const D2D1_COLOR_F cGrn = MakeColor(0.08f, 0.58f, 0.30f);
    const D2D1_COLOR_F cOrg = MakeColor(0.96f, 0.50f, 0.12f);

    // Push circular clip via dedicated m_flagClipLayer
    bool clipped = false;
    ComPtr<ID2D1EllipseGeometry> ellGeo;
    if (m_d2dFactory && m_flagClipLayer) {
        D2D1_ELLIPSE ce = { { cx, cy }, r, r };
        if (SUCCEEDED(m_d2dFactory->CreateEllipseGeometry(&ce, ellGeo.Put())) && ellGeo) {
            D2D1_LAYER_PARAMETERS lp = {};
            lp.contentBounds = { -1e6f, -1e6f, 1e6f, 1e6f };
            lp.geometricMask = ellGeo.Get();
            lp.maskAntialiasMode = D2D1_ANTIALIAS_MODE_PER_PRIMITIVE;
            lp.maskTransform = MatrixIdentity();
            lp.opacity = 1.0f;
            m_rt->PushLayer(&lp, m_flagClipLayer.Get());
            clipped = true;
        }
    }

    auto hTri = [&](const D2D1_COLOR_F& t, const D2D1_COLOR_F& m, const D2D1_COLOR_F& b) {
        fillRect(0.0f, 0.00f, 1.0f, 0.34f, t);
        fillRect(0.0f, 0.33f, 1.0f, 0.67f, m);
        fillRect(0.0f, 0.66f, 1.0f, 1.00f, b);
    };
    auto vTri = [&](const D2D1_COLOR_F& l, const D2D1_COLOR_F& m, const D2D1_COLOR_F& rt) {
        fillRect(0.00f, 0.0f, 0.34f, 1.0f, l);
        fillRect(0.33f, 0.0f, 0.67f, 1.0f, m);
        fillRect(0.66f, 0.0f, 1.00f, 1.0f, rt);
    };
    auto hBi = [&](const D2D1_COLOR_F& t, const D2D1_COLOR_F& b) {
        fillRect(0.0f, 0.00f, 1.0f, 0.51f, t);
        fillRect(0.0f, 0.50f, 1.0f, 1.00f, b);
    };

    bool drawn = true;
    // Nordic Crosses
    if (cc == L"SE") {
        fillRect(0, 0, 1, 1, MakeColor(0.00f, 0.42f, 0.66f));
        fillRect(0.30f, 0.0f, 0.48f, 1.0f, cYel);
        fillRect(0.0f, 0.41f, 1.0f, 0.59f, cYel);
    } else if (cc == L"FI") {
        fillRect(0, 0, 1, 1, cWht);
        fillRect(0.30f, 0.0f, 0.49f, 1.0f, MakeColor(0.00f, 0.21f, 0.50f));
        fillRect(0.0f, 0.40f, 1.0f, 0.60f, MakeColor(0.00f, 0.21f, 0.50f));
    } else if (cc == L"NO") {
        fillRect(0, 0, 1, 1, cCri);
        fillRect(0.27f, 0.0f, 0.51f, 1.0f, cWht);
        fillRect(0.0f, 0.38f, 1.0f, 0.62f, cWht);
        fillRect(0.33f, 0.0f, 0.45f, 1.0f, cNav);
        fillRect(0.0f, 0.44f, 1.0f, 0.56f, cNav);
    } else if (cc == L"DK") {
        fillRect(0, 0, 1, 1, cCri);
        fillRect(0.31f, 0.0f, 0.46f, 1.0f, cWht);
        fillRect(0.0f, 0.42f, 1.0f, 0.58f, cWht);
    } else if (cc == L"IS") {
        fillRect(0, 0, 1, 1, cBlu);
        fillRect(0.27f, 0.0f, 0.51f, 1.0f, cWht);
        fillRect(0.0f, 0.38f, 1.0f, 0.62f, cWht);
        fillRect(0.33f, 0.0f, 0.45f, 1.0f, cRed);
        fillRect(0.0f, 0.44f, 1.0f, 0.56f, cRed);
    }
    // Horizontal Tricolors & Bicolors
    else if (cc == L"DE") hTri(cBlk, cRed, cYel);
    else if (cc == L"NL") hTri(MakeColor(0.68f, 0.11f, 0.16f), cWht, MakeColor(0.13f, 0.27f, 0.55f));
    else if (cc == L"LU") hTri(cRed, cWht, cSky);
    else if (cc == L"RU") hTri(cWht, cBlu, cRed);
    else if (cc == L"AT") hTri(cRed, cWht, cRed);
    else if (cc == L"HU") hTri(cRed, cWht, cGrn);
    else if (cc == L"BG") hTri(cWht, cGrn, cRed);
    else if (cc == L"EE") hTri(MakeColor(0.00f, 0.45f, 0.81f), cBlk, cWht);
    else if (cc == L"LT") hTri(cYel, cGrn, cRed);
    else if (cc == L"LV") {
        fillRect(0, 0, 1, 1, MakeColor(0.62f, 0.12f, 0.20f));
        fillRect(0.0f, 0.40f, 1.0f, 0.60f, cWht);
    } else if (cc == L"ES") {
        fillRect(0, 0, 1, 1, cRed);
        fillRect(0.0f, 0.26f, 1.0f, 0.74f, cYel);
    } else if (cc == L"AM") hTri(cRed, cBlu, cOrg);
    else if (cc == L"AZ") { hTri(cSky, cRed, cGrn); fillCirc(0.50f, 0.50f, 0.10f, cWht); }
    else if (cc == L"HR" || cc == L"PY") { hTri(cRed, cWht, cBlu); fillCirc(0.50f, 0.50f, 0.11f, cRed); }
    else if (cc == L"RS") hTri(cRed, cBlu, cWht);
    else if (cc == L"SK" || cc == L"SI") { hTri(cWht, cBlu, cRed); fillCirc(0.32f, 0.48f, 0.11f, cRed); }
    else if (cc == L"IN") { hTri(cOrg, cWht, cGrn); fillCirc(0.50f, 0.50f, 0.10f, cNav); }
    else if (cc == L"AR") { hTri(cSky, cWht, cSky); fillCirc(0.50f, 0.50f, 0.10f, cYel); }
    else if (cc == L"CO") { fillRect(0, 0, 1, 0.50f, cYel); fillRect(0, 0.50f, 1, 0.75f, cBlu); fillRect(0, 0.75f, 1, 1.0f, cRed); }
    else if (cc == L"AE") { hTri(cGrn, cWht, cBlk); fillRect(0.0f, 0.0f, 0.28f, 1.0f, cRed); }
    else if (cc == L"PL") hBi(cWht, cRed);
    else if (cc == L"UA") hBi(MakeColor(0.00f, 0.36f, 0.74f), cYel);
    else if (cc == L"ID" || cc == L"MC") hBi(cRed, cWht);
    else if (cc == L"SG") { hBi(cRed, cWht); fillCirc(0.34f, 0.28f, 0.12f, cWht); fillCirc(0.39f, 0.28f, 0.10f, cRed); }
    else if (cc == L"BY") {
        fillRect(0.0f, 0.00f, 1.0f, 0.67f, cRed);
        fillRect(0.0f, 0.66f, 1.0f, 1.00f, cGrn);
        fillRect(0.0f, 0.00f, 0.18f, 1.00f, cWht);
        fillRect(0.05f, 0.10f, 0.13f, 0.90f, cRed);
    }
    // Vertical Tricolors
    else if (cc == L"FR") vTri(cBlu, cWht, cRed);
    else if (cc == L"IT") vTri(cGrn, cWht, cRed);
    else if (cc == L"BE") vTri(cBlk, cYel, cRed);
    else if (cc == L"IE") vTri(cGrn, cWht, cOrg);
    else if (cc == L"RO") vTri(cNav, cYel, cRed);
    else if (cc == L"MD") { vTri(cBlu, cYel, cRed); fillCirc(0.50f, 0.50f, 0.10f, MakeColor(0.58f, 0.34f, 0.12f)); }
    else if (cc == L"MX") { vTri(cGrn, cWht, cRed); fillCirc(0.50f, 0.50f, 0.10f, MakeColor(0.52f, 0.34f, 0.14f)); }
    else if (cc == L"PE") vTri(cRed, cWht, cRed);
    else if (cc == L"PT") {
        fillRect(0.00f, 0.0f, 0.42f, 1.0f, cGrn);
        fillRect(0.41f, 0.0f, 1.00f, 1.0f, cRed);
        fillCirc(0.42f, 0.50f, 0.13f, cYel);
    } else if (cc == L"CA") {
        fillRect(0.00f, 0.0f, 0.27f, 1.0f, cRed);
        fillRect(0.26f, 0.0f, 0.74f, 1.0f, cWht);
        fillRect(0.73f, 0.0f, 1.00f, 1.0f, cRed);
        fillTri(0.50f, 0.28f, 0.66f, 0.54f, 0.34f, 0.54f, cRed);
        fillRect(0.47f, 0.52f, 0.53f, 0.72f, cRed);
    }
    // Iconic Flags
    else if (cc == L"US") {
        fillRect(0, 0, 1, 1, cWht);
        for (int s = 0; s < 7; ++s) fillRect(0.0f, s * (1.0f / 6.5f), 1.0f, s * (1.0f / 6.5f) + 0.08f, cRed);
        fillRect(0.0f, 0.0f, 0.52f, 0.54f, cNav);
        fillCirc(0.22f, 0.22f, 0.05f, cWht);
        fillCirc(0.38f, 0.22f, 0.05f, cWht);
        fillCirc(0.30f, 0.36f, 0.05f, cWht);
    } else if (cc == L"GB" || cc == L"UK") {
        fillRect(0, 0, 1, 1, cNav);
        drawLineF(0.0f, 0.0f, 1.0f, 1.0f, 0.20f, cWht);
        drawLineF(1.0f, 0.0f, 0.0f, 1.0f, 0.20f, cWht);
        drawLineF(0.0f, 0.0f, 1.0f, 1.0f, 0.09f, cRed);
        drawLineF(1.0f, 0.0f, 0.0f, 1.0f, 0.09f, cRed);
        fillRect(0.38f, 0.0f, 0.62f, 1.0f, cWht);
        fillRect(0.0f, 0.38f, 1.0f, 0.62f, cWht);
        fillRect(0.43f, 0.0f, 0.57f, 1.0f, cRed);
        fillRect(0.0f, 0.43f, 1.0f, 0.57f, cRed);
    } else if (cc == L"CH") {
        fillRect(0, 0, 1, 1, cRed);
        fillRect(0.41f, 0.22f, 0.59f, 0.78f, cWht);
        fillRect(0.22f, 0.41f, 0.78f, 0.59f, cWht);
    } else if (cc == L"CZ") {
        hBi(cWht, cRed);
        fillTri(0.0f, 0.0f, 0.54f, 0.50f, 0.0f, 1.0f, cBlu);
    } else if (cc == L"JP") {
        fillRect(0, 0, 1, 1, cWht);
        fillCirc(0.50f, 0.50f, 0.26f, cCri);
    } else if (cc == L"KR") {
        fillRect(0, 0, 1, 1, cWht);
        fillCirc(0.50f, 0.46f, 0.20f, cRed);
        fillCirc(0.50f, 0.54f, 0.20f, cBlu);
        fillCirc(0.44f, 0.46f, 0.12f, cRed);
        fillCirc(0.56f, 0.54f, 0.12f, cBlu);
    } else if (cc == L"TR") {
        fillRect(0, 0, 1, 1, cRed);
        fillCirc(0.44f, 0.50f, 0.22f, cWht);
        fillCirc(0.50f, 0.50f, 0.17f, cRed);
        fillCirc(0.68f, 0.50f, 0.07f, cWht);
    } else if (cc == L"KZ") {
        fillRect(0, 0, 1, 1, MakeColor(0.00f, 0.68f, 0.80f));
        fillCirc(0.50f, 0.48f, 0.20f, cYel);
    } else if (cc == L"GE") {
        fillRect(0, 0, 1, 1, cWht);
        fillRect(0.42f, 0.0f, 0.58f, 1.0f, cRed);
        fillRect(0.0f, 0.42f, 1.0f, 0.58f, cRed);
        fillCirc(0.24f, 0.24f, 0.06f, cRed);
        fillCirc(0.76f, 0.24f, 0.06f, cRed);
        fillCirc(0.24f, 0.76f, 0.06f, cRed);
        fillCirc(0.76f, 0.76f, 0.06f, cRed);
    } else if (cc == L"GR") {
        fillRect(0, 0, 1, 1, cWht);
        for (int s = 0; s < 5; ++s) fillRect(0.0f, s * 0.22f, 1.0f, s * 0.22f + 0.11f, cBlu);
        fillRect(0.0f, 0.0f, 0.48f, 0.48f, cBlu);
        fillRect(0.20f, 0.0f, 0.28f, 0.48f, cWht);
        fillRect(0.0f, 0.20f, 0.48f, 0.28f, cWht);
    } else if (cc == L"IL") {
        fillRect(0, 0, 1, 1, cWht);
        fillRect(0.0f, 0.14f, 1.0f, 0.27f, cBlu);
        fillRect(0.0f, 0.73f, 1.0f, 0.86f, cBlu);
        fillTri(0.50f, 0.34f, 0.65f, 0.60f, 0.35f, 0.60f, cBlu);
        fillTri(0.50f, 0.66f, 0.65f, 0.40f, 0.35f, 0.40f, cBlu);
    } else if (cc == L"BR") {
        fillRect(0, 0, 1, 1, cGrn);
        fillTri(0.50f, 0.14f, 0.86f, 0.50f, 0.50f, 0.86f, cYel);
        fillTri(0.50f, 0.14f, 0.14f, 0.50f, 0.50f, 0.86f, cYel);
        fillCirc(0.50f, 0.50f, 0.18f, cNav);
    } else if (cc == L"AU" || cc == L"NZ") {
        fillRect(0, 0, 1, 1, cNav);
        fillRect(0.0f, 0.0f, 0.52f, 0.52f, cNav);
        fillRect(0.21f, 0.0f, 0.31f, 0.52f, cWht);
        fillRect(0.0f, 0.21f, 0.52f, 0.31f, cWht);
        fillRect(0.23f, 0.0f, 0.29f, 0.52f, cRed);
        fillRect(0.0f, 0.23f, 0.52f, 0.29f, cRed);
        fillCirc(0.74f, 0.38f, 0.06f, cc == L"NZ" ? cRed : cWht);
        fillCirc(0.72f, 0.68f, 0.07f, cc == L"NZ" ? cRed : cWht);
    } else if (cc == L"HK") {
        fillRect(0, 0, 1, 1, cCri);
        fillCirc(0.50f, 0.50f, 0.20f, cWht);
        fillCirc(0.50f, 0.50f, 0.07f, cCri);
    } else if (cc == L"TW") {
        fillRect(0, 0, 1, 1, cRed);
        fillRect(0.0f, 0.0f, 0.52f, 0.52f, cNav);
        fillCirc(0.28f, 0.28f, 0.12f, cWht);
    } else if (cc == L"CN") {
        fillRect(0, 0, 1, 1, cRed);
        fillCirc(0.32f, 0.34f, 0.13f, cYel);
        fillCirc(0.54f, 0.24f, 0.045f, cYel);
        fillCirc(0.58f, 0.38f, 0.045f, cYel);
    } else if (cc == L"VN") {
        fillRect(0, 0, 1, 1, cRed);
        fillCirc(0.50f, 0.50f, 0.18f, cYel);
    } else if (cc == L"TH") {
        fillRect(0.0f, 0.00f, 1.0f, 0.17f, cRed);
        fillRect(0.0f, 0.17f, 1.0f, 0.33f, cWht);
        fillRect(0.0f, 0.33f, 1.0f, 0.67f, cNav);
        fillRect(0.0f, 0.67f, 1.0f, 0.83f, cWht);
        fillRect(0.0f, 0.83f, 1.0f, 1.00f, cRed);
    } else if (cc == L"CY") {
        fillRect(0, 0, 1, 1, cWht);
        fillCirc(0.50f, 0.46f, 0.18f, cOrg);
        fillRect(0.34f, 0.68f, 0.66f, 0.76f, cGrn);
    } else if (cc == L"MY") {
        fillRect(0, 0, 1, 1, cWht);
        for (int s = 0; s < 7; ++s) fillRect(0.0f, s * (1.0f / 6.5f), 1.0f, s * (1.0f / 6.5f) + 0.08f, cRed);
        fillRect(0.0f, 0.0f, 0.52f, 0.54f, cNav);
        fillCirc(0.28f, 0.28f, 0.12f, cYel);
    } else if (cc == L"ZA") {
        fillRect(0, 0, 1, 0.50f, cRed);
        fillRect(0, 0.50f, 1, 1.0f, cNav);
        fillRect(0.0f, 0.36f, 1.0f, 0.64f, cWht);
        fillRect(0.0f, 0.41f, 1.0f, 0.59f, cGrn);
        fillTri(0.0f, 0.08f, 0.44f, 0.50f, 0.0f, 0.92f, cGrn);
        fillTri(0.0f, 0.22f, 0.30f, 0.50f, 0.0f, 0.78f, cBlk);
    } else {
        drawn = false;
        fillRect(0, 0, 1, 1, MakeColor(0.18f, 0.24f, 0.36f));
    }

    if (clipped) m_rt->PopLayer();

    if (!drawn) {
        DrawTextAligned(cc.c_str(), m_fmtSmall.Get(), rect, MakeColor(0.95f, 0.97f, 1.0f, alpha), DWRITE_TEXT_ALIGNMENT_CENTER);
    } else {
        // Subtle top-left glass reflection + crisp circular border so dark flags pop cleanly
        D2D1_ELLIPSE hi = { { cx - r * 0.20f, cy - r * 0.32f }, r * 0.52f, r * 0.26f };
        D2D1_COLOR_F hic = MakeColor(1.0f, 1.0f, 1.0f, 0.14f * alpha);
        ID2D1SolidColorBrush* hib = GetSolidBrush(hic);
        if (hib) m_rt->FillEllipse(&hi, hib);
    }
    D2D1_COLOR_F rim = SurfaceFill(0.28f, 0.22f, alpha);
    ID2D1SolidColorBrush* rb = GetSolidBrush(rim);
    if (rb) { D2D1_ELLIPSE re = { { cx, cy }, r, r }; m_rt->DrawEllipse(&re, rb, 1.0f); }
}

void DynamicIslandApp::DrawShieldIcon(float cx, float cy, float scale, const D2D1_COLOR_F& color) {
    ID2D1SolidColorBrush* b = GetSolidBrush(color);
    if (!b) return;
    float s = scale;
    D2D1_POINT_2F p0 = { cx, cy - 7.2f * s };
    D2D1_POINT_2F p1 = { cx + 6.0f * s, cy - 4.8f * s };
    D2D1_POINT_2F p2 = { cx + 5.2f * s, cy + 1.8f * s };
    D2D1_POINT_2F p3 = { cx, cy + 7.2f * s };
    D2D1_POINT_2F p4 = { cx - 5.2f * s, cy + 1.8f * s };
    D2D1_POINT_2F p5 = { cx - 6.0f * s, cy - 4.8f * s };
    float sw = 1.7f * s;
    m_rt->DrawLine(p0, p1, b, sw, m_roundStroke.Get());
    m_rt->DrawLine(p1, p2, b, sw, m_roundStroke.Get());
    m_rt->DrawLine(p2, p3, b, sw, m_roundStroke.Get());
    m_rt->DrawLine(p3, p4, b, sw, m_roundStroke.Get());
    m_rt->DrawLine(p4, p5, b, sw, m_roundStroke.Get());
    m_rt->DrawLine(p5, p0, b, sw, m_roundStroke.Get());
    // Inner checkmark
    m_rt->DrawLine({ cx - 2.4f * s, cy + 0.2f * s }, { cx - 0.5f * s, cy + 2.2f * s }, b, 1.5f * s, m_roundStroke.Get());
    m_rt->DrawLine({ cx - 0.5f * s, cy + 2.2f * s }, { cx + 2.8f * s, cy - 1.8f * s }, b, 1.5f * s, m_roundStroke.Get());
}

void DynamicIslandApp::DrawToggleSwitch(float cx, float cy, bool on, float alpha) {
    float w = 36.0f, h = 20.0f;
    D2D1_ROUNDED_RECT track = { { cx - w * 0.5f, cy - h * 0.5f, cx + w * 0.5f, cy + h * 0.5f }, h * 0.5f, h * 0.5f };
    D2D1_COLOR_F tCol = on ? MakeColor(0.20f, 0.84f, 0.48f, alpha) : SurfaceFill(0.20f, 0.18f, alpha);
    ID2D1SolidColorBrush* tb = GetSolidBrush(tCol);
    if (tb) m_rt->FillRoundedRectangle(&track, tb);

    float knobX = on ? (cx + w * 0.5f - h * 0.5f) : (cx - w * 0.5f + h * 0.5f);
    D2D1_COLOR_F kCol = MakeColor(1.0f, 1.0f, 1.0f, 0.98f * alpha);
    ID2D1SolidColorBrush* kb = GetSolidBrush(kCol);
    if (kb) { D2D1_ELLIPSE k = { { knobX, cy }, h * 0.5f - 2.4f, h * 0.5f - 2.4f }; m_rt->FillEllipse(&k, kb); }
}

void DynamicIslandApp::DrawGearIcon(float cx, float cy, float radius, float angleRad, const D2D1_COLOR_F& col) {
    ID2D1SolidColorBrush* b = GetSolidBrush(col);
    if (!b) return;
    D2D1_ELLIPSE ring = { { cx, cy }, radius * 0.52f, radius * 0.52f };
    m_rt->DrawEllipse(&ring, b, 1.8f, nullptr);
    for (int i = 0; i < 6; ++i) {
        float a = angleRad + static_cast<float>(i) * (kPi / 3.0f);
        m_rt->DrawLine({ cx + cosf(a) * radius * 0.65f, cy + sinf(a) * radius * 0.65f },
                       { cx + cosf(a) * radius * 1.04f, cy + sinf(a) * radius * 1.04f }, b, 2.0f, m_roundStroke.Get());
    }
}

void DynamicIslandApp::DrawEqualizer(float x, float cy, int bars, float barW, float gap, float maxH, float alpha) {
    auto* b = GetLinearGradBrush2(WithAlpha(m_currAccentA, alpha), WithAlpha(m_currAccentB, alpha), { x, cy - maxH * 0.5f }, { x, cy + maxH * 0.5f });
    if (!b) return;

    for (int i = 0; i < bars; ++i) {
        float energy = 0.0f;
        if (m_realAudioActive) {
            int bandIdx = (i * 8) / (bars > 0 ? bars : 1);
            energy = ClampF(m_bands[bandIdx < 8 ? bandIdx : 7], 0.0f, 1.0f);
        } else if (m_mediaSnap.isPlaying) {
            float p = static_cast<float>(i) * 1.15f;
            energy = (0.5f + 0.5f * sinf(m_elapsedTime * (5.2f + i * 0.7f) + p)) * 0.65f;
        }
        float h = ClampF(barW + energy * (maxH - barW), barW, maxH);
        float bx = x + i * (barW + gap);
        D2D1_ROUNDED_RECT rr = { { bx, cy - h * 0.5f, bx + barW, cy + h * 0.5f }, barW * 0.5f, barW * 0.5f };
        m_rt->FillRoundedRectangle(&rr, b);
    }
}

void DynamicIslandApp::DrawAlbumCover(const D2D1_RECT_F& rect, float radius, float alpha) {
    D2D1_ROUNDED_RECT rr = { rect, radius, radius };
    if (m_artBitmap) {
        D2D1_SIZE_F bmpSz = m_artBitmap->GetSize();
        float dstW = rect.right - rect.left;
        float dstH = rect.bottom - rect.top;
        if (bmpSz.width > 1.0f && bmpSz.height > 1.0f && dstW > 1.0f && dstH > 1.0f) {
            // Object-fit: cover (center-crop) — NEVER squishes or stretches 16:9 or 1:1 images!
            float bmpAspect = bmpSz.width / bmpSz.height;
            float dstAspect = dstW / dstH;
            D2D1_RECT_F srcR = { 0.0f, 0.0f, bmpSz.width, bmpSz.height };
            if (bmpAspect > dstAspect) {
                float cropW = bmpSz.height * dstAspect;
                float dx = (bmpSz.width - cropW) * 0.5f;
                srcR = { dx, 0.0f, dx + cropW, bmpSz.height };
            } else if (bmpAspect < dstAspect) {
                float cropH = bmpSz.width / dstAspect;
                float dy = (bmpSz.height - cropH) * 0.5f;
                srcR = { 0.0f, dy, bmpSz.width, dy + cropH };
            }

            bool needArtGeo = !m_artClipGeo ||
                fabsf(m_artClipRect.left - rect.left) > 0.05f || fabsf(m_artClipRect.top - rect.top) > 0.05f ||
                fabsf(m_artClipRect.right - rect.right) > 0.05f || fabsf(m_artClipRect.bottom - rect.bottom) > 0.05f ||
                fabsf(m_artClipR - radius) > 0.05f;
            if (needArtGeo) {
                m_artClipGeo.Reset();
                m_d2dFactory->CreateRoundedRectangleGeometry(&rr, m_artClipGeo.Put());
                m_artClipRect = rect; m_artClipR = radius;
            }
            if (m_artClipGeo && m_artClipLayer) {
                D2D1_LAYER_PARAMETERS lp = {};
                lp.contentBounds = rect; lp.geometricMask = m_artClipGeo.Get();
                lp.maskAntialiasMode = D2D1_ANTIALIAS_MODE_PER_PRIMITIVE;
                lp.maskTransform = MatrixIdentity(); lp.opacity = alpha;
                m_rt->PushLayer(&lp, m_artClipLayer.Get());
                m_rt->DrawBitmap(m_artBitmap.Get(), &rect, 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR, &srcR);
                m_rt->PopLayer();
                return;
            }
        }
    }

    // Fallback vibrant gradient cover tile
    if (auto* b = GetLinearGradBrush2(WithAlpha(m_currAccentA, alpha), WithAlpha(m_currAccentB, alpha), { rect.left, rect.top }, { rect.right, rect.bottom })) {
        m_rt->FillRoundedRectangle(&rr, b);
    }
}

void DynamicIslandApp::DrawWeatherIcon(float cx, float cy, float scale, int wmoCode, float alpha) {
    if (wmoCode == 0 || wmoCode == 1) {
        DrawSunIcon(cx, cy, 0.75f, alpha);
        return;
    }
    D2D1_COLOR_F cloudCol = LerpColor(MakeColor(0.88f, 0.92f, 0.98f, alpha), MakeColor(0.45f, 0.52f, 0.64f, alpha), m_springTheme.value);
    if (auto* cb = GetSolidBrush(cloudCol)) {
        D2D1_ELLIPSE c1 = { { cx - 4.0f * scale, cy + 1.0f * scale }, 5.5f * scale, 5.0f * scale };
        D2D1_ELLIPSE c2 = { { cx + 2.5f * scale, cy - 1.5f * scale }, 6.5f * scale, 6.0f * scale };
        D2D1_ELLIPSE c3 = { { cx + 7.0f * scale, cy + 1.8f * scale }, 4.5f * scale, 4.2f * scale };
        D2D1_ROUNDED_RECT base = { { cx - 7.0f * scale, cy + 1.0f * scale, cx + 9.5f * scale, cy + 6.0f * scale }, 2.5f * scale, 2.5f * scale };
        m_rt->FillEllipse(&c1, cb); m_rt->FillEllipse(&c2, cb);
        m_rt->FillEllipse(&c3, cb); m_rt->FillRoundedRectangle(&base, cb);
    }
    if ((wmoCode >= 51 && wmoCode <= 67) || (wmoCode >= 80 && wmoCode <= 82) || wmoCode >= 95) {
        if (auto* rb = GetSolidBrush(MakeColor(0.32f, 0.74f, 1.0f, alpha))) {
            for (int i = 0; i < 3; ++i) {
                float drop = fmodf(m_elapsedTime * 1.8f + i * 0.35f, 1.0f);
                float rx = cx + (-4.0f + i * 4.5f) * scale;
                float ry = cy + (6.5f + drop * 5.0f) * scale;
                m_rt->DrawLine({ rx, ry }, { rx - 1.2f * scale, ry + 2.8f * scale }, rb, 1.5f * scale, m_roundStroke.Get());
            }
        }
    } else if (wmoCode >= 71 && wmoCode <= 86) {
        if (auto* sb = GetSolidBrush(MakeColor(0.76f, 0.90f, 1.0f, alpha))) {
            for (int i = 0; i < 3; ++i) {
                float drop = fmodf(m_elapsedTime * 0.9f + i * 0.33f, 1.0f);
                D2D1_ELLIPSE fl = { { cx + (-4.0f + i * 4.5f) * scale, cy + (7.5f + drop * 4.5f) * scale }, 1.5f * scale, 1.5f * scale };
                m_rt->FillEllipse(&fl, sb);
            }
        }
    }
}

void DynamicIslandApp::DrawSpeakerIcon(float cx, float cy, float level, bool muted, float alpha) {
    D2D1_COLOR_F col = muted ? MakeColor(0.96f, 0.34f, 0.40f, alpha) : PrimaryText(0.94f * alpha);
    auto* b = GetSolidBrush(col);
    if (!b) return;
    ComPtr<ID2D1PathGeometry> spk;
    if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(spk.Put())) && spk) {
        ComPtr<ID2D1GeometrySink> s;
        if (SUCCEEDED(spk->Open(s.Put())) && s) {
            s->BeginFigure({ cx - 6.0f, cy - 3.2f }, D2D1_FIGURE_BEGIN_FILLED);
            s->AddLine({ cx - 2.4f, cy - 3.2f }); s->AddLine({ cx + 2.2f, cy - 7.0f });
            s->AddLine({ cx + 2.2f, cy + 7.0f }); s->AddLine({ cx - 2.4f, cy + 3.2f });
            s->AddLine({ cx - 6.0f, cy + 3.2f }); s->EndFigure(D2D1_FIGURE_END_CLOSED); s->Close();
            m_rt->FillGeometry(spk.Get(), b, nullptr);
        }
    }
    if (muted || level < 0.02f) {
        m_rt->DrawLine({ cx + 5.0f, cy - 3.4f }, { cx + 11.0f, cy + 3.4f }, b, 1.8f, m_roundStroke.Get());
        m_rt->DrawLine({ cx + 11.0f, cy - 3.4f }, { cx + 5.0f, cy + 3.4f }, b, 1.8f, m_roundStroke.Get());
    } else {
        for (int w = 0; w < 3; ++w) {
            float wa = SmoothStep(w * 0.33f, w * 0.33f + 0.16f, level) * alpha;
            if (wa <= 0.02f) continue;
            float r = 4.6f + w * 3.0f, ang = 0.68f;
            ComPtr<ID2D1PathGeometry> arc;
            if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(arc.Put())) && arc) {
                ComPtr<ID2D1GeometrySink> s;
                if (SUCCEEDED(arc->Open(s.Put())) && s) {
                    s->BeginFigure({ cx + 2.0f + cosf(-ang) * r, cy + sinf(-ang) * r }, D2D1_FIGURE_BEGIN_HOLLOW);
                    D2D1_ARC_SEGMENT seg = { { cx + 2.0f + cosf(ang) * r, cy + sinf(ang) * r }, { r, r }, 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE, D2D1_ARC_SIZE_SMALL };
                    s->AddArc(&seg); s->EndFigure(D2D1_FIGURE_END_OPEN); s->Close();
                    if (auto* wb = GetSolidBrush2(WithAlpha(m_palette.primary, 0.90f * wa))) {
                        m_rt->DrawGeometry(arc.Get(), wb, 1.7f, m_roundStroke.Get());
                    }
                }
            }
        }
    }
}

void DynamicIslandApp::DrawSunIcon(float cx, float cy, float level, float alpha) {
    auto* b = GetSolidBrush(MakeColor(1.00f, 0.76f, 0.22f, alpha));
    if (!b) return;
    float coreR = 3.8f + level * 1.1f;
    D2D1_ELLIPSE sun = { { cx, cy }, coreR, coreR };
    m_rt->FillEllipse(&sun, b);
    float rIn = coreR + 2.1f, rOut = rIn + 1.4f + level * 2.4f, rot = level * 1.4f + m_elapsedTime * 0.25f;
    for (int i = 0; i < 8; ++i) {
        float a = rot + static_cast<float>(i) * (kPi * 0.25f);
        m_rt->DrawLine({ cx + cosf(a) * rIn, cy + sinf(a) * rIn }, { cx + cosf(a) * rOut, cy + sinf(a) * rOut }, b, 1.65f, m_roundStroke.Get());
    }
}

void DynamicIslandApp::DrawMicIcon(float cx, float cy, float scale, bool muted, const D2D1_COLOR_F& color) {
    auto* b = GetSolidBrush(color);
    if (!b) return;
    D2D1_ROUNDED_RECT hd = { { cx - 2.8f * scale, cy - 6.8f * scale, cx + 2.8f * scale, cy + 0.8f * scale }, 2.8f * scale, 2.8f * scale };
    m_rt->FillRoundedRectangle(&hd, b);
    float r = 5.2f * scale;
    ComPtr<ID2D1PathGeometry> arc;
    if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(arc.Put())) && arc) {
        ComPtr<ID2D1GeometrySink> s;
        if (SUCCEEDED(arc->Open(s.Put())) && s) {
            s->BeginFigure({ cx - r, cy - 0.8f * scale }, D2D1_FIGURE_BEGIN_HOLLOW);
            D2D1_ARC_SEGMENT seg = { { cx + r, cy - 0.8f * scale }, { r, r }, 0.0f, D2D1_SWEEP_DIRECTION_COUNTER_CLOCKWISE, D2D1_ARC_SIZE_SMALL };
            s->AddArc(&seg); s->EndFigure(D2D1_FIGURE_END_OPEN); s->Close();
            m_rt->DrawGeometry(arc.Get(), b, 1.55f * scale, m_roundStroke.Get());
        }
    }
    m_rt->DrawLine({ cx, cy + 4.4f * scale }, { cx, cy + 7.2f * scale }, b, 1.55f * scale, m_roundStroke.Get());
    m_rt->DrawLine({ cx - 3.2f * scale, cy + 7.2f * scale }, { cx + 3.2f * scale, cy + 7.2f * scale }, b, 1.55f * scale, m_roundStroke.Get());
    if (muted) m_rt->DrawLine({ cx - 6.8f * scale, cy - 6.4f * scale }, { cx + 6.8f * scale, cy + 6.4f * scale }, b, 1.9f * scale, m_roundStroke.Get());
}

void DynamicIslandApp::DrawCameraIcon(float cx, float cy, float scale, const D2D1_COLOR_F& color) {
    auto* b = GetSolidBrush(color);
    if (!b) return;
    D2D1_ROUNDED_RECT bd = { { cx - 6.8f * scale, cy - 4.4f * scale, cx + 2.8f * scale, cy + 4.4f * scale }, 2.2f * scale, 2.2f * scale };
    m_rt->FillRoundedRectangle(&bd, b);
    ComPtr<ID2D1PathGeometry> ln;
    if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(ln.Put())) && ln) {
        ComPtr<ID2D1GeometrySink> s;
        if (SUCCEEDED(ln->Open(s.Put())) && s) {
            s->BeginFigure({ cx + 3.2f * scale, cy - 1.2f * scale }, D2D1_FIGURE_BEGIN_FILLED);
            s->AddLine({ cx + 7.2f * scale, cy - 3.8f * scale }); s->AddLine({ cx + 7.2f * scale, cy + 3.8f * scale });
            s->AddLine({ cx + 3.2f * scale, cy + 1.2f * scale }); s->EndFigure(D2D1_FIGURE_END_CLOSED); s->Close();
            m_rt->FillGeometry(ln.Get(), b, nullptr);
        }
    }
}

void DynamicIslandApp::DrawBluetoothIcon(float cx, float cy, float scale, const D2D1_COLOR_F& color) {
    auto* b = GetSolidBrush(color);
    if (!b) return;
    ComPtr<ID2D1PathGeometry> rn;
    if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(rn.Put())) && rn) {
        ComPtr<ID2D1GeometrySink> s;
        if (SUCCEEDED(rn->Open(s.Put())) && s) {
            s->BeginFigure({ cx - 3.8f * scale, cy - 3.8f * scale }, D2D1_FIGURE_BEGIN_HOLLOW);
            s->AddLine({ cx + 4.0f * scale, cy + 3.6f * scale }); s->AddLine({ cx, cy + 7.4f * scale });
            s->AddLine({ cx, cy - 7.4f * scale }); s->AddLine({ cx + 4.0f * scale, cy - 3.6f * scale });
            s->AddLine({ cx - 3.8f * scale, cy + 3.8f * scale }); s->EndFigure(D2D1_FIGURE_END_OPEN); s->Close();
            m_rt->DrawGeometry(rn.Get(), b, 1.75f * scale, m_roundStroke.Get());
        }
    }
}

void DynamicIslandApp::DrawUsbIcon(float cx, float cy, float scale, const D2D1_COLOR_F& color) {
    auto* b = GetSolidBrush(color);
    if (!b) return;
    D2D1_ROUNDED_RECT pl = { { cx - 3.6f * scale, cy - 7.6f * scale, cx + 3.6f * scale, cy - 2.6f * scale }, 1.0f, 1.0f };
    m_rt->DrawRoundedRectangle(&pl, b, 1.4f * scale, nullptr);
    D2D1_ROUNDED_RECT bd = { { cx - 5.4f * scale, cy - 2.6f * scale, cx + 5.4f * scale, cy + 7.4f * scale }, 2.4f * scale, 2.4f * scale };
    m_rt->FillRoundedRectangle(&bd, b);
}

void DynamicIslandApp::DrawBatteryGlyph(float cx, float cy, float level, bool charging, float alpha) {
    float pulse = charging ? (0.5f + 0.5f * sinf(m_elapsedTime * 5.0f)) : 0.0f;
    D2D1_COLOR_F fc = charging ? MakeColor(0.18f + 0.08f * pulse, 0.88f + 0.08f * pulse, 0.48f + 0.08f * pulse, alpha)
                    : (level <= 0.15f ? MakeColor(0.96f, 0.30f, 0.36f, alpha) : PrimaryText(0.94f * alpha));
    D2D1_RECT_F sh = { cx - 15.0f, cy - 8.5f, cx + 13.0f, cy + 8.5f };
    D2D1_ROUNDED_RECT srr = { sh, 4.5f, 4.5f };

    if (charging) {
        if (auto* gb = GetSolidBrush(MakeColor(0.18f, 0.92f, 0.52f, (0.14f + 0.14f * pulse) * alpha))) {
            D2D1_ROUNDED_RECT grr = { { sh.left - 3.0f, sh.top - 3.0f, sh.right + 3.0f, sh.bottom + 3.0f }, 7.0f, 7.0f };
            m_rt->FillRoundedRectangle(&grr, gb);
        }
    }

    D2D1_COLOR_F rc = charging ? MakeColor(0.24f, 0.92f, 0.54f, 0.82f * alpha) : SecondaryText(0.65f * alpha);
    if (auto* rb = GetSolidBrush(rc)) {
        m_rt->DrawRoundedRectangle(&srr, rb, 1.5f, nullptr);
        D2D1_ROUNDED_RECT tip = { { sh.right + 1.5f, cy - 3.5f, sh.right + 4.2f, cy + 3.5f }, 1.2f, 1.2f };
        m_rt->FillRoundedRectangle(&tip, rb);
    }
    if (auto* fb = GetSolidBrush(fc)) {
        float iw = (sh.right - sh.left - 5.0f) * ClampF(level, 0.05f, 1.0f);
        D2D1_ROUNDED_RECT fr = { { sh.left + 2.5f, sh.top + 2.5f, sh.left + 2.5f + iw, sh.bottom - 2.5f }, 2.5f, 2.5f };
        m_rt->FillRoundedRectangle(&fr, fb);
    }
    if (charging) {
        if (auto* bb = GetSolidBrush(MakeColor(1.0f, 1.0f, 1.0f, (0.85f + 0.15f * pulse) * alpha))) {
            float bx = cx - 1.0f;
            m_rt->DrawLine({ bx + 1.8f, cy - 5.2f }, { bx - 2.2f, cy + 0.4f }, bb, 1.8f, m_roundStroke.Get());
            m_rt->DrawLine({ bx - 2.2f, cy + 0.4f }, { bx + 1.6f, cy + 0.4f }, bb, 1.8f, m_roundStroke.Get());
            m_rt->DrawLine({ bx + 1.6f, cy + 0.4f }, { bx - 1.8f, cy + 5.2f }, bb, 1.8f, m_roundStroke.Get());
        }
    }
}

void DynamicIslandApp::DrawCircularRing(float cx, float cy, float radius, float frac, const D2D1_COLOR_F& col, float alpha) {
    if (auto* tb = GetSolidBrush(SurfaceFill(0.16f, 0.14f, alpha))) {
        D2D1_ELLIPSE el = { { cx, cy }, radius, radius }; m_rt->DrawEllipse(&el, tb, 2.4f, nullptr);
    }
    float f = ClampF(frac, 0.0f, 0.999f);
    if (f <= 0.01f) return;
    float sA = -kPi * 0.5f, swA = f * 2.0f * kPi, eA = sA + swA;
    ComPtr<ID2D1PathGeometry> arc;
    if (SUCCEEDED(m_d2dFactory->CreatePathGeometry(arc.Put())) && arc) {
        ComPtr<ID2D1GeometrySink> s;
        if (SUCCEEDED(arc->Open(s.Put())) && s) {
            s->BeginFigure({ cx + cosf(sA) * radius, cy + sinf(sA) * radius }, D2D1_FIGURE_BEGIN_HOLLOW);
            D2D1_ARC_SEGMENT seg = { { cx + cosf(eA) * radius, cy + sinf(eA) * radius }, { radius, radius }, 0.0f,
                                     D2D1_SWEEP_DIRECTION_CLOCKWISE, (swA > kPi) ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL };
            s->AddArc(&seg); s->EndFigure(D2D1_FIGURE_END_OPEN); s->Close();
            if (auto* ab = GetSolidBrush(WithAlpha(col, alpha))) {
                m_rt->DrawGeometry(arc.Get(), ab, 2.5f, m_roundStroke.Get());
            }
        }
    }
}

void DynamicIslandApp::DrawTextAligned(const wchar_t* text, IDWriteTextFormat* fmt, const D2D1_RECT_F& rect,
                                       const D2D1_COLOR_F& color, DWRITE_TEXT_ALIGNMENT hAlign) {
    if (!text || !fmt || !m_dwriteFactory) return;
    float w = rect.right - rect.left, h = rect.bottom - rect.top;
    if (w <= 4.0f || h <= 4.0f) return;
    IDWriteTextLayout* layout = GetCachedTextLayout(text, fmt, w, h, hAlign, false);
    if (!layout) return;
    ID2D1SolidColorBrush* b = GetSolidBrush(color);
    if (b) m_rt->DrawTextLayout({ rect.left, rect.top }, layout, b,
                                static_cast<D2D1_DRAW_TEXT_OPTIONS>(D2D1_DRAW_TEXT_OPTIONS_CLIP | 0x00000004));
}

void DynamicIslandApp::DrawTextWrapped(const wchar_t* text, IDWriteTextFormat* fmt, const D2D1_RECT_F& rect,
                                       const D2D1_COLOR_F& color) {
    if (!text || !fmt || !m_dwriteFactory) return;
    float w = rect.right - rect.left, h = rect.bottom - rect.top;
    if (w <= 4.0f || h <= 4.0f) return;
    IDWriteTextLayout* layout = GetCachedTextLayout(text, fmt, w, h, DWRITE_TEXT_ALIGNMENT_LEADING, true);
    if (!layout) return;
    ID2D1SolidColorBrush* b = GetSolidBrush(color);
    if (b) m_rt->DrawTextLayout({ rect.left, rect.top }, layout, b,
                                static_cast<D2D1_DRAW_TEXT_OPTIONS>(D2D1_DRAW_TEXT_OPTIONS_CLIP | 0x00000004));
}

void DynamicIslandApp::DrawKaraokeLine(const wchar_t* text, IDWriteTextFormat* fmt, const D2D1_RECT_F& rect,
                                       float progress01, float alpha) {
    if (!text || !fmt || !m_dwriteFactory) return;
    float w = rect.right - rect.left, h = rect.bottom - rect.top;
    if (w <= 4.0f || h <= 4.0f) return;
    IDWriteTextLayout* layout = GetCachedTextLayout(text, fmt, w, h, DWRITE_TEXT_ALIGNMENT_CENTER, false);
    if (!layout) return;

    DWRITE_TEXT_METRICS metrics = {};
    if (FAILED(layout->GetMetrics(&metrics)) || metrics.widthIncludingTrailingWhitespace < 2.0f) {
        ID2D1SolidColorBrush* fb = GetSolidBrush(PrimaryText(alpha));
        if (fb) m_rt->DrawTextLayout({ rect.left, rect.top }, layout, fb, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        return;
    }

    float textL = rect.left + metrics.left;
    float textR = textL + metrics.widthIncludingTrailingWhitespace;
    float p = ClampF(progress01, 0.0f, 1.0f);
    float softLead = ClampF(p - 0.06f, 0.0f, 1.0f);
    float softTrail = ClampF(p + 0.12f, 0.0f, 1.0f);

    D2D1_COLOR_F sungCol = PrimaryText(1.0f * alpha);
    D2D1_COLOR_F edgeCol = LerpColor(PrimaryText(1.0f * alpha), WithAlpha(m_currAccentA, 1.0f * alpha), 0.30f);
    D2D1_COLOR_F unsungCol = PrimaryText(0.42f * alpha);

    if (!m_karaokeBrush || fabsf(p - m_karaokeP) > 0.005f ||
        !ColorNearlyEq(sungCol, m_karaokeC0) || !ColorNearlyEq(edgeCol, m_karaokeC1) || !ColorNearlyEq(unsungCol, m_karaokeC2)) {
        D2D1_GRADIENT_STOP stops[4] = {
            { 0.0f, sungCol },
            { softLead, sungCol },
            { p, edgeCol },
            { softTrail, unsungCol }
        };
        ComPtr<ID2D1GradientStopCollection> sc;
        m_rt->CreateGradientStopCollection(stops, 4, D2D1_GAMMA_2_2, D2D1_EXTEND_MODE_CLAMP, sc.Put());
        if (!sc) return;
        D2D1_LINEAR_GRADIENT_BRUSH_PROPERTIES lg = { { textL, rect.top }, { textR, rect.top } };
        m_rt->CreateLinearGradientBrush(&lg, nullptr, sc.Get(), m_karaokeBrush.Put());
        m_karaokeP = p; m_karaokeC0 = sungCol; m_karaokeC1 = edgeCol; m_karaokeC2 = unsungCol;
    }
    if (m_karaokeBrush) {
        m_karaokeBrush->SetStartPoint({ textL, rect.top });
        m_karaokeBrush->SetEndPoint({ textR, rect.top });
        m_rt->DrawTextLayout({ rect.left, rect.top }, layout, m_karaokeBrush.Get(), D2D1_DRAW_TEXT_OPTIONS_CLIP);
    }
}

// ============================================================================
// Window Procedure & VSync Loop
// ============================================================================
LRESULT CALLBACK DynamicIslandApp::StaticWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    DynamicIslandApp* app = nullptr;
    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lp);
        app = static_cast<DynamicIslandApp*>(cs->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(app));
        app->m_hwnd = hwnd;
    } else {
        app = reinterpret_cast<DynamicIslandApp*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    }
    return app ? app->HandleMessage(msg, wp, lp) : DefWindowProcW(hwnd, msg, wp, lp);
}

LRESULT DynamicIslandApp::HandleMessage(UINT msg, WPARAM wp, LPARAM lp) {
    // Only mark dirty on messages that can actually change visible state (never WM_WINDOWPOSCHANGED/WM_NCHITTEST/etc.)
    switch (msg) {
        case WM_CHAR:
        case WM_MOUSELEAVE:
        case WM_LBUTTONDOWN:
        case WM_LBUTTONUP:
        case WM_RBUTTONUP:
        case WM_MBUTTONUP:
        case WM_MOUSEWHEEL:
        case WM_CLIPBOARDUPDATE:
        case WM_DROPFILES:
        case WM_DEVICECHANGE:
        case WM_POWERBROADCAST:
        case WM_HOTKEY:
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:
        case WM_APP_RELOAD_SETTINGS:
        case WM_APP_VOLUME_CHANGED:
        case WM_APP_MIC_MUTE_CHANGED:
        case WM_APP_AUDIO_DEVICE_CHANGED:
        case WM_APP_SYS_EVENT:
        case WM_APP_MEDIA_UPDATED:
        case WM_APP_WEATHER_UPDATED:
        case WM_APP_NOTIFICATION:
        case WM_APP_VEIL_UPDATED:
            m_needsRepaint = true;
            break;
        default:
            break;
    }
    switch (msg) {
        case WM_TIMER:
            if (wp == kTimerPastePlain) {
                KillTimer(m_hwnd, kTimerPastePlain);
                if (m_pasteTargetHwnd && GetForegroundWindow() == m_pasteTargetHwnd) {
                    SendCtrlVPasteInput();
                }
                m_pasteTargetHwnd = nullptr;
            }
            return 0;

        case WM_MOUSEACTIVATE:
            if (m_state == IslandState::Expanded &&
                ((m_activeTab == ExpandedTab::Weather && m_weatherCityPickerOpen) ||
                 (m_activeTab == ExpandedTab::System && m_calPopupOpen) ||
                 (m_activeTab == ExpandedTab::Shelf && m_shelfTranslateOpen) ||
                 (m_activeTab == ExpandedTab::Veil && m_veilSearchFocused))) {
                return MA_ACTIVATE;
            }
            return MA_NOACTIVATE;

        case WM_CHAR: {
            if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Veil && m_veilSearchFocused) {
                wchar_t ch = static_cast<wchar_t>(wp);
                if (ch == VK_ESCAPE) {
                    if (!m_veilSearchQuery.empty()) {
                        m_veilSearchQuery.clear();
                        m_veilScrollOffset = 0;
                    } else {
                        SetVeilSearchFocus(false);
                    }
                    return 0;
                }
                if (ch == VK_RETURN) {
                    SetVeilSearchFocus(false);
                    return 0;
                }
                if (ch == VK_BACK) {
                    if (!m_veilSearchQuery.empty()) {
                        m_veilSearchQuery.pop_back();
                        m_veilScrollOffset = 0;
                    }
                    return 0;
                }
                if (ch == 0x16) { // Ctrl+V paste into server search
                    if (OpenClipboard(m_hwnd)) {
                        if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
                            HANDLE hData = GetClipboardData(CF_UNICODETEXT);
                            if (hData) {
                                const wchar_t* ptr = static_cast<const wchar_t*>(GlobalLock(hData));
                                if (ptr) {
                                    std::wstring p = SanitizePlainText(ptr);
                                    for (wchar_t& c : p) if (c == L'\r' || c == L'\n') c = L' ';
                                    m_veilSearchQuery += p;
                                    if (m_veilSearchQuery.size() > 40) m_veilSearchQuery.resize(40);
                                    m_veilScrollOffset = 0;
                                    GlobalUnlock(hData);
                                }
                            }
                        }
                        CloseClipboard();
                    }
                    return 0;
                }
                if (ch >= 0x20 && ch != 0x7F && m_veilSearchQuery.size() < 40) {
                    m_veilSearchQuery.push_back(ch);
                    m_veilScrollOffset = 0;
                }
                return 0;
            }
            if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Shelf &&
                m_shelfTranslateOpen && m_trInputFocused) {
                wchar_t ch = static_cast<wchar_t>(wp);
                if (ch == VK_ESCAPE) {
                    CloseTranslatorModal();
                    return 0;
                }
                if (ch == VK_RETURN) {
                    TriggerTranslateNow();
                    return 0;
                }
                if (ch == VK_BACK) {
                    if (!m_trSourceText.empty()) {
                        m_trSourceText.pop_back();
                        if (m_trSourceText.empty()) { m_trResultText.clear(); m_trLoading = false; m_trDebounce = 0.0f; }
                        else m_trDebounce = 0.45f;
                    }
                    return 0;
                }
                if (ch == 0x16) { // Ctrl+V paste into translator
                    if (OpenClipboard(m_hwnd)) {
                        if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
                            HANDLE hData = GetClipboardData(CF_UNICODETEXT);
                            if (hData) {
                                const wchar_t* ptr = static_cast<const wchar_t*>(GlobalLock(hData));
                                if (ptr) {
                                    std::wstring p = SanitizePlainText(ptr);
                                    for (wchar_t& c : p) if (c == L'\r' || c == L'\n') c = L' ';
                                    m_trSourceText += p;
                                    if (m_trSourceText.size() > 360) m_trSourceText.resize(360);
                                    GlobalUnlock(hData);
                                    m_trDebounce = 0.15f;
                                }
                            }
                        }
                        CloseClipboard();
                    }
                    return 0;
                }
                if (ch >= 0x20 && ch != 0x7F && m_trSourceText.size() < 360) {
                    m_trSourceText.push_back(ch);
                    m_trDebounce = 0.45f;
                }
                return 0;
            }
            if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::System &&
                m_calPopupOpen && m_calInputFocused) {
                wchar_t ch = static_cast<wchar_t>(wp);
                if (ch == VK_ESCAPE) {
                    CloseCalendarPopup();
                    return 0;
                }
                if (ch == VK_RETURN) {
                    std::wstring txt = SanitizePlainText(m_calEvText);
                    if (!txt.empty()) {
                        if (m_prefs.calEvents.size() >= 32) m_prefs.calEvents.erase(m_prefs.calEvents.begin());
                        CalendarEventItem ev;
                        ev.year = m_calViewYear; ev.month = m_calViewMonth; ev.day = m_calSelDay;
                        ev.hour = m_calEvHour; ev.minute = m_calEvMin;
                        ev.text = txt; ev.fired = false;
                        m_prefs.calEvents.push_back(std::move(ev));
                        SaveQuickPrefs(m_prefs);
                        m_calEvText.clear();
                    }
                    return 0;
                }
                if (ch == VK_BACK) {
                    if (!m_calEvText.empty()) m_calEvText.pop_back();
                    return 0;
                }
                if (ch >= 0x20 && ch != 0x7F && m_calEvText.size() < 48) {
                    m_calEvText.push_back(ch);
                }
                return 0;
            }
            if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Weather &&
                m_weatherCityPickerOpen && m_citySearchFocused) {
                wchar_t ch = static_cast<wchar_t>(wp);
                if (ch == VK_ESCAPE) {
                    CloseCityPicker();
                    return 0;
                }
                if (ch == VK_RETURN) {
                    if (!m_citySearchResults.empty()) {
                        AddWeatherCity(m_citySearchResults[0].name);
                        CloseCityPicker();
                    } else if (m_citySearchQuery.size() >= 2) {
                        AddWeatherCity(m_citySearchQuery);
                        CloseCityPicker();
                    }
                    return 0;
                }
                if (ch == VK_BACK) {
                    if (!m_citySearchQuery.empty()) {
                        m_citySearchQuery.pop_back();
                        if (m_citySearchQuery.size() < 2) {
                            m_citySearchResults.clear();
                            m_citySearchLoading = false;
                            m_citySearchDebounce = 0.0f;
                        } else {
                            m_citySearchDebounce = 0.30f;
                        }
                    }
                    return 0;
                }
                if (ch == 0x16) { // Ctrl+V paste into search box
                    if (OpenClipboard(m_hwnd)) {
                        if (IsClipboardFormatAvailable(CF_UNICODETEXT)) {
                            HANDLE hData = GetClipboardData(CF_UNICODETEXT);
                            if (hData) {
                                const wchar_t* ptr = static_cast<const wchar_t*>(GlobalLock(hData));
                                if (ptr) {
                                    std::wstring p = SanitizePlainText(ptr);
                                    for (wchar_t& c : p) if (c == L'\r' || c == L'\n') c = L' ';
                                    m_citySearchQuery += p;
                                    if (m_citySearchQuery.size() > 36) m_citySearchQuery.resize(36);
                                    GlobalUnlock(hData);
                                    m_citySearchDebounce = 0.10f;
                                }
                            }
                        }
                        CloseClipboard();
                    }
                    return 0;
                }
                if (ch >= 0x20 && ch != 0x7F && m_citySearchQuery.size() < 36) {
                    m_citySearchQuery.push_back(ch);
                    if (m_citySearchQuery.size() >= 2) {
                        m_citySearchDebounce = 0.30f;
                    }
                }
                return 0;
            }
            return 0;
        }

        case WM_NCHITTEST: {
            POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
            float dx = static_cast<float>(pt.x - m_winX) / m_totalScale;
            float dy = static_cast<float>(pt.y - m_winY) / m_totalScale;
            return HitTestIsland(dx, dy) ? HTCLIENT : HTTRANSPARENT;
        }

        case WM_MOUSEMOVE: {
            float dx = static_cast<float>(GET_X_LPARAM(lp)) / m_totalScale;
            float dy = static_cast<float>(GET_Y_LPARAM(lp)) / m_totalScale;
            bool wasHov = m_isHovered;
            m_rawMouseDipX = dx; m_rawMouseDipY = dy;
            m_isHovered = HitTestIsland(dx, dy);
            if (m_isHovered || wasHov || m_draggingSlider != 0 || m_drawingShotEdit || m_state == IslandState::Expanded) {
                m_needsRepaint = true;
            }

            m_hoveredSlider = 0;
            m_hoveredMixerIdx = -1;
            if (m_state == IslandState::Expanded && HitTestMainPill(dx, dy)) {
                if (m_activeTab == ExpandedTab::System) {
                    if (dy >= m_pillRect.top + 50.0f && dy < m_pillRect.top + 88.0f) m_hoveredSlider = 1;
                    else if (dy >= m_pillRect.top + 88.0f && dy <= m_pillRect.top + 128.0f) m_hoveredSlider = 2;
                } else if (m_activeTab == ExpandedTab::Audio) {
                    float listTop = m_pillRect.top + 188.0f;
                    if (dy >= listTop && dy < listTop + static_cast<float>(m_appSessions.size()) * 34.0f) {
                        m_hoveredMixerIdx = static_cast<int>((dy - listTop) / 34.0f);
                    }
                }
            }
            if (m_draggingSlider != 0) HandleDragSlider(dx);
            if (m_drawingShotEdit) {
                float rw = m_shotCanvasImgRect.right - m_shotCanvasImgRect.left;
                float rh = m_shotCanvasImgRect.bottom - m_shotCanvasImgRect.top;
                if (rw > 2.0f && rh > 2.0f) {
                    float u = ClampF((dx - m_shotCanvasImgRect.left) / rw, 0.0f, 1.0f);
                    float v = ClampF((dy - m_shotCanvasImgRect.top) / rh, 0.0f, 1.0f);
                    if (m_activeEditOp.tool == ShotEditTool::Pen || m_activeEditOp.tool == ShotEditTool::Marker) {
                        if (m_activeEditOp.pts.empty() ||
                            fabsf(m_activeEditOp.pts.back().x - u) * rw > 2.0f ||
                            fabsf(m_activeEditOp.pts.back().y - v) * rh > 2.0f) {
                            m_activeEditOp.pts.push_back({ u, v });
                        }
                    } else {
                        m_activeEditOp.x1 = u;
                        m_activeEditOp.y1 = v;
                    }
                }
            }

            if (!m_trackingMouse) {
                TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, m_hwnd, 0 };
                if (TrackMouseEvent(&tme)) m_trackingMouse = true;
            }
            return 0;
        }

        case WM_MOUSELEAVE:
            m_trackingMouse = false; m_isHovered = false; m_hoveredSlider = 0; m_hoveredMixerIdx = -1;
            if (m_draggingSlider == 0) m_isPressed = false;
            return 0;

        case WM_LBUTTONDOWN: {
            float dx = static_cast<float>(GET_X_LPARAM(lp)) / m_totalScale;
            float dy = static_cast<float>(GET_Y_LPARAM(lp)) / m_totalScale;
            m_isPressed = true; m_draggingSlider = 0;

            if (m_state == IslandState::Expanded) {
                if (m_activeTab == ExpandedTab::System) {
                    float barL = m_pillRect.left + 58.0f, barR = m_pillRect.right - 64.0f;
                    if (dx >= barL && dx <= barR) {
                        if (fabsf(dy - (m_pillRect.top + 70.0f)) <= 16.0f) { m_draggingSlider = 1; HandleDragSlider(dx); }
                        else if (m_brightnessSupported && fabsf(dy - (m_pillRect.top + 106.0f)) <= 16.0f) { m_draggingSlider = 2; HandleDragSlider(dx); }
                    }
                } else if (m_activeTab == ExpandedTab::Audio) {
                    float mBarL = m_pillRect.left + 182.0f, mBarR = m_pillRect.right - 70.0f;
                    float listTop = m_pillRect.top + 188.0f;
                    if (dx >= mBarL && dx <= mBarR && dy >= listTop && dy < listTop + static_cast<float>(m_appSessions.size()) * 34.0f) {
                        int idx = static_cast<int>((dy - listTop) / 34.0f);
                        if (idx >= 0 && idx < static_cast<int>(m_appSessions.size())) {
                            m_draggingSlider = 10 + idx;
                            HandleDragSlider(dx);
                        }
                    }
                } else if (m_activeTab == ExpandedTab::Media && !m_showLyricsMode && m_mediaSnap.hasSession && m_mediaSnap.durationSec > 1.0) {
                    float trL = m_pillRect.left + 52.0f, trR = m_pillRect.right - 52.0f;
                    if (dx >= trL && dx <= trR && fabsf(dy - (m_pillRect.top + 128.0f)) <= 14.0f) {
                        m_draggingSlider = 3;
                        HandleDragSlider(dx);
                    }
                } else if (m_activeTab == ExpandedTab::Shelf && m_shelfShotMode && !m_shotHistory.empty() && !m_shotBlurMenuOpen) {
                    float rw = m_shotCanvasImgRect.right - m_shotCanvasImgRect.left;
                    float rh = m_shotCanvasImgRect.bottom - m_shotCanvasImgRect.top;
                    if (rw > 2.0f && rh > 2.0f &&
                        dx >= m_shotCanvasImgRect.left && dx <= m_shotCanvasImgRect.right &&
                        dy >= m_shotCanvasImgRect.top && dy <= m_shotCanvasImgRect.bottom) {
                        float u = ClampF((dx - m_shotCanvasImgRect.left) / rw, 0.0f, 1.0f);
                        float v = ClampF((dy - m_shotCanvasImgRect.top) / rh, 0.0f, 1.0f);
                        m_drawingShotEdit = true;
                        m_activeEditOp = {};
                        m_activeEditOp.tool = m_shotTool;
                        m_activeEditOp.blurMode = m_shotBlurMode;
                        m_activeEditOp.color = kShotEditorColors[m_shotColorIdx % 6];
                        m_activeEditOp.thickness = kShotEditorThicks[m_shotThickIdx % 3];
                        m_activeEditOp.x0 = m_activeEditOp.x1 = u;
                        m_activeEditOp.y0 = m_activeEditOp.y1 = v;
                        if (m_shotTool == ShotEditTool::Pen || m_shotTool == ShotEditTool::Marker) {
                            m_activeEditOp.pts.push_back({ u, v });
                        }
                    }
                }
            }
            SetCapture(m_hwnd);
            return 0;
        }

        case WM_LBUTTONUP: {
            float dx = static_cast<float>(GET_X_LPARAM(lp)) / m_totalScale;
            float dy = static_cast<float>(GET_Y_LPARAM(lp)) / m_totalScale;
            bool wasP = m_isPressed, wasD = (m_draggingSlider != 0) || m_drawingShotEdit;
            if (m_drawingShotEdit) {
                m_drawingShotEdit = false;
                bool validOp = false;
                if (m_activeEditOp.tool == ShotEditTool::Pen || m_activeEditOp.tool == ShotEditTool::Marker) {
                    validOp = !m_activeEditOp.pts.empty();
                } else {
                    validOp = (fabsf(m_activeEditOp.x1 - m_activeEditOp.x0) > 0.005f || fabsf(m_activeEditOp.y1 - m_activeEditOp.y0) > 0.005f);
                }
                if (validOp) m_shotEditOps.push_back(std::move(m_activeEditOp));
            }
            m_isPressed = false; m_draggingSlider = 0;
            if (GetCapture() == m_hwnd) ReleaseCapture();
            if (wasP && !wasD && HitTestIsland(dx, dy)) HandleLeftClick(dx, dy);
            return 0;
        }

        case WM_RBUTTONUP: {
            float dx = static_cast<float>(GET_X_LPARAM(lp)) / m_totalScale;
            float dy = static_cast<float>(GET_Y_LPARAM(lp)) / m_totalScale;
            if (HitTestIsland(dx, dy)) HandleRightClick();
            return 0;
        }

        case WM_MBUTTONUP: {
            float dx = static_cast<float>(GET_X_LPARAM(lp)) / m_totalScale;
            float dy = static_cast<float>(GET_Y_LPARAM(lp)) / m_totalScale;
            if (HitTestIsland(dx, dy) && m_mediaSnap.hasSession) {
                g_pendingMediaCmd.store(MCMD_PLAY_PAUSE);
                WakeMediaThread();
                m_mediaSnap.isPlaying = !m_mediaSnap.isPlaying;
                m_springArtScale.velocity += m_mediaSnap.isPlaying ? 3.2f : -2.6f;
                m_springW.velocity += 65.0f;
            }
            return 0;
        }

        case WM_MOUSEWHEEL: {
            POINT pt = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };
            float dx = static_cast<float>(pt.x - m_winX) / m_totalScale;
            float dy = static_cast<float>(pt.y - m_winY) / m_totalScale;
            m_rawMouseDipX = dx;
            m_rawMouseDipY = dy;
            if (m_state == IslandState::Expanded && HitTestMainPill(dx, dy)) {
                m_hoveredMixerIdx = -1;
                if (m_activeTab == ExpandedTab::System) {
                    if (dy >= m_pillRect.top + 50.0f && dy < m_pillRect.top + 88.0f) m_hoveredSlider = 1;
                    else if (dy >= m_pillRect.top + 88.0f && dy <= m_pillRect.top + 128.0f) m_hoveredSlider = 2;
                    else m_hoveredSlider = 0;
                } else if (m_activeTab == ExpandedTab::Audio) {
                    m_hoveredSlider = 0;
                    float listTop = m_pillRect.top + 188.0f;
                    if (dy >= listTop && dy < listTop + static_cast<float>(m_appSessions.size()) * 34.0f) {
                        m_hoveredMixerIdx = static_cast<int>((dy - listTop) / 34.0f);
                    }
                }
            }
            WORD ks = GET_KEYSTATE_WPARAM(wp);
            HandleMouseWheel(GET_WHEEL_DELTA_WPARAM(wp), (ks & MK_CONTROL) != 0, (ks & MK_SHIFT) != 0);
            return 0;
        }

        case WM_CLIPBOARDUPDATE: HandleClipboardUpdate(); return 0;
        case WM_DROPFILES:       HandleDropFiles(reinterpret_cast<HDROP>(wp)); return 0;
        case WM_DEVICECHANGE:    HandleDeviceChange(wp, lp); return TRUE;
        case WM_POWERBROADCAST:  HandlePowerBroadcast(wp); return TRUE;

        case WM_APP_VOLUME_CHANGED: {
            float nv = ClampF(static_cast<float>(wp) / 1000.0f, 0.0f, 1.0f);
            bool nm = (lp != 0);
            bool ch = (fabsf(nv - m_volume) > 0.004f || nm != m_volumeMuted);
            m_volume = nv; m_volumeMuted = nm;
            if (ch && m_audioInitialized && m_cfg.enableVolumeHud) {
                if (m_state == IslandState::Expanded) {
                    m_sideHudIsBrightness = false;
                    m_sideHudTimer = 1.9f;
                } else {
                    SetState(IslandState::VolumeHud, 2.3f, false);
                }
            }
            return 0;
        }
        case WM_APP_MIC_MUTE_CHANGED:     m_micMuted = (lp != 0); return 0;
        case WM_APP_AUDIO_DEVICE_CHANGED: RebindAudioEndpoints(); return 0;
        case WM_APP_SYS_EVENT:            HandleSystemEvent(wp, lp); return 0;
        case WM_APP_MEDIA_UPDATED:        HandleMediaUpdated(wp != 0); return 0;
        case WM_APP_WEATHER_UPDATED: {
            std::lock_guard<std::mutex> lk(g_weatherMutex);
            m_weatherSnap = g_weather;
            return 0;
        }
        case WM_APP_VEIL_UPDATED: {
            {
                std::lock_guard<std::mutex> lk(g_veilMutex);
                m_veilSnap = g_veil;
            }
            if (m_veilSubFilterIdx >= static_cast<int>(m_veilSnap.subscriptions.size())) {
                m_veilSubFilterIdx = -1;
            }
            auto filtered = GetFilteredVeilServers();
            int maxScroll = std::max<int>(0, static_cast<int>(filtered.size()) - 12);
            if (m_veilScrollOffset > maxScroll) m_veilScrollOffset = maxScroll;
            if (m_veilScrollOffset < 0) m_veilScrollOffset = 0;

            if (wp != 0 && m_state != IslandState::Expanded && !m_colorPickerActive) {
                m_veilToastConnected = m_veilSnap.connected;
                if (m_veilSnap.connected) {
                    m_veilToastTitle = LText(L"Veil VPN Connected", L"Veil VPN подключён");
                    if (m_veilSnap.hasActiveServer) {
                        std::wstring sub = m_veilSnap.activeServer.displayName;
                        if (m_veilSnap.activeServer.pingMs >= 0) {
                            wchar_t pb[24]; swprintf_s(pb, LText(L" • %d ms", L" • %d мс"), m_veilSnap.activeServer.pingMs);
                            sub += pb;
                        }
                        m_veilToastSub = sub;
                    } else {
                        m_veilToastSub = m_veilSnap.modeValue;
                    }
                } else {
                    m_veilToastTitle = LText(L"Veil VPN Disconnected", L"Veil VPN отключён");
                    m_veilToastSub = m_veilSnap.trafficBlocked ? LText(L"Kill Switch active", L"Kill Switch активен") : LText(L"Direct connection", L"Прямое соединение");
                }
                m_shimmerPhase = 0.0f;
                SetState(IslandState::VeilToast, 3.4f, true);
            }
            return 0;
        }
        case WM_HOTKEY: {
            if (wp == 101) {
                // Alt+Shift+E -> Open latest screenshot directly in Editor (or Shelf if none)
                m_activeTab = ExpandedTab::Shelf;
                m_shotBlurMenuOpen = false;
                if (!m_shotHistory.empty()) {
                    m_selectedShotIdx = 0;
                    m_shotEditOps.clear();
                    m_drawingShotEdit = false;
                    m_shelfShotMode = true;
                } else {
                    m_shelfShotMode = false;
                }
                SetState(IslandState::Expanded, 0.0f, true);
            } else if (wp == 102) {
                // Alt+Shift+S -> Toggle Shelf tab
                if (m_state == IslandState::Expanded && m_activeTab == ExpandedTab::Shelf && !m_shelfShotMode) {
                    SetState(IslandState::Idle, 0.0f, true);
                } else {
                    m_activeTab = ExpandedTab::Shelf;
                    m_shelfShotMode = false;
                    m_shotBlurMenuOpen = false;
                    SetState(IslandState::Expanded, 0.0f, true);
                }
            } else if (wp == 103) {
                // Alt+Space -> Toggle Dynamic Island Expanded / Idle
                if (m_state == IslandState::Expanded) {
                    SetState(IslandState::Idle, 0.0f, true);
                } else {
                    if (m_prefs.defaultToSystemTab && IsTabVisible(static_cast<int>(ExpandedTab::System))) {
                        m_activeTab = ExpandedTab::System;
                        m_prevTab = ExpandedTab::System;
                        m_springTabAnim.Snap(1.0f);
                    } else if (m_activeTab != ExpandedTab::Settings && !IsTabVisible(static_cast<int>(m_activeTab))) {
                        m_activeTab = GetFirstVisibleTab();
                    }
                    SetState(IslandState::Expanded, 0.0f, true);
                }
            }
            return 0;
        }
        case WM_APP_NOTIFICATION: {
            ToastNotificationData incoming;
            {
                std::lock_guard<std::mutex> lk(g_notifMutex);
                incoming = g_lastNotif;
            }
            // Filter out Windows system toasts that duplicate our native Smart OS Toasts
            // (Snipping Tool, USB AutoPlay/Eject, Device Setup, Bluetooth, Battery)
            auto toLowerStr = [](const std::wstring& s) -> std::wstring {
                std::wstring out = s;
                CharLowerBuffW(out.data(), static_cast<DWORD>(out.size()));
                return out;
            };
            std::wstring appLow = toLowerStr(incoming.appName);
            std::wstring allLow = toLowerStr(incoming.appName + L" " + incoming.title + L" " + incoming.body);
            auto appHas = [&](const wchar_t* kw) -> bool {
                return appLow.find(kw) != std::wstring::npos;
            };
            auto hasSub = [&](const wchar_t* kw) -> bool {
                return allLow.find(kw) != std::wstring::npos;
            };
            // Restrict duplicate system-toast suppression to Windows system senders so 3rd-party messages are never dropped
            bool isSystemSender =
                appHas(L"windows") || appHas(L"параметры") || appHas(L"settings") ||
                appHas(L"автозапуск") || appHas(L"autoplay") || appHas(L"ножниц") ||
                appHas(L"snipping") || appHas(L"проводник") || appHas(L"explorer") ||
                appHas(L"система") || appHas(L"system") || appHas(L"bluetooth") ||
                appHas(L"уведомление") || appHas(L"notification");
            bool isDupSysToast = isSystemSender && (
                hasSub(L"ножниц") || hasSub(L"snipping") || hasSub(L"снимок экрана") || hasSub(L"screenshot") ||
                hasSub(L"автозапуск") || hasSub(L"autoplay") || hasSub(L"выберите действие") ||
                hasSub(L"съёмн") || hasSub(L"съемн") || hasSub(L"removable") ||
                hasSub(L"безопасное извлечение") || hasSub(L"безопасно извлеч") || hasSub(L"safely remove") ||
                hasSub(L"настройка устройства") || hasSub(L"setting up a device") ||
                hasSub(L"устройство готово") || hasSub(L"device is ready") ||
                hasSub(L"usb-накопител") || hasSub(L"usb-устройств") || hasSub(L"usb device") ||
                hasSub(L"bluetooth") ||
                hasSub(L"низкий заряд") || hasSub(L"low battery") || hasSub(L"экономия заряда") || hasSub(L"battery saver"));
            if (isDupSysToast) {
                return 0;
            }
            SYSTEMTIME nst = {};
            GetLocalTime(&nst);
            wchar_t ntBuf[16];
            swprintf_s(ntBuf, L"%02u:%02u", nst.wHour, nst.wMinute);
            incoming.timeLabel = ntBuf;
            m_notifData = incoming;

            // Save to Notification History on Shelf (deduplicated, up to 10 items)
            bool dup = !m_notifHistory.empty() &&
                       m_notifHistory.front().appName == incoming.appName &&
                       m_notifHistory.front().title == incoming.title &&
                       m_notifHistory.front().body == incoming.body;
            if (!dup) {
                m_notifHistory.push_front(incoming);
                while (m_notifHistory.size() > 10) m_notifHistory.pop_back();
            }

            // Never override active interactive Smart OS Toasts (USB, Bluetooth, Battery, Screenshot, Download, Timer)
            bool smartToastActive =
                m_state == IslandState::UsbToast ||
                m_state == IslandState::BluetoothToast ||
                m_state == IslandState::BatteryToast ||
                m_state == IslandState::ScreenshotToast ||
                m_state == IslandState::DownloadToast ||
                m_state == IslandState::TimerDoneToast ||
                m_state == IslandState::CalendarEventToast ||
                m_state == IslandState::VeilToast;

            if (m_cfg.enableNotifications && m_state != IslandState::Expanded && !m_colorPickerActive && !smartToastActive) {
                m_shimmerPhase = 0.0f;
                float dur = ClampF(static_cast<float>(m_prefs.notifDurationSec), 2.0f, 15.0f);
                SetState(IslandState::NotificationToast, dur, true);
            }
            return 0;
        }
        case WM_DISPLAYCHANGE:
        case WM_DPICHANGED:          UpdateWindowPositionAndDpi(); return 0;
        case WM_APP_RELOAD_SETTINGS: ApplySettings(); return 0;
        case WM_CLOSE:               DestroyWindow(m_hwnd); return 0;
        case WM_DESTROY:             g_overlayHwnd.store(nullptr); PostQuitMessage(0); return 0;
        default:                     return DefWindowProcW(m_hwnd, msg, wp, lp);
    }
}

void DynamicIslandApp::RunMessageLoop() {
    MSG msg = {};
    DWORD lastRenderTick = GetTickCount();

    while (!g_stopRequested.load()) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) return;
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        if (g_stopRequested.load()) break;

        DWORD frameInterval = GetDesiredFrameIntervalMs();
        if (frameInterval == 0) {
            LARGE_INTEGER tBefore = {}, tAfter = {};
            QueryPerformanceCounter(&tBefore);
            if (FAILED(DwmFlush())) {
                if (WaitStopMs(16)) break;
            } else {
                // Guard against DwmFlush returning immediately when display is off or session locked
                QueryPerformanceCounter(&tAfter);
                double elapsedMs = (m_qpcFreq.QuadPart > 0)
                    ? (static_cast<double>(tAfter.QuadPart - tBefore.QuadPart) * 1000.0 / static_cast<double>(m_qpcFreq.QuadPart))
                    : 16.0;
                if (elapsedMs < 2.0) {
                    if (WaitStopMs(12)) break;
                }
            }
        } else {
            DWORD waitMs = frameInterval;
            if (waitMs == INFINITE) {
                waitMs = 1000;
                if (m_state == IslandState::Expanded) {
                    waitMs = (m_prefs.closeOnOutsideClick || m_activeTab == ExpandedTab::Audio ||
                              m_activeTab == ExpandedTab::Monitor || m_activeTab == ExpandedTab::Veil) ? 80 : 500;
                } else if (m_isFullscreenHidden || !m_prefs.alwaysOnTop) {
                    waitMs = 150;
                } else if (m_timerRunning || m_dlActive) {
                    waitMs = 500;
                }
            } else {
                DWORD sinceLast = GetTickCount() - lastRenderTick;
                waitMs = (sinceLast < frameInterval) ? (frameInterval - sinceLast) : 1;
            }

            HANDLE stopH = g_stopEvent;
            DWORD waitCount = stopH ? 1u : 0u;
            DWORD wr = MsgWaitForMultipleObjects(waitCount, &stopH, FALSE, waitMs, QS_ALLINPUT);
            if (g_stopRequested.load() || (waitCount > 0 && wr == WAIT_OBJECT_0)) break;

            while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
                if (msg.message == WM_QUIT) return;
                TranslateMessage(&msg);
                DispatchMessageW(&msg);
            }
            if (g_stopRequested.load()) break;
        }

        LARGE_INTEGER now = {};
        QueryPerformanceCounter(&now);
        float dt = static_cast<float>(now.QuadPart - m_lastFrameTime.QuadPart) / static_cast<float>(m_qpcFreq.QuadPart);
        m_lastFrameTime = now;
        dt = ClampF(dt, 0.001f, 1.5f);

        bool wasHidden = m_isFullscreenHidden;
        bool wasPeek = m_topEdgePeekActive;
        UpdatePhysics(dt);

        DWORD nowTick = GetTickCount();
        DWORD nextInterval = GetDesiredFrameIntervalMs();
        bool timedDue = (nextInterval != INFINITE) &&
                        ((nextInterval == 0) || (nowTick - lastRenderTick >= nextInterval));
        bool periodicDue = (!IsIslandCompletelyHidden() && (nowTick - lastRenderTick >= 950));
        bool shouldDraw = m_needsRepaint || m_deviceLost || timedDue ||
                          (wasHidden != m_isFullscreenHidden) || (wasPeek != m_topEdgePeekActive) || periodicDue;

        if (shouldDraw) {
            if (m_deviceLost) {
                if (nowTick - m_deviceLostRetryTick < 500) continue;
                m_deviceLostRetryTick = nowTick;
                ReleaseD2DResources();
                if (InitD2DResources() && RecreateBackBuffer()) {
                    m_deviceLost = false;
                    RebuildAlbumArtBitmap();
                    RebuildShotBitmaps();
                } else {
                    static DWORD s_lastLostLogTick = 0;
                    if (nowTick - s_lastLostLogTick > 5000) {
                        s_lastLostLogTick = nowTick;
                        Wh_Log(L"Dynamic Island: D2D recovery failed, retrying...");
                    }
                    continue;
                }
            }
            m_needsRepaint = false;
            lastRenderTick = nowTick;
            RenderFrame();
            if (!m_deviceLost) {
                PresentFrame();
            }
        }
    }
}

void DynamicIslandApp::Shutdown() {
    if (m_caffeineOn) {
        SetThreadExecutionState(ES_CONTINUOUS);
        m_caffeineOn = false;
    }
    ReleaseAudioEndpoints();
    if (m_hwnd && IsWindow(m_hwnd)) {
        KillTimer(m_hwnd, kTimerPastePlain);
        UnregisterHotKey(m_hwnd, 101);
        UnregisterHotKey(m_hwnd, 102);
        UnregisterHotKey(m_hwnd, 103);
        RemoveClipboardFormatListener(m_hwnd);
        DestroyWindow(m_hwnd);
    }
    m_hwnd = nullptr;
    g_overlayHwnd.store(nullptr);
    ReleaseD2DResources();
}

DWORD WINAPI OverlayWorkerThread(LPVOID) {
    HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    {
        DynamicIslandApp app;
        if (app.Init()) app.RunMessageLoop();
        app.Shutdown();
    }
    if (SUCCEEDED(comHr)) CoUninitialize();
    return 0;
}

} // namespace

// ============================================================================
// Windhawk Tool Mod Callbacks
// ============================================================================
BOOL WhTool_ModInit() {
    Wh_Log(L"Dynamic Island Complete Edition (v%s) initializing...", WH_MOD_VERSION);

    LoadSettingsFromWindhawk();
    g_stopRequested.store(false);
    g_btRescanRequested.store(false);
    g_diskRescanRequested.store(false);
    g_pendingBrightnessSet.store(-1);
    g_pendingMediaCmd.store(MCMD_NONE);
    g_pendingMediaSeekSec.store(-1);
    g_weatherRefreshRequested.store(false);
    g_weatherProviderOverride.store(-1);
    g_loopbackReinitRequested.store(false);
    g_veilFastPoll.store(false);
    g_veilRefreshNow.store(true);

    g_stopEvent          = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_bgTaskWakeEvent    = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_localTaskWakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_veilWakeEvent      = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_mediaWakeEvent     = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_weatherWakeEvent   = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    g_sysWakeEvent       = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (!g_stopEvent || !g_bgTaskWakeEvent || !g_localTaskWakeEvent || !g_veilWakeEvent ||
        !g_mediaWakeEvent || !g_weatherWakeEvent || !g_sysWakeEvent) {
        if (g_stopEvent) { CloseHandle(g_stopEvent); g_stopEvent = nullptr; }
        if (g_bgTaskWakeEvent) { CloseHandle(g_bgTaskWakeEvent); g_bgTaskWakeEvent = nullptr; }
        if (g_localTaskWakeEvent) { CloseHandle(g_localTaskWakeEvent); g_localTaskWakeEvent = nullptr; }
        if (g_veilWakeEvent) { CloseHandle(g_veilWakeEvent); g_veilWakeEvent = nullptr; }
        if (g_mediaWakeEvent) { CloseHandle(g_mediaWakeEvent); g_mediaWakeEvent = nullptr; }
        if (g_weatherWakeEvent) { CloseHandle(g_weatherWakeEvent); g_weatherWakeEvent = nullptr; }
        if (g_sysWakeEvent) { CloseHandle(g_sysWakeEvent); g_sysWakeEvent = nullptr; }
        return FALSE;
    }

    g_workerThread = CreateThread(nullptr, 0, OverlayWorkerThread, nullptr, 0, nullptr);
    if (!g_workerThread) {
        CloseHandle(g_stopEvent); g_stopEvent = nullptr;
        CloseHandle(g_bgTaskWakeEvent); g_bgTaskWakeEvent = nullptr;
        CloseHandle(g_localTaskWakeEvent); g_localTaskWakeEvent = nullptr;
        CloseHandle(g_veilWakeEvent); g_veilWakeEvent = nullptr;
        CloseHandle(g_mediaWakeEvent); g_mediaWakeEvent = nullptr;
        CloseHandle(g_weatherWakeEvent); g_weatherWakeEvent = nullptr;
        CloseHandle(g_sysWakeEvent); g_sysWakeEvent = nullptr;
        return FALSE;
    }

    g_bgTaskThread     = CreateThread(nullptr, 0, BgTaskWorkerThreadProc, nullptr, 0, nullptr);
    g_localTaskThread  = CreateThread(nullptr, 0, LocalTaskWorkerThreadProc, nullptr, 0, nullptr);
    g_sysMonitorThread = CreateThread(nullptr, 0, SystemMonitorThreadProc, nullptr, 0, nullptr);
    g_mediaThread      = CreateThread(nullptr, 0, MediaMonitorThreadProc, nullptr, 0, nullptr);
    g_loopbackThread   = CreateThread(nullptr, 0, AudioLoopbackThreadProc, nullptr, 0, nullptr);
    g_weatherThread    = CreateThread(nullptr, 0, WeatherThreadProc, nullptr, 0, nullptr);
    g_notifThread      = CreateThread(nullptr, 0, NotificationMonitorThreadProc, nullptr, 0, nullptr);
    g_veilThread       = CreateThread(nullptr, 0, VeilMonitorThreadProc, nullptr, 0, nullptr);
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    LoadSettingsFromWindhawk();
    if (g_veilWakeEvent) SetEvent(g_veilWakeEvent);
    if (g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
    if (g_weatherWakeEvent) SetEvent(g_weatherWakeEvent);
    if (g_sysWakeEvent) SetEvent(g_sysWakeEvent);
    HWND hwnd = g_overlayHwnd.load();
    if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_APP_RELOAD_SETTINGS, 0, 0);
}

void WhTool_ModUninit() {
    Wh_Log(L"Dynamic Island uninitializing...");
    g_stopRequested.store(true);
    if (g_stopEvent) SetEvent(g_stopEvent);
    if (g_bgTaskWakeEvent) SetEvent(g_bgTaskWakeEvent);
    if (g_localTaskWakeEvent) SetEvent(g_localTaskWakeEvent);
    if (g_veilWakeEvent) SetEvent(g_veilWakeEvent);
    if (g_mediaWakeEvent) SetEvent(g_mediaWakeEvent);
    if (g_weatherWakeEvent) SetEvent(g_weatherWakeEvent);
    if (g_sysWakeEvent) SetEvent(g_sysWakeEvent);
    CancelAllActiveHttpSessions();

    HWND hwnd = g_overlayHwnd.load();
    if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_CLOSE, 0, 0);

    auto joinThread = [](HANDLE& h) {
        if (h) {
            WaitForSingleObject(h, INFINITE);
            CloseHandle(h);
            h = nullptr;
        }
    };
    joinThread(g_workerThread);
    joinThread(g_bgTaskThread);
    joinThread(g_localTaskThread);
    joinThread(g_loopbackThread);
    joinThread(g_sysMonitorThread);
    joinThread(g_mediaThread);
    joinThread(g_weatherThread);
    joinThread(g_notifThread);
    joinThread(g_veilThread);

    UnregisterClassW(kWindowClassName, GetModModuleHandle());
    CleanupModTempDir();

    if (g_sysWakeEvent) { CloseHandle(g_sysWakeEvent); g_sysWakeEvent = nullptr; }
    if (g_weatherWakeEvent) { CloseHandle(g_weatherWakeEvent); g_weatherWakeEvent = nullptr; }
    if (g_mediaWakeEvent) { CloseHandle(g_mediaWakeEvent); g_mediaWakeEvent = nullptr; }
    if (g_veilWakeEvent) { CloseHandle(g_veilWakeEvent); g_veilWakeEvent = nullptr; }
    if (g_localTaskWakeEvent) { CloseHandle(g_localTaskWakeEvent); g_localTaskWakeEvent = nullptr; }
    if (g_bgTaskWakeEvent) { CloseHandle(g_bgTaskWakeEvent); g_bgTaskWakeEvent = nullptr; }
    if (g_stopEvent) { CloseHandle(g_stopEvent); g_stopEvent = nullptr; }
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

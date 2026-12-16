// ==WindhawkMod==
// @id              zoneshift
// @name            ZoneShift - Per-App Timezone Spoofer
// @description     Spoof timezone and local time for Wallpaper Engine without altering your Windows PC clock.
// @version         1.0.1
// @author          Dev-StudioCode
// @github          https://github.com/Dev-StudioCode
// @homepage        https://github.com/Dev-StudioCode/ZoneShift
// @include         wallpaper32.exe
// @include         wallpaper64.exe
// @include         webwallpaper32.exe
// @include         webwallpaper64.exe
// @include         edgewallpaper32.exe
// @include         edgewallpaper64.exe
// @include         ui32.exe
// @include         wallpaperui.exe
// @compilerOptions -ladvapi32 -luser32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# ZoneShift - Per-App Timezone Spoofer for Wallpaper Engine

**ZoneShift** is a lightweight, high-performance Windhawk mod tailored specifically for **Wallpaper Engine**. It spoofs the time zone, local clock, and daylight cycles for your desktop wallpapers without altering your Windows PC clock or affecting any other running application.

---

### Why ZoneShift for Wallpaper Engine?

Wallpaper Engine wallpapers frequently feature live clocks, world time dashboards, and dynamic day/night cycles:

1. **Live Web Wallpapers (Chromium / CEF)**:
   - Web-based clock wallpapers display the local time of Tokyo, London, New York, or any global city of your choice.
   - Your Windows taskbar clock stays on your real local time while your desktop wallpaper displays your favorite aesthetic timezone.

2. **Scene Wallpapers (DirectX 2D / 3D)**:
   - Scene wallpapers with dynamic solar cycles, sun/moon trajectories, and morning/evening lighting adjust to the spoofed timezone in real time.

3. **Edge WebView Wallpapers**:
   - Seamlessly hooks modern Edge WebView2 wallpaper hosts (`edgewallpaper32.exe` / `edgewallpaper64.exe`).

4. **Zero Impact on Everyday Applications**:
   - By default, ZoneShift hooks **only** Wallpaper Engine processes. Your web browsers, Discord, Slack, work software, and system services remain 100% untouched.

---

### Usage & Safety Notes

- **Default Process Isolation**:
  ZoneShift targets only Wallpaper Engine executables out of the box:
  `wallpaper32.exe`, `wallpaper64.exe`, `webwallpaper32.exe`, `webwallpaper64.exe`, `edgewallpaper32.exe`, `edgewallpaper64.exe`, `ui32.exe`, and `wallpaperui.exe`.

- **Optional: Adding Other Applications**:
  If you ever wish to spoof the timezone for another specific application:
  1. Open the **Windhawk UI** -> click **ZoneShift**.
  2. Navigate to **Details** -> **Advanced** tab.
  3. Under **Process inclusion list**, add the executable name (e.g. `yourapp.exe`).
  4. Click **Save**.
  *(To keep other apps safe, do not add everyday browsers or communication apps unless you specifically require them to be spoofed).*

- **Web Wallpapers and Time Shifting**:
  Chromium/CEF web wallpapers evaluate local time via ICU using the spoofed `TimeZoneKeyName` and UTC time. To apply an artificial minute offset in web wallpapers, enable `Shift UTC Time`.

- **UTC Time Shifting Caution**:
  `Shift UTC Time` alters `GetSystemTime`. If you have manually added web browsers to the inclusion list, shifting UTC time by more than a few minutes may cause HTTPS certificate verification errors, expired session cookies, or invalid two-factor authentication (TOTP) codes. Keep this option disabled unless needed for web wallpapers.

---

### How It Works

ZoneShift intercepts all time query layers at the process level:
- **`GetDynamicTimeZoneInformation` & `GetTimeZoneInformation`**: Used by Chromium, CEF, and ICU to resolve IANA and Windows timezones.
- **`GetLocalTime`**: Native Win32 API called by DirectX scene wallpapers and desktop widgets.
- **`SystemTimeToTzSpecificLocalTime[Ex]` / `TzSpecificLocalTimeToSystemTime[Ex]`**: Local-to-UTC and UTC-to-local conversions with full dynamic Daylight Saving Time (DST) support.
- **`FileTimeToLocalFileTime` / `LocalFileTimeToFileTime`**: File timestamp and duration conversions matching Windows 64-bit bias semantics.
- **`NtQuerySystemInformation` (`SystemTimeOfDayInformation`)**: Low-level NT kernel time-of-day bias.
- **`RegQueryValueExW`**: Intercepts `TimeZoneKeyName` and `ActiveTimeBias` registry lookups.
- **Windows ICU Integration**: Automatically maps any IANA identifier (e.g. `Asia/Tokyo`, `Europe/London`, `America/New_York`) to Windows standard time zones using `icu.dll`.

---

### Source Code & Support

Source code, issue tracker, and documentation:
[GitHub Repository](https://github.com/Dev-StudioCode/ZoneShift)
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- targetTimezone: Tokyo Standard Time
  $name: Target Time Zone
  $description: 'Select the spoofed time zone. Popular presets are provided. Choose "Custom" to enter any Windows or IANA time zone below.'
  $options:
    - Tokyo Standard Time: 'Tokyo, Japan (UTC+09:00)'
    - GMT Standard Time: 'London, UK (GMT / BST, UTC+00:00 / UTC+01:00)'
    - UTC: 'UTC (Coordinated Universal Time, UTC+00:00)'
    - W. Europe Standard Time: 'Berlin, Paris, Rome, Madrid (CET / CEST, UTC+01:00 / UTC+02:00)'
    - Eastern Standard Time: 'New York, Toronto (US Eastern, UTC-05:00 / UTC-04:00)'
    - Central Standard Time: 'Chicago, Dallas (US Central, UTC-06:00 / UTC-05:00)'
    - Mountain Standard Time: 'Denver (US Mountain, UTC-07:00 / UTC-06:00)'
    - Pacific Standard Time: 'Los Angeles, Seattle (US Pacific, UTC-08:00 / UTC-07:00)'
    - Hawaiian Standard Time: 'Honolulu, Hawaii (UTC-10:00)'
    - India Standard Time: 'New Delhi, Mumbai, Kolkata (IST, UTC+05:30)'
    - China Standard Time: 'Beijing, Shanghai, Hong Kong (UTC+08:00)'
    - Singapore Standard Time: 'Singapore (UTC+08:00)'
    - Korea Standard Time: 'Seoul, South Korea (UTC+09:00)'
    - AUS Eastern Standard Time: 'Sydney, Melbourne (AEST / AEDT, UTC+10:00 / UTC+11:00)'
    - New Zealand Standard Time: 'Auckland, Wellington (NZST / NZDT, UTC+12:00 / UTC+13:00)'
    - Arabian Standard Time: 'Dubai, Abu Dhabi (UTC+04:00)'
    - Custom: 'Custom (Specified below)'
- customTimezoneKey: ""
  $name: Custom Time Zone Key / Name
  $description: 'If "Custom" is selected above, enter any Windows Time Zone Key Name (e.g. Alaskan Standard Time) or an IANA identifier (e.g. Asia/Tokyo, Europe/Warsaw).'
- timeShiftMinutes: 0
  $name: Custom Time Shift (Minutes)
  $description: 'Additional time offset in minutes added to local time. Note: In Chromium-based web wallpapers, shifting time requires "Shift UTC Time" to be enabled (e.g. 120 adds 2 hours).'
- spoofUtcTime: false
  $name: Shift UTC Time (GetSystemTime)
  $description: 'Applies the custom time shift to GetSystemTime. Warning: Shifting UTC time in browsers may break HTTPS certificates, cookie expiration, and TOTP two-factor codes.'
*/
// ==/WindhawkModSettings==

#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#endif

#include <atomic>
#include <cwchar>
#include <string>
#include <timezoneapi.h>
#include <windhawk_utils.h>
#include <windows.h>
#include <winternl.h>

#ifndef SystemTimeOfDayInformation
#define SystemTimeOfDayInformation 3
#endif

#ifndef STATUS_NOT_IMPLEMENTED
#define STATUS_NOT_IMPLEMENTED ((NTSTATUS)0xC0000002L)
#endif

typedef struct _SYSTEM_TIMEOFDAY_INFORMATION_LOCAL {
  LARGE_INTEGER BootTime;
  LARGE_INTEGER CurrentTime;
  LARGE_INTEGER TimeZoneBias;
  ULONG TimeZoneId;
  ULONG Reserved;
  ULONGLONG BootId;
} SYSTEM_TIMEOFDAY_INFORMATION_LOCAL;

// Trampoline pointers
static decltype(&GetDynamicTimeZoneInformation)
    pfnOrig_GetDynamicTimeZoneInformation = nullptr;
static decltype(&GetTimeZoneInformation) pfnOrig_GetTimeZoneInformation =
    nullptr;
static decltype(&GetTimeZoneInformationForYear)
    pfnOrig_GetTimeZoneInformationForYear = nullptr;
static decltype(&GetLocalTime) pfnOrig_GetLocalTime = nullptr;
static decltype(&SystemTimeToTzSpecificLocalTime)
    pfnOrig_SystemTimeToTzSpecificLocalTime = nullptr;
static decltype(&SystemTimeToTzSpecificLocalTimeEx)
    pfnOrig_SystemTimeToTzSpecificLocalTimeEx = nullptr;
static decltype(&TzSpecificLocalTimeToSystemTime)
    pfnOrig_TzSpecificLocalTimeToSystemTime = nullptr;
static decltype(&TzSpecificLocalTimeToSystemTimeEx)
    pfnOrig_TzSpecificLocalTimeToSystemTimeEx = nullptr;
static decltype(&FileTimeToLocalFileTime) pfnOrig_FileTimeToLocalFileTime =
    nullptr;
static decltype(&LocalFileTimeToFileTime) pfnOrig_LocalFileTimeToFileTime =
    nullptr;
static decltype(&GetSystemTime) pfnOrig_GetSystemTime = nullptr;
static decltype(&GetSystemTimeAsFileTime) pfnOrig_GetSystemTimeAsFileTime =
    nullptr;
static decltype(&GetSystemTimePreciseAsFileTime)
    pfnOrig_GetSystemTimePreciseAsFileTime = nullptr;
typedef NTSTATUS(NTAPI *pfn_NtQuerySystemInformation)(
    ULONG SystemInformationClass, PVOID SystemInformation,
    ULONG SystemInformationLength, PULONG ReturnLength);
static pfn_NtQuerySystemInformation pfnOrig_NtQuerySystemInformation = nullptr;
typedef LSTATUS(WINAPI *pfn_RegQueryValueExW)(HKEY hKey, LPCWSTR lpValueName,
                                              LPDWORD lpReserved,
                                              LPDWORD lpType, LPBYTE lpData,
                                              LPDWORD lpcbData);
static pfn_RegQueryValueExW pfnOrig_RegQueryValueExW = nullptr;

// Active spoofed configuration protected by SRWLock
static SRWLOCK g_tzLock = SRWLOCK_INIT;
static DYNAMIC_TIME_ZONE_INFORMATION g_targetDtzi = {};
static TIME_ZONE_INFORMATION g_targetTzi = {};
static int g_nTimeShiftMinutes = 0;
static bool g_bSpoofUtcTime = false;
static bool g_bInitialized = false;

// Lock-free atomic UTC shift in minutes (0 if spoofUtcTime is false)
static std::atomic<int> g_nUtcShiftMinutes{0};

static void ShiftSystemTime(LPSYSTEMTIME pst, int minutes) {
  if (!pst || minutes == 0)
    return;
  FILETIME ft;
  if (SystemTimeToFileTime(pst, &ft)) {
    ULARGE_INTEGER ul;
    ul.LowPart = ft.dwLowDateTime;
    ul.HighPart = ft.dwHighDateTime;
    ul.QuadPart += (LONGLONG)minutes * 600000000LL;
    ft.dwLowDateTime = ul.LowPart;
    ft.dwHighDateTime = ul.HighPart;
    FileTimeToSystemTime(&ft, pst);
  }
}

// DST state of dtzi right now. Calls only original functions; call it without
// holding g_tzLock.
static DWORD
GetCurrentTimeZoneState(const DYNAMIC_TIME_ZONE_INFORMATION &dtzi) {
  if (dtzi.DynamicDaylightTimeDisabled || dtzi.DaylightDate.wMonth == 0) {
    return TIME_ZONE_ID_UNKNOWN;
  }

  FILETIME ftUtc, ftLocal;
  SYSTEMTIME stUtc, stLocal;
  pfnOrig_GetSystemTimeAsFileTime(&ftUtc);
  if (!FileTimeToSystemTime(&ftUtc, &stUtc) ||
      !pfnOrig_SystemTimeToTzSpecificLocalTimeEx(&dtzi, &stUtc, &stLocal) ||
      !SystemTimeToFileTime(&stLocal, &ftLocal)) {
    return TIME_ZONE_ID_STANDARD;
  }

  auto toInt = [](const FILETIME &ft) {
    return (LONGLONG)(((ULONGLONG)ft.dwHighDateTime << 32) | ft.dwLowDateTime);
  };
  LONG biasMinutes = (LONG)((toInt(ftUtc) - toInt(ftLocal)) / 600000000LL);
  return (biasMinutes == dtzi.Bias + dtzi.DaylightBias) ? TIME_ZONE_ID_DAYLIGHT
                                                        : TIME_ZONE_ID_STANDARD;
}

// ---------------------------------------------------------------------------
// Time Zone Resolution via Windows ICU & Direct Registry Enumeration
// ---------------------------------------------------------------------------

typedef int32_t(__cdecl *pfn_ucal_getWindowsTimeZoneID)(const WCHAR *id,
                                                        int32_t len,
                                                        WCHAR *winid,
                                                        int32_t winidCapacity,
                                                        int32_t *status);

static bool WindowsZoneFromIana(PCWSTR ianaId, WCHAR *outWinId,
                                int32_t outCapacity) {
  if (!ianaId || !*ianaId || !outWinId || outCapacity <= 0)
    return false;

  HMODULE hIcu =
      LoadLibraryExW(L"icu.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!hIcu)
    return false;

  auto pfn = (pfn_ucal_getWindowsTimeZoneID)GetProcAddress(
      hIcu, "ucal_getWindowsTimeZoneID");
  if (!pfn) {
    FreeLibrary(hIcu);
    return false;
  }

  int32_t status = 0;
  int32_t len = pfn(ianaId, -1, outWinId, outCapacity, &status);
  FreeLibrary(hIcu);

  if (status <= 0 && len > 0 && len < outCapacity) {
    outWinId[len] = L'\0';
    return true;
  }
  return false;
}

static BOOL ResolveTargetTimeZone(PCWSTR tzQuery,
                                  DYNAMIC_TIME_ZONE_INFORMATION *pOut) {
  if (!tzQuery || !*tzQuery || !pOut)
    return FALSE;

  WCHAR winKeyBuf[128] = {};
  PCWSTR targetKey = tzQuery;

  // Resolve IANA identifier to Windows Time Zone Key Name via icu.dll
  if (WindowsZoneFromIana(tzQuery, winKeyBuf, ARRAYSIZE(winKeyBuf))) {
    targetKey = winKeyBuf;
  }

  // 1. Exact match by TimeZoneKeyName
  DWORD idx = 0;
  DYNAMIC_TIME_ZONE_INFORMATION dtzi;
  while (EnumDynamicTimeZoneInformation(idx, &dtzi) == ERROR_SUCCESS) {
    if (_wcsicmp(dtzi.TimeZoneKeyName, targetKey) == 0) {
      *pOut = dtzi;
      return TRUE;
    }
    idx++;
  }

  // 2. Exact match by StandardName
  idx = 0;
  while (EnumDynamicTimeZoneInformation(idx, &dtzi) == ERROR_SUCCESS) {
    if (_wcsicmp(dtzi.StandardName, targetKey) == 0) {
      *pOut = dtzi;
      return TRUE;
    }
    idx++;
  }

  return FALSE;
}

// ---------------------------------------------------------------------------
// Detour Functions
// ---------------------------------------------------------------------------

static DWORD WINAPI
Hook_GetDynamicTimeZoneInformation(PDYNAMIC_TIME_ZONE_INFORMATION pdtzi) {
  if (!g_bInitialized || !pdtzi) {
    return pfnOrig_GetDynamicTimeZoneInformation(pdtzi);
  }

  DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
  AcquireSRWLockShared(&g_tzLock);
  localDtzi = g_targetDtzi;
  ReleaseSRWLockShared(&g_tzLock);

  *pdtzi = localDtzi;
  return GetCurrentTimeZoneState(localDtzi);
}

static DWORD WINAPI Hook_GetTimeZoneInformation(LPTIME_ZONE_INFORMATION ptzi) {
  if (!g_bInitialized || !ptzi) {
    return pfnOrig_GetTimeZoneInformation(ptzi);
  }

  DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
  TIME_ZONE_INFORMATION localTzi;
  AcquireSRWLockShared(&g_tzLock);
  localDtzi = g_targetDtzi;
  localTzi = g_targetTzi;
  ReleaseSRWLockShared(&g_tzLock);

  *ptzi = localTzi;
  return GetCurrentTimeZoneState(localDtzi);
}

static BOOL WINAPI Hook_GetTimeZoneInformationForYear(
    USHORT wYear, PDYNAMIC_TIME_ZONE_INFORMATION pdtzi,
    LPTIME_ZONE_INFORMATION ptzi) {
  if (!g_bInitialized) {
    return pfnOrig_GetTimeZoneInformationForYear(wYear, pdtzi, ptzi);
  }

  DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
  AcquireSRWLockShared(&g_tzLock);
  localDtzi = g_targetDtzi;
  ReleaseSRWLockShared(&g_tzLock);

  const DYNAMIC_TIME_ZONE_INFORMATION *pSource = pdtzi ? pdtzi : &localDtzi;
  return pfnOrig_GetTimeZoneInformationForYear(
      wYear, (PDYNAMIC_TIME_ZONE_INFORMATION)pSource, ptzi);
}

static VOID WINAPI Hook_GetLocalTime(LPSYSTEMTIME lpSystemTime) {
  if (!g_bInitialized || !lpSystemTime) {
    pfnOrig_GetLocalTime(lpSystemTime);
    return;
  }

  SYSTEMTIME stUtc;
  GetSystemTime(&stUtc);

  DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
  int nShift = 0;
  bool bSpoofUtc = false;

  AcquireSRWLockShared(&g_tzLock);
  localDtzi = g_targetDtzi;
  nShift = g_nTimeShiftMinutes;
  bSpoofUtc = g_bSpoofUtcTime;
  ReleaseSRWLockShared(&g_tzLock);

  pfnOrig_SystemTimeToTzSpecificLocalTimeEx(&localDtzi, &stUtc, lpSystemTime);

  if (!bSpoofUtc && nShift != 0) {
    ShiftSystemTime(lpSystemTime, nShift);
  }
}

static BOOL WINAPI Hook_SystemTimeToTzSpecificLocalTime(
    const TIME_ZONE_INFORMATION *lpTimeZoneInformation,
    const SYSTEMTIME *lpUniversalTime, LPSYSTEMTIME lpLocalTime) {
  if (!g_bInitialized) {
    return pfnOrig_SystemTimeToTzSpecificLocalTime(
        lpTimeZoneInformation, lpUniversalTime, lpLocalTime);
  }

  TIME_ZONE_INFORMATION localTzi;
  int nShift = 0;
  bool bSpoofUtc = false;

  AcquireSRWLockShared(&g_tzLock);
  localTzi = g_targetTzi;
  nShift = g_nTimeShiftMinutes;
  bSpoofUtc = g_bSpoofUtcTime;
  ReleaseSRWLockShared(&g_tzLock);

  const TIME_ZONE_INFORMATION *pTziToUse =
      lpTimeZoneInformation ? lpTimeZoneInformation : &localTzi;
  BOOL result = pfnOrig_SystemTimeToTzSpecificLocalTime(
      pTziToUse, lpUniversalTime, lpLocalTime);

  if (result && !lpTimeZoneInformation && nShift != 0 && !bSpoofUtc) {
    ShiftSystemTime(lpLocalTime, nShift);
  }

  return result;
}

static BOOL WINAPI Hook_SystemTimeToTzSpecificLocalTimeEx(
    const DYNAMIC_TIME_ZONE_INFORMATION *lpTimeZoneInformation,
    const SYSTEMTIME *lpUniversalTime, LPSYSTEMTIME lpLocalTime) {
  if (!g_bInitialized) {
    return pfnOrig_SystemTimeToTzSpecificLocalTimeEx(
        lpTimeZoneInformation, lpUniversalTime, lpLocalTime);
  }

  DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
  int nShift = 0;
  bool bSpoofUtc = false;

  AcquireSRWLockShared(&g_tzLock);
  localDtzi = g_targetDtzi;
  nShift = g_nTimeShiftMinutes;
  bSpoofUtc = g_bSpoofUtcTime;
  ReleaseSRWLockShared(&g_tzLock);

  const DYNAMIC_TIME_ZONE_INFORMATION *pDtziToUse =
      lpTimeZoneInformation ? lpTimeZoneInformation : &localDtzi;
  BOOL result = pfnOrig_SystemTimeToTzSpecificLocalTimeEx(
      pDtziToUse, lpUniversalTime, lpLocalTime);

  if (result && !lpTimeZoneInformation && nShift != 0 && !bSpoofUtc) {
    ShiftSystemTime(lpLocalTime, nShift);
  }

  return result;
}

static BOOL WINAPI Hook_TzSpecificLocalTimeToSystemTime(
    const TIME_ZONE_INFORMATION *lpTimeZoneInformation,
    const SYSTEMTIME *lpLocalTime, LPSYSTEMTIME lpUniversalTime) {
  if (!g_bInitialized) {
    return pfnOrig_TzSpecificLocalTimeToSystemTime(
        lpTimeZoneInformation, lpLocalTime, lpUniversalTime);
  }

  TIME_ZONE_INFORMATION localTzi;
  int nShift = 0;
  bool bSpoofUtc = false;

  AcquireSRWLockShared(&g_tzLock);
  localTzi = g_targetTzi;
  nShift = g_nTimeShiftMinutes;
  bSpoofUtc = g_bSpoofUtcTime;
  ReleaseSRWLockShared(&g_tzLock);

  const TIME_ZONE_INFORMATION *pTziToUse =
      lpTimeZoneInformation ? lpTimeZoneInformation : &localTzi;

  SYSTEMTIME stAdjusted = *lpLocalTime;
  if (!lpTimeZoneInformation && nShift != 0 && !bSpoofUtc) {
    ShiftSystemTime(&stAdjusted, -nShift);
  }

  return pfnOrig_TzSpecificLocalTimeToSystemTime(pTziToUse, &stAdjusted,
                                                 lpUniversalTime);
}

static BOOL WINAPI Hook_TzSpecificLocalTimeToSystemTimeEx(
    const DYNAMIC_TIME_ZONE_INFORMATION *lpTimeZoneInformation,
    const SYSTEMTIME *lpLocalTime, LPSYSTEMTIME lpUniversalTime) {
  if (!g_bInitialized) {
    return pfnOrig_TzSpecificLocalTimeToSystemTimeEx(
        lpTimeZoneInformation, lpLocalTime, lpUniversalTime);
  }

  DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
  int nShift = 0;
  bool bSpoofUtc = false;

  AcquireSRWLockShared(&g_tzLock);
  localDtzi = g_targetDtzi;
  nShift = g_nTimeShiftMinutes;
  bSpoofUtc = g_bSpoofUtcTime;
  ReleaseSRWLockShared(&g_tzLock);

  const DYNAMIC_TIME_ZONE_INFORMATION *pDtziToUse =
      lpTimeZoneInformation ? lpTimeZoneInformation : &localDtzi;

  SYSTEMTIME stAdjusted = *lpLocalTime;
  if (!lpTimeZoneInformation && nShift != 0 && !bSpoofUtc) {
    ShiftSystemTime(&stAdjusted, -nShift);
  }

  return pfnOrig_TzSpecificLocalTimeToSystemTimeEx(pDtziToUse, &stAdjusted,
                                                   lpUniversalTime);
}

static BOOL WINAPI Hook_FileTimeToLocalFileTime(const FILETIME *lpFileTime,
                                                LPFILETIME lpLocalFileTime) {
  if (!g_bInitialized || !lpFileTime || !lpLocalFileTime) {
    return pfnOrig_FileTimeToLocalFileTime(lpFileTime, lpLocalFileTime);
  }

  DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
  int nShift = 0;
  bool bSpoofUtc = false;

  AcquireSRWLockShared(&g_tzLock);
  localDtzi = g_targetDtzi;
  nShift = g_nTimeShiftMinutes;
  bSpoofUtc = g_bSpoofUtcTime;
  ReleaseSRWLockShared(&g_tzLock);

  DWORD state = GetCurrentTimeZoneState(localDtzi);
  LONG activeBias = localDtzi.Bias + (state == TIME_ZONE_ID_DAYLIGHT
                                          ? localDtzi.DaylightBias
                                          : localDtzi.StandardBias);
  LONG totalBiasMinutes = activeBias - (!bSpoofUtc ? nShift : 0);

  ULARGE_INTEGER ul;
  ul.LowPart = lpFileTime->dwLowDateTime;
  ul.HighPart = lpFileTime->dwHighDateTime;
  ul.QuadPart -= (LONGLONG)totalBiasMinutes * 600000000LL;

  lpLocalFileTime->dwLowDateTime = ul.LowPart;
  lpLocalFileTime->dwHighDateTime = ul.HighPart;
  return TRUE;
}

static BOOL WINAPI Hook_LocalFileTimeToFileTime(const FILETIME *lpLocalFileTime,
                                                LPFILETIME lpFileTime) {
  if (!g_bInitialized || !lpLocalFileTime || !lpFileTime) {
    return pfnOrig_LocalFileTimeToFileTime(lpLocalFileTime, lpFileTime);
  }

  DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
  int nShift = 0;
  bool bSpoofUtc = false;

  AcquireSRWLockShared(&g_tzLock);
  localDtzi = g_targetDtzi;
  nShift = g_nTimeShiftMinutes;
  bSpoofUtc = g_bSpoofUtcTime;
  ReleaseSRWLockShared(&g_tzLock);

  DWORD state = GetCurrentTimeZoneState(localDtzi);
  LONG activeBias = localDtzi.Bias + (state == TIME_ZONE_ID_DAYLIGHT
                                          ? localDtzi.DaylightBias
                                          : localDtzi.StandardBias);
  LONG totalBiasMinutes = activeBias - (!bSpoofUtc ? nShift : 0);

  ULARGE_INTEGER ul;
  ul.LowPart = lpLocalFileTime->dwLowDateTime;
  ul.HighPart = lpLocalFileTime->dwHighDateTime;
  ul.QuadPart += (LONGLONG)totalBiasMinutes * 600000000LL;

  lpFileTime->dwLowDateTime = ul.LowPart;
  lpFileTime->dwHighDateTime = ul.HighPart;
  return TRUE;
}

// Lock-free high-frequency time hooks
static VOID WINAPI Hook_GetSystemTime(LPSYSTEMTIME lpSystemTime) {
  pfnOrig_GetSystemTime(lpSystemTime);

  int shift = g_nUtcShiftMinutes.load(std::memory_order_relaxed);
  if (shift != 0) {
    ShiftSystemTime(lpSystemTime, shift);
  }
}

static VOID WINAPI
Hook_GetSystemTimeAsFileTime(LPFILETIME lpSystemTimeAsFileTime) {
  pfnOrig_GetSystemTimeAsFileTime(lpSystemTimeAsFileTime);

  int shift = g_nUtcShiftMinutes.load(std::memory_order_relaxed);
  if (shift != 0 && lpSystemTimeAsFileTime) {
    ULARGE_INTEGER ul;
    ul.LowPart = lpSystemTimeAsFileTime->dwLowDateTime;
    ul.HighPart = lpSystemTimeAsFileTime->dwHighDateTime;
    ul.QuadPart += (LONGLONG)shift * 600000000LL;
    lpSystemTimeAsFileTime->dwLowDateTime = ul.LowPart;
    lpSystemTimeAsFileTime->dwHighDateTime = ul.HighPart;
  }
}

static VOID WINAPI
Hook_GetSystemTimePreciseAsFileTime(LPFILETIME lpSystemTimeAsFileTime) {
  pfnOrig_GetSystemTimePreciseAsFileTime(lpSystemTimeAsFileTime);

  int shift = g_nUtcShiftMinutes.load(std::memory_order_relaxed);
  if (shift != 0 && lpSystemTimeAsFileTime) {
    ULARGE_INTEGER ul;
    ul.LowPart = lpSystemTimeAsFileTime->dwLowDateTime;
    ul.HighPart = lpSystemTimeAsFileTime->dwHighDateTime;
    ul.QuadPart += (LONGLONG)shift * 600000000LL;
    lpSystemTimeAsFileTime->dwLowDateTime = ul.LowPart;
    lpSystemTimeAsFileTime->dwHighDateTime = ul.HighPart;
  }
}

static NTSTATUS NTAPI Hook_NtQuerySystemInformation(
    ULONG SystemInformationClass, PVOID SystemInformation,
    ULONG SystemInformationLength, PULONG ReturnLength) {
  NTSTATUS status = pfnOrig_NtQuerySystemInformation(
      SystemInformationClass, SystemInformation, SystemInformationLength,
      ReturnLength);

  if (NT_SUCCESS(status) && g_bInitialized &&
      SystemInformationClass == SystemTimeOfDayInformation &&
      SystemInformationLength >= sizeof(SYSTEM_TIMEOFDAY_INFORMATION_LOCAL) &&
      SystemInformation) {

    DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
    AcquireSRWLockShared(&g_tzLock);
    localDtzi = g_targetDtzi;
    ReleaseSRWLockShared(&g_tzLock);

    auto *pTod = (SYSTEM_TIMEOFDAY_INFORMATION_LOCAL *)SystemInformation;
    DWORD state = GetCurrentTimeZoneState(localDtzi);
    LONG bias = localDtzi.Bias + (state == TIME_ZONE_ID_DAYLIGHT
                                      ? localDtzi.DaylightBias
                                      : localDtzi.StandardBias);

    pTod->TimeZoneBias.QuadPart = (LONGLONG)bias * 600000000LL;
    pTod->TimeZoneId = state;
  }

  return status;
}

static LSTATUS WINAPI Hook_RegQueryValueExW(HKEY hKey, LPCWSTR lpValueName,
                                            LPDWORD lpReserved, LPDWORD lpType,
                                            LPBYTE lpData, LPDWORD lpcbData) {
  if (!g_bInitialized || !lpValueName) {
    return pfnOrig_RegQueryValueExW(hKey, lpValueName, lpReserved, lpType,
                                    lpData, lpcbData);
  }

  if (_wcsicmp(lpValueName, L"TimeZoneKeyName") == 0) {
    DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
    AcquireSRWLockShared(&g_tzLock);
    localDtzi = g_targetDtzi;
    ReleaseSRWLockShared(&g_tzLock);

    DWORD cbNeeded =
        (DWORD)((wcslen(localDtzi.TimeZoneKeyName) + 1) * sizeof(WCHAR));
    if (lpType)
      *lpType = REG_SZ;
    if (!lpData) {
      if (lpcbData)
        *lpcbData = cbNeeded;
      return ERROR_SUCCESS;
    }
    if (lpcbData && *lpcbData < cbNeeded) {
      *lpcbData = cbNeeded;
      return ERROR_MORE_DATA;
    }
    memcpy(lpData, localDtzi.TimeZoneKeyName, cbNeeded);
    if (lpcbData)
      *lpcbData = cbNeeded;
    return ERROR_SUCCESS;
  }

  if (_wcsicmp(lpValueName, L"ActiveTimeBias") == 0) {
    DYNAMIC_TIME_ZONE_INFORMATION localDtzi;
    AcquireSRWLockShared(&g_tzLock);
    localDtzi = g_targetDtzi;
    ReleaseSRWLockShared(&g_tzLock);

    DWORD state = GetCurrentTimeZoneState(localDtzi);
    LONG activeBias = localDtzi.Bias + (state == TIME_ZONE_ID_DAYLIGHT
                                            ? localDtzi.DaylightBias
                                            : localDtzi.StandardBias);

    if (lpType)
      *lpType = REG_DWORD;
    if (!lpData) {
      if (lpcbData)
        *lpcbData = sizeof(DWORD);
      return ERROR_SUCCESS;
    }
    if (lpcbData && *lpcbData < sizeof(DWORD)) {
      *lpcbData = sizeof(DWORD);
      return ERROR_MORE_DATA;
    }
    *(DWORD *)lpData = (DWORD)activeBias;
    if (lpcbData)
      *lpcbData = sizeof(DWORD);
    return ERROR_SUCCESS;
  }

  return pfnOrig_RegQueryValueExW(hKey, lpValueName, lpReserved, lpType, lpData,
                                  lpcbData);
}

// ---------------------------------------------------------------------------
// Settings Loader & Notifications
// ---------------------------------------------------------------------------

static BOOL LoadSettings() {
  auto targetTzSetting = WindhawkUtils::StringSetting::make(L"targetTimezone");
  auto customKeySetting =
      WindhawkUtils::StringSetting::make(L"customTimezoneKey");

  std::wstring tzQuery;
  if (wcscmp(targetTzSetting.get(), L"Custom") == 0) {
    if (customKeySetting.get()[0] != L'\0') {
      tzQuery = customKeySetting.get();
    } else {
      tzQuery = L"UTC";
    }
  } else if (targetTzSetting.get()[0] != L'\0') {
    tzQuery = targetTzSetting.get();
  } else {
    tzQuery = L"Tokyo Standard Time";
  }

  DYNAMIC_TIME_ZONE_INFORMATION newDtzi = {};
  if (ResolveTargetTimeZone(tzQuery.c_str(), &newDtzi)) {
    TIME_ZONE_INFORMATION newTzi = {};
    memcpy(&newTzi, &newDtzi, sizeof(TIME_ZONE_INFORMATION));

    int newShift = Wh_GetIntSetting(L"timeShiftMinutes");
    bool newSpoofUtc = Wh_GetIntSetting(L"spoofUtcTime") != 0;

    AcquireSRWLockExclusive(&g_tzLock);
    g_targetDtzi = newDtzi;
    g_targetTzi = newTzi;
    g_nTimeShiftMinutes = newShift;
    g_bSpoofUtcTime = newSpoofUtc;
    g_bInitialized = true;
    ReleaseSRWLockExclusive(&g_tzLock);

    g_nUtcShiftMinutes.store(newSpoofUtc ? newShift : 0,
                             std::memory_order_relaxed);

    Wh_Log(L"Time zone active: %ls (Bias: %d min, Shift: %d min, SpoofUTC: %d)",
           newDtzi.TimeZoneKeyName, newDtzi.Bias, newShift,
           newSpoofUtc ? 1 : 0);
    return TRUE;
  } else {
    Wh_Log(L"Failed to resolve time zone: %ls", tzQuery.c_str());
    return FALSE;
  }
}

static BOOL CALLBACK EnumWindowsCallback(HWND hwnd, LPARAM lParam) {
  DWORD pid = 0;
  GetWindowThreadProcessId(hwnd, &pid);
  if (pid == static_cast<DWORD>(lParam)) {
    PostMessageW(hwnd, WM_TIMECHANGE, 0, 0);
  }
  return TRUE;
}

static void NotifyProcessWindows() {
  EnumWindows(EnumWindowsCallback, static_cast<LPARAM>(GetCurrentProcessId()));
}

// ---------------------------------------------------------------------------
// Windhawk Lifecycle Entry Points
// ---------------------------------------------------------------------------

BOOL Wh_ModInit() {
  Wh_Log(L"Initializing ZoneShift...");

  if (!LoadSettings()) {
    Wh_Log(L"Unknown time zone, not loading");
    return FALSE;
  }

  HMODULE hKernelBase = GetModuleHandleW(L"kernelbase.dll");
  if (!hKernelBase) {
    Wh_Log(L"Failed to obtain handle to kernelbase.dll");
    return FALSE;
  }

  HMODULE hNtdll = GetModuleHandleW(L"ntdll.dll");

  // Hook time zone APIs
  if (auto pfn = (decltype(&GetDynamicTimeZoneInformation))GetProcAddress(
          hKernelBase, "GetDynamicTimeZoneInformation")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_GetDynamicTimeZoneInformation,
                                   &pfnOrig_GetDynamicTimeZoneInformation);
  }
  if (auto pfn = (decltype(&GetTimeZoneInformation))GetProcAddress(
          hKernelBase, "GetTimeZoneInformation")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_GetTimeZoneInformation,
                                   &pfnOrig_GetTimeZoneInformation);
  }
  if (auto pfn = (decltype(&GetTimeZoneInformationForYear))GetProcAddress(
          hKernelBase, "GetTimeZoneInformationForYear")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_GetTimeZoneInformationForYear,
                                   &pfnOrig_GetTimeZoneInformationForYear);
  }

  // Hook local time APIs
  if (auto pfn = (decltype(&GetLocalTime))GetProcAddress(hKernelBase,
                                                         "GetLocalTime")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_GetLocalTime,
                                   &pfnOrig_GetLocalTime);
  }
  if (auto pfn = (decltype(&SystemTimeToTzSpecificLocalTime))GetProcAddress(
          hKernelBase, "SystemTimeToTzSpecificLocalTime")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_SystemTimeToTzSpecificLocalTime,
                                   &pfnOrig_SystemTimeToTzSpecificLocalTime);
  }
  if (auto pfn = (decltype(&SystemTimeToTzSpecificLocalTimeEx))GetProcAddress(
          hKernelBase, "SystemTimeToTzSpecificLocalTimeEx")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_SystemTimeToTzSpecificLocalTimeEx,
                                   &pfnOrig_SystemTimeToTzSpecificLocalTimeEx);
  }
  if (auto pfn = (decltype(&TzSpecificLocalTimeToSystemTime))GetProcAddress(
          hKernelBase, "TzSpecificLocalTimeToSystemTime")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_TzSpecificLocalTimeToSystemTime,
                                   &pfnOrig_TzSpecificLocalTimeToSystemTime);
  }
  if (auto pfn = (decltype(&TzSpecificLocalTimeToSystemTimeEx))GetProcAddress(
          hKernelBase, "TzSpecificLocalTimeToSystemTimeEx")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_TzSpecificLocalTimeToSystemTimeEx,
                                   &pfnOrig_TzSpecificLocalTimeToSystemTimeEx);
  }

  // Hook file time APIs
  if (auto pfn = (decltype(&FileTimeToLocalFileTime))GetProcAddress(
          hKernelBase, "FileTimeToLocalFileTime")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_FileTimeToLocalFileTime,
                                   &pfnOrig_FileTimeToLocalFileTime);
  }
  if (auto pfn = (decltype(&LocalFileTimeToFileTime))GetProcAddress(
          hKernelBase, "LocalFileTimeToFileTime")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_LocalFileTimeToFileTime,
                                   &pfnOrig_LocalFileTimeToFileTime);
  }

  // Hook system time APIs
  if (auto pfn = (decltype(&GetSystemTime))GetProcAddress(hKernelBase,
                                                          "GetSystemTime")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_GetSystemTime,
                                   &pfnOrig_GetSystemTime);
  }
  if (auto pfn = (decltype(&GetSystemTimeAsFileTime))GetProcAddress(
          hKernelBase, "GetSystemTimeAsFileTime")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_GetSystemTimeAsFileTime,
                                   &pfnOrig_GetSystemTimeAsFileTime);
  }
  if (auto pfn = (decltype(&GetSystemTimePreciseAsFileTime))GetProcAddress(
          hKernelBase, "GetSystemTimePreciseAsFileTime")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_GetSystemTimePreciseAsFileTime,
                                   &pfnOrig_GetSystemTimePreciseAsFileTime);
  }

  // Hook NT and registry queries
  if (hNtdll) {
    if (auto pfn = (pfn_NtQuerySystemInformation)GetProcAddress(
            hNtdll, "NtQuerySystemInformation")) {
      WindhawkUtils::SetFunctionHook(pfn, Hook_NtQuerySystemInformation,
                                     &pfnOrig_NtQuerySystemInformation);
    }
  }

  if (auto pfn = (pfn_RegQueryValueExW)GetProcAddress(hKernelBase,
                                                      "RegQueryValueExW")) {
    WindhawkUtils::SetFunctionHook(pfn, Hook_RegQueryValueExW,
                                   &pfnOrig_RegQueryValueExW);
  }

  Wh_Log(L"ZoneShift initialized successfully.");
  return TRUE;
}

void Wh_ModAfterInit() { NotifyProcessWindows(); }

BOOL Wh_ModSettingsChanged(BOOL *) {
  Wh_Log(L"ZoneShift settings changed, updating...");
  if (!LoadSettings()) {
    return FALSE;
  }
  NotifyProcessWindows();
  return TRUE;
}

void Wh_ModUninit() {
  NotifyProcessWindows();
  Wh_Log(L"ZoneShift uninitialized.");
}

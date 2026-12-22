// ==WindhawkMod==
// @id              dynamic-island-panel
// @name            Dynamic Island Panel
// @description     A floating Dynamic Island for Windows: prayer times, tasks, habits, focus timer, calendar, system stats and quick access
// @version         6.0
// @author          you
// @include         windhawk.exe
// @compilerOptions -lgdiplus -lgdi32 -luser32 -lshell32 -liphlpapi -lwinmm -ldwmapi -lurlmon -lole32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Dynamic Island Panel

A floating island at the top of your screen. Hover over it to open it.

## Pages
- **Home:** time, Hijri date, prayer times, tasks, media keys
- **Focus:** focus timer and tasbih counter
- **Calendar**, **Performance** (CPU, RAM, network) and **Clipboard** (memory only)
- **Quick access:** Windows tools, keep awake, daily habits
- **Websites:** popular sites in one click
- **Settings:** language, liquid glass, iPhone shape, colors

Note: with liquid glass on, the island is hidden from screenshots and screen recordings.

---

## بالعربي
جزيرة عايمة أعلى الشاشة، قف عليها بالماوس عشان تفتح. فيها مواقيت الصلاة والتاريخ الهجري،
والتاسكات والعادات، وتايمر التركيز والسبحة، والتقويم، وأداء الجهاز، والحافظة، ومواقع سريعة.
تقدر تغير اللغة والألوان والشكل من صفحة الإعدادات جوه الجزيرة.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- latitude: "30.0444"
  $name: Latitude (default Cairo)
- longitude: "31.2357"
  $name: Longitude
- floating: true
  $name: iPhone style (floating capsule and round bubble)
- english: false
  $name: English interface
- glass: false
  $name: Liquid glass (hides the island from screenshots)
- radioUrl: "https://www.google.com/search?q=%D8%A5%D8%B0%D8%A7%D8%B9%D8%A9+%D8%A7%D9%84%D9%82%D8%B1%D8%A2%D9%86"
  $name: Radio link (paste your stream link)
- habits: "قراءة القرآن,رياضة,قراءة,شرب مياه,نوم بدري"
  $name: Habits (up to 5, comma separated)
- accent: "50DC64"
  $name: Accent color (hex RRGGBB)
- background: "08080C"
  $name: Island color (hex)
- opacity: 100
  $name: Opacity % (30-100)
- scale: 100
  $name: Size %
- topOffset: 0
  $name: Distance from top (px)
- idleWidth: 200
  $name: Closed width (100-500)
- idleClock: true
  $name: Clock in closed island
- speed: 100
  $name: Animation speed %
- bounce: 25
  $name: Bounce % (0-80)
- openOnClick: false
  $name: Open by click instead of hover
- closeDelay: 300
  $name: Close delay (ms)
- hideFullscreen: true
  $name: Hide in fullscreen
- clock24: false
  $name: 24 hour clock
- seconds: false
  $name: Show seconds
- battery: true
  $name: Show battery
- fajrAngle: "19.5"
  $name: Fajr angle
- ishaAngle: "17.5"
  $name: Isha angle
- hanafi: false
  $name: Hanafi Asr
- prayerSound: true
  $name: Sound at prayer time
- prayerOffset: 0
  $name: Prayer offset (minutes)
- hijriOffset: 0
  $name: Hijri offset (days)
- weekStart: 6
  $name: Calendar week start (0=Sunday, 6=Saturday)
- focusMinutes: 25
  $name: Focus minutes
- sebhaRound: 33
  $name: Sebha beads per round
- sebhaSound: false
  $name: Sound at end of round
- perfMs: 1000
  $name: Performance refresh (ms)
- calendarPage: true
  $name: Calendar page
- perfPage: true
  $name: Performance page
- clipPage: true
  $name: Clipboard page (memory only)
- startPage: 0
  $name: Start page (0-4)
*/
// ==/WindhawkModSettings==

#include <winsock2.h>
#include <windows.h>
#include <ws2ipdef.h>
#include <iphlpapi.h>
#include <mmsystem.h>
#include <dwmapi.h>
#include <map>
#include <windowsx.h>
#include <shellapi.h>
#include <objidl.h>
#include <algorithm>
using std::min;
using std::max;
#include <gdiplus.h>
#include <cmath>
#include <string>
#include <vector>
#include <deque>
#include <atomic>
#include <mutex>
#include <memory>
#include <urlmon.h>
#include <thread>
using namespace Gdiplus;

namespace {
const int W = 1040, H = 240, PANEL = 180;
HWND g_wnd; std::thread g_thread;
float g_open = 0, g_k = 1; int g_tab = 0, g_left = 25 * 60, g_sebha = 0, g_day = 0, g_done = 0;
ULONGLONG g_last = 0; bool g_run = false, g_typing = false;
double g_lat = 30.0444, g_lon = 31.2357, g_pt[5];
struct Cfg { DWORD accent, bg; int opacity, scale, top, idleW, idleClock, speed, bounce, click, delay, hideFs, h24, secs, battery, hanafi, pSound, pOff, hOff, weekStart, focus, round, sSound, perfMs, cal, perf, clip; double fajr, isha; int en, glass, floating; } c;
ULONGLONG g_awake = 0; std::vector<std::wstring> g_habits; std::wstring g_radio;
std::mutex g_lock; std::atomic<bool> g_quit{false}, g_fresh{false}; std::thread g_worker, g_net;
RECT g_cap{}; bool g_capOn = false; std::vector<DWORD> g_back; int g_bw = 0, g_bh = 0; std::wstring g_iconPath[12]; std::unique_ptr<Image> g_icon[12];
float g_alpha = 1, g_slide = 0, g_vel = 0; int g_dir = 1, g_month = 0; bool g_clicked = false;
std::deque<float> g_hist[4]; std::deque<std::wstring> g_clips;
Color A(Color x) { return Color((BYTE)(x.GetA() * g_alpha), x.GetR(), x.GetG(), x.GetB()); }
Color Acc(int a = 255) { return Color(a, c.accent >> 16 & 255, c.accent >> 8 & 255, c.accent & 255); }
std::map<int, float> g_ease; bool g_moving = false; float g_dt = .016f; PointF g_mouse(-99, -99); ULONGLONG g_sampleAt = 0; int g_uid = 0;
float Ease(int key, float target, float rate = 14, float start = -1e9f) {
    auto it = g_ease.emplace(key, start > -1e8f ? start : target).first; float& v = it->second;
    v += (target - v) * (1 - expf(-rate * c.speed / 100.f * g_dt));
    if (fabs(target - v) < .004f) v = target; else g_moving = true;
    return v;
}
Color Mix(Color a, Color b, float m) {
    auto f = [m](int x, int y) { return (BYTE)(x + (y - x) * m); };
    return Color(f(a.GetA(), b.GetA()), f(a.GetR(), b.GetR()), f(a.GetG(), b.GetG()), f(a.GetB(), b.GetB()));
}
struct Task { std::wstring text; bool done; int uid = ++g_uid; }; std::vector<Task> g_tasks; std::wstring g_input;
struct Hit { RectF r; int id; }; std::vector<Hit> g_hits;

int Key(const SYSTEMTIME& t) { return t.wYear * 10000 + t.wMonth * 100 + t.wDay; }
int DayValue(int key) { wchar_t n[32]; wsprintfW(n, L"d%d", key); return Wh_GetIntValue(n, 0); }

// Egyptian General Authority method: Fajr 19.5, Isha 17.5 degrees
void Prayers(const SYSTEMTIME& t) {
    const double R = 3.14159265358979 / 180;
    int a = (14 - t.wMonth) / 12, y = t.wYear + 4800 - a, m = t.wMonth + 12 * a - 3;
    double d = t.wDay + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045 - 2451545;
    double g = fmod(357.529 + .98560028 * d, 360), q = fmod(280.459 + .98564736 * d, 360);
    double L = q + 1.915 * sin(g * R) + .020 * sin(2 * g * R), e = 23.439 - .00000036 * d;
    double dec = asin(sin(e * R) * sin(L * R)) / R;
    double ra = atan2(cos(e * R) * sin(L * R), cos(L * R)) / R / 15;
    double eq = q / 15 - fmod(ra + 24, 24);
    if (eq > 12) eq -= 24;
    if (eq < -12) eq += 24;
    SYSTEMTIME u, l; GetSystemTime(&u); SystemTimeToTzSpecificLocalTime(nullptr, &u, &l);
    FILETIME fu, fl; SystemTimeToFileTime(&u, &fu); SystemTimeToFileTime(&l, &fl);
    long long diff = ((long long)fl.dwHighDateTime << 32 | fl.dwLowDateTime) - ((long long)fu.dwHighDateTime << 32 | fu.dwLowDateTime);
    double noon = 12 + diff / 36000000000.0 - g_lon / 15 - eq;
    auto angle = [&](double alt) {
        double c = (sin(alt * R) - sin(g_lat * R) * sin(dec * R)) / (cos(g_lat * R) * cos(dec * R));
        return acos(max(-1.0, min(1.0, c))) / R / 15;
    };
    double asr = atan(1 / (1 + tan(fabs(g_lat - dec) * R))) / R;
    if (c.hanafi) asr = atan(1 / (2 + tan(fabs(g_lat - dec) * R))) / R;
    g_pt[0] = noon - angle(-c.fajr); g_pt[1] = noon; g_pt[2] = noon + angle(asr);
    g_pt[3] = noon + angle(-.833); g_pt[4] = noon + angle(-c.isha);
    for (double& p : g_pt) p += c.pOff / 60.0;
}

void SaveTasks() {
    Wh_SetIntValue(L"count", (int)g_tasks.size());
    for (size_t i = 0; i < g_tasks.size(); i++) {
        wchar_t n[16]; wsprintfW(n, L"t%d", (int)i);
        Wh_SetStringValue(n, ((g_tasks[i].done ? L"1" : L"0") + g_tasks[i].text).c_str());
    }
}

std::map<int, std::unique_ptr<Font>> g_fonts;
std::wstring Tr(const std::wstring& v) {
    static const wchar_t* d[][2] = {{L"التحكم في الصوت", L"Media"}, {L"الفجر", L"Fajr"}, {L"الظهر", L"Dhuhr"}, {L"العصر", L"Asr"}, {L"المغرب", L"Maghrib"}, {L"العشاء", L"Isha"},
        {L"اكتب تاسك جديدة واضغط Enter", L"Type a task, press Enter"}, {L"تركيز", L"Focus"}, {L"سبحة", L"Tasbih"}, {L"سبحان الله", L"SubhanAllah"}, {L"الحمد لله", L"Alhamdulillah"},
        {L"الله أكبر", L"Allahu Akbar"}, {L"تصفير", L"Reset"}, {L"النهارده", L"Today"}, {L"أحد", L"Sun"}, {L"اثنين", L"Mon"}, {L"ثلاثاء", L"Tue"}, {L"أربعاء", L"Wed"}, {L"خميس", L"Thu"},
        {L"جمعة", L"Fri"}, {L"سبت", L"Sat"}, {L"المعالج", L"CPU"}, {L"الرام", L"RAM"}, {L"التنزيل", L"Download"}, {L"الرفع", L"Upload"},
        {L"انسخ أي نص وهيظهر هنا", L"Copied text shows up here"}, {L"اضغط على أي سطر عشان تنسخه", L"Click a line to copy it"}, {L"وصول سريع", L"Quick access"}, {L"العادات", L"Habits"},
        {L"يوتيوب", L"YouTube"}, {L"الراديو", L"Radio"}, {L"مدير المهام", L"Task Manager"}, {L"الآلة الحاسبة", L"Calculator"}, {L"إعدادات ويندوز", L"Windows Settings"},
        {L"صاحي ساعة", L"Awake 1h"}, {L"شكل الآيفون", L"iPhone shape"}, {L"الإعدادات", L"Settings"}, {L"زجاج سائل", L"Liquid glass"}, {L"نظام 24 ساعة", L"24-hour clock"}, {L"لون التطبيق", L"Accent color"}, {L"لون الخلفية", L"Background"}};
    if (c.en) for (auto& p : d) if (v == p[0]) return p[1];
    return v;
}
void Text(Graphics& g, const std::wstring& source, RectF r, float size, Color col, bool bold = false) {
    const std::wstring s = Tr(source);
    bool rtl = false; for (wchar_t ch : s) rtl = rtl || (ch >= 0x600 && ch <= 0x6FF);
    bool sym = !rtl && !s.empty() && s[0] >= 0x2000;
    int key = (int)(size * 4) * 4 + (sym ? 2 : 0) + (bold ? 1 : 0);
    auto& slot = g_fonts[key];
    if (!slot) { FontFamily f(sym ? L"Segoe UI Symbol" : L"Segoe UI"); slot = std::make_unique<Font>(&f, size, bold ? FontStyleBold : FontStyleRegular, UnitPixel); }
    StringFormat sf; sf.SetAlignment(StringAlignmentCenter); sf.SetLineAlignment(StringAlignmentCenter);
    sf.SetFormatFlags(StringFormatFlagsNoWrap | (rtl ? StringFormatFlagsDirectionRightToLeft : 0));
    sf.SetTrimming(StringTrimmingEllipsisCharacter);
    SolidBrush b(A(col)); g.DrawString(s.c_str(), -1, slot.get(), r, &sf, &b);
}
void Round(Graphics& g, RectF r, float rad, Color col) {
    GraphicsPath p; float d = rad * 2;
    p.AddArc(r.X, r.Y, d, d, 180, 90); p.AddArc(r.GetRight() - d, r.Y, d, d, 270, 90);
    p.AddArc(r.GetRight() - d, r.GetBottom() - d, d, d, 0, 90); p.AddArc(r.X, r.GetBottom() - d, d, d, 90, 90);
    p.CloseFigure(); SolidBrush b(A(col)); g.FillPath(&b, &p);
}
void Button(Graphics& g, RectF r, const wchar_t* s, int id, bool on = false) {
    float h = Ease(3000 + id, r.Contains(g_mouse) ? 1.f : 0.f, 16), p = Ease(5000 + id, 0, 10), z = h * 1.5f - p * 3;
    g_hits.push_back({r, id}); r.Inflate(z, z);
    Round(g, r, 10, Mix(Mix(Color(255, 30, 30, 36), Acc(60), Ease(4000 + id, on ? 1.f : 0.f)), Color(255, 66, 66, 78), h * .6f));
    Text(g, s, r, 14, Color(255, 235, 235, 240), true);
}

SYSTEMTIME Shift(const SYSTEMTIME& t, int days) {
    FILETIME f; SystemTimeToFileTime(&t, &f); ULARGE_INTEGER u{{f.dwLowDateTime, f.dwHighDateTime}};
    u.QuadPart += 864000000000LL * days; f = {u.LowPart, u.HighPart}; SYSTEMTIME r; FileTimeToSystemTime(&f, &r); return r;
}
void Clock(const SYSTEMTIME& t, wchar_t* s) {
    GetTimeFormatEx(L"en-US", 0, &t, c.h24 ? (c.secs ? L"HH:mm:ss" : L"HH:mm") : (c.secs ? L"h:mm:ss tt" : L"h:mm tt"), s, 64);
}
void Calendar(Graphics& g, const SYSTEMTIME& t) {
    const Color white(255, 240, 240, 245), gray(255, 140, 140, 150);
    int m = t.wYear * 12 + t.wMonth - 1 + g_month;
    SYSTEMTIME first{}; first.wYear = m / 12; first.wMonth = m % 12 + 1; first.wDay = 1; first = Shift(first, 0);
    wchar_t s[128];
    GetDateFormatEx((c.en ? L"en-US" : L"ar-EG"), 0, &first, L"MMMM yyyy", s, 128, nullptr); Text(g, s, RectF(400, 6, 240, 24), 16, white, true);
    Button(g, RectF(355, 6, 36, 24), L">", 71); Button(g, RectF(649, 6, 36, 24), L"<", 70); Button(g, RectF(230, 6, 80, 24), L"النهارده", 72);
    const wchar_t* wd[] = {L"أحد", L"اثنين", L"ثلاثاء", L"أربعاء", L"خميس", L"جمعة", L"سبت"};
    for (int i = 0; i < 7; i++) Text(g, wd[(c.weekStart + i) % 7], RectF(632.f - i * 64, 32, 60, 18), 11, Acc());
    int lead = (first.wDayOfWeek - c.weekStart + 7) % 7;
    for (int i = 0; i < 42; i++) {
        SYSTEMTIME d = Shift(first, i - lead); RectF r(632.f - (i % 7) * 64, 52.f + (i / 7) * 20, 60, 19);
        float h = Ease(600 + i, r.Contains(g_mouse) ? 1.f : 0.f, 12);
        if (h > 0) Round(g, r, 8, Color((BYTE)(70 * h), 255, 255, 255));
        if (Key(d) == Key(t)) Round(g, r, 8, Acc(110));
        wsprintfW(s, L"%d", d.wDay); Text(g, s, r, 12, d.wMonth == first.wMonth ? white : Color(255, 80, 80, 90));
    }
    SYSTEMTIME hj = Shift(t, c.hOff);
    wsprintfW(s, L"%d", t.wDay); Text(g, s, RectF(780, 30, 180, 70), 56, white, true);
    if (GetDateFormatEx((c.en ? L"en-US" : L"ar-EG"), 0, &t, L"dddd", s, 128, nullptr)) Text(g, s, RectF(780, 100, 180, 24), 16, gray);
    if (GetDateFormatEx(L"ar-SA", 0, &hj, L"d MMMM yyyy", s, 128, nullptr)) Text(g, s, RectF(760, 128, 220, 24), 14, Acc(), true);
}
void Sample() {
    static ULONGLONG idle0, all0, in0, out0, when;
    FILETIME i, k, u; GetSystemTimes(&i, &k, &u);
    auto n = [](FILETIME f) { return (ULONGLONG)f.dwHighDateTime << 32 | f.dwLowDateTime; };
    ULONGLONG idle = n(i), all = n(k) + n(u), in = 0, out = 0, now = GetTickCount64();
    MEMORYSTATUSEX ms{sizeof(ms)}; GlobalMemoryStatusEx(&ms);
    PMIB_IF_TABLE2 tab;
    if (GetIfTable2(&tab) == NO_ERROR) {
        for (ULONG x = 0; x < tab->NumEntries; x++) {
            auto& row = tab->Table[x];
            if (row.InterfaceAndOperStatusFlags.HardwareInterface && row.OperStatus == IfOperStatusUp) { in += row.InOctets; out += row.OutOctets; }
        }
        FreeMibTable(tab);
    }
    double sec = (now - when) / 1000.0;
    float v[4] = {all > all0 ? 100.f * (1 - float(idle - idle0) / float(all - all0)) : 0, (float)ms.dwMemoryLoad,
                  when && in >= in0 ? float((in - in0) / 1024.0 / sec) : 0, when && out >= out0 ? float((out - out0) / 1024.0 / sec) : 0};
    idle0 = idle; all0 = all; in0 = in; out0 = out; when = now;
    std::lock_guard<std::mutex> l(g_lock); g_sampleAt = now; g_fresh = g_fresh || g_tab == 3;
    for (int q = 0; q < 4; q++) { g_hist[q].push_back(v[q]); if (g_hist[q].size() > 60) g_hist[q].pop_front(); }
}
void Perf(Graphics& g) {
    std::lock_guard<std::mutex> lock(g_lock);
    const wchar_t* names[] = {L"المعالج", L"الرام", L"التنزيل", L"الرفع"};
    for (int q = 0; q < 4; q++) {
        float x = 775.f - q * 250, top = 100; wchar_t s[64];
        Round(g, RectF(x, 12, 235, 156), 16, Color(255, 26, 26, 32));
        Text(g, names[q], RectF(x, 20, 235, 22), 14, Color(255, 160, 160, 170));
        int v = (int)lround(Ease(950 + q, g_hist[q].empty() ? 0 : g_hist[q].back(), 8));
        wsprintfW(s, q < 2 ? L"%d%%" : L"%d KB/s", v); Text(g, s, RectF(x, 46, 235, 40), 28, Color(255, 240, 240, 245), true);
        float top_v = 100; if (q > 1) for (float f : g_hist[q]) top_v = max(top_v, f);
        top_v = Ease(960 + q, top_v, 6);
        float frac = min(1.f, (GetTickCount64() - g_sampleAt) / (float)c.perfMs); g_moving = true;
        GraphicsState st = g.Save(); g.SetClip(RectF(x + 12, top - 2, 211, 62), CombineModeIntersect);
        std::vector<PointF> pts;
        for (size_t j = 0; j < g_hist[q].size(); j++) pts.push_back(PointF(x + 223 + ((int)j - (int)g_hist[q].size() + 2 - frac) * 3.57f, top + 56 - 56 * g_hist[q][j] / top_v));
        Pen pen(A(Acc()), 2); if (pts.size() > 1) g.DrawCurve(&pen, pts.data(), (int)pts.size(), .3f);
        g.Restore(st);
    }
}
void Clips(Graphics& g) {
    Text(g, g_clips.empty() ? L"انسخ أي نص وهيظهر هنا" : L"اضغط على أي سطر عشان تنسخه", RectF(270, 6, 500, 22), 13, Acc());
    for (int i = 0; i < (int)g_clips.size(); i++) {
        std::wstring line = g_clips[i].substr(0, 120); for (auto& ch : line) if (ch < 32) ch = L' ';
        Button(g, RectF(220, 30.f + i * 24 - 24 * Ease(970, 0, 12), 600, 22), line.c_str(), 80 + i);
    }
}
const DWORD kAccents[] = {0x50DC64, 0x3B9DFF, 0xB77BFF, 0xFF6B9A, 0xFFA63D, 0x2FE0D0, 0xFF4D4D, 0xFFD60A, 0x8E8CFF, 0x00C2FF, 0xB8E62E, 0xD4AF37};
const DWORD kBacks[] = {0x000000, 0x08080C, 0x101A33, 0x241233, 0x0F261F, 0x2B1418, 0x3A3F4B, 0x0B2A33, 0x33240F, 0x1E1B4B};
void Quick(Graphics& g) {
    Text(g, L"وصول سريع", RectF(680, 8, 300, 22), 15, Acc(), true);
    const wchar_t* q[] = {L"يوتيوب", L"الراديو", L"مدير المهام", L"الآلة الحاسبة", L"إعدادات ويندوز", L"صاحي ساعة"};
    for (int i = 0; i < 6; i++) Button(g, RectF(835.f - (i % 2) * 155, 38.f + (i / 2) * 44, 145, 36), q[i], 100 + i, i == 5 && g_awake);
    Text(g, L"العادات", RectF(100, 8, 300, 22), 15, Acc(), true);
    int bits = DayValue(-g_day);
    for (int i = 0; i < (int)g_habits.size(); i++) Button(g, RectF(130, 34.f + i * 28, 250, 25), ((bits >> i & 1 ? L"● " : L"○ ") + g_habits[i]).c_str(), 110 + i, bits >> i & 1);
}
struct Site { const wchar_t *name, *mark, *url; DWORD color; };
const Site kSites[] = {
    {L"Google", L"G", L"https://www.google.com", 0x4285F4}, {L"YouTube", L"▶", L"https://www.youtube.com", 0xFF0000},
    {L"Facebook", L"f", L"https://www.facebook.com", 0x1877F2}, {L"Instagram", L"IG", L"https://www.instagram.com", 0xD6297B},
    {L"X", L"X", L"https://x.com", 0x222222}, {L"WhatsApp", L"W", L"https://web.whatsapp.com", 0x25D366},
    {L"Telegram", L"T", L"https://web.telegram.org", 0x229ED9}, {L"TikTok", L"♪", L"https://www.tiktok.com", 0x111111},
    {L"Gmail", L"M", L"https://mail.google.com", 0xEA4335}, {L"ChatGPT", L"AI", L"https://chatgpt.com", 0x10A37F},
    {L"Claude", L"C", L"https://claude.ai", 0xD97757}, {L"GitHub", L"GH", L"https://github.com", 0x444C56}};
void Sites(Graphics& g) {
    for (int i = 0; i < 12; i++) {
        float x = 207.f + (i % 6) * 110, y = 18.f + (i / 6) * 78; RectF hit(x, y, 76, 72), dot(x + 14, y, 48, 48);
        float h = Ease(1100 + i, hit.Contains(g_mouse) ? 1.f : 0.f), p = Ease(5150 + i, 0, 10);
        g_hits.push_back({hit, 150 + i}); dot.Inflate(h * 4 - p * 6, h * 4 - p * 6);
        DWORD v = kSites[i].color;
        if (!g_icon[i]) {
            std::lock_guard<std::mutex> l(g_lock);
            if (!g_iconPath[i].empty()) { g_icon[i].reset(Image::FromFile(g_iconPath[i].c_str())); g_iconPath[i].clear(); }
        }
        if (g_icon[i] && g_icon[i]->GetLastStatus() == Ok && g_alpha > .5f) {
            Round(g, dot, 14, Color(255, 245, 245, 248));
            RectF in = dot; in.Inflate(-9, -9); g.SetInterpolationMode(InterpolationModeHighQualityBicubic); g.DrawImage(g_icon[i].get(), in);
        } else {
            Round(g, dot, 14, Color(255, v >> 16 & 255, v >> 8 & 255, v & 255));
            Text(g, kSites[i].mark, dot, 18, Color(255, 255, 255, 255), true);
        }
        Text(g, kSites[i].name, RectF(x - 10, y + 52, 96, 20), 12, Color(255, 225, 225, 230));
    }
}
void Options(Graphics& g) {
    Text(g, L"الإعدادات", RectF(420, 8, 200, 22), 15, Acc(), true);
    Button(g, RectF(730, 40, 150, 34), c.en ? L"العربية" : L"English", 120);
    Button(g, RectF(570, 40, 150, 34), L"زجاج سائل", 121, c.glass); Button(g, RectF(410, 40, 150, 34), L"نظام 24 ساعة", 122, c.h24);
    Button(g, RectF(250, 40, 150, 34), L"شكل الآيفون", 123, c.floating);
    Text(g, L"لون التطبيق", RectF(730, 90, 150, 24), 13, Color(255, 220, 220, 225)); Text(g, L"لون الخلفية", RectF(730, 132, 150, 24), 13, Color(255, 220, 220, 225));
    for (int i = 0; i < 22; i++) {
        DWORD v = i < 12 ? kAccents[i] : kBacks[i - 12]; RectF r(690.f - (i < 12 ? i : i - 12) * 38, i < 12 ? 88.f : 130.f, 28, 28);
        float h = Ease(990 + i, r.Contains(g_mouse) ? 3.f : 0.f); g_hits.push_back({r, i < 12 ? 130 + i : 170 + i - 12}); r.Inflate(h, h);
        Round(g, r, r.Width / 2 - .1f, Color(255, v >> 16 & 255, v >> 8 & 255, v & 255));
        if (v == (i < 12 ? c.accent : c.bg)) { Pen ring(A(Color(255, 255, 255, 255)), 2); g.DrawEllipse(&ring, r); }
    }
}
void Glass(Graphics& g) {
    std::lock_guard<std::mutex> lock(g_lock);
    if (g_back.empty()) return;
    Bitmap img(g_bw, g_bh, g_bw * 4, PixelFormat32bppRGB, (BYTE*)g_back.data());
    g.SetInterpolationMode(InterpolationModeBilinear); g.DrawImage(&img, RectF(0, 0, W, 232), 0, 0, (REAL)g_bw, (REAL)g_bh, UnitPixel);
}
// Slow work runs here so it never stalls a frame: screen capture for the glass and system sampling
void Sample();
void Worker() {
    ULONGLONG sampled = 0;
    while (!g_quit) {
        RECT r; bool on; { std::lock_guard<std::mutex> l(g_lock); r = g_cap; on = g_capOn; }
        if (on && r.right > r.left) {
            int sw = max(1, (int)(r.right - r.left) / 12), sh = max(1, (int)(r.bottom - r.top) / 12);
            BITMAPINFO bi{}; bi.bmiHeader = {sizeof(BITMAPINFOHEADER), sw, -sh, 1, 32, BI_RGB}; void* bits;
            HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
            HBITMAP b = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
            if (b) {
                HGDIOBJ old = SelectObject(dc, b); SetStretchBltMode(dc, HALFTONE);
                StretchBlt(dc, 0, 0, sw, sh, screen, r.left, r.top, r.right - r.left, r.bottom - r.top, SRCCOPY); GdiFlush();
                std::vector<DWORD> px((DWORD*)bits, (DWORD*)bits + sw * sh);
                { std::lock_guard<std::mutex> l(g_lock); if (px != g_back) { g_back.swap(px); g_bw = sw; g_bh = sh; g_fresh = true; } }
                SelectObject(dc, old); DeleteObject(b);
            }
            DeleteDC(dc); ReleaseDC(nullptr, screen);
        }
        if (c.perf && GetTickCount64() - sampled >= (ULONGLONG)c.perfMs) { sampled = GetTickCount64(); Sample(); }
        Sleep(100);
    }
}
void FetchIcons() {
    CoInitialize(nullptr);
    for (int i = 0; i < 12 && !g_quit; i++) {
        std::wstring url = std::wstring(L"https://www.google.com/s2/favicons?sz=64&domain_url=") + kSites[i].url;
        wchar_t path[MAX_PATH];
        if (SUCCEEDED(URLDownloadToCacheFileW(nullptr, url.c_str(), path, MAX_PATH, 0, nullptr))) {
            std::lock_guard<std::mutex> l(g_lock); g_iconPath[i] = path;
        }
    }
    CoUninitialize();
}
void OnClipboard() {
    if (!c.clip || IsClipboardFormatAvailable(RegisterClipboardFormatW(L"ExcludeClipboardContentFromMonitorProcessing")) || !OpenClipboard(g_wnd)) return;
    if (HANDLE h = GetClipboardData(CF_UNICODETEXT)) {
        if (auto p = (const wchar_t*)GlobalLock(h)) {
            std::wstring v(p, wcsnlen(p, min((SIZE_T)20000, GlobalSize(h) / 2))); GlobalUnlock(h);
            if (!v.empty() && (g_clips.empty() || g_clips[0] != v)) { g_clips.push_front(v); g_ease[970] = 1; }
            if (g_clips.size() > 6) g_clips.pop_back();
        }
    }
    CloseClipboard();
}
void CopyText(const std::wstring& v) {
    if (!OpenClipboard(g_wnd)) return;
    EmptyClipboard();
    HGLOBAL h = GlobalAlloc(GMEM_MOVEABLE, (v.size() + 1) * 2);
    if (h) { memcpy(GlobalLock(h), v.c_str(), (v.size() + 1) * 2); GlobalUnlock(h); if (!SetClipboardData(CF_UNICODETEXT, h)) GlobalFree(h); }
    CloseClipboard();
}
void Home(Graphics& g, const SYSTEMTIME& t) {
    const Color white(255, 240, 240, 245), gray(255, 150, 150, 160), green = Acc();
    SYSTEM_POWER_STATUS ps{}; GetSystemPowerStatus(&ps); wchar_t s[128];
    if (c.battery && ps.BatteryLifePercent <= 100) { wsprintfW(s, L"%d%%", ps.BatteryLifePercent); Text(g, s, RectF(20, 8, 60, 20), 13, green, true); }
    // media controls (global media keys)
    Text(g, L"التحكم في الصوت", RectF(20, 45, 170, 30), 15, white, true);
    Button(g, RectF(25, 100, 46, 40), L"⏮", 1); Button(g, RectF(82, 100, 46, 40), L"⏯", 2); Button(g, RectF(139, 100, 46, 40), L"⏭", 3);
    // clock and dates
    Clock(t, s); Text(g, s, RectF(200, 40, 150, 34), 26, white, true);
    GetDateFormatEx(L"en-US", 0, &t, L"dddd, d MMM", s, 128, nullptr); Text(g, s, RectF(200, 76, 150, 22), 13, gray);
    SYSTEMTIME hj = Shift(t, c.hOff);
    if (GetDateFormatEx(L"ar-SA", 0, &hj, L"d MMMM yyyy", s, 128, nullptr)) Text(g, s, RectF(200, 125, 150, 24), 14, green, true);
    // weekly prayer ring
    int total = 0; FILETIME ft; SystemTimeToFileTime(&t, &ft);
    ULARGE_INTEGER u{{ft.dwLowDateTime, ft.dwHighDateTime}};
    for (int i = 0; i <= t.wDayOfWeek; i++) {
        ULARGE_INTEGER v = u; v.QuadPart -= 864000000000ULL * i; FILETIME f2{v.LowPart, v.HighPart};
        SYSTEMTIME day; FileTimeToSystemTime(&f2, &day);
        int bits = i ? DayValue(Key(day)) : g_done, n = 0;
        for (int b = 0; b < 5; b++) n += bits >> b & 1;
        total += n; float bh = Ease(910 + i, n * 6.f, 10, 0); Round(g, RectF(362.f + (t.wDayOfWeek - i) * 10, 150 - bh, 6, 6 + bh), 3, green);
    }
    int today = 0; for (int b = 0; b < 5; b++) today += g_done >> b & 1;
    Pen back(A(Acc(55)), 6), fore(A(green), 6);
    g.DrawEllipse(&back, 370, 45, 52, 52); g.DrawArc(&fore, 370, 45, 52, 52, -90, Ease(901, today * 72.f, 8, 0));
    wsprintfW(s, L"%d%%", today * 20); Text(g, s, RectF(366, 60, 60, 22), 14, green, true);
    wsprintfW(s, c.en ? L"Week %d%%" : L"الأسبوع %d%%", total * 100 / ((t.wDayOfWeek + 1) * 5)); Text(g, s, RectF(352, 100, 90, 18), 11, gray);
    // prayers, right to left
    const wchar_t* names[] = {L"الفجر", L"الظهر", L"العصر", L"المغرب", L"العشاء"};
    double now = t.wHour + t.wMinute / 60.0; int next = 0;
    while (next < 5 && g_pt[next] <= now) next++;
    double left = next < 5 ? g_pt[next] - now : g_pt[0] + 24 - now; int mins = (int)ceil(left * 60);
    wsprintfW(s, c.en ? L"%s in %dh %dm" : L"%s بعد %d س %d د", Tr(names[next % 5]).c_str(), mins / 60, mins % 60); Text(g, s, RectF(450, 20, 290, 22), 13, green, true);
    for (int i = 0; i < 5; i++) {
        RectF r(682.f - i * 58, 48, 52, 100); bool done = g_done >> i & 1;
        float h = Ease(920 + i, r.Contains(g_mouse) ? 1.f : 0.f, 16), m = Ease(930 + i, done ? 1.f : 0.f, 12);
        RectF box(r.X - h, r.Y - h * 3, r.Width + h * 2, r.Height + h * 3);
        Round(g, box, 12, Mix(i == next % 5 ? Acc(60) : Color(255, 28, 28, 34), Acc(95), h * .4f + m * .2f));
        Text(g, L"○", RectF(r.X, 54, 52, 28), 20, gray);
        if (m > .02f) Text(g, L"●", RectF(r.X, 54, 52, 28), 8 + 12 * m + 10 * m * (1 - m), green);
        Text(g, names[i], RectF(r.X, 86, 52, 22), 12, white, true);
        int pm = (int)lround(g_pt[i] * 60); wsprintfW(s, L"%d:%02d", (pm / 60 + 11) % 12 + 1, pm % 60);
        Text(g, s, RectF(r.X, 114, 52, 20), 12, gray); g_hits.push_back({r, 10 + i});
    }
    // tasks
    RectF in(755, 20, 265, 28); Round(g, in, 9, g_typing ? Color(255, 45, 45, 55) : Color(255, 30, 30, 36)); g_hits.push_back({in, 20});
    Text(g, g_input.empty() ? L"اكتب تاسك جديدة واضغط Enter" : g_input + (g_typing ? L"|" : L""), in, 13, g_input.empty() ? gray : white);
    for (int i = 0; i < (int)g_tasks.size(); i++) {
        int id = g_tasks[i].uid;
        float y = Ease(10000 + id, 55.f + i * 20), in_ = Ease(20000 + id, 1, 10, 0), m = Ease(30000 + id, g_tasks[i].done ? 1.f : 0.f);
        float dx = (1 - in_) * 60, keep = g_alpha; g_alpha *= in_;
        if (RectF(755, y, 265, 20).Contains(g_mouse)) Round(g, RectF(755, y, 265, 20), 8, Color(255, 30, 30, 38));
        Text(g, m > .5f ? L"●" : L"○", RectF(1000 + dx, y, 20, 20), 14 + 6 * m * (1 - m), Mix(gray, green, m));
        Text(g, g_tasks[i].text, RectF(785 + dx, y, 210, 20), 13, Mix(white, gray, m));
        Text(g, L"×", RectF(755 + dx, y, 24, 20), 15, gray); g_alpha = keep;
        g_hits.push_back({RectF(785, y, 235, 20), 30 + i}); g_hits.push_back({RectF(755, y, 24, 20), 40 + i});
    }
}

void Tools(Graphics& g) {
    const Color white(255, 240, 240, 245); wchar_t s[32];
    Text(g, L"تركيز", RectF(280, 25, 160, 24), 15, white, true);
    wsprintfW(s, L"%02d:%02d", g_left / 60, g_left % 60); Text(g, s, RectF(280, 55, 160, 44), 34, white, true);
    float done = Ease(940, max(0.f, min(1.f, 1 - g_left / (c.focus * 60.f))), 6);
    Round(g, RectF(290, 101, 140, 5), 2.5f, Acc(45)); Round(g, RectF(290, 101, 5 + 135 * done, 5), 2.5f, Acc());
    Button(g, RectF(290, 112, 42, 36), L"−", 50); Button(g, RectF(339, 112, 42, 36), g_run ? L"❚❚" : L"▶", 51, g_run); Button(g, RectF(388, 112, 42, 36), L"+", 52);
    Text(g, L"سبحة", RectF(600, 25, 120, 24), 15, white, true);
    RectF circle(625, 55, 70, 70); Pen p(A(Acc()), 5);
    float pop = Ease(5053, 0, 9) * 6; circle.Inflate(pop, pop);
    Pen faint(A(Acc(50)), 5); g.DrawEllipse(&faint, circle);
    g.DrawArc(&p, circle, -90, Ease(941, (g_sebha % c.round) * 360.f / c.round)); wsprintfW(s, L"%d", g_sebha); Text(g, s, circle, 22, white, true); g_hits.push_back({circle, 53});
    const wchar_t* z[] = {L"سبحان الله", L"الحمد لله", L"الله أكبر"};
    Text(g, z[(g_sebha / c.round) % 3], RectF(600, 128, 120, 22), 14, white);
    Button(g, RectF(630, 150, 60, 24), L"تصفير", 54);
}

void Paint() {
    SYSTEMTIME t; GetLocalTime(&t);
    if (Key(t) != g_day) { g_day = Key(t); g_done = DayValue(g_day); Prayers(t); }
    static LARGE_INTEGER prevPaint; LARGE_INTEGER now, f; QueryPerformanceCounter(&now); QueryPerformanceFrequency(&f);
    g_dt = min(.05f, float(now.QuadPart - prevPaint.QuadPart) / f.QuadPart); prevPaint = now; g_moving = false;
    POINT mp; RECT wr; GetCursorPos(&mp); GetWindowRect(g_wnd, &wr); g_mouse = PointF((mp.x - wr.left) / g_k, (mp.y - wr.top) / g_k);
    int pw = (int)(W * g_k), ph = (int)(H * g_k);
    static HDC dc; static HBITMAP bmp; static void* bits; static int cw, ch;
    HDC screen = GetDC(nullptr);
    if (!dc) dc = CreateCompatibleDC(screen);
    if (pw != cw || ph != ch) {
        BITMAPINFO bi{}; bi.bmiHeader = {sizeof(BITMAPINFOHEADER), pw, -ph, 1, 32, BI_RGB};
        HBITMAP next = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
        SelectObject(dc, next); if (bmp) DeleteObject(bmp); bmp = next; cw = pw; ch = ph;
    }
    memset(bits, 0, (size_t)pw * ph * 4);
    {
        Bitmap surface(pw, ph, pw * 4, PixelFormat32bppPARGB, (BYTE*)bits);
        Graphics g(&surface); g.SetSmoothingMode(SmoothingModeAntiAlias); g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        g.ScaleTransform(g_k, g_k); g_hits.clear();
        float o = max(0.f, g_open), w = min((float)W, c.idleW + (W - c.idleW) * o), h = 30 + (PANEL - 30) * o, x = (W - w) / 2;
        float rad = c.floating ? 15 + 19 * min(1.f, o) : 12 + 18 * min(1.f, o), top = c.floating ? 0 : -rad;
        Color bg(255, c.bg >> 16 & 255, c.bg >> 8 & 255, c.bg & 255);
        g_alpha = 1; SetWindowDisplayAffinity(g_wnd, c.glass ? 0x11 : 0);
        RectF body(x, top, w, h - top); g.SetClip(RectF(x, 0, w, h));
        if (c.glass) {
            GraphicsPath path; float d2 = rad * 2;
            path.AddArc(x, top, d2, d2, 180, 90); path.AddArc(x + w - d2, top, d2, d2, 270, 90);
            path.AddArc(x + w - d2, h - d2, d2, d2, 0, 90); path.AddArc(x, h - d2, d2, d2, 90, 90); path.CloseFigure();
            GraphicsState st = g.Save(); g.SetClip(&path, CombineModeIntersect); Glass(g);
            Round(g, body, rad, Color(165, bg.GetR(), bg.GetG(), bg.GetB()));
            LinearGradientBrush gloss(PointF(0, -1), PointF(0, h * .55f + 1), Color(60, 255, 255, 255), Color(0, 255, 255, 255));
            g.FillRectangle(&gloss, x, 0.f, w, h * .55f); g.Restore(st);
            Pen rim(Color(90, 255, 255, 255), 1.3f); g.DrawPath(&rim, &path);
        } else Round(g, body, rad, bg);
        float fade = max(0.f, min(1.f, (o - .65f) / .35f));
        if (fade == 0 && c.idleClock) {
            wchar_t s[128]; Clock(t, s);
            for (auto& task : g_tasks) if (!task.done) { wsprintfW(s, L"• %.40s", task.text.c_str()); break; }
            if (g_run) wsprintfW(s, L"⏱ %02d:%02d", g_left / 60, g_left % 60);
            Text(g, s, RectF(x, 4, w, 22), 14, Color(255, 240, 240, 245), true); }
        if (fade > 0) {
            g_alpha = fade * (1 - g_slide);
            GraphicsState state = g.Save(); g.TranslateTransform(g_slide * 45 * g_dir, (fade - 1) * 12);
            if (g_tab == 0) Home(g, t); else if (g_tab == 1) Tools(g); else if (g_tab == 2) Calendar(g, t); else if (g_tab == 3) Perf(g); else if (g_tab == 4) Clips(g); else if (g_tab == 5) Quick(g); else if (g_tab == 6) Options(g); else Sites(g);
            g.Restore(state);
        }
        g.ResetClip();
        if (c.floating && o < .33f) {  // detached round bubble, like the iPhone split island
            g_alpha = max(0.f, 1 - o * 3);
            SYSTEM_POWER_STATUS ps{}; GetSystemPowerStatus(&ps);
            int bat = ps.BatteryLifePercent <= 100 ? ps.BatteryLifePercent : 100;
            float part = g_run ? g_left / (c.focus * 60.f) : bat / 100.f;
            RectF dot(x + w + 8, 0, 30, 30); Round(g, dot, 14.9f, bg);
            Pen faint(A(Acc(60)), 3), arc(A(Acc()), 3); g.DrawEllipse(&faint, x + w + 14, 6.f, 18.f, 18.f);
            g.DrawArc(&arc, x + w + 14, 6.f, 18.f, 18.f, -90, 360 * part);
            g_alpha = 1;
        }
        if (fade > 0) {
            g_alpha = fade; Round(g, RectF(347, 190, 346, 38), 19, bg);
            const wchar_t* icons[] = {L"⌂", L"⏱", L"▦", L"📈", L"📋", L"⚡", L"⚙", L"🌐"}; int on[] = {1, 1, c.cal, c.perf, c.clip, 1, 1, 1};
            Round(g, RectF(Ease(980, 355.f + g_tab * 42, 16) - 2, 193, 41, 32), 12, Acc(120));
            for (int i = 0; i < 8; i++) if (on[i]) Button(g, RectF(355.f + i * 42, 195, 37, 28), icons[i], 60 + i);
        }
        g_alpha = 1;
    }
    MONITORINFO mi{sizeof(mi)}; GetMonitorInfoW(MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY), &mi);
    POINT dst{(mi.rcMonitor.left + mi.rcMonitor.right - pw) / 2, mi.rcMonitor.top + c.top + (c.floating ? (int)(8 * g_k) : 0)}, src{0, 0}; SIZE sz{pw, g_open > .01f ? ph : min(ph, (int)(34 * g_k) + 1)};
    BLENDFUNCTION bf{AC_SRC_OVER, 0, (BYTE)(c.opacity * 255 / 100), AC_SRC_ALPHA};
    UpdateLayeredWindow(g_wnd, screen, &dst, &sz, dc, &src, 0, &bf, ULW_ALPHA);
    ReleaseDC(nullptr, screen);
}

void Media(BYTE vk) { keybd_event(vk, 0, 0, 0); keybd_event(vk, 0, KEYEVENTF_KEYUP, 0); }

void Click(int id) {
    g_ease[5000 + id] = 1;
    if (id == 1) Media(VK_MEDIA_PREV_TRACK);
    if (id == 2) Media(VK_MEDIA_PLAY_PAUSE);
    if (id == 3) Media(VK_MEDIA_NEXT_TRACK);
    if (id >= 10 && id < 15) { g_done ^= 1 << (id - 10); wchar_t n[32]; wsprintfW(n, L"d%d", g_day); Wh_SetIntValue(n, g_done); }
    if (id == 20) { g_typing = true; SetForegroundWindow(g_wnd); SetFocus(g_wnd); }
    if (id >= 30 && id < 36) { g_tasks[id - 30].done ^= 1; SaveTasks(); }
    if (id >= 40 && id < 46) { g_tasks.erase(g_tasks.begin() + (id - 40)); SaveTasks(); }
    if (id == 50 && g_left > 300) g_left -= 300;
    if (id == 51) { g_run = !g_run; g_last = GetTickCount64(); }
    if (id == 52 && g_left < 5400) g_left += 300;
    if (id == 53) { Wh_SetIntValue(L"sebha", ++g_sebha); if (c.sSound && g_sebha % c.round == 0) MessageBeep(MB_OK); }
    if (id == 54) Wh_SetIntValue(L"sebha", g_sebha = 0);
    if (id >= 60 && id < 68 && g_tab != id - 60) { g_dir = id - 60 > g_tab ? 1 : -1; g_tab = id - 60; g_slide = 1; }
    if (id >= 100 && id < 105) {
        const wchar_t* url[] = {L"https://www.youtube.com", g_radio.c_str(), L"taskmgr.exe", L"calc.exe", L"ms-settings:"};
        if (id != 101 || g_radio.rfind(L"https://", 0) == 0) ShellExecuteW(nullptr, L"open", url[id - 100], nullptr, nullptr, SW_SHOWNORMAL);
    }
    if (id >= 150 && id < 162) ShellExecuteW(nullptr, L"open", kSites[id - 150].url, nullptr, nullptr, SW_SHOWNORMAL);
    if (id == 105) { g_awake = g_awake ? 0 : GetTickCount64() + 3600000; SetThreadExecutionState(ES_CONTINUOUS | (g_awake ? ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED : 0)); }
    if (id >= 110 && id < 115) { wchar_t n[32]; wsprintfW(n, L"d%d", -g_day); Wh_SetIntValue(n, DayValue(-g_day) ^ (1 << (id - 110))); }
    if (id == 120) Wh_SetIntValue(L"ui_en", c.en = !c.en);
    if (id == 121) Wh_SetIntValue(L"ui_glass", c.glass = !c.glass);
    if (id == 122) Wh_SetIntValue(L"ui_h24", c.h24 = !c.h24);
    if (id == 123) Wh_SetIntValue(L"ui_float", c.floating = !c.floating);
    if (id >= 130 && id < 142) Wh_SetIntValue(L"ui_accent", c.accent = kAccents[id - 130]);
    if (id >= 170 && id < 180) Wh_SetIntValue(L"ui_bg", c.bg = kBacks[id - 170]);
    if (id == 70) { g_month--; g_dir = -1; g_slide = 1; }
    if (id == 71) { g_month++; g_dir = 1; g_slide = 1; }
    if (id == 72) g_month = 0;
    if (id >= 80 && id < 80 + (int)g_clips.size()) CopyText(g_clips[id - 80]);
}

void Load();
LRESULT CALLBACK Proc(HWND h, UINT m, WPARAM wp, LPARAM lp) {
    if (m == WM_LBUTTONUP) {
        float x = GET_X_LPARAM(lp) / g_k, y = GET_Y_LPARAM(lp) / g_k;
        g_typing = false; g_clicked = true;
        for (auto& hit : g_hits) if (hit.r.Contains(x, y)) { Click(hit.id); break; }
        Paint(); return 0;
    }
    if (m == WM_CHAR && g_typing) {
        if (wp == VK_RETURN) {
            if (!g_input.empty() && g_tasks.size() < 6) { g_tasks.push_back({g_input, false}); g_input.clear(); SaveTasks(); }
        } else if (wp == VK_BACK) { if (!g_input.empty()) g_input.pop_back(); }
        else if (wp == VK_ESCAPE) g_typing = false;
        else if (wp >= 32 && g_input.size() < 60) g_input += (wchar_t)wp;
        Paint(); return 0;
    }
    if (m == WM_KILLFOCUS) g_typing = false;
    if (m == WM_CLIPBOARDUPDATE) { OnClipboard(); return 0; }
    if (m == WM_APP) { for (PCWSTR n : {L"ui_en", L"ui_glass", L"ui_h24", L"ui_float", L"ui_accent", L"ui_bg"}) Wh_SetIntValue(n, -1); Load(); Paint(); return 0; }
    if (m == WM_TIMER) {
        static ULONGLONG painted, seen; static LARGE_INTEGER last; static double prev = -1;
        LARGE_INTEGER now, f; QueryPerformanceCounter(&now); QueryPerformanceFrequency(&f);
        float dt = min(.05f, float(now.QuadPart - last.QuadPart) / f.QuadPart); last = now;
        ULONGLONG tick = GetTickCount64();
        static bool full = false; static ULONGLONG checked;
        if (tick - checked > 500) {
            checked = tick; QUERY_USER_NOTIFICATION_STATE q{};
            bool f2 = c.hideFs && SUCCEEDED(SHQueryUserNotificationState(&q)) && (q == QUNS_BUSY || q == QUNS_RUNNING_D3D_FULL_SCREEN);
            if (f2 != full) { full = f2; ShowWindow(h, full ? SW_HIDE : SW_SHOWNOACTIVATE); }
        }
        POINT p; GetCursorPos(&p); RECT r; GetWindowRect(h, &r); int cx = (r.left + r.right) / 2;
        bool small = abs(p.x - cx) < c.idleW / 2 * g_k && p.y >= r.top && p.y < r.top + 30 * g_k;
        bool inside = g_open > .05f ? PtInRect(&r, p) : small;
        if (!inside) g_clicked = false;
        if (inside && (!c.click || g_clicked || g_open > .9f)) seen = tick;
        float target = g_typing || (seen && tick - seen <= (ULONGLONG)c.delay) || (inside && (!c.click || g_clicked)) ? 1.f : 0.f;
        float before = g_open, sp = c.speed / 100.f, k = 260 * sp * sp, damp = 2 * sqrtf(k) * (1 - c.bounce / 140.f);
        for (int i = 0; i < 4; i++) { g_vel += ((target - g_open) * k - g_vel * damp) * dt / 4; g_open += g_vel * dt / 4; }
        if (fabs(target - g_open) < .002f && fabs(g_vel) < .02f) { g_open = target; g_vel = 0; }
        static POINT lastMouse;
        bool moved = g_open > 0 && (p.x != lastMouse.x || p.y != lastMouse.y); lastMouse = p;
        bool dirty = before != g_open || g_slide > 0 || moved || (g_moving && g_open > 0);
        g_slide = g_slide < .01f ? 0 : g_slide * expf(-14 * sp * dt);
        { std::lock_guard<std::mutex> l(g_lock); g_cap = {r.left, r.top, r.right, r.top + (LONG)(232 * g_k)}; g_capOn = c.glass && !full; }
        if (g_fresh.exchange(false)) dirty = true;
        SYSTEMTIME t; GetLocalTime(&t); double hour = t.wHour + t.wMinute / 60.0 + t.wSecond / 3600.0;
        if (c.pSound && prev >= 0) for (double pt : g_pt) if (prev < pt && hour >= pt && hour - pt < .02) MessageBeep(MB_ICONEXCLAMATION);
        prev = hour;
        if (g_awake && tick >= g_awake) { g_awake = 0; SetThreadExecutionState(ES_CONTINUOUS); MessageBeep(MB_ICONASTERISK); dirty = true; }
        if (g_run) {
            while (GetTickCount64() - g_last >= 1000 && g_left > 0) { g_last += 1000; g_left--; dirty = true; }
            if (g_left == 0) { g_run = false; g_left = c.focus * 60; MessageBeep(MB_ICONASTERISK); dirty = true; }
        }
        if (dirty || GetTickCount64() - painted > 500u) { painted = GetTickCount64(); Paint(); }
        return 0;
    }
    if (m == WM_CLOSE) { DestroyWindow(h); return 0; }
    if (m == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProcW(h, m, wp, lp);
}

double Setting(PCWSTR name, double fallback) {
    PCWSTR s = Wh_GetStringSetting(name); double v = *s ? wcstod(s, nullptr) : fallback; Wh_FreeStringSetting(s); return v;
}

DWORD Hex(PCWSTR name, DWORD fallback) {
    PCWSTR s = Wh_GetStringSetting(name); wchar_t* end; DWORD v = wcstoul(s, &end, 16);
    bool ok = end - s == 6 && !*end; Wh_FreeStringSetting(s); return ok ? v : fallback;
}
void Load() {
    auto I = [](PCWSTR n, int lo, int hi) { return max(lo, min(hi, (int)Wh_GetIntSetting(n))); };
    c = {Hex(L"accent", 0x50DC64), Hex(L"background", 0x08080C), I(L"opacity", 30, 100), I(L"scale", 50, 200), I(L"topOffset", 0, 500), I(L"idleWidth", 100, 500),
         I(L"idleClock", 0, 1), I(L"speed", 30, 300), I(L"bounce", 0, 80), I(L"openOnClick", 0, 1), I(L"closeDelay", 0, 5000), I(L"hideFullscreen", 0, 1),
         I(L"clock24", 0, 1), I(L"seconds", 0, 1), I(L"battery", 0, 1), I(L"hanafi", 0, 1), I(L"prayerSound", 0, 1), I(L"prayerOffset", -30, 30),
         I(L"hijriOffset", -3, 3), I(L"weekStart", 0, 6), I(L"focusMinutes", 5, 90), I(L"sebhaRound", 1, 1000), I(L"sebhaSound", 0, 1), I(L"perfMs", 500, 10000),
         I(L"calendarPage", 0, 1), I(L"perfPage", 0, 1), I(L"clipPage", 0, 1), Setting(L"fajrAngle", 19.5), Setting(L"ishaAngle", 17.5)};
    auto U = [](PCWSTR n, int v) { int x = Wh_GetIntValue(n, -1); return x < 0 ? v : x; };
    c.en = U(L"ui_en", I(L"english", 0, 1)); c.glass = U(L"ui_glass", I(L"glass", 0, 1)); c.h24 = U(L"ui_h24", c.h24);
    c.floating = U(L"ui_float", I(L"floating", 0, 1)); c.accent = U(L"ui_accent", c.accent); c.bg = U(L"ui_bg", c.bg);
    PCWSTR rs = Wh_GetStringSetting(L"radioUrl"); g_radio = rs; Wh_FreeStringSetting(rs);
    PCWSTR hs = Wh_GetStringSetting(L"habits"); std::wstring one; g_habits.clear();
    for (const wchar_t* p = hs;; p++) {
        if (*p && *p != L',') { one += *p; continue; }
        if (!one.empty() && g_habits.size() < 5) g_habits.push_back(one);
        one.clear(); if (!*p) break;
    }
    Wh_FreeStringSetting(hs);
    g_lat = Setting(L"latitude", 30.0444); g_lon = Setting(L"longitude", 31.2357);
    if (!g_run) g_left = c.focus * 60;
    g_tab = I(L"startPage", 0, 4); if ((g_tab == 2 && !c.cal) || (g_tab == 3 && !c.perf) || (g_tab == 4 && !c.clip)) g_tab = 0;
    if (!c.clip) g_clips.clear();
    g_day = 0;
    HDC dc = GetDC(nullptr);
    g_k = min(GetDeviceCaps(dc, LOGPIXELSX) / 96.f * c.scale / 100.f, (float)GetSystemMetrics(SM_CXSCREEN) / W); ReleaseDC(nullptr, dc);
}
void Run(HANDLE ready) {
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    ULONG_PTR token; GdiplusStartupInput in; GdiplusStartup(&token, &in, nullptr);
    Load();
    g_sebha = Wh_GetIntValue(L"sebha", 0);
    for (int i = 0; i < min(6, Wh_GetIntValue(L"count", 0)); i++) {
        wchar_t n[16], v[80] = L""; wsprintfW(n, L"t%d", i);
        if (Wh_GetStringValue(n, v, 80)) g_tasks.push_back({v + 1, v[0] == L'1'});
    }
    WNDCLASSW wc{}; wc.lpfnWndProc = Proc; wc.hInstance = GetModuleHandleW(nullptr); wc.lpszClassName = L"DynamicIslandPanel";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW); RegisterClassW(&wc);
    g_wnd = CreateWindowExW(WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW, wc.lpszClassName, L"", WS_POPUP, 0, 0, W, H, nullptr, nullptr, wc.hInstance, nullptr);
    if (g_wnd) {
        ShowWindow(g_wnd, SW_SHOWNOACTIVATE); Paint(); AddClipboardFormatListener(g_wnd); timeBeginPeriod(1); g_quit = false; g_worker = std::thread(Worker); g_net = std::thread(FetchIcons);
    }
    SetEvent(ready);
    MSG msg{};
    while (g_wnd && msg.message != WM_QUIT) {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) break;
            TranslateMessage(&msg); DispatchMessageW(&msg);
        }
        if (msg.message == WM_QUIT) break;
        SendMessageW(g_wnd, WM_TIMER, 1, 0);
        // while something moves, follow the monitor refresh rate; otherwise rest
        if ((g_moving && g_open > 0) || g_slide > 0 || g_vel != 0) { if (FAILED(DwmFlush())) Sleep(8); }
        else MsgWaitForMultipleObjects(0, nullptr, FALSE, 15, QS_ALLINPUT);
    }
    g_quit = true; if (g_worker.joinable()) g_worker.join(); if (g_net.joinable()) g_net.join();
    for (auto& i : g_icon) i.reset();
    g_fonts.clear(); timeEndPeriod(1); UnregisterClassW(wc.lpszClassName, wc.hInstance); GdiplusShutdown(token);
}
}  // namespace

BOOL WhTool_ModInit() {
    HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_thread = std::thread(Run, ready);
    WaitForSingleObject(ready, INFINITE); CloseHandle(ready);
    return g_wnd != nullptr;
}
void WhTool_ModSettingsChanged() { if (g_wnd) PostMessageW(g_wnd, WM_APP, 0, 0); }
void WhTool_ModUninit() {
    if (g_wnd) PostMessageW(g_wnd, WM_CLOSE, 0, 0);
    if (g_thread.joinable()) g_thread.join();
}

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
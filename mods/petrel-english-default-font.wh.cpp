// ==WindhawkMod==
// @id              petrel-english-default-font
// @name            Petrel English Default Font
// @name:zh-CN      Petrel 英文默认字体修复
// @description     Replaces the Chinese Windows default GUI font (SimSun 9pt) with Microsoft Sans Serif 8pt for Petrel only, fixing truncated panel labels.
// @description:zh-CN 仅针对 Petrel 进程，将中文 Windows 的默认 GUI 字体（宋体 9pt）替换为英文系统默认字体（Microsoft Sans Serif 8pt），解决 Panel 面板缺字与截断问题。
// @version         1.2.0
// @author          mengwangjingan
// @github          https://github.com/mengwangjingan
// @homepage        https://github.com/mengwangjingan/petrel-english-default-font
// @include         Petrel.exe
// @compilerOptions -lgdi32
// @license         MIT
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Petrel English Default Font

On Simplified Chinese Windows, the legacy GDI stock font
`GetStockObject(DEFAULT_GUI_FONT)` resolves to **SimSun 9pt** (whose half-width
Latin glyphs are monospaced and wider than Western proportional fonts), causing
labels and buttons inside Schlumberger Petrel panels to be clipped or truncated.

This mod hooks `GetStockObject(DEFAULT_GUI_FONT)` and `DeleteObject` **only
inside `Petrel.exe`** and substitutes it with the English Windows default GUI
font (**Microsoft Sans Serif 8pt**, dynamically scaled to match your display
DPI), without changing the Windows display language, system locale, or registry.

## Tested Environment
- **OS**: Windows 11 26H2 (Simplified Chinese)
- **App**: Petrel 2022

## Usage
1. Enable this mod (works **out of the box** — no settings changes required).
2. Fully close and restart **Petrel** so `.NET` / Win32 picks up the new default
   font at startup (restarting Petrel is also required after changing settings
   or disabling the mod).

## Before & After

### Dialog panel (`Import multiple well paths`)

| Before (SimSun 9pt) | After (Microsoft Sans Serif 8pt) |
| --- | --- |
| ![Before - Dialog panel](https://raw.githubusercontent.com/mengwangjingan/petrel-english-default-font/main/images/before-dialog.png) | ![After - Dialog panel](https://raw.githubusercontent.com/mengwangjingan/petrel-english-default-font/main/images/after-dialog.png) |

### Sidebar panels (`Input` / `Models`)

| Before (SimSun 9pt) | After (Microsoft Sans Serif 8pt) |
| --- | --- |
| ![Before - Sidebar panels](https://raw.githubusercontent.com/mengwangjingan/petrel-english-default-font/main/images/before-panel.png) | ![After - Sidebar panels](https://raw.githubusercontent.com/mengwangjingan/petrel-english-default-font/main/images/after-panel.png) |

---

# Petrel 英文默认字体修复

在简体中文 Windows 环境下，传统 GDI 接口 `GetStockObject(DEFAULT_GUI_FONT)` 默认返回**宋体（SimSun，9pt）**，其半角英文字母等宽且偏宽，容易导致 Petrel 固定尺寸 Panel 面板中的英文文字被截断、显示不全。

本模组**仅针对 `Petrel.exe` 单进程**拦截 `GetStockObject(DEFAULT_GUI_FONT)` 与 `DeleteObject`，将默认 GUI 字体替换为英文版 Windows 标准字体（**Microsoft Sans Serif 8pt**，并按系统缩放比例自动适配 100% / 125% / 150% / 200% DPI），无需切换 Windows 显示语言、无需安装英文语言包，也无需修改注册表或系统区域设置。

上方 **Before & After** 展示了导入对话框和侧边栏的效果对比，左图为启用前，右图为启用后。

## 测试环境
- **操作系统**：Windows 11 26H2（简体中文）
- **软件版本**：Petrel 2022

## 使用说明
1. 启用本模组即可，**开箱即用，无需修改任何默认配置参数**。
2. **完全退出并重新启动 Petrel** 后生效（修改设置或停用模组后同样需要重启 Petrel）。
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- fontName: Microsoft Sans Serif
  $name: Font name
  $name:zh-CN: 字体名称
  $description: "Must be an installed TrueType font (e.g. Microsoft Sans Serif, Tahoma, or Segoe UI). Do not use the legacy bitmap font MS Sans Serif."
  $description:zh-CN: "必须填写已安装的 TrueType 字体（推荐 Microsoft Sans Serif、Tahoma 或 Segoe UI）。切勿填写旧版点阵字体 MS Sans Serif，否则 .NET GDI+ 会报错。"
- fontSizePt: 8
  $name: Font size (pt)
  $name:zh-CN: 字号（pt）
  $description: "Scales relative to the 9pt Simplified Chinese Windows stock font (8 gives -11px at 96 DPI / 8.25pt in .NET, -21px at 192 DPI; on non-9pt locales such as English 8pt, a value of 8 scales slightly smaller). Set to 0 to keep the original height."
  $description:zh-CN: "基于简体中文 Windows 默认的 9pt 宋体按比例换算（默认 8 对应英文 Windows 标准：96 DPI 下 -11px / .NET 中 8.25pt，192 DPI 下 -21px；在非 9pt 系统区域下会略微偏小）。填 0 表示保留系统原始高度。"
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <windhawk_utils.h>
#include <atomic>
#include <cwchar>
#include <mutex>
#include <string>
#include <vector>

using GetStockObject_t = decltype(&GetStockObject);
using DeleteObject_t = decltype(&DeleteObject);

static GetStockObject_t pOrig_GetStockObject_Gdi32 = nullptr;
static GetStockObject_t pOrig_GetStockObject_Full = nullptr;
static DeleteObject_t pOrig_DeleteObject = nullptr;

static std::mutex g_mutex;
static std::wstring g_fontName = L"Microsoft Sans Serif";
static int g_fontSizePt = 8;
static std::vector<HFONT> g_retiredFonts;

static std::atomic<HFONT> g_customFont{nullptr};
static std::atomic<int> g_cachedOrigHeight{0};
static std::atomic<bool> g_hasRetiredFonts{false};

static void LoadSettings() {
    WindhawkUtils::StringSetting raw =
        WindhawkUtils::StringSetting::make(L"fontName");
    std::wstring name = *raw.get() ? raw.get() : L"Microsoft Sans Serif";
    int sizePt = Wh_GetIntSetting(L"fontSizePt");

    std::lock_guard<std::mutex> lock(g_mutex);
    g_fontName = std::move(name);
    g_fontSizePt = sizePt;
}

static void RebuildFont(int origHeightHint = 0) {
    std::wstring fontName;
    int fontSizePt;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        fontName = g_fontName;
        fontSizePt = g_fontSizePt;
    }

    LOGFONTW lf = {};
    HFONT origFont = (HFONT)(pOrig_GetStockObject_Gdi32
                                 ? pOrig_GetStockObject_Gdi32(DEFAULT_GUI_FONT)
                                 : GetStockObject(DEFAULT_GUI_FONT));
    if (origFont) {
        GetObjectW(origFont, sizeof(lf), &lf);
    }

    int origH = origHeightHint ? origHeightHint : (lf.lfHeight ? lf.lfHeight : -12);
    lf.lfHeight = (fontSizePt > 0) ? MulDiv(origH, fontSizePt, 9) : origH;
    lf.lfWidth = 0;
    lf.lfWeight = FW_NORMAL;
    lf.lfCharSet = DEFAULT_CHARSET;
    lf.lfOutPrecision = OUT_DEFAULT_PRECIS;
    lf.lfClipPrecision = CLIP_DEFAULT_PRECIS;
    lf.lfQuality = DEFAULT_QUALITY;
    lf.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
    wcsncpy(lf.lfFaceName, fontName.c_str(), LF_FACESIZE - 1);
    lf.lfFaceName[LF_FACESIZE - 1] = L'\0';

    if (HFONT newFont = CreateFontIndirectW(&lf)) {
        std::lock_guard<std::mutex> lock(g_mutex);
        if (HFONT oldFont = g_customFont.exchange(newFont, std::memory_order_acq_rel)) {
            g_retiredFonts.push_back(oldFont);
            g_hasRetiredFonts.store(true, std::memory_order_release);
        }
        g_cachedOrigHeight.store(origH, std::memory_order_release);
        Wh_Log(L"DEFAULT_GUI_FONT -> %s, %dpt (origH=%d, newH=%d)",
               lf.lfFaceName, fontSizePt, origH, lf.lfHeight);
    }
}

static HGDIOBJ HandleGetStockObject(int i, GetStockObject_t origFn) {
    static thread_local bool t_inHook = false;
    if (i != DEFAULT_GUI_FONT || t_inHook) {
        return origFn(i);
    }

    t_inHook = true;
    LOGFONTW origLf = {};
    if (HFONT origFont = (HFONT)origFn(DEFAULT_GUI_FONT);
        origFont && GetObjectW(origFont, sizeof(origLf), &origLf) > 0 &&
        origLf.lfHeight != 0 &&
        origLf.lfHeight != g_cachedOrigHeight.load(std::memory_order_acquire)) {
        RebuildFont(origLf.lfHeight);
    }
    t_inHook = false;

    HFONT h = g_customFont.load(std::memory_order_acquire);
    return h ? h : origFn(i);
}

static HGDIOBJ WINAPI Hook_GetStockObject_Gdi32(int i) {
    return HandleGetStockObject(i, pOrig_GetStockObject_Gdi32);
}

static HGDIOBJ WINAPI Hook_GetStockObject_Full(int i) {
    return HandleGetStockObject(i, pOrig_GetStockObject_Full);
}

static BOOL WINAPI Hook_DeleteObject(HGDIOBJ ho) {
    if (ho) {
        if (ho == g_customFont.load(std::memory_order_acquire)) {
            return TRUE;
        }
        if (g_hasRetiredFonts.load(std::memory_order_acquire)) {
            std::lock_guard<std::mutex> lock(g_mutex);
            for (HFONT old : g_retiredFonts) {
                if (ho == old) {
                    return TRUE;
                }
            }
        }
    }
    return pOrig_DeleteObject(ho);
}

BOOL Wh_ModInit() {
    LoadSettings();
    RebuildFont();

    HMODULE hGdi32 = GetModuleHandleW(L"gdi32.dll");
    HMODULE hFull = GetModuleHandleW(L"gdi32full.dll");

    auto pGdi32 = hGdi32 ? reinterpret_cast<GetStockObject_t>(
                               GetProcAddress(hGdi32, "GetStockObject"))
                         : nullptr;
    auto pFull = hFull ? reinterpret_cast<GetStockObject_t>(
                             GetProcAddress(hFull, "GetStockObject"))
                       : nullptr;
    auto pDel = hGdi32 ? reinterpret_cast<DeleteObject_t>(
                             GetProcAddress(hGdi32, "DeleteObject"))
                       : nullptr;

    if (!pGdi32 || !WindhawkUtils::SetFunctionHook(
                       pGdi32, Hook_GetStockObject_Gdi32,
                       &pOrig_GetStockObject_Gdi32)) {
        Wh_Log(L"Failed to hook gdi32!GetStockObject");
    }
    if (pFull && pFull != pGdi32 &&
        !WindhawkUtils::SetFunctionHook(pFull, Hook_GetStockObject_Full,
                                        &pOrig_GetStockObject_Full)) {
        Wh_Log(L"Failed to hook gdi32full!GetStockObject");
    }
    if (!pDel || !WindhawkUtils::SetFunctionHook(pDel, Hook_DeleteObject,
                                                 &pOrig_DeleteObject)) {
        Wh_Log(L"Failed to hook gdi32!DeleteObject");
    }
    return TRUE;
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    g_cachedOrigHeight.store(0, std::memory_order_release);
    RebuildFont();
}

void Wh_ModUninit() {
    std::vector<HFONT> retired;
    {
        std::lock_guard<std::mutex> lock(g_mutex);
        retired.swap(g_retiredFonts);
        g_hasRetiredFonts.store(false, std::memory_order_release);
    }
    if (HFONT cur = g_customFont.exchange(nullptr, std::memory_order_acq_rel)) {
        DeleteObject(cur);
    }
    for (HFONT old : retired) {
        DeleteObject(old);
    }
}

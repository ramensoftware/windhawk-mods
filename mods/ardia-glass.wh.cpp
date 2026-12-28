// ==WindhawkMod==
// @id              ardia-glass
// @name            Ardia Glass
// @description     Frosted, clear or liquid glass for the Ardia browser's sidebar and window border, with a smooth (band-free) gradient. Web pages stay opaque.
// @version         0.5
// @author          s-rosen
// @github          https://github.com/s-rosen
// @include         Ardia.exe
// @architecture    amd64
// @compilerOptions -ld3d11 -ldxguid -ldwmapi -lcomctl32 -lole32 -loleaut32 -lruntimeobject
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Ardia Glass

Ardia on Windows always paints an opaque background behind its sidebar. This
mod makes that one background layer translucent and puts glass behind it. Text,
icons and web pages are not changed.

Liquid glass, with another window sliding behind the sidebar:

![Liquid glass bending colored rings behind the sidebar](https://raw.githubusercontent.com/s-rosen/windhawk-mods/ardia-glass-images/ardia-glass-liquid-windows.jpg)

Liquid glass over the wallpaper:

![Liquid glass over a wallpaper with a lantern](https://raw.githubusercontent.com/s-rosen/windhawk-mods/ardia-glass-images/ardia-glass-liquid-wallpaper.jpg)

Acrylic, in light mode:

![Acrylic sidebar and border over a snowy wallpaper](https://raw.githubusercontent.com/s-rosen/windhawk-mods/ardia-glass-images/ardia-glass-acrylic.jpg)

* **Acrylic**: Windows' own blur.
* **Clear glass**: no blur.
* **Liquid glass**: the mod draws the glass itself, blurred and bent at the
  edges. It shows either the wallpaper only, or also the windows behind Ardia.
  To do that it captures the desktop, and those windows, on the graphics card.
  Nothing is saved or sent. Windows that block screen capture are left out. This
  look uses more graphics power than the others.
* **Opaque**: no glass, only the smooth gradient.

It also redraws the background gradient smoothly, so it has no visible bands.

* Works on the Direct3D calls Ardia makes. It contains no addresses inside
  Ardia's own files. It recognizes the background by how Ardia draws it, so an
  Ardia update can break it. If the glass or the images in Ardia's sidebar look
  wrong after an update, disable the mod.
* Acrylic needs Windows 11 22H2 or later, and liquid glass needs a version of
  Windows that can capture windows without a border. Otherwise the window stays
  opaque.
* To switch it off, disable the mod in Windhawk. No restart is needed.
* Changes show the next time Ardia redraws: move the mouse over the sidebar.

## Tested with

Ardia 0.2.53 on Windows 11 (64-bit), on one PC with an NVIDIA graphics card.
Not tested: Windows 10, other graphics cards, several monitors, laptops on
battery, switching HDR on or off, and game streaming that changes the display.

This is an unofficial mod, not made by or affiliated with Ardia.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- look: acrylic
  $name: Look
  $options:
  - acrylic: Acrylic (Windows blur)
  - clear: Clear glass (no blur)
  - liquid: Liquid glass (wallpaper only)
  - liquidall: Liquid glass (wallpaper and windows behind)
  - opaque: Opaque, smooth gradient only
- tint: 30
  $name: Theme color strength (percent)
  $description: How strongly Ardia's theme color covers the glass. 0 shows bare glass. Higher values are easier to read. Try about 30 for acrylic and about 12 for liquid glass, which is already darkened or lightened to match the theme. Not used by the opaque look.
- keepActive: true
  $name: Stay glass when another window is in use
  $description: Only for acrylic, which Windows turns solid when a window is not in use. This keeps Ardia's frame drawn as if it were in use. It does not take focus.
- smooth: true
  $name: Smooth gradient
  $description: Removes visible bands from the background gradient.
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <commctrl.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <dwmapi.h>
#include <dxgi1_3.h>
#include <algorithm>
#include <atomic>
#include <memory>
#include <vector>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Graphics.Capture.h>
#include <winrt/Windows.Graphics.DirectX.h>
#include <winrt/Windows.Graphics.DirectX.Direct3D11.h>
#include <windows.graphics.capture.interop.h>
#include <windhawk_utils.h>

// ---- Settings -------------------------------------------------------------

enum Look { kAcrylic, kClear, kOpaque, kLiquid };
static std::atomic<int> g_look{kAcrylic};
static std::atomic<bool> g_behind{false};  // liquid glass also shows the windows behind
static std::atomic<float> g_tint{0.3f};
static std::atomic<bool> g_keepActive{true}, g_smooth{true};
static std::atomic<bool> g_unloading{false};
static std::atomic<bool> g_liquidFailed{false};  // liquid glass cannot start on this PC
static bool StaysOpaque() { return g_look == kOpaque || (g_look == kLiquid && g_liquidFailed); }
static std::atomic<int> g_inside{0};   // calls from Ardia now running in this file
static std::atomic<int> g_adopted{0};  // windows whose messages pass through WindowProc
struct Inside {
    Inside() { ++g_inside; }
    ~Inside() { --g_inside; }
};

static void LoadSettings() {
    auto s = WindhawkUtils::StringSetting::make(L"look");
    g_behind = !wcscmp(s, L"liquidall");
    g_look = !wcscmp(s, L"clear") ? kClear
             : !wcscmp(s, L"opaque") ? kOpaque
             : g_behind || !wcscmp(s, L"liquid") ? kLiquid
                                                 : kAcrylic;
    int t = Wh_GetIntSetting(L"tint");
    g_tint = (t < 0 ? 0 : t > 100 ? 100 : t) / 100.0f;
    g_keepActive = Wh_GetIntSetting(L"keepActive") != 0;
    g_smooth = Wh_GetIntSetting(L"smooth") != 0;
}

static bool HasClass(HWND w, PCWSTR name) {
    WCHAR have[32];
    return GetClassNameW(w, have, ARRAYSIZE(have)) && !wcscmp(have, name);
}

// ---- The replacement pixel shader -------------------------------------------
// Ardia's first blended draw of a frame is its background: one image, at most
// 128 pixels on its long side with 8 bits per color, stretched over the
// window. A small compute pass averages neighboring image pixels into a
// 128x128 high-precision texture to recover the smooth gradient. The pixel
// shader reads that, applies the tint, and rounds with a +/- half level dither.
// Anything that does not cover the window is drawn as Ardia would draw it.

static const UINT kSpriteStride = 96;
static const char kShader[] = R"(
struct Sprite { uint order, pad, tex, kind, tile, pad2; int2 tileOrigin, tileSize;
  uint gray; float opacity; float2 origin, size, maskOrigin, maskSize; float4 radii; };
Texture2D<float4> tex : register(t0);
Texture2D<float4> smoothed : register(t7);
RWTexture2D<float4> result : register(u0);
StructuredBuffer<Sprite> sprites : register(t1);
SamplerState samp : register(s0);
cbuffer Glass : register(b7) { float2 target; float tint; float smooth_; };
struct In { nointerpolation uint id : TEXCOORD0; float4 pos : SV_Position;
  float2 uv : POSITION; nointerpolation float opacity : TEXCOORD1; };
[numthreads(8, 8, 1)] void filter(uint3 at : SV_DispatchThreadID) {
  Sprite s = sprites[0];
  float2 dim; tex.GetDimensions(dim.x, dim.y);
  float2 a = s.tileOrigin + 0.5, b = s.tileOrigin + s.tileSize - 0.5;
  float2 p = s.tileOrigin + (at.xy + 0.5) / 128.0 * s.tileSize;
  float3 sum = 0; float weight = 0;
  for (int y = -5; y <= 5; y++) for (int x = -5; x <= 5; x++) {
    float w = exp(-(x * x + y * y) / 12.0);
    sum += w * tex.SampleLevel(samp, clamp(p + float2(x, y) * 1.25, a, b) / dim, 0).rgb;
    weight += w;
  }
  result[at.xy] = float4(sum / weight, 1);
}
float noise(float2 p) { return frac(52.9829189 * frac(dot(p, float2(0.06711056, 0.00583715)))) - 0.5; }
float4 main(In i) : SV_Target {
  Sprite s = sprites[i.id & 0x7fffffffu];
  float2 lo = max(s.origin, s.maskOrigin), hi = min(s.origin + s.size, s.maskOrigin + s.maskSize);
  bool base = all(lo <= 1.0) && all(hi >= target * 0.9) && s.opacity > 0.99 && s.gray == 0u && all(s.radii == 0.0);
  float4 c = tex.SampleLevel(samp, i.uv, 0);
  if (!base) {
    if (s.gray != 0u) c.rgb = dot(c.rgb, float3(0.2126, 0.7152, 0.0722));
    float2 h = s.size * 0.5, d = i.pos.xy - s.origin - h;
    float r = d.x < 0 ? (d.y < 0 ? s.radii.x : s.radii.w) : (d.y < 0 ? s.radii.y : s.radii.z);
    float2 q = abs(d) - h + r;
    float dist = min(max(q.x, q.y), 0) + length(max(q, 0)) - r;
    c.a *= i.opacity * (r > 0 ? saturate(0.5 - dist) : 1);
    return c;
  }
  if (smooth_ > 0.5 && (i.id & 0x7fffffffu) == 0u) {
    float2 dim; tex.GetDimensions(dim.x, dim.y);
    c.rgb = smoothed.SampleLevel(samp, (i.uv * dim - s.tileOrigin) / s.tileSize, 0).rgb;
    float3 n = float3(noise(i.pos.xy), noise(i.pos.xy + float2(47, 17)), noise(i.pos.xy + float2(11, 83)));
    c.rgb = saturate(c.rgb + n / (255.0 * max(tint, 0.004)));
  }
  return float4(c.rgb, c.a * tint);
})";

static HMODULE g_compiler;  // d3dcompiler_47.dll
static ID3DBlob *g_shader, *g_filter;  // compiled once, before any hook is placed

static HRESULT CompileShader(const char* source, size_t size, const char* entry, const char* target, ID3DBlob** out) {
    auto compile = g_compiler ? (pD3DCompile)GetProcAddress(g_compiler, "D3DCompile") : nullptr;
    if (!compile) return E_NOTIMPL;
    ID3DBlob* err = nullptr;
    HRESULT hr = compile(source, size, nullptr, nullptr, nullptr, entry, target, D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, out, &err);
    if (FAILED(hr)) Wh_Log(L"shader %S: %S", entry, err ? (char*)err->GetBufferPointer() : "failed");
    if (err) err->Release();
    return hr;
}

// ---- Hooking ------------------------------------------------------------------

// Vtable slots, fixed by the public COM interfaces.
enum { kPresent = 8, kResizeBuffers = 13, kCreateForComposition = 24 };
enum { kMap = 14, kUnmap = 15, kDrawInstanced = 21, kClearRenderTargetView = 50 };

// Direct3D has several implementations of one method and switches between them by
// rewriting the object's table. Each implementation gets its own copy of the hook,
// so every call reaches the original it was meant for, whichever object made it.
constexpr int kVariants = 8;
template <class T> struct Method {
    PCWSTR name;
    T hooks[kVariants];
    std::atomic<void*> target[kVariants];
    T original[kVariants];
    std::atomic<bool> full;
    void Forget() {
        for (auto& t : target) t = nullptr;
        full = false;
    }
    bool Knows(void* fn) const {
        for (auto& t : target)
            if (t == fn) return true;
        return full;
    }
};
#define EACH_VARIANT(hook) {hook<0>, hook<1>, hook<2>, hook<3>, hook<4>, hook<5>, hook<6>, hook<7>}
static SRWLOCK g_hookLock = SRWLOCK_INIT;

// Hold g_hookLock. Returns true if Wh_ApplyHookOperations is needed.
template <class T> static bool HookVariant(Method<T>& m, void* fn) {
    if (g_unloading || m.Knows(fn)) return false;
    for (int i = 0; i < kVariants; i++) {
        if (m.target[i]) continue;
        bool ok = WindhawkUtils::SetFunctionHook((T)fn, m.hooks[i], &m.original[i]);
        m.target[i] = fn;  // also after a failure, so it is not tried on every call
        Wh_Log(L"%s, implementation %d: %s", m.name, i + 1, ok ? L"hooked" : L"failed");
        return ok;
    }
    m.full = true;
    Wh_Log(L"too many implementations of %s", m.name);
    return false;
}

using Clear_t = void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*, ID3D11RenderTargetView*, const FLOAT*);
using Draw_t = void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*, UINT, UINT, UINT, UINT);
using Map_t = HRESULT(STDMETHODCALLTYPE*)(ID3D11DeviceContext*, ID3D11Resource*, UINT, D3D11_MAP, UINT, D3D11_MAPPED_SUBRESOURCE*);
using Unmap_t = void(STDMETHODCALLTYPE*)(ID3D11DeviceContext*, ID3D11Resource*, UINT);

// One entry per Direct3D device Ardia draws with (normally one; a second one
// appears after a graphics driver reset). The hooks also see other devices in this
// process, such as the liquid glass one, and pass their calls on unchanged.
struct Context {
    ID3D11DeviceContext* ctx;  // kept alive by the resources below, which hold its device
    ID3D11PixelShader* ps;
    ID3D11Buffer* params;
    ID3D11ComputeShader* cs;
    ID3D11UnorderedAccessView* smoothedOut;
    ID3D11ShaderResourceView* smoothedIn;
    float sent[4];
    float width, height;
    bool armed;          // frame cleared, background not drawn yet
    bool off;            // Ardia draws in a way this mod does not know; ends when it recognizes a background again
    unsigned frames, seen, matched, missed, missedInRow, logged;
};
static Context g_contexts[8];

static std::atomic<DWORD> g_liquidThreadId;

static Context* Find(ID3D11DeviceContext* c) {
    if (c && GetCurrentThreadId() == g_liquidThreadId) return nullptr;
    for (auto& k : g_contexts)
        if (k.ctx == c) return &k;
    return nullptr;
}

static void CountMiss(Context* k) {
    if (++k->missed <= 3) Wh_Log(L"a frame without a known background");
    if (++k->missedInRow == 60) {
        k->off = true;
        Wh_Log(L"no known background in 60 frames; leaving Ardia's own until there is one");
    }
}

static void OnClear(ID3D11DeviceContext* c, ID3D11RenderTargetView* v, const FLOAT* color, Clear_t clear) {
    Context* k = Find(c);
    if (!k) return clear(c, v, color);
    // Ardia clears an opaque window to exactly white before drawing it.
    if (!g_unloading && v && color[0] == 1 && color[1] == 1 && color[2] == 1 && color[3] == 1) {
        ID3D11Resource* r = nullptr;
        ID3D11Texture2D* t = nullptr;
        D3D11_TEXTURE2D_DESC d{};
        v->GetResource(&r);
        if (r && SUCCEEDED(r->QueryInterface(IID_ID3D11Texture2D, (void**)&t))) {
            t->GetDesc(&d);
            t->Release();
        }
        if (r) r->Release();
        if (d.Width > 200 && d.Height > 100) {
            k->width = (float)d.Width;
            k->height = (float)d.Height;
            if (k->armed) CountMiss(k);  // the last frame had no blended draw at all
            k->armed = true;
            ++k->frames;
            if (!k->off && !StaysOpaque()) {
                const FLOAT none[4]{};
                clear(c, v, none);
                return;
            }
        }
    }
    clear(c, v, color);
}

static bool IsBackgroundDraw(ID3D11DeviceContext* c) {
    // Instances are 96-byte image records, and the draw has an image bound.
    ID3D11ShaderResourceView* view[2]{};
    c->PSGetShaderResources(0, 2, view);
    bool ok = false;
    if (view[0] && view[1]) {
        ID3D11Resource* r = nullptr;
        ID3D11Buffer* b = nullptr;
        view[1]->GetResource(&r);
        if (r && SUCCEEDED(r->QueryInterface(IID_ID3D11Buffer, (void**)&b))) {
            D3D11_BUFFER_DESC d;
            b->GetDesc(&d);
            ok = d.StructureByteStride == kSpriteStride;
            b->Release();
        }
        if (r) r->Release();
    }
    for (auto* v : view)
        if (v) v->Release();
    return ok;
}

static void OnDraw(ID3D11DeviceContext* c, UINT vertices, UINT instances, UINT v0, UINT i0, Draw_t draw) {
    Context* k = Find(c);
    if (!k || !k->armed || g_unloading) return draw(c, vertices, instances, v0, i0);

    // Ardia first draws opaque rectangles without blending. Skip those.
    ID3D11BlendState* bs = nullptr;
    FLOAT factor[4];
    UINT mask;
    D3D11_BLEND_DESC bd{};
    c->OMGetBlendState(&bs, factor, &mask);
    if (bs) {
        bs->GetDesc(&bd);
        bs->Release();
    }
    if (!bd.RenderTarget[0].BlendEnable) return draw(c, vertices, instances, v0, i0);

    k->armed = false;
    if (!IsBackgroundDraw(c)) {
        CountMiss(k);
        return draw(c, vertices, instances, v0, i0);
    }
    k->missedInRow = 0;
    ++k->matched;
    if (k->off) {  // this frame was cleared to opaque, so the glass starts with the next one
        k->off = false;
        return draw(c, vertices, instances, v0, i0);
    }

    float want[4] = {k->width, k->height, StaysOpaque() ? 1.0f : g_tint.load(), g_smooth ? 1.0f : 0.0f};
    if (memcmp(want, k->sent, sizeof want)) {
        memcpy(k->sent, want, sizeof want);
        c->UpdateSubresource(k->params, 0, nullptr, want, 0, 0);
    }
    ID3D11ShaderResourceView* none[2]{};
    if (g_smooth) {
        // Ardia uses no compute shaders, so nothing of its own is disturbed.
        ID3D11ShaderResourceView* in[2]{};
        ID3D11SamplerState* sampler = nullptr;
        ID3D11UnorderedAccessView* noOutput = nullptr;
        c->PSGetShaderResources(0, 2, in);
        c->PSGetSamplers(0, 1, &sampler);
        c->CSSetShader(k->cs, nullptr, 0);
        c->CSSetShaderResources(0, 2, in);
        c->CSSetSamplers(0, 1, &sampler);
        c->CSSetUnorderedAccessViews(0, 1, &k->smoothedOut, nullptr);
        c->Dispatch(16, 16, 1);
        c->CSSetUnorderedAccessViews(0, 1, &noOutput, nullptr);
        c->CSSetShaderResources(0, 2, none);
        c->CSSetShader(nullptr, nullptr, 0);
        for (auto* v : in)
            if (v) v->Release();
        if (sampler) sampler->Release();
        c->PSSetShaderResources(7, 1, &k->smoothedIn);
    }
    ID3D11PixelShader* old = nullptr;
    ID3D11Buffer* oldParams = nullptr;
    c->PSGetShader(&old, nullptr, nullptr);
    c->PSGetConstantBuffers(7, 1, &oldParams);
    c->PSSetShader(k->ps, nullptr, 0);
    c->PSSetConstantBuffers(7, 1, &k->params);
    draw(c, vertices, instances, v0, i0);
    c->PSSetShader(old, nullptr, 0);
    c->PSSetConstantBuffers(7, 1, &oldParams);
    c->PSSetShaderResources(7, 1, none);
    if (old) old->Release();
    if (oldParams) oldParams->Release();
}

static bool HookContext(Context* k);
extern Method<Clear_t> g_clear;
extern Method<Draw_t> g_draw;
extern Method<Map_t> g_map;
extern Method<Unmap_t> g_unmap;

template <int N> static void STDMETHODCALLTYPE ClearHook(ID3D11DeviceContext* c, ID3D11RenderTargetView* v, const FLOAT* color) {
    Inside in;
    OnClear(c, v, color, g_clear.original[N]);
}

template <int N> static void STDMETHODCALLTYPE DrawHook(ID3D11DeviceContext* c, UINT vertices, UINT instances, UINT v0, UINT i0) {
    Inside in;
    OnDraw(c, vertices, instances, v0, i0, g_draw.original[N]);
}

template <int N> static HRESULT STDMETHODCALLTYPE MapHook(ID3D11DeviceContext* c, ID3D11Resource* r, UINT sub, D3D11_MAP type, UINT flags, D3D11_MAPPED_SUBRESOURCE* out) {
    Inside in;
    HRESULT hr = g_map.original[N](c, r, sub, type, flags, out);
    if (Context* k = Find(c)) HookContext(k);
    return hr;
}

template <int N> static void STDMETHODCALLTYPE UnmapHook(ID3D11DeviceContext* c, ID3D11Resource* r, UINT sub) {
    Inside in;
    g_unmap.original[N](c, r, sub);
    if (Context* k = Find(c)) HookContext(k);
}

Method<Clear_t> g_clear{L"ClearRenderTargetView", EACH_VARIANT(ClearHook)};
Method<Draw_t> g_draw{L"DrawInstanced", EACH_VARIANT(DrawHook)};
Method<Map_t> g_map{L"Map", EACH_VARIANT(MapHook)};
Method<Unmap_t> g_unmap{L"Unmap", EACH_VARIANT(UnmapHook)};

// Direct3D switches implementations when a swap chain is created or resized, and on
// the first call after Ardia was idle. So this looks for new ones after each such
// call, before each window message, and after each Map and Unmap (Ardia updates a
// buffer that way right before it clears the window). Once all are known it only
// compares four pointers. Returns true if a clear or draw was not hooked until now.
static bool HookContext(Context* k) {
    void** t = *(void***)k->ctx;
    void *clear = t[kClearRenderTargetView], *draw = t[kDrawInstanced], *map = t[kMap], *unmap = t[kUnmap];
    if (g_unloading || (g_clear.Knows(clear) && g_draw.Knows(draw) && g_map.Knows(map) && g_unmap.Knows(unmap))) return false;
    AcquireSRWLockExclusive(&g_hookLock);
    bool changed = HookVariant(g_clear, clear);
    changed |= HookVariant(g_draw, draw);
    bool apply = changed;
    apply |= HookVariant(g_map, map);
    apply |= HookVariant(g_unmap, unmap);
    if (apply) Wh_ApplyHookOperations();
    ReleaseSRWLockExclusive(&g_hookLock);
    return changed;
}

static void Drop(Context* k) {
    if (k->ps) k->ps->Release();
    if (k->params) k->params->Release();
    if (k->cs) k->cs->Release();
    if (k->smoothedOut) k->smoothedOut->Release();
    if (k->smoothedIn) k->smoothedIn->Release();
    *k = {};
}

// Ardia can notice a lost device before Present does, and then never presents with it again.
static void DropLostContexts() {
    for (auto& k : g_contexts) {
        if (!k.ctx) continue;
        ID3D11Device* dev = nullptr;
        k.ctx->GetDevice(&dev);
        bool lost = dev->GetDeviceRemovedReason() != S_OK;
        dev->Release();
        if (lost) Drop(&k);
    }
}

static Context* Attach(IUnknown* source) {
    ID3D11Device* dev = nullptr;
    if (!source || FAILED(source->QueryInterface(IID_ID3D11Device, (void**)&dev))) return nullptr;
    ID3D11DeviceContext* c = nullptr;
    dev->GetImmediateContext(&c);
    Context* k = Find(c);
    if (!k) DropLostContexts();
    if (!k && (k = Find(nullptr))) {
        D3D11_BUFFER_DESC d{16, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
        D3D11_TEXTURE2D_DESC td{};
        td.Width = td.Height = 128;
        td.MipLevels = td.ArraySize = td.SampleDesc.Count = 1;
        td.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        td.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS;
        ID3D11Texture2D* t = nullptr;
        if (SUCCEEDED(dev->CreateTexture2D(&td, nullptr, &t)) &&
            SUCCEEDED(dev->CreateUnorderedAccessView(t, nullptr, &k->smoothedOut)) &&
            SUCCEEDED(dev->CreateShaderResourceView(t, nullptr, &k->smoothedIn)) &&
            SUCCEEDED(dev->CreateComputeShader(g_filter->GetBufferPointer(), g_filter->GetBufferSize(), nullptr, &k->cs)) &&
            SUCCEEDED(dev->CreatePixelShader(g_shader->GetBufferPointer(), g_shader->GetBufferSize(), nullptr, &k->ps)) &&
            SUCCEEDED(dev->CreateBuffer(&d, nullptr, &k->params))) {
            k->ctx = c;
            Wh_Log(L"attached to a Direct3D device");
        } else {
            Drop(k);
            k = nullptr;
        }
        if (t) t->Release();
    }
    c->Release();
    dev->Release();
    // A switch after the background was drawn is harmless. Without a clear since
    // the last call here, the frame may have been drawn past the hooks.
    if (k) {
        if (HookContext(k) && k->frames && k->frames == k->seen) Wh_Log(L"a frame may have been drawn past the hooks");
        k->seen = k->frames;
    }
    return k;
}

// ---- Liquid glass -----------------------------------------------------------------
// Windows' acrylic cannot bend what is behind it. This look draws its own glass in a
// child window ("pane") under Ardia's drawing. It captures the desktop window, and for
// "liquidall" each window behind Ardia, but never the screen. Then it layers, blurs and
// refracts them.
//
// Ardia's UI thread creates and destroys panes. The liquid thread does everything else.
// They share only g_panes, and the lock is held just long enough to copy it. Never call
// DXGI or a window function under that lock: both can wait for the UI thread.

static const int kMaxPanes = 32;
static const WCHAR kPaneClass[] = L"ArdiaGlassPane";
static const DWORD kDarkFrameAttribute = 20;  // DWMWA_USE_IMMERSIVE_DARK_MODE

struct Pane { HWND parent, child; };
static Pane g_panes[kMaxPanes];
static SRWLOCK g_paneLock = SRWLOCK_INIT;
static std::atomic<bool> g_paneShown{false};  // since the last failure
static HANDLE g_liquidThread, g_wake;
static std::atomic<bool> g_liquidStop{false};

// Windhawk's log is gone once the mod is unloaded, so stay quiet from then on.
#define LiquidLog(...) do { if (!g_liquidStop) Wh_Log(__VA_ARGS__); } while (0)

static const char kLiquidShader[] = R"(
static const float kBevel = 44;    // width of the curved edge, in 96 dpi pixels
static const float kBend = 60;     // how far the outermost edge bends the picture
static const float kSplit = 0.04;  // color fringe, as a share of the bend
Texture2D<float4> wall : register(t0);
Texture2D<float4> soft : register(t1);
SamplerState samp : register(s0);
cbuffer Pane : register(b0) { float4 win; float4 page; float2 desk; float dpi; float dark; float2 step_; float2 pad; };
float4 vs(uint i : SV_VertexID) : SV_Position { return float4(i == 1 ? 3 : -1, i == 2 ? -3 : 1, 0, 1); }
float4 blur(float4 pos : SV_Position) : SV_Target {
  float2 uv = pos.xy / (desk / 2);
  float3 sum = 0; float weight = 0;
  for (int k = -14; k <= 14; k++) {
    float w = exp(-k * k / 24.5);
    sum += w * wall.SampleLevel(samp, uv + step_ * k, 0).rgb; weight += w;
  }
  return float4(sum / weight, 1);
}
struct Quad { float4 pos : SV_Position; float2 uv : TEXCOORD; };
Quad quad(uint i : SV_VertexID) {
  Quad q; float2 a = float2(i & 1, i >> 1);
  q.pos = float4(lerp(win.xy, win.zw, a), 0, 1); q.uv = a * page.xy;
  return q;
}
float4 paint(Quad q) : SV_Target { return wall.SampleLevel(samp, q.uv, 0); }
float box(float2 p, float4 r, float radius) {
  float2 h = (r.zw - r.xy) * 0.5, q = abs(p - (r.xy + r.zw) * 0.5) - h + radius;
  return min(max(q.x, q.y), 0) + length(max(q, 0)) - radius;
}
float depth(float2 p) {
  float a = -box(p, float4(0, 0, win.zw), 8 * dpi);
  if (page.z <= page.x) return a;
  float b = box(p, page, 6 * dpi), k = 5 * dpi;
  float h = saturate(0.5 + 0.5 * (b - a) / k);
  return lerp(b, a, h) - k * h * (1 - h);
}
float noise(float2 p) { return frac(52.9829189 * frac(dot(p, float2(0.06711056, 0.00583715)))) - 0.5; }
float3 look(float2 p) {
  float2 uv = (p + win.xy) / desk;
  return soft.SampleLevel(samp, uv, 0).rgb;
}
float4 glass(float4 pos : SV_Position) : SV_Target {
  float2 p = pos.xy;
  float e = max(depth(p), 0);
  float2 n = -float2(depth(p + float2(1, 0)) - depth(p - float2(1, 0)), depth(p + float2(0, 1)) - depth(p - float2(0, 1)));
  n = dot(n, n) > 1e-4 ? normalize(n) : 0;
  // Every edge bends on its own and the results add up, so corners have no crease.
  // Sampling outward never folds the picture back, so there are no streaks.
  float2 off = 0, glow = 0;
  float rest = 1;
  for (int i = 0; i < 5; i++) {
    float d = i == 0 ? p.x : i == 1 ? win.z - p.x : i == 2 ? p.y : win.w - p.y;
    float2 dir = i == 0 ? float2(-1, 0) : i == 1 ? float2(1, 0) : i == 2 ? float2(0, -1) : float2(0, 1);
    if (i == 4) {
      if (page.z <= page.x) break;
      float2 v = clamp(p, page.xy + 20 * dpi, page.zw - 20 * dpi) - p;
      d = box(p, page, 20 * dpi);
      dir = v / max(length(v), 1e-3);
    }
    float s = saturate(1 - max(d, 0) / (kBevel * dpi));
    off += dir * (1 - sqrt(saturate(1 - s * s))) * kBend * dpi;
    glow += dir * s * s * s;
    rest *= 1 - s;
  }
  float t = 1 - rest;
  float2 dx = ddx(p + off), dy = ddy(p + off);
  float2 major = dot(dx, dx) > dot(dy, dy) ? dx : dy;
  major *= min(1, 12 / max(length(major), 1e-3));
  float3 c = 0;
  for (int j = 0; j < 6; j++) {
    float2 q = p + off + major * (j - 2.5) / 6;
    c += float3(look(q - off * kSplit).r, look(q).g, look(q + off * kSplit).b) / 6;
  }
  float grey = dot(c, float3(0.2126, 0.7152, 0.0722));
  c = saturate(lerp(grey, c, 1.45));
  c = dark > 0.5 ? c * lerp(0.72, 0.84, t * t) : lerp(c, 1, lerp(0.45, 0.32, t * t));
  float lit = dot(n, normalize(float2(-0.55, -0.83)));
  float rim = smoothstep(1.7 * dpi, 0.4 * dpi, e);
  float sun = dot(glow, float2(-0.552, -0.834));
  float gain = rim * (0.10 + 0.30 * lit * lit) + 0.22 * saturate(sun) - 0.14 * saturate(-sun);
  c *= 1 + (gain > 0 ? gain * (1 - c * c) : gain);  // fades out near white, so the rim never turns into a white line
  return float4(saturate(c + noise(p) / 255), 1);
})";

extern "C" IMAGE_DOS_HEADER __ImageBase;
static const HINSTANCE kInstance = (HINSTANCE)&__ImageBase;

static LRESULT CALLBACK PaneProc(HWND w, UINT m, WPARAM a, LPARAM b) {
    if (m == WM_NCHITTEST) return HTTRANSPARENT;
    if (m == WM_ERASEBKGND) return 1;
    return DefWindowProcW(w, m, a, b);
}

// FindPane, SetPane and UpdatePane run on the thread that owns Ardia's windows. Only
// that thread changes g_panes, so it can read without the lock.
static Pane* FindPane(HWND parent) {
    for (auto& p : g_panes)
        if (p.parent == parent) return &p;
    return nullptr;
}

static void SetPane(Pane* p, HWND parent, HWND child) {
    AcquireSRWLockExclusive(&g_paneLock);
    *p = {parent, child};
    ReleaseSRWLockExclusive(&g_paneLock);
}

static void UpdatePane(HWND parent, bool resize) {
    bool want = g_look == kLiquid && !g_unloading && g_liquidThread;
    Pane* pane = FindPane(parent);
    if (!want && !pane) return;
    RECT r;
    GetClientRect(parent, &r);
    if (!want) {
        HWND child = pane->child;
        SetPane(pane, nullptr, nullptr);
        DestroyWindow(child);
    } else if (!pane) {
        if (!(pane = FindPane(nullptr))) return;
        HWND child = CreateWindowExW(WS_EX_NOREDIRECTIONBITMAP | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_NOPARENTNOTIFY, kPaneClass, L"",
                                     WS_CHILD | WS_DISABLED, 0, 0, r.right, r.bottom, parent, nullptr, kInstance, nullptr);
        if (!child) return;
        SetPane(pane, parent, child);
    } else if (resize) {
        SetWindowPos(pane->child, HWND_BOTTOM, 0, 0, r.right, r.bottom, SWP_NOACTIVATE | SWP_NOREDRAW);
    } else {
        return;
    }
    SetEvent(g_wake);
}

// Ardia shows a web page in a window of its own, on top of and owned by the main one.
struct FindPage { HWND owner; RECT best; };
static BOOL CALLBACK PageWindow(HWND w, LPARAM l) {
    auto* f = (FindPage*)l;
    RECT r;
    if (GetWindow(w, GW_OWNER) == f->owner && IsWindowVisible(w) && HasClass(w, L"Chrome_WidgetWin_1") && GetWindowRect(w, &r) &&
        (r.right - r.left) * (r.bottom - r.top) > (f->best.right - f->best.left) * (f->best.bottom - f->best.top))
        f->best = r;
    return TRUE;
}

static bool Covers(const RECT& a, const RECT& b) {
    return a.left <= b.left && a.top <= b.top && a.right >= b.right && a.bottom >= b.bottom;
}

struct DxgiAccess : IUnknown { virtual HRESULT STDMETHODCALLTYPE GetInterface(REFIID, void**) = 0; };
__CRT_UUID_DECL(DxgiAccess, 0xA9B3D012, 0x3DF2, 0x4EE3, 0xB8, 0xD1, 0x86, 0x95, 0xF4, 0x57, 0xD3, 0xC1)
namespace wgc = winrt::Windows::Graphics::Capture;
namespace wgd = winrt::Windows::Graphics::DirectX;
using winrt::check_hresult;
template <class T> using Ptr = winrt::com_ptr<T>;

// Kept across restarts of the renderer: compiling is the slow part of starting it.
struct LiquidShaders {
    Ptr<ID3DBlob> fullVs, quadVs, paintPs, blurPs, glassPs;
    void Compile() {
        auto build = [](Ptr<ID3DBlob>& out, const char* entry, const char* target) {
            if (!out) check_hresult(CompileShader(kLiquidShader, sizeof(kLiquidShader) - 1, entry, target, out.put()));
        };
        build(fullVs, "vs", "vs_5_0");
        build(quadVs, "quad", "vs_5_0");
        build(paintPs, "paint", "ps_5_0");
        build(blurPs, "blur", "ps_5_0");
        build(glassPs, "glass", "ps_5_0");
    }
};

// Ends a capture on a thread of its own. If the captured window has just closed, as the
// desktop does when Explorer restarts, Windows can take very long to return from this,
// and the glass must not stand still meanwhile. Wh_ModUninit waits for these threads.
struct Ending {
    HWND hwnd;
    wgc::GraphicsCaptureSession session{nullptr};
    wgc::Direct3D11CaptureFramePool pool{nullptr};
};
static std::vector<HANDLE> g_endings;  // used on the liquid thread, and after it has ended

static DWORD WINAPI EndCapture(void* param) {
    HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    {
        std::unique_ptr<Ending> e((Ending*)param);
        if (!IsWindow(e->hwnd)) Sleep(2000);  // makes the long wait less likely
        try { if (e->session) e->session.Close(); } catch (...) {}
        try { if (e->pool) e->pool.Close(); } catch (...) {}
    }
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}

static void StartEnding(Ending* e) {
    std::erase_if(g_endings, [](HANDLE t) { return WaitForSingleObject(t, 0) == WAIT_OBJECT_0 && CloseHandle(t); });
    if (HANDLE t = CreateThread(nullptr, 0, EndCapture, e, 0, nullptr)) g_endings.push_back(t);
    else delete e;  // releases the capture here instead
}

// One Direct3D device and everything drawn with it. Any exception means "start over
// with a new one". Used only on the liquid thread.
class LiquidRenderer {
    // One captured window: the desktop, or a window behind Ardia.
    struct Layer {
        HWND hwnd = nullptr;
        bool failed = false;
        ULONGLONG used = 0;
        unsigned seq = 0;  // counts captured frames
        wgc::GraphicsCaptureItem item{nullptr};
        wgc::Direct3D11CaptureFramePool pool{nullptr};
        wgc::GraphicsCaptureSession session{nullptr};
        winrt::Windows::Graphics::SizeInt32 size{}, content{};
        // The newest frame is kept and read in place until the next one, so nothing is copied.
        wgc::Direct3D11CaptureFrame held{nullptr};
        Ptr<ID3D11Texture2D> tex;
        Ptr<ID3D11ShaderResourceView> view;
        std::vector<Ptr<ID3D11ShaderResourceView>> views;  // one for each texture the capture reuses
        void Close() {
            held = nullptr;
            if (!session && !pool) return;
            auto* e = new Ending{hwnd, std::move(session), std::move(pool)};
            session = nullptr;
            pool = nullptr;
            StartEnding(e);
        }
        ~Layer() { Close(); }
    };
    struct Target { Ptr<ID3D11Texture2D> tex; Ptr<ID3D11ShaderResourceView> in; Ptr<ID3D11RenderTargetView> out; };
    // The swap chain of one pane.
    struct View {
        HWND child = nullptr;
        Ptr<IDXGISwapChain1> chain;
        Ptr<ID3D11RenderTargetView> out;
        UINT w = 0, h = 0;
        bool shown = false;
        size_t sign = 0;  // hash of everything the last picture was made from
        ULONGLONG retryAt = 0;
        RECT page{};
        bool dark = false;
        int whole = 0;  // pictures left to draw in full, see FindCuts
    };
    struct Seen { HWND hwnd; RECT rect; bool solid; };
    struct Part { Layer* layer; RECT rect; };

    static constexpr auto kPixels = wgd::DirectXPixelFormat::B8G8R8A8UIntNormalized;
    static constexpr int kFrames = 3;  // per capture: one kept, two free
    static constexpr size_t kMaxLayers = 16;
    static constexpr int kBend = 60;          // same as in the shader
    static constexpr int kBlurReach = 15;     // of one blur pass, in half-size pixels
    // How far outside the glass a window still matters: the bend with its color split, then
    // the smoothing and the blur. In pixels.
    static int Reach(HWND parent) { return (int)(kBend * 1.04f * GetDpiForWindow(parent) / 96 + 26) + 1; }
    static constexpr ULONGLONG kPullEvery = 12, kBusyFor = 1000, kUnusedAfter = 2000, kRetryLayerAfter = 10000, kRetryPaneAfter = 500;  // ms

    Ptr<ID3D11Device> device;
    Ptr<ID3D11DeviceContext> context;
    Ptr<IDXGIFactory2> factory;
    wgd::Direct3D11::IDirect3DDevice captureDevice{nullptr};
    Ptr<IGraphicsCaptureItemInterop> captureItems;
    Ptr<ID3D11VertexShader> fullVs, quadVs;
    Ptr<ID3D11PixelShader> paintPs, blurPs, glassPs;
    Ptr<ID3D11Buffer> buffer;
    Ptr<ID3D11SamplerState> sampler;
    Ptr<ID3D11BlendState> over;
    Ptr<ID3D11RasterizerState> raster;
    Target scene, blurX, soft;  // half size: the layers, blurred across, then down as well
    struct { float win[4], page[4], desk[2], dpi, dark, step[2], pad[2]; } k{};  // cbuffer Pane

    HWND desktop = nullptr;
    RECT desktopRect{};
    UINT width = 0, height = 0;  // of the desktop
    std::vector<std::unique_ptr<Layer>> layers;  // the desktop is always first
    std::vector<Seen> windows;                   // visible windows near the glass, front to back
    struct { FindPage page; RECT near_; } scan[kMaxPanes]{};  // what the walk looks for, and each pane's web page
    std::vector<Part> parts;                     // windows behind the current pane, front to back
    std::vector<RECT> glassCuts, softCuts, blurXCuts, sceneCuts;  // where each step draws
    View views[kMaxPanes];
    winrt::handle timer;
    ULONGLONG now = 0, lastChange = 0, lastPull = 0;
    bool behind = false;
    bool paused = false;  // every pane is covered or minimized: take no frames, look 10 times a second

    void CreateShaders(const LiquidShaders& s) {
        auto vertex = [&](const Ptr<ID3DBlob>& b, Ptr<ID3D11VertexShader>& out) {
            check_hresult(device->CreateVertexShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, out.put()));
        };
        auto pixel = [&](const Ptr<ID3DBlob>& b, Ptr<ID3D11PixelShader>& out) {
            check_hresult(device->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, out.put()));
        };
        vertex(s.fullVs, fullVs);
        vertex(s.quadVs, quadVs);
        pixel(s.paintPs, paintPs);
        pixel(s.blurPs, blurPs);
        pixel(s.glassPs, glassPs);
    }

    void CreateStates() {
        D3D11_BUFFER_DESC bd{sizeof k, D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0};
        check_hresult(device->CreateBuffer(&bd, nullptr, buffer.put()));
        D3D11_SAMPLER_DESC sd{};
        sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_MIRROR;
        sd.MaxLOD = D3D11_FLOAT32_MAX;
        check_hresult(device->CreateSamplerState(&sd, sampler.put()));
        D3D11_BLEND_DESC bl{};
        auto& b = bl.RenderTarget[0];
        b.BlendEnable = TRUE;
        b.SrcBlend = b.SrcBlendAlpha = D3D11_BLEND_ONE;
        b.DestBlend = b.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
        b.BlendOp = b.BlendOpAlpha = D3D11_BLEND_OP_ADD;
        b.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        check_hresult(device->CreateBlendState(&bl, over.put()));
        D3D11_RASTERIZER_DESC rd{};
        rd.FillMode = D3D11_FILL_SOLID;
        rd.CullMode = D3D11_CULL_NONE;
        rd.ScissorEnable = rd.DepthClipEnable = TRUE;
        check_hresult(device->CreateRasterizerState(&rd, raster.put()));
        context->RSSetState(raster.get());
    }

    void CreateTargets() {
        D3D11_TEXTURE2D_DESC d{};
        d.Width = width / 2;
        d.Height = height / 2;
        d.ArraySize = d.SampleDesc.Count = d.MipLevels = 1;
        d.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
        d.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;
        for (Target* t : {&scene, &blurX, &soft}) {
            check_hresult(device->CreateTexture2D(&d, nullptr, t->tex.put()));
            check_hresult(device->CreateShaderResourceView(t->tex.get(), nullptr, t->in.put()));
            check_hresult(device->CreateRenderTargetView(t->tex.get(), nullptr, t->out.put()));
        }
    }

    Layer* Open(HWND w) {
        for (auto& l : layers)
            if (l->hwnd == w) return l.get();
        if (layers.size() >= kMaxLayers) return nullptr;
        auto l = std::make_unique<Layer>();
        l->hwnd = w;
        l->used = now;
        try {
            check_hresult(captureItems->CreateForWindow(w, winrt::guid_of<wgc::GraphicsCaptureItem>(), winrt::put_abi(l->item)));
            l->size = l->item.Size();
            if (l->size.Width < 1 || l->size.Height < 1) winrt::throw_hresult(E_FAIL);
            l->pool = wgc::Direct3D11CaptureFramePool::CreateFreeThreaded(captureDevice, kPixels, kFrames, l->size);
            l->session = l->pool.CreateCaptureSession(l->item);
            l->session.IsCursorCaptureEnabled(false);
            l->session.IsBorderRequired(false);
            l->session.StartCapture();
        } catch (...) {
            LiquidLog(L"liquid: window skipped %08x", (unsigned)winrt::to_hresult());
            l->Close();
            l->failed = true;
        }
        layers.push_back(std::move(l));
        return layers.back().get();
    }

    // Takes the newest captured frame, if there is one.
    void Pull(Layer& l) {
        if (l.failed) return;
        try {
            wgc::Direct3D11CaptureFrame frame{nullptr};
            while (auto next = l.pool.TryGetNextFrame()) frame = next;
            if (!frame) return;
            auto size = frame.ContentSize();
            Ptr<ID3D11Texture2D> t;
            check_hresult(frame.Surface().as<DxgiAccess>()->GetInterface(IID_PPV_ARGS(t.put())));
            D3D11_TEXTURE2D_DESC d;
            t->GetDesc(&d);
            if (l.tex != t) {
                Ptr<ID3D11ShaderResourceView> view;
                for (auto& v : l.views) {
                    Ptr<ID3D11Resource> of;
                    v->GetResource(of.put());
                    if (of.get() == t.get()) view = v;
                }
                if (!view) {
                    check_hresult(device->CreateShaderResourceView(t.get(), nullptr, view.put()));
                    if (l.views.size() >= 2 * kFrames) l.views.clear();
                    l.views.push_back(view);
                }
                l.tex = t;
                l.view = view;
            }
            l.held = frame;
            l.content = {std::min(size.Width, (int)d.Width), std::min(size.Height, (int)d.Height)};
            ++l.seq;
            if (size != l.size && size.Width > 0 && size.Height > 0) {
                frame = l.held = nullptr;
                l.views.clear();
                l.size = size;
                l.pool.Recreate(captureDevice, kPixels, kFrames, size);
            }
        } catch (...) {
            LiquidLog(L"liquid: capture stopped %08x", (unsigned)winrt::to_hresult());
            l.Close();
            l.failed = true;
            l.used = now;
        }
    }

    void Pass(ID3D11VertexShader* vs, ID3D11PixelShader* ps, ID3D11RenderTargetView* out, float w, float h,
              ID3D11ShaderResourceView* wall, ID3D11ShaderResourceView* blurred, const std::vector<RECT>& cuts, bool blend = false) {
        ID3D11ShaderResourceView *in[2]{wall, blurred}, *none[2]{};
        ID3D11SamplerState* samplers = sampler.get();
        ID3D11Buffer* buffers = buffer.get();
        D3D11_VIEWPORT port{0, 0, w, h, 0, 1};
        context->UpdateSubresource(buffers, 0, nullptr, &k, 0, 0);
        context->OMSetRenderTargets(1, &out, nullptr);
        context->OMSetBlendState(blend ? over.get() : nullptr, nullptr, 0xffffffff);
        context->RSSetViewports(1, &port);
        context->IASetPrimitiveTopology(blend ? D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP : D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->VSSetShader(vs, nullptr, 0);
        context->VSSetConstantBuffers(0, 1, &buffers);
        context->PSSetShader(ps, nullptr, 0);
        context->PSSetConstantBuffers(0, 1, &buffers);
        context->PSSetSamplers(0, 1, &samplers);
        context->PSSetShaderResources(0, 2, in);
        for (auto& cut : cuts) {
            context->RSSetScissorRects(1, &cut);
            context->Draw(blend ? 4 : 3, 0);
        }
        context->PSSetShaderResources(0, 2, none);
    }

    void WaitForTick() {
        LARGE_INTEGER due;  // in 100 ns, negative for "from now"
        due.QuadPart = paused ? -1000000 : behind && GetTickCount64() - lastChange < kBusyFor ? -140000 : -330000;
        HANDLE waits[2]{g_wake, timer.get()};
        if (timer && SetWaitableTimer(timer.get(), &due, 0, nullptr, nullptr, FALSE))
            WaitForMultipleObjects(2, waits, FALSE, 200);
        else
            WaitForSingleObject(g_wake, 33);
    }

    static BOOL CALLBACK ScanWindow(HWND w, LPARAM l) {
        auto* self = (LiquidRenderer*)l;
        RECT r, both;
        if (!IsWindowVisible(w) || IsIconic(w) || !GetWindowRect(w, &r)) return TRUE;
        HWND owner = GetWindow(w, GW_OWNER);
        bool close = false;
        for (auto& s : self->scan) {
            if (!s.page.owner) continue;
            if (owner == s.page.owner) PageWindow(w, (LPARAM)&s.page);
            close |= IntersectRect(&both, &r, &s.near_) != FALSE;
        }
        if (!close) return TRUE;  // cannot touch the glass, so skip the slower DWM questions
        DWORD cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(w, DWMWA_CLOAKED, &cloaked, sizeof cloaked)) && cloaked) return TRUE;
        if (FAILED(DwmGetWindowAttribute(w, DWMWA_EXTENDED_FRAME_BOUNDS, &r, sizeof r)) || r.right - r.left < 8 || r.bottom - r.top < 8) return TRUE;
        bool solid = !(GetWindowLongW(w, GWL_EXSTYLE) & (WS_EX_LAYERED | WS_EX_TRANSPARENT));
        self->windows.push_back({w, r, solid});
        return TRUE;
    }

    // Lists the windows near the glass, front to back, and finds each pane's web page.
    // Walking the window order costs a tenth of EnumWindows. If the order changes
    // underneath and the walk misses the desktop, the complete list is used instead.
    void ListWindows(const Pane* panes) {
        windows.clear();
        for (int i = 0; i < kMaxPanes; i++) {
            HWND parent = panes[i].parent;
            scan[i] = {{parent, {}}, {}};
            if (parent && GetWindowRect(parent, &scan[i].near_)) {
                const int reach = Reach(parent) + 20;  // the glass is a little smaller than the window
                InflateRect(&scan[i].near_, reach, reach);
            }
        }
        bool complete = false;
        int left = 5000;
        for (HWND w = GetTopWindow(nullptr); w && left; w = GetWindow(w, GW_HWNDNEXT), left--) {
            ScanWindow(w, (LPARAM)this);
            complete |= w == desktop;
        }
        if (complete && left) return;
        windows.clear();
        for (auto& s : scan) s.page.best = {};
        EnumWindows(ScanWindow, (LPARAM)this);
    }

    // Fills parts. Returns false if the Ardia window cannot be seen: fully covered, or
    // on another virtual desktop.
    bool FindBehind(HWND parent, const RECT& area, const RECT& page) {
        parts.clear();
        size_t i = 0;
        for (; i < windows.size() && windows[i].hwnd != parent; i++)
            if (windows[i].solid && GetWindow(windows[i].hwnd, GW_OWNER) != parent && Covers(windows[i].rect, area)) return false;
        if (i == windows.size()) return false;
        if (!behind) return true;

        // Glass strips around the page: only windows touching these matter.
        RECT strips[4]{area, area, area, area}, all = area, both;
        int count = 1;
        if (!IsRectEmpty(&page)) {
            strips[0].right = page.left;
            strips[1].left = page.right;
            strips[2].bottom = page.top;
            strips[3].top = page.bottom;
            count = 4;
        }
        const int reach = Reach(parent);
        for (auto& s : strips) InflateRect(&s, reach, reach);
        InflateRect(&all, reach, reach);
        IntersectRect(&all, &all, &desktopRect);
        while (++i < windows.size() && windows[i].hwnd != desktop) {
            const Seen& w = windows[i];
            bool touches = false;
            for (int j = 0; j < count; j++) touches |= !IsRectEmpty(&strips[j]) && IntersectRect(&both, &w.rect, &strips[j]);
            DWORD hidden = 0;  // from screen capture, by its own choice
            if (!touches || HasClass(w.hwnd, L"WorkerW") || (GetWindowDisplayAffinity(w.hwnd, &hidden) && hidden)) continue;
            Layer* l = Open(w.hwnd);
            if (!l || l->failed) continue;
            l->used = now;
            if (!l->view) Pull(*l);
            if (!l->view) continue;
            parts.push_back({l, w.rect});
            if (w.solid && Covers(w.rect, all)) break;
        }
        return true;
    }

    // Everything the picture depends on. An unchanged value means nothing to draw.
    size_t Sign(HWND parent, const RECT& area, const RECT& page, bool dark) const {
        size_t sign = 14695981039346656037ull;
        auto mix = [&](size_t v) { sign = (sign ^ v) * 1099511628211ull; };
        auto mixRect = [&](const RECT& q) { mix(q.left); mix(q.top); mix(q.right); mix(q.bottom); };
        mix((size_t)parent);
        mixRect(area);
        mixRect(page);
        mixRect(desktopRect);
        mix(dark);
        mix(layers[0]->seq);
        for (auto& p : parts) {
            mix((size_t)p.layer->hwnd);
            mix(p.layer->seq);
            mixRect(p.rect);
        }
        return sign;
    }

    // The area without the hole, as rectangles that do not overlap.
    static void Frame(std::vector<RECT>& out, const RECT& area, const RECT& hole) {
        out.clear();
        RECT m;
        if (!IntersectRect(&m, &area, &hole)) m = {area.right, area.top, area.right, area.bottom};
        for (RECT q : {RECT{area.left, area.top, m.left, area.bottom}, RECT{m.right, area.top, area.right, area.bottom},
                       RECT{m.left, area.top, m.right, m.top}, RECT{m.left, m.bottom, m.right, area.bottom}})
            if (!IsRectEmpty(&q)) out.push_back(q);
    }

    // Only the glass around the web page is redrawn. The part under the page is drawn when
    // the layout changes, once for each of the two swap chain buffers, so there is always a
    // picture there if the page goes away. The area is relative to the desktop, the page
    // to the window.
    void FindCuts(const RECT& area, RECT hole, float dpi, bool whole) {
        const RECT client{0, 0, area.right - area.left, area.bottom - area.top}, full{0, 0, (LONG)width / 2, (LONG)height / 2};
        InflateRect(&hole, -(int)(12 * dpi), -(int)(12 * dpi));  // the page has round corners
        if (whole || !IntersectRect(&hole, &hole, &client)) hole = {};
        Frame(glassCuts, client, hole);
        // The same in half-size desktop pixels, wider by what the later steps sample.
        auto widen = [&](std::vector<RECT>& out, int x, int y) {
            RECT a{area.left / 2 - x, area.top / 2 - y, area.right / 2 + x, area.bottom / 2 + y};
            RECT b{(hole.left + area.left) / 2 + x, (hole.top + area.top) / 2 + y, (hole.right + area.left) / 2 - x, (hole.bottom + area.top) / 2 - y};
            IntersectRect(&a, &a, &full);
            if (IsRectEmpty(&hole) || b.right <= b.left || b.bottom <= b.top) b = {};
            Frame(out, a, b);
        };
        const int reach = (int)((kBend * 1.05f * dpi + 8) / 2) + 2;
        widen(softCuts, reach, reach);
        widen(blurXCuts, reach, reach + kBlurReach);
        widen(sceneCuts, reach + kBlurReach, reach + kBlurReach);
    }

    // Layers and blurs what is behind the glass.
    void DrawScene() {
        const LONG halfW = width / 2, halfH = height / 2;
        auto draw = [&](const Layer& l, float x, float y, float w, float h) {
            D3D11_TEXTURE2D_DESC d;
            l.tex->GetDesc(&d);
            k.win[0] = x / width * 2 - 1;
            k.win[1] = 1 - y / height * 2;
            k.win[2] = (x + w) / width * 2 - 1;
            k.win[3] = 1 - (y + h) / height * 2;
            k.page[0] = (float)l.content.Width / d.Width;
            k.page[1] = (float)l.content.Height / d.Height;
            Pass(quadVs.get(), paintPs.get(), scene.out.get(), halfW, halfH, l.view.get(), nullptr, sceneCuts, true);
        };
        draw(*layers[0], 0, 0, width, height);
        for (auto p = parts.rbegin(); p != parts.rend(); ++p)
            draw(*p->layer, p->rect.left - desktopRect.left, p->rect.top - desktopRect.top, p->layer->content.Width, p->layer->content.Height);
        k.step[0] = 1.0f / halfW;
        k.step[1] = 0;
        Pass(fullVs.get(), blurPs.get(), blurX.out.get(), halfW, halfH, scene.in.get(), nullptr, blurXCuts);
        k.step[0] = 0;
        k.step[1] = 1.0f / halfH;
        Pass(fullVs.get(), blurPs.get(), soft.out.get(), halfW, halfH, blurX.in.get(), nullptr, softCuts);
    }

    // A pane can fail on its own, for example while its window closes. Then it is tried
    // again a little later. A lost graphics device throws.
    bool Failed(View& v, HRESULT hr) {
        if (SUCCEEDED(hr)) return false;
        check_hresult(device->GetDeviceRemovedReason());
        LiquidLog(L"liquid: pane failed %08x", (unsigned)hr);
        HWND child = v.child;
        v = {};
        v.child = child;
        v.retryAt = now + kRetryPaneAfter;
        context->OMSetRenderTargets(0, nullptr, nullptr);
        context->Flush();  // a window can have a new swap chain only once the old one is gone
        return true;
    }

    bool PrepareView(View& v, UINT w, UINT h) {
        if (!v.chain) {
            DXGI_SWAP_CHAIN_DESC1 d{};
            d.Width = w;
            d.Height = h;
            d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
            d.SampleDesc.Count = 1;
            d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
            d.BufferCount = 2;
            d.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;  // keeps the part that is not redrawn
            d.Scaling = DXGI_SCALING_NONE;
            if (Failed(v, factory->CreateSwapChainForHwnd(device.get(), v.child, &d, nullptr, nullptr, v.chain.put()))) return false;
            factory->MakeWindowAssociation(v.child, DXGI_MWA_NO_ALT_ENTER | DXGI_MWA_NO_WINDOW_CHANGES);
        } else if (v.w != w || v.h != h) {
            v.out = nullptr;
            context->OMSetRenderTargets(0, nullptr, nullptr);
            context->Flush();
            if (Failed(v, v.chain->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0))) return false;
        }
        v.w = w;
        v.h = h;
        if (!v.out) {
            Ptr<ID3D11Texture2D> t;
            if (Failed(v, v.chain->GetBuffer(0, IID_PPV_ARGS(t.put()))) ||
                Failed(v, device->CreateRenderTargetView(t.get(), nullptr, v.out.put()))) return false;
        }
        return true;
    }

    void DrawPane(HWND parent, View& v, RECT page) {
        RECT area;
        POINT origin{};
        GetClientRect(parent, &area);
        ClientToScreen(parent, &origin);
        OffsetRect(&area, origin.x, origin.y);
        if (IsRectEmpty(&area)) return;
        if (!FindBehind(parent, area, page)) return;
        paused = false;
        BOOL dark = FALSE;
        DwmGetWindowAttribute(parent, kDarkFrameAttribute, &dark, sizeof dark);
        size_t sign = Sign(parent, area, page, dark != FALSE);
        if (v.shown && sign == v.sign) return;
        v.sign = sign;
        lastChange = now;

        OffsetRect(&area, -desktopRect.left, -desktopRect.top);
        UINT w = area.right - area.left, h = area.bottom - area.top;
        if (IsRectEmpty(&page)) page = {};
        else OffsetRect(&page, -origin.x, -origin.y);
        const float dpi = GetDpiForWindow(parent) / 96.0f;
        if (!v.shown || !EqualRect(&v.page, &page) || v.w != w || v.h != h || v.dark != (dark != FALSE)) v.whole = 2;
        FindCuts(area, page, dpi, v.whole > 0);
        if (softCuts.empty() || !PrepareView(v, w, h)) return;
        v.page = page;
        v.dark = dark != FALSE;
        DrawScene();
        k.win[0] = area.left;
        k.win[1] = area.top;
        k.win[2] = w;
        k.win[3] = h;
        k.page[0] = page.left;
        k.page[1] = page.top;
        k.page[2] = page.right;
        k.page[3] = page.bottom;
        k.dpi = dpi;
        k.dark = dark ? 1 : 0;
        Pass(fullVs.get(), glassPs.get(), v.out.get(), w, h, nullptr, soft.in.get(), glassCuts);
        if (Failed(v, v.chain->Present(0, 0))) return;
        if (v.whole > 0) v.whole--;
        if (v.shown) return;
        ShowWindowAsync(v.child, SW_SHOWNA);
        v.shown = true;
        g_liquidFailed = false;
        g_paneShown = true;
        LiquidLog(L"liquid: pane shown %ux%u", w, h);
    }

    void Tick() {
        Pane panes[kMaxPanes];
        AcquireSRWLockShared(&g_paneLock);
        memcpy(panes, g_panes, sizeof panes);
        ReleaseSRWLockShared(&g_paneLock);
        bool any = false;
        for (int i = 0; i < kMaxPanes; i++) {
            HWND& parent = panes[i].parent;
            if (views[i].child != panes[i].child) {
                views[i] = {};
                views[i].child = panes[i].child;
                context->OMSetRenderTargets(0, nullptr, nullptr);
            }
            if (parent && (IsIconic(parent) || !IsWindowVisible(parent))) parent = nullptr;
            any |= parent != nullptr;
        }
        if (!any) paused = true;
        if (any) {
            ListWindows(panes);
            if (now - lastPull >= kPullEvery && (!paused || !layers[0]->view)) {
                lastPull = now;
                for (auto& l : layers) Pull(*l);
            }
            paused = true;  // until a pane turns out to be visible
            if (layers[0]->view)
                for (int i = 0; i < kMaxPanes; i++)
                    if (panes[i].parent && now >= views[i].retryAt) DrawPane(panes[i].parent, views[i], scan[i].page.best);
        }
        // Stop capturing windows that are no longer behind the glass, and give those that
        // refused another chance now and then. Do not hurry this for a window that just
        // closed: stopping its capture at that moment can hang in Windows' capture service.
        std::erase_if(layers, [&](auto& l) {
            return l->hwnd != desktop && now - l->used > (l->failed ? kRetryLayerAfter : kUnusedAfter);
        });
    }

public:
    explicit LiquidRenderer(LiquidShaders& shaders) {
        SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
        // Missing while Explorer restarts. Checked first because the rest is expensive.
        desktop = FindWindowW(L"Progman", nullptr);
        if (!desktop || !GetWindowRect(desktop, &desktopRect)) winrt::throw_hresult(HRESULT_FROM_WIN32(ERROR_INVALID_WINDOW_HANDLE));
        width = desktopRect.right - desktopRect.left;
        height = desktopRect.bottom - desktopRect.top;
        if (width < 2 || height < 2) winrt::throw_hresult(E_FAIL);
        shaders.Compile();

        check_hresult(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                                        D3D11_SDK_VERSION, device.put(), nullptr, context.put()));
        auto dxgi = device.as<IDXGIDevice>();
        Ptr<IDXGIAdapter> adapter;
        check_hresult(dxgi->GetAdapter(adapter.put()));
        check_hresult(adapter->GetParent(IID_PPV_ARGS(factory.put())));
        CreateShaders(shaders);
        CreateStates();
        CreateTargets();

        auto wrap = (HRESULT(WINAPI*)(IDXGIDevice*, ::IInspectable**))GetProcAddress(GetModuleHandleW(L"d3d11.dll"), "CreateDirect3D11DeviceFromDXGIDevice");
        if (!wrap) winrt::throw_hresult(E_NOTIMPL);
        Ptr<::IInspectable> wrapped;
        check_hresult(wrap(dxgi.get(), wrapped.put()));
        captureDevice = wrapped.as<wgd::Direct3D11::IDirect3DDevice>();
        captureItems = winrt::get_activation_factory<wgc::GraphicsCaptureItem, IGraphicsCaptureItemInterop>();
        if (Open(desktop)->failed) winrt::throw_hresult(E_FAIL);
        // Windows unloads its capture library after the last use, sometimes while one of the
        // library's own threads still runs, which crashes. So keep it loaded.
        HMODULE capture;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN, L"GraphicsCapture.dll", &capture);
        timer.attach(CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS));
        k.desk[0] = width;
        k.desk[1] = height;
        LiquidLog(L"liquid: ready, desktop %ux%u", width, height);
    }

    ~LiquidRenderer() {
        for (auto& v : views) v = {};
        context->ClearState();
        context->Flush();
    }

    // Returns when the look was changed or the desktop was replaced or resized.
    void Run() {
        while (!g_liquidStop && g_look == kLiquid) {
            behind = g_behind;
            WaitForTick();
            now = GetTickCount64();
            // A lost device delivers no more captures, so nothing else would notice.
            check_hresult(device->GetDeviceRemovedReason());
            if (layers[0]->failed) winrt::throw_hresult(E_FAIL);
            RECT r;
            if (!IsWindow(desktop) || !GetWindowRect(desktop, &r) || r.right - r.left != (LONG)width || r.bottom - r.top != (LONG)height) return;
            desktopRect = r;
            Tick();
        }
    }
};

static DWORD WINAPI LiquidThread(void*) {
    g_liquidThreadId = GetCurrentThreadId();
    HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    {
        LiquidShaders shaders;
        DWORD delay = 0;
        int failures = 0;  // in a row, without a pane shown in between
        while (!g_liquidStop) {
            if (g_look != kLiquid) {
                WaitForSingleObject(g_wake, INFINITE);
                continue;
            }
            ULONGLONG started = GetTickCount64();
            try {
                LiquidRenderer(shaders).Run();
                continue;
            } catch (...) {
                LiquidLog(L"liquid: starting over after error %08x", (unsigned)winrt::to_hresult());
            }
            // Without capture there is no glass, only a bare see-through window. Once the
            // glass has worked, allow about a minute, for example for an Explorer restart.
            if (g_paneShown.exchange(false)) failures = -20;
            if (++failures == 4) {
                Wh_Log(L"liquid glass does not start; staying opaque");
                g_liquidFailed = true;
            }
            // Try again soon at first, then every three seconds, then once a minute. A
            // changed look or the end of the mod cuts the wait short, a moved window does not.
            delay = g_liquidFailed ? 60000 : GetTickCount64() - started > 10000 ? 500 : std::min<DWORD>(delay * 2 + 500, 3000);
            for (ULONGLONG end = GetTickCount64() + delay, t; !g_liquidStop && g_look == kLiquid && (t = GetTickCount64()) < end;)
                WaitForSingleObject(g_wake, (DWORD)(end - t));
        }
    }
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}

static bool g_paneClass;

static void StartLiquid() {
    WNDCLASSW wc{};
    wc.lpfnWndProc = PaneProc;
    wc.hInstance = kInstance;
    wc.lpszClassName = kPaneClass;
    g_paneClass = RegisterClassW(&wc) != 0;
    g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
    if (g_paneClass && g_wake) g_liquidThread = CreateThread(nullptr, 0, LiquidThread, nullptr, 0, nullptr);
    if (!g_liquidThread) {
        Wh_Log(L"liquid glass is not available");
        g_liquidFailed = true;
    }
}

// Waits for the thread and for every capture it was ending. Neither ever waits for the
// thread this runs on.
static void StopLiquid() {
    g_liquidStop = true;
    if (g_wake) SetEvent(g_wake);
    if (!g_liquidThread) return;
    WaitForSingleObject(g_liquidThread, INFINITE);
    CloseHandle(g_liquidThread);
    if (!g_endings.empty()) Wh_Log(L"waiting for %u captures to end", (unsigned)g_endings.size());
    for (HANDLE t : g_endings) {
        WaitForSingleObject(t, INFINITE);
        CloseHandle(t);
    }
    g_endings.clear();
}

// ---- Windows --------------------------------------------------------------------

static UINT g_updateMessage;
static std::atomic<bool> g_newWindow{true};  // a swap chain was created since the last look for windows
static std::atomic<DWORD> g_drawThread;  // the thread that owns the windows and draws them
static const UINT_PTR kSubclassId = 0x41474c53;
static const DWORD kBackdropAttribute = 38;   // DWMWA_SYSTEMBACKDROP_TYPE
static const WCHAR kLightFrame[] = L"ArdiaGlassLightFrame";

static int WantedBackdrop() {
    return !g_unloading && g_look == kAcrylic ? 3 /* acrylic */ : 0 /* automatic */;
}

static LRESULT CALLBACK WindowProc(HWND w, UINT m, WPARAM a, LPARAM b, UINT_PTR, DWORD_PTR);
static decltype(&DwmSetWindowAttribute) g_dwmSet;  // only for DwmSetHook: gone once the hooks are removed
static std::atomic<DWORD> g_frameThread;            // the thread that is inside SetFrame

static HRESULT SetFrame(HWND w, DWORD attribute, int want) {
    int now = -1;
    if (SUCCEEDED(DwmGetWindowAttribute(w, attribute, &now, sizeof now)) && now == want) return S_OK;
    g_frameThread = GetCurrentThreadId();
    HRESULT hr = DwmSetWindowAttribute(w, attribute, &want, sizeof want);
    g_frameThread = 0;
    return hr;
}

// Ardia sets the frame's color when its theme changes. Remember what it wanted while
// clear glass keeps the frame dark.
static HRESULT WINAPI DwmSetHook(HWND w, DWORD attribute, LPCVOID value, DWORD size) {
    Inside in;
    if (attribute == kDarkFrameAttribute && value && size == sizeof(BOOL) && !g_unloading &&
        g_frameThread != GetCurrentThreadId()) {
        const BOOL dark = TRUE;
        DWORD_PTR data;
        if (*(const BOOL*)value) {
            RemovePropW(w, kLightFrame);
        } else if (g_look == kClear && GetWindowSubclass(w, WindowProc, kSubclassId, &data)) {
            SetPropW(w, kLightFrame, (HANDLE)1);
            return g_dwmSet(w, attribute, &dark, sizeof dark);
        }
    }
    return g_dwmSet(w, attribute, value, size);
}

// Cheap enough to repeat: Ardia can reset these when its theme changes.
static void KeepFrame(HWND w) {
    if (SetFrame(w, kBackdropAttribute, WantedBackdrop()) == E_INVALIDARG && WantedBackdrop()) {
        Wh_Log(L"this version of Windows has no acrylic for windows; staying opaque");
        int was = kAcrylic;
        g_look.compare_exchange_strong(was, kOpaque);  // unless the setting just changed
    }
    // Windows puts solid white behind a light frame. Clear glass needs a dark
    // one. Only the hidden title bar and the thin outline are affected.
    if (!g_unloading && g_look == kClear) {
        int dark = 1;
        DwmGetWindowAttribute(w, kDarkFrameAttribute, &dark, sizeof dark);
        if (!dark) {
            SetPropW(w, kLightFrame, (HANDLE)1);
            SetFrame(w, kDarkFrameAttribute, 1);
        }
    } else if (RemovePropW(w, kLightFrame)) {
        SetFrame(w, kDarkFrameAttribute, 0);
    }
}

static void SetBackdrop(HWND w) {
    KeepFrame(w);
    bool act = (WantedBackdrop() == 3 && g_keepActive) || GetForegroundWindow() == w;
    DefWindowProcW(w, WM_NCACTIVATE, act, -1);
}

static void Abandon(HWND w) {
    if (RemoveWindowSubclass(w, WindowProc, kSubclassId)) --g_adopted;
}

static LRESULT CALLBACK WindowProc(HWND w, UINT m, WPARAM a, LPARAM b, UINT_PTR, DWORD_PTR) {
    // Moving or sizing a window runs a whole message loop inside one message, so this
    // can still be on the stack long after the window was abandoned.
    Inside in;
    // Every frame starts from a window message. Direct3D can switch implementations
    // while Ardia is idle, so look here, before the frame is drawn.
    if (g_drawThread == GetCurrentThreadId())
        for (auto& k : g_contexts)
            if (k.ctx) HookContext(&k);
    if (m == g_updateMessage) {
        SetBackdrop(w);
        UpdatePane(w, true);
        if (g_unloading) Abandon(w);
        return 0;
    }
    if (m == WM_NCACTIVATE && g_keepActive && g_look == kAcrylic && !g_unloading) a = TRUE;
    if (m == WM_WINDOWPOSCHANGED && g_look == kLiquid && !g_unloading) {
        LRESULT r = DefSubclassProc(w, m, a, b);
        UpdatePane(w, true);
        return r;
    }
    if (m == WM_NCDESTROY) {
        if (Pane* p = FindPane(w)) SetPane(p, nullptr, nullptr);  // Windows destroyed the child
        RemovePropW(w, kLightFrame);
        Abandon(w);
    }
    return DefSubclassProc(w, m, a, b);
}

static const WCHAR kArdiaClass[] = L"GpuiFast::Window";

static bool IsArdiaWindow(HWND w) {
    return HasClass(w, kArdiaClass) && !GetWindow(w, GW_OWNER) && (GetWindowLongW(w, GWL_STYLE) & WS_THICKFRAME);
}

static BOOL CALLBACK AdoptWindow(HWND w, LPARAM) {
    if (g_unloading || !IsArdiaWindow(w)) return TRUE;
    DWORD_PTR data;
    if (GetWindowSubclass(w, WindowProc, kSubclassId, &data)) {
        KeepFrame(w);
        UpdatePane(w, false);
    } else if (SetWindowSubclass(w, WindowProc, kSubclassId, 0)) {
        ++g_adopted;
        SetBackdrop(w);
        UpdatePane(w, false);
        Wh_Log(L"window %p adopted", w);
    }
    return TRUE;
}

// Goes to every window of Ardia's class. An adopted window that is now fullscreen may
// no longer pass IsArdiaWindow; windows that were never adopted ignore the message.
static BOOL CALLBACK NotifyWindow(HWND w, LPARAM) {
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    if (pid == GetCurrentProcessId() && HasClass(w, kArdiaClass))
        SendMessageW(w, g_updateMessage, 0, 0);
    return TRUE;
}

// ---- Swap chain hooks (they see every swap chain in the process) ---------------

using Present_t = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain*, UINT, UINT);
using Resize_t = HRESULT(STDMETHODCALLTYPE*)(IDXGISwapChain*, UINT, UINT, UINT, DXGI_FORMAT, UINT);
using Create_t = HRESULT(STDMETHODCALLTYPE*)(IDXGIFactory2*, IUnknown*, const DXGI_SWAP_CHAIN_DESC1*, IDXGIOutput*, IDXGISwapChain1**);
extern Method<Present_t> g_present;
extern Method<Resize_t> g_resize;
extern Method<Create_t> g_create;

static HRESULT OnPresent(IDXGISwapChain* s, UINT sync, UINT flags, Present_t present) {
    if (GetCurrentThreadId() == g_liquidThreadId) return present(s, sync, flags);
    g_drawThread = GetCurrentThreadId();
    static unsigned count;
    IUnknown* dev = nullptr;
    s->GetDevice(IID_ID3D11Device, (void**)&dev);
    Context* k = g_unloading ? nullptr : Attach(dev);
    if (dev) dev->Release();
    // New windows are picked up from their own thread, which is this one.
    if (k && (g_newWindow.exchange(false) | (count++ % 16 == 0))) EnumThreadWindows(GetCurrentThreadId(), AdoptWindow, 0);
    if (k && k->frames && k->frames % 240 == 0 && k->logged != k->frames) {
        k->logged = k->frames;
        Wh_Log(L"frames %u, background recognized %u, not %u", k->frames, k->matched, k->missed);
    }
    HRESULT hr = present(s, sync, flags);
    if (k) {
        if (hr == DXGI_ERROR_DEVICE_REMOVED || hr == DXGI_ERROR_DEVICE_RESET) {
            Wh_Log(L"graphics device lost");
            Drop(k);
        } else {
            HookContext(k);
        }
    }
    return hr;
}

template <int N> static HRESULT STDMETHODCALLTYPE PresentHook(IDXGISwapChain* s, UINT sync, UINT flags) {
    Inside in;
    return OnPresent(s, sync, flags, g_present.original[N]);
}

template <int N> static HRESULT STDMETHODCALLTYPE ResizeHook(IDXGISwapChain* s, UINT n, UINT w, UINT h, DXGI_FORMAT f, UINT flags) {
    Inside in;
    HRESULT hr = g_resize.original[N](s, n, w, h, f, flags);
    if (GetCurrentThreadId() == g_liquidThreadId) return hr;
    for (auto& k : g_contexts)
        if (k.ctx && SUCCEEDED(hr)) HookContext(&k);
    return hr;
}

template <int N> static HRESULT STDMETHODCALLTYPE CreateHook(IDXGIFactory2* f, IUnknown* dev, const DXGI_SWAP_CHAIN_DESC1* d, IDXGIOutput* o, IDXGISwapChain1** out) {
    Inside in;
    HRESULT hr = g_create.original[N](f, dev, d, o, out);
    if (SUCCEEDED(hr) && !g_unloading && GetCurrentThreadId() != g_liquidThreadId) {
        g_newWindow = true;
        Attach(dev);
    }
    return hr;
}

Method<Present_t> g_present{L"Present", EACH_VARIANT(PresentHook)};
Method<Resize_t> g_resize{L"ResizeBuffers", EACH_VARIANT(ResizeHook)};
Method<Create_t> g_create{L"CreateSwapChainForComposition", EACH_VARIANT(CreateHook)};

// ---- Start and stop ---------------------------------------------------------------

static HANDLE g_startThread;

// Finds the swap chain and factory methods through a throwaway device.
static DWORD WINAPI Start(void*) {
    if (FAILED(CompileShader(kShader, sizeof(kShader) - 1, "main", "ps_5_0", &g_shader)) ||
        FAILED(CompileShader(kShader, sizeof(kShader) - 1, "filter", "cs_5_0", &g_filter)))
        return 0;
    ID3D11Device* dev = nullptr;
    IDXGIDevice* xd = nullptr;
    IDXGIAdapter* adapter = nullptr;
    IDXGIFactory2* factory = nullptr;
    IDXGISwapChain1* chain = nullptr;
    if (SUCCEEDED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_BGRA_SUPPORT, nullptr, 0,
                                    D3D11_SDK_VERSION, &dev, nullptr, nullptr)) &&
        SUCCEEDED(dev->QueryInterface(IID_IDXGIDevice, (void**)&xd)) && SUCCEEDED(xd->GetAdapter(&adapter)) &&
        SUCCEEDED(adapter->GetParent(IID_IDXGIFactory2, (void**)&factory))) {
        DXGI_SWAP_CHAIN_DESC1 d{};
        d.Width = d.Height = 64;
        d.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        d.SampleDesc.Count = 1;
        d.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        d.BufferCount = 2;
        d.SwapEffect = DXGI_SWAP_EFFECT_FLIP_SEQUENTIAL;
        d.AlphaMode = DXGI_ALPHA_MODE_PREMULTIPLIED;
        if (SUCCEEDED(factory->CreateSwapChainForComposition(dev, &d, nullptr, &chain)) && !g_unloading) {
            void** t = *(void***)chain;
            void** ft = *(void***)factory;
            AcquireSRWLockExclusive(&g_hookLock);
            bool apply = HookVariant(g_create, ft[kCreateForComposition]);
            apply |= HookVariant(g_resize, t[kResizeBuffers]);
            apply |= HookVariant(g_present, t[kPresent]);
            if (apply) Wh_ApplyHookOperations();
            ReleaseSRWLockExclusive(&g_hookLock);
            Wh_Log(L"ready");
        }
    }
    if (chain) chain->Release();
    if (factory) factory->Release();
    if (adapter) adapter->Release();
    if (xd) xd->Release();
    if (dev) dev->Release();
    return 0;
}

// Page, GPU and helper processes are also called Ardia.exe, and so is the "ardia"
// command-line tool, which is a console program. Leave them all alone.
static bool IsBrowserProcess() {
    if (wcsstr(GetCommandLineW(), L"--type=")) return false;
    auto* base = (const BYTE*)GetModuleHandleW(nullptr);
    auto* headers = (const IMAGE_NT_HEADERS*)(base + ((const IMAGE_DOS_HEADER*)base)->e_lfanew);
    return headers->OptionalHeader.Subsystem == IMAGE_SUBSYSTEM_WINDOWS_GUI;
}

// Someone else can hold this file in memory after it was unloaded. Chromium's stack
// profiler does so in the first half minute of the browser. Starting the mod again
// then runs in the same copy, with everything as the last run left it.
static void ResetState() {
    g_clear.Forget();
    g_draw.Forget();
    g_map.Forget();
    g_unmap.Forget();
    g_present.Forget();
    g_resize.Forget();
    g_create.Forget();
    for (auto& k : g_contexts) k = {};
    for (auto& p : g_panes) p = {};
    g_shader = g_filter = nullptr;
    g_liquidThread = g_wake = g_startThread = nullptr;
    g_liquidThreadId = g_drawThread = g_frameThread = 0;
    g_inside = g_adopted = 0;
    g_paneShown = g_liquidFailed = g_liquidStop = g_paneClass = false;
    g_newWindow = true;
    g_unloading = false;
}

BOOL Wh_ModInit() {
    if (!IsBrowserProcess()) return FALSE;
    ResetState();
    g_compiler = LoadLibraryExW(L"d3dcompiler_47.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    g_updateMessage = RegisterWindowMessageW(L"ArdiaGlassUpdate");
    LoadSettings();
    return WindhawkUtils::SetFunctionHook(DwmSetWindowAttribute, DwmSetHook, &g_dwmSet);
}

void Wh_ModAfterInit() {
    StartLiquid();
    g_startThread = CreateThread(nullptr, 0, Start, nullptr, 0, nullptr);
}

void Wh_ModSettingsChanged() {
    LoadSettings();
    EnumWindows(NotifyWindow, 0);
    if (g_wake) SetEvent(g_wake);
}

void Wh_ModBeforeUninit() {
    Wh_Log(L"unloading");
    g_unloading = true;
    if (g_startThread) {
        WaitForSingleObject(g_startThread, INFINITE);
        CloseHandle(g_startThread);
    }
    // Let a thread that is just adding a hook finish. No new ones start after this.
    AcquireSRWLockExclusive(&g_hookLock);
    ReleaseSRWLockExclusive(&g_hookLock);
    // Backdrop and panes off, window procedure removed. A window that was adopted at
    // this very moment needs the second round.
    do EnumWindows(NotifyWindow, 0);
    while (g_adopted && (Sleep(20), true));
    StopLiquid();
}

// Windhawk has removed the hooks by now.
void Wh_ModUninit() {
    // Let calls that are still running finish. While a window is being dragged that
    // takes until the drag ends.
    while (g_inside) Sleep(5);
    Sleep(50);  // for the last instructions after the count
    for (auto& k : g_contexts)
        if (k.ctx) Drop(&k);
    if (g_shader) g_shader->Release();
    if (g_filter) g_filter->Release();
    if (g_compiler) FreeLibrary(g_compiler);
    if (g_wake) CloseHandle(g_wake);
    if (g_paneClass) UnregisterClassW(kPaneClass, kInstance);
}

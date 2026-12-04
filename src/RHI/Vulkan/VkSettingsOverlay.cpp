#include <algorithm>
#include "RHI/Vulkan/VkDevice.h"
#include "Port/SettingsUI/SettingsView.h"

namespace settingsui {
using rhi::vk::g_pVkDevice;
namespace {
int screenWidth, screenHeight;
bool emptyClip;
}

Texture Upload(const unsigned char* rgba, int w, int h)
{
    rhi::Texture* texture = nullptr;
    if (!g_pVkDevice || FAILED(g_pVkDevice->CreateTexture(w, h, 1, 0, D3DFMT_A8B8G8R8,
            D3DPOOL_MANAGED, &texture, nullptr))) return 0;
    D3DLOCKED_RECT lock;
    if (FAILED(texture->LockRect(0, &lock, nullptr, 0))) { texture->Release(); return 0; }
    for (int y = 0; y < h; ++y)
        memcpy(static_cast<unsigned char*>(lock.pBits) + y * lock.Pitch, rgba + size_t(y) * w * 4, size_t(w) * 4);
    texture->UnlockRect(0);
    return reinterpret_cast<Texture>(texture);
}

void Release(Texture texture)
{
    reinterpret_cast<rhi::Texture*>(texture)->Release();
}

void Clip(int x, int y, int w, int h)
{
    // The fixed-function POSITIONT transform accounts for the viewport origin. Clipping by viewport
    // preserves the game's scissor rectangle, including when it was set on the command worker.
    int left = std::clamp(x, 0, screenWidth), top = std::clamp(y, 0, screenHeight);
    int right = w < 0 ? screenWidth : std::clamp(x + w, left, screenWidth);
    int bottom = h < 0 ? screenHeight : std::clamp(y + h, top, screenHeight);
    emptyClip = left >= right || top >= bottom;
    if (!emptyClip) {
        D3DVIEWPORT9 vp = {DWORD(left), DWORD(top), DWORD(right-left), DWORD(bottom-top), 0.f, 1.f};
        g_pVkDevice->SetViewport(&vp);
    }
}

void Draw(const Vertex* vertices, int count, const int* indices, int indexCount, Texture texture)
{
    if (emptyClip || !count || !indexCount) return;
    auto* d = g_pVkDevice;
    d->SetTexture(0, reinterpret_cast<rhi::Texture*>(texture));
    d->SetTextureStageState(0, D3DTSS_COLOROP, texture ? D3DTOP_MODULATE : D3DTOP_SELECTARG1);
    d->SetTextureStageState(0, D3DTSS_ALPHAOP, texture ? D3DTOP_MODULATE : D3DTOP_SELECTARG1);
    d->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST, 0, count, indexCount / 3, indices, D3DFMT_INDEX32, vertices, sizeof(Vertex));
}
}

namespace rhi { namespace vk {
void RenderSettingsOverlay(VulkanDevice& d)
{
    if (!settingsui::IsVisible() || !d.m_pBackBuffer) return;
    auto& a = d.m_kApi;
    const auto vp = a.vp;
    const DWORD fvf = a.fvf, offset = a.vbOffset[0], stride = a.vbStride[0];
    CsRef<VertexDeclaration> decl(a.decl);
    CsRef<VertexShader> vs(a.vs);
    CsRef<PixelShader> ps(a.ps);
    CsRef<VertexBuffer> vb(a.vb[0]);
    CsRef<IndexBuffer> ib(a.ib);
    CsRef<BaseTexture> texture(a.tex[0]);
    CsRef<Surface> rt(a.rt[0]), ds(a.ds);
    CsRef<Surface> otherTargets[] = {CsRef<Surface>(a.rt[1]), CsRef<Surface>(a.rt[2]), CsRef<Surface>(a.rt[3])};
    static_assert(kMaxRenderTargets == 4, "Save all color targets before drawing the settings panel");
    struct { D3DRENDERSTATETYPE state; DWORD value, saved; } render[] = {
        {D3DRS_ZENABLE, FALSE}, {D3DRS_ZWRITEENABLE, FALSE}, {D3DRS_STENCILENABLE, FALSE}, {D3DRS_LIGHTING, FALSE},
        {D3DRS_FOGENABLE, FALSE}, {D3DRS_CULLMODE, D3DCULL_NONE}, {D3DRS_ALPHATESTENABLE, FALSE},
        {D3DRS_ALPHABLENDENABLE, TRUE}, {D3DRS_BLENDOP, D3DBLENDOP_ADD}, {D3DRS_SRCBLEND, D3DBLEND_ONE},
        {D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA}, {D3DRS_SEPARATEALPHABLENDENABLE, FALSE},
        {D3DRS_COLORWRITEENABLE, 15}, {D3DRS_SCISSORTESTENABLE, FALSE}, {D3DRS_SRGBWRITEENABLE, FALSE},
        {D3DRS_FILLMODE, D3DFILL_SOLID}, {D3DRS_CLIPPLANEENABLE, 0}
    };
    struct { DWORD stage; D3DTEXTURESTAGESTATETYPE state; DWORD value, saved; } stages[] = {
        {0,D3DTSS_COLOROP,D3DTOP_MODULATE}, {0,D3DTSS_ALPHAOP,D3DTOP_MODULATE},
        {0,D3DTSS_COLORARG1,D3DTA_DIFFUSE}, {0,D3DTSS_ALPHAARG1,D3DTA_DIFFUSE},
        {0,D3DTSS_COLORARG2,D3DTA_TEXTURE}, {0,D3DTSS_ALPHAARG2,D3DTA_TEXTURE},
        {0,D3DTSS_TEXCOORDINDEX,0}, {0,D3DTSS_TEXTURETRANSFORMFLAGS,D3DTTFF_DISABLE},
        {0,D3DTSS_RESULTARG,D3DTA_CURRENT}, {1,D3DTSS_COLOROP,D3DTOP_DISABLE}
    };
    struct { D3DSAMPLERSTATETYPE state; DWORD value, saved; } sampling[] = {
        {D3DSAMP_ADDRESSU,D3DTADDRESS_CLAMP}, {D3DSAMP_ADDRESSV,D3DTADDRESS_CLAMP},
        {D3DSAMP_MINFILTER,D3DTEXF_LINEAR}, {D3DSAMP_MAGFILTER,D3DTEXF_LINEAR},
        {D3DSAMP_MIPFILTER,D3DTEXF_NONE}, {D3DSAMP_SRGBTEXTURE,FALSE}
    };
    for (auto& s : render) { s.saved = a.rs[s.state]; d.SetRenderState(s.state, s.value); }
    for (auto& s : stages) { s.saved = a.tss[s.stage][s.state]; d.SetTextureStageState(s.stage, s.state, s.value); }
    for (auto& s : sampling) { s.saved = a.ss[0][s.state]; d.SetSamplerState(0, s.state, s.value); }
    for (int i = 1; i < kMaxRenderTargets; ++i)
        if (otherTargets[i-1].p) d.SetRenderTarget(i, nullptr);
    d.SetRenderTarget(0, d.m_pBackBuffer);
    d.SetDepthStencilSurface(nullptr);
    d.SetVertexShader(nullptr);
    d.SetPixelShader(nullptr);
    d.SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    settingsui::screenWidth = int(d.m_pBackBuffer->Width());
    settingsui::screenHeight = int(d.m_pBackBuffer->Height());
    settingsui::Clip(0, 0, -1, -1);
    settingsui::Resize(settingsui::screenWidth, settingsui::screenHeight);
    settingsui::Render();
    d.SetRenderTarget(0, rt.p);
    for (int i = 1; i < kMaxRenderTargets; ++i)
        if (otherTargets[i-1].p) d.SetRenderTarget(i, otherTargets[i-1].p);
    d.SetDepthStencilSurface(ds.p);
    d.SetViewport(&vp);
    d.SetTexture(0, texture.p);
    if (fvf) d.SetFVF(fvf); else d.SetVertexDeclaration(decl.p);
    d.SetVertexShader(vs.p);
    d.SetPixelShader(ps.p);
    d.SetStreamSource(0, vb.p, offset, stride);
    d.SetIndices(ib.p);
    for (auto& s : sampling) d.SetSamplerState(0, s.state, s.saved);
    for (auto& s : stages) d.SetTextureStageState(s.stage, s.state, s.saved);
    for (auto& s : render) d.SetRenderState(s.state, s.saved);
}
}}

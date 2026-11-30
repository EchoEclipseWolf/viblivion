// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9DynamicTextureData.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"


// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00779630 XB1.2.1 0x825D60A8 PC1.2 0x008BA160 PC1.1 0x006DE2A0 PC1.0 0x006DE2E0 XB1.0 ?.
NiDX9DynamicTextureData* NiDX9DynamicTextureData::Create(NiDynamicTexture* pkTexture)
{
    NiDX9Renderer* renderer = static_cast<NiDX9Renderer*>(
        NiRenderer::GetRenderer());
    NiDX9DynamicTextureData* data =
        new NiDX9DynamicTextureData(pkTexture, renderer);

    const NiPixelFormat* pkFmt = data->CreateSurf(
        pkTexture, renderer->IsDynamicTexturesCapable());
    if (!pkFmt)
    {
        if (data)
            delete data;
        return 0;
    }

    data->m_pkTexture->SetRendererData(
        reinterpret_cast<NiTexture::RendererData*>(data));
    return data;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiDX9DynamicTextureData::NiDX9DynamicTextureData(
    NiDynamicTexture* texture, NiDX9Renderer* renderer) throw()
    : NiDX9TextureData(texture, renderer), m_pkD3DLockableSysMemTexture(0), m_bLocked(0)
{
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00779480 XB1.2.1 ? PC1.2 0x00625AC0 PC1.1 0x00614850 PC1.0 0x006149F0 XB1.0 ?.
D3DBaseTexturePtr NiDX9DynamicTextureData::GetSysMemTexture()
{
    return m_pkD3DLockableSysMemTexture;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00779490 XB1.2.1 ? PC1.2 0x008B9FC0 PC1.1 0x006DE110 PC1.0 0x006DE150 XB1.0 ?.
UInt8 NiDX9DynamicTextureData::IsLocked()
{
    return m_bLocked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007794A0 XB1.2.1 ? PC1.2 0x008B9FD0 PC1.1 0x006DE120 PC1.0 0x006DE160 XB1.0 ?.
void NiDX9DynamicTextureData::SetLocked(UInt8 bTextureLocked)
{
    m_bLocked = bTextureLocked;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiDX9DynamicTextureData::~NiDX9DynamicTextureData()
{
    m_pkRenderer->RemoveDynamicTextureData(
        static_cast<NiDynamicTexture*>(m_pkTexture));
}

// FUNCTION PC1.2.1 0x007796B0 XB1.2.1 ? PC1.2 0x008BA1E0 PC1.1 0x006DE320 PC1.0 0x006DE360 XB1.0 ?.

extern void NiDX9Warning(const char* format, ...);
extern const char* NiDX9ErrorString(unsigned int result);

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007794B0 XB1.2.1 ? PC1.2 0x008B9FE0 PC1.1 0x006DE130 PC1.0 0x006DE170 XB1.0 ?.
const NiPixelFormat* NiDX9DynamicTextureData::CreateSurf(const NiDynamicTexture* pkTexture, bool bDynTexturesCap)
{
    if (pkTexture == 0)
        return NULL;

    m_uiWidth = pkTexture->GetWidth();
    m_uiHeight = pkTexture->GetHeight();
    m_uiLevels = 1;

    // Need a format.  Determine the desired pixel format for the buffer.  For
    // now, just look at the alpha.
    const NiTexture::FormatPrefs kPrefs = pkTexture->GetFormatPreferences();
    NiPixelFormat** ppkDestFmts = m_pkRenderer->GetTextureFormatArray(
        NiDX9Renderer::TEXUSE_TEX);

    const NiPixelFormat* pkFmt = FindClosestPixelFormat(kPrefs,
        GetRenderer()->m_aapkTextureFormats[0]);

    m_kPixelFormat = *pkFmt;

    D3DFORMAT eD3DFmt = (D3DFORMAT)pkFmt->GetRendererHint();

    LPDIRECT3DDEVICE9 pkD3DDevice9 = m_pkRenderer->GetD3DDevice();
    D3DTexturePtr pkD3DTexture = NULL;

    if (bDynTexturesCap)
    {
        // The video card supports dynamic textures (meaning lockable textures
        // in video memory), so allocate the texture in video card memory.
        HRESULT eD3DRet = pkD3DDevice9->CreateTexture(m_uiWidth, m_uiHeight, 1,
            D3DUSAGE_DYNAMIC, eD3DFmt, D3DPOOL_DEFAULT, &pkD3DTexture, NULL);
        if (FAILED(eD3DRet))
        {
            NiDX9Warning("NiDX9DynamicTextureData::CreateSurf> "
                "Failed CreateImageSurface - %s", NiDX9ErrorString(eD3DRet));
            m_pkD3DTexture = NULL;
            return NULL;
        }

        m_pkD3DTexture = pkD3DTexture;
        D3D_POINTER_CHECK(m_pkD3DTexture);
    }
    else
    {
        // The video card does not support dynamic textures, so allocate an
        // unlockable texture in video memory and a lockable texture in system
        // memory.
        // (Later, the system memory texture may be locked and modified; then
        // the video memory texture may be updated via
        // IDirect3DDevice9::UpdateTexture().)

        // Allocate the video memory.
        HRESULT eD3DRet = pkD3DDevice9->CreateTexture(m_uiWidth, m_uiHeight, 1,
            0, eD3DFmt, D3DPOOL_DEFAULT, &pkD3DTexture, NULL);
        if (FAILED(eD3DRet))
        {
            NiDX9Warning("NiDX9DynamicTextureData::CreateSurf> "
                "Failed CreateImageSurface - %s", NiDX9ErrorString(eD3DRet));
            m_pkD3DTexture = NULL;
            return NULL;
        }

        m_pkD3DTexture = pkD3DTexture;
        D3D_POINTER_CHECK(m_pkD3DTexture);
        pkD3DTexture = NULL;

        eD3DRet = pkD3DDevice9->CreateTexture(m_uiWidth, m_uiHeight, 1,
            0, eD3DFmt, D3DPOOL_SYSTEMMEM, &pkD3DTexture, NULL);
        if (FAILED(eD3DRet))
        {
            NiDX9Renderer::Warning("NiDX9DynamicTextureData::CreateSurf> "
            "Failed CreateImageSurface - %s", 
                NiDX9ErrorString((unsigned int)eD3DRet));
            m_pkD3DLockableSysMemTexture = NULL;
            return NULL;
        }

        m_pkD3DLockableSysMemTexture = pkD3DTexture;
        D3D_POINTER_CHECK(m_pkD3DLockableSysMemTexture);
    }

    return pkFmt;
}

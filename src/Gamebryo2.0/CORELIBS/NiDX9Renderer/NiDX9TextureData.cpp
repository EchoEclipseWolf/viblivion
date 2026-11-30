// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9TextureData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B42064 XB1.2.1 ? PC1.2 0x00BA3464 PC1.1 0x00B006B4 PC1.0 0x00AE69FC XB1.0 ?. Name src: inferred
UInt32 g_renderedTextureMemory;
// GLOBAL PC1.2.1 0x00B42068 XB1.2.1 ? PC1.2 0x00BA3468 PC1.1 0x00B006B8 PC1.0 0x00AE6A00 XB1.0 ?. Name src: inferred
UInt32 g_renderedTexturePageWaste;
// GLOBAL PC1.2.1 0x00B42860 XB1.2.1 ? PC1.2 0x00BA3C90 PC1.1 0x00B00E80 PC1.0 0x00AE7200 XB1.0 ?. Name src: inferred
UInt32 g_renderedCubeMapMemory;
// GLOBAL PC1.2.1 0x00B42864 XB1.2.1 ? PC1.2 0x00BA3C94 PC1.1 0x00B00E84 PC1.0 0x00AE7204 XB1.0 ?. Name src: inferred
UInt32 g_renderedCubeMapPageWaste;

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x00773960 XB1.2.1 ? PC1.2 0x008B4B80 PC1.1 0x006D8720 PC1.0 0x006D8770 XB1.0 ?.
const NiPixelFormat* NiDX9TextureData::FindClosestPixelFormat(const NiTexture::FormatPrefs& kPrefs, NiPixelFormat* const* ppkDestFmts)
{
    NiTexture::FormatPrefs::PixelLayout eLayout = kPrefs.m_ePixelLayout;
    NiTexture::FormatPrefs::AlphaFormat eAlpha = kPrefs.m_eAlphaFmt;

    if (eLayout == NiTexture::FormatPrefs::PIX_DEFAULT)
        eLayout = NiTexture::FormatPrefs::TRUE_COLOR_32;
    if (eAlpha == NiTexture::FormatPrefs::ALPHA_DEFAULT)
        eAlpha = NiTexture::FormatPrefs::NONE;
    
    if ((eLayout == NiTexture::FormatPrefs::PALETTIZED_8 ||
        eLayout == NiTexture::FormatPrefs::PALETTIZED_4) &&
        (eAlpha == NiTexture::FormatPrefs::NONE))
    {
        if (ppkDestFmts[NiDX9Renderer::TEX_PAL8])
            return ppkDestFmts[NiDX9Renderer::TEX_PAL8];
    }
    else if ((eLayout == NiTexture::FormatPrefs::PALETTIZED_8 ||
        eLayout == NiTexture::FormatPrefs::PALETTIZED_4) &&
        ((eAlpha == NiTexture::FormatPrefs::BINARY) ||
        (eAlpha == NiTexture::FormatPrefs::SMOOTH)))
    {
        if (ppkDestFmts[NiDX9Renderer::TEX_PALA8])
            return ppkDestFmts[NiDX9Renderer::TEX_PALA8];
    }

    switch (eLayout)
    {
        // If the above code didn't handle the palettized case, we have to
        // resort to using the RGB cases
        case NiTexture::FormatPrefs::PALETTIZED_4:
        case NiTexture::FormatPrefs::PALETTIZED_8:
        // For now, treat compressed as 16-bit
        case NiTexture::FormatPrefs::COMPRESSED:
        {
            switch (eAlpha)
            {
                case NiTexture::FormatPrefs::NONE:
                case NiTexture::FormatPrefs::BINARY:
                {    
                    if (ppkDestFmts[NiDX9Renderer::TEX_DXT1])
                        return ppkDestFmts[NiDX9Renderer::TEX_DXT1];
                    break;
                }
                case NiTexture::FormatPrefs::SMOOTH:
                {
                    if (ppkDestFmts[NiDX9Renderer::TEX_DXT3])
                        return ppkDestFmts[NiDX9Renderer::TEX_DXT3];
                    break;
                }
            }
            // NO BREAK - fall to below
        }
        case NiTexture::FormatPrefs::HIGH_COLOR_16:
        {
            switch (eAlpha)
            {
                case NiTexture::FormatPrefs::NONE:
                {
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGB565])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGB565];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGB555])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGB555];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGB888])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGB888];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA5551])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
                    break;
                }
                case NiTexture::FormatPrefs::BINARY:
                {
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA5551])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
                    break;
                }
                case NiTexture::FormatPrefs::SMOOTH:
                {
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
                    break;
                }
            }
            break;
        }
        case NiTexture::FormatPrefs::BUMPMAP:
        {
            if (ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA888])
                return ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA888];
            if (eAlpha == NiTexture::FormatPrefs::NONE)
            {
                if (ppkDestFmts[NiDX9Renderer::TEX_BUMP88])
                    return ppkDestFmts[NiDX9Renderer::TEX_BUMP88];
                if (ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA556])
                    return ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA556];
            }
            else
            {
                if (ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA556])
                    return ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA556];
                if (ppkDestFmts[NiDX9Renderer::TEX_BUMP88])
                    return ppkDestFmts[NiDX9Renderer::TEX_BUMP88];
            }
            // NO BREAK - fall to below
        }
        case NiTexture::FormatPrefs::TRUE_COLOR_32:
        {
            switch (eAlpha)
            {
                case NiTexture::FormatPrefs::NONE:
                {
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGB888])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGB888];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGB565])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGB565];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGB555])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGB555];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA5551])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
                    break;
                }
                case NiTexture::FormatPrefs::BINARY:
                {
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA5551])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
                    break;
                }
                case NiTexture::FormatPrefs::SMOOTH:
                {
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA8888])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
                    if (ppkDestFmts[NiDX9Renderer::TEX_RGBA4444])
                        return ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
                    break;
                }
            }
            break;
        }
        case NiTexture::FormatPrefs::SINGLE_COLOR_8:
        {
            // Fall back to 16 bits if necessary
            if (eAlpha == NiTexture::FormatPrefs::NONE)
            {
                if (ppkDestFmts[NiDX9Renderer::TEX_L8])
                    return ppkDestFmts[NiDX9Renderer::TEX_L8];
                if (ppkDestFmts[NiDX9Renderer::TEX_RGB565])
                    return ppkDestFmts[NiDX9Renderer::TEX_RGB565];
                if (ppkDestFmts[NiDX9Renderer::TEX_RGB555])
                    return ppkDestFmts[NiDX9Renderer::TEX_RGB555];
                if (ppkDestFmts[NiDX9Renderer::TEX_RGB888])
                    return ppkDestFmts[NiDX9Renderer::TEX_RGB888];
                if (ppkDestFmts[NiDX9Renderer::TEX_RGBA8888])
                    return ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
                if (ppkDestFmts[NiDX9Renderer::TEX_RGBA5551])
                    return ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
                if (ppkDestFmts[NiDX9Renderer::TEX_RGBA4444])
                    return ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
            }
            else
            {
                if (ppkDestFmts[NiDX9Renderer::TEX_A8])
                    return ppkDestFmts[NiDX9Renderer::TEX_A8];
                if (ppkDestFmts[NiDX9Renderer::TEX_RGBA5551])
                    return ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
                if (ppkDestFmts[NiDX9Renderer::TEX_RGBA4444])
                    return ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
                if (ppkDestFmts[NiDX9Renderer::TEX_RGBA8888])
                    return ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
            }
            break;
        }
        case NiTexture::FormatPrefs::SINGLE_COLOR_16:
        {
            // Fall back to larger formats, then to more channels
            if (ppkDestFmts[NiDX9Renderer::TEX_R16F])
                return ppkDestFmts[NiDX9Renderer::TEX_R16F];
            if (ppkDestFmts[NiDX9Renderer::TEX_R32F])
                return ppkDestFmts[NiDX9Renderer::TEX_R32F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RG32F])
                return ppkDestFmts[NiDX9Renderer::TEX_RG32F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RG64F])
                return ppkDestFmts[NiDX9Renderer::TEX_RG64F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA64F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA64F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA128F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA128F];
            break;
        }
        case NiTexture::FormatPrefs::SINGLE_COLOR_32:
        {
            // Fall back to more channels, then to smaller formats
            if (ppkDestFmts[NiDX9Renderer::TEX_R32F])
                return ppkDestFmts[NiDX9Renderer::TEX_R32F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RG64F])
                return ppkDestFmts[NiDX9Renderer::TEX_RG64F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA128F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA128F];
            if (ppkDestFmts[NiDX9Renderer::TEX_R16F])
                return ppkDestFmts[NiDX9Renderer::TEX_R16F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RG32F])
                return ppkDestFmts[NiDX9Renderer::TEX_RG32F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA64F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA64F];
            break;
        }
        case NiTexture::FormatPrefs::DOUBLE_COLOR_32:
        {
            // Fall back to larger formats, then to more channels
            if (ppkDestFmts[NiDX9Renderer::TEX_RG32F])
                return ppkDestFmts[NiDX9Renderer::TEX_RG32F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RG64F])
                return ppkDestFmts[NiDX9Renderer::TEX_RG64F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA64F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA64F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA128F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA128F];
            break;
        }
        case NiTexture::FormatPrefs::DOUBLE_COLOR_64:
        {
            // Fall back to more channels, then to smaller formats
            if (ppkDestFmts[NiDX9Renderer::TEX_RG64F])
                return ppkDestFmts[NiDX9Renderer::TEX_RG64F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA128F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA128F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RG32F])
                return ppkDestFmts[NiDX9Renderer::TEX_RG32F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA64F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA64F];
            break;
        }
        case NiTexture::FormatPrefs::FLOAT_COLOR_32:
        {
            // Fall back to larger formats
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA64F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA64F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA128F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA128F];
            break;
        }
        case NiTexture::FormatPrefs::FLOAT_COLOR_64:
        {
            // Fall back to larger formats
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA128F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA128F];
            if (ppkDestFmts[NiDX9Renderer::TEX_RGBA64F])
                return ppkDestFmts[NiDX9Renderer::TEX_RGBA64F];
            break;
        }
        default:
            assert(0); // Must add case above.
    }

    return NULL;
}

// FUNCTION PC1.2.1 0x00773920 XB1.2.1 ? PC1.2 0x008B4B40 PC1.1 0x006D86E0 PC1.0 0x006D8730 XB1.0 ?.
NiDX9TextureData::~NiDX9TextureData() throw()
{
    if (m_pkD3DTexture)
    {
        assert(m_pkRenderer && m_pkRenderer->GetRenderState());
        m_pkRenderer->GetRenderState()->ClearTexture(m_pkD3DTexture);

        NiDX9Renderer::ReleaseTextureResource((D3DTexturePtr)m_pkD3DTexture);

        m_pkD3DTexture = 0;
    }
}

// FUNCTION PC1.2.1 0x00774370 XB1.2.1 ? PC1.2 0x008B5590 PC1.1 0x006D9160 PC1.0 0x006D91B0 XB1.0 ?.

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007738E0 XB1.2.1 0x825D5838 PC1.2 0x008B4B00 PC1.1 0x006D86A0 PC1.0 0x006D86F0 XB1.0 ?.
NiDX9TextureData::NiDX9TextureData(NiTexture* pkTexture, NiDX9Renderer* pkRenderer)
    : NiTexture::RendererData(pkTexture), m_pkRenderer(pkRenderer), m_uiTexture(0),
    m_uiWidth(0), m_uiHeight(0), m_uiLevels(0)
{
    /* */
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00760C40 XB1.2.1 0x82836428 PC1.2 0x00899B10 PC1.1 F0x00803F10 PC1.0 0x00803DD0 XB1.0 ?.
const NiPixelFormat* NiDX9TextureData::GetPixelFormat() const
{
    return &m_kPixelFormat;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x004CA790 XB1.2.1 0x824E7B70 PC1.2 0x00899AF0 PC1.1 F0x004E51D0 PC1.0 F0x004E5490 XB1.0 ?.
UInt32 NiDX9TextureData::GetWidth() const
{
    return m_uiWidth;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00760C30 XB1.2.1 0x824E9C40 PC1.2 0x00899B00 PC1.1 0x006C56B0 PC1.0 0x006C5590 XB1.0 ?.
UInt32 NiDX9TextureData::GetHeight() const
{
    return m_uiHeight;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00625D30 XB1.2.1 0x824C6550 PC1.2 0x00625AB0 PC1.1 0x00614840 PC1.0 0x006149E0 XB1.0 ?.
UInt32 NiDX9TextureData::GetLevels()
{
    return m_uiLevels;
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006B67E0 XB1.2.1 0x824E78F8 PC1.2 F0x006B61C0 PC1.1 F0x0069D640 PC1.0 F0x0069D5C0 XB1.0 ?.
D3DBaseTexturePtr NiDX9TextureData::GetD3DTexture()
{
    return m_pkD3DTexture;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00774250 XB1.2.1 0x825D04D0 PC1.2 0x008B5470 PC1.1 0x006D9040 PC1.0 0x006D9090 XB1.0 ?.
void NiDX9TextureData::ClearTextureData(NiDX9Renderer* pkRenderer)
{
    for (NiTexture* texture = NiTexture::GetListHead(); texture;
        texture = texture->GetListNext())
    {
        NiTexture::RendererData* data = texture->GetRendererData();
        if (data)
        {
            texture->SetRendererData(0);
            delete data;
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00774280 XB1.2.1 0x8251AA58 PC1.2 0x008B54A0 PC1.1 0x006D9080 PC1.0 0x006D90D0 XB1.0 ?.
bool NiDX9TextureData::InitializeFromD3DTexture(D3DBaseTexturePtr pkD3DTexture)
{
    m_uiLevels = pkD3DTexture->GetLevelCount();

    D3DRESOURCETYPE eType = pkD3DTexture->GetType();
    if (eType == D3DRTYPE_TEXTURE)
    {
        D3DTexturePtr pkTex = (D3DTexturePtr)pkD3DTexture;

        D3DSURFACE_DESC kDesc;
        HRESULT hr = pkTex->GetLevelDesc(0, &kDesc);
        if (FAILED(hr))
            return false;

        m_uiWidth = kDesc.Width;
        m_uiHeight = kDesc.Height;

        // Currently do not support palettized D3D textures
        if (kDesc.Format == D3DFMT_A8P8 || kDesc.Format == D3DFMT_P8)
            return false;

        NiDX9PixelFormat::InitFromD3DFormat(kDesc.Format, 
            m_kPixelFormat);
    }
    else if (eType == D3DRTYPE_CUBETEXTURE)
    {
        LPDIRECT3DCUBETEXTURE9 pkTex = (LPDIRECT3DCUBETEXTURE9)pkD3DTexture;

        D3DSURFACE_DESC kDesc;
        HRESULT hr = pkTex->GetLevelDesc(0, &kDesc);
        if (FAILED(hr))
            return false;

        m_uiWidth = kDesc.Width;
        m_uiHeight = kDesc.Height;

        // Currently do not support palettized D3D textures
        if (kDesc.Format == D3DFMT_A8P8 || kDesc.Format == D3DFMT_P8)
            return false;

        NiDX9PixelFormat::InitFromD3DFormat(kDesc.Format, 
            m_kPixelFormat);
    }
    else if (eType == D3DRTYPE_VOLUMETEXTURE)
    {
        LPDIRECT3DVOLUMETEXTURE9 pkTex = (LPDIRECT3DVOLUMETEXTURE9)pkD3DTexture;

        D3DVOLUME_DESC kDesc;
        HRESULT hr = pkTex->GetLevelDesc(0, &kDesc);
        if (FAILED(hr))
            return false;

        m_uiWidth = kDesc.Width;
        m_uiHeight = kDesc.Height;

        // Currently do not support palettized D3D textures
        if (kDesc.Format == D3DFMT_A8P8 || kDesc.Format == D3DFMT_P8)
            return false;

        NiDX9PixelFormat::InitFromD3DFormat(kDesc.Format, 
            m_kPixelFormat);
    }

    return true;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00773870 XB1.2.1 ? PC1.2 0x008B4A90 PC1.1 0x006D8630 PC1.0 0x006D8680 XB1.0 ?.
bool NiPixelFormat::GetComponent(UInt32 uiWhichComponent, Component& eComponent, Representation& eRep, UInt8& ucBPC, bool& bSigned) const
{
    assert(uiWhichComponent < NUM_COMPS);
    bSigned = m_akComponents[uiWhichComponent].m_bSigned;
    ucBPC = m_akComponents[uiWhichComponent].m_ucBitsPerComponent;
    eRep = m_akComponents[uiWhichComponent].m_eRepresentation;
    eComponent = m_akComponents[uiWhichComponent].m_eComponent;

    if (eComponent != COMP_EMPTY)
        return true;
    else
        return false;
}

enum
{
    kTEX_RGB555, kTEX_RGB565, kTEX_RGB888, kTEX_RGBA5551, kTEX_RGBA4444,
    kTEX_RGBA8888, kTEX_PAL8, kTEX_PALA8, kTEX_DXT1, kTEX_DXT3, kTEX_DXT5,
    kTEX_BUMP88, kTEX_BUMPLUMA556, kTEX_BUMPLUMA888, kTEX_L8, kTEX_A8,
    kTEX_R16F, kTEX_RG32F, kTEX_RGBA64F, kTEX_R32F, kTEX_RG64F,
    kTEX_RGBA128F
};

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007738C0 XB1.2.1 ? PC1.2 0x008B4AE0 PC1.1 0x006D8680 PC1.0 0x006D86D0 XB1.0 ?.
UInt32 NiPixelFormat::GetNumComponents() const
{
    for (unsigned int i = 0; i < NUM_COMPS; i++)
    {
        if (m_akComponents[i].m_eComponent == COMP_EMPTY)
            return i;
    }

    return NUM_COMPS;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00773BA0 XB1.2.1 0x825CF878 PC1.2 0x008B4DC0 PC1.1 0x006D8990 PC1.0 0x006D89E0 XB1.0 ?.
const NiPixelFormat* NiDX9TextureData::FindMatchingPixelFormat(const NiPixelFormat& kSrcFmt, const NiTexture::FormatPrefs& kPrefs, NiPixelFormat** ppkDestFmts)
{
    // * Must always select a pixel format that exists for the renderer
    // * We must select format pairs that can be converted between.  Use a 
    // less desirable format if the desirable format cannot supported by the 
    // current image converter
    // * In general, prefer matching the desires of the format prefs

    NiPixelFormat::Format eFmt = kSrcFmt.GetFormat();
    NiImageConverter* pkConvert = NiImageConverter::GetImageConverter();
    const NiPixelFormat* pkDestFmt = NULL;

    // DX9 renderer doesn't deal with Xenon-tiled platform-specific textures.
    if (kSrcFmt.GetTiling() != NiPixelFormat::TILE_NONE)
        return NULL;

    if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::BUMPMAP)
    {
        if ((eFmt == NiPixelFormat::FORMAT_BUMPLUMA) || 
            (eFmt == NiPixelFormat::FORMAT_RGBA))
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA888];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }

            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA556];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }

            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMP88];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        else
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMP88];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }

            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA888];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }

            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA556];
            if (pkDestFmt && pkConvert->CanConvertPixelData(
                kSrcFmt, *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        return NULL;
    }

    switch (eFmt)
    {
    case NiPixelFormat::FORMAT_PAL:
    case NiPixelFormat::FORMAT_RGB:
        {
            if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::COMPRESSED)
            {
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT1];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT3];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT5];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }

            bool bTrueColor = true;

            // Prefer true color formats for true color and high color
            // formats for high color, unless requested explicitly otherwise
            if ((bTrueColor && (kPrefs.m_ePixelLayout ==
                NiTexture::FormatPrefs::HIGH_COLOR_16)) ||
                (!bTrueColor && (kPrefs.m_ePixelLayout !=
                NiTexture::FormatPrefs::TRUE_COLOR_32)))
            {
                // Prefer 16 bit over 32 bit
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGB565];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGB555];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGB888];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }
            else
            {
                // Prefer 32 bit over 16 bit
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGB888];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGB565];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGB555];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }

            // Last-ditch efforts to find _some_ working format
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }

            return NULL;
        }

    case NiPixelFormat::FORMAT_PALALPHA:
    case NiPixelFormat::FORMAT_RGBA:
        // fall down below to RGBA case
        break;

    case NiPixelFormat::FORMAT_DXT1:
        if ((kPrefs.m_ePixelLayout != 
            NiTexture::FormatPrefs::HIGH_COLOR_16) &&
            (kPrefs.m_ePixelLayout !=
            NiTexture::FormatPrefs::TRUE_COLOR_32))
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT1];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        // No DXT1 support - fall down to RGBA
        break;

    case NiPixelFormat::FORMAT_DXT3:
        if ((kPrefs.m_ePixelLayout != 
            NiTexture::FormatPrefs::HIGH_COLOR_16) &&
            (kPrefs.m_ePixelLayout !=
            NiTexture::FormatPrefs::TRUE_COLOR_32))
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT3];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        // No DXT3 support - fall down to RGBA
        break;

    case NiPixelFormat::FORMAT_DXT5:
        if ((kPrefs.m_ePixelLayout != 
            NiTexture::FormatPrefs::HIGH_COLOR_16) &&
            (kPrefs.m_ePixelLayout !=
            NiTexture::FormatPrefs::TRUE_COLOR_32))
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT5];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        // No DXT5 support - fall down to RGBA
        break;

    // Bump maps
    case NiPixelFormat::FORMAT_BUMP:
        pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMP88];
        if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
            *pkDestFmt))
        {
            return pkDestFmt;
        }
        pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA888];
        if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
            *pkDestFmt))
        {
            return pkDestFmt;
        }
        pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA556];
        if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
            *pkDestFmt))
        {
            return pkDestFmt;
        }
        return NULL;

    case NiPixelFormat::FORMAT_BUMPLUMA:
        pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA556];
        if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
            *pkDestFmt))
        {
            return pkDestFmt;
        }
        pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMPLUMA888];
        if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
            *pkDestFmt))
        {
            return pkDestFmt;
        }
        pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_BUMP88];
        if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
            *pkDestFmt))
        {
            return pkDestFmt;
        }
        return NULL;

    case NiPixelFormat::FORMAT_ONE_CHANNEL:
        if (kPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::SMOOTH)
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_A8];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        else
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_L8];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        // Fall down to floating point/RGBA
        break;

    case NiPixelFormat::FORMAT_TWO_CHANNEL:
    case NiPixelFormat::FORMAT_THREE_CHANNEL:
    case NiPixelFormat::FORMAT_FOUR_CHANNEL:
        // Fall down to floating point/RGBA
        break;

    default:
        return NULL;
    }

    // Check for floating point format
    NiPixelFormat::Component eComponent = NiPixelFormat::COMP_EMPTY;
    NiPixelFormat::Representation eRep = NiPixelFormat::REP_UNKNOWN;
    unsigned char ucBPC = 0;
    bool bSigned = false;

    if (kSrcFmt.GetComponent(0, eComponent, eRep, ucBPC, bSigned))
    {
        if (eRep == NiPixelFormat::REP_FLOAT ||
            eRep == NiPixelFormat::REP_HALF)
        {
            assert((eRep == NiPixelFormat::REP_FLOAT && ucBPC == 32) ||
                eRep == NiPixelFormat::REP_HALF && ucBPC == 16);
                        unsigned int uiNumComponents = kSrcFmt.GetNumComponents();

            if (ucBPC == 16)
            {
                // Fall back to increasing size, then increasing channels
                if (uiNumComponents < 2)
                {
                    pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_R16F];
                    if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                        *pkDestFmt))
                    {
                        return pkDestFmt;
                    }
                    pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_R32F];
                    if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                        *pkDestFmt))
                    {
                        return pkDestFmt;
                    }
                }
                if (uiNumComponents < 3)
                {
                    pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RG32F];
                    if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                        *pkDestFmt))
                    {
                        return pkDestFmt;
                    }
                    pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RG64F];
                    if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                        *pkDestFmt))
                    {
                        return pkDestFmt;
                    }
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA64F];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA128F];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }
            else if (ucBPC == 32)
            {
                // Fall back to increasing channels, then decreasing size
                if (uiNumComponents < 2)
                {
                    pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_R32F];
                    if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                        *pkDestFmt))
                    {
                        return pkDestFmt;
                    }
                }
                if (uiNumComponents < 3)
                {
                    pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RG64F];
                    if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                        *pkDestFmt))
                    {
                        return pkDestFmt;
                    }
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA128F];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
                if (uiNumComponents < 2)
                {
                    pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_R16F];
                    if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                        *pkDestFmt))
                    {
                        return pkDestFmt;
                    }
                }
                if (uiNumComponents < 3)
                {
                    pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RG32F];
                    if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                        *pkDestFmt))
                    {
                        return pkDestFmt;
                    }
                }
                pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA64F];
                if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                    *pkDestFmt))
                {
                    return pkDestFmt;
                }
            }
        }
    }

    // Default to RGBA case
    if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::COMPRESSED)
    {
        if (kPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::BINARY)
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT1];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT3];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT5];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        else
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT3];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT5];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_DXT1];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
    }

    bool bTrueColor = true;

    // Prefer true color formats for true color and high color
    // formats for high color, unless requested explicitly otherwise
    if ((bTrueColor && (kPrefs.m_ePixelLayout ==
        NiTexture::FormatPrefs::HIGH_COLOR_16)) ||
        (!bTrueColor && (kPrefs.m_ePixelLayout !=
        NiTexture::FormatPrefs::TRUE_COLOR_32)))
    {
        // Prefer 16 bit over 32 bit
        if (kPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::BINARY)
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        else
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
    }
    else
    {
        // Prefer 32 bit over 16 bit
        pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA8888];
        if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
            *pkDestFmt))
        {
            return pkDestFmt;
        }

        if (kPrefs.m_eAlphaFmt == NiTexture::FormatPrefs::BINARY)
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
        else
        {
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA4444];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
            pkDestFmt = ppkDestFmts[NiDX9Renderer::TEX_RGBA5551];
            if (pkDestFmt && pkConvert->CanConvertPixelData(kSrcFmt, 
                *pkDestFmt))
            {
                return pkDestFmt;
            }
        }
    }

    return NULL;
}


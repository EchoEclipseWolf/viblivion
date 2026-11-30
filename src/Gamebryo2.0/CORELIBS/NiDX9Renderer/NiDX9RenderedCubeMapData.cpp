// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9RenderedCubeMapData.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
__declspec(nothrow) inline NiDX9RenderedCubeMapData::~NiDX9RenderedCubeMapData()
{
    g_renderedCubeMapMemory -= m_uiMemorySize;
    UInt32 rounded = m_uiMemorySize & 0xFFFFF000;
    UInt32 waste = 0;
    if (rounded != m_uiMemorySize)
        waste = rounded - m_uiMemorySize + 0x1000;
    g_renderedCubeMapPageWaste -= waste;

    m_pkRenderer->RemoveRenderedCubeMapData((NiRenderedCubeMap*)m_pkTexture);
}

// FUNCTION PC1.2.1 0x00779420 XB1.2.1 ? PC1.2 0x008B9F60 PC1.1 0x006DE0B0 PC1.0 0x006DE0F0 XB1.0 ?.

extern void NiDX9Warning(const char* format, ...);
extern const char* NiDX9ErrorString(unsigned int result);

// Name src: EXE. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00779210 XB1.2.1 ? PC1.2 0x008B9D50 PC1.1 0x006DDE90 PC1.0 0x006DDED0 XB1.0 ?.
const NiPixelFormat* NiDX9RenderedCubeMapData::CreateSurf(
    NiRenderedCubeMap* texture)
{
    if (!texture)
        return NULL;

    m_uiWidth = m_uiHeight = texture->GetWidth();
    m_uiLevels = 1;

    const NiTexture::FormatPrefs kPrefs = texture->GetFormatPreferences();
    const NiPixelFormat* pkFmt = FindClosestPixelFormat(kPrefs,
        GetRenderer()->m_aapkTextureFormats[3]);

    D3DFORMAT eD3DFmt = (D3DFORMAT)pkFmt->GetRendererHint();
    if (texture->m_ucUnrecovered34)
        eD3DFmt = (D3DFORMAT)texture->m_uiUnrecovered38;

    LPDIRECT3DDEVICE9 pkD3DDevice9 = GetRenderer()->m_pkD3DDevice9;
    LPDIRECT3DCUBETEXTURE9 pkD3DCubeMap = NULL;

    HRESULT eD3DRet = pkD3DDevice9->CreateCubeTexture(m_uiWidth, 1,
        D3DUSAGE_RENDERTARGET, eD3DFmt, D3DPOOL_DEFAULT, &pkD3DCubeMap,
        NULL);
    if (FAILED(eD3DRet))
    {
       NiDX9Renderer::Warning("NiDX9RenderedCubeMapData::CreateSurf> "
           "Failed CreateImageSurface - %s", 
            NiDX9ErrorString((unsigned int)eD3DRet));
        m_pkD3DTexture = NULL;
        return NULL;
    }
    m_pkD3DTexture = pkD3DCubeMap;
    
    return pkFmt;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x007792E0 XB1.2.1 ? PC1.2 0x008B9E20 PC1.1 0x006DDF70 PC1.0 0x006DDFB0 XB1.0 ?.
NiDX9RenderedCubeMapData* NiDX9RenderedCubeMapData::Create(
    NiRenderedCubeMap* pkTexture, NiDX9Renderer* renderer)
{
    NiDX9RenderedCubeMapData* data =
        new NiDX9RenderedCubeMapData(pkTexture, renderer);
    data->m_uiMemorySize = 0;

    const NiPixelFormat* format = data->CreateSurf(pkTexture);
    if (!format)
    {
        if (data)
            delete data;
        return 0;
    }

    data->m_pkTexture->SetRendererData(
        reinterpret_cast<NiTexture::RendererData*>(data));

    NiDX9TextureBufferData* pkFirstBuffData = 0;
    for (UInt32 face = 0; face < 6; ++face)
    {
        data->GetD3DTexture();
        Ni2DBuffer* pkBuffer = pkTexture->m_aspFaceBuffers[face];
        LPDIRECT3DDEVICE9 device = renderer->m_pkD3DDevice9;
        NiDX9TextureBufferData* pkBuffData =
            NiDX9TextureBufferData::CreateCubeFace(
            (LPDIRECT3DCUBETEXTURE9)data->GetD3DTexture(), (D3DCUBEMAP_FACES)face,
            pkFirstBuffData, device, pkBuffer);
        if (!pkBuffData)
        {
            NiDX9Renderer::Warning("NiDX9RenderedCubeMapData::Create> "
                "NiDX9TextureBufferData::CreateCubeFace - %s", "");
            delete data;
            return NULL;
        }

        if (pkFirstBuffData == NULL)
            pkFirstBuffData = pkBuffData;
    }

    UInt32 size = data->GetHeight() * data->GetWidth();
    UInt32 total = (format->GetBitsPerPixel() >> 3) * size * 6;
    g_renderedCubeMapMemory += total;
    data->m_uiMemorySize += total;
    UInt32 rounded = total & 0xFFFFF000;
    UInt32 waste = 0;
    if (rounded != total)
        waste = rounded - total + 0x1000;
    g_renderedCubeMapPageWaste += waste;
    return data;
}

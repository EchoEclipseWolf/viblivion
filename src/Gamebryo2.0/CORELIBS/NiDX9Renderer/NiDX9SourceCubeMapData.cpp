// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9SourceCubeMapData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

extern void NiDX9Warning(const char* format, ...);
extern const char* NiDX9ErrorString(unsigned int result);

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007744D0 XB1.2.1 0x825D5718 PC1.2 0x008B56F0 PC1.1 0x006D92C0 PC1.0 0x006D9310 XB1.0 ?.
void NiDX9SourceCubeMapData::CopyDataToCubeMapFace(
    const NiPixelData& kPixels, UInt32 uiFace)
{
    const unsigned char* pucPixels = kPixels.GetPixels(0, uiFace);

    assert(m_pkD3DTexture);
    LPDIRECT3DCUBETEXTURE9 pkCubeMap = (LPDIRECT3DCUBETEXTURE9)m_pkD3DTexture;

    for (UInt32 i = 0; i < m_uiLevels; i++)
    {
        D3DSurfacePtr pkMipLevel;
        HRESULT eD3DRet = pkCubeMap->GetCubeMapSurface(
            (D3DCUBEMAP_FACES)uiFace, i, &pkMipLevel);

        if (FAILED(eD3DRet))
        {
            NiDX9Renderer::Error("NiDX9SourceCubeMapData::CopyDataToSurface>"
                " Failed GetSurfaceLevel (%d)- %s", i,
                NiDX9ErrorString((unsigned int)eD3DRet));
            return;
        }

        CopyDataToSurfaceLevel(kPixels, i, pkMipLevel, uiFace);

        D3D_POINTER_RELEASE(pkMipLevel);
    }
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NiPixelDataPtr -> NiPointer<NiPixelData>).
// FUNCTION PC1.2.1 0x007748F0 XB1.2.1 0x825D5DB0 PC1.2 0x008B5B10 PC1.1 0x006D96E0 PC1.0 0x006D9730 XB1.0 ?.
void NiDX9SourceCubeMapData::Update()
{
    // Textures using pixel replacement data needs not be updated
    if (m_bReplacementData)
        return;

    NiSourceCubeMap* pkTex = (NiSourceCubeMap*)m_pkTexture;

    bool bPaletteExpand = false;
    
    NiPixelData* pkSrcPixels = pkTex->GetSourcePixelData();
    if (pkSrcPixels)
    {
        if (UpdatePalette(pkSrcPixels->GetPalette()))
            bPaletteExpand = true;
    }
    
    if (pkSrcPixels)
    {
        // The most common reason for this case below is a change to the
        // pixels in the pixel data object.  We may also have to enter this
        // case when a palette changes and the destination format has no
        // palette (in which case the palette must be re-expanded into the
        // RGB(A) texture data, and expensive operation)
        if ((pkSrcPixels->GetRevisionID() != m_uiSourceRevID) 
            || bPaletteExpand)
        {
            // Convert data format
            NiPixelData* pkFormatted = 
                NiImageConverter::GetImageConverter()->ConvertPixelData(
                *pkSrcPixels, m_kPixelFormat, pkSrcPixels, m_bMipmap);

            assert(pkFormatted);

            m_uiSourceRevID = pkSrcPixels->GetRevisionID();

            // Copy to cube face
            if (m_pkD3DTexture)
            {
                for (unsigned int ui = 0; ui < pkFormatted->GetNumFaces(); 
                    ui++)
                {
                    CopyDataToCubeMapFace(*pkFormatted, 
                        (NiSourceCubeMap::FaceID)ui);
                }
            }

            // Some of the objects used locally may have zero refcounts.  
            // We have avoided using smart pointers in the function for speed.
            // Here, at the end of the function, we assign them to smart 
            // pointers to force destruction as needed
            NiPointer<NiPixelData> spDestructor = pkFormatted;
        }
    }

}

// FUNCTION PC1.2.1 0x007743D0 XB1.2.1 0x825D5580 PC1.2 0x008B55F0 PC1.1 0x006D91B0 PC1.0 0x006D9200 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x00774420 XB1.2.1 0x825D5620 PC1.2 0x008B5640 PC1.1 0x006D9200 PC1.0 0x006D9250 XB1.0 ?.
bool NiDX9SourceCubeMapData::CreateCubeMap()
{
    UInt32 format = m_kPixelFormat.GetRendererHint();
    LPDIRECT3DCUBETEXTURE9 cubeTexture;
    m_uiMemorySize = 0;
    LPDIRECT3DDEVICE9 pkD3DDevice9 = m_pkRenderer->m_pkD3DDevice9;
    cubeTexture = 0;
    HRESULT eD3DRet = pkD3DDevice9->CreateCubeTexture(m_uiWidth, m_uiLevels, 0,
        (D3DFORMAT)format, D3DPOOL_MANAGED, &cubeTexture, NULL);
    if (FAILED(eD3DRet))
    {
        NiDX9Renderer::Warning("NiDX9SourceCubeMapData::CreateCubeMap> "
           "Failed CreateCubeTexture - %s\n", 
            NiDX9ErrorString((unsigned int)eD3DRet));
        return false;
    }
    m_pkD3DTexture = cubeTexture;
    UInt32 size = (m_kPixelFormat.GetBitsPerPixel() >> 3) * m_uiLevels
        * m_uiWidth * m_uiWidth * 6;
    g_sourceCubeMapMemory += size;
    UInt32 rounded = size & 0xFFFFF000;
    m_uiMemorySize = size;
    UInt32 waste = 0;
    if (rounded != size)
        waste = rounded - size + 0x1000;
    g_sourceCubeMapPageWaste += waste;
    return true;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00774550 XB1.2.1 0x825D0E48 PC1.2 0x008B5770 PC1.1 0x006D9330 PC1.0 0x006D9380 XB1.0 ?.
__declspec(nothrow) NiDX9TextureData* NiDX9SourceCubeMapData_Create(NiTexture* texture,
    NiDX9Renderer* renderer)
{
    NiPixelFormat** formats = renderer->m_aapkTextureFormats[2];
    UInt32 index = 0;
    while (index < 22 && formats[index] == 0)
        index++;
    if (index == 22)
    {
        NiDX9Warning("NiDX9SourceCubeMapData::Create> "
            "No Cube Map texture formats supported\n");
        return 0;
    }

    void* memory = FormHeap_Allocate(sizeof(NiDX9SourceCubeMapData));
    NiDX9SourceCubeMapData* data = memory ?
        new (memory) NiDX9SourceCubeMapData(texture, renderer) : 0;
    NiPixelData* source = static_cast<NiSourceTexture*>(texture)->m_spSrcPixelData;
    if (source)
        source->IncRefCount();
    const NiPixelFormat& sourceFormat = source->GetPixelFormat();
    bool replaced = false;

    if (!source)
    {
        const char* filename = static_cast<NiSourceTexture*>(texture)->m_pcPlatformFilename;
        if (filename)
        {
            NiPixelData* read = NiImageConverter::GetImageConverter()->ReadImageFile(filename, 0);
            if (read)
            {
                source = read;
                source->IncRefCount();
            }
        }
        else
        {
            NiPixelData* missing = NiTexture::RendererData::GetReplacementData(texture,
                NiTexture::RendererData::CUBEMAPFILENOTFOUND, true);
            if (missing)
            {
                source = missing;
                source->IncRefCount();
            }
            replaced = true;
        }
    }

    UInt32 width = source->GetWidth();
    if (width != source->GetHeight() || !NiDX9TextureData::IsPowerOf2(width))
    {
        if (!replaced)
        {
            NiPixelData* replacement = NiTexture::RendererData::GetReplacementData(
                texture, NiTexture::RendererData::CUBEMAPBADDIMENSIONS, true);
            if (source != replacement)
            {
                source->DecRefCount();
                source = replacement;
                if (source)
                    source->IncRefCount();
            }
        }
        replaced = true;
    }

    const NiTexture::FormatPrefs& prefs = texture->GetFormatPreferences();
    const NiPixelFormat* destFormat = 0;
    if (replaced || !(destFormat = data->FindMatchingPixelFormat(sourceFormat,
        prefs, renderer->m_aapkTextureFormats[2])) || sourceFormat.GetPalettized())
    {
        replaced = true;
        NiPixelData* replacement = NiTexture::RendererData::GetReplacementData(
            texture, NiTexture::RendererData::CUBEMAPFAILEDCONVERT, true);
        if (source != replacement)
        {
            if (source)
                source->DecRefCount();
            source = replacement;
            if (source)
                source->IncRefCount();
        }
        destFormat = renderer->m_aapkTextureFormats[0][
            renderer->m_eReplacementDataFormat];
    }

    if ((!replaced && prefs.m_eMipMapped == NiTexture::FormatPrefs::YES) ||
        (prefs.m_eMipMapped == NiTexture::FormatPrefs::MIP_DEFAULT &&
        NiTexture::GetMipmapByDefault() && renderer->m_bMipmapCubeMaps))
        data->m_bMipmap = true;
    else
        data->m_bMipmap = false;

    data->m_kPixelFormat = *destFormat;
    data->m_uiWidth = data->m_uiHeight = source->GetWidth();
    NiPixelData* formatted = 0;
    if (replaced)
    {
        formatted = source;
        formatted->IncRefCount();
    }
    else
    {
        NiPixelData* converted = NiImageConverter::GetImageConverter()->ConvertPixelData(*source, *destFormat,
            source, data->m_bMipmap);
        if (converted)
        {
            formatted = converted;
            formatted->IncRefCount();
        }
        else
        {
            NiPixelData* missing = NiTexture::RendererData::GetReplacementData(texture,
                NiTexture::RendererData::CUBEMAPFAILEDCONVERT, true);
            if (missing)
            {
                formatted = missing;
                formatted->IncRefCount();
            }
            replaced = true;
        }
        data->m_uiFormattedSize = formatted->GetTotalSizeInBytes();
    }
    if (replaced)
    {
        data->m_uiWidth = data->m_uiHeight = formatted->GetWidth();
        data->m_uiFormattedSize = formatted->GetTotalSizeInBytes();
        data->m_bReplacementData = true;
    }
    data->m_uiLevels = renderer->m_bMipmapCubeMaps ?
        formatted->GetNumMipmapLevels() : 1;
    data->m_uiSourceRevID = formatted->GetRevisionID();

    if (data->CreateCubeMap() && data->m_uiTexture)
    {
        for (UInt32 face = 0; face < 6; face++)
            data->CopyDataToCubeMapFace(*formatted, face);
        data->UpdatePalette(formatted->GetPalette());
        data->m_pkTexture->SetRendererData(data);
        formatted->DecRefCount();
        source->DecRefCount();
        return data;
    }
    delete data;
    formatted->DecRefCount();
    source->DecRefCount();
    return 0;
}

// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX92DBufferData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
// Explicit specialization defined below (declared before first use).
template <>
NiDX9AdditionalDepthStencilBufferData* NiTPointerListBase<NiTPointerAllocator<UInt32>, NiDX9AdditionalDepthStencilBufferData*>::Remove(
    NiDX9AdditionalDepthStencilBufferData* const& element);

// GLOBAL PC1.2.1 0x00B42154 XB1.2.1 ? PC1.2 0x00BA3554 PC1.1 0x00B007B0 PC1.0 0x00AE6AF8 XB1.0 ?. Name src: Gamebryo 2.3.0.1
extern rhi::Instance* g_pkD3D9;

// INIT PC1.2.1 0x00A10A10 XB1.2.1 ? PC1.2 0x00A05690 PC1.1 0x009D9640 PC1.0 0x009C7FF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42654 XB1.2.1 ? PC1.2 0x00BA39D4 PC1.1 0x00B00C3C PC1.0 0x00AE6FBC XB1.0 ?. Name src: Gamebryo 2.3.0.1
const NiRTTI NiDX92DBufferData::ms_RTTI("NiDX92DBufferData", 0);
// INIT PC1.2.1 0x00A10A50 XB1.2.1 ? PC1.2 0x00A056D0 PC1.1 0x009D9680 PC1.0 0x009C8030 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4263C XB1.2.1 ? PC1.2 0x00BA39BC PC1.1 0x00B00C24 PC1.0 0x00AE6FA4 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiImplementRTTI(NiDX9DepthStencilBufferData, NiDX92DBufferData);
// INIT PC1.2.1 0x00A10A70 XB1.2.1 ? PC1.2 0x00A056F0 PC1.1 0x009D96A0 PC1.0 0x009C8050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4262C XB1.2.1 ? PC1.2 0x00BA39AC PC1.1 0x00B00C34 PC1.0 0x00AE6FB4 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiImplementRTTI(NiDX9ImplicitDepthStencilBufferData, NiDX9DepthStencilBufferData);
// INIT PC1.2.1 0x00A10A90 XB1.2.1 ? PC1.2 0x00A05710 PC1.1 0x009D96C0 PC1.0 0x009C8070 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42624 XB1.2.1 ? PC1.2 0x00BA39A4 PC1.1 0x00B00D00 PC1.0 0x00AE7080 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiImplementRTTI(NiDX9AdditionalDepthStencilBufferData, NiDX9DepthStencilBufferData);
// INIT PC1.2.1 0x00A10A30 XB1.2.1 ? PC1.2 0x00A056B0 PC1.1 0x009D9660 PC1.0 0x009C8010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4264C XB1.2.1 ? PC1.2 0x00BA39CC PC1.1 0x00B00D08 PC1.0 0x00AE7088 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiImplementRTTI(NiDX9TextureBufferData, NiDX92DBufferData);
// INIT PC1.2.1 0x00A10AE0 XB1.2.1 ? PC1.2 0x00A05760 PC1.1 0x009D9710 PC1.0 0x009C80C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4265C XB1.2.1 0x82A8463C PC1.2 0x00BA39DC PC1.1 0x00B00D18 PC1.0 0x00AE7098 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiImplementRTTI(NiDX9OnscreenBufferData, NiDX92DBufferData);
// INIT PC1.2.1 0x00A10B00 XB1.2.1 ? PC1.2 0x00A05780 PC1.1 0x009D9730 PC1.0 0x009C80E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42634 XB1.2.1 ? PC1.2 0x00BA39B4 PC1.1 0x00B00D10 PC1.0 0x00AE7090 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiImplementRTTI(NiDX9ImplicitBufferData, NiDX9OnscreenBufferData);
// INIT PC1.2.1 0x00A10B20 XB1.2.1 ? PC1.2 0x00A057A0 PC1.1 0x009D9750 PC1.0 0x009C8100 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4261C XB1.2.1 ? PC1.2 0x00BA399C PC1.1 0x00B00C2C PC1.0 0x00AE6FAC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiDX9SwapChainBufferData, NiDX9OnscreenBufferData);
// INIT PC1.2.1 0x00A10B40 XB1.2.1 ? PC1.2 0x00A057C0 PC1.1 0x009D9770 PC1.0 0x009C8120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42644 XB1.2.1 ? PC1.2 0x00BA39C4 PC1.1 0x00B00C1C PC1.0 0x00AE6F9C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiDX9SwapChainDepthStencilBufferData, NiDX9DepthStencilBufferData);

#define NIASSERT(x) ((void)0)

rhi::Surface* NiDX92DBufferData::ms_apkCurrentBuffer[4] =
{
    NULL, NULL, NULL, NULL
};
unsigned int NiDX92DBufferData::ms_uiNumBuffers = 0;
bool NiDX92DBufferData::ms_bIndependentBitDepths = false;

// INIT PC1.2.1 0x00A10AB0 XB1.2.1 ? PC1.2 0x00A05730 PC1.1 0x009D96E0 PC1.0 0x009C8090 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42680 XB1.2.1 ? PC1.2 0x00BA3A00 PC1.1 0x00B00C80 PC1.0 0x00AE7000 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiCriticalSection NiDX9AdditionalDepthStencilBufferData::ms_kAddDSListCriticalSection;
BOOL NiDX9AdditionalDepthStencilBufferData::ms_bDiscard = TRUE;
// INIT PC1.2.1 0x00A10AD0 XB1.2.1 ? PC1.2 0x00A05750 PC1.1 0x009D9700 PC1.0 0x009C80B0 XB1.0 ?.
// DEST PC1.2.1 0x00A26DF0 XB1.2.1 ? PC1.2 0x00A27160 PC1.1 0x009FA4E0 PC1.0 0x009E8E70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B294F0 XB1.2.1 ? PC1.2 0x00B29AD8 PC1.1 0x00AE43B0 PC1.0 0x00ACEDA0 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiTPointerList<NiDX9AdditionalDepthStencilBufferData*>
    NiDX9AdditionalDepthStencilBufferData::ms_kAddDepthStencil;

namespace
{

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> __declspec(nothrow) inline void ReleaseCOM(T*& object)
{
    if (!object)
        return;
    D3D_POINTER_RELEASE(object);
    object = 0;
}
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x00780D10 XB1.2.1 0x825C8C90 PC1.2 F0x00810390 PC1.1 F0x00669FC0 PC1.0 0x0049EA40 XB1.0 ?.
const NiPixelFormat* NiDX92DBufferData::GetPixelFormat() const
{
    return m_pkPixelFormat;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076D3B0 XB1.2.1 ? PC1.2 0x008A60A0 PC1.1 0x006D1FE0 PC1.0 0x006D1FE0 XB1.0 ?.
UInt32 NiDX92DBufferData::GetWidth() const
{
    return m_pkBuffer->GetWidth();
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076D3C0 XB1.2.1 ? PC1.2 0x008A60B0 PC1.1 0x006D1FF0 PC1.0 0x006D1FF0 XB1.0 ?.
UInt32 NiDX92DBufferData::GetHeight() const
{
    return m_pkBuffer->GetHeight();
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D470 XB1.2.1 ? PC1.2 0x008A6160 PC1.1 0x006D20B0 PC1.0 0x006D20A0 XB1.0 ?.
bool NiDX92DBufferData::Shutdown()
{
    ReleaseReferences();
    return true;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D3D0 XB1.2.1 ? PC1.2 0x008A60C0 PC1.1 0x006D2000 PC1.0 0x006D2000 XB1.0 ?.
bool NiDX92DBufferData::SetRenderTarget(rhi::Device* pkD3DDevice9,
    unsigned int uiTarget)
{
    // True validation should occur in the 
    // NiRenderer::ValidateRenderTargetGroup method.
    if (IsValid())
    {
        HRESULT eResult = S_OK;

        if (uiTarget > ms_uiNumBuffers)
            return false;

        // Set render target
        if (m_pkSurface != ms_apkCurrentBuffer[uiTarget])
        {
            // Go ahead and set the render target
            eResult = pkD3DDevice9->SetRenderTarget(uiTarget, 
                m_pkSurface);
            if (FAILED(eResult))
                return false;
            ms_apkCurrentBuffer[uiTarget] = m_pkSurface;
        }

        return true;
    }
    else
    {
        return false;
    }
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D7F0 XB1.2.1 ? PC1.2 0x008A64E0 PC1.1 0x006D2400 PC1.0 0x006D23F0 XB1.0 ?.
void NiDX92DBufferData::ReleaseReferences()
{
    ReleaseRTReferences();
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D530 XB1.2.1 ? PC1.2 0x008A6220 PC1.1 0x006D2170 PC1.0 0x006D2160 XB1.0 ?.
bool NiDX9ImplicitDepthStencilBufferData::Recreate(
    rhi::Device* pkD3DDevice9)
{
    if (IsValid())
        Shutdown();

    HRESULT eD3dRet = pkD3DDevice9->GetDepthStencilSurface(
        &m_pkSurface);

    if (FAILED(eD3dRet))
        return false;
    
    //  Get the surface desc...
    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = m_pkSurface->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::ReleaseResource(m_pkSurface);
        m_pkSurface = NULL;

        return false;
    }

    // Compute the NiRenderer representation of the D3D pixel format.
    m_pkPixelFormat = NiDX9PixelFormat::CreateFromD3DFormat(kSurfDesc.Format);

    m_pkBuffer->ResetDimensions(kSurfDesc.Width, kSurfDesc.Height);

    return true;
}

rhi::Surface* NiDX92DBufferData::ms_pkCurrentDepthStencil = NULL;

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x0076E0B0 XB1.2.1 ? PC1.2 0x008A6DA0 PC1.1 0x006D2CD0 PC1.0 0x006D2D80 XB1.0 ?.
NiDX9ImplicitDepthStencilBufferData*
NiDX9ImplicitDepthStencilBufferData::Create(rhi::Device* pkD3DDevice9,
    NiDepthStencilBuffer*& pkBuffer)
{
    NiDX9ImplicitDepthStencilBufferData* pkThis = new 
        NiDX9ImplicitDepthStencilBufferData();

    HRESULT eD3dRet = pkD3DDevice9->GetDepthStencilSurface(
        &(pkThis->m_pkSurface));

    if (FAILED(eD3dRet))
    {
        delete pkThis;
        return NULL;
    }

    //  Get the surface desc...
    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkSurface->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;
        return NULL;
    }

    // Compute the NiRenderer representation of the D3D pixel format.
    pkThis->m_pkPixelFormat =
        NiDX9PixelFormat::CreateFromD3DFormat(kSurfDesc.Format);

    if (pkBuffer == NULL)
    {
        // Create the buffer if it did not exist prior to this. Note
        // that it is assumed that the app will refcount this
        // buffer after this has been created otherwise it will leak.
        pkBuffer = NiDepthStencilBuffer::Create(kSurfDesc.Width,
            kSurfDesc.Height, pkThis);
    }
    else
    {
        pkBuffer->SetRendererData(pkThis);
    }
    pkThis->m_pkBuffer = pkBuffer;

    // The implicit depth buffer is the default depth/stencil surface.
    ms_pkCurrentDepthStencil = pkThis->m_pkSurface;

    return pkThis;
}

extern void NiDX9Warning(const char* format, ...);
extern const char* NiDX9ErrorString(unsigned int result);

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076D8C0 XB1.2.1 ? PC1.2 0x008A65B0 PC1.1 0x006D24C0 PC1.0 0x006D24B0 XB1.0 ?.
NiDX9TextureBufferData* NiDX9TextureBufferData::Create(rhi::Texture* pkD3DTexture, Ni2DBuffer*& pkBuffer)
{
    NiDX9TextureBufferData* pkThis = new NiDX9TextureBufferData;

    // We need our own refcount reference to the rendered texture
    // to safely manage the surface pointer.
    assert(pkD3DTexture);
    pkThis->m_pkRenderTexture = pkD3DTexture;
    D3D_POINTER_REFERENCE(pkThis->m_pkRenderTexture);

    // Our surface is actually the first miplevel of the rendered texture.
    HRESULT eD3dRet = pkD3DTexture->GetSurfaceLevel(0,
        &pkThis->m_pkSurface);
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9TextureBufferData::Create> FAILED"
            "- GetSurfaceLevel - %s", 
            NiDX9ErrorString((unsigned int)eD3dRet));

        delete pkThis;

        return NULL;
    }

    // The description is required so that we can determine the size
    // and pixel format.
    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkSurface->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    // Compute the NiRenderer representation of the D3D pixel format.
    D3DFORMAT eRenderFormat = kSurfDesc.Format;
    pkThis->m_pkPixelFormat =
        NiDX9PixelFormat::CreateFromD3DFormat(kSurfDesc.Format);

    if (pkBuffer == NULL)
    {
        // Create the buffer if it did not exist prior to this. Note
        // that it is assumed that the app will refcount this
        // buffer after this has been created otherwise it will leak.
        pkBuffer = Ni2DBuffer::Create(kSurfDesc.Width, kSurfDesc.Height,
            pkThis);
    }
    else
    {
        pkBuffer->SetRendererData(pkThis);
    }

    pkThis->m_pkBuffer = pkBuffer;
    return pkThis;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076D9B0 XB1.2.1 ? PC1.2 0x008A66A0 PC1.1 0x006D25B0 PC1.0 0x006D25A0 XB1.0 ?.
NiDX9TextureBufferData* NiDX9TextureBufferData::CreateCubeFace(rhi::CubeTexture* pkD3DCubeTexture, D3DCUBEMAP_FACES eFace, NiDX9TextureBufferData* pkExistingFace, rhi::Device* pkD3DDevice9, Ni2DBuffer*& pkBuffer)
{
    NiDX9TextureBufferData* pkThis = new NiDX9TextureBufferData;

    // We need our own refcount reference to the rendered texture
    // to safely manage the surface pointer.
    assert(pkD3DCubeTexture);
    pkThis->m_pkRenderTexture = pkD3DCubeTexture;
    D3D_POINTER_REFERENCE(pkThis->m_pkRenderTexture);

    // Our surface is actually the first miplevel of the rendered cubemap.
    HRESULT eD3dRet = ((rhi::CubeTexture*)(pkThis->m_pkRenderTexture))
        ->GetCubeMapSurface((D3DCUBEMAP_FACES)eFace, 0,
        &pkThis->m_pkSurface);
    
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9TextureBufferData::Create> FAILED"
            "- GetSurfaceLevel - %s", 
            NiDX9ErrorString((unsigned int)eD3dRet));
        pkThis->m_pkSurface = 0;

        delete pkThis;

        return NULL;
    }

    // The description is required so that we can determine the size 

    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkSurface->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;

        return NULL;
    }

    pkThis->m_pkPixelFormat =
        NiDX9PixelFormat::CreateFromD3DFormat(kSurfDesc.Format);

    if (pkBuffer == NULL)
    {
        // Create the buffer if it did not exist prior to this. Note
        // that it is assumed that the app will refcount this
        // buffer after this has been created otherwise it will leak.
        pkBuffer = Ni2DBuffer::Create(kSurfDesc.Width, kSurfDesc.Height,
            pkThis);
    }
    else
    {
        pkBuffer->SetRendererData(pkThis);
    }

    pkThis->m_pkBuffer = pkBuffer;
    return pkThis;
}

// FUNCTION PC1.2.1 0x0076D820 XB1.2.1 ? PC1.2 0x008A6510 PC1.1 0x006D2430 PC1.0 0x006D2420 XB1.0 ?.
__declspec(nothrow) NiDX9TextureBufferData::~NiDX9TextureBufferData()
{
    if (m_pkRenderTexture)
    {
        NiD3DRenderer::ReleaseResource(m_pkRenderTexture);
        m_pkRenderTexture = 0;
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076DAB0 XB1.2.1 ? PC1.2 0x008A67A0 PC1.1 0x006D26A0 PC1.0 0x006D2690 XB1.0 ?.
void NiDX9TextureBufferData::ReleaseReferences()
{
    if (m_pkSurface)
    {
        NiD3DRenderer::ReleaseResource(m_pkSurface);
        m_pkSurface = 0;
    }
    operator delete(m_pkPixelFormat);
    m_pkPixelFormat = 0;
    if (m_pkRenderTexture)
    {
        NiD3DRenderer::ReleaseResource(m_pkRenderTexture);
        m_pkRenderTexture = 0;
    }
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076DD40 XB1.2.1 ? PC1.2 0x008A6A30 PC1.1 0x006D2980 PC1.0 0x006D2A30 XB1.0 ?.
NiDX9AdditionalDepthStencilBufferData::
    NiDX9AdditionalDepthStencilBufferData() : m_eCreateFormat(D3DFMT_UNKNOWN)
{
    ms_kAddDSListCriticalSection.Lock();
    ms_kAddDepthStencil.AddHead(this);
    ms_kAddDSListCriticalSection.Unlock();
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076E1A0 XB1.2.1 ? PC1.2 0x008A6E90 PC1.1 0x006D2DB0 PC1.0 0x006D2E60 XB1.0 ?.
NiDX9AdditionalDepthStencilBufferData::
    ~NiDX9AdditionalDepthStencilBufferData()
{
    ms_kAddDSListCriticalSection.Lock();
    ms_kAddDepthStencil.Remove(this);
    ms_kAddDSListCriticalSection.Unlock();
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0076DE00 XB1.2.1 0x825C93D0 PC1.2 0x008A6AF0 PC1.1 0x006D2A40 PC1.0 0x006D2AF0 XB1.0 ?.
NiDX9AdditionalDepthStencilBufferData*
NiDX9AdditionalDepthStencilBufferData::Create(rhi::Device* pkD3DDevice9,
    NiDepthStencilBuffer*& pkBuffer, const NiPixelFormat* pkFormat)
{
    if (pkFormat == NULL)
        return NULL;

    D3DFORMAT eFormat = (D3DFORMAT)NiDX9PixelFormat::DetermineD3DFormat(*pkFormat);
    if (eFormat == D3DFMT_UNKNOWN)
        return NULL;

    NiDX9Renderer* pkRenderer = (NiDX9Renderer*)NiDX9Renderer::GetRenderer();
    const NiRenderTargetGroup* pkRTG =
        pkRenderer->GetDefaultRenderTargetGroup();
    rhi::Instance* pkD3D9 = g_pkD3D9;
    D3DFORMAT eAdapterFormat = (D3DFORMAT)pkRTG->GetPixelFormat(0)->GetRendererHint();
    D3DDEVTYPE eDevType = (D3DDEVTYPE)pkRenderer->m_uiDevType;
    UInt32 uiAdapter = pkRenderer->m_uiAdapter;
    HRESULT eD3DRet = pkD3D9->CheckDeviceFormat(
        uiAdapter, eDevType,
        eAdapterFormat,
        D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, eFormat);
    if (FAILED(eD3DRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9AdditionalDepthStencilBufferData::Create> FAILED %s",
            NiDX9ErrorString(eD3DRet));
        return NULL;
    }

    NiDX9AdditionalDepthStencilBufferData* pkThis =
        new NiDX9AdditionalDepthStencilBufferData();

    pkThis->m_bDiscard = ms_bDiscard;

    eD3DRet = pkD3DDevice9->CreateDepthStencilSurface(
        pkBuffer->GetWidth(), pkBuffer->GetHeight(),
        eFormat, D3DMULTISAMPLE_NONE, 0, pkThis->m_bDiscard,
        &pkThis->m_pkSurface, NULL);
    if (FAILED(eD3DRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9AdditionalDepthStencilBufferData::Create> FAILED %s",
            NiDX9ErrorString(eD3DRet));
        delete pkThis;
        return NULL;
    }

    D3DSURFACE_DESC kSurfDesc;
    eD3DRet = pkThis->m_pkSurface->GetDesc(&kSurfDesc);
    if (FAILED(eD3DRet))
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_pkPixelFormat =
        NiDX9PixelFormat::CreateFromD3DFormat(kSurfDesc.Format);
    pkThis->m_eCreateFormat = eFormat;

    pkBuffer->SetRendererData(pkThis);
    pkThis->m_pkBuffer = pkBuffer;

    return pkThis;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076D5C0 XB1.2.1 ? PC1.2 0x008A62B0 PC1.1 0x006D21F0 PC1.0 0x006D21E0 XB1.0 ?.
bool NiDX9AdditionalDepthStencilBufferData::Recreate(rhi::Device* pkD3DDevice9)
{
    if (IsValid())
        Shutdown();

    if (m_eCreateFormat == D3DFMT_UNKNOWN)
        return false;

    // Determine if the D3D format is compatible with the device.
    NiDX9Renderer* pkRenderer = (NiDX9Renderer*)NiDX9Renderer::GetRenderer();
    const NiRenderTargetGroup* pkRTG =
        pkRenderer->GetDefaultRenderTargetGroup();
    rhi::Instance* pkD3D9 = g_pkD3D9;
    D3DFORMAT eAdapterFormat = (D3DFORMAT)pkRTG->GetPixelFormat(0)->GetRendererHint();
    D3DDEVTYPE eDevType = (D3DDEVTYPE)pkRenderer->m_uiDevType;
    UInt32 uiAdapter = pkRenderer->m_uiAdapter;
    HRESULT eD3DRet = pkD3D9->CheckDeviceFormat(
        uiAdapter, eDevType,
        eAdapterFormat,
        D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, m_eCreateFormat);

    // The format is not compatible, the renderer data failed to create.
    if (FAILED(eD3DRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9AdditionalDepthStencilBufferData::Recreate> FAILED %s",
            NiDX9ErrorString((unsigned int)eD3DRet));
        return false;
    }

    // Create the depth/stencil buffer.
    eD3DRet = pkD3DDevice9->CreateDepthStencilSurface(
        m_pkBuffer->GetWidth(), m_pkBuffer->GetHeight(),
        m_eCreateFormat, D3DMULTISAMPLE_NONE, 0, m_bDiscard,
        &m_pkSurface, NULL);

    if (FAILED(eD3DRet))
    {
        NiDX9Renderer::Warning(
            "NiDX9AdditionalDepthStencilBufferData::Recreate> FAILED %s",
            NiDX9ErrorString((unsigned int)eD3DRet));
        return false;
    }

    //  Get the surface desc...
    D3DSURFACE_DESC kSurfDesc;
    HRESULT eD3dRet = m_pkSurface->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::ReleaseResource(m_pkSurface);
        m_pkSurface = NULL;
        return false;
    }

    // Compute the NiRenderer representation of the D3D pixel format.
    m_pkPixelFormat =
        NiDX9PixelFormat::CreateFromD3DFormat(kSurfDesc.Format);

    return true;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiDX9ImplicitBufferData::NiDX9ImplicitBufferData()
{
    m_pkD3DDevice9 = NULL;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076DF70 XB1.2.1 ? PC1.2 0x008A6C60 PC1.1 0x006D2BA0 PC1.0 0x006D2C50 XB1.0 ?.
NiDX9ImplicitBufferData* NiDX9ImplicitBufferData::Create(rhi::Device* pkD3DDevice9, const D3DPRESENT_PARAMETERS& kD3DPresentParams, Ni2DBuffer*& pkBuffer)
{
    NiDX9ImplicitBufferData* pkThis = new NiDX9ImplicitBufferData;

    NiMemcpy(&pkThis->m_kD3DPresentParams, 
        sizeof(pkThis->m_kD3DPresentParams),&kD3DPresentParams,
        sizeof(kD3DPresentParams));

    pkThis->m_pkD3DDevice9 = pkD3DDevice9;
    D3D_POINTER_REFERENCE(pkThis->m_pkD3DDevice9);

    HRESULT eD3dRet = pkD3DDevice9->GetRenderTarget(0,
        &(pkThis->m_pkSurface));

    if (FAILED(eD3dRet))
    {

        delete pkThis;
        return NULL;
    }

    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = pkThis->m_pkSurface->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_pkPixelFormat =
        NiDX9PixelFormat::CreateFromD3DFormat(kSurfDesc.Format);

    NiDX9Renderer::Message(
        "NiDX9Renderer::Create> Using %s backbuffer format\n",
        NiDX9SystemDesc::GetD3D9FormatString(kSurfDesc.Format));

    if (ms_uiNumBuffers == 0)
    {
        assert(NiDX9Renderer::IsKindOf(&NiDX9Renderer::ms_RTTI, NiRenderer::GetRenderer()));
        NiDX9Renderer* pkRenderer = (NiDX9Renderer*)NiRenderer::GetRenderer();

        ms_uiNumBuffers = pkRenderer->GetMaxBuffersPerRenderTargetGroup();
        ms_bIndependentBitDepths =
            pkRenderer->GetIndependentBufferBitDepths();
    }

    // It is not an error if the target has no depth/stencil
//    if (FAILED(eD3dRet))
//    {
//
//    }

    if (pkBuffer == NULL)
    {
        // Create the buffer if it did not exist prior to this. Note
        // that it is assumed that the app will refcount this
        // buffer after this has been created otherwise it will leak.
        pkBuffer = Ni2DBuffer::Create(kSurfDesc.Width, kSurfDesc.Height,
            pkThis);
    }
    else
    {
        pkBuffer->SetRendererData(pkThis);
    }
    pkThis->m_pkBuffer = pkBuffer;

    return pkThis;
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076DBD0 XB1.2.1 ? PC1.2 0x008A68C0 PC1.1 0x006D2810 PC1.0 0x006D2800 XB1.0 ?.
__declspec(nothrow) NiDX9ImplicitBufferData::~NiDX9ImplicitBufferData()
{
    ReleaseIRTReferences();
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D6D0 XB1.2.1 ? PC1.2 0x008A63C0 PC1.1 0x006D22F0 PC1.0 0x006D22E0 XB1.0 ?.
bool NiDX9ImplicitBufferData::DisplayFrame()
{
    HRESULT eResult = m_pkD3DDevice9->Present(NULL, NULL, NULL, NULL);
    return SUCCEEDED(eResult);
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D480 XB1.2.1 ? PC1.2 0x008A6170 PC1.1 0x006D20C0 PC1.0 0x006D20B0 XB1.0 ?.
bool NiDX9DepthStencilBufferData::SetDepthTarget(
    rhi::Device* pkD3DDevice9)
{
    if (!IsValid())
        return false;

    // Set depth stencil if first render target
    if (m_pkSurface != ms_pkCurrentDepthStencil)
    {
        HRESULT eResult = pkD3DDevice9->SetDepthStencilSurface(m_pkSurface);
        if (FAILED(eResult))
        {
            // Restore render target or no?
            return false;
        }
        ms_pkCurrentDepthStencil = m_pkSurface;
    }
    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D6F0 XB1.2.1 0x825D85D8 PC1.2 0x008A63E0 PC1.1 0x006D2310 PC1.0 0x006D2300 XB1.0 ?.
bool NiDX9ImplicitBufferData::Recreate(rhi::Device* pkD3DDevice9)
{
    if (IsValid())
        Shutdown();

    ms_apkCurrentBuffer[0] = NULL;
    ms_pkCurrentDepthStencil = NULL;

    // If we have an invalid object with a valid device
    if (m_pkD3DDevice9)
    {
        NiDX9Renderer::ReleaseDevice(m_pkD3DDevice9);
        m_pkD3DDevice9 = NULL;
    }

    m_pkD3DDevice9 = pkD3DDevice9;
    D3D_POINTER_REFERENCE(m_pkD3DDevice9);

    //  Grab the render target and depth-stencil target
    HRESULT eD3dRet = m_pkD3DDevice9->GetRenderTarget(0, &(m_pkSurface));
    if (FAILED(eD3dRet))
    {
        return false;
    }

    //  Get the surface desc...
    D3DSURFACE_DESC kSurfDesc;
    eD3dRet = m_pkSurface->GetDesc(&kSurfDesc);
    if (FAILED(eD3dRet))
    {
        NiDX9Renderer::ReleaseResource(m_pkSurface);
        m_pkSurface = NULL;

        return false;
    }

    m_pkBuffer->ResetDimensions(kSurfDesc.Width, kSurfDesc.Height);

    m_pkPixelFormat =
        NiDX9PixelFormat::CreateFromD3DFormat(kSurfDesc.Format);

    NiDX9Renderer::Message(
        "NiDX9Renderer::Recreate> Using %s backbuffer format\n",
        NiDX9SystemDesc::GetD3D9FormatString(kSurfDesc.Format));

    return true;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076DC50 XB1.2.1 ? PC1.2 0x008A6940 PC1.1 0x006D2880 PC1.0 0x006D2870 XB1.0 ?.
void NiDX9ImplicitBufferData::ReleaseReferences()
{
    ReleaseRTReferences();
    ReleaseIRTReferences();
}

// FUNCTION PC1.2.1 0x0076DCB0 XB1.2.1 ? PC1.2 0x008A6990 PC1.1 0x006D28C0 PC1.0 0x006D2970 XB1.0 ?.

// FUNCTION PC1.2.1 0x0076D8A0 XB1.2.1 ? PC1.2 0x008A6590 PC1.1 0x006D24A0 PC1.0 0x006D2490 XB1.0 ?.

// FUNCTION PC1.2.1 F0x0076E240 XB1.2.1 ? PC1.2 F0x008A6F30 PC1.1 0x006D2930 PC1.0 0x006D29E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0076E240 XB1.2.1 ? PC1.2 0x008A6F30 PC1.1 0x006D2E50 PC1.0 0x006D2F00 XB1.0 ?.

// FUNCTION PC1.2.1 0x0076DF50 XB1.2.1 ? PC1.2 0x008A6C40 PC1.1 0x006D2B80 PC1.0 0x006D2C30 XB1.0 ?.

// FUNCTION PC1.2.1 0x0076DD10 XB1.2.1 ? PC1.2 0x008A6A00 PC1.1 0x006D2950 PC1.0 0x006D2A00 XB1.0 ?.
template class NiTPointerListBase<NiTPointerAllocator<unsigned int>,NiDX9AdditionalDepthStencilBufferData *>;

// FUNCTION PC1.2.1 0x0076D7D0 XB1.2.1 ? PC1.2 0x008A64C0 PC1.1 0x006D23E0 PC1.0 0x006D23D0 XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, NiDX9AdditionalDepthStencilBufferData * >;

// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0076DB00 XB1.2.1 ? PC1.2 0x008A67F0 PC1.1 0x006D2730 PC1.0 0x006D2720 XB1.0 ?.
void NiDX9AdditionalDepthStencilBufferData::ShutdownAll()
{
    ms_kAddDSListCriticalSection.Lock();
    NiTListIterator kIter = ms_kAddDepthStencil.GetHeadPos();
    while (kIter)
    {
        NiDX9AdditionalDepthStencilBufferData* pkData = 
            ms_kAddDepthStencil.GetNext(kIter);
        assert(pkData);
        pkData->Shutdown();
    }
    ms_kAddDSListCriticalSection.Unlock();
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0076DB60 XB1.2.1 ? PC1.2 0x008A6850 PC1.1 0x006D27A0 PC1.0 0x006D2790 XB1.0 ?.
void NiDX9AdditionalDepthStencilBufferData::RecreateAll(rhi::Device* 
    pkD3DDevice9)
{
    ms_kAddDSListCriticalSection.Lock();
    NiTListIterator kIter = ms_kAddDepthStencil.GetHeadPos();
    while (kIter)
    {
        NiDX9AdditionalDepthStencilBufferData* pkData = 
            ms_kAddDepthStencil.GetNext(kIter);
        assert(pkData);
        pkData->Recreate(pkD3DDevice9);
    }
    ms_kAddDSListCriticalSection.Unlock();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00A26DE0 XB1.2.1 ? PC1.2 0x00A27150 PC1.1 0x009FA4D0 PC1.0 0x009E8E60 XB1.0 ?.

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D430 XB1.2.1 ? PC1.2 0x008A6120 PC1.1 0x006D2070 PC1.0 0x006D2060 XB1.0 ?.
void NiDX92DBufferData::ClearRenderTarget(rhi::Device* pkD3DDevice9, unsigned int uiTarget)
{
    if (uiTarget != 0 && ms_apkCurrentBuffer[uiTarget])
    {
        pkD3DDevice9->SetRenderTarget(uiTarget, NULL);
        ms_apkCurrentBuffer[uiTarget] = NULL;
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0076D4C0 XB1.2.1 ? PC1.2 0x008A61B0 PC1.1 0x006D2100 PC1.0 0x006D20F0 XB1.0 ?.
bool NiDX9DepthStencilBufferData::SetNULLDepthStencilTarget(rhi::Device* pkD3DDevice9)
{
    // Set depth stencil if first render target
    if (NULL != ms_pkCurrentDepthStencil)
    {
        HRESULT eResult = pkD3DDevice9->SetDepthStencilSurface(NULL);
        if (FAILED(eResult))
        {
            // Restore render target or no?
            return false;
        }
        ms_pkCurrentDepthStencil = NULL;
    }
    return true;
}

class NiDX9AdditionalDepthStencilBufferData;

// NiTListBase::Remove instantiation for this element type.
// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00776690 XB1.2.1 ? PC1.2 F0x007FD640 PC1.1 F0x006FEBC0 PC1.0 F0x005B2CB0 XB1.0 ?.
template <>
NiDX9AdditionalDepthStencilBufferData* NiTPointerListBase<NiTPointerAllocator<UInt32>, NiDX9AdditionalDepthStencilBufferData*>::Remove(
    NiDX9AdditionalDepthStencilBufferData* const& element)
{
    NiTListIterator pos = FindPos(element);
    if (pos)
        return RemovePos(pos);
    return element;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiDX92DBufferData::DisplayFrame(void)
{
    return false;
}

// Name src: EXE. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
bool NiDX92DBufferData::Recreate(struct rhi::Device *)
{
    return false;
}

// Name src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
bool NiDX92DBufferData::SetDepthTarget(struct rhi::Device *)
{
    return false;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiDX92DBufferData::CanDisplayFrame(void)
{
    return false;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiDX9ImplicitBufferData::CanDisplayFrame()
{
    return true;
}


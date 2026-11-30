// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"

// INIT PC1.2.1 0x00A09CB0 XB1.2.1 ? PC1.2 0x00A05CC0 PC1.1 0x009DBC60 PC1.0 0x009CA610 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FAC0 XB1.2.1 ? PC1.2 0x00BA49C0 PC1.1 0x00B620A8 PC1.0 0x00B48428 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiDepthStencilBuffer, Ni2DBuffer);

// GLOBAL PC1.2.1 0x00B3FAB8 XB1.2.1 ? PC1.2 0x00BA49B8 PC1.1 0x00B620A0 PC1.0 0x00B48420 XB1.0 ?. Name src: inferred
UInt32 g_uiDepthStencilMemory;
// GLOBAL PC1.2.1 0x00B3FABC XB1.2.1 ? PC1.2 0x00BA49BC PC1.1 0x00B620A4 PC1.0 0x00B48424 XB1.0 ?. Name src: inferred
UInt32 g_uiDepthStencilPageWaste;

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00702A20 PC1.0 0x00702C80 XB1.0 ?.
NiDepthStencilBuffer::~NiDepthStencilBuffer()
{
    g_uiDepthStencilMemory -= ulDepthStencilMemorySize;
    UInt32 pageBase = ulDepthStencilMemorySize & 0xFFFFF000;
    UInt32 pageWaste = 0;
    if (pageBase != ulDepthStencilMemorySize)
        pageWaste = pageBase - ulDepthStencilMemorySize + 0x1000;
    g_uiDepthStencilPageWaste -= pageWaste;
}

// FUNCTION PC1.2.1 0x0070BDB0 XB1.2.1 0x82628038 PC1.2 0x008D74C0 PC1.1 0x00702B50 PC1.0 0x00702DB0 XB1.0 ?.

NiDepthStencilBuffer::NiDepthStencilBuffer() : ulDepthStencilMemorySize(0)
{
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0070BC70 XB1.2.1 0x826280D8 PC1.2 0x008D73D0 PC1.1 0x00702A60 PC1.0 0x00702CC0 XB1.0 ?.
NiDepthStencilBuffer* NiDepthStencilBuffer::Create(UInt32 width,
    UInt32 height, NiRenderer* pkRenderer, const NiPixelFormat& format)
{
    if (format.GetFormat() != NiPixelFormat::FORMAT_DEPTH_STENCIL)
        return 0;

    NiDepthStencilBuffer* buffer = new NiDepthStencilBuffer;
    buffer->m_uiWidth = width;
    buffer->m_uiHeight = height;
    if (!buffer->CreateRendererData(format))
    {
        delete buffer;
        return 0;
    }

    buffer->ulDepthStencilMemorySize =
        (format.GetBitsPerPixel() >> 3) * buffer->m_uiHeight * buffer->m_uiWidth;
    g_uiDepthStencilMemory += buffer->ulDepthStencilMemorySize;
    UInt32 pageBase = buffer->ulDepthStencilMemorySize & 0xFFFFF000;
    UInt32 pageWaste = 0;
    if (pageBase != buffer->ulDepthStencilMemorySize)
        pageWaste = pageBase - buffer->ulDepthStencilMemorySize + 0x1000;
    g_uiDepthStencilPageWaste += pageWaste;
    return buffer;
}

// Name src: Gamebryo 2.3.0.1. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0070BE00 XB1.2.1 0x826281E8 PC1.2 0x008D7510 PC1.1 0x00702B70 PC1.0 0x00702DD0 XB1.0 ?.
NiDepthStencilBuffer* NiDepthStencilBuffer::CreateCompatible(Ni2DBuffer* pkBuffer, NiRenderer* apkRenderer)
{
    if (!pkBuffer || !apkRenderer)
        return NULL;

    const NiPixelFormat* format =
        apkRenderer->FindClosestDepthStencilFormat(pkBuffer->GetPixelFormat());
    if (!format)
        return 0;

    NiDepthStencilBuffer* pkDSBuffer = Create(pkBuffer->GetWidth(),
        pkBuffer->GetHeight(), apkRenderer, *format);
    operator delete(const_cast<NiPixelFormat*>(format));
    return pkDSBuffer;
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0070BE70 XB1.2.1 0x82628290 PC1.2 0x008D7580 PC1.1 0x00702BD0 PC1.0 0x00702E30 XB1.0 ?.
NiDepthStencilBuffer* NiDepthStencilBuffer::Create(UInt32 width,
    UInt32 height, RendererData* pkData)
{
    NiDepthStencilBuffer* pkBuffer = new NiDepthStencilBuffer();
    pkBuffer->m_uiWidth = width;
    pkBuffer->m_uiHeight = height;
    pkBuffer->m_spRendererData = pkData;
    return pkBuffer;
}

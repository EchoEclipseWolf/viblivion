// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiGeometryGroup.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007828D0 XB1.2.1 0x825EE480 PC1.2 0x008C39E0 PC1.1 0x006E7650 PC1.0 0x006E77B0 XB1.0 ?.
NiGeometryGroup::NiGeometryGroup() throw()
{ 
#if !defined(WIN32) && !defined(_XENON)
    ms_kCritSec.Lock();
    m_uiRefCount = 0;
    ms_kCritSec.Unlock();
#else //#if !defined(WIN32) && !defined(_XENON)
    InterlockedExchange((LONG*)&m_uiRefCount, 0);
#endif //#if !defined(WIN32) && !defined(_XENON)

    m_pkD3DDevice = NULL;
}

// FUNCTION PC1.2.1 0x007828F0 XB1.2.1 0x825EE4B8 PC1.2 0x008C3A00 PC1.1 0x006E7670 PC1.0 0x006E77D0 XB1.0 ?.
NiGeometryGroup::~NiGeometryGroup() throw()
{
    // Failing this assertion is almost _always_ caused by leaving objects
    // (that contain references to DX data) around when trying to destroy
    // the NiD3DRenderer.  If you are hitting this assertion, make sure
    // the entire scene, all NiGeometry objects, all NiScreenTexture objects,
    // and any other objects with references to DX data are destroyed before
    // attempting to delete the NiD3DRenderer.
    assert(m_uiRefCount == 0);

    if (m_pkD3DDevice)
    {
        NiD3DRenderer::ReleaseDevice(m_pkD3DDevice);
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00782910 XB1.2.1 ? PC1.2 0x008C3A20 PC1.1 0x006E7690 PC1.0 0x006E77F0 XB1.0 ?.
void NiGeometryGroup::FinalizeBuffer(NiGeometryBufferData* data)
{
    InterlockedIncrement(reinterpret_cast<LONG*>(&m_uiRefCount));
    data->SetGeometryGroup(this);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00782930 XB1.2.1 0x825EE508 PC1.2 0x008C3A40 PC1.1 0x006E76B0 PC1.0 0x006E7810 XB1.0 ?.
void NiGeometryGroup::RemoveBuffer(NiGeometryBufferData* data)
{
    InterlockedDecrement(reinterpret_cast<LONG*>(&m_uiRefCount));
    data->SetGeometryGroup(0);

    UInt32 streamCount = data->GetStreamCount();
    for (UInt32 i = 0; i < streamCount; ++i)
        ReleaseChip(data, i);
    data->RemoveIB();
}

// FUNCTION PC1.2.1 0x00782970 XB1.2.1 0x825EE588 PC1.2 0x008C3A80 PC1.1 0x006E76F0 PC1.0 0x006E7850 XB1.0 ?.

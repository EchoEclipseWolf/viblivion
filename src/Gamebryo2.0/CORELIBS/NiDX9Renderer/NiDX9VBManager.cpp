// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9VBManager.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9VBManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <math.h>
#include <string.h>

namespace
{

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> void ComRelease(T*& object)
{
    if (!object)
        return;
    D3D_POINTER_RELEASE(object);
    object = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void DestroyInfo(NiDX9VertexBufferManager::NiDX9VBInfo* info)
{
    for (UInt32 i = 0; i < 5; i++)
    {
        NiDX9VertexBufferManager::NiDX9VBResource* resource =
            info->m_pkVBRes[i];
        if (resource)
        {
            if (resource->m_pkVB)
            {
                resource->m_pkVB->Release();
            }
            resource->ReleaseManaged();
            delete resource;
        }
    }
    delete info;
}
}

// FUNCTION PC1.2.1 0x00777B40 XB1.2.1 0x825D4E28 PC1.2 0x008B8CE0 PC1.1 0x006DCAC0 PC1.0 0x006DCB10 XB1.0 ?.
NiDX9VertexBufferManager::NiDX9VertexBufferManager(void* device) throw()
    : m_pvTempBuffer(0), m_uiTempBufferSize(0), m_pvLockedBuffer(0),
      m_uiLockedBufferSize(0)
{
    m_pkD3DDevice9 = static_cast<D3DDevicePtr>(device);
    m_pkD3DDevice9->AddRef();
    m_kDefaultResources.RemoveAll();
    m_kManagedResources.RemoveAll();
    m_kSystemMemResources.RemoveAll();

    m_uiFrameID = 0;
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00777C90 XB1.2.1 0x825D4F58 PC1.2 0x008B8E30 PC1.1 0x006DC870 PC1.0 0x006DC8C0 XB1.0 ?.
NiDX9VertexBufferManager::~NiDX9VertexBufferManager() throw()
{
    //  Cycle through all lists, and free the resources
    NiTMapIterator kPos;

    NiTPointerMap<unsigned int, NiDX9VBInfo*>* pkResourceMap;
    
    for (unsigned int ui = 0; ui < 3; ui++)
    {
        switch (ui)
        {
        case 0:
            pkResourceMap = &m_kDefaultResources;
            break;
        case 1:
            pkResourceMap = &m_kManagedResources;
            break;
        case 2:
            pkResourceMap = &m_kSystemMemResources;
            break;
        }
        kPos = pkResourceMap->GetFirstPos();
        while (kPos)
        {
            unsigned int uiKey;
            NiDX9VBInfo* pkVBInfo;
            pkResourceMap->GetNext(kPos, uiKey, pkVBInfo);

            //  Kill the vertex buffers...
            if (pkVBInfo)
            {
                NiDX9VBResource* pkVBRes;
            
                for (unsigned int uj = 0; uj < DX9_MAX_VBS; uj++)
                {
                    pkVBRes = pkVBInfo->m_pkVBRes[uj];
                    if (pkVBRes)
                    {
                        if (pkVBRes->m_pkVB)
                            D3D_POINTER_RELEASE(pkVBRes->m_pkVB);
                        pkVBRes->ReleaseManaged();
                        delete pkVBRes;
                    }
                }
                delete pkVBInfo;
            }
        }
    }

    m_kDefaultResources.RemoveAll();
    m_kManagedResources.RemoveAll();
    m_kSystemMemResources.RemoveAll();

    D3D_POINTER_RELEASE(m_pkD3DDevice9);
    m_pkD3DDevice9 = 0;

    NiFree(m_pvTempBuffer);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00777A50 XB1.2.1 ? PC1.2 0x008B8BF0 PC1.1 0x006DC770 PC1.0 0x006DC7C0 XB1.0 ?.
void NiDX9VertexBufferManager::DestroyDefaultBuffers()
{
    NiTMapIterator kPos = m_kDefaultResources.GetFirstPos();
    while (kPos)
    {
        unsigned int uiKey;
        NiDX9VBInfo* pkVBInfo;
        m_kDefaultResources.GetNext(kPos, uiKey, pkVBInfo);
        if (pkVBInfo)
        {
            for (unsigned int uj = 0; uj < 5; uj++)
            {
                NiDX9VBResource* pkVBRes = pkVBInfo->m_pkVBRes[uj];
                if (pkVBRes)
                {
                    if (pkVBRes->m_pkVB)
                        pkVBRes->m_pkVB->Release();
                    pkVBRes->ReleaseManaged();
                    delete pkVBRes;
                }
            }
            delete pkVBInfo;
        }
    }
    m_kDefaultResources.RemoveAll();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00777A40 XB1.2.1 0x825D3D58 PC1.2 0x008B8BD0 PC1.1 0x006DC760 PC1.0 0x006DC7B0 XB1.0 ?.
void NiDX9VertexBufferManager::EndFrame()
{
    m_uiFrameID++;
}

// FUNCTION PC1.2.1 0x00777EF0 XB1.2.1 0x825D51E8 PC1.2 0x008B9090 PC1.1 0x006DCC00 PC1.0 0x006DCC50 XB1.0 ?.

// FUNCTION PC1.2.1 0x00777B10 XB1.2.1 ? PC1.2 0x008B8CB0 PC1.1 0x006DC830 PC1.0 0x006DC880 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >,unsigned int,NiDX9VertexBufferManager::NiDX9VBInfo *>;

// FUNCTION PC1.2.1 0x00777EB0 XB1.2.1 ? PC1.2 0x008B9050 PC1.1 0x006DCA80 PC1.0 0x006DCAD0 XB1.0 ?.
template class NiTPointerMap<unsigned int,NiDX9VertexBufferManager::NiDX9VBInfo *>;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00776C40 XB1.2.1 0x825D3DF0 PC1.2 0x008B7DD0 PC1.1 0x006DBA10 PC1.0 0x006DBA60 XB1.0 ?.
bool NiDX9VertexBufferManager::AllocateBufferSpace(
    NiGeometryBufferData* data, unsigned int stream)
{
    NiGeometryGroup* pkGroup = data->GetGeometryGroup();
    pkGroup->ReleaseChip(data, stream);
    NiVBChip* chip = pkGroup->CreateChip(data, stream);
    if (chip)
    {
        if (stream < data->m_uiStreamCount)
            data->m_ppkVBChip[stream] = chip;
        return true;
    }

    return false;
}

// Name & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00776C90 XB1.2.1 0x825D3E70 PC1.2 0x008B7E20 PC1.1 0x006DBA50 PC1.0 0x006DBAA0 XB1.0 ?.
void* NiDX9VertexBufferManager::LockVB(D3DVertexBufferPtr pkVB, UInt32 offset,
    UInt32 size, UInt32 lockFlags)
{
#ifdef XENON
    // Xenon memory is shared with the GPU: the buffer is locked in place, no staging copy.
    void* pvBufferData;
    pkVB->Lock(offset, size, &pvBufferData, lockFlags);
    return pvBufferData;
#else
    void* pvBufferData = 0;
    if (pkVB->Lock(offset,
        size, &pvBufferData, lockFlags) < 0)
        return 0;

    m_kCriticalSection.Lock();
    m_pvLockedBuffer = pvBufferData;
    m_uiLockedBufferSize = size;
    if (m_uiTempBufferSize < size)
    {
        NiFree(m_pvTempBuffer);
        m_pvTempBuffer = ::operator new(size);
        m_uiTempBufferSize = size;
    }
    if (!(lockFlags & 0x3000))
        memcpy(m_pvTempBuffer, pvBufferData, size);
    return m_pvTempBuffer;
#endif
}

// Name src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00776D80 XB1.2.1 0x825D3E88 PC1.2 0x008B7F10 PC1.1 0x006DBB50 PC1.0 0x006DBBA0 XB1.0 ?.
bool NiDX9VertexBufferManager::UnlockVB(D3DVertexBufferPtr vertexBuffer)
{
#ifdef XENON
    vertexBuffer->Unlock();
    return true;
#else
    assert(m_pvLockedBuffer);

    NiMemcpy(m_pvLockedBuffer, m_pvTempBuffer, m_uiLockedBufferSize);
    m_pvLockedBuffer = NULL;
    m_uiLockedBufferSize = 0;
    m_kCriticalSection.Unlock();
    return vertexBuffer->Unlock() >= 0;
#endif
}

// Name & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (uiVertexStride -> uiVertexSize).
// FUNCTION PC1.2.1 0x00776D40 XB1.2.1 ? PC1.2 0x008B7ED0 PC1.1 0x006DBB00 PC1.0 0x006DBB50 XB1.0 ?.
void NiDX9VertexBufferManager::PackVB(unsigned char* pucDestBuffer, unsigned char* pucSrcBuffer,
    unsigned int uiVertexSize, unsigned int uiDataSize, unsigned int uiNumVerts)
{
    for (unsigned int i = 0; i < uiNumVerts; i++)
    {
        memcpy(pucDestBuffer, pucSrcBuffer, uiDataSize);
        pucDestBuffer += uiVertexSize;
        pucSrcBuffer += uiDataSize;
    }
}

#ifdef XENON
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00776DD0 XB1.2.1 0x825D3EB0 PC1.2 0x008B7F60 PC1.1 0x006DBBB0 PC1.0 0x006DBC00 XB1.0 ?.
void NiDX9VertexBufferManager::GenerateVertexParameters(NiGeometryData* pkData,
    NiSkinPartition::Partition* pkPartition, unsigned int& uiVertexTypeDesc,
    unsigned int& uiVertexStride, unsigned int& uiPosOffset, unsigned int& uiIndexOffset,
    unsigned int& uiWeightOffset, unsigned int& uiNormOffset, unsigned int& uiColorOffset,
    unsigned int& uiTexOffset, _D3DVERTEXELEMENT9* pakVertexElements)
{
    uiVertexTypeDesc = 0;
    uiVertexStride = 0;
    UInt16 usBones = 0;
    if (pkPartition)
        usBones = pkPartition->m_usBones;
    uiPosOffset = 0;
    unsigned int uiElement = 0;

    uiVertexStride += 3 * sizeof(float);
    pakVertexElements[uiElement].Stream = 0;
    pakVertexElements[uiElement].Offset = (WORD)uiPosOffset;
    pakVertexElements[uiElement].Type = D3DDECLTYPE_FLOAT3;
    pakVertexElements[uiElement].Method = D3DDECLMETHOD_DEFAULT;
    pakVertexElements[uiElement].Usage = D3DDECLUSAGE_POSITION;
    pakVertexElements[uiElement].UsageIndex = 0;
    uiElement++;

    uiIndexOffset = uiVertexStride;
    uiWeightOffset = 0;
    if (usBones == 0)
    {
        uiVertexTypeDesc |= 2;
    }
    else
    {
        uiVertexTypeDesc = 0xA;
        uiVertexStride += 4 * sizeof(float);
        pakVertexElements[uiElement].Stream = 0;
        pakVertexElements[uiElement].Offset = (WORD)uiIndexOffset;
        pakVertexElements[uiElement].Type = D3DDECLTYPE_FLOAT4;
        pakVertexElements[uiElement].Method = D3DDECLMETHOD_DEFAULT;
        pakVertexElements[uiElement].Usage = D3DDECLUSAGE_BLENDINDICES;
        pakVertexElements[uiElement].UsageIndex = 0;
        uiElement++;

        uiWeightOffset = uiVertexStride;
        uiVertexStride += 4 * sizeof(float);
        pakVertexElements[uiElement].Stream = 0;
        pakVertexElements[uiElement].Offset = (WORD)uiWeightOffset;
        pakVertexElements[uiElement].Type = D3DDECLTYPE_FLOAT4;
        pakVertexElements[uiElement].Method = D3DDECLMETHOD_DEFAULT;
        pakVertexElements[uiElement].Usage = D3DDECLUSAGE_BLENDWEIGHT;
        pakVertexElements[uiElement].UsageIndex = 0;
        uiElement++;
    }

    uiVertexTypeDesc |= 0x10;
    uiNormOffset = uiVertexStride;
    uiVertexStride += 3 * sizeof(float);
    pakVertexElements[uiElement].Stream = 0;
    pakVertexElements[uiElement].Offset = (WORD)uiNormOffset;
    pakVertexElements[uiElement].Type = D3DDECLTYPE_FLOAT3;
    pakVertexElements[uiElement].Method = D3DDECLMETHOD_DEFAULT;
    pakVertexElements[uiElement].Usage = D3DDECLUSAGE_NORMAL;
    pakVertexElements[uiElement].UsageIndex = 0;
    uiElement++;

    if (pkData->GetColors())
    {
        uiVertexTypeDesc |= 0x40;
        uiColorOffset = uiVertexStride;
        uiVertexStride += sizeof(D3DCOLOR);
        pakVertexElements[uiElement].Stream = 0;
        pakVertexElements[uiElement].Offset = (WORD)uiColorOffset;
        pakVertexElements[uiElement].Type = D3DDECLTYPE_D3DCOLOR;
        pakVertexElements[uiElement].Method = D3DDECLMETHOD_DEFAULT;
        pakVertexElements[uiElement].Usage = D3DDECLUSAGE_COLOR;
        pakVertexElements[uiElement].UsageIndex = 0;
        uiElement++;
    }

    unsigned int uiT = pkData->GetTextureSets();
    if (uiT)
    {
        if (uiT > NiD3DPass::ms_uiMaxTextureBlendStages)
            uiT = NiD3DPass::ms_uiMaxTextureBlendStages;
        if (uiT)
        {
            uiVertexTypeDesc |= uiT << 8;
            uiTexOffset = uiVertexStride;
            uiVertexStride += uiT * 2 * sizeof(float);
            for (unsigned int i = 0; i < uiT; i++)
            {
                pakVertexElements[uiElement].Stream = 0;
                pakVertexElements[uiElement].Offset = (WORD)(uiTexOffset + i * 2 * sizeof(float));
                pakVertexElements[uiElement].Type = D3DDECLTYPE_FLOAT2;
                pakVertexElements[uiElement].Method = D3DDECLMETHOD_DEFAULT;
                pakVertexElements[uiElement].Usage = D3DDECLUSAGE_TEXCOORD;
                pakVertexElements[uiElement].UsageIndex = (BYTE)i;
                uiElement++;
            }
        }
    }

    pakVertexElements[uiElement].Stream = 0xFF;
    pakVertexElements[uiElement].Offset = 0;
    pakVertexElements[uiElement].Type = D3DDECLTYPE_UNUSED;
    pakVertexElements[uiElement].Method = 0;
    pakVertexElements[uiElement].Usage = 0;
    pakVertexElements[uiElement].UsageIndex = 0;
}
#else
// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00776DD0 XB1.2.1 0x825D3EB0 PC1.2 0x008B7F60 PC1.1 0x006DBBB0 PC1.0 0x006DBC00 XB1.0 ?.
void NiDX9VertexBufferManager::GenerateVertexParameters(NiGeometryData* pkData,
    NiSkinPartition::Partition* pkPartition, unsigned int& uiVertexTypeDesc,
    unsigned int& uiVertexSize, unsigned int& uiPosOffset, unsigned int& uiWeightOffset,
    unsigned int& uiNormOffset, unsigned int& uiColorOffset, unsigned int& uiTexOffset)
{
    uiVertexTypeDesc = 0;
    uiVertexSize = 0;
    UInt16 bonesPerVertex = 0;
    if (pkPartition)
        bonesPerVertex = pkPartition->m_usBones;
    uiPosOffset = 0;
    uiVertexSize += 12;
    uiWeightOffset = uiVertexSize;
    if (!bonesPerVertex)
    {
        uiVertexTypeDesc |= 2;
    }
    else
    {
        uiVertexTypeDesc = 0xA;
        uiVertexSize += 12;
    }
    if (pkData->GetNormals())
    {
        uiVertexTypeDesc |= 0x10;
        uiNormOffset = uiVertexSize;
        uiVertexSize += 12;
    }
    if (pkData->GetColors())
    {
        uiVertexTypeDesc |= 0x40;
        uiColorOffset = uiVertexSize;
        uiVertexSize += 4;
    }
    UInt32 textureSets = pkData->GetTextureSets();
    if (!textureSets)
    {
        textureSets = 1;
    }
    else
    {
        if (textureSets > NiD3DPass::ms_uiMaxTextureBlendStages)
            textureSets = NiD3DPass::ms_uiMaxTextureBlendStages;
        if (!textureSets)
            return;
    }
    uiVertexTypeDesc |= textureSets << 8;
    uiTexOffset = uiVertexSize;
    uiVertexSize += textureSets * 8;
}

#endif

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00776E90 XB1.2.1 0x825D4170 PC1.2 0x008B8020 PC1.1 0x006DBC70 PC1.0 0x006DBCC0 XB1.0 ?.
NiVBChip* NiDX9VertexBufferManager::PackUntransformedVB(NiGeometryData* pkData, NiSkinInstance* pkSkin, UInt32 usDirtyFlags,
#ifdef XENON
    _D3DVERTEXELEMENT9* pakVertexElements,
#endif
    NiVBChip* pkOldVBChip, void* pvLockedBuff)
{
    // Note:  if pkSkin != NULL, we are doing software skinning.

    unsigned short usVerts = pkData->GetActiveVertexCount();

    // Return existing VB immediately if the object has no active vertices
    if (!usVerts)
        return pkOldVBChip;

    NiPoint3* pkP = pkData->GetVertices();
    NiPoint3* pkN = pkData->GetNormals();
    unsigned int uiT = pkData->GetTextureSets();
    NiColorA* pkC = pkData->GetColors();

    // Must clamp the texture coords to be less than or equal to 
    // NiD3DPass::ms_uiMaxTextureBlendStages, or else
    // D3D will crash.
    if (uiT > 8)
        uiT = 8;

    unsigned int uiVertexTypeDesc = 0;
    unsigned int uiVertexStride = 0;
    unsigned int uiPosOffset, uiWeightOffset, uiNormOffset, uiTexOffset, 
        uiColorOffset;

#ifdef XENON
    unsigned int uiIndexOffset;
    GenerateVertexParameters(pkData, NULL, uiVertexTypeDesc, uiVertexStride,
        uiPosOffset, uiIndexOffset, uiWeightOffset, uiNormOffset, uiColorOffset, uiTexOffset,
        pakVertexElements);

    NiGeometryBufferData* pkBuffData =
        (NiGeometryBufferData*)pkData->GetRendererData();
    pkBuffData->SetVertexStride(0, uiVertexStride);
#else
    GenerateVertexParameters(pkData, NULL, uiVertexTypeDesc, uiVertexStride,
        uiPosOffset, uiWeightOffset, uiNormOffset, uiColorOffset, uiTexOffset);

    NiGeometryBufferData* pkBuffData =
        (NiGeometryBufferData*)pkData->GetRendererData();
    pkBuffData->SetFVF(uiVertexTypeDesc);
    pkBuffData->SetVertexStride(0, uiVertexStride);
#endif

    // get a buffer of the right type and size and lock it
    NiVBChip* pkVBChip = NULL;
    bool bUnlock = true;

    if (pvLockedBuff)
    {
        // Already locked - chip must already exist
        pkVBChip = pkOldVBChip;
        bUnlock = false;

        assert(pkVBChip);
    }
    else
    {
#ifdef XENON
        // Xenon vertex buffers carry no FVF: an old vertex-data buffer that is big enough is reused,
        // after unbinding it from the device; volatile data is then repacked in full.
        if (pkOldVBChip && pkOldVBChip->GetVB())
        {
            D3DVERTEXBUFFER_DESC kVBDesc;

            pkOldVBChip->GetVB()->GetDesc(&kVBDesc);

            if ((kVBDesc.Format == D3DFMT_VERTEXDATA) &&
                (kVBDesc.Size >= (usVerts * uiVertexStride)))
            {
                pkVBChip = pkOldVBChip;
                m_pkD3DDevice9->SetStreamSource(0, NULL, 0, 0);
                if (pkData->GetConsistency() == NiGeometryData::VOLATILE)
                    usDirtyFlags = NiGeometryData::DIRTY_MASK;
            }
        }
#else
        if (pkOldVBChip && pkOldVBChip->GetVB() &&
            pkData->GetConsistency() != NiGeometryData::VOLATILE)
        {
            D3DVERTEXBUFFER_DESC kVBDesc;

            pkOldVBChip->GetVB()->GetDesc(&kVBDesc);

            // if the size, format, or FVF has changed, then skip the old VB
            if ((kVBDesc.Format == D3DFMT_VERTEXDATA) &&
                (kVBDesc.FVF == uiVertexTypeDesc) &&
                (kVBDesc.Size >= (usVerts * uiVertexStride)))
            {
               pkVBChip = pkOldVBChip;
            }
        }
#endif

        if (!pkVBChip)
        {
            if (!AllocateBufferSpace(pkBuffData, 0))
                return NULL;

            // Only 1 stream is supported here
            assert(pkBuffData->GetStreamCount() == 1);
            pkVBChip = pkBuffData->GetVBChip(0);

            // New vertex buffer - we must repack all elements, even if the
            // upper level did not ask for it
            usDirtyFlags = NiGeometryData::DIRTY_MASK;
        }
        assert(pkVBChip);

        pvLockedBuff = LockVB(pkVBChip->GetVB(), pkVBChip->GetOffset(),
            pkVBChip->GetSize(), pkVBChip->GetLockFlags());

        assert(pvLockedBuff);
    }

    if (pkSkin)
    {
        // Frame ID check has already occurred at this point - results are
        // in the dirty flags

        if (pkP && (usDirtyFlags & NiGeometryData::VERTEX_MASK) != 0)
        {
            // Skin data present - deform skin into VB
            // Assume normals require skinning if vertices do
            NiPoint3* pkPos = 
                (NiPoint3*)((unsigned char*)pvLockedBuff + uiPosOffset);
            NiPoint3* pkNorm = pkN ? 
                (NiPoint3*)((unsigned char*)pvLockedBuff + uiNormOffset) : 
                NULL;

            // Binormal and tangent require NiD3DShaderDeclarations, since
            // no standard FVF describes them
            pkSkin->Deform(pkData, pkPos, pkNorm, NULL, NULL, uiVertexStride);
        }
    }
    else
    {
        // now, copy the values into the locked buffer
        unsigned char* pucTmp = (unsigned char*)pvLockedBuff + uiPosOffset;

        // It is valid for vertices to be missing if this geometry 
        // has already been packed
        if (pkP && (usDirtyFlags & NiGeometryData::VERTEX_MASK) != 0)
        {
            // Pack points
            PackVB((unsigned char*)pvLockedBuff + uiPosOffset, 
                (unsigned char*)pkP, uiVertexStride, 3 * sizeof(float), 
                usVerts);
        }

        if (pkN && (usDirtyFlags & NiGeometryData::NORMAL_MASK) != 0)
        {
            // Pack normals
            PackVB((unsigned char*)pvLockedBuff + uiNormOffset, 
                (unsigned char*)pkN, uiVertexStride, 3 * sizeof(float), 
                usVerts);
        }
    }
    
    if (pkC && (usDirtyFlags & NiGeometryData::COLOR_MASK) != 0)
    {
        unsigned char* pucTmp = (unsigned char*)pvLockedBuff + uiColorOffset;
        for (unsigned int ui = 0; ui < usVerts; ui++, pucTmp += uiVertexStride,
            pkC++)
        {
            ((unsigned int*)pucTmp)[0] = 
                ((FastFloatToInt(pkC->a*255.0f))<<24) |
                ((FastFloatToInt(pkC->r*255.0f))<<16) |
                ((FastFloatToInt(pkC->g*255.0f))<<8) |
                (FastFloatToInt(pkC->b*255.0f));
        }
    }

    // must interleave texture coords...
    if ((usDirtyFlags & NiGeometryData::TEXTURE_MASK) != 0)
    {
        for (unsigned int j = 0; j < uiT; j++)
        {
            // Pack texture coords
            const NiPoint2* pkSrc = pkData->GetTextureSet(j);
            unsigned char* pucDst = (unsigned char*)pvLockedBuff + uiTexOffset +
                (j * 2 * sizeof(float));
            for (unsigned int ui = 0; ui < usVerts; ui++)
            {
                *(NiPoint2*)pucDst = *pkSrc++;
                pucDst += uiVertexStride;
            }
        }
    }

    // unlock the buffer and return it
    if (bUnlock)
    {
        if (UnlockVB(pkVBChip->GetVB()) == false)
            return NULL;
    }

    return pkVBChip;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007774C0 XB1.2.1 0x825D4858 PC1.2 0x008B8650 PC1.1 0x006DC240 PC1.0 0x006DC290 XB1.0 ?.
NiVBChip* NiDX9VertexBufferManager::PackSkinnedVB(NiGeometryData* pkData, const NiSkinInstance* pkSkin, NiSkinPartition::Partition* pkPartition, unsigned short usDirtyFlags,
#ifdef XENON
    _D3DVERTEXELEMENT9* pakVertexElements,
#endif
    NiVBChip* pkOldVBChip, void* pvLockedBuff)
{
    assert(pkSkin);
    assert(pkPartition);

    NiPoint3* pkP = pkData->GetVertices();
    NiPoint3* pkN = pkData->GetNormals();
    unsigned int uiT = pkData->GetTextureSets();
    NiColorA* pkC = pkData->GetColors();

    // Must clamp the texture coords to be less than or equal to 8, or else
    // D3D will crash.
    uiT = (uiT > 8) ? 8 : uiT;

    //  Determine the vertex format (w/ Blend Weights)
    unsigned short usBones = pkPartition->m_usBones;
    assert((usBones > 0) && (usBones <= NiDX9Renderer::HW_BONE_LIMIT));

    unsigned short* pusVertMap = pkPartition->m_pusVertexMap;
    unsigned short usVerts = pkPartition->m_usVertices;

    unsigned int uiVertexTypeDesc = 0;
    unsigned int uiVertexStride = 0;
    unsigned int uiPosOffset, uiWeightOffset, uiNormOffset, uiTexOffset, 
        uiColorOffset;

#ifdef XENON
    unsigned int uiIndexOffset;
    GenerateVertexParameters(pkData, pkPartition, uiVertexTypeDesc,
        uiVertexStride, uiPosOffset, uiIndexOffset, uiWeightOffset, uiNormOffset,
        uiColorOffset, uiTexOffset, pakVertexElements);

    NiGeometryBufferData* pkBuffData =
        (NiGeometryBufferData*)pkPartition->m_pkBuffData;
    pkBuffData->SetVertexStride(0, uiVertexStride);
#else
    GenerateVertexParameters(pkData, pkPartition, uiVertexTypeDesc,
        uiVertexStride, uiPosOffset, uiWeightOffset, uiNormOffset,
        uiColorOffset, uiTexOffset);

    NiGeometryBufferData* pkBuffData =
        (NiGeometryBufferData*)pkPartition->m_pkBuffData;
    pkBuffData->SetFVF(uiVertexTypeDesc);
    pkBuffData->SetVertexStride(0, uiVertexStride);
#endif

    // get a buffer of the right type and size and lock it
    NiVBChip* pkVBChip = NULL;
    bool bUnlock = true;

    if (pvLockedBuff)
    {
        // Already locked - chip must already exist
        pkVBChip = pkOldVBChip;
        bUnlock = false;

        assert(pkVBChip);
    }
    else
    {
#ifdef XENON
        if (pkOldVBChip && pkOldVBChip->GetVB())
        {
            D3DVERTEXBUFFER_DESC kVBDesc;

            pkOldVBChip->GetVB()->GetDesc(&kVBDesc);

            if ((kVBDesc.Format == D3DFMT_VERTEXDATA) &&
                (kVBDesc.Size >= (usVerts * uiVertexStride)))
            {
                pkVBChip = pkOldVBChip;
                m_pkD3DDevice9->SetStreamSource(0, NULL, 0, 0);
                if (pkData->GetConsistency() == NiGeometryData::VOLATILE)
                    usDirtyFlags = NiGeometryData::DIRTY_MASK;
            }
        }
#else
        if (pkOldVBChip && pkOldVBChip->GetVB() &&
            pkData->GetConsistency() != NiGeometryData::VOLATILE)
        {
            D3DVERTEXBUFFER_DESC kVBDesc;

            pkOldVBChip->GetVB()->GetDesc(&kVBDesc);

            // if the size, format, or FVF has changed, then skip the old VB
            if ((kVBDesc.Format == D3DFMT_VERTEXDATA) &&
                (kVBDesc.FVF == uiVertexTypeDesc) &&
                (kVBDesc.Size >= (usVerts * uiVertexStride)))
            {
               pkVBChip = pkOldVBChip;
            }
        }
#endif
    
        if (!pkVBChip)
        {
            if (!AllocateBufferSpace(pkBuffData, 0))
                return NULL;

            // Only 1 stream is supported here
            assert(pkBuffData->GetStreamCount() == 1);
            pkVBChip = pkBuffData->GetVBChip(0);

            // New vertex buffer - we must repack all elements, even if the
            // upper level did not ask for it
            usDirtyFlags = NiGeometryData::DIRTY_MASK;
        }
        assert(pkVBChip);

        pvLockedBuff = LockVB(pkVBChip->GetVB(), pkVBChip->GetOffset(),
            pkVBChip->GetSize(), pkVBChip->GetLockFlags());

        assert(pkVBChip && pvLockedBuff);
    }

    // now, copy the values into the locked buffer
    unsigned char* pucTmp = (unsigned char*)pvLockedBuff + uiPosOffset;
    unsigned int ui;
    if (pkP && (usDirtyFlags & NiGeometryData::VERTEX_MASK) != 0)
    {
        for (ui = 0; ui < usVerts; ui++, pucTmp += uiVertexStride)
        {
            // Use the vertex map!
            unsigned int uiByteSize = sizeof(NiPoint3);
            NiMemcpy(pucTmp, &pkP[pusVertMap[ui]], uiByteSize);
        }

#ifdef XENON
        // Xenon skins in the vertex shader: four float blend indices (the bone palette, or the
        // partition's bones in order) and four weights padded with zero.
        pucTmp = (unsigned char*)pvLockedBuff + uiIndexOffset;
        if (pkPartition->m_pucBonePalette == NULL)
        {
            float fMaxIndex = (float)pkPartition->m_usBones - 1.0f;
            if (usVerts)
            {
                float fIndex1 = NiMin(fMaxIndex, 1.0f);
                float fIndex2 = NiMin(fMaxIndex, 2.0f);
                float fIndex3 = NiMin(fMaxIndex, 3.0f);
                for (ui = 0; ui < usVerts; ui++, pucTmp += uiVertexStride)
                {
                    float* pfTemp = (float*)pucTmp;
                    pfTemp[0] = 0.0f;
                    pfTemp[1] = fIndex1;
                    pfTemp[2] = fIndex2;
                    pfTemp[3] = fIndex3;
                }
            }
        }
        else
        {
            for (ui = 0; ui < usVerts; ui++, pucTmp += uiVertexStride)
            {
                float* pfTemp = (float*)pucTmp;
                pfTemp[0] = pkPartition->m_pucBonePalette[4 * ui];
                pfTemp[1] = pkPartition->m_pucBonePalette[4 * ui + 1];
                pfTemp[2] = pkPartition->m_pucBonePalette[4 * ui + 2];
                pfTemp[3] = pkPartition->m_pucBonePalette[4 * ui + 3];
            }
        }

        pucTmp = (unsigned char*)pvLockedBuff + uiWeightOffset;
        float* pfWeight = pkPartition->m_pfWeights;
        for (ui = 0; ui < usVerts; ui++, pucTmp += uiVertexStride)
        {
            float* pfTemp = (float*)pucTmp;
            unsigned short us = 0;
            for (; us < pkPartition->m_usBonesPerVertex; us++)
                pfTemp[us] = pfWeight[us];
            for (; us < 4; us++)
                pfTemp[us] = 0.0f;

            pfWeight += pkPartition->m_usBonesPerVertex;
        }
#else
        // Copy the weights...
        // Use VERTEX_MASK for weights as well
        pucTmp = (unsigned char*)pvLockedBuff + uiWeightOffset;
        float* pfWeight = pkPartition->m_pfWeights;
        for (ui = 0; ui < usVerts; ui++, pucTmp += uiVertexStride)
        {
            float fTestVal = 1.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.0/1.1 weight-sum loop counter is unsigned short (unrolled loop, 0.437 -> 0.789)
            for (unsigned short usTemp = 0; usTemp < usBones; usTemp++)
                fTestVal -= pfWeight[usTemp];
#else
            for (unsigned int uiTemp = 0; uiTemp < usBones; uiTemp++)
                fTestVal -= pfWeight[uiTemp];
#endif

            if (fabs(fTestVal) > 1e-5f)
            {
                char acTemp[256];

                NiSprintf(acTemp, 256, "ILLEGAL WEIGHTS! Vertex %4d - "
                    "Weight Sum %8.5f  (%8.5f)\n", ui, 1.0f - fTestVal, 
                    fTestVal);
                ((void)0);
            }

            unsigned short us;
            float* pfTemp = (float*)pucTmp;
            for (us = 0; us < usBones - 1; us++)
                pfTemp[us] = pfWeight[us];
            if ((usBones == 3) || (usBones == 1))
                pfTemp[us] = pfWeight[us];

            pfWeight += usBones;
        }
#endif
    }

    if (pkN && (usDirtyFlags & NiGeometryData::NORMAL_MASK) != 0)
    {
        pucTmp = (unsigned char*)pvLockedBuff + uiNormOffset;
        for (ui = 0; ui < usVerts; ui++, pucTmp += uiVertexStride)
        {
            unsigned int uiByteSize = sizeof(NiPoint3);
            NiMemcpy(pucTmp, &pkN[pusVertMap[ui]], uiByteSize);
        }
    }
    
    if (pkC && (usDirtyFlags & NiGeometryData::COLOR_MASK) != 0)
    {
        pucTmp = (unsigned char*)pvLockedBuff + uiColorOffset;
        for (ui = 0; ui < usVerts; ui++, pucTmp += uiVertexStride)
        {
            ((unsigned int*)pucTmp)[0] = 
                ((FastFloatToInt(pkC[pusVertMap[ui]].a * 255.0f)) << 24) |
                ((FastFloatToInt(pkC[pusVertMap[ui]].r * 255.0f)) << 16) |
                ((FastFloatToInt(pkC[pusVertMap[ui]].g * 255.0f)) << 8) |
                (FastFloatToInt(pkC[pusVertMap[ui]].b * 255.0f));
        }
    }

    // must interleave texture coords...
    if ((usDirtyFlags & NiGeometryData::TEXTURE_MASK) != 0)
    {
        NiPoint2* pkT;

        for (unsigned int j = 0; j < uiT; j++)
        {
            pucTmp = (unsigned char*)pvLockedBuff + uiTexOffset + 
                (j*2*sizeof(float));
            pkT = pkData->GetTextureSet(j);

            for (ui = 0; ui < usVerts; ui++, pucTmp += uiVertexStride)
                NiMemcpy(pucTmp, &pkT[pusVertMap[ui]], 2*sizeof(float));
        }
    }

    // unlock the buffer and return it
    if (bUnlock)
    {
        if (UnlockVB(pkVBChip->GetVB()) == false)
            return NULL;
    }

    return pkVBChip;
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00777240 XB1.2.1 0x825D4578 PC1.2 0x008B83D0 PC1.1 0x006DBFC0 PC1.0 0x006DC010 XB1.0 ?.
NiVBChip* NiDX9VertexBufferManager::PackTransformedVB(
    NiGeometryBufferData* pkBuffData, UInt16 vertexCount, const NiPoint2* pkScreenSpaceVerts,
    const NiColorA* pkColors, const NiPoint2* pkTex, UInt16 dirtyFlags,
    NiVBChip* pkOldVBChip, void* pvLockedBuff)
{
    if (vertexCount == 0 || pkScreenSpaceVerts == 0)
        return pkOldVBChip;

    unsigned int uiVertexTypeDesc = D3DFVF_XYZRHW;
    unsigned int uiVertexStride = 0;
    unsigned int uiPosOffset, uiTexOffset, uiColorOffset;

    uiPosOffset = uiVertexStride;
    uiVertexStride += 4 * sizeof(float);

    if (pkColors)
    {
        uiVertexTypeDesc |= 0x40;
        uiColorOffset = uiVertexStride;
        uiVertexStride += sizeof(unsigned int);
    }

    if (pkTex)
    {
        uiVertexTypeDesc |= 1 << D3DFVF_TEXCOUNT_SHIFT;
        uiTexOffset = uiVertexStride;
        uiVertexStride += 2 * sizeof(float);
    }

    pkBuffData->SetFVF(uiVertexTypeDesc);
    pkBuffData->SetVertexStride(0, uiVertexStride);

    // get a buffer of the right type and size and lock it
    NiVBChip* pkVBChip = NULL;
    bool bUnlock = true;

    if (pvLockedBuff)
    {
        // Already locked - chip must already exist
        pkVBChip = pkOldVBChip;
        bUnlock = false;

        assert(pkVBChip);
    }
    else
    {
        if (pkOldVBChip && pkOldVBChip->GetVB())
        {
            D3DVERTEXBUFFER_DESC kVBDesc;

            pkOldVBChip->GetVB()->GetDesc(&kVBDesc);

            // if the size, format, or FVF has changed, then skip the old VB
            if ((kVBDesc.Format == D3DFMT_VERTEXDATA) &&
                (kVBDesc.FVF == uiVertexTypeDesc) &&
                (kVBDesc.Size >= (vertexCount * uiVertexStride)))
            {
               pkVBChip = pkOldVBChip;
            }
        }

        if (!pkVBChip)
        {
            if (!AllocateBufferSpace(pkBuffData, 0))
                return NULL;

            // Only 1 stream is supported here
            assert(pkBuffData->GetStreamCount() == 1);
            pkVBChip = pkBuffData->GetVBChip(0);
        }
        assert(pkVBChip);

        pvLockedBuff = LockVB(pkVBChip->GetVB(), pkVBChip->GetOffset(),
            pkVBChip->GetSize(), pkVBChip->GetLockFlags());

        assert(pvLockedBuff);
    }

    unsigned char* pucTmp = NULL;
    unsigned short us = 0;
    if (pkScreenSpaceVerts && (dirtyFlags & 1) != 0)
    {
        pucTmp = (unsigned char*)pvLockedBuff + uiPosOffset;
        for (; us < vertexCount; us++, pucTmp += uiVertexStride,
            pkScreenSpaceVerts++)
        {
            unsigned int uiByteSize = 2 * sizeof(float);
            NiMemcpy(pucTmp, pkScreenSpaceVerts, uiByteSize);
            ((float*)pucTmp)[2] = 0.0f;
            ((float*)pucTmp)[3] = 1.0f;
        }
    }

    if (pkColors && (dirtyFlags & 4) != 0)
    {
        pucTmp = (unsigned char*)pvLockedBuff + uiColorOffset;
        for (us = 0; us < vertexCount; us++, pucTmp += uiVertexStride, pkColors++)
        {
            ((unsigned int*)pucTmp)[0] =
                ((FastFloatToInt(pkColors->a*255.0f))<<24) |
                ((FastFloatToInt(pkColors->r*255.0f))<<16) |
                ((FastFloatToInt(pkColors->g*255.0f))<<8) |
                (FastFloatToInt(pkColors->b*255.0f));
        }
    }

    if (pkTex && (dirtyFlags & 2) != 0)
    {
        pucTmp = (unsigned char*)pvLockedBuff + uiTexOffset;
        for (us = 0; us < vertexCount; us++, pucTmp += uiVertexStride, pkTex++)
            memcpy(pucTmp, pkTex, 2 * sizeof(float));
    }

    if (bUnlock)
    {
        if (UnlockVB(pkVBChip->GetVB()) == false)
            return NULL;
    }

    return pkVBChip;
}


// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00422DE0 XB1.2.1 ? PC1.2 0x008B8BE0 PC1.1 F0x0041FB30 PC1.0 F0x0041FCA0 XB1.0 ?.
unsigned int NiDX9VertexBufferManager::GetFrameID() const
{
    return m_uiFrameID;
}

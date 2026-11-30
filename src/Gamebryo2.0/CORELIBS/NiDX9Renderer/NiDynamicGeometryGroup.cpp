// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiDynamicGeometryGroup.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDynamicGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

NiDynamicGeometryGroup* NiDynamicGeometryGroup::ms_pkGroup = 0;

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0077E6C0 XB1.2.1 0x825E3A80 PC1.2 0x008C0780 PC1.1 0x006E3850 PC1.0 0x006E39B0 XB1.0 ?.
NiDynamicGeometryGroup::NiDynamicGeometryGroup() throw() : m_uiNextIndex(0)
{
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077E7A0 XB1.2.1 0x825E3B80 PC1.2 0x008C0860 PC1.1 0x006E3520 PC1.0 0x006E3680 XB1.0 ?.
NiDynamicGeometryGroup::~NiDynamicGeometryGroup() throw()
{
    // Slightly different than Purge, since the chips are deleted.
    NiTMapIterator kPos = m_kSets.GetFirstPos();
    while (kPos)
    {
        unsigned int uiIndex;
        NiVBDynamicSet* pkSet;
        m_kSets.GetNext(kPos, uiIndex, pkSet);
        m_kSets.RemoveAt(uiIndex);

        delete pkSet;
    }

    kPos = m_kChips.GetFirstPos();
    while (kPos)
    {
        unsigned int uiIndex;
        NiVBChip* pkChip;
        m_kChips.GetNext(kPos, uiIndex, pkChip);
        m_kChips.RemoveAt(uiIndex);

        pkChip->SetVB(NULL);
        delete pkChip;
    }

    assert(m_kMultiStreamSets.GetAllocatedSize() == 
        m_kMultiStreamChips.GetAllocatedSize());
    for (unsigned int i = 0; i < m_kMultiStreamSets.GetAllocatedSize(); i++)
    {
        NiVBDynamicSet* pkSet = m_kMultiStreamSets.RemoveAt(i);
        delete pkSet;

        NiVBChip* pkChip = m_kMultiStreamChips.RemoveAt(i);
        pkChip->SetVB(NULL);
        delete pkChip;
    }

    if (this == ms_pkGroup)
    {
        ms_pkGroup = NULL;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077E130 XB1.2.1 0x825E3430 PC1.2 0x008C01F0 PC1.1 0x006E2F60 PC1.0 0x006E30C0 XB1.0 ?.
void NiDynamicGeometryGroup::Purge()
{
    NiTMapIterator kPos = m_kSets.GetFirstPos();
    while (kPos)
    {
        unsigned int uiIndex;
        NiVBDynamicSet* pkSet;
        m_kSets.GetNext(kPos, uiIndex, pkSet);
        m_kSets.RemoveAt(uiIndex);

        delete pkSet;
    }

    kPos = m_kChips.GetFirstPos();
    while (kPos)
    {
        unsigned int uiIndex;
        NiVBChip* pkChip;
        m_kChips.GetNext(kPos, uiIndex, pkChip);

        pkChip->SetVB(NULL);
    }

    assert(m_kMultiStreamSets.GetAllocatedSize() == 
        m_kMultiStreamChips.GetAllocatedSize());
    for (unsigned int i = 0; i < m_kMultiStreamSets.GetAllocatedSize(); i++)
    {
        NiVBDynamicSet* pkSet = m_kMultiStreamSets.RemoveAt(i);
        delete pkSet;

        NiVBChip* pkChip = m_kMultiStreamChips.GetAt(i);
        pkChip->SetVB(NULL);
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
// FUNCTION PC1.2.1 0x0077EA10 XB1.2.1 0x825E3F30 PC1.2 0x008C0AD0 PC1.1 0x006E3950 PC1.0 0x006E3AB0 XB1.0 ?.
NiGeometryGroup* NiDynamicGeometryGroup::Create()
{
    if (ms_pkGroup == NULL)
    {
        ms_pkGroup = new NiDynamicGeometryGroup();
    }

    return ms_pkGroup;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077DF80 XB1.2.1 ? PC1.2 0x008BFFD0 PC1.1 0x006E2DC0 PC1.0 0x006E2E70 XB1.0 ?.
void NiDynamicGeometryGroup::AddObject(NiScreenTexture* pkScreenTexture)
{
    if (pkScreenTexture->GetRendererData())
        return;

    NiGeometryBufferData* buffer = new NiGeometryBufferData;
    buffer->SetType(D3DPT_TRIANGLELIST);
    pkScreenTexture->SetRendererData(buffer);
    buffer->SetFlags(0x01400000);
    FinalizeBuffer(buffer);
    pkScreenTexture->MarkAsChanged(0xFFFF);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077E2D0 XB1.2.1 ? PC1.2 0x008C0390 PC1.1 0x006E3110 PC1.0 0x006E3270 XB1.0 ?.
void NiDynamicGeometryGroup::AddObject(NiGeometryData* pkData,
    NiSkinInstance*, NiSkinPartition::Partition* pkPartition)
{
    pkData->SetConsistency(NiGeometryData::VOLATILE);

    NiGeometryBufferData* buffer;
    if (pkPartition) {
        if (pkPartition->m_pkBuffData)
            return;

        buffer = new NiGeometryBufferData;
        buffer->SetType(pkPartition->m_usStrips != 0 ? D3DPT_TRIANGLESTRIP : D3DPT_TRIANGLELIST);
        pkPartition->m_pkBuffData = buffer;
    } else {
        if (pkData->GetRendererData())
            return;

        buffer = new NiGeometryBufferData;
        const NiRTTI* type = pkData->GetRTTI();
        bool bAssigned = false;
        while (type) {
            if (type == &NiTriShapeData::ms_RTTI) {
                buffer->SetType(D3DPT_TRIANGLELIST);
                bAssigned = true;
                break;
            }
            type = type->GetBaseRTTI();
        }
        if (!bAssigned && NiRTTI::IsObjectOfRTTIType(&NiTriStripsData::ms_RTTI, pkData))
            buffer->SetType(D3DPT_TRIANGLESTRIP);
        pkData->SetRendererData(buffer);
    }

    bool hasNormals = pkData->GetNormals() != 0;
    UInt32 textureSets = pkData->GetDataFlags() &
        NiGeometryData::TEXTURE_SET_MASK;
    UInt32 flags = 0;
    if (pkData->GetColors())
        flags |= 0x00400000;
    if (hasNormals)
        flags |= 0x00800000;
    flags |= textureSets << 24;
    buffer->SetFlags(flags);
    FinalizeBuffer(buffer);
    pkData->MarkAsChanged(0x0FFF);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiGeometryGroup::RemoveObject -> RemoveBuffer; RemoveAllVBChips -> ClearVBChips; NULL -> 0).
// FUNCTION PC1.2.1 0x0077DFD0 XB1.2.1 0x825E3890 PC1.2 0x008C0020 PC1.1 0x006E2E10 PC1.0 0x006E2EC0 XB1.0 ?.
void NiDynamicGeometryGroup::RemoveObject(NiScreenTexture* pkData)
{
    NiGeometryBufferData* pkBuffData = pkData->GetRendererData();
    if (!pkBuffData)
        return;

    RemoveBuffer(pkBuffData);
    pkBuffData->ClearVBChips();
    delete pkBuffData;
    pkData->SetRendererData(0);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiGeometryGroup::RemoveObject -> RemoveBuffer; RemoveAllVBChips -> ClearVBChips; NiDelete -> delete).
// FUNCTION PC1.2.1 0x0077DF30 XB1.2.1 0x825E3740 PC1.2 0x008BFF80 PC1.1 0x006E2D70 PC1.0 0x006E2E20 XB1.0 ?.
void NiDynamicGeometryGroup::RemoveObject(NiSkinPartition::Partition* pkPartition)
{
    NiGeometryBufferData* pkBuffData = 
        (NiGeometryBufferData*)pkPartition->m_pkBuffData;
    if (!pkBuffData)
        return;

    RemoveBuffer(pkBuffData);
    pkBuffData->ClearVBChips();
    delete pkBuffData;
    pkPartition->m_pkBuffData = NULL;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiGeometryGroup::RemoveObject -> RemoveBuffer; RemoveAllVBChips -> ClearVBChips; NiDelete -> delete).
// FUNCTION PC1.2.1 0x0077E3E0 XB1.2.1 0x825E36C8 PC1.2 0x008C04A0 PC1.1 0x006E3220 PC1.0 0x006E3380 XB1.0 ?.
void NiDynamicGeometryGroup::RemoveObject(NiGeometryData* pkData)
{
    NiGeometryBufferData* pkBuffData = 
        (NiGeometryBufferData*)pkData->GetRendererData();
    if (!pkBuffData)
        return;

    RemoveBuffer(pkBuffData);
    pkBuffData->ClearVBChips();
    delete pkBuffData;
    pkData->SetRendererData(NULL);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0077E020 XB1.2.1 0x825E3908 PC1.2 0x008C0070 PC1.1 0x006E2E60 PC1.0 0x006E2F10 XB1.0 ?.
void NiDynamicGeometryGroup::ReleaseChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream)
{
    NiVBChip* pkChip = pkBuffData->GetVBChip(uiStream);
    if (pkChip)
    {
        // Free buffer from chip if it exists
        if (pkChip->GetVB())
        {
            NiVBDynamicSet* pkSet = pkChip->GetDynamicSet();
            assert(pkSet);
            pkSet->FreeBufferSpace(pkChip->GetVB());
            pkChip->SetVB(NULL);
        }

        pkBuffData->RemoveVBChip(uiStream);
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0077E430 XB1.2.1 0x825E41A0 PC1.2 0x008C04F0 PC1.1 0x006E3270 PC1.0 0x006E33D0 XB1.0 ?.
NiVBChip* NiDynamicGeometryGroup::CreateChip(
    NiGeometryBufferData* pkBuffData, UInt32 uiStream)
{
    NiVBChip* pkChip = 0;
    UInt32 streamCount = pkBuffData->GetStreamCount();
    UInt32 fvf = pkBuffData->GetFVF();
    UInt32 stride = pkBuffData->GetVertexStride(uiStream);
    UInt32 size = pkBuffData->GetMaxVertCount() * stride;
    UInt32 offset = 0;
    UInt32 flags = 0;

    if (streamCount > 1) {
        if (m_kMultiStreamSets.GetAllocatedSize() < streamCount) {
            m_kMultiStreamSets.SetSize(streamCount);
            m_kMultiStreamChips.SetSize(streamCount);
        }
        assert(m_kMultiStreamSets.GetAllocatedSize() == 
            m_kMultiStreamChips.GetAllocatedSize());

        if (m_uiNextIndex >= m_kMultiStreamSets.GetAllocatedSize())
            m_uiNextIndex = 0;

        NiVBDynamicSet* pkSet = m_kMultiStreamSets.GetAt(m_uiNextIndex);
        if (pkSet == NULL)
        {
            pkSet = NiVBDynamicSet::Create(
                NiVBDynamicSet::DEFAULT_BLOCK_SIZE, m_pkD3DDevice, 0, 0);
            m_kMultiStreamSets.SetAt(m_uiNextIndex, pkSet);
        }

        D3DVertexBufferPtr pkVB = pkSet->AllocateBufferSpace(size, offset, flags,
            true, pkBuffData->GetSoftwareVP());
        pkChip = m_kMultiStreamChips.GetAt(m_uiNextIndex);
        if (!pkChip) {
            pkChip = NiVBChip::Create(0, pkVB, offset, size, 0);
            m_kMultiStreamChips.SetAt(m_uiNextIndex, pkChip);
        }
        else
        {
            pkChip->SetVB(pkVB);
            pkChip->SetOffset(offset);
            pkChip->SetSize(size);
        }
        pkChip->SetDynamicSet(pkSet);
        pkChip->SetLockFlags(flags);
        pkBuffData->SetBaseVertexIndex(0);
        ++m_uiNextIndex;
    } else {
        NiVBDynamicSet* pkSet = 0;
        UInt32 index = fvf ? fvf : 0x80000000 | stride;
        if (!m_kSets.GetAt(index, pkSet) || !pkSet) {
            pkSet = NiVBDynamicSet::Create(
                NiVBDynamicSet::DEFAULT_BLOCK_SIZE, m_pkD3DDevice, fvf, 0);
            m_kSets.SetAt(index, pkSet);
        }

        D3DVertexBufferPtr pkVB = pkSet->AllocateBufferSpace(size, offset, flags,
            false, pkBuffData->GetSoftwareVP());
        m_kChips.GetAt(index, pkChip);
        if (!pkChip) {
            pkChip = NiVBChip::Create(0, pkVB, offset, size, 0);
            m_kChips.SetAt(index, pkChip);
        } else {
            pkChip->SetVB(pkVB);
            pkChip->SetOffset(offset);
            pkChip->SetSize(size);
        }
        pkChip->SetDynamicSet(pkSet);
        pkChip->SetLockFlags(flags);
        pkBuffData->SetBaseVertexIndex(offset / stride);
    }
    return pkChip;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiDynamicGeometryGroup::IsDynamic()
{
    return true;
}

// FUNCTION PC1.2.1 0x0077EAC0 XB1.2.1 0x825E4428 PC1.2 0x008C0B80 PC1.1 0x006E3930 PC1.0 0x006E3A90 XB1.0 ?.

// FUNCTION PC1.2.1 0x0077EA40 XB1.2.1 ? PC1.2 0x008C0B00 PC1.1 0x006E37D0 PC1.0 0x006E3930 XB1.0 ?.
template class NiTPointerMap<unsigned int,NiVBDynamicSet *>;

// FUNCTION PC1.2.1 0x0077EA80 XB1.2.1 ? PC1.2 0x008C0B40 PC1.1 0x006E3810 PC1.0 0x006E3970 XB1.0 ?.
template class NiTPointerMap<unsigned int,NiVBChip *>;

// FUNCTION PC1.2.1 0x0077E690 XB1.2.1 0x825E3A08 PC1.2 0x008C0750 PC1.1 0x006E34E0 PC1.0 0x006E3640 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, NiVBChip * >;

// FUNCTION PC1.2.1 0x0077E660 XB1.2.1 ? PC1.2 0x008C0720 PC1.1 0x006E34A0 PC1.0 0x006E3600 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, NiVBDynamicSet * >;

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x004BFD40 XB1.2.1 0x821F33C0 PC1.2 0x004BFC20 PC1.1 0x004B7640 PC1.0 0x004B7790 XB1.0 ?.

// FUNCTION PC1.2.1 0x0077E070 XB1.2.1 ? PC1.2 0x008C00C0 PC1.1 0x006E2EB0 PC1.0 0x006E3010 XB1.0 ?.
template class NiTArray<NiVBDynamicSet * >;

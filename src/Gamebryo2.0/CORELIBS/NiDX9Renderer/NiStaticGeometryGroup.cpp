// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiStaticGeometryGroup.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiStaticGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"

// FUNCTION PC1.2.1 0x0077DC80 XB1.2.1 0x825E2C38 PC1.2 0x008BFC10 PC1.1 0x006E2B30 PC1.0 0x006E2B50 XB1.0 ?.
NiStaticGeometryGroup::NiStaticGeometryGroup() throw()
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiStaticGeometryGroup::~NiStaticGeometryGroup() throw()
{
    Purge();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0077D980 XB1.2.1 0x825E2868 PC1.2 0x008BFA00 PC1.1 0x006E27B0 PC1.0 0x006E2800 XB1.0 ?.
void NiStaticGeometryGroup::Purge()
{
    NiTMapIterator kPos = m_kSets.GetFirstPos();
    while (kPos)
    {
        unsigned int uiFVF;
        NiVBSet* pkSet;
        m_kSets.GetNext(kPos, uiFVF, pkSet);
        m_kSets.RemoveAt(uiFVF);

        delete pkSet;
    }
}

// Name src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
// FUNCTION PC1.2.1 0x0077DD20 XB1.2.1 0x825E2FF0 PC1.2 0x008BFCB0 PC1.1 0x006E2B90 PC1.0 0x006E2BB0 XB1.0 ?.
NiGeometryGroup* NiStaticGeometryGroup::Create()
{
    NiStaticGeometryGroup* pkGroup = new NiStaticGeometryGroup();

    return pkGroup;
}

// Name & locals src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077D7D0 XB1.2.1 0x825E3188 PC1.2 0x008BF850 PC1.1 0x006E2610 PC1.0 0x006E2680 XB1.0 ?.
void NiStaticGeometryGroup::AddObject(NiScreenTexture* pkScreenTexture)
{
    if (pkScreenTexture->GetRendererData())
        return;

    NiGeometryBufferData* pkBuffData = new NiGeometryBufferData;
    pkBuffData->SetType(D3DPT_TRIANGLELIST);
    pkBuffData->SetFlags(0x01400000);
    FinalizeBuffer(pkBuffData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; NIASSERT -> assert; NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0077DB20 XB1.2.1 ? PC1.2 0x008BFAB0 PC1.1 0x006E2970 PC1.0 0x006E2990 XB1.0 ?.
NiVBChip* NiStaticGeometryGroup::CreateChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream)
{
    NiVBSet* pkSet = NULL;

    unsigned int uiIndex = pkBuffData->GetFVF();
    unsigned int uiStride = pkBuffData->GetVertexStride(uiStream);
    if (uiIndex == 0)
    {
        uiIndex = INDEX_MASK_STRIDE | uiStride;
    }

    unsigned int uiFlags = 0;

    if (pkBuffData->GetSoftwareVP())
    {
        uiIndex |= INDEX_MASK_SOFTWAREVP;
        uiFlags |= NiVBSet::NIVBSET_FLAG_SOFTWAREVP;
    }

    if (!m_kSets.GetAt(uiIndex, pkSet) || pkSet == NULL)
    {
        pkSet = NiVBSet::Create(NiVBSet::NIVBSET_DEF_BLOCKSIZE, 
            m_pkD3DDevice, uiIndex, uiFlags, /*index*/0);
        m_kSets.SetAt(uiIndex, pkSet);
    }

    unsigned int uiNumStreams = pkBuffData->GetStreamCount();
    assert(uiStream < uiNumStreams);

    NiVBChip* pkChip = pkSet->AllocateChip(pkBuffData->GetMaxVertCount() *
        uiStride, (uiNumStreams > 1));

    // Fill in offset value in pkBuffData
    assert(uiNumStreams == 1 || pkChip->GetOffset() == 0);
    assert(pkChip->GetOffset() % uiStride == 0);
    pkBuffData->SetBaseVertexIndex(pkChip->GetOffset() / uiStride);

    return pkChip;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x0077D840 XB1.2.1 0x825E2A50 PC1.2 0x008BF8C0 PC1.1 0x006E2680 PC1.0 0x006E26C0 XB1.0 ?.
void NiStaticGeometryGroup::ReleaseChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream)
{
    NiVBChip* pkChip = pkBuffData->GetVBChip(uiStream);
    if (pkChip)
    {
        if (pkChip->GetVB())
        {

            NiVBBlock* pkBlock = pkChip->GetBlock();
            assert(pkBlock && pkBlock->GetSet());

            pkBlock->GetSet()->FreeChip(pkBlock->GetIndex(), 
                pkChip->GetIndex());
        }
        pkBuffData->RemoveVBChip(uiStream);
    }
}

// FUNCTION PC1.2.1 0x0077DC20 XB1.2.1 ? PC1.2 0x008BFBB0 PC1.1 0x006E2A90 PC1.0 0x006E2AB0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0077DCE0 XB1.2.1 ? PC1.2 0x008BFC70 PC1.1 0x006E2AF0 PC1.0 0x006E2B10 XB1.0 ?.

// FUNCTION PC1.2.1 0x0077DBF0 XB1.2.1 0x825E2B68 PC1.2 0x008BFB80 PC1.1 0x006E2A50 PC1.0 0x006E2A70 XB1.0 ?.

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiGeometryGroup::RemoveObject -> RemoveBuffer; NULL -> 0).
// FUNCTION PC1.2.1 0x0077D810 XB1.2.1 0x825E3258 PC1.2 0x008BF890 PC1.1 0x006E2650 PC1.0 F0x006E2C50 XB1.0 ?.
void NiStaticGeometryGroup::RemoveObject(NiScreenTexture* pkData)
{
    NiGeometryBufferData* pkBuffData = pkData->GetRendererData();
    if (!pkBuffData)
        return;

    RemoveBuffer(pkBuffData);
    delete pkBuffData;
    pkData->SetRendererData(0);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiGeometryGroup::RemoveObject -> RemoveBuffer; NiDelete -> delete).
// FUNCTION PC1.2.1 0x0077DD40 XB1.2.1 0x825E3038 PC1.2 0x008BF820 PC1.1 0x006E25E0 PC1.0 0x006E2BD0 XB1.0 ?.
void NiStaticGeometryGroup::RemoveObject(NiSkinPartition::Partition* pkPartition)
{
    NiGeometryBufferData* pkBuffData = 
        (NiGeometryBufferData*)pkPartition->m_pkBuffData;
    if (!pkBuffData)
        return;

    RemoveBuffer(pkBuffData);
    delete pkBuffData;
    pkPartition->m_pkBuffData = NULL;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiGeometryGroup::RemoveObject -> RemoveBuffer; NiDelete -> delete).
// FUNCTION PC1.2.1 0x0077DAF0 XB1.2.1 0x825E2930 PC1.2 0x008BFA80 PC1.1 0x006E2940 PC1.0 F0x006E2D00 XB1.0 ?.
void NiStaticGeometryGroup::RemoveObject(NiGeometryData* pkData)
{
    NiGeometryBufferData* pkBuffData = 
        (NiGeometryBufferData*)pkData->GetRendererData();
    if (!pkBuffData)
        return;

    RemoveBuffer(pkBuffData);
    delete pkBuffData;
    pkData->SetRendererData(NULL);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077DA00 XB1.2.1 ? PC1.2 F0x008BFDA0 PC1.1 0x006E2840 PC1.0 0x006E2890 XB1.0 ?.
void NiStaticGeometryGroup::AddObject(NiGeometryData* pkData, NiSkinInstance*, NiSkinPartition::Partition* pkPartition) {
    NiGeometryBufferData* buffer;
    if (pkPartition)
    {
        if (pkPartition->m_pkBuffData)
            return;

        buffer = new NiGeometryBufferData;
        buffer->SetType(pkPartition->m_usStrips != 0 ? D3DPT_TRIANGLESTRIP : D3DPT_TRIANGLELIST);
        pkPartition->m_pkBuffData = buffer;
    }
    else
    {
        if (pkData->GetRendererData())
            return;

        buffer = new NiGeometryBufferData;
        const NiRTTI* type = pkData->GetRTTI();
        bool bAssigned = false;
        while (type)
        {
            if (type == &NiTriShapeData::ms_RTTI)
            {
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
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 0x006E2710 XB1.0 ?.
bool NiStaticGeometryGroup::IsDynamic(void)
{
    return false;
}

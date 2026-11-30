// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiUnsharedGeometryGroup.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiUnsharedGeometryGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"

NiUnsharedGeometryGroup* NiUnsharedGeometryGroup::ms_pkGroup = 0;

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiUnsharedGeometryGroup::~NiUnsharedGeometryGroup() throw()
{
    Purge();
    if (this == ms_pkGroup)
        ms_pkGroup = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0060D0A0 XB1.2.1 ? PC1.2 0x009569D0 PC1.1 F0x005287E0 PC1.0 0x00463110 XB1.0 ?.
void NiUnsharedGeometryGroup::Purge()
{
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiNew -> new).
// FUNCTION PC1.2.1 0x0077DE00 XB1.2.1 0x825E3110 PC1.2 0x008BFD60 PC1.1 0x006E2C40 PC1.0 0x006E2CC0 XB1.0 ?.
NiGeometryGroup* NiUnsharedGeometryGroup::Create()
{
    if (ms_pkGroup == NULL)
    {
        ms_pkGroup = new NiUnsharedGeometryGroup();
    }

    return ms_pkGroup;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0077DD70 XB1.2.1 ? PC1.2 0x008BFCD0 PC1.1 0x006E2BB0 PC1.0 0x006E2C00 XB1.0 ?.
void NiUnsharedGeometryGroup::AddObject(NiScreenTexture* pkScreenTexture)
{
    if (pkScreenTexture->GetRendererData())
        return;

    NiGeometryBufferData* buffer = new NiGeometryBufferData;
    buffer->SetType(D3DPT_TRIANGLELIST);
    pkScreenTexture->SetRendererData(buffer);
    buffer->SetFlags(0x01400000);
    FinalizeBuffer(buffer);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; -NIMETRICS_DX9RENDERER_AGGREGATEVALUE; VERTEX_BUFFER_SIZE,uiBufferSize -> (void)0).
// FUNCTION PC1.2.1 0x0077DE40 XB1.2.1 0x825E32B8 PC1.2 0x008BFE90 PC1.1 0x006E2C80 PC1.0 0x006E2D30 XB1.0 ?.
NiVBChip* NiUnsharedGeometryGroup::CreateChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream)
{
    // Create new NiVBChip for each object - no blocks or sets
    unsigned int uiBufferSize = pkBuffData->GetMaxVertCount() * 
        pkBuffData->GetVertexStride(uiStream);

    D3DVertexBufferPtr pkVB;

    unsigned int uiUsage = D3DUSAGE_WRITEONLY;
    if (pkBuffData->GetSoftwareVP())
        uiUsage |= D3DUSAGE_SOFTWAREPROCESSING;

    HRESULT eResult = m_pkD3DDevice->CreateVertexBuffer(
        uiBufferSize, uiUsage, pkBuffData->GetFVF(), 
        D3DPOOL_MANAGED, &pkVB, NULL);

    assert(SUCCEEDED(eResult));

    ((void)0);

    NiVBChip* pkChip = NiVBChip::Create(NULL, pkVB, 0, uiBufferSize, 0);

    return pkChip;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NiDelete -> delete).
// FUNCTION PC1.2.1 0x0077DEE0 XB1.2.1 ? PC1.2 0x008BFF30 PC1.1 0x006E2D20 PC1.0 0x006E2DD0 XB1.0 ?.
void NiUnsharedGeometryGroup::ReleaseChip(NiGeometryBufferData* pkBuffData, UInt32 uiStream)
{
    NiVBChip* pkChip = pkBuffData->GetVBChip(uiStream);
    if (pkChip)
    {
        if (pkChip->GetVB())
        {
            NiD3DRenderer::ReleaseVBResource(pkChip->GetVB());
        }
        pkBuffData->RemoveVBChip(uiStream);
        delete pkChip;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0069D990 XB1.2.1 ? PC1.2 0x004D9B30 PC1.1 0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool NiUnsharedGeometryGroup::IsDynamic()
{
    return false;
}

// FUNCTION PC1.2.1 0x0077DDC0 XB1.2.1 0x825E3098 PC1.2 0x008BFD20 PC1.1 0x006E2C00 PC1.0 0x006E2C80 XB1.0 ?.

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiGeometryGroup::RemoveObject -> RemoveBuffer; NULL -> 0).
// FUNCTION PC1.2.1 F0x0077D810 XB1.2.1 ? PC1.2 F0x008BF890 PC1.1 F0x006E2650 PC1.0 0x006E2C50 XB1.0 ?.
void NiUnsharedGeometryGroup::RemoveObject(NiScreenTexture* pkData)
{
    NiGeometryBufferData* pkBuffData = pkData->GetRendererData();
    if (!pkBuffData)
        return;

    RemoveBuffer(pkBuffData);
    delete pkBuffData;
    pkData->SetRendererData(0);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiGeometryGroup::RemoveObject -> RemoveBuffer; NULL -> 0).
// FUNCTION PC1.2.1 F0x0077DD40 XB1.2.1 ? PC1.2 F0x008BF820 PC1.1 F0x006E25E0 PC1.0 F0x006E2BD0 XB1.0 ?.
void NiUnsharedGeometryGroup::RemoveObject(NiSkinPartition::Partition* pkPartition)
{
    NiGeometryBufferData* pkBuffData = pkPartition->m_pkBuffData;
    if (!pkBuffData)
        return;

    RemoveBuffer(pkBuffData);
    delete pkBuffData;
    pkPartition->m_pkBuffData = 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0077DAF0 XB1.2.1 ? PC1.2 F0x008BFA80 PC1.1 F0x006E2940 PC1.0 0x006E2D00 XB1.0 ?.
void NiUnsharedGeometryGroup::RemoveObject(NiGeometryData* pkData)
{
    NiGeometryBufferData* pkBuffData = static_cast<NiGeometryBufferData*>(
        pkData->GetRendererData());
    if (!pkBuffData)
        return;

    RemoveBuffer(pkBuffData);
    delete pkBuffData;
    pkData->SetRendererData(0);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0077DA00 XB1.2.1 ? PC1.2 0x008BFDA0 PC1.1 F0x006E2840 PC1.0 F0x006E2890 XB1.0 ?.
void NiUnsharedGeometryGroup::AddObject(NiGeometryData* data, NiSkinInstance*, NiSkinPartition::Partition* partition) {
    NiGeometryBufferData* buffer;
    if (partition)
    {
        if (partition->m_pkBuffData)
            return;

        buffer = new NiGeometryBufferData;
        buffer->SetType(partition->m_usStrips != 0 ? D3DPT_TRIANGLESTRIP : D3DPT_TRIANGLELIST);
        partition->m_pkBuffData = buffer;
    }
    else
    {
        if (data->GetRendererData())
            return;

        buffer = new NiGeometryBufferData;
        const NiRTTI* type = data->GetRTTI();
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
        if (!bAssigned && NiRTTI::IsObjectOfRTTIType(&NiTriStripsData::ms_RTTI, data))
            buffer->SetType(D3DPT_TRIANGLESTRIP);
        data->SetRendererData(buffer);
    }

    bool hasNormals = data->GetNormals() != 0;
    UInt32 textureSets = data->GetDataFlags() &
        NiGeometryData::TEXTURE_SET_MASK;
    UInt32 flags = 0;
    if (data->GetColors())
        flags |= 0x00400000;
    if (hasNormals)
        flags |= 0x00800000;
    flags |= textureSets << 24;
    buffer->SetFlags(flags);
    FinalizeBuffer(buffer);
}

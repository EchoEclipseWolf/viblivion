// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9ShaderDeclaration.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9IBManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9VBManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiGeometryBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// GLOBAL PC1.2.1 0x00B29858 XB1.2.1 ? PC1.2 0x00B29E40 PC1.1 0x00AE43C0 PC1.0 0x00ACEDB0 XB1.0 ?. Name src: inferred
UInt32 g_auiDeclarationTypeMap[18] =
{
    D3DDECLTYPE_FLOAT1,
    D3DDECLTYPE_FLOAT2,
    D3DDECLTYPE_FLOAT3,
    D3DDECLTYPE_FLOAT4,
    D3DDECLTYPE_D3DCOLOR,
    D3DDECLTYPE_UBYTE4,
    D3DDECLTYPE_SHORT2,
    D3DDECLTYPE_SHORT4,
    D3DDECLTYPE_UBYTE4N,
    D3DDECLTYPE_SHORT2N,
    D3DDECLTYPE_SHORT4N,
    D3DDECLTYPE_USHORT2N,
    D3DDECLTYPE_USHORT4N,
    D3DDECLTYPE_UDEC3,
    D3DDECLTYPE_DEC3N,
    D3DDECLTYPE_FLOAT16_2,
    D3DDECLTYPE_FLOAT16_4,
    D3DDECLTYPE_FLOAT1,
};

// GLOBAL PC1.2.1 0x00B2983C XB1.2.1 ? PC1.2 0x00B29E24 PC1.1 0x00AE4408 PC1.0 0x00ACEDF8 XB1.0 ?. Name src: inferred
UInt32 g_auiDeclarationMethodMap[7] =
{
    D3DDECLMETHOD_DEFAULT,
    D3DDECLMETHOD_PARTIALU,
    D3DDECLMETHOD_PARTIALV,
    D3DDECLMETHOD_CROSSUV,
    D3DDECLMETHOD_UV,
    D3DDECLMETHOD_LOOKUP,
    D3DDECLMETHOD_LOOKUPPRESAMPLED,
};

// GLOBAL PC1.2.1 0x00B298A0 XB1.2.1 ? PC1.2 0x00B29E88 PC1.1 0x00AE4424 PC1.0 0x00ACEE14 XB1.0 ?. Name src: inferred
UInt32 g_auiDeclarationUsageMap[14] =
{
    D3DDECLUSAGE_POSITION,
    D3DDECLUSAGE_BLENDWEIGHT,
    D3DDECLUSAGE_BLENDINDICES,
    D3DDECLUSAGE_NORMAL,
    D3DDECLUSAGE_PSIZE,
    D3DDECLUSAGE_TEXCOORD,
    D3DDECLUSAGE_TANGENT,
    D3DDECLUSAGE_BINORMAL,
    D3DDECLUSAGE_TESSFACTOR,
    D3DDECLUSAGE_POSITIONT,
    D3DDECLUSAGE_COLOR,
    D3DDECLUSAGE_FOG,
    D3DDECLUSAGE_DEPTH,
    D3DDECLUSAGE_SAMPLE,
};

// GLOBAL PC1.2.1 0x00B42708 XB1.2.1 ? PC1.2 0x00BA3A88 PC1.1 0x00B00D28 PC1.0 0x00AE70A8 XB1.0 ?. Name src: inferred
UInt32 g_auiDeclarationTypeSizes[18];

typedef NiD3DShaderDeclaration::PackingParameters NiDeclarationPackingParameters;

// FUNCTION PC1.2.1 0x0076F520 XB1.2.1 ? PC1.2 0x008A8300 PC1.1 0x006D4120 PC1.0 0x006D41D0 XB1.0 ?.
NiD3DShaderDeclaration::NiPackerEntry::NiPackerEntry()
{
    m_uiShaderParameterType = 0x11;
    m_kPackFunctions.RemoveAll();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0076F590 XB1.2.1 ? PC1.2 0x008A8370 PC1.1 0x006D4190 PC1.0 0x006D4240 XB1.0 ?.
UInt32 NiDX9ShaderDeclaration::PackGeometryEntry(UInt16 count,
    NiGeometryData* data, NiSkinInstance*,
    NiSkinPartition::Partition* partition, Entry* entry, UInt32 stride,
    UInt8* output)
{
    NiDeclarationPackingParameters parameters;
    parameters.m_usCount = count;
    parameters.m_uiOutStride = stride;
    parameters.m_pvOutData = output;

    switch (entry->m_eType)
    {
    case 0x11:
        return 0;
    }

    parameters.m_uiOutSize = g_auiDeclarationTypeSizes[entry->m_eType];
    NiD3DShaderDeclaration::NiPackerEntry* packerEntry =
        NiD3DShaderDeclaration::ms_pkPackFunctions->GetAt(entry->m_eType);
    if (!packerEntry)
        return 0;

    NiAdditionalGeometryData* extraData = data->GetAdditionalGeometryData();
    UInt32 dataType;
    switch (entry->m_eInput)
    {
    case -1:
        return 0;
    case 0:
        parameters.m_pvInData = data->GetVertices();
        parameters.m_uiInStride = parameters.m_uiInSize = sizeof(NiPoint3);
        dataType = 3;
        break;
    case 3:
        parameters.m_pvInData = data->GetNormals();
        parameters.m_uiInStride = parameters.m_uiInSize = sizeof(NiPoint3);
        dataType = 3;
        break;
    case 1:
        if (!partition)
            return 0;
        switch (partition->m_usBonesPerVertex)
        {
        case 1:
            dataType = 1;
            parameters.m_uiInStride = parameters.m_uiInSize = sizeof(float);
            break;
        case 2:
            dataType = 2;
            parameters.m_uiInStride = parameters.m_uiInSize = sizeof(float) * 2;
            break;
        case 3:
            dataType = 3;
            parameters.m_uiInStride = parameters.m_uiInSize = sizeof(float) * 3;
            break;
        case 4:
            dataType = 3;
            parameters.m_uiInSize = sizeof(float) * 3;
            parameters.m_uiInStride = sizeof(float) * 4;
            break;
        }
        parameters.m_pvInData = partition->m_pfWeights;
        break;
    case 2:
        if (!partition || !partition->m_pucBonePalette)
            return 0;
        switch (partition->m_usBonesPerVertex)
        {
        case 1:
            dataType = 0x19;
            parameters.m_uiInStride = parameters.m_uiInSize = 1;
            break;
        case 2:
            dataType = 0x1A;
            parameters.m_uiInStride = parameters.m_uiInSize = 2;
            break;
        case 3:
            dataType = 0x1B;
            parameters.m_uiInStride = parameters.m_uiInSize = 3;
            break;
        case 4:
            dataType = 0x1C;
            parameters.m_uiInStride = parameters.m_uiInSize = 4;
            break;
        }
        parameters.m_pvInData = partition->m_pucBonePalette;
        break;
    case 4:
        parameters.m_pvInData = data->GetColors();
        parameters.m_uiInStride = parameters.m_uiInSize = sizeof(NiColorA);
        dataType = 4;
        break;
    case 5: case 6: case 7: case 8:
    case 9: case 10: case 11: case 12:
        parameters.m_pvInData = data->GetTextureSet(entry->m_eInput - 5);
        parameters.m_uiInStride = parameters.m_uiInSize = sizeof(NiPoint2);
        dataType = 2;
        break;
    case 14:
        parameters.m_pvInData = data->GetNormals() + data->GetVertexCount();
        parameters.m_uiInStride = parameters.m_uiInSize = sizeof(NiPoint3);
        dataType = 3;
        break;
    case 13:
        parameters.m_pvInData = data->GetNormals() +
            2 * data->GetVertexCount();
        parameters.m_uiInStride = parameters.m_uiInSize = sizeof(NiPoint3);
        dataType = 3;
        break;
    default:
        if (entry->m_eInput & 0x80000000)
        {
            UInt16 extraCount;
            UInt32 totalSize;
            UInt8* extraBytes;
            UInt32 stream = entry->m_eInput & 0x7FFFFFFF;
            if (extraData->GetDataStream(stream,
                extraBytes, dataType, extraCount, totalSize,
                parameters.m_uiInSize, parameters.m_uiInStride))
            {
                parameters.m_pvInData = extraBytes;
            }
            else
            {
                parameters.m_pvInData = 0;
                dataType = 0;
                parameters.m_uiInSize = 0;
                parameters.m_uiInStride = 0;
            }
        }
        break;
    }

    NiD3DShaderDeclaration::Packer packer = packerEntry->m_kPackFunctions.GetAt(dataType);
    if (!packer)
        return 0;

    parameters.m_pusVertexMap = 0;
    if (partition && entry->m_eInput != 1 && entry->m_eInput != 2)
        parameters.m_pusVertexMap = partition->m_pusVertexMap;
    parameters.m_ePackType = entry->m_eType;
    parameters.m_uiDataType = dataType;
    if (!parameters.m_pvInData)
        return 0;
    return packer(parameters);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00770150 XB1.2.1 ? PC1.2 0x008A8F30 PC1.1 0x006D4D30 PC1.0 0x006D4DE0 XB1.0 ?.
UInt32 NiDX9ShaderDeclaration::PackEntry(const Entry* entry, UInt16 stream)
{
    m_pkElements[m_uiCurrDeclIndex].Stream = stream;
    m_pkElements[m_uiCurrDeclIndex].Offset =
            static_cast<UInt16>(entry->m_uiPackingOffset);
    m_pkElements[m_uiCurrDeclIndex].Type =
            static_cast<UInt8>(g_auiDeclarationTypeMap[entry->m_eType]);
    m_pkElements[m_uiCurrDeclIndex].Method =
            static_cast<UInt8>(g_auiDeclarationMethodMap[entry->m_eTesselator]);
    m_pkElements[m_uiCurrDeclIndex].Usage =
            static_cast<UInt8>(g_auiDeclarationUsageMap[entry->m_eUsage]);
    m_pkElements[m_uiCurrDeclIndex].UsageIndex =
            static_cast<UInt8>(entry->m_uiUsageIndex);
    ++m_uiCurrDeclIndex;
    if (entry->m_eType >= 0x12)
        return 0;
    return g_auiDeclarationTypeSizes[entry->m_eType];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076FC40 XB1.2.1 ? PC1.2 0x008A8A20 PC1.1 0x006D4840 PC1.0 0x006D48F0 XB1.0 ?.
bool NiDX9ShaderDeclaration::SetEntry(UInt32 stream, UInt32 entry,
    UInt32, UInt32 type, UInt32 method, UInt32 unknown14, UInt32 unknown18,
    UInt32 usageIndex)
{
    if (entry >= m_uiEntryCount)
        return false;
    if (stream >= m_uiStreamCount)
        return false;

    Entry& value = m_pkStreamEntries[stream].m_pkEntries[entry];
    if (value.m_eInput != static_cast<SInt32>(type) ||
        value.m_eType != static_cast<SInt32>(method) ||
        value.m_eUsage != static_cast<SInt32>(unknown14) ||
        value.m_uiUsageIndex != unknown18 ||
        value.m_eTesselator != static_cast<SInt32>(usageIndex))
    {
        value.m_eInput = type;
        value.m_eType = method;
        value.m_eUsage = unknown14;
        value.m_uiUsageIndex = unknown18;
        value.m_eTesselator = usageIndex;
        if (type == 1 && method != 0x10)
            value.m_eType = 2;
        m_bModified = true;
        if (m_pkD3DDeclaration)
        {
            m_pkD3DDeclaration->Release();
            m_pkD3DDeclaration = 0;
        }
    }

    return true;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076F9B0 XB1.2.1 0x825C8470 PC1.2 0x008A8790 PC1.1 0x006D45B0 PC1.0 0x006D4660 XB1.0 ?.
bool NiD3DShaderDeclaration::InitializePackingFunctions()
{
    if (ms_pkPackFunctions->GetSize() == 0x12)
        return true;
    g_auiDeclarationTypeSizes[0] = 4;
    g_auiDeclarationTypeSizes[1] = 8;
    g_auiDeclarationTypeSizes[2] = 12;
    g_auiDeclarationTypeSizes[3] = 16;
    g_auiDeclarationTypeSizes[4] = 4;
    g_auiDeclarationTypeSizes[5] = 4;
    g_auiDeclarationTypeSizes[6] = 4;
    g_auiDeclarationTypeSizes[7] = 8;
    g_auiDeclarationTypeSizes[8] = 4;
    g_auiDeclarationTypeSizes[9] = 4;
    g_auiDeclarationTypeSizes[10] = 8;
    g_auiDeclarationTypeSizes[11] = 4;
    g_auiDeclarationTypeSizes[12] = 8;
    g_auiDeclarationTypeSizes[13] = 4;
    g_auiDeclarationTypeSizes[14] = 4;
    g_auiDeclarationTypeSizes[15] = 4;
    g_auiDeclarationTypeSizes[16] = 8;
    for (UInt32 i = 0; i < 0x12; i++)
    {
        NiPackerEntry* pkPackEntry = new NiPackerEntry;
        pkPackEntry->m_uiShaderParameterType = i;
        pkPackEntry->m_kPackFunctions.SetSize(0x26);
        ms_pkPackFunctions->SetAtGrow(i, pkPackEntry);
    }
    for (UInt32 i = 0; i < 0x12; i++)
    {
        for (UInt32 j = 0; j < 0x21; j++)
            SetDefaultPackingFunction((ShaderParameterType)i, j);
    }
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076FB30 XB1.2.1 ? PC1.2 0x008A8910 PC1.1 0x006D4730 PC1.0 0x006D47E0 XB1.0 ?.
bool NiDX9ShaderDeclaration::SetEntry(UInt32 uiEntry, UInt32 uiRegister, UInt32 eInput, UInt32 eType, UInt32 uiStream)
{
    ShaderParameterUsage eUsage;
    unsigned int uiIndex = 0; 
    ShaderParameterTesselator eTess = SPTESS_DEFAULT;

    switch (eInput)
    {
    case SHADERPARAM_NI_POSITION:
        eUsage = SPUSAGE_POSITION;
        break;
    case SHADERPARAM_NI_BLENDWEIGHT:
        eUsage = SPUSAGE_BLENDWEIGHT;
        break;
    case SHADERPARAM_NI_BLENDINDICES:
        eUsage = SPUSAGE_BLENDINDICES;
        break;
    case D3DDECLUSAGE_NORMAL:
        eUsage = SPUSAGE_NORMAL;
        break;
    case SHADERPARAM_NI_COLOR:
        eUsage = SPUSAGE_COLOR;
        break;
    case SHADERPARAM_NI_TEXCOORD0:
        eUsage = SPUSAGE_TEXCOORD;
        break;
    case SHADERPARAM_NI_TEXCOORD1:
        eUsage = SPUSAGE_TEXCOORD;
        uiIndex = 1;
        break;
    case SHADERPARAM_NI_TEXCOORD2:
        eUsage = SPUSAGE_TEXCOORD;
        uiIndex = 2;
        break;
    case SHADERPARAM_NI_TEXCOORD3:
        eUsage = SPUSAGE_TEXCOORD;
        uiIndex = 3;
        break;
    case SHADERPARAM_NI_TEXCOORD4:
        eUsage = SPUSAGE_TEXCOORD;
        uiIndex = 4;
        break;
    case SHADERPARAM_NI_TEXCOORD5:
        eUsage = SPUSAGE_TEXCOORD;
        uiIndex = 5;
        break;
    case SHADERPARAM_NI_TEXCOORD6:
        eUsage = SPUSAGE_TEXCOORD;
        uiIndex = 6;
        break;
    case SHADERPARAM_NI_TEXCOORD7:
        eUsage = SPUSAGE_TEXCOORD;
        uiIndex = 7;
        break;
    case SHADERPARAM_NI_TANGENT:
        eUsage = SPUSAGE_TANGENT;
        break;
    case SHADERPARAM_NI_BINORMAL:
        eUsage = SPUSAGE_BINORMAL;
        break;
    default:
        if ((eInput & SHADERPARAM_SKIP_COUNT_MASK) != 0)
        {
            assert (!"DX9 does not allow skipping in vertex declarations");
        }
        else if ((eInput & SHADERPARAM_EXTRA_DATA_MASK) != 0)
        {
            assert (!"DX9 requires other SetEntry function for extra data");
        }
        else
        {
            assert (!"Unsupported ShaderParameter type - "
                "try other SetEntry function");
        }
        return false;
    }

    return SetEntry(uiStream, uiEntry, uiRegister, eInput, 
        eType, eUsage, uiIndex, eTess);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076FCF0 XB1.2.1 ? PC1.2 0x008A8AD0 PC1.1 0x006D48E0 PC1.0 0x006D4990 XB1.0 ?.
bool NiDX9ShaderDeclaration::RemoveEntry(UInt32 entry, UInt32 stream)
{
    if (entry >= m_uiEntryCount)
        return false;
    if (stream >= m_uiStreamCount)
        return false;
    Entry& value = m_pkStreamEntries[stream].m_pkEntries[entry];
    value.m_eInput = -1;
    value.m_eType = 0x11;
    m_bModified = true;
    if (m_pkD3DDeclaration)
    {
        m_pkD3DDeclaration->Release();
        m_pkD3DDeclaration = 0;
    }

    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076FD60 XB1.2.1 ? PC1.2 0x008A8B40 PC1.1 0x006D4940 PC1.0 0x006D49F0 XB1.0 ?.
bool NiDX9ShaderDeclaration::ClearAllEntries(UInt32 stream)
{
    if (stream >= m_uiStreamCount)
        return false;
    Stream* streamEntry = m_pkStreamEntries + stream;
    for (UInt32 entry = 0; entry < m_uiEntryCount; entry++)
    {
        Entry* value = &streamEntry->m_pkEntries[entry];
        value->m_eInput = -1;
        value->m_eType = 0x11;
    }
    m_bModified = true;
    if (m_pkD3DDeclaration)
    {
        m_pkD3DDeclaration->Release();
        m_pkD3DDeclaration = 0;
    }
    return true;
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (uiStream -> stream; uiStream -> stream).
// FUNCTION PC1.2.1 0x0076FDD0 XB1.2.1 ? PC1.2 0x008A8BB0 PC1.1 0x006D49B0 PC1.0 0x006D4A60 XB1.0 ?.
UInt32 NiDX9ShaderDeclaration::GetVertexStride(UInt32 stream)
{
    if (stream >= m_uiStreamCount)
        return 0;

    // Force an update, if one is required
    GetD3DDeclaration();
    return m_pkStreamEntries[stream].m_uiStride;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076FE00 XB1.2.1 ? PC1.2 0x008A8BE0 PC1.1 0x006D49E0 PC1.0 0x006D4A90 XB1.0 ?.
void NiDX9ShaderDeclaration::SetSoftwareVertexProcessing(bool bSoftwareVB)
{ m_bSoftwareVertexProcessing = bSoftwareVB; }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076FE10 XB1.2.1 ? PC1.2 0x008A8BF0 PC1.1 0x006D49F0 PC1.0 0x006D4AA0 XB1.0 ?.
bool NiDX9ShaderDeclaration::GetSoftwareVertexProcessing()
{ return m_bSoftwareVertexProcessing; }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076FE20 XB1.2.1 0x825D4170 PC1.2 0x008A8C00 PC1.1 0x006D4A00 PC1.0 0x006D4AB0 XB1.0 ?.
NiVBChip* NiDX9ShaderDeclaration::PackUntransformedVB(NiGeometryData* data,
    NiSkinInstance* skin, NiSkinPartition::Partition* pkPartition,
    UInt16 dirtyFlags, NiVBChip* oldChip, UInt32 streamIndex,
    void* lockedBuffer)
{
    UInt16 vertices;
    if (pkPartition)
        vertices = pkPartition->m_usVertices;
    else
        vertices = data->GetActiveVertexCount();

    if (!vertices)
        return oldChip;

    NiD3DVertexDeclaration hDeclaration = 0;
    UInt32 streamCount = 0;
    if (!GenerateVertexParameters(hDeclaration, streamCount))
        return 0;

    NiGeometryBufferData* pkBuffData = 0;
    if (pkPartition)
        pkBuffData = (NiGeometryBufferData*)pkPartition->m_pkBuffData;
    else
        pkBuffData = static_cast<NiGeometryBufferData*>(data->GetRendererData());

    pkBuffData->SetVertexDeclaration(hDeclaration);
    pkBuffData->SetVertexStride(streamIndex,
        m_pkStreamEntries[streamIndex].m_uiStride);

    if (m_pkRenderer->m_bSoftwareVertexProcessing)
        pkBuffData->SetSoftwareVP(GetSoftwareVertexProcessing());

    // get a buffer of the right type and size and lock it
    NiVBChip* pkVBChip = NULL;
    bool bUnlock = true;
    if (lockedBuffer)
    {
        pkVBChip = oldChip;
        bUnlock = false;

        assert(pkVBChip);
    }
    else
    {
        if (oldChip && oldChip->GetVB() &&
            data->GetConsistency() != NiGeometryData::VOLATILE)
        {
            D3DVERTEXBUFFER_DESC kVBDesc;
            static_cast<LPDIRECT3DVERTEXBUFFER9>(oldChip->GetVB())->GetDesc(
                &kVBDesc);
            if (kVBDesc.Format == D3DFMT_VERTEXDATA &&
                kVBDesc.Size >= vertices * GetVertexStride(streamIndex))
            {
                pkVBChip = oldChip;
            }
        }

        if (!pkVBChip)
        {
            if (!m_pkVBManager->AllocateBufferSpace(pkBuffData, streamIndex))
                return 0;
            pkVBChip = pkBuffData->GetVBChip(streamIndex);
            dirtyFlags = NiGeometryData::DIRTY_MASK;
        }

        lockedBuffer = m_pkVBManager->LockVB(pkVBChip->GetVB(),
            pkVBChip->GetOffset(), pkVBChip->GetSize(), pkVBChip->GetLockFlags());
    }

    UInt32 packedSize = 0;
    bool bSoftwareDeform = skin != 0 && pkPartition == 0;
    NiPoint3* pkPos = 0;
    NiPoint3* pkNorm = 0;
    NiPoint3* pkBinorm = 0;
    NiPoint3* pkTan = 0;
    Stream* pkStream = &m_pkStreamEntries[streamIndex];
    if (pkStream)
    {
        for (UInt32 entryIndex = 0; entryIndex < m_uiEntryCount; ++entryIndex)
        {
            Entry* entry = &pkStream->m_pkEntries[entryIndex];
            UInt8* output = static_cast<UInt8*>(lockedBuffer) +
                entry->m_uiPackingOffset;
            bool bPack = false;
            switch (entry->m_eInput)
            {
            case SHADERPARAM_NI_POSITION:
                if (dirtyFlags & NiGeometryData::VERTEX_MASK)
                {
                    assert(pkEntry->m_eType == SPTYPE_FLOAT3);
                    if (bSoftwareDeform)
                        pkPos = reinterpret_cast<NiPoint3*>(output);
                    else
                        bPack = true;
                }
                break;
            case SHADERPARAM_NI_NORMAL:
                if (dirtyFlags & NiGeometryData::NORMAL_MASK)
                {
                    assert(pkEntry->m_eType == SPTYPE_FLOAT3);
                    if (bSoftwareDeform)
                        pkNorm = reinterpret_cast<NiPoint3*>(output);
                    else
                        bPack = true;
                }
                break;
            case SHADERPARAM_NI_BINORMAL:
                if (dirtyFlags & NiGeometryData::NORMAL_MASK)
                {
                    assert(pkEntry->m_eType == SPTYPE_FLOAT3);
                    if (bSoftwareDeform)
                        pkBinorm = reinterpret_cast<NiPoint3*>(output);
                    else
                        bPack = true;
                }
                break;
            case SHADERPARAM_NI_TANGENT:
                if (dirtyFlags & NiGeometryData::NORMAL_MASK)
                {
                    assert(pkEntry->m_eType == SPTYPE_FLOAT3);
                    if (bSoftwareDeform)
                        pkTan = reinterpret_cast<NiPoint3*>(output);
                    else
                        bPack = true;
                }
                break;
            case SHADERPARAM_NI_COLOR:
                if (dirtyFlags & NiGeometryData::COLOR_MASK)
                    bPack = true;
                break;
            case 5: case 6: case 7: case 8:
            case 9: case 10: case 11: case 12:
                if (dirtyFlags & NiGeometryData::TEXTURE_MASK)
                    bPack = true;
                break;
            default:
                // Pack everything else
                bPack = true;
                break;
            }

            if (bPack)
            {
                packedSize += PackGeometryEntry(vertices, data, skin,
                    pkPartition, entry, pkStream->m_uiStride, output);
            }
            else
            {
                packedSize += g_auiDeclarationTypeSizes[entry->m_eType] *
                    vertices;
            }
        }
    }

    if (bSoftwareDeform)
    {
        skin->Deform(data->GetVertices(), data->GetNormals(),
            data->GetVertexCount(), pkPos, pkNorm, pkBinorm, pkTan,
            pkStream->m_uiStride);
    }

    if (packedSize != pkVBChip->GetSize())
    {
        //  This is an error case?
    }

    // unlock the buffer and return it
    if (bUnlock)
    {
        if (m_pkVBManager->UnlockVB(pkVBChip->GetVB()) == false)
            return NULL;
    }

    return pkVBChip;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00770120 XB1.2.1 ? PC1.2 0x008A8F00 PC1.1 0x006D4D00 PC1.0 0x006D4DB0 XB1.0 ?.
bool NiDX9ShaderDeclaration::GenerateVertexParameters(NiD3DVertexDeclaration& pkDeclaration, unsigned int& uiNumStreams)
{
    pkDeclaration = GetD3DDeclaration();
    uiNumStreams = m_uiStreamCount;

    return (pkDeclaration != NULL);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00771150 XB1.2.1 ? PC1.2 0x008A9F30 PC1.1 0x006D5E20 PC1.0 0x006D5ED0 XB1.0 ?.
NiD3DVertexDeclaration NiDX9ShaderDeclaration::GetD3DDeclaration()
{
    UInt32 needed = 0;
    UInt32 streamIndex;
    UInt32 entryIndex;
    Stream* pkStream;
    Entry* pkEntry;

    if (!m_bModified)
        return m_pkD3DDeclaration;

    if (m_pkD3DDeclaration)
    {
        m_pkD3DDeclaration->Release();
        m_pkD3DDeclaration = 0;
    }

    for (streamIndex = 0; streamIndex < m_uiStreamCount; ++streamIndex)
    {
        pkStream = &m_pkStreamEntries[streamIndex];
        if (pkStream)
        {
            pkStream->m_bActive = false;
            for (entryIndex = 0; entryIndex < m_uiEntryCount; ++entryIndex)
            {
                pkEntry = &pkStream->m_pkEntries[entryIndex];
                if (pkEntry->m_eInput != -1 && pkEntry->m_eType != 0x11)
                {
                    ++needed;
                    pkStream->m_bActive = true;
                }
            }
        }
    }

    if (needed > 0)
        ++needed;

    if (m_uiDeclSize < needed)
    {
        delete[] m_pkElements;
        m_pkElements = 0;
    }

    if (!needed)
    {
        m_uiDeclSize = 0;
        return NULL;
    }

    //  Do we need to allocate?
    if (m_pkElements == 0)
    {
        m_uiDeclSize = needed;
        m_pkElements = new D3DVERTEXELEMENT9[m_uiDeclSize];
    }

    m_uiCurrDeclIndex = 0;
    for (streamIndex = 0; streamIndex < m_uiStreamCount; ++streamIndex)
    {
        pkStream = &m_pkStreamEntries[streamIndex];
        if (pkStream->m_bActive)
        {
            UInt32 offset = 0;
            UInt32 newOffset;
            for (entryIndex = 0; entryIndex < m_uiEntryCount; ++entryIndex)
            {
                pkEntry = &pkStream->m_pkEntries[entryIndex];
                if (pkEntry->m_eInput != -1 && pkEntry->m_eType != 0x11)
                {
                    pkEntry->m_uiPackingOffset = offset;
                    newOffset = PackEntry(pkEntry, static_cast<UInt16>(streamIndex));
                    offset += newOffset;
                }
            }
            pkStream->m_uiStride = offset;
        }
    }

    const D3DVERTEXELEMENT9 akEnd[] = {D3DDECL_END()};
    m_pkElements[m_uiCurrDeclIndex].Stream = akEnd[0].Stream;
    m_pkElements[m_uiCurrDeclIndex].Offset = akEnd[0].Offset;
    m_pkElements[m_uiCurrDeclIndex].Type = akEnd[0].Type;
    m_pkElements[m_uiCurrDeclIndex].Method = akEnd[0].Method;
    m_pkElements[m_uiCurrDeclIndex].Usage = akEnd[0].Usage;
    m_pkElements[m_uiCurrDeclIndex].UsageIndex = akEnd[0].UsageIndex;

    SInt32 result = m_pkD3DDevice->CreateVertexDeclaration(
        m_pkElements,
        &m_pkD3DDeclaration);
    if (result < 0)
        return 0;

    m_bModified = false;
    return m_pkD3DDeclaration;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00771090 XB1.2.1 0x825C5C98 PC1.2 0x008A9E70 PC1.1 0x006D5D60 PC1.0 0x006D5E10 XB1.0 ?.
NiDX9ShaderDeclaration* NiDX9ShaderDeclaration::Create(NiDX9Renderer* renderer,
    UInt32 maxStreamEntryCount, UInt32 streamCount)
{
    if (streamCount > renderer->m_uiMaxStreams)
        return 0;
    void* memory = FormHeap_Allocate(sizeof(NiDX9ShaderDeclaration));
    NiDX9ShaderDeclaration* pkShaderDeclaration = memory ? new (memory) NiDX9ShaderDeclaration : 0;
    if (pkShaderDeclaration)
    {
        if (pkShaderDeclaration->Initialize(renderer, maxStreamEntryCount, streamCount) == false)
        {
            delete pkShaderDeclaration;
            pkShaderDeclaration = 0;
        }
    }

    return pkShaderDeclaration;
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076F900 XB1.2.1 ? PC1.2 0x008A86E0 PC1.1 0x006D4500 PC1.0 0x006D45B0 XB1.0 ?.
void NiD3DShaderDeclaration::_SDMShutdown()
{
    for (unsigned int i = 0; i < ms_pkPackFunctions->GetSize(); i++)
    {
        delete ms_pkPackFunctions->GetAt(i);
    }
    ms_pkPackFunctions->RemoveAll();
    delete ms_pkPackFunctions;
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0076FAC0 XB1.2.1 0x825C89D0 PC1.2 0x008A88A0 PC1.1 0x006D46C0 PC1.0 0x006D4770 XB1.0 ?.
void NiD3DShaderDeclaration::_SDMInit()
{
    ms_pkPackFunctions = new NiTArray<NiPackerEntry*>;

    InitializePackingFunctions();
}

// FUNCTION PC1.2.1 0x0076FB00 XB1.2.1 ? PC1.2 0x008A88E0 PC1.1 0x006D4700 PC1.0 0x006D47B0 XB1.0 ?.
NiD3DShaderDeclaration::Entry::Entry() throw()
    : m_uiRegister(0), m_uiPackingOffset(0), m_eInput(-1), m_eType(0x11),
      m_eTesselator(0), m_eUsage(0), m_uiUsageIndex(0)
{
}

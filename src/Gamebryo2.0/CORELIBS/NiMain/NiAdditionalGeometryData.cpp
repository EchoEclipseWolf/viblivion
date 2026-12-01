// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>

// INIT PC1.2.1 0x00A0A0C0 XB1.2.1 ? PC1.2 0x00A060D0 PC1.1 0x009DD920 PC1.0 0x009CC2D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD90 XB1.2.1 0x82A8570C PC1.2 0x00BA4C90 PC1.1 0x00B630F0 PC1.0 0x00B49470 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiAdditionalGeometryData, NiObject);

#define MAX_STREAM_COMP_ARRAY_SIZE 32

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00726F90 XB1.2.1 0x8261F420 PC1.2 0x008F28C0 PC1.1 0x00746450 PC1.0 0x00746540 XB1.0 ?.
void NiAdditionalGeometryData::NiAGDDataStream::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    switch(m_uiType)
    {
        case AGD_NITYPE_INVALID: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_INVALID"));
            break;   
        case AGD_NITYPE_FLOAT1: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_FLOAT1"));
            break;   
        case AGD_NITYPE_FLOAT2:
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_FLOAT2"));
            break;         
        case AGD_NITYPE_FLOAT3: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_FLOAT3"));
            break;          
        case AGD_NITYPE_FLOAT4:
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_FLOAT4"));
            break;        
        case AGD_NITYPE_LONG1: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_LONG1"));
            break;          
        case AGD_NITYPE_LONG2:
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_LONG2"));
            break;          
        case AGD_NITYPE_LONG3: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_LONG3"));
            break;          
        case AGD_NITYPE_LONG4: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_LONG4"));
            break;           
        case AGD_NITYPE_ULONG1:
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_ULONG1"));
            break;          
        case AGD_NITYPE_ULONG2: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_ULONG2"));
            break;          
        case AGD_NITYPE_ULONG3: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_ULONG3"));
            break;          
        case AGD_NITYPE_ULONG4: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_ULONG4"));
            break;          
        case AGD_NITYPE_SHORT1: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_SHORT1"));
            break;          
        case AGD_NITYPE_SHORT2: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_SHORT2"));
            break;          
        case AGD_NITYPE_SHORT3: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_SHORT3"));
            break;          
        case AGD_NITYPE_SHORT4: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_SHORT4"));
            break;          
        case AGD_NITYPE_USHORT1: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_USHORT1"));
            break;         
        case AGD_NITYPE_USHORT2: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_USHORT2"));
            break;         
        case AGD_NITYPE_USHORT3: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_USHORT3"));
            break;         
        case AGD_NITYPE_USHORT4: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_USHORT4"));
            break;         
        case AGD_NITYPE_BYTE1: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_BYTE1"));
            break;           
        case AGD_NITYPE_BYTE2: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_BYTE2"));
            break;           
        case AGD_NITYPE_BYTE3: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_BYTE3"));
            break;          
        case AGD_NITYPE_BYTE4: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_BYTE4"));
            break;           
        case AGD_NITYPE_UBYTE1: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_UBYTE1"));
            break;          
        case AGD_NITYPE_UBYTE2: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_UBYTE2"));
            break;          
        case AGD_NITYPE_UBYTE3: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_UBYTE3"));
            break;          
        case AGD_NITYPE_UBYTE4: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_UBYTE4"));
            break;          
        case AGD_NITYPE_BLEND1: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_BLEND1"));
            break;          
        case AGD_NITYPE_BLEND2: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_BLEND2"));
            break;          
        case AGD_NITYPE_BLEND3: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_BLEND3"));
            break;          
        case AGD_NITYPE_BLEND4: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_BLEND4"));
            break;         
        case AGD_NITYPE_COUNT: 
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "AGD_NITYPE_COUNT"));
            break;  
        default:
            pkStrings->Add(NiGetViewerString("        m_uiType", 
                "UNKNOWN!!!"));
            break;
    }

    pkStrings->Add(NiGetViewerString("        m_uiUnitSize", m_uiUnitSize));
    pkStrings->Add(NiGetViewerString("        m_uiTotalSize", m_uiTotalSize));
    pkStrings->Add(NiGetViewerString("        m_uiStride", m_uiStride));
    pkStrings->Add(NiGetViewerString("        m_uiBlockIndex", 
        m_uiBlockIndex));
    pkStrings->Add(NiGetViewerString("        m_uiBlockOffset", 
        m_uiBlockOffset));
    pkStrings->Add(NiGetViewerString("        Keep", GetKeep()));

    switch(GetConsistency())
    {
        case NiGeometryData::MUTABLE:
            pkStrings->Add(NiGetViewerString("        Consistency", 
                "MUTABLE"));
            break;
        case NiGeometryData::STATIC:
            pkStrings->Add(NiGetViewerString("        Consistency", "STATIC"));
            break;
        case NiGeometryData::VOLATILE:
            pkStrings->Add(NiGetViewerString("        Consistency", 
                "VOLATILE"));
            break;
        default:
            pkStrings->Add(NiGetViewerString("        Consistency", 
                "UNKNOWN!!!"));
            break;
    }
}

// Name & args src: Gamebryo 2.3.0.1. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x007266D0 XB1.2.1 0x8261FCC0 PC1.2 0x008F2000 PC1.1 0x00745BF0 PC1.0 0x00745CE0 XB1.0 ?.
void NiAdditionalGeometryData::NiAGDDataBlock::LoadBinary(NiStream& kStream,
    UInt32 uiBlockIdx, NiAGDDataStream* pkDataStreams, UInt32 uiNumStreams,
    UInt16 usVertexCount)
{
    NiStreamLoadBinary(kStream, m_uiDataBlockSize);
    m_bBSHeap = usVertexCount < 0x40;
    m_pucDataBlock = AllocateBuffer(m_uiDataBlockSize);
    m_bOwnData = true;

    UInt32 auiCompArray[MAX_STREAM_COMP_ARRAY_SIZE];
    UInt32 auiBlockOffsets[MAX_STREAM_COMP_ARRAY_SIZE];

    // Read in the number of contiguous blocks in the array.
    UInt32 uiNumBlocks;
    NiStreamLoadBinary(kStream, uiNumBlocks);

    // Read in the start offsets of the contiguous blocks.
    NiStreamLoadBinary(kStream, auiBlockOffsets, uiNumBlocks);

    // For each contiguous block, read in and handle endian conversion for
    // each of the components of the block.
    for (UInt32 um = 0; um < uiNumBlocks; um++)
    {
        UInt32 uiNumComps;
        NiStreamLoadBinary(kStream, uiNumComps);
        NiStreamLoadBinary(kStream, auiCompArray, uiNumComps);

        void* pvBlockStart = m_pucDataBlock + auiBlockOffsets[um];

        NiStreamLoadBinary(kStream, pvBlockStart, usVertexCount, auiCompArray,
            uiNumComps);
    }

    ProtectBuffer(0, 0);
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00726850 XB1.2.1 0x8261EE08 PC1.2 0x008F2180 PC1.1 0x00745D60 PC1.0 0x00745E50 XB1.0 ?.
void NiAdditionalGeometryData::NiAGDDataBlock::SaveBinary(NiStream& kStream, UInt32 uiBlockIdx, NiAGDDataStream* pkDataStreams, UInt32 uiNumStreams, UInt16 usVertexCount)
{
    NiStreamSaveBinary(kStream, m_uiDataBlockSize);
    
    unsigned int auiCompArray[MAX_STREAM_COMP_ARRAY_SIZE];
    NiAGDDataStream* apkStreamArray[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int auiBlockOffsetIndices[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int auiBlockOffsets[MAX_STREAM_COMP_ARRAY_SIZE];
    unsigned int uiEndIdx = 0;

    // 1) We need to determine what NiAGDDataStreams
    // define a contiguous section of this block of data.
    for (unsigned int ui = 0; ui < uiNumStreams; ui++)
    {
        if (pkDataStreams[ui].m_uiBlockIndex == uiBlockIdx)
        {
            assert(uiEndIdx < MAX_STREAM_COMP_ARRAY_SIZE);
            apkStreamArray[uiEndIdx] = &pkDataStreams[ui];
            uiEndIdx++;
        }
    }

    // 2) Now we need to sort the NiAGDDataStreams affecting this
    // continguous block of data. 
    for (unsigned int uj = 0; uj < uiEndIdx; uj++)
    {
        NiAGDDataStream* pkCurStream = apkStreamArray[uj];
        NiAGDDataStream* pkNextStream;
        // Insertion sort by block offset
        for (unsigned int uk = 0; uk < uj; uk++)
        {
            pkNextStream = apkStreamArray[uk];
            if (pkNextStream->m_uiBlockOffset >
                pkCurStream->m_uiBlockOffset)
            {
                apkStreamArray[uk] = pkCurStream;
                pkCurStream = pkNextStream;
            }
        }
        apkStreamArray[uj] = pkCurStream;
    }

    // 3) Determine the unique contiguous blocks
    unsigned int uiNumBlocks = 1;
    auiBlockOffsetIndices[0] = 0;
    auiBlockOffsets[0] = 0;
    assert(apkStreamArray[0]->m_uiBlockOffset == 0);
    NiAGDDataStream* pkLastStreamStart = apkStreamArray[0];
    for (unsigned int ul = 1; ul < uiEndIdx; ul++)
    {
        if (apkStreamArray[ul]->m_uiBlockOffset >
            pkLastStreamStart->m_uiStride * usVertexCount +
                pkLastStreamStart->m_uiBlockOffset)
        {
            assert(uiNumBlocks < MAX_STREAM_COMP_ARRAY_SIZE);
            auiBlockOffsetIndices[uiNumBlocks] = ul;
            auiBlockOffsets[uiNumBlocks] = 
                apkStreamArray[ul]->m_uiBlockOffset;
            uiNumBlocks++;
            pkLastStreamStart = apkStreamArray[ul];
        }
    }
    assert(uiNumBlocks < MAX_STREAM_COMP_ARRAY_SIZE);
    auiBlockOffsetIndices[uiNumBlocks] = uiEndIdx;

    // Stream out the block offset arrays.
    // This will allow load to go MUCH faster.
    NiStreamSaveBinary(kStream, uiNumBlocks);
    NiStreamSaveBinary(kStream, auiBlockOffsets, uiNumBlocks);

    // 4) Foreach contiguous block in this NiAGDDataBlock, stream the data.
    //unsigned int uiCompIndex = 0;
    unsigned int uiCompSize = 0;
    for (unsigned int um = 0; um < uiNumBlocks; um++)
    {
        unsigned int uiCompIndex = 0;
        unsigned int uiBlockStart = auiBlockOffsetIndices[um];
        unsigned int uiBlockEnd = auiBlockOffsetIndices[um + 1];
        unsigned int uiTotalBytes = 0;
        for (unsigned int un = uiBlockStart; un < uiBlockEnd; un++)
        {
            apkStreamArray[un]->FillInByteSizeArray(auiCompArray,
                uiCompIndex, MAX_STREAM_COMP_ARRAY_SIZE);
            uiTotalBytes += apkStreamArray[un]->m_uiTotalSize;
            uiCompSize += apkStreamArray[un]->m_uiUnitSize;
        }

        unsigned int uiNumComps = uiCompIndex;
        assert(uiNumComps < MAX_STREAM_COMP_ARRAY_SIZE);
        NiStreamSaveBinary(kStream, uiNumComps);
        NiStreamSaveBinary(kStream, auiCompArray, uiNumComps);

        void* pvBlockStart = m_pucDataBlock + 
            apkStreamArray[uiBlockStart]->m_uiBlockOffset;

        assert(uiTotalBytes / uiCompSize == usVertexCount);
        NiStreamSaveBinary(kStream, pvBlockStart, usVertexCount,
            auiCompArray, uiNumComps);
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00725EF0 XB1.2.1 ? PC1.2 0x008F1820 PC1.1 - PC1.0 - XB1.0 ?.
bool NiAdditionalGeometryData::NiAGDDataBlock::IsEqual(const NiAGDDataBlock* pkOther)
{
    if (m_uiDataBlockSize != pkOther->m_uiDataBlockSize)
        return false;

    if (0 != memcmp(m_pucDataBlock, pkOther->m_pucDataBlock, 
        m_uiDataBlockSize))
    {
        return false; 
    }

    return true;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00727820 XB1.2.1 0x8261FE78 PC1.2 0x008F3150 PC1.1 0x00746CE0 PC1.0 0x00746DD0 XB1.0 ?.
void NiAdditionalGeometryData::NiAGDDataBlock::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString("        m_uiDataBlockSize", 
        m_uiDataBlockSize));
    pkStrings->Add(NiGetViewerString("        m_pucDataBlock", 
        m_pucDataBlock));
}

// Accumulates weight * src into dest, four vertices per iteration.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x00725BD0 XB1.2.1 ? PC1.2 F0x008F1510 PC1.1 F0x00744AF0 PC1.0 F0x00744BE0 XB1.0 ?.
void NiAccumulateWeightedPoints(NiPoint3* dest, float weight,
    const NiPoint3* src, int count)
{
    float x, y, z;
    unsigned int i = 0;
    for (; (int)i <= count - 4; i += 4)
    {
        x = src[i].x * weight;
        y = src[i].y * weight;
        z = src[i].z * weight;
        dest[i].x += x;
        dest[i].y += y;
        dest[i].z += z;
        x = src[i + 1].x * weight;
        y = src[i + 1].y * weight;
        z = src[i + 1].z * weight;
        dest[i + 1].x += x;
        dest[i + 1].y += y;
        dest[i + 1].z += z;
        x = src[i + 2].x * weight;
        y = src[i + 2].y * weight;
        z = src[i + 2].z * weight;
        dest[i + 2].x += x;
        dest[i + 2].y += y;
        dest[i + 2].z += z;
        x = src[i + 3].x * weight;
        y = src[i + 3].y * weight;
        z = src[i + 3].z * weight;
        dest[i + 3].x += x;
        dest[i + 3].y += y;
        dest[i + 3].z += z;
    }
    if (i < (unsigned int)count)
    {
        do
        {
            x = src[i].x * weight;
            y = src[i].y * weight;
            z = src[i].z * weight;
            dest[i].x += x;
            dest[i].y += y;
            dest[i].z += z;
        } while (++i < (unsigned int)count);
    }
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00725DE0 XB1.2.1 ? PC1.2 0x008F1710 PC1.1 0x00745370 PC1.0 0x00745460 XB1.0 ?.
void NiAdditionalGeometryData::NiAGDDataStream::FillInByteSizeArray(UInt32* pauiDataArray, UInt32& uiIndex, UInt32 uiArraySize)
{
    assert(m_uiType != AGD_NITYPE_INVALID && m_uiType < 
        AGD_NITYPE_COUNT);

#ifdef _DEBUG
    unsigned int uiStartIdx = uiIndex;
#endif
    switch(m_uiType)
    {
       // FLOAT types. The control flow allows the switch statement
       // to cascade downwards, keeping us from having to implement a for
       // loop for each type.
       case AGD_NITYPE_FLOAT4:
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(float);
            uiIndex++;
       case AGD_NITYPE_FLOAT3:
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(float);
            uiIndex++;
       case AGD_NITYPE_FLOAT2:
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(float);
            uiIndex++;
       case AGD_NITYPE_FLOAT1:
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(float);
            uiIndex++;
            break;

       // LONG and ULONG types. The control flow allows the switch statement
       // to cascade downwards, keeping us from having to implement a for
       // loop for each type.
       case AGD_NITYPE_ULONG4:
       case AGD_NITYPE_LONG4:
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(SInt32);   // AGD LONG is 32-bit
            uiIndex++;
       case AGD_NITYPE_ULONG3:
       case AGD_NITYPE_LONG3:
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(SInt32);   // AGD LONG is 32-bit
            uiIndex++;
       case AGD_NITYPE_ULONG2:
       case AGD_NITYPE_LONG2:
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(SInt32);   // AGD LONG is 32-bit
            uiIndex++;
       case AGD_NITYPE_ULONG1:
       case AGD_NITYPE_LONG1:
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(SInt32);   // AGD LONG is 32-bit
            uiIndex++;
            break;   

        // SHORT and USHORT types. The control flow allows the switch statement
        // to cascade downwards, keeping us from having to implement a for
        // loop for each type.
        case AGD_NITYPE_USHORT4: 
        case AGD_NITYPE_SHORT4: 
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(short);
            uiIndex++;
        case AGD_NITYPE_USHORT3: 
        case AGD_NITYPE_SHORT3: 
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(short);
            uiIndex++;
        case AGD_NITYPE_USHORT2: 
        case AGD_NITYPE_SHORT2: 
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(short);
            uiIndex++;
        case AGD_NITYPE_USHORT1: 
        case AGD_NITYPE_SHORT1: 
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(short);
            uiIndex++;
            break;
        
        // BYTE and UBYTE types. The control flow allows the switch statement
        // to cascade downwards, keeping us from having to implement a for
        // loop for each type.
        case AGD_NITYPE_BLEND4: 
        case AGD_NITYPE_UBYTE4: 
        case AGD_NITYPE_BYTE4:  
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(char);
            uiIndex++;
        case AGD_NITYPE_BLEND3: 
        case AGD_NITYPE_UBYTE3: 
        case AGD_NITYPE_BYTE3:  
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(char);
            uiIndex++;
        case AGD_NITYPE_BLEND2: 
        case AGD_NITYPE_UBYTE2: 
        case AGD_NITYPE_BYTE2:  
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(char);
            uiIndex++;
        case AGD_NITYPE_BLEND1: 
        case AGD_NITYPE_UBYTE1: 
        case AGD_NITYPE_BYTE1:  
            assert(uiIndex < uiArraySize);
            pauiDataArray[uiIndex] = sizeof(char);
            uiIndex++;    
            break;  
    }

#ifdef _DEBUG
    unsigned int uiSize = 0;
    for (unsigned int ui = uiStartIdx; ui < uiIndex; ui++)
    {
        uiSize += pauiDataArray[ui]; 
    }
    assert(uiSize == m_uiUnitSize);
#endif
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00725FA0 XB1.2.1 0x825B4330 PC1.2 0x008F18D0 PC1.1 0x00745490 PC1.0 0x00745580 XB1.0 ?.
UInt8* NiAdditionalGeometryData::NiAGDDataBlock::AllocateBuffer(UInt32 uiBufferSize)
{
    if (uiBufferSize)
        return static_cast<UInt8*>(operator new(uiBufferSize));
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00725FC0 XB1.2.1 ? PC1.2 0x008F18F0 PC1.1 0x007454B0 PC1.0 0x007455A0 XB1.0 ?.
void NiAdditionalGeometryData::NiAGDDataBlock::FreeBuffer(void* pvBuffer)
{
    if (!pvBuffer && m_bOwnData)
        pvBuffer = m_pucDataBlock;
    operator delete(pvBuffer);
}

// Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00726AE0 XB1.2.1 0x8261F100 PC1.2 0x008F2410 PC1.1 0x00745FE0 PC1.0 0x007460D0 XB1.0 ?.
NiAdditionalGeometryData::~NiAdditionalGeometryData()
{
    //  Free all data...
    for (unsigned int i = 0; i < m_aDataBlocks.GetSize(); i++)
        RemoveDataBlock(i);

    if (!m_pkDataStreamEntries)
        return;

    //  Just delete the entries.
    delete [] m_pkDataStreamEntries;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007260B0 XB1.2.1 0x8261E780 PC1.2 0x008F19E0 PC1.1 0x00745590 PC1.0 0x00745680 XB1.0 ?.
bool NiAdditionalGeometryData::SetDataBlock(UInt32 uiIndex, UInt8* pucData,
    UInt32 uiTotalSize, bool bCopyData)
{
    NiAGDDataBlock* pkBlock = 0;
    if (uiIndex < m_aDataBlocks.GetSize())
        pkBlock = m_aDataBlocks.GetAt(uiIndex);

    if (pkBlock == 0)
    {
        pkBlock = CreateAGDDataBlock();
        if (pkBlock == 0)
            return false;
    }
    else
    {
        if (pkBlock->m_uiDataBlockSize != uiTotalSize)
        {
            pkBlock->FreeBuffer(0);
            pkBlock->m_pucDataBlock = 0;
        }
    }

    if (pkBlock->m_pucDataBlock == 0)
    {
        if (bCopyData)
        {
            pkBlock->m_bBSHeap = m_usVertexCount < 0x40;
            UInt8* copy = pkBlock->AllocateBuffer(uiTotalSize);
            if (pucData)
                memcpy(copy, pucData, uiTotalSize);
            pkBlock->ProtectBuffer(copy, 0);
            pucData = copy;
        }

        pkBlock->m_uiDataBlockSize = uiTotalSize;
        pkBlock->m_pucDataBlock = pucData;
    }

    m_aDataBlocks.SetAtGrow(uiIndex, pkBlock);
    pkBlock->m_bOwnData = bCopyData;
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00726190 XB1.2.1 0x8261E928 PC1.2 0x008F1AC0 PC1.1 0x007456A0 PC1.0 0x00745790 XB1.0 ?.
UInt8* NiAdditionalGeometryData::LockDataBlock(UInt32 uiIndex, UInt32& uiBlockSize)
{
    uiBlockSize = 0;

    if (uiIndex >= m_aDataBlocks.GetSize())
        return 0;

    NiAGDDataBlock* pkBlock = m_aDataBlocks.GetAt(uiIndex);
    if (pkBlock == 0)
        return 0;

    uiBlockSize = pkBlock->m_uiDataBlockSize;
    pkBlock->ProtectBuffer(0, 0);
    return pkBlock->m_pucDataBlock;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x007261D0 XB1.2.1 0x8261E9B8 PC1.2 0x008F1B00 PC1.1 0x007456E0 PC1.0 0x007457D0 XB1.0 ?.
void NiAdditionalGeometryData::UnlockDataBlock(UInt32 uiIndex)
{
    if (uiIndex >= m_aDataBlocks.GetSize())
        return;

    NiAGDDataBlock* pkBlock = m_aDataBlocks.GetAt(uiIndex);
    if (pkBlock == 0)
        return;

    pkBlock->UnprotectBuffer(0, 0);
    IncRevisionID();
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00726200 XB1.2.1 0x8261EA28 PC1.2 0x008F1B30 PC1.1 0x00745710 PC1.0 0x00745800 XB1.0 ?.
bool NiAdditionalGeometryData::RemoveDataBlock(UInt32 index,
    bool bRemoveAssociatedStreams)
{
    NiAGDDataBlock* block = 0;
    if (index < m_aDataBlocks.GetSize())
        block = m_aDataBlocks.GetAt(index);

    if (block == 0)
        return false;

    block->FreeBuffer(0);
    delete block;

    m_aDataBlocks.SetAt(index, 0);

    if (bRemoveAssociatedStreams)
    {
        for (UInt32 i = 0; i < m_uiDataStreamCount; i++)
        {
            if (index == m_pkDataStreamEntries[i].m_uiBlockIndex)
                RemoveDataStream(i);
        }
    }
    return true;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x007263B0 XB1.2.1 0x8261EC48 PC1.2 0x008F1CE0 PC1.1 0x007458B0 PC1.0 0x007459A0 XB1.0 ?.
void NiAdditionalGeometryData::SetDataBlockCount(UInt32 uiCount)
{
    assert(uiCount >= GetDataBlockCount());
    m_aDataBlocks.SetSize(uiCount);
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00726B80 XB1.2.1 0x8261FF20 PC1.2 0x008F24B0 PC1.1 0x00746070 PC1.0 0x00746160 XB1.0 ?.
void NiAdditionalGeometryData::SetDataStreamCount(UInt32 uiCount)
{
    NiAGDDataStream* oldEntries = m_pkDataStreamEntries;
    m_pkDataStreamEntries = new NiAGDDataStream[uiCount];
    if (oldEntries)
    {
        memcpy(m_pkDataStreamEntries, oldEntries,
            sizeof(NiAGDDataStream) * m_uiDataStreamCount);
        delete[] oldEntries;
    }
    m_uiDataStreamCount = uiCount;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007262A0 XB1.2.1 0x8261EB20 PC1.2 0x008F1BD0 PC1.1 0x007457B0 PC1.0 0x007458A0 XB1.0 ?.
bool NiAdditionalGeometryData::SetDataStream(UInt32 uiStreamIndex, UInt32 uiBlockIndex, UInt32 uiBlockOffset, UInt32 uiType, UInt16 usCount, UInt32 uiUnitSize, UInt32 uiStride)
{
    if (usCount != m_usVertexCount)
        return false;

    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    if (uiBlockIndex > m_aDataBlocks.GetSize())
        return false;

    NiAGDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    pkDataStream->m_uiType = uiType;
    pkDataStream->m_uiBlockOffset = uiBlockOffset;
    pkDataStream->m_uiBlockIndex = uiBlockIndex;
    pkDataStream->m_uiStride = uiStride;
    pkDataStream->m_uiUnitSize = uiUnitSize;
    pkDataStream->m_uiTotalSize = uiUnitSize * usCount;
    
    return true;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00726320 XB1.2.1 0x8261EB98 PC1.2 0x008F1C50 PC1.1 0x00745820 PC1.0 0x00745910 XB1.0 ?.
bool NiAdditionalGeometryData::GetDataStream(UInt32 uiStreamIndex, UInt8*& pucData, UInt32& uiType, UInt16& usCount, UInt32& uiTotalSize, UInt32& uiUnitSize, UInt32& uiStride)
{
    //  Validity check
    if (uiStreamIndex >= m_uiDataStreamCount)
        return false;

    if (m_pkDataStreamEntries == 0)
        return false;

    NiAGDDataStream* pkDataStream = 
        &m_pkDataStreamEntries[uiStreamIndex];

    uiType = pkDataStream->m_uiType;
    
    if (uiType == AGD_NITYPE_INVALID)
        return false;

    usCount = this->m_usVertexCount;
    uiTotalSize = pkDataStream->m_uiTotalSize;
    uiUnitSize = pkDataStream->m_uiUnitSize;
    uiStride = pkDataStream->m_uiStride;

    if (pkDataStream->m_uiBlockIndex > m_aDataBlocks.GetSize())
        return false;

    NiAGDDataBlock* pkBlock = 
        m_aDataBlocks.GetAt(pkDataStream->m_uiBlockIndex);

    if (pkBlock == NULL || 
        pkBlock->m_uiDataBlockSize < pkDataStream->m_uiBlockOffset)
    {
        return false;
    }

    pucData = pkBlock->m_pucDataBlock + pkDataStream->m_uiBlockOffset;
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00725FE0 XB1.2.1 0x8261EC50 PC1.2 0x008F1910 PC1.1 0x007454D0 PC1.0 0x007455C0 XB1.0 ?.
NiAdditionalGeometryData::NiAGDDataBlock*
NiAdditionalGeometryData::CreateAGDDataBlock()
{
    return new NiAGDDataBlock;
}

// FUNCTION PC1.2.1 0x00726010 XB1.2.1 0x8261E018 PC1.2 0x008F1940 PC1.1 0x00745500 PC1.0 0x007455F0 XB1.0 ?.
NiAdditionalGeometryData::NiAdditionalGeometryData()
{
    m_uiRevID = 0;
    m_uiDataStreamCount = 0;
    m_pkDataStreamEntries = 0;
    m_usVertexCount = 0;
    m_aDataBlocks.RemoveAll();
    m_uiD3DStream = 0;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004C14D0 XB1.2.1 0x821FF198 PC1.2 0x004C14E0 PC1.1 0x004B7480 PC1.0 0x004B75D0 XB1.0 ?.
NiAdditionalGeometryData::NiAdditionalGeometryData(UInt16 usVertexCount)
    : m_aDataBlocks(0, 1)
{
    m_usVertexCount = usVertexCount;
    m_uiRevID = 0;
    m_uiDataStreamCount = 0;
    m_pkDataStreamEntries = 0;
    m_aDataBlocks.RemoveAll();
    m_uiD3DStream = 0;
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007E3AE0 XB1.2.1 0x826FF060 PC1.2 0x007F2B10 PC1.1 0x00887D40 PC1.0 0x00889880 XB1.0 ?.
NiAdditionalGeometryData::NiAdditionalGeometryData(UInt16 usVertexCount, UInt32 uiDataStreamCount)
    : m_aDataBlocks(0, 1)
{
    m_uiRevID = 0;
    m_usVertexCount = usVertexCount;
    m_uiDataStreamCount = uiDataStreamCount;
    m_pkDataStreamEntries = new NiAGDDataStream[m_uiDataStreamCount];
    m_aDataBlocks.RemoveAll();
    m_uiD3DStream = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007263C0 XB1.2.1 0x8261F198 PC1.2 0x008F1CF0 PC1.1 0x007458C0 PC1.0 0x007459B0 XB1.0 ?.
NiObject* NiAdditionalGeometryData::CreateObject()
{
    return new NiAdditionalGeometryData;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00726510 XB1.2.1 0x8261F1E0 PC1.2 0x008F1E40 PC1.1 0x00745A30 PC1.0 0x00745B20 XB1.0 ?.
void NiAdditionalGeometryData::NiAGDDataStream::LoadBinary(NiStream& kStream)
{
    NiStreamLoadBinary(kStream, m_uiType);
    NiStreamLoadBinary(kStream, m_uiUnitSize);
    NiStreamLoadBinary(kStream, m_uiTotalSize);
    NiStreamLoadBinary(kStream, m_uiStride);
    NiStreamLoadBinary(kStream, m_uiBlockIndex);
    NiStreamLoadBinary(kStream, m_uiBlockOffset);
    NiStreamLoadBinary(kStream, m_uFlags);
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007265F0 XB1.2.1 0x8261F300 PC1.2 0x008F1F20 PC1.1 0x00745B10 PC1.0 0x00745C00 XB1.0 ?.
void NiAdditionalGeometryData::NiAGDDataStream::SaveBinary(NiStream& kStream)
{
    NiStreamSaveBinary(kStream, m_uiType);
    NiStreamSaveBinary(kStream, m_uiUnitSize);
    NiStreamSaveBinary(kStream, m_uiTotalSize);
    NiStreamSaveBinary(kStream, m_uiStride);
    NiStreamSaveBinary(kStream, m_uiBlockIndex);
    NiStreamSaveBinary(kStream, m_uiBlockOffset);
    NiStreamSaveBinary(kStream, m_uFlags);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool NiAdditionalGeometryData::NiAGDDataStream::IsEqual(
    const NiAGDDataStream* pkOther)
{
    if (m_uiType != pkOther->m_uiType ||
        m_uiUnitSize != pkOther->m_uiUnitSize ||
        m_uiTotalSize != pkOther->m_uiTotalSize ||
        m_uiStride != pkOther->m_uiStride ||
        m_uiBlockIndex != pkOther->m_uiBlockIndex ||
        m_uiBlockOffset != pkOther->m_uiBlockOffset ||
        m_uFlags != pkOther->m_uFlags)
    {
        return false;
    }

    return true;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00726C30 XB1.2.1 0x8261FFD8 PC1.2 0x008F2560 PC1.1 0x00746100 PC1.0 0x007461F0 XB1.0 ?.
void NiAdditionalGeometryData::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_usVertexCount);
    NiStreamLoadBinary(kStream, m_uiDataStreamCount);
    if (m_uiDataStreamCount)
    {
        m_pkDataStreamEntries = new NiAGDDataStream[m_uiDataStreamCount];
        for (unsigned int ui = 0; ui < m_uiDataStreamCount; ui++)
            m_pkDataStreamEntries[ui].LoadBinary(kStream);
    }

    UInt32 uiBlockCount = 0;
    NiStreamLoadBinary(kStream, uiBlockCount);
    m_aDataBlocks.SetSize(uiBlockCount);
    for (UInt32 uj = 0; uj < uiBlockCount; uj++)
    {
        NiBool bValid;
        NiStreamLoadBinary(kStream, bValid);

        if (bValid)
        {
            NiAGDDataBlock* pkBlock = CreateAGDDataBlock();
            pkBlock->LoadBinary(kStream, uj, m_pkDataStreamEntries,
                m_uiDataStreamCount, m_usVertexCount);
            m_aDataBlocks.SetAt(uj, pkBlock);
        }
        else
        {
            m_aDataBlocks.SetAt(uj, 0);
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006E7260 XB1.2.1 ? PC1.2 F0x008FF610 PC1.1 F0x0079E6B0 PC1.0 F0x0068F0D0 XB1.0 ?.
void NiAdditionalGeometryData::LinkObject(NiStream& kStream)
{
    NiObject::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00726E70 XB1.2.1 0x82620298 PC1.2 0x008F27A0 PC1.1 0x00746330 PC1.0 0x00746420 XB1.0 ?.
void NiAdditionalGeometryData::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_usVertexCount);
    NiStreamSaveBinary(kStream, m_uiDataStreamCount);
    for (unsigned int ui = 0; ui < m_uiDataStreamCount; ui++)
        m_pkDataStreamEntries[ui].SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_aDataBlocks.GetSize());
    for (unsigned int uj = 0; uj < m_aDataBlocks.GetSize(); uj++)
    {
        NiAGDDataBlock* pkBlock = m_aDataBlocks.GetAt(uj);
        NiBool bValid = pkBlock != NULL;
        NiStreamSaveBinary(kStream, bValid);
        if (bValid)
        {
            pkBlock->SaveBinary(kStream, uj, m_pkDataStreamEntries,
                m_uiDataStreamCount, m_usVertexCount);
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00726430 XB1.2.1 0x8261ECB0 PC1.2 0x008F1D60 PC1.1 0x00745920 PC1.0 0x00745A10 XB1.0 ?.
bool NiAdditionalGeometryData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiAdditionalGeometryData* pkData = (NiAdditionalGeometryData*) pkObject;

    if (m_usVertexCount != pkData->m_usVertexCount ||
        m_uiDataStreamCount != pkData->m_uiDataStreamCount)
    {
        return false;
    }

    for (unsigned int ui = 0; ui < m_uiDataStreamCount; ui++)
    {
        if (!m_pkDataStreamEntries[ui].IsEqual(
            &pkData->m_pkDataStreamEntries[ui]))
        {
            return false;
        }
    }

    for (unsigned int uj = 0; uj < m_aDataBlocks.GetSize(); uj++)
    {
        NiAGDDataBlock* pkBlock = m_aDataBlocks.GetAt(uj);
        NiAGDDataBlock* pkOtherBlock = pkData->m_aDataBlocks.GetAt(uj);

        if (!pkOtherBlock && pkBlock || pkOtherBlock && !pkBlock)
            return false;

        if (pkBlock && !pkBlock->IsEqual(pkOtherBlock))
            return false;
    }

    return true;
}

// Name src: EXE. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007278B0 XB1.2.1 0x82620408 PC1.2 0x008F31E0 PC1.1 0x00746D70 PC1.0 0x00746E60 XB1.0 ?.
void NiAdditionalGeometryData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiAdditionalGeometryData::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_usVertexCount", m_usVertexCount));
    pkStrings->Add(NiGetViewerString("m_uiDataStreamCount", 
        m_uiDataStreamCount));
    
    for (unsigned int ui = 0; ui < m_uiDataStreamCount; ui++)
    {
        pkStrings->Add(NiGetViewerString("    DataStream Index", 
            ui));
        m_pkDataStreamEntries[ui].GetViewerStrings(pkStrings);
    }

    pkStrings->Add(NiGetViewerString("m_aDataBlocks.GetSize()", 
        m_aDataBlocks.GetSize()));

    for (unsigned int uj = 0; uj < m_aDataBlocks.GetSize(); uj++)
    {
        pkStrings->Add(NiGetViewerString("    DataBlock Index", 
            uj));

        NiAGDDataBlock* pkBlock = m_aDataBlocks.GetAt(uj);
        if (pkBlock)
        {
            pkBlock->GetViewerStrings(pkStrings);
        }
        else
        {
            pkStrings->Add(NiGetViewerString("        m_uiDataBlockSize", 
                0));
            pkStrings->Add(NiGetViewerString("        m_pucDataBlock", 
                "NULL"));
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool NiAdditionalGeometryData::RegisterStreamables(NiStream& kStream)
{
    return NiObject::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 0x004C1590 XB1.2.1 0x821FF230 PC1.2 0x004C15A0 PC1.1 0x004B7520 PC1.0 0x004B7670 XB1.0 ?.

// FUNCTION PC1.2.1 0x004BFCE0 XB1.2.1 0x825A9C00 PC1.2 0x004BFBC0 PC1.1 0x004B7390 PC1.0 0x004B74E0 XB1.0 ?.
template class NiTArray<NiAdditionalGeometryData::NiAGDDataBlock *>;

// FUNCTION PC1.2.1 0x004BFCA0 XB1.2.1 ? PC1.2 0x004BFB80 PC1.1 0x004B7370 PC1.0 0x004B74C0 XB1.0 ?.

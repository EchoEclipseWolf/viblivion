// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderDeclaration.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiPackerMacros.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include <string.h>
// Vertex-declaration packing functions.

typedef NiD3DShaderDeclaration::PackingParameters PackingParameters;

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007701E0 XB1.2.1 ? PC1.2 0x008A8FC0 PC1.1 0x006D4DC0 PC1.0 0x006D4E70 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_FloatToShort(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    float* pfInData;
    SHORT* psOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInFloats - usOutShorts;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutShorts;
    else
        usPackCount = usInFloats;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pfInData = (float*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_FLOAT_TO_SHORT(*pfInData, *psOutData);
            psOutData++;
            pfInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770300 XB1.2.1 ? PC1.2 0x008A90E0 PC1.1 0x006D4F00 PC1.0 0x006D4FB0 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_LongToShort(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    SHORT* psOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_LONG1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_LONG4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInLongs = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_LONG1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInLongs - usOutShorts;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutShorts;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_LONG_TO_SHORT(*plInData, *psOutData);
            psOutData++;
            plInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770420 XB1.2.1 ? PC1.2 0x008A9200 PC1.1 0x006D5020 PC1.0 0x006D50D0 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_UnsignedLongToShort(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* pulInData;
    SHORT* psOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_ULONG1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_ULONG4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInLongs = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_ULONG1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInLongs - usOutShorts;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutShorts;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pulInData = (LONG*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_ULONG_TO_SHORT(*pulInData, *psOutData);
            psOutData++;
            pulInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770540 XB1.2.1 ? PC1.2 0x008A9320 PC1.1 0x006D5140 PC1.0 0x006D51F0 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_ShortToShort(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    short* psInData;
    SHORT* psOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInShorts - usOutShorts;
    unsigned short usCount;
    unsigned int uiPackSize;
    unsigned short usPackCount;
    if (usInShorts > usOutShorts)
        usPackCount = usOutShorts;
    else
        usPackCount = usInShorts;

    if (sDiff > 0)
    {
        usPackCount = usOutShorts;
        uiPackSize = kParams.m_uiOutSize;
    }
    else
    {
        usPackCount = usInShorts;
        uiPackSize = kParams.m_uiInSize;
    }

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        memcpy(psOutData, psInData, uiPackSize);
        psOutData++;
            unsigned short usPack = usPackCount;

        //  Fill empty outs, if needed
            for (; usPack < usOutShorts; usPack++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770640 XB1.2.1 ? PC1.2 0x008A9420 PC1.1 0x006D5260 PC1.0 0x006D5310 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_UnsignedShortToShort(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    SHORT* psOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInShorts - usOutShorts;
    unsigned short usCount;
    unsigned int uiPackSize;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
    {
        usPackCount = usOutShorts;
        uiPackSize = kParams.m_uiOutSize;
    }
    else
    {
        usPackCount = usInShorts;
        uiPackSize = kParams.m_uiInSize;
    }

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        memcpy(psOutData, psInData, uiPackSize);
        psOutData++;
        psInData++;

        //  Fill empty outs, if needed
        for (us = usPackCount; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770740 XB1.2.1 ? PC1.2 0x008A9520 PC1.1 0x006D5380 PC1.0 0x006D5430 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_ByteToShort(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pcInData;
    SHORT* psOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_BYTE1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_BYTE4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_BYTE1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInBytes - usOutShorts;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutShorts;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pcInData = (BYTE*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_BYTE_TO_SHORT(*pcInData, *psOutData);
            psOutData++;
            pcInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770860 XB1.2.1 ? PC1.2 0x008A9640 PC1.1 0x006D54A0 PC1.0 0x006D5550 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_UnsignedByteToShort(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    unsigned char* pucInDataTemp;
    SHORT* psOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE4);
    assert(kParams.m_ePackType >= SPTYPE_SHORT2);
    assert(kParams.m_ePackType <= SPTYPE_SHORT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE1 + 1;
    unsigned short usOutShorts = 
        (kParams.m_ePackType == SPTYPE_SHORT2) ? 2 : 4;
    
    short sDiff = usInBytes - usOutShorts;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutShorts;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pucInDataTemp = (BYTE*)(pucInData);
        psOutData = (SHORT*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_UBYTE_TO_SHORT(*pucInDataTemp, *psOutData);
            psOutData++;
            pucInDataTemp++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutShorts; us++)
            *psOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Vertex-declaration packing functions.

typedef NiD3DShaderDeclaration::PackingParameters PackingParameters;
typedef unsigned char BYTE;

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770980 XB1.2.1 ? PC1.2 0x008A9760 PC1.1 0x006D55C0 PC1.0 0x006D5670 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_FloatToUnsignedByte(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    float* pfInData;
    BYTE* pbyOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInFloats - usOutUBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutUBytes;
    else
        usPackCount = usInFloats;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pfInData = (float*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_FLOAT_TO_UBYTE(*pfInData, *pbyOutData);
            pbyOutData++;
            pfInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770AB0 XB1.2.1 ? PC1.2 0x008A9890 PC1.1 0x006D56F0 PC1.0 0x006D57A0 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_LongToUnsignedByte(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    BYTE* pbyOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_LONG1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_LONG4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInLongs = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_LONG1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInLongs - usOutUBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutUBytes;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_LONG_TO_UBYTE(*plInData, *pbyOutData);
            pbyOutData++;
            plInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770BB0 XB1.2.1 ? PC1.2 0x008A9990 PC1.1 0x006D5800 PC1.0 0x006D58B0 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_UnsignedLongToUnsignedByte(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* pulInData;
    BYTE* pbyOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_ULONG1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_ULONG4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInLongs = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_ULONG1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInLongs - usOutUBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutUBytes;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pulInData = (LONG*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_ULONG_TO_UBYTE(*pulInData, *pbyOutData);
            pbyOutData++;
            pulInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770CB0 XB1.2.1 ? PC1.2 0x008A9A90 PC1.1 0x006D5910 PC1.0 0x006D59C0 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_ShortToUnsignedByte(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    BYTE* pbyOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInShorts - usOutUBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutUBytes;
    else
        usPackCount = usInShorts;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_SHORT_TO_UBYTE(*psInData, *pbyOutData);
            pbyOutData++;
            psInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770DB0 XB1.2.1 ? PC1.2 0x008A9B90 PC1.1 0x006D5A20 PC1.0 0x006D5AD0 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_UnsignedShortToUnsignedByte(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* pusInData;
    BYTE* pbyOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInShorts - usOutUBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutUBytes;
    else
        usPackCount = usInShorts;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pusInData = (SHORT*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_USHORT_TO_UBYTE(*pusInData, *pbyOutData);
            pbyOutData++;
            pusInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770EB0 XB1.2.1 ? PC1.2 0x008A9C90 PC1.1 0x006D5B30 PC1.0 0x006D5BE0 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_ByteToUnsignedByte(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pbyInData;
    BYTE* pbyOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >=
        NiAdditionalGeometryData::AGD_NITYPE_BYTE1);
    assert(kParams.m_uiDataType <=
        NiAdditionalGeometryData::AGD_NITYPE_BYTE4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_BYTE1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInBytes - usOutUBytes;
    unsigned short usCount;
    unsigned int uiPackSize;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
    {
        usPackCount = usOutUBytes;
        uiPackSize = kParams.m_uiOutSize;
    }
    else
    {
        usPackCount = usInBytes;
        uiPackSize = kParams.m_uiInSize;
    }

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pbyInData = (BYTE*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        memcpy(pbyOutData, pbyInData, uiPackSize);
        pbyOutData++;
        pbyInData++;

        //  Fill empty outs, if needed
        for (us = usPackCount; us < usOutUBytes; us++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00770FA0 XB1.2.1 ? PC1.2 0x008A9D80 PC1.1 0x006D5C40 PC1.0 0x006D5CF0 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_UnsignedByteToUnsignedByte(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pbyInData;
    BYTE* pbyOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE4);
    assert(kParams.m_ePackType == SPTYPE_UBYTE4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE1 + 1;
    unsigned short usOutUBytes = 4;
    
    short sDiff = usInBytes - usOutUBytes;
    unsigned short usCount;
    unsigned int uiPackSize;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
    {
        usPackCount = usOutUBytes;
        uiPackSize = kParams.m_uiOutSize;
    }
    else
    {
        usPackCount = usInBytes;
        uiPackSize = kParams.m_uiInSize;
    }

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pbyInData = (BYTE*)(pucInData);
        pbyOutData = (BYTE*)(pucOutData);

        memcpy(pbyOutData, pbyInData, uiPackSize);
        pbyOutData += uiPackSize;
        pbyInData += uiPackSize;

        //  Fill empty outs, if needed
            unsigned short usPack = usPackCount;
            for (; usPack < usOutUBytes; usPack++)
            *pbyOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Vertex-declaration packing functions.
#define NIPACKER_LONG_TO_FLOAT(lIn, fOut) { fOut = (float)(lIn) * 4.6566128730773926e-10f - 1.0f; }
#define NIPACKER_ULONG_TO_FLOAT(lIn, fOut) { fOut = (float)(lIn) * 2.3283064365386963e-10f; }
#define NIPACKER_SHORT_TO_FLOAT(sIn, fOut) { fOut = (float)(sIn) / 32767.0f - 1.0f; }
#define NIPACKER_USHORT_TO_FLOAT(sIn, fOut) { fOut = (float)(sIn) / 65535.0f; }
#define NIPACKER_BYTE_TO_FLOAT(bIn, fOut) { fOut = (float)(bIn) / 127.0f - 1.0f; }
#define NIPACKER_UBYTE_TO_FLOAT(bIn, fOut) { fOut = (float)(bIn) / 255.0f; }

typedef NiD3DShaderDeclaration::PackingParameters PackingParameters;
#define SPTYPE_FLOAT1 0
typedef unsigned char BYTE;
#ifdef _WIN32
typedef long LONG;
#endif

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076E800 XB1.2.1 ? PC1.2 0x008A74F0 PC1.1 0x006D3460 PC1.0 0x006D3510 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_LongToFloat(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_LONG1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_LONG4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInLongs = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_LONG1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInLongs - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        plInData = (LONG*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_LONG_TO_FLOAT(*plInData, *pfOutData);
            pfOutData++;
            plInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076E910 XB1.2.1 ? PC1.2 0x008A7600 PC1.1 0x006D3570 PC1.0 0x006D3620 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_UnsignedLongToFloat(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* pulInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_ULONG1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_ULONG4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInLongs = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_ULONG1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInLongs - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInLongs;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pulInData = (LONG*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_ULONG_TO_FLOAT(*pulInData, *pfOutData);
            pfOutData++;
            pulInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076EA10 XB1.2.1 ? PC1.2 0x008A7700 PC1.1 0x006D3670 PC1.0 0x006D3720 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_ShortToFloat(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInShorts - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInShorts;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_SHORT_TO_FLOAT(*psInData, *pfOutData);
            pfOutData++;
            psInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076EB40 XB1.2.1 ? PC1.2 0x008A7830 PC1.1 0x006D3790 PC1.0 0x006D3840 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_UnsignedShortToFloat(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* pusInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInShorts - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInShorts;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pusInData = (SHORT*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_USHORT_TO_FLOAT(*pusInData, *pfOutData);
            pfOutData++;
            pusInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076EC60 XB1.2.1 ? PC1.2 0x008A7950 PC1.1 0x006D38B0 PC1.0 0x006D3960 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_ByteToFloat(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pcInData;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_BYTE1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_BYTE4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_BYTE1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInBytes - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pcInData = (BYTE*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_BYTE_TO_FLOAT(*pcInData, *pfOutData);
            pfOutData++;
            pcInData++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076ED90 XB1.2.1 ? PC1.2 0x008A7A80 PC1.1 0x006D39D0 PC1.0 0x006D3A80 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_UnsignedByteToFloat(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    unsigned char* pucInDataTemp;
    float* pfOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    
    short sDiff = usInBytes - usOutFloats;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutFloats;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pucInDataTemp = (BYTE*)(pucInData);
        pfOutData = (float*)(pucOutData);

        for (us = 0; us < usPackCount; us++)
        {
            NIPACKER_UBYTE_TO_FLOAT(*pucInDataTemp, *pfOutData);
            pfOutData++;
            pucInDataTemp++;
        }

        //  Fill empty outs, if needed
        for (us; us < usOutFloats; us++)
            *pfOutData++ = 0.0f;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Colour packers.

typedef NiD3DShaderDeclaration::PackingParameters PackingParameters;

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076F0D0 XB1.2.1 ? PC1.2 0x008A7DC0 PC1.1 0x006D3CD0 PC1.0 0x006D3D80 XB1.0 ?.
UInt32 NiD3DShaderDeclaration::Pack_LongToUByteColor(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    LONG* plInData;
    unsigned int* puiOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType ==
        NiAdditionalGeometryData::AGD_NITYPE_LONG1);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    unsigned short us;

    for (us = 0; us < kParams.m_usCount; us++)
    {
        plInData = (LONG*)(pucInData);
        puiOutData = (unsigned int*)pucOutData;

        if (plInData)
        {
            NIPACKER_LONG_TO_UBYTECOLOR(*plInData, *puiOutData);
        }
        else
        {
            NIPACKER_LONG_TO_UBYTECOLOR(0xffffffff, *puiOutData);
        }

        if (plInData)
            pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x0076F0D0 XB1.2.1 ? PC1.2 F0x008A7DC0 PC1.1 F0x006D3CD0 PC1.0 F0x006D3D80 XB1.0 ?.
UInt32 NiD3DShaderDeclaration::Pack_UnsignedLongToUByteColor(PackingParameters& params)
{
    UInt32 packed = 0;
    unsigned char* inData = (unsigned char*)params.m_pvInData;
    unsigned char* outData = (unsigned char*)params.m_pvOutData;
    for (unsigned short us = 0; us < params.m_usCount; us++)
    {
        if (inData)
        {
            *(UInt32*)outData = *(UInt32*)inData;
            inData += params.m_uiInStride;
        }
        else
        {
            *(UInt32*)outData = 0xffffffff;
        }
        outData += params.m_uiOutStride;
        packed += params.m_uiOutSize;
    }
    return packed;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076F2A0 XB1.2.1 ? PC1.2 0x008A7F90 PC1.1 0x006D3EA0 PC1.0 0x006D3F50 XB1.0 ?.
UInt32 NiD3DShaderDeclaration::Pack_ByteToUByteColor(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    BYTE* pbyInData;
    unsigned int* puiOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >=
        NiAdditionalGeometryData::AGD_NITYPE_BYTE3);
    assert(kParams.m_uiDataType <=
        NiAdditionalGeometryData::AGD_NITYPE_BYTE4);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0xFF, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_BYTE1 + 1;
    unsigned short usOutBytes = 4;
    
    short sDiff = usInBytes - usOutBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutBytes;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pbyInData = (BYTE*)(pucInData);

        for (us = 0; us < usPackCount; us++)
            *pucOutData++ = *pbyInData++;

        //  Fill empty outs, if needed
        for (us; us < usOutBytes; us++)
            *pucOutData++ = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076F3B0 XB1.2.1 ? PC1.2 0x008A80A0 PC1.1 0x006D3FB0 PC1.0 0x006D4060 XB1.0 ?.
UInt32 NiD3DShaderDeclaration::Pack_UnsignedByteToUByteColor(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    unsigned char* pucInDataTemp;
    unsigned int* puiOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE3);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE4);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0xFF, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    //  We need to check the out size vs the in size...
    unsigned short usInBytes = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_UBYTE1 + 1;
    unsigned short usOutBytes = 4;
    
    short sDiff = usInBytes - usOutBytes;
    unsigned short usCount;
    unsigned short usPackCount;
    unsigned short us;

    if (sDiff > 0)
        usPackCount = usOutBytes;
    else
        usPackCount = usInBytes;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        for (us = 0; us < usPackCount; us++)
            pucOutData[us] = pucInData[us];

        //  Fill empty outs, if needed
        for (us; us < usOutBytes; us++)
            pucOutData[us] = 0;

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

#define NIPACKER_SHORT_TO_UBYTECOLOR(sInA, sInR, sInG, sInB, uiOut)     {         uiOut = (((((sInA & 0xffffff00) << 8) | (sInR & 0xff00)) << 8 | (sInG & 0xff00)) << 4) | ((sInB >> 4) & 0xff0);     }

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076F110 XB1.2.1 ? PC1.2 0x008A7E00 PC1.1 0x006D3D10 PC1.0 0x006D3DC0 XB1.0 ?.
UInt32 NiD3DShaderDeclaration::Pack_ShortToUByteColor(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    unsigned int* puiOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT3);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_SHORT1 + 1;

    unsigned short usCount;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        puiOutData = (unsigned int*)pucOutData;

        if (usInShorts == 3)
        {
            if (psInData)
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(0xFFFF, psInData[0], psInData[1], 
                    psInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 
                    *puiOutData);
            }
        }
        else
        {
            if (psInData)
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(psInData[3], psInData[0], 
                    psInData[1], psInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 
                    *puiOutData);
            }
        }

        if (psInData)
            pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

#define NIPACKER_FLOAT_TO_UBYTECOLOR(fA, fR, fG, fB, uiOut) {     uiOut = (((FastFloatToInt((fA) * 255.0f) << 8 | FastFloatToInt((fR) * 255.0f)) << 8) | FastFloatToInt((fG) * 255.0f)) << 8 | FastFloatToInt((fB) * 255.0f); }

#define NIPACKER_FLOAT_TO_UBYTECOLOR_RAW(fA, fR, fG, fB, uiOut) {     uiOut = (((FastFloatToInt(fA) << 8 | FastFloatToInt(fR)) << 8) | FastFloatToInt(fG)) << 8 | FastFloatToInt(fB); }

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076EEB0 XB1.2.1 ? PC1.2 0x008A7BA0 PC1.1 0x006D3AF0 PC1.0 0x006D3BA0 XB1.0 ?.
UInt32 NiD3DShaderDeclaration::Pack_FloatToUByteColor(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    float* pfInData;
    unsigned int* puiOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT3);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT1 + 1;
    
    unsigned short usCount;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        pfInData = (float*)(pucInData);
        puiOutData = (unsigned int*)(pucOutData);

        if (usInFloats == 3)
        {
            if (pfInData)
            {
                NIPACKER_FLOAT_TO_UBYTECOLOR(1.0f, pfInData[0], pfInData[1], 
                    pfInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_FLOAT_TO_UBYTECOLOR(1.0f, 1.0f, 1.0f, 1.0f, 
                    *puiOutData);
            }
        }
        else
        {
            if (pfInData)
            {
                NIPACKER_FLOAT_TO_UBYTECOLOR(pfInData[3], pfInData[0], 
                    pfInData[1], pfInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_FLOAT_TO_UBYTECOLOR(1.0f, 1.0f, 1.0f, 1.0f, 
                    *puiOutData);
            }
        }

        if (pfInData)
            pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076F1C0 XB1.2.1 ? PC1.2 0x008A7EB0 PC1.1 0x006D3DC0 PC1.0 0x006D3E70 XB1.0 ?.
UInt32 NiD3DShaderDeclaration::Pack_UnsignedShortToUByteColor(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;

    SHORT* psInData;
    unsigned int* puiOutData;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;

    //  Safety check!
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT3);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT4);
    assert(kParams.m_ePackType == SPTYPE_UBYTECOLOR);

    //  We need to check the out size vs the in size...
    unsigned short usInShorts = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_USHORT1 + 1;

    unsigned short usCount;

    for (usCount = 0; usCount < kParams.m_usCount; usCount++)
    {
        psInData = (SHORT*)(pucInData);
        puiOutData = (unsigned int*)pucOutData;

        if (usInShorts == 3)
        {
            if (psInData == 0)
            {
                NIPACKER_USHORT_TO_UBYTECOLOR(0xFFFF, psInData[0], psInData[1], 
                    psInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 
                    *puiOutData);
            }
        }
        else
        {
            if (psInData == 0)
            {
                NIPACKER_USHORT_TO_UBYTECOLOR(psInData[3], psInData[0], 
                    psInData[1], psInData[2], *puiOutData);
            }
            else
            {
                NIPACKER_SHORT_TO_UBYTECOLOR(0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 
                    *puiOutData);
            }
        }

        if (psInData == 0)
            pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Float / direct-copy packers (these keep the vertex-map path).

typedef NiD3DShaderDeclaration::PackingParameters PackingParameters;
#define SPTYPE_FLOAT1 0

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076E430 XB1.2.1 ? PC1.2 0x008A7120 PC1.1 0x006D3020 PC1.0 0x006D30D0 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_Float_DropIns(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);

    //  Assumes that the in size is greater than the out size are the same!
    assert(kParams.m_uiInSize > kParams.m_uiOutSize);
    assert(kParams.m_pusVertexMap == 0);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    for (unsigned short us = 0; us < kParams.m_usCount; us++)
    {
        //  Drop the additional input fields...
        NiMemcpy(pucOutData, pucInData, kParams.m_uiOutSize);

        pucInData += kParams.m_uiInStride;
        pucOutData += kParams.m_uiOutStride;
        uiPacked += kParams.m_uiOutSize;
    }

    return uiPacked;
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076E4B0 XB1.2.1 ? PC1.2 0x008A71A0 PC1.1 0x006D30D0 PC1.0 0x006D3180 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_Float_ExtraOutsToZero(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;
    float* pfInData;
    float* pfOutData;

    //  Safety check!
    assert(kParams.m_uiInSize < kParams.m_uiOutSize);
    assert(kParams.m_uiDataType >=
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    unsigned short usExtraOuts = usOutFloats - usInFloats;
    unsigned short usExtra;

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    if (pusVertMap)
    {
        pfOutData = (float*)(pucOutData);
        unsigned short usMapIndex = 0;

        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            pfInData = &(((float*)(pucInData))[
                pusVertMap[usMapIndex++] * usInFloats]);
            memcpy(pfOutData, pfInData, kParams.m_uiInSize);
            
            pfOutData += kParams.m_uiInStride;

            for (usExtra = 0; usExtra < usExtraOuts; usExtra++)
                *pfOutData++ = 0.0f;

            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }
    }
    else
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            NiMemcpy(pucOutData, pucInData, kParams.m_uiInSize);

            pfOutData = (float*)(pucOutData + kParams.m_uiInSize);

            for (usExtra = 0; usExtra < usExtraOuts; usExtra++)
                *pfOutData++ = 0.0f;

            pucInData += kParams.m_uiInStride;
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }
    }

    return uiPacked;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076E610 XB1.2.1 0x825C8008 PC1.2 0x008A7300 PC1.1 0x006D3250 PC1.0 0x006D3300 XB1.0 ?.
unsigned int NiD3DShaderDeclaration::Pack_FloatToFloat(PackingParameters& kParams)
{
    unsigned int uiPacked = 0;
    unsigned char* pucInData = (unsigned char*)(kParams.m_pvInData);
    unsigned char* pucOutData = (unsigned char*)(kParams.m_pvOutData);
    unsigned short* pusVertMap = kParams.m_pusVertexMap;
    float* pfInData;
    float* pfOutData;

    //  Safety check!
    assert(kParams.m_uiInSize == kParams.m_uiOutSize);
    assert(kParams.m_uiDataType >= 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT1);
    assert(kParams.m_uiDataType <= 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT4);
    assert(kParams.m_ePackType >= SPTYPE_FLOAT1);
    assert(kParams.m_ePackType <= SPTYPE_FLOAT4);

    //  We need to check the out size vs the in size...
    unsigned short usInFloats = kParams.m_uiDataType - 
        NiAdditionalGeometryData::AGD_NITYPE_FLOAT1 + 1;
    unsigned short usOutFloats = kParams.m_ePackType - SPTYPE_FLOAT1 + 1;
    unsigned short usExtraOuts = usOutFloats - usInFloats;

    assert(usExtraOuts == 0);

    if (pucInData == 0)
    {
        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            memset(pucOutData, 0, kParams.m_uiOutSize);
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }

        return uiPacked;
    }

    if (pusVertMap)
    {
        unsigned short usMapIndex = 0;

        for (unsigned short us = 0; us < kParams.m_usCount; us++)
        {
            pfOutData = (float*)(pucOutData);
            pfInData = &(((float*)(pucInData))[
                pusVertMap[usMapIndex++] * usInFloats]);
            memcpy(pfOutData, pfInData, kParams.m_uiInSize);
        
            pucOutData += kParams.m_uiOutStride;
            uiPacked += kParams.m_uiOutSize;
        }
    }
    else
    {
        // 2.0: common float sizes are copied as dwords instead of memcpy.
        unsigned int uiOutSize = kParams.m_uiOutSize;
        unsigned int uiInSize = kParams.m_uiInSize;
        unsigned int uiInStride = kParams.m_uiInStride;
        unsigned int uiOutStride = kParams.m_uiOutStride;
        unsigned int uiCount = kParams.m_usCount;
        unsigned int ui;
        switch (uiInSize)
        {
        default:
            for (ui = 0; ui < kParams.m_usCount; ui++)
            {
                memcpy(pucOutData, pucInData, kParams.m_uiInSize);
                pucOutData += uiOutStride;
                uiPacked += uiOutSize;
                pucInData += uiInStride;
            }
            break;
        case 16:
            for (ui = 0; ui < uiCount; ui++)
            {
                ((UInt32*)pucOutData)[0] = ((UInt32*)pucInData)[0];
                ((UInt32*)pucOutData)[1] = ((UInt32*)pucInData)[1];
                ((UInt32*)pucOutData)[2] = ((UInt32*)pucInData)[2];
                ((UInt32*)pucOutData)[3] = ((UInt32*)pucInData)[3];
                pucInData += uiInStride;
                pucOutData += uiOutStride;
                uiPacked += uiOutSize;
            }
            break;
        case 12:
            for (ui = 0; ui < uiCount; ui++)
            {
                ((UInt32*)pucOutData)[0] = ((UInt32*)pucInData)[0];
                ((UInt32*)pucOutData)[1] = ((UInt32*)pucInData)[1];
                ((UInt32*)pucOutData)[2] = ((UInt32*)pucInData)[2];
                pucInData += uiInStride;
                pucOutData += uiOutStride;
                uiPacked += uiOutSize;
            }
            break;
        case 8:
            for (ui = 0; ui < uiCount; ui++)
            {
                ((UInt32*)pucOutData)[0] = ((UInt32*)pucInData)[0];
                ((UInt32*)pucOutData)[1] = ((UInt32*)pucInData)[1];
                pucInData += uiInStride;
                pucOutData += uiOutStride;
                uiPacked += uiOutSize;
            }
            break;
        }
    }

    return uiPacked;
}

// GLOBAL PC1.2.1 0x00B42700 XB1.2.1 ? PC1.2 0x00BA3A80 PC1.1 0x00B00D20 PC1.0 0x00AE70A0 XB1.0 ?. Name src: Gamebryo 2.3.0.1
NiTArray<NiD3DShaderDeclaration::NiPackerEntry*>* NiD3DShaderDeclaration::ms_pkPackFunctions;

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
UInt32 NiD3DShaderDeclaration::Pack_IllegalCombination(PackingParameters& kParams)
{
    return 0;
}

// Name & args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00771300 XB1.2.1 ? PC1.2 0x008AA0E0 PC1.1 0x006D5FE0 PC1.0 0x006D6090 XB1.0 ?.
void NiD3DShaderDeclaration::SetDefaultPackingFunction(ShaderParameterType eType, unsigned int uiAGDType)
{
    NiPackerEntry* pPackEntry = ms_pkPackFunctions->GetAt(eType);
    assert(pPackEntry != 0);

    Packer pfnPack = 0;

    if (uiAGDType == NiAdditionalGeometryData::AGD_NITYPE_INVALID)
    {
        pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
        pPackEntry->m_kPackFunctions.SetAt(uiAGDType, pfnPack);
        return;
    }

    if ((eType >= SPTYPE_FLOAT1) && (eType <= SPTYPE_FLOAT4))
    {
        //  Output Float functions
        switch (uiAGDType)
        {
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT1:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT2:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT3:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT4:
            {
                unsigned int uiIn = uiAGDType - 
                    NiAdditionalGeometryData::AGD_NITYPE_FLOAT1;
                unsigned int uiOut = eType - SPTYPE_FLOAT1;
                
                if (uiIn == uiOut)
                {
                    pfnPack = NiD3DShaderDeclaration::Pack_FloatToFloat;
                }
                else
                if (uiIn < uiOut)
                {
                    pfnPack = 
                        NiD3DShaderDeclaration::Pack_Float_ExtraOutsToZero;
                }
                else
                {
                    pfnPack = NiD3DShaderDeclaration::Pack_Float_DropIns;
                }
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_LONG1:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG2:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG3:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_LongToFloat;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG1:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG2:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG3:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedLongToFloat;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT1:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT2:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT3:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ShortToFloat;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT1:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT2:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT3:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedShortToFloat;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE1:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE2:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE3:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ByteToFloat;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE1:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE2:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE3:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedByteToFloat;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND1:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND2:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND3:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_Float_ExtraOutsToZero;
            }
            break;
        }

        if (pfnPack)
            pPackEntry->m_kPackFunctions.SetAt(uiAGDType, pfnPack);
    }
    else
    if (eType == SPTYPE_UBYTECOLOR)
    {
        //  Output UByteColor (D3DCOLOR) function
        switch (uiAGDType)
        {
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT1:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT2:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT3:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_FloatToUByteColor;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_LONG1:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_LongToUByteColor;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_LONG2:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG3:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG1:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedLongToUByteColor;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG2:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG3:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT1:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT2:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT3:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ShortToUByteColor;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT1:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT2:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT3:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedShortToUByteColor;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE1:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE2:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE3:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ByteToUByteColor;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE1:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE2:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE3:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedByteToUByteColor;
            }
            break;

        case NiAdditionalGeometryData::AGD_NITYPE_BLEND1:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND2:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND3:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_FloatToUByteColor;
            }
            break;
        }

        if (pfnPack)
            pPackEntry->m_kPackFunctions.SetAt(uiAGDType, pfnPack);
    }
    else
    if ((eType == SPTYPE_SHORT2) || (eType == SPTYPE_SHORT4))
    {
        switch (uiAGDType)
        {
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT1:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT2:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT3:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_FloatToShort;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_LONG1:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG2:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG3:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_LongToShort;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG1:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG2:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG3:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedLongToShort;
            }
            break;

        case NiAdditionalGeometryData::AGD_NITYPE_SHORT1:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT2:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT3:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ShortToShort;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT1:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT2:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT3:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedShortToShort;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE1:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE2:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE3:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ByteToShort;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE1:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE2:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE3:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_UnsignedByteToShort;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND1:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND2:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND3:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        }

        if (pfnPack)
            pPackEntry->m_kPackFunctions.SetAt(uiAGDType, pfnPack);
    }
    else
    if (eType == SPTYPE_UBYTE4)
    {
        switch (uiAGDType)
        {
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT1:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT2:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT3:
        case NiAdditionalGeometryData::AGD_NITYPE_FLOAT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_FloatToUnsignedByte;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_LONG1:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG2:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG3:
        case NiAdditionalGeometryData::AGD_NITYPE_LONG4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_LongToUnsignedByte;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG1:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG2:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG3:
        case NiAdditionalGeometryData::AGD_NITYPE_ULONG4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedLongToUnsignedByte;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT1:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT2:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT3:
        case NiAdditionalGeometryData::AGD_NITYPE_SHORT4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ShortToUnsignedByte;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT1:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT2:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT3:
        case NiAdditionalGeometryData::AGD_NITYPE_USHORT4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedShortToUnsignedByte;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE1:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE2:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE3:
        case NiAdditionalGeometryData::AGD_NITYPE_BYTE4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_ByteToUnsignedByte;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE1:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE2:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE3:
        case NiAdditionalGeometryData::AGD_NITYPE_UBYTE4:
            {
                pfnPack = 
                    NiD3DShaderDeclaration::Pack_UnsignedByteToUnsignedByte;
            }
            break;
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND1:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND2:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND3:
        case NiAdditionalGeometryData::AGD_NITYPE_BLEND4:
            {
                pfnPack = NiD3DShaderDeclaration::Pack_IllegalCombination;
            }
            break;
        }

        if (pfnPack)
            pPackEntry->m_kPackFunctions.SetAt(uiAGDType, pfnPack);
    }
}

// FUNCTION PC1.2.1 0x0076E260 XB1.2.1 ? PC1.2 0x008A6F50 PC1.1 - PC1.0 - XB1.0 ?.
NiD3DShaderDeclaration::Stream::Stream() throw()
    : m_bActive(false), m_uiEntryCount(0), m_pkEntries(0), m_uiStride(0)
{
}

// FUNCTION PC1.2.1 0x0076E270 XB1.2.1 0x825C6B58 PC1.2 0x008A6F60 PC1.1 0x006D2E70 PC1.0 0x006D2F20 XB1.0 ?.
NiD3DShaderDeclaration::NiD3DShaderDeclaration() throw()
    : m_pkRenderer(0), m_pkVBManager(0), m_pkD3DDevice(0), m_uiDeclSize(0),
      m_uiCurrDeclIndex(0), m_uiEntryCount(0), m_uiStreamCount(0), m_pkStreamEntries(0),
      m_bModified(false)
{
}

// FUNCTION PC1.2.1 0x0076E2A0 XB1.2.1 0x825C7B28 PC1.2 0x008A6FA0 PC1.1 0x006D2EB0 PC1.0 0x006D2F60 XB1.0 ?.
NiD3DShaderDeclaration::~NiD3DShaderDeclaration() throw()
{
    if (m_pkStreamEntries)
    {
        for (UInt32 i = 0; i < m_uiStreamCount; i++)
        {
            Stream* stream = &m_pkStreamEntries[i];
            if (stream)
                operator delete(stream->m_pkEntries);
        }
        operator delete(m_pkStreamEntries);
    }
    m_pkStreamEntries = 0;
    m_pkRenderer = 0;
    NiD3DRenderer::ReleaseDevice(m_pkD3DDevice);
    m_pkD3DDevice = 0;
}

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x0076E320 XB1.2.1 ? PC1.2 0x008A7020 PC1.1 0x006D2F30 PC1.0 0x006D2FE0 XB1.0 ?.
bool NiD3DShaderDeclaration::Initialize(NiD3DRenderer* pkRenderer, UInt32 uiMaxStreamEntryCount, UInt32 uiStreamCount)
{
    m_pkRenderer = pkRenderer;
    m_pkVBManager = pkRenderer->m_pkVBManager;
    m_pkD3DDevice = static_cast<D3DDevicePtr>(pkRenderer->m_pkD3DDevice);
    static_cast<rhi::Device*>(m_pkD3DDevice)->AddRef();
    m_uiEntryCount = uiMaxStreamEntryCount;
    m_uiStreamCount = uiStreamCount;
    m_pkStreamEntries = new Stream[m_uiStreamCount];
    for (UInt32 ui = 0; ui < m_uiStreamCount; ui++)
        m_pkStreamEntries[ui].m_pkEntries = new Entry[m_uiEntryCount];
    return true;
}

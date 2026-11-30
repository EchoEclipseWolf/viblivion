// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071FD00 XB1.2.1 0x82615BE0 PC1.2 0x008EB680 PC1.1 0x0073D7A0 PC1.0 0x0073D950 XB1.0 ?.
void NiTriShapeData::GetStripData(UInt16& usStrips, const UInt16*& pusStripLengths, const UInt16*& pusTriList, UInt32& uiStripLengthSum) const
{
    usStrips = m_usTriangles;
    pusStripLengths = NULL;
    pusTriList = m_pusTriList;
    uiStripLengthSum = 3 * m_usTriangles;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071FDE0 XB1.2.1 0x82615C90 PC1.2 0x008EB760 PC1.1 0x0073D850 PC1.0 0x0073DA00 XB1.0 ?.
bool NiTriShapeData::IsEqual(NiObject* pkObject)
{
    if (!NiTriBasedGeomData::IsEqual(pkObject))
        return false;

    NiTriShapeData* pkData = (NiTriShapeData*) pkObject;

    if (m_uiTriListLength != pkData->m_uiTriListLength)
        return false;

    unsigned int uiQuantity = m_uiTriListLength*sizeof(unsigned short);
    if (memcmp(m_pusTriList, pkData->m_pusTriList, uiQuantity) != 0)
        return false;

    return true;
}

// INIT PC1.2.1 0x00A09F60 XB1.2.1 ? PC1.2 0x00A05F70 PC1.1 0x009DD4A0 PC1.0 0x009CBE50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD2C XB1.2.1 0x82A8555C PC1.2 0x00BA4C2C PC1.1 0x00B62FA4 PC1.0 0x00B49324 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTriShapeData, NiTriBasedGeomData);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071FCC0 XB1.2.1 0x82615B98 PC1.2 0x008EB640 PC1.1 0x0073D760 PC1.0 0x0073D910 XB1.0 ?.
void NiTriShapeData::GetTriangleIndices(UInt16 i, UInt16& i0, UInt16& i1, UInt16& i2) const
{
    unsigned int j0 = 3 * i;
    unsigned int j1 = j0 + 1;
    unsigned int j2 = j1 + 1;
    i0 = m_pusTriList[j0];
    i1 = m_pusTriList[j1];
    i2 = m_pusTriList[j2];
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004BFAA0 XB1.2.1 0x821FED58 PC1.2 0x004BF990 PC1.1 0x004B5DA0 PC1.0 0x004B5EC0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0071FB00 XB1.2.1 ? PC1.2 0x008EB480 PC1.1 0x0073D5A0 PC1.0 0x0073D750 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0071FC80 XB1.2.1 0x82615B48 PC1.2 0x008EB600 PC1.1 0x0073D720 PC1.0 0x0073D8D0 XB1.0 ?.
void NiTriShapeData::Replace(UInt16 usTriangles, UInt16* pusTriList)
{
    ((void)0);

    if (pusTriList != m_pusTriList)
    {
        if (m_pusTriList)
            delete[] m_pusTriList;
    }
    m_usTriangles = usTriangles;
    m_uiTriListLength = 3 * m_usTriangles;
    m_pusTriList = pusTriList;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0071FB40 XB1.2.1 0x82615A80 PC1.2 0x008EB4C0 PC1.1 0x0073D5E0 PC1.0 0x0073D790 XB1.0 ?.
NiTriShapeData::NiTriShapeData(UInt16 usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture, UInt16 usNumTextureSets, DataFlags eNBTMethod, UInt16 usTriangles, UInt16* pusTriList) :
    NiTriBasedGeomData(usVertices, pkVertex, pkNormal, pkColor, pkTexture,
        usNumTextureSets, eNBTMethod, usTriangles)
{
    assert(pusTriList);

    ((void)0);
    
    m_uiTriListLength = 3*m_usTriangles;
    m_pusTriList = pusTriList;
    m_pkSharedNormals = 0;
    m_usSharedNormalsArraySize = 0;
    m_pkSNAMemoryBlocks = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071FBB0 XB1.2.1 0x82615AF0 PC1.2 0x008EB530 PC1.1 0x0073D650 PC1.0 0x0073D800 XB1.0 ?.
NiTriShapeData::NiTriShapeData()
{
    m_uiTriListLength = 0;
    m_pusTriList = 0;
    m_pkSharedNormals = 0;
    m_usSharedNormalsArraySize = 0;
    m_pkSNAMemoryBlocks = 0;
}

// Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0071FBE0 XB1.2.1 0x82615DB0 PC1.2 0x008EB560 PC1.1 0x0073D680 PC1.0 0x0073D830 XB1.0 ?.
NiTriShapeData::~NiTriShapeData()
{
    if (m_pusTriList)
        delete[] m_pusTriList;
    delete m_pkSNAMemoryBlocks;

    delete[] m_pkSharedNormals;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071FEC0 XB1.2.1 0x82615EC8 PC1.2 0x008EB820 PC1.1 0x0073D8B0 PC1.0 0x0073DA60 XB1.0 ?.
void NiTriShapeData::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeomData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_uiTriListLength);

    NiBool bHasList;
    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 0, 1, 17))
    {
        NiStreamLoadBinary(kStream, bHasList);
    }
    else
    {
        bHasList = true;
    }

    if (bHasList && m_uiTriListLength > 0)
    {
        m_pusTriList = new unsigned short[m_uiTriListLength];
        assert(m_pusTriList);
        NiStreamLoadBinary(kStream, m_pusTriList, m_uiTriListLength);
    }

    NiStreamLoadBinary(kStream, m_usSharedNormalsArraySize);
    if (m_usSharedNormalsArraySize != 0)
    {
        m_pkSharedNormals = 
            new SharedNormalArray[m_usSharedNormalsArraySize];

        // m_usSharedNormalsArraySize is first approximation of total size
        m_pkSNAMemoryBlocks = new SNAMemBlock(m_usSharedNormalsArraySize);
        assert(m_pkSNAMemoryBlocks);

        for (unsigned short usI = 0; usI < m_usSharedNormalsArraySize; 
            usI++)
        {
            unsigned short* pusArray = 0;
            unsigned short usCount;
            NiStreamLoadBinary(kStream, usCount);

            if (usCount != 0)
            {
                // Find block with enough memory
                SNAMemBlock* pkBlock = m_pkSNAMemoryBlocks;
                while (pkBlock)
                {
                    if (usCount <= pkBlock->m_uiFreeBlockSize)
                        break;

                    pkBlock = pkBlock->m_pkNext;
                }

                // Suitable block not found - create new block
                if (pkBlock == NULL)
                {
                    // Double size of previous block
                    pkBlock = new SNAMemBlock(
                        m_pkSNAMemoryBlocks->m_uiBlockSize * 2);
                    assert(pkBlock);
                    pkBlock->m_pkNext = m_pkSNAMemoryBlocks;
                    m_pkSNAMemoryBlocks = pkBlock;
                }

                pusArray = pkBlock->m_pusFreeBlock;
                pkBlock->m_uiFreeBlockSize -= usCount;
                pkBlock->m_pusFreeBlock += usCount;

                NiStreamLoadBinary(kStream, pusArray, usCount);
            }

            m_pkSharedNormals[usI].SetArray(usCount, pusArray);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007201B0 XB1.2.1 0x826161C0 PC1.2 0x008EBB10 PC1.1 0x0073DB90 PC1.0 0x0073DD40 XB1.0 ?.
void NiTriShapeData::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeomData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uiTriListLength);

    NiBool bHasList = (m_pusTriList != NULL);
    NiStreamSaveBinary(kStream, bHasList);

    if (bHasList)
    {
        NiStreamSaveBinary(kStream, m_pusTriList, m_uiTriListLength);
    }

    NiStreamSaveBinary(kStream, m_usSharedNormalsArraySize);
    for (unsigned short usI = 0; usI < m_usSharedNormalsArraySize; usI++)
    {
        unsigned short usCount = m_pkSharedNormals[usI].GetCount();
        NiStreamSaveBinary(kStream, usCount);
        if (usCount)
        {
            NiStreamSaveBinary(kStream, m_pkSharedNormals[usI].GetArray(), 
                usCount);
        }
    }
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00720300 XB1.2.1 0x82616338 PC1.2 0x008EBC60 PC1.1 0x0073DCD0 PC1.0 0x0073DE80 XB1.0 ?.
void NiTriShapeData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTriBasedGeomData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTriShapeData::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_uiTriListLength",m_uiTriListLength));
    pkStrings->Add(NiGetViewerString("m_pusTriList",m_pusTriList));
}

// FUNCTION PC1.2.1 0x0071FEA0 XB1.2.1 0x82615E78 PC1.2 0x008F66A0 PC1.1 0x0073D890 PC1.0 0x0073DA40 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0071FD30 XB1.2.1 0x82615C10 PC1.2 0x008EB6B0 PC1.1 0x0073D7D0 PC1.0 0x0073D980 XB1.0 ?.
NiObject* NiTriShapeData::CreateObject()
{
    return new NiTriShapeData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0071FDC0 XB1.2.1 ? PC1.2 F0x008EB740 PC1.1 F0x00731780 PC1.0 F0x007AD480 XB1.0 ?.
void NiTriShapeData::LinkObject(NiStream& kStream)
{
    NiTriBasedGeomData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0071FDD0 XB1.2.1 ? PC1.2 F0x008EB750 PC1.1 F0x00731790 PC1.0 F0x007AD490 XB1.0 ?.
bool NiTriShapeData::RegisterStreamables(NiStream& kStream)
{
    return NiTriBasedGeomData::RegisterStreamables(kStream);
}

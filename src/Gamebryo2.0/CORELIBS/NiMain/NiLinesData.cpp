// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiLinesData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLinesData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0A400 XB1.2.1 ? PC1.2 0x00A065F0 PC1.1 0x009E8AA0 PC1.0 0x009D7470 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40100 XB1.2.1 0x82A85990 PC1.2 0x00BA5090 PC1.1 0x00B669B0 PC1.0 0x00B4CD30 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiLinesData, NiGeometryData);

// Args src: OR PDB. Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00732A30 XB1.2.1 0x8262BEE0 PC1.2 0x00902B00 PC1.1 0x007B39D0 PC1.0 0x007B3B40 XB1.0 ?.
NiLinesData::NiLinesData(UInt16 usVertices, NiPoint3* pkVertex, NiColorA* pkColor, NiPoint2* pkTexture, UInt16 usNumTextureSets, DataFlags eNBTMethod, UInt8* pkFlags) :
    NiGeometryData(usVertices, pkVertex, 0, pkColor, pkTexture,
        usNumTextureSets, eNBTMethod)
{
    if (pkFlags)
    {
        // polyline specified by caller
        m_pkFlags = pkFlags;
    }
    else
    {
        // vertices treated as disjoint set of line segments
        m_pkFlags = NiAlloc(NiBool, usVertices);
        assert(m_pkFlags);
        for (unsigned short i = 0; i < usVertices; i++)
            m_pkFlags[i] = (i & 1 ? false : true);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732B90 XB1.2.1 0x8262BFF8 PC1.2 0x00902C50 PC1.1 0x007B3B30 PC1.0 0x007B3CB0 XB1.0 ?.
bool NiLinesData::IsEqual(NiObject* pkObject)
{
    if (!NiGeometryData::IsEqual(pkObject))
        return false;

    NiLinesData* pkLines = (NiLinesData*) pkObject;

    if ((m_pkFlags && !pkLines->m_pkFlags) || 
        (!m_pkFlags && pkLines->m_pkFlags))
    {
        return false;
    }

    if (m_pkFlags)
    {
        for (unsigned short i = 0; i < m_usVertices; i++)
        {
            if (m_pkFlags[i] != pkLines->m_pkFlags[i])
                return false;
        }
    }

    return true;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x007B3AA0 PC1.0 0x007B3C10 XB1.0 ?.
inline NiLinesData::~NiLinesData()
{
    delete[] m_pkFlags;
}

// FUNCTION PC1.2.1 0x00732C10 XB1.2.1 0x8262C0C0 PC1.2 0x00902CD0 PC1.1 0x007B3BB0 PC1.0 0x007B3D30 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert).
// FUNCTION PC1.2.1 0x00732C50 XB1.2.1 0x8262C128 PC1.2 0x00902D10 PC1.1 0x007B3BD0 PC1.0 0x007B3D50 XB1.0 ?.
void NiLinesData::LoadBinary(NiStream& kStream)
{
    NiGeometryData::LoadBinary(kStream);

    m_pkFlags = NiAlloc(NiBool, m_usVertices);
    assert(m_pkFlags);
    NiStreamLoadBinary(kStream, m_pkFlags, m_usVertices);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732B00 XB1.2.1 0x8262BF80 PC1.2 0x00902BD0 PC1.1 0x007B3AC0 PC1.0 0x007B3C30 XB1.0 ?.
NiObject* NiLinesData::CreateObject()
{
    return new NiLinesData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00732E00 XB1.2.1 0x82633FC0 PC1.2 0x00902EC0 PC1.1 0x007DF500 PC1.0 F0x00765E80 XB1.0 ?.
void NiLinesData::LinkObject(NiStream& kStream)
{
    NiGeometryData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732B80 XB1.2.1 0x8262BFF0 PC1.2 0x00902ED0 PC1.1 0x007DF510 PC1.0 0x007B3CA0 XB1.0 ?.
bool NiLinesData::RegisterStreamables(NiStream& kStream)
{
    return NiGeometryData::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732CA0 XB1.2.1 0x8262C198 PC1.2 0x00902D60 PC1.1 0x007B3C20 PC1.0 0x007B3DA0 XB1.0 ?.
void NiLinesData::SaveBinary(NiStream& kStream)
{
    NiGeometryData::SaveBinary(kStream);

    assert(m_pkFlags);
    NiStreamSaveBinary(kStream, m_pkFlags, m_usVertices);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00732CE0 XB1.2.1 0x8262C1F8 PC1.2 0x00902DA0 PC1.1 0x007B3C60 PC1.0 0x007B3DE0 XB1.0 ?.
void NiLinesData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiGeometryData::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiLinesData::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_pkFlags",m_pkFlags));
}

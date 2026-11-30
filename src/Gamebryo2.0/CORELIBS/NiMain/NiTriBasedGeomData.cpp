// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeomData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A420 XB1.2.1 ? PC1.2 0x00A06610 PC1.1 0x009E8FD0 PC1.0 0x009CD780 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40108 XB1.2.1 0x82A85998 PC1.2 0x00BA5098 PC1.1 0x00B66D0C PC1.0 0x00B49CB4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTriBasedGeomData, NiGeometryData);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732DD0 XB1.2.1 0x8262C2E8 PC1.2 0x00902E90 PC1.1 0x007B4E00 PC1.0 0x00765E50 XB1.0 ?.
NiTriBasedGeomData::NiTriBasedGeomData()
{
    m_usTriangles = 0;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732D70 XB1.2.1 0x8262C2A0 PC1.2 0x00902E30 PC1.1 0x007B4DA0 PC1.0 0x00765DF0 XB1.0 ?.
NiTriBasedGeomData::NiTriBasedGeomData(unsigned short usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture, unsigned short usNumTextureSets, DataFlags eNBTMethod, unsigned short usTriangles) :
    NiGeometryData(usVertices, pkVertex, pkNormal, pkColor, pkTexture,
        usNumTextureSets, eNBTMethod)
{
    m_usTriangles = usTriangles;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732DF0 XB1.2.1 ? PC1.2 0x00902EB0 PC1.1 0x007B4E20 PC1.0 0x00765E70 XB1.0 ?.
NiTriBasedGeomData::~NiTriBasedGeomData()
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732E10 XB1.2.1 0x8262C340 PC1.2 0x00902EE0 PC1.1 0x007B4E30 PC1.0 0x00765E90 XB1.0 ?.
bool NiTriBasedGeomData::IsEqual(NiObject* pkObject)
{
    if (!NiGeometryData::IsEqual(pkObject))
        return false;

    NiTriBasedGeomData* pkData = (NiTriBasedGeomData*)pkObject;

    if (m_usTriangles != pkData->m_usTriangles)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (NiTriBasedGeomData::m_RTTI -> ms_RTTI).
// FUNCTION PC1.2.1 0x00732EF0 XB1.2.1 0x8262C4D0 PC1.2 0x00902FC0 PC1.1 0x007B4F00 PC1.0 0x00765F60 XB1.0 ?.
void NiTriBasedGeomData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiGeometryData::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_usTriangles", m_usTriangles));
}

// GameBryo's NiTriBasedGeomData streams the triangle-count field after the
// common NiGeometryData payload.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732E70 XB1.2.1 0x8262C410 PC1.2 0x00902F40 PC1.1 0x007B4E80 PC1.0 0x00765EE0 XB1.0 ?.
void NiTriBasedGeomData::LoadBinary(NiStream& kStream)
{
    NiGeometryData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usTriangles);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732EB0 XB1.2.1 0x8262C470 PC1.2 0x00902F80 PC1.1 0x007B4EC0 PC1.0 0x00765F20 XB1.0 ?.
void NiTriBasedGeomData::SaveBinary(NiStream& kStream)
{
    NiGeometryData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usTriangles);
}

// FUNCTION PC1.2.1 0x00732E40 XB1.2.1 0x8262C3B0 PC1.2 0x00902F10 PC1.1 0x007B4E60 PC1.0 0x00765EC0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00732E00 XB1.2.1 ? PC1.2 F0x00902EC0 PC1.1 F0x007DF500 PC1.0 0x00765E80 XB1.0 ?.
void NiTriBasedGeomData::LinkObject(NiStream& kStream)
{
    NiGeometryData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00732B80 XB1.2.1 ? PC1.2 F0x00902ED0 PC1.1 F0x007DF510 PC1.0 F0x007B3CA0 XB1.0 ?.
bool NiTriBasedGeomData::RegisterStreamables(NiStream& kStream)
{
    return NiGeometryData::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x005E1850 XB1.2.1 ? PC1.2 F0x0060CEE0 PC1.1 F0x005D6250 PC1.0 F0x007C8D20 XB1.0 ?.
void NiTriBasedGeomData::GetStripData(UInt16& usStrips, const UInt16*& pusStripLengths,
    const UInt16*& pusTriList, UInt32& uiStripLengthSum) const
{
}

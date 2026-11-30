// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0073B430 XB1.2.1 0x82636E20 PC1.2 0x008FE9A0 PC1.1 0x007E2260 PC1.0 0x007E2190 XB1.0 ?.
NiTriStripsDynamicData::NiTriStripsDynamicData(UInt16 usVertices,
    NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture,
    UInt16 usNumTextureSets, DataFlags eNBTMethod, UInt16 usTriangles, UInt16 usStrips,
    UInt16* pusStripLengths, UInt16* pusStripLists, UInt16 usActiveVertices,
    UInt16 usActiveTriangles)
    : NiTriStripsData(usVertices, pkVertex, pkNormal, pkColor, pkTexture, usNumTextureSets,
        eNBTMethod, usTriangles, usStrips, pusStripLengths, pusStripLists)
{
    m_usActiveVertices = usActiveVertices;
    m_usActiveTriangles = usActiveTriangles;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0073B4F0 XB1.2.1 0x82636EA0 PC1.2 0x008FEA60 PC1.1 0x007E2320 PC1.0 0x007E2250 XB1.0 ?.
void NiTriStripsDynamicData::GetStripData(UInt16& usStrips,
    const UInt16*& pusStripLengths, const UInt16*& pusTriList,
    UInt32& uiStripLengthSum) const
{
    usStrips = 1;
    pusStripLengths = m_pusStripLengths;
    pusTriList = m_pusStripLists;
    uiStripLengthSum = m_usActiveTriangles + 2;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0073B5A0 XB1.2.1 0x82636F40 PC1.2 0x008FEB10 PC1.1 0x007E23E0 PC1.0 0x007E22F0 XB1.0 ?.
bool NiTriStripsDynamicData::IsEqual(NiObject* pkObject)
{
    if (!NiTriStripsData::IsEqual(pkObject))
        return false;
    NiTriStripsDynamicData* other =
        static_cast<NiTriStripsDynamicData*>(pkObject);
    if (m_usActiveVertices != other->m_usActiveVertices ||
        m_usActiveTriangles != other->m_usActiveTriangles)
        return false;
    return true;
}

// INIT PC1.2.1 0x00A0A560 XB1.2.1 ? PC1.2 0x00A06360 PC1.1 0x009EA740 PC1.0 0x009D90F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40170 XB1.2.1 0x82A85A14 PC1.2 0x00BA4E94 PC1.1 0x00B67168 PC1.0 0x00B4D4E0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTriStripsDynamicData, NiTriStripsData);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073B4D0 XB1.2.1 0x82636E90 PC1.2 0x008FEA40 PC1.1 0x007E2300 PC1.0 0x007E2230 XB1.0 ?.
UInt16 NiTriStripsDynamicData::GetActiveVertexCount() const { return m_usActiveVertices; }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073B4E0 XB1.2.1 0x82636E98 PC1.2 0x008FEA50 PC1.1 0x007E2310 PC1.0 0x007E2240 XB1.0 ?.
UInt16 NiTriStripsDynamicData::GetActiveTriangleCount() const { return m_usActiveTriangles; }

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0073B520 XB1.2.1 0x82636EC8 PC1.2 0x008FEA90 PC1.1 0x007E2350 PC1.0 0x007E2280 XB1.0 ?.
NiObject* NiTriStripsDynamicData::CreateObject()
{
    return new NiTriStripsDynamicData;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0073B5E0 XB1.2.1 0x82637038 PC1.2 0x008FEB70 PC1.1 0x007E2450 PC1.0 0x007E2360 XB1.0 ?.
void NiTriStripsDynamicData::LoadBinary(NiStream& kStream)
{
    NiTriStripsData::LoadBinary(kStream);
    NiStreamLoadBinary(kStream, m_usActiveVertices);
    NiStreamLoadBinary(kStream, m_usActiveTriangles);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0073B640 XB1.2.1 0x826370A8 PC1.2 0x008FEBD0 PC1.1 0x007E24B0 PC1.0 0x007E23C0 XB1.0 ?.
void NiTriStripsDynamicData::SaveBinary(NiStream& kStream)
{
    NiTriStripsData::SaveBinary(kStream);
    NiStreamSaveBinary(kStream, m_usActiveVertices);
    NiStreamSaveBinary(kStream, m_usActiveTriangles);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0073B6A0 XB1.2.1 0x82637118 PC1.2 0x008FEC30 PC1.1 0x007E2510 PC1.0 0x007E2420 XB1.0 ?.
void NiTriStripsDynamicData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTriStripsData::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_usActiveVertices", m_usActiveVertices));
    pkStrings->Add(NiGetViewerString("m_usActiveTriangles", m_usActiveTriangles));
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00703070 XB1.2.1 ? PC1.2 F0x008F6640 PC1.1 F0x007E23C0 PC1.0 F0x007628E0 XB1.0 ?.
void NiTriStripsDynamicData::LinkObject(NiStream& kStream)
{
    NiTriStripsData::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0072AC70 XB1.2.1 ? PC1.2 F0x008F6650 PC1.1 F0x007E23D0 PC1.0 F0x007628F0 XB1.0 ?.
bool NiTriStripsDynamicData::RegisterStreamables(NiStream& kStream)
{
    return NiTriStripsData::RegisterStreamables(kStream);
}

// FUNCTION PC1.2.1 F0x00719F80 XB1.2.1 ? PC1.2 F0x008E5970 PC1.1 0x007E2440 PC1.0 0x007E2350 XB1.0 ?.
NiTriStripsDynamicData::~NiTriStripsDynamicData()
{
}

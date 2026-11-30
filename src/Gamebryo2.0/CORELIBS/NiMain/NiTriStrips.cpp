// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A09ED0 XB1.2.1 ? PC1.2 0x00A05EE0 PC1.1 0x009DD300 PC1.0 0x009CBCB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FD04 XB1.2.1 0x82A85528 PC1.2 0x00BA4C04 PC1.1 0x00B62B48 PC1.0 0x00B48EC8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTriStrips, NiTriBasedGeom);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719AF0 XB1.2.1 0x8260DE80 PC1.2 0x008E54E0 PC1.1 0x00731410 PC1.0 0x00731620 XB1.0 ?.
void NiTriStrips::GetModelTriangle(UInt16 usTriangle, NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2)
{
    NiTriStripsData* pkModelData = 
        NiSmartPointerCast(NiTriStripsData, m_spModelData);
    assert(usTriangle < pkModelData->GetTriangleCount() );
    NiPoint3* pkVertex = pkModelData->GetVertices();

    unsigned short i0, i1, i2;
    GetTriangleIndices(usTriangle, i0, i1, i2);
    pkP0 = &pkVertex[i0];
    pkP1 = &pkVertex[i1];
    pkP2 = &pkVertex[i2];
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00719B60 XB1.2.1 0x8260DF10 PC1.2 0x008E5550 PC1.1 0x00731470 PC1.0 0x00731680 XB1.0 ?.
void NiTriStrips::RenderImmediate(NiRenderer* pkRenderer)
{
    NiGeometry::RenderImmediate(pkRenderer);
    pkRenderer->RenderTristrips(this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00719BA0 XB1.2.1 0x8260DFA0 PC1.2 0x008E5590 PC1.1 0x007314B0 PC1.0 0x007316C0 XB1.0 ?.
void NiTriStrips::OnlyRenderImmediate(NiRenderer* pkRenderer)
{
    NiGeometry::OnlyRenderImmediate(pkRenderer);
    pkRenderer->OnlyRenderTristrips(this);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719BE0 XB1.2.1 ? PC1.2 0x008E55D0 PC1.1 0x007314F0 PC1.0 0x00731700 XB1.0 ?.
NiObject* NiTriStrips::CreateClone(NiCloningProcess& kCloning)
{
    NiTriStrips* pkStrips = new NiTriStrips;
    assert(pkStrips);
    CopyMembers(pkStrips, kCloning);
    return pkStrips;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719960 XB1.2.1 0x8260DC60 PC1.2 0x008E5380 PC1.1 0x007312D0 PC1.0 0x007314E0 XB1.0 ?.
NiTriStrips::NiTriStrips(UInt16 usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture, UInt16 usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, UInt16 usTriangles, UInt16 usStrips, UInt16* pusStripLengths, UInt16* pusStripLists) :
    NiTriBasedGeom(new NiTriStripsData(usVertices, pkVertex,
        pkNormal, pkColor, pkTexture, usNumTextureSets, 
        eNBTMethod, usTriangles, usStrips, pusStripLengths, pusStripLists))
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719A20 XB1.2.1 0x8260DD08 PC1.2 0x008E5440 PC1.1 0x00731380 PC1.0 0x00731590 XB1.0 ?.
NiTriStrips::NiTriStrips(NiTriStripsData* pkModelData) :
    NiTriBasedGeom(pkModelData)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719A40 XB1.2.1 0x8260DD48 PC1.2 0x008E5460 PC1.1 0x007313A0 PC1.0 0x007315B0 XB1.0 ?.
NiObject* NiTriStrips::CreateObject()
{
    return new NiTriStrips;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00719C60 XB1.2.1 0x8260E030 PC1.2 0x008E5650 PC1.1 0x00731570 PC1.0 0x00731780 XB1.0 ?.
void NiTriStrips::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTriBasedGeom::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTriStrips::ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiTriStrips::CopyMembers(NiTriStrips* pkDest, NiCloningProcess& kCloning)
{
    NiTriBasedGeom::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00719AA0 XB1.2.1 ? PC1.2 F0x008E54C0 PC1.1 F0x007E5F20 PC1.0 F0x0072C050 XB1.0 ?.
void NiTriStrips::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeom::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00719AB0 XB1.2.1 ? PC1.2 F0x008E2F50 PC1.1 F0x007E5F30 PC1.0 F0x0072C060 XB1.0 ?.
void NiTriStrips::LinkObject(NiStream& kStream)
{
    NiTriBasedGeom::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00719AC0 XB1.2.1 ? PC1.2 F0x008E2F60 PC1.1 F0x007E5F40 PC1.0 F0x0072C070 XB1.0 ?.
bool NiTriStrips::RegisterStreamables(NiStream& kStream)
{
    return NiTriBasedGeom::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00717620 XB1.2.1 ? PC1.2 F0x008E54D0 PC1.1 F0x007E5F50 PC1.0 F0x0072C080 XB1.0 ?.
void NiTriStrips::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeom::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007406F0 XB1.2.1 ? PC1.2 F0x008E2F70 PC1.1 F0x007E5F60 PC1.0 F0x0072C090 XB1.0 ?.
bool NiTriStrips::IsEqual(NiObject* pObject)
{
    return NiTriBasedGeom::IsEqual(pObject);
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00731400 PC1.0 0x00731610 XB1.0 ?.

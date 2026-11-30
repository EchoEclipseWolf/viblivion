// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriShape.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "Types.h"

// INIT PC1.2.1 0x00A09E10 XB1.2.1 ? PC1.2 0x00A05E20 PC1.1 0x009DCED0 PC1.0 0x009CB880 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FCD4 XB1.2.1 0x82A854FC PC1.2 0x00BA4BD4 PC1.1 0x00B62A2C PC1.0 0x00B48DAC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTriShape, NiTriBasedGeom);

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; int -> short).
// FUNCTION PC1.2.1 0x00717630 XB1.2.1 0x8260B5A0 PC1.2 0x008E2F80 PC1.1 0x0072BD90 PC1.0 0x0072C0A0 XB1.0 ?.
void NiTriShape::GetModelTriangle(UInt16 usTriangle, NiPoint3*& pkP0, NiPoint3*& pkP1, NiPoint3*& pkP2)
{
    NiTriShapeData* pkModelData = 
        NiSmartPointerCast(NiTriShapeData, m_spModelData);
    assert(usTriangle < pkModelData->GetTriangleCount());
    NiPoint3* pkVertex = pkModelData->GetVertices();
    unsigned short* pusTriList = pkModelData->GetTriList();

    unsigned short usStart = 3*usTriangle;
    pkP0 = &pkVertex[pusTriList[usStart++]];
    pkP1 = &pkVertex[pusTriList[usStart++]];
    pkP2 = &pkVertex[pusTriList[usStart]];
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00717690 XB1.2.1 0x8260B680 PC1.2 0x008E2FE0 PC1.1 0x0072BDF0 PC1.0 0x0072C100 XB1.0 ?.
void NiTriShape::RenderImmediate(NiRenderer* pkRenderer)
{
    NiGeometry::RenderImmediate(pkRenderer);
    pkRenderer->RenderShape(this);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x007176D0 XB1.2.1 0x8260B710 PC1.2 0x008E3020 PC1.1 0x0072BE30 PC1.0 0x0072C140 XB1.0 ?.
void NiTriShape::OnlyRenderImmediate(NiRenderer* pkRenderer)
{
    NiGeometry::OnlyRenderImmediate(pkRenderer);
    pkRenderer->OnlyRenderShape(this);
}

// Oblivion preserves that forwarding contract at each target slot below;
// triangle-list access remains deferred because the target NiTriShapeData
// storage is not yet typed.

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00717710 XB1.2.1 ? PC1.2 0x008E3060 PC1.1 0x0072BE70 PC1.0 0x0072C180 XB1.0 ?.
NiObject* NiTriShape::CreateClone(NiCloningProcess& kCloning)
{
    NiTriShape* pkShape = new NiTriShape;
    NiTriBasedGeom::CopyMembers(pkShape, kCloning);
    return pkShape;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007175B0 XB1.2.1 ? PC1.2 0x008E2EE0 PC1.1 0x0072BD20 PC1.0 0x0072BFE0 XB1.0 ?.
void NiTriShape::CopyMembers(NiTriShape* pkDest, NiCloningProcess& kCloning)
{
    NiTriBasedGeom::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007175C0 XB1.2.1 0x8260B518 PC1.2 0x008E2EF0 PC1.1 0x0072BD30 PC1.0 0x0072BFF0 XB1.0 ?.
NiObject* NiTriShape::CreateObject()
{
    return new NiTriShape;
}

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiTriShape::GetTriListLength() const
{
    NiTriShapeData* pkData = NiSmartPointerCast(NiTriShapeData,m_spModelData);
    return pkData->GetTriListLength();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719AA0 XB1.2.1 0x8260DDB0 PC1.2 0x008E54C0 PC1.1 0x007E5F20 PC1.0 0x0072C050 XB1.0 ?.
void NiTriShape::LoadBinary(NiStream& kStream)
{
    NiTriBasedGeom::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719AB0 XB1.2.1 0x8263B4C8 PC1.2 0x008E2F50 PC1.1 0x007E5F30 PC1.0 0x0072C060 XB1.0 ?.
void NiTriShape::LinkObject(NiStream& kStream)
{
    NiTriBasedGeom::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00719AC0 XB1.2.1 0x8260B580 PC1.2 0x008E2F60 PC1.1 0x007E5F40 PC1.0 0x0072C070 XB1.0 ?.
bool NiTriShape::RegisterStreamables(NiStream& kStream)
{
    return NiTriBasedGeom::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00717620 XB1.2.1 0x8260B588 PC1.2 0x008E54D0 PC1.1 0x007E5F50 PC1.0 0x0072C080 XB1.0 ?.
void NiTriShape::SaveBinary(NiStream& kStream)
{
    NiTriBasedGeom::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007406F0 XB1.2.1 0x8260DDB8 PC1.2 0x008E2F70 PC1.1 0x007E5F60 PC1.0 0x0072C090 XB1.0 ?.
bool NiTriShape::IsEqual(NiObject* pkObject)
{
    return NiTriBasedGeom::IsEqual(pkObject);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x007174B0 XB1.2.1 0x8260B3F8 PC1.2 0x008E2DE0 PC1.1 0x0072BC30 PC1.0 0x0072BEF0 XB1.0 ?.
NiTriShape::NiTriShape(unsigned short usVertices, NiPoint3* pkVertex,
    NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture,
    UInt16 usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, UInt16 usTriangles,
    UInt16* pusTriList)
    : NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkNormal,
        pkColor, pkTexture, usNumTextureSets,
        eNBTMethod, usTriangles,
        pusTriList))
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00717590 XB1.2.1 0x8260B4D0 PC1.2 0x008E2EC0 PC1.1 0x0072BD00 PC1.0 0x0072BFC0 XB1.0 ?.
NiTriShape::NiTriShape()
{
    // called by NiTriShape::CreateObject
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00717570 XB1.2.1 0x8260B490 PC1.2 0x008E2EA0 PC1.1 0x0072BCE0 PC1.0 0x0072BFA0 XB1.0 ?.
NiTriShape::NiTriShape(NiTriShapeData* pkModelData) :
    NiTriBasedGeom(pkModelData)
{
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00717790 XB1.2.1 0x8260B7A0 PC1.2 0x008E30E0 PC1.1 0x0072BEF0 PC1.0 0x0072C200 XB1.0 ?.
void NiTriShape::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTriBasedGeom::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiTriShape::ms_RTTI.GetName()));
}

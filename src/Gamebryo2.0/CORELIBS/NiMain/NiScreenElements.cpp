// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.cpp).
#include <assert.h>
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/MapShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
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

// INIT PC1.2.1 0x00A09C70 XB1.2.1 ? PC1.2 0x00A05C80 PC1.1 0x009DBC20 PC1.0 0x009CA5D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FAA8 XB1.2.1 0x82A85214 PC1.2 0x00BA49A8 PC1.1 0x00B62088 PC1.0 0x00B48408 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiScreenElements, NiTriShape);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiScreenElements::NiScreenElements()
    : NiTriShape()
{
}

// Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00709D10 XB1.2.1 0x825F8E60 PC1.2 0x008D5460 PC1.1 0x00700310 PC1.0 0x00700570 XB1.0 ?.
NiScreenElements::NiScreenElements(NiScreenElementsData* pkModelData) :
    NiTriShape(pkModelData)
{
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00709D60 XB1.2.1 ? PC1.2 0x008D54B0 PC1.1 0x00700350 PC1.0 0x007005B0 XB1.0 ?.
NiObject* NiScreenElements::CreateClone(NiCloningProcess& kCloning)
{
    NiScreenElements* pkElements = new NiScreenElements;
    CopyMembers(pkElements, kCloning);
    return pkElements;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiScreenElements::CopyMembers(
    NiScreenElements* destination, NiCloningProcess& cloning)
{
    NiTriShape::CopyMembers(destination, cloning);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00709DE0 XB1.2.1 0x825F8F60 PC1.2 0x008D5530 PC1.1 0x007003D0 PC1.0 0x00700630 XB1.0 ?.
void NiScreenElements::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTriShape::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiScreenElements::ms_RTTI.GetName()));
}

// Adapted from GameBryo 2.6 CoreLibs/NiMain/NiScreenElements.cpp.

//---------------------------------------------------------------------------
// streaming
//---------------------------------------------------------------------------
// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00709CD0 XB1.2.1 ? PC1.2 0x008FB870 PC1.1 0x007DF5A0 PC1.0 0x00700560 XB1.0 ?.
void NiScreenElements::LoadBinary(NiStream& kStream)
{
    NiTriShape::LoadBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00709CE0 XB1.2.1 ? PC1.2 0x008FB880 PC1.1 0x007DF5B0 PC1.0 0x007DF4E0 XB1.0 ?.
void NiScreenElements::LinkObject(NiStream& kStream)
{
    NiTriShape::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00709CF0 XB1.2.1 ? PC1.2 0x008FB890 PC1.1 0x007DF5C0 PC1.0 0x007DF4F0 XB1.0 ?.
bool NiScreenElements::RegisterStreamables(NiStream& kStream)
{
    return NiTriShape::RegisterStreamables(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00738890 XB1.2.1 ? PC1.2 0x008FB8A0 PC1.1 0x007DF5D0 PC1.0 0x007DF500 XB1.0 ?.
void NiScreenElements::SaveBinary(NiStream& kStream)
{
    NiTriShape::SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00709D00 XB1.2.1 ? PC1.2 0x008FB8B0 PC1.1 0x007DF5E0 PC1.0 0x007DF510 XB1.0 ?.
bool NiScreenElements::IsEqual(NiObject* pkObject)
{
    return NiTriShape::IsEqual(pkObject);
}

// FUNCTION PC1.2.1 0x00722720 XB1.2.1 0x82617B80 PC1.2 0x008EE040 PC1.1 0x007413D0 PC1.0 0x00741560 XB1.0 ?.

// FUNCTION PC1.2.1 0x00709D30 XB1.2.1 ? PC1.2 0x008D5480 PC1.1 0x00700330 PC1.0 0x00700590 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00709C70 XB1.2.1 ? PC1.2 0x008D5400 PC1.1 0x007002B0 PC1.0 0x00700500 XB1.0 ?.
NiObject* NiScreenElements::CreateObject()
{
    return new NiScreenElements;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00709C60 XB1.2.1 0x825F8DB8 PC1.2 0x008D53F0 PC1.1 0x007002A0 PC1.0 0x007004F0 XB1.0 ?.
void NiScreenElements::Draw(NiRenderer* pkRenderer)
{
    RenderImmediate(pkRenderer);
}

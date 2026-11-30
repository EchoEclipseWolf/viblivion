// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSScissorTriShape.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "TESShared/BSScissorTriShape.h"
#include "Types.h"

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00719AA0 XB1.2.1 ? PC1.2 F0x008E54C0 PC1.1 F0x007E5F20 PC1.0 F0x0072C050 XB1.0 ?.
void BSScissorTriShape::LoadBinary(NiStream& stream)
{
    NiTriBasedGeom::LoadBinary(stream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00719AB0 XB1.2.1 ? PC1.2 F0x008E2F50 PC1.1 F0x007E5F30 PC1.0 F0x0072C060 XB1.0 ?.
void BSScissorTriShape::LinkObject(NiStream& stream)
{
    NiTriBasedGeom::LinkObject(stream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00719AC0 XB1.2.1 ? PC1.2 F0x008E2F60 PC1.1 F0x007E5F40 PC1.0 F0x0072C070 XB1.0 ?.
bool BSScissorTriShape::RegisterStreamables(NiStream& stream)
{
    return NiTriBasedGeom::RegisterStreamables(stream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00717620 XB1.2.1 ? PC1.2 F0x008E54D0 PC1.1 F0x007E5F50 PC1.0 F0x0072C080 XB1.0 ?.
void BSScissorTriShape::SaveBinary(NiStream& stream)
{
    NiTriBasedGeom::SaveBinary(stream);
}

// Clips the shape to its scissor rectangle when the rectangle lies outside the [0, 1] range on an axis.
// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A1920 XB1.2.1 0x821CF9D8 PC1.2 0x004A17A0 PC1.1 0x00499C10 PC1.0 0x00499C90 XB1.0 ?.
void BSScissorTriShape::RenderImmediate(NiRenderer* pkRenderer)
{
    bool bScissor = false;
    if (kRect.bottom || kRect.top || kRect.left || kRect.right)
    {
        if ((kRect.left < 0 && kRect.right < 0) || (kRect.left > 1 && kRect.right > 1)
            || (kRect.top < 0 && kRect.bottom < 0) || (kRect.top > 1 && kRect.bottom > 1))
        {
            LPDIRECT3DDEVICE9 pDevice = ((NiDX9Renderer*)pkRenderer)->m_pkD3DDevice9;
            pDevice->SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
            ((NiDX9Renderer*)pkRenderer)->m_pkD3DDevice9->SetScissorRect((const RECT*)&kRect.left);
            bScissor = true;
        }
    }
    NiTriShape::RenderImmediate(pkRenderer);
    if (bScissor)
        ((NiDX9Renderer*)pkRenderer)->m_pkD3DDevice9->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void BSScissorTriShape::CopyMembers(BSScissorTriShape* pDest, NiCloningProcess& arCloneData)
{
    NiTriShape::CopyMembers(pDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A1870 XB1.2.1 0x825F8F00 PC1.2 0x004A16F0 PC1.1 0x00499D00 PC1.0 0x00499D80 XB1.0 ?.
NiObject* BSScissorTriShape::CreateClone(NiCloningProcess& arCloneData)
{
    BSScissorTriShape* pNode = new BSScissorTriShape;
    pNode->kRect = kRect;
    CopyMembers(pNode, arCloneData);
    return pNode;
}

// INIT PC1.2.1 0x009E0170 XB1.2.1 ? PC1.2 0x009DFE90 PC1.1 0x009A6610 PC1.0 0x0099EF50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B352A4 XB1.2.1 0x82AF1E4C PC1.2 0x00B352A4 PC1.1 0x00AF0D38 PC1.0 0x00AD9A20 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BSScissorTriShape, NiTriShape);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007406F0 XB1.2.1 ? PC1.2 F0x008E2F70 PC1.1 F0x007E5F60 PC1.0 F0x0072C090 XB1.0 ?.
bool BSScissorTriShape::IsEqual(NiObject* object)
{
    return NiTriBasedGeom::IsEqual(object);
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A1780 XB1.2.1 ? PC1.2 0x004A1600 PC1.1 0x00499B50 PC1.0 0x00499BD0 XB1.0 ?.
BSScissorTriShape::BSScissorTriShape(UInt16 usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor,
    NiPoint2* pkTexture, UInt16 usNumTextureSets, NiGeometryData::DataFlags eNBTMethod, UInt16 usTriangles, UInt16* pusTriList,
    SInt32 aiLeft, SInt32 aiTop, SInt32 aiRight, SInt32 aiBottom)
    : NiTriShape(usVertices, pkVertex, pkNormal, pkColor, pkTexture, usNumTextureSets, eNBTMethod, usTriangles, pusTriList)
{
    this->kRect.left = aiLeft;
    this->kRect.top = aiTop;
    this->kRect.right = aiRight;
    this->kRect.bottom = aiBottom;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
BSScissorTriShape::BSScissorTriShape()
{}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A17F0 XB1.2.1 ? PC1.2 0x004A1670 PC1.1 0x00499BD0 PC1.0 0x00499C50 XB1.0 ?.
void BSScissorTriShape::SetScissorRect(SInt32 aiLeft, SInt32 aiTop, SInt32 aiRight, SInt32 aiBottom)
{
    kRect.left = aiLeft;
    kRect.top = aiTop;
    kRect.right = aiRight;
    kRect.bottom = aiBottom;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A1820 XB1.2.1 ? PC1.2 0x004A16A0 PC1.1 0x00499C00 PC1.0 0x00499C80 XB1.0 ?.
void BSScissorTriShape::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTriShape::GetViewerStrings(pkStrings);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007226F0 XB1.2.1 ? PC1.2 F0x008EE010 PC1.1 F0x0072F550 PC1.0 F0x0072F800 XB1.0 ?.
void BSScissorTriShape::SetModelData(NiGeometryData* pkModelData)
{
    NiGeometry::SetModelData(pkModelData);
}

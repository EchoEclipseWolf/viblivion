// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A0A180 XB1.2.1 ? PC1.2 0x00A06190 PC1.1 0x009DE5E0 PC1.0 0x009CCF90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3FF0C XB1.2.1 0x82A85728 PC1.2 0x00BA4E0C PC1.1 0x00B63730 PC1.0 0x00B49AB0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiTriShapeDynamicData, NiTriShapeData);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072AB00 XB1.2.1 0x82621288 PC1.2 0x008F64D0 PC1.1 0x00762670 PC1.0 0x00762780 XB1.0 ?.
NiTriShapeDynamicData::NiTriShapeDynamicData(UInt16 usVertices, NiPoint3* pkVertex, NiPoint3* pkNormal, NiColorA* pkColor, NiPoint2* pkTexture, UInt16 usNumTextureSets, DataFlags eNBTMethod, UInt16 usTriangles, UInt16* pusTriList, UInt16 usActiveVertices, UInt16 usActiveTriangles) : 
    NiTriShapeData(usActiveVertices, pkVertex, pkNormal, pkColor, pkTexture, 
        usNumTextureSets, eNBTMethod, usActiveTriangles, pusTriList)
{   
    //  For NiClod, NiClodSkin, and NiTerrain, we pass the 
    // NiTriShapeData constructor 0 vertices and triangles so that it
    // doesn't try computing the bounding sphere on uninitialized data.  
    // After the constructor is called, we reset m_usVertices
    // and m_usTriangles to their maximum count.  This will be used
    // by AppendTextureSets in determining how many texture coordinates 
    // to allocate, and GetTextureSet(i) to return a pointer to the ith
    // texture set (used by the renderer).
    //  The active triangle and vertex counts are used by the renderer
    // during packing via calling the virtual functions
    // GetActiveVertexCount() and GetActiveTriangleCount().

    m_usActiveVertices = usActiveVertices;
    m_usActiveTriangles = usActiveTriangles;
    m_usVertices = usVertices;
    m_usTriangles = usTriangles;
    m_uiTriListLength = 3*m_usTriangles;

}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072ABA0 XB1.2.1 0x826212F8 PC1.2 0x008F6570 PC1.1 0x00762710 PC1.0 0x00762820 XB1.0 ?.
UInt16 NiTriShapeDynamicData::GetActiveVertexCount() const { return m_usActiveVertices; }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072ABB0 XB1.2.1 0x82621300 PC1.2 0x008F6580 PC1.1 0x00762720 PC1.0 0x00762830 XB1.0 ?.
UInt16 NiTriShapeDynamicData::GetActiveTriangleCount() const { return m_usActiveTriangles; }

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072ABC0 XB1.2.1 0x82621308 PC1.2 0x008F6590 PC1.1 0x00762730 PC1.0 0x00762840 XB1.0 ?.
void NiTriShapeDynamicData::GetStripData(UInt16& usStrips, const UInt16*& pusStripLengths, const UInt16*& pusTriList, UInt32& uiStripLengthSum) const
{
    usStrips = m_usActiveTriangles;
    pusStripLengths = NULL;
    pusTriList = m_pusTriList;
    uiStripLengthSum = 3 * m_usActiveTriangles;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072ABF0 XB1.2.1 0x82621338 PC1.2 0x008F65C0 PC1.1 0x00762760 PC1.0 0x00762870 XB1.0 ?.
NiObject* NiTriShapeDynamicData::CreateObject()
{
    return new NiTriShapeDynamicData;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072ACC0 XB1.2.1 0x82621440 PC1.2 0x008F66C0 PC1.1 0x00762840 PC1.0 0x00762970 XB1.0 ?.
void NiTriShapeDynamicData::LoadBinary(NiStream& kStream)
{
    NiTriShapeData::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_usActiveVertices);
    NiStreamLoadBinary(kStream, m_usActiveTriangles);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072AD20 XB1.2.1 0x826214B0 PC1.2 0x008F6720 PC1.1 0x007628A0 PC1.0 0x007629D0 XB1.0 ?.
void NiTriShapeDynamicData::SaveBinary(NiStream& kStream)
{
    NiTriShapeData::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_usActiveVertices);
    NiStreamSaveBinary(kStream, m_usActiveTriangles);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072AC80 XB1.2.1 0x826213B0 PC1.2 0x008F6660 PC1.1 0x007627D0 PC1.0 0x00762900 XB1.0 ?.
bool NiTriShapeDynamicData::IsEqual(NiObject* pkObject)
{
    if (!NiTriShapeData::IsEqual(pkObject))
        return false;

    NiTriShapeDynamicData* pkData = (NiTriShapeDynamicData*) pkObject;

    if (m_usActiveVertices != pkData->m_usActiveVertices ||
        m_usActiveTriangles != pkData->m_usActiveTriangles)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (NiTriShapeDynamicData::m_RTTI -> ms_RTTI).
// FUNCTION PC1.2.1 0x0072AD80 XB1.2.1 0x82621520 PC1.2 0x008F6780 PC1.1 0x00762900 PC1.0 0x00762A30 XB1.0 ?.
void NiTriShapeDynamicData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTriShapeData::GetViewerStrings(pkStrings);
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    pkStrings->Add(NiGetViewerString("m_usActiveVertices", m_usActiveVertices));
    pkStrings->Add(NiGetViewerString("m_usActiveTriangles", m_usActiveTriangles));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00703070 XB1.2.1 ? PC1.2 F0x008F6640 PC1.1 F0x007E23C0 PC1.0 F0x007628E0 XB1.0 ?.
void NiTriShapeDynamicData::LinkObject(NiStream& kStream)
{
    NiTriShapeData::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0072AC70 XB1.2.1 ? PC1.2 F0x008F6650 PC1.1 F0x007E23D0 PC1.0 F0x007628F0 XB1.0 ?.
bool NiTriShapeDynamicData::RegisterStreamables(NiStream& kStream)
{
    return NiTriShapeData::RegisterStreamables(kStream);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x0072AE50 XB1.2.1 ? PC1.2 0x008F6850 PC1.1 0x00766D90 PC1.0 0x00767080 XB1.0 ?.
void NiSkinInstance::DeformWithIterators(void*, void*, void*, void*, UInt32, NiPoint3*, NiPoint3*, UInt32)
{
}

// FUNCTION PC1.2.1 F0x0071FBE0 XB1.2.1 ? PC1.2 F0x008EB560 PC1.1 F0x0073D680 PC1.0 F0x0073D830 XB1.0 ?.
NiTriShapeDynamicData::~NiTriShapeDynamicData()
{
}

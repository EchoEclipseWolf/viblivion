// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/hkPackedNiTriStripsShape.cpp).
#include "BSHavok/bhkPackedNiTriStripsShape.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/hkPackedNiTriStripsShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "BSHavok/hkNormalTriangleShape.h"
#include <hkmath/basetypes/hkAabb.h>
#include <math.h>

// INIT PC1.2.1 0x00A12940 XB1.2.1 ? PC1.2 0x00A00AC0 PC1.1 0x009E45C0 PC1.0 0x009D2F90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8118 XB1.2.1 ? PC1.2 0x00B9CB18 PC1.1 0x00B65744 PC1.0 0x00B4BACC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(hkPackedNiTriStripsData, NiObject);

// FUNCTION PC1.2.1 0x008C47C0 XB1.2.1 0x827D7C70 PC1.2 0x0071CA80 PC1.1 0x007958D0 PC1.0 0x00795AB0 XB1.0 ?.
hkPackedNiTriStripsData::~hkPackedNiTriStripsData()
{
    if (paTriData)
        delete[] paTriData;
    if (paVertData)
        delete[] paVertData;
    if (paSubPartData)
        delete[] paSubPartData;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x006E7270 XB1.2.1 ? PC1.2 F0x009741F0 PC1.1 F0x00774AF0 PC1.0 F0x0072AB40 XB1.0 ?.
bool hkPackedNiTriStripsData::RegisterStreamables(NiStream& arStream)
{
    return NiObject::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C4DD0 XB1.2.1 0x827D8340 PC1.2 0x0071D0B0 PC1.1 0x00795E10 PC1.0 0x00796020 XB1.0 ?.
void hkPackedNiTriStripsData::SaveBinary(NiStream& arStream)
{
    NiStreamSaveBinary(arStream, uiKeyCount);
    NiStreamSaveBinary(arStream, paTriData, uiKeyCount);
    NiStreamSaveBinary(arStream, uiVertCount);
    NiStreamSaveBinary(arStream, paVertData, uiVertCount);
    NiStreamSaveBinary(arStream, usPartCount);
    NiStreamSaveBinary(arStream, paSubPartData, (unsigned int)usPartCount);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C4840 XB1.2.1 0x827D7D28 PC1.2 0x0071CB20 PC1.1 0x00795900 PC1.0 0x00795B10 XB1.0 ?.
NiObject* hkPackedNiTriStripsData::CreateObject()
{
    return new hkPackedNiTriStripsData;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008C4950 XB1.2.1 ? PC1.2 0x0071CC30 PC1.1 0x007959F0 PC1.0 0x00795C00 XB1.0 ?.
void hkPackedNiTriStripsShape::CopyCinfo(hkPackedNiTriStripsShapeCinfo* apInfo)
{
    apInfo->fRadius = fRadius;
    apInfo->vScale = vScale;
    apInfo->spData = spTriStripsData;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C4ED0 XB1.2.1 0x827D8478 PC1.2 0x0071D1B0 PC1.1 0x00795F00 PC1.0 0x00796110 XB1.0 ?.
void hkPackedNiTriStripsData::LoadBinary(NiStream& arStream)
{
    // Locals src: OR PDB
    unsigned int aswapSize1[7] = { 2, 2, 2, 2, 4, 4, 4 };
    NiStreamLoadBinary(arStream, uiKeyCount);
    paTriData = new TriangleData[uiKeyCount];
    arStream.Istr().BinaryRead(paTriData, uiKeyCount * sizeof(TriangleData), aswapSize1, 7);
    unsigned int aswapSize2[1] = { 4 };
    {
        NiStreamLoadBinary(arStream, uiVertCount);
        NiPoint3* pVertices = new NiPoint3[uiVertCount];
        paVertData = pVertices;
        arStream.Istr().BinaryRead(pVertices, uiVertCount * sizeof(NiPoint3), aswapSize2, 1);
    }
    {
        NiStreamLoadBinary(arStream, usPartCount);
        SubPartData* pSubParts = new SubPartData[usPartCount];
        paSubPartData = pSubParts;
        arStream.Istr().BinaryRead(pSubParts, usPartCount * sizeof(SubPartData), aswapSize2, 1);
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C48A0 XB1.2.1 0x827D80E0 PC1.2 0x0071CB80 PC1.1 0x00795950 PC1.0 0x00795B60 XB1.0 ?.
hkPackedNiTriStripsShape::hkPackedNiTriStripsShape(hkPackedNiTriStripsShapeCinfo& arInfo)
{
    spTriStripsData = arInfo.spData;
    fRadius = arInfo.fRadius;
    vScale.getQuad() = arInfo.vScale.getQuad();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C4820 XB1.2.1 ? PC1.2 0x0071CAE0 PC1.1 0x007958F0 PC1.0 0x00795AD0 XB1.0 ?.
bool hkPackedNiTriStripsData::IsEqual(NiObject* apObject)
{
    return apObject == this;
}

// FUNCTION PC1.2.1 0x008C49C0 XB1.2.1 0x827D7D90 PC1.2 0x0071CCA0 PC1.1 0x00795A50 PC1.0 0x00795C60 XB1.0 ?.
hkPackedNiTriStripsShape::~hkPackedNiTriStripsShape()
{
    spTriStripsData = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008C4830 XB1.2.1 ? PC1.2 F0x00418E80 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
hkShapeType hkPackedNiTriStripsShape::getType() const
{
    return HK_SHAPE_TRIANGLE_COLLECTION;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
hkShapeKey hkPackedNiTriStripsShape::getFirstKey() const
{
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C4A70 XB1.2.1 ? PC1.2 0x0071CD50 PC1.1 0x00795AF0 PC1.0 0x00795D00 XB1.0 ?.
hkShapeKey hkPackedNiTriStripsShape::getNextKey(hkShapeKey aOldKey) const
{
    UInt32 subPart = aOldKey >> 24;
    hkPackedNiTriStripsData* pData = spTriStripsData;
    UInt32 triIndex = (aOldKey & 0xFFFFFF) + 1;
    if (triIndex >= pData->uiKeyCount)
        return HK_INVALID_SHAPE_KEY;

    UInt32 uivertTotal = 0;
    for (int i = 0; i <= (int)subPart; i++)
        uivertTotal += pData->paSubPartData[i].uiNumVerts;
    if (pData->paTriData[triIndex].us1 >= uivertTotal)
        subPart++;
    return (triIndex & 0xFFFFFF) | (subPart << 24);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C4AD0 XB1.2.1 0x827D7EB8 PC1.2 0x0071CDB0 PC1.1 0x00795B50 PC1.0 0x00795D60 XB1.0 ?.
const hkShape* hkPackedNiTriStripsShape::getChildShape(hkShapeKey aKey, hkShapeCollection::ShapeBuffer& arBuffer) const
{
    UInt32 triIndex = aKey & 0xFFFFFF;
    if (triIndex >= spTriStripsData->uiKeyCount)
        return HK_NULL;

    const TriangleData* triData = spTriStripsData->paTriData + triIndex;
    hkNormalTriangleShape* pShape = new (&arBuffer) hkNormalTriangleShape(fRadius);

    NiPoint3 pnt = spTriStripsData->paVertData[triData->us1];
    NI2HKNS(pShape->m_vertexA, pnt);
    pnt = spTriStripsData->paVertData[triData->us2];
    NI2HKNS(pShape->m_vertexB, pnt);
    pnt = spTriStripsData->paVertData[triData->us3];
    NI2HKNS(pShape->m_vertexC, pnt);

    hkReal fScale = vScale.getSimdAt(0);
    if (fScale != 1.0f)
    {
        pShape->m_vertexA.mul4(vScale);
        pShape->m_vertexB.mul4(vScale);
        pShape->m_vertexC.mul4(vScale);
    }

    hkVector4 v1;
    pShape->Normal = NI2HKNS(v1, triData->vNormal);
    return pShape;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C4C70 XB1.2.1 ? PC1.2 0x0071CF50 PC1.1 0x00795CC0 PC1.0 0x00795ED0 XB1.0 ?.
unsigned int hkPackedNiTriStripsShape::getCollisionFilterInfo(unsigned int aKey) const
{
    hkPackedNiTriStripsData* pData = spTriStripsData;
    int subPart = aKey >> 24;
    if (subPart >= (int)pData->usPartCount)
        return 0;
    return pData->paSubPartData[subPart].uiFilter;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C4CA0 XB1.2.1 0x827D81F0 PC1.2 0x0071CF80 PC1.1 0x00795CF0 PC1.0 0x00795F00 XB1.0 ?.
void hkPackedNiTriStripsShape::getAabb(const hkTransform& arLocalToWorld, float afTolerance, hkAabb& arOut) const
{
    arOut.m_min.set(HK_REAL_MAX, HK_REAL_MAX, HK_REAL_MAX, 0.0f);
    arOut.m_max.set(-HK_REAL_MAX, -HK_REAL_MAX, -HK_REAL_MAX, 0.0f);
    arOut.m_min = hkVector4(HK_REAL_MAX, HK_REAL_MAX, HK_REAL_MAX, 0.0f);
    arOut.m_max = hkVector4(-HK_REAL_MAX, -HK_REAL_MAX, -HK_REAL_MAX, 0.0f);

    for (UInt32 i = 0; i < spTriStripsData->uiVertCount; i++)
    {
        hkVector4 vlocal;
        NI2HKNS(vlocal, spTriStripsData->paVertData[i]);
        vlocal.mul4(vScale);
        hkVector4 vworld;
        vworld.setTransformedPos(arLocalToWorld, vlocal);
        arOut.m_min.setMin4(arOut.m_min, hkVector4(vworld));
        arOut.m_max.setMax4(arOut.m_max, vworld);
    }

    hkVector4 kExpand;
    kExpand.setAll(fRadius + afTolerance);
    arOut.m_min.setSub4(arOut.m_min, kExpand);
    arOut.m_max.add4(kExpand);
}


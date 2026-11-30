// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/hkNiTriStripsShape.cpp).
#include "BSHavok/bhkConvert.h"
#include "BSHavok/hkNiTriStripsShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "BSHavok/hkNormalTriangleShape.h"

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00915D00 XB1.2.1 0x8283A550 PC1.2 0x0076E020 PC1.1 0x00807B30 PC1.0 0x00807A00 XB1.0 ?.
const hkShape* hkNiTriStripsShape::getChildShape(hkShapeKey aKey, hkShapeCollection::ShapeBuffer& arBuffer) const
{
    NiTriStripsData* pdata = (NiTriStripsData*)pShapesA.m_pBase[aKey >> 20].spGeom;
    const UInt16* lens = pdata->GetStripLengths();
    UInt16 usStrips = pdata->GetStripCount();
    const UInt16* conn = pdata->GetStripLists();
    const NiPoint3* verts = pdata->GetVertices();
    const NiPoint3* pnormals = pdata->GetNormals();
    UInt32 triangleIndex = aKey & 0xFFFFF;
    UInt16 usstrip;
    for (usstrip = 0; usstrip < usStrips && triangleIndex >= UInt32(lens[usstrip] - 2); usstrip++)
    {
        triangleIndex -= lens[usstrip] - 2;
        conn += lens[usstrip];
    }
    conn += triangleIndex;
    UInt16 i0 = *conn++;
    UInt16 i1 = *conn++;
    UInt16 i2 = *conn;

    if (i0 == i1 || i0 == i2 || i1 == i2)
        return 0;

    const NiPoint3& kA = verts[i0];
    const NiPoint3& kB = verts[i1];
    const NiPoint3& kC = verts[i2];
    hkNormalTriangleShape* ptriangleShape = new (&arBuffer) hkNormalTriangleShape(m_radius);

    hkVector4 v;
    const hkVector4& rScale = Scale;
    v(0) = NI2HK(kA.x); v(1) = NI2HK(kA.y); v(2) = NI2HK(kA.z);
    v.mul4(rScale);
    ptriangleShape->setVertex(0, v);
    v(0) = NI2HK(kB.x); v(1) = NI2HK(kB.y); v(2) = NI2HK(kB.z);
    v.mul4(rScale);
    ptriangleShape->setVertex(1, v);
    v(0) = NI2HK(kC.x); v(1) = NI2HK(kC.y); v(2) = NI2HK(kC.z);
    v.mul4(rScale);
    ptriangleShape->setVertex(2, v);
    if (pnormals)
    {
        UInt32 iindex = i0;
        NiPoint3 tnormal = pnormals[iindex] + pnormals[i1] + pnormals[i2];
        tnormal *= 0.3333333f;
        v(0) = tnormal.x; v(1) = tnormal.y; v(2) = tnormal.z;
        ptriangleShape->Normal = v;
        return ptriangleShape;
    }
    ptriangleShape->CalcNormal();
    return ptriangleShape;
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00916310 XB1.2.1 0x8283AB10 PC1.2 0x0076E630 PC1.1 0x008080C0 PC1.0 0x00807F90 XB1.0 ?.
void hkNiTriStripsShape::getCinfo(hkNiTriStripsShapeCinfo& arInfo) const
{
    arInfo.m_radius = m_radius;
    bhkNiTriStripsPartArray* pParts = (bhkNiTriStripsPartArray*)&arInfo.pShapesA;
    pParts->RemoveAll();
    arInfo.Scale.FromHK(&Scale);
    for (int i = 0; i < getNumSubparts(); ++i)
    {
        hkNiTriStripsData* pPart = &pShapesA.m_pBase[i];
        SInt32 I = pParts->m_uiSize;
        if (I >= pParts->m_uiMaxSize)
            pParts->SetSize(pParts->m_uiGrowBy + I);
        pParts->SetAt(I, *pPart);
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x009162E0 XB1.2.1 0x8283AA80 PC1.2 0x0076E600 PC1.1 0x00808090 PC1.0 0x00807F60 XB1.0 ?.
// FUNCTION PC1.2.1 0x009161D0 XB1.2.1 0x8283A988 PC1.2 0x0076E4F0 PC1.1 0x00807F90 PC1.0 0x00807E60 XB1.0 ?.
hkNiTriStripsShape::hkNiTriStripsShape(hkNiTriStripsShapeCinfo& arInfo)
    : pShapesA(0, 1)
{
    m_radius = arInfo.m_radius;
    hkVector4 hkv;
    hkv(0) = arInfo.Scale(0);
    hkv(1) = arInfo.Scale(1);
    hkv(2) = arInfo.Scale(2);
    hkv(3) = arInfo.Scale(3);
    Scale = hkv;
    NiTLargeArray<hkNiTriStripsData>* pParts = &pShapesA;
    for (int i = 0; i < (int)arInfo.pShapesA.m_uiSize; ++i)
    {
        hkNiTriStripsData* rdata = &arInfo.getAt(i);
        SInt32 I = pParts->m_uiSize;
        if (I >= pParts->m_uiMaxSize)
            pParts->SetSize(pParts->m_uiGrowBy + I);
        pParts->SetAt(I, *rdata);
    }
}

// FUNCTION PC1.2.1 0x00916150 XB1.2.1 ? PC1.2 0x0076E470 PC1.1 0x00807F20 PC1.0 0x00807DF0 XB1.0 ?.
hkNiTriStripsShape::~hkNiTriStripsShape()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008C4830 XB1.2.1 ? PC1.2 F0x00418E80 PC1.1 F0x00417FD0 PC1.0 F0x00807960 XB1.0 ?.
hkShapeType hkNiTriStripsShape::getType() const
{
    return HK_SHAPE_TRIANGLE_COLLECTION;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
hkShapeKey hkNiTriStripsShape::getFirstKey() const
{
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00915C60 XB1.2.1 0x8283A4B0 PC1.2 0x0076DF80 PC1.1 0x00807AA0 PC1.0 0x00807970 XB1.0 ?.
hkShapeKey hkNiTriStripsShape::getNextKey(hkShapeKey aOldKey) const
{
    hkShapeCollection::ShapeBuffer buffer;
    UInt32 key = aOldKey;
    do
    {
        ++key;
        UInt32 uiPart = key >> 20;
        NiTriStripsData* pData = (NiTriStripsData*)pShapesA.m_pBase[uiPart].spGeom;
        if ((int)(key & 0xFFFFF) >= (int)pData->GetTriangleCount())
            key = (uiPart + 1) << 20;
        if ((int)(key >> 20) >= getNumSubparts())
            return (hkShapeKey)-1;
    } while (!getChildShape(key, buffer));
    return key;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00915FC0 XB1.2.1 0x8283A7E8 PC1.2 0x0076E2E0 PC1.1 0x00807DA0 PC1.0 0x00807C70 XB1.0 ?.
unsigned int hkNiTriStripsShape::getCollisionFilterInfo(unsigned int aKey) const
{
    return pShapesA.m_pBase[aKey >> 20].iFilter;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00915FE0 XB1.2.1 0x8283A800 PC1.2 0x0076E300 PC1.1 0x00807DC0 PC1.0 0x00807C90 XB1.0 ?.
void hkNiTriStripsShape::getAabb(const hkTransform& arLocalToWorld, float afTolerance, hkAabb& arOut) const
{
    arOut.m_min(0) = HK_REAL_MAX;
    arOut.m_min(1) = HK_REAL_MAX;
    arOut.m_min(2) = HK_REAL_MAX;
    arOut.m_min(3) = 0.0f;
    arOut.m_max(0) = -HK_REAL_MAX;
    arOut.m_max(1) = -HK_REAL_MAX;
    arOut.m_max(2) = -HK_REAL_MAX;
    arOut.m_max(3) = 0.0f;
    hkVector4 kInit;
    kInit(0) = HK_REAL_MAX;
    kInit(1) = HK_REAL_MAX;
    kInit(2) = HK_REAL_MAX;
    kInit(3) = 0.0f;
    arOut.m_min = kInit;
    kInit(0) = -HK_REAL_MAX;
    kInit(1) = -HK_REAL_MAX;
    kInit(2) = -HK_REAL_MAX;
    kInit(3) = 0.0f;
    arOut.m_max = kInit;

    for (int i = 0; i < getNumSubparts(); i++)
    {
        const NiTriBasedGeomData*pdata = (const NiTriStripsData*)pShapesA.m_pBase[i].spGeom;
        const NiPoint3* pverts = pdata->GetVertices();
        SInt32 I = pdata->GetVertexCount();
        for (UInt32 j = 0; j < I; j++)
        {
            hkVector4 vlocal;
            vlocal(0) = NI2HK(pverts[j].x);
            vlocal(1) = NI2HK(pverts[j].y);
            vlocal(2) = NI2HK(pverts[j].z);
            vlocal.setMul4(vlocal, Scale);
            hkVector4 vworld;
            vworld.setTransformedPos(arLocalToWorld, vlocal);
            const hkVector4& rWorld = vworld;
            arOut.m_min.setMin4(arOut.m_min, rWorld);
            arOut.m_max.setMax4(arOut.m_max, rWorld);
        }
    }

    hkVector4 kExpand;
    kExpand.setAll(m_radius + afTolerance);
    arOut.m_min.setSub4(arOut.m_min, kExpand);
    arOut.m_max.add4(kExpand);
}

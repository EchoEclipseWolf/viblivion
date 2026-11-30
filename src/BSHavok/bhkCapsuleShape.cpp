// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCapsuleShape.cpp).
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkMemory.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/shape/Capsule/hkCapsuleShape.h>
#include <hkinternal/collide/util/hkCollideTriangleUtil.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/linear/hkTransform.h>
#include <hkmath/linear/hkVector4Util.h>
#include <hkvisualize/shape/hkDisplayCapsule.h>
#include <intrin.h>
#include <math.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"
#include <hkmath/basetypes/hkSphere.h>
#include <xmmintrin.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkVector4& bhkCapsuleShape::GethkVertex(SInt32 aiInd)
{
    if (this && phkObject)
        return aiInd ? (**this)->getVertex(1) : (**this)->getVertex(0);
    return hkVector4Zero;
}

// INIT PC1.2.1 0x00A125C0 XB1.2.1 ? PC1.2 0x00A00740 PC1.1 0x009DDC80 PC1.0 0x009CC630 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7FD8 XB1.2.1 0x82AEC4AC PC1.2 0x00B9C9D8 PC1.1 0x00B634C8 PC1.0 0x00B49848 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkCapsuleShape, bhkConvexShape);

// FUNCTION PC1.2.1 0x00563BB0 XB1.2.1 0x822BBE78 PC1.2 0x00563B30 PC1.1 0x005575B0 PC1.0 0x00557C00 XB1.0 ?.
bhkCapsuleShape::bhkCapsuleShape(hkCapsuleShapeCinfo* arInfo)
{
    Init(arInfo);
    ++iCount;
}

// FUNCTION PC1.2.1 0x008B6650 XB1.2.1 0x827C1C68 PC1.2 0x0070EA70 PC1.1 0x0075DEA0 PC1.0 0x0075DEE0 XB1.0 ?.
bhkCapsuleShape::bhkCapsuleShape()
{
    ++iCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008B6780 XB1.2.1 0x827C1E10 PC1.2 0x0070EBA0 PC1.1 0x0075DFC0 PC1.0 0x0075E000 XB1.0 ?.
NiObject* bhkCapsuleShape::CreateObject()
{
    return new bhkCapsuleShape;
}

// FUNCTION PC1.2.1 0x00563C60 XB1.2.1 0x822BBEE8 PC1.2 0x00563BE0 PC1.1 0x00557660 PC1.0 0x00557CB0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BDBE0 XB1.2.1 0x822BBEE0 PC1.2 0x00716B10 PC1.1 0x00557650 PC1.0 0x00557CA0 XB1.0 ?.
UInt32 bhkCapsuleShape::QCinfoSize()
{
    return 0x30;
}

// GLOBAL PC1.2.1 0x00BA7FD4 XB1.2.1 ? PC1.2 0x00B9C9D4 PC1.1 0x00B634C4 PC1.0 0x00B49844 XB1.0 ?. Name src: OR PDB
UInt32 bhkCapsuleShape::iCount;

// Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B6A40 XB1.2.1 0x827C2090 PC1.2 0x0070EE20 PC1.1 0x0075E200 PC1.0 0x0075E250 XB1.0 ?.
bhkCapsuleShape::bhkCapsuleShape(const NiPoint3& arVA, const NiPoint3& arVB, float afRad)
{
    hkVector4 hkva;
    hkva(0) = NI2HK(arVA.x);
    hkva(1) = NI2HK(arVA.y);
    hkva(2) = NI2HK(arVA.z);
    hkVector4 hkvb;
    hkvb(0) = NI2HK(arVB.x);
    hkvb(1) = NI2HK(arVB.y);
    hkvb(2) = NI2HK(arVB.z);
    Init(hkva, hkvb, NI2HK(afRad));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B6B90 XB1.2.1 0x827C2240 PC1.2 0x0070EF70 PC1.1 0x0075E350 PC1.0 0x0075E3A0 XB1.0 ?.
void bhkCapsuleShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        bhkVector4 hkb = ((hkCapsuleShapeCinfo*)apInfo)->m_vertexB;
        hkVector4 hka;
        ((hkCapsuleShapeCinfo*)apInfo)->m_vertexA.ToHK(hka);
        Init(hka, hkb, ((hkCapsuleShapeCinfo*)apInfo)->m_radius);
    }
    PostInit(apInfo);
}

// FUNCTION PC1.2.1 0x008B66C0 XB1.2.1 0x827C1BD0 PC1.2 0x0070EAE0 PC1.1 0x0075DF10 PC1.0 0x0075DF50 XB1.0 ?.
bhkCapsuleShape::~bhkCapsuleShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B6730 XB1.2.1 0x827C1CD0 PC1.2 0x0070EB50 PC1.1 0x0075DF70 PC1.0 0x0075DFB0 XB1.0 ?.
void bhkCapsuleShape::GetCinfo(hkCapsuleShapeCinfo& arInfo)
{
    bhkConvexShape::GetCinfo(arInfo);
    arInfo.m_vertexA.FromHK(&GethkVertex(0));
    arInfo.m_vertexB.FromHK(&GethkVertex(1));
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B67F0 XB1.2.1 0x827C1E58 PC1.2 0x0070EC10 PC1.1 0x0075E020 PC1.0 0x0075E060 XB1.0 ?.
NiObject* bhkCapsuleShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkCapsuleShape* pobj = new bhkCapsuleShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// FUNCTION PC1.2.1 0x00564030 XB1.2.1 ? PC1.2 0x00563FB0 PC1.1 0x00557990 PC1.0 0x00558020 XB1.0 ?.
hkCapsuleShapeCinfo::hkCapsuleShapeCinfo()
{
    m_vertexA.set(0.0f, 0.0f, 0.0f, 0.0f);
    m_vertexB.set(1.0f, 0.0f, 0.0f, 0.0f);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B68B0 XB1.2.1 0x827C1EF8 PC1.2 0x0070ECD0 PC1.1 0x0075E0D0 PC1.0 0x0075E110 XB1.0 ?.
void bhkCapsuleShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkCapsuleShapeCinfo* pi = (hkCapsuleShapeCinfo*)CreateCinfo(bcreated);
    if (pi)
    {
        float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        if (fscale != 1.0f)
        {
            pi->m_vertexA.mul4(fscale);
            pi->m_vertexB.mul4(fscale);
            pi->m_radius *= fscale;
        }
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B6B40 XB1.2.1 0x827C2150 PC1.2 0x0070EF20 PC1.1 0x0075E2F0 PC1.0 0x0075E340 XB1.0 ?.
hkSerializableCinfo* bhkCapsuleShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkCapsuleShapeCinfo* pkInfo = new hkCapsuleShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B6980 XB1.2.1 0x827C1FD0 PC1.2 0x0070ED70 PC1.1 0x0075E170 PC1.0 0x0075E1B0 XB1.0 ?.
void bhkCapsuleShape::Init(const hkVector4& arTop, const hkVector4& arBottom, float afRad)
{
    hkCapsuleShape* po = new hkCapsuleShape(arTop, arBottom, afRad);
    SethkObject(po);
    po->removeReference();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B6A30 XB1.2.1 ? PC1.2 F0x0071C1F0 PC1.1 F0x00766A70 PC1.0 0x0075E240 XB1.0 ?.
void bhkCapsuleShape::LoadBinary(NiStream& arStream)
{
    bhkConvexShape::LoadBinary(arStream);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B7110 XB1.2.1 0x827C26B0 PC1.2 0x0070F4F0 PC1.1 0x0075E820 PC1.0 0x0075E870 XB1.0 ?.
void bhkCapsuleShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B6C20 XB1.2.1 0x827C2308 PC1.2 0x0070F000 PC1.1 0x0075E3D0 PC1.0 0x0075E420 XB1.0 ?.
void bhkCapsuleShape::BuildDisplayGeometry(NiNode* apNode)
{
    hkCapsuleShapeCinfo ci;
    GetCinfo(ci);
    hkVector4 hka;
    hkVector4 hkb;
    hkDisplayCapsule* pcap = new hkDisplayCapsule(ci.m_vertexA.ToHK(hka), ci.m_vertexB.ToHK(hkb), ci.m_radius, 6, 1);
    pcap->buildGeometry();
    hkGeometry* pgeom = pcap->getGeometry();
    if (pgeom)
        BuildDisplayFromhkGeometry(apNode, pgeom, "bhkCapsuleShape");
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008B66A0 XB1.2.1 ? PC1.2 0x0070EAC0 PC1.1 0x0075DEF0 PC1.0 0x0075DF30 XB1.0 ?.
void DeleteHavokConvexShape(void* apObject)
{
    hkMemory::getInstance().deallocateChunk(apObject, static_cast<hkReferencedObject*>(apObject)->m_memSizeAndFlags, (HK_MEMORY_CLASS)8);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B6DC0 XB1.2.1 0x827C2450 PC1.2 0x0070F1A0 PC1.1 0x0075E550 PC1.0 0x0075E5A0 XB1.0 ?.
bool bhkCapsuleShape::GetClosestPoints(const hkSphere& arSphere, const hkTransform& arTrans, hkContactPoint& arCPoint)
{
    hkCapsuleShape* pcapsule = this ? (hkCapsuleShape*)phkObject : 0;
    hkTransform kTransform = arTrans;
    hkVector4 pcapsB[2];
    const hkVector4* pVertex = &pcapsule->getVertex(0);
    hkVector4Util::transformPoints(kTransform, pVertex, 2, pcapsB);
    hkCollideTriangleUtil::ClosestPointLineSegResult result;
    hkCollideTriangleUtil::closestPointLineSeg(arSphere.getPositionAndRadius(), pcapsB[0], pcapsB[1], result);
    const hkVector4& rposA = result.m_pointOnEdge;
    float radiusSum = arSphere.getRadius() + pcapsule->getRadius();
    hkVector4 norm;
    norm.setSub4(arSphere.getPositionAndRadius(), rposA);
    float fDistSq = norm.lengthSquared3();
    float fRadiusSq = radiusSum * radiusSum;
    if (fDistSq >= fRadiusSq)
        return false;
    float dist;
    if (fDistSq > 0.0f)
    {
        dist = (float)sqrt(fDistSq);
        float fW = arCPoint.m_separatingNormal(3);
        norm.normalize3();
        arCPoint.setSeparatingNormal(norm);
        arCPoint.m_separatingNormal(3) = fW;
    }
    else
    {
        dist = 0.0f;
        hkVector4 edge;
        edge.setSub4(pcapsB[1], pcapsB[0]);
        hkVector4 aMinusB = arCPoint.getSeparatingNormal();
        hkVector4Util::calculatePerpendicularVector(edge, aMinusB);
        aMinusB.normalize3();
        float fW = arCPoint.m_separatingNormal(3);
        arCPoint.setSeparatingNormal(aMinusB);
        arCPoint.m_separatingNormal(3) = fW;
    }
    float fScale = pcapsule->getRadius() - dist;
    arCPoint.getPosition().setAddMul4(arSphere.getPositionAndRadius(), arCPoint.getSeparatingNormal(), fScale);
    arCPoint.m_separatingNormal(3) = dist - radiusSum;
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
void bhkCapsuleShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        operator delete(pInfo);
        pInfo = 0;
    }
}

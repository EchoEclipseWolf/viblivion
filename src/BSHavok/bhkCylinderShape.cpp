// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCylinderShape.cpp).
#include "BSHavok/bhkCylinderShape.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkcollide/shape/Cylinder/hkCylinderShape.h>
#include <hkvisualize/shape/hkDisplayCylinder.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkVector4& bhkCylinderShape::GethkVertex(SInt32 aiInd)
{
    if (this && phkObject)
        return aiInd ? (**this)->getVertex(1) : (**this)->getVertex(0);
    return hkVector4Zero;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkCylinderShape::GetCylinderRadius()
{
    return (this && phkObject) ? (**this)->getCylinderRadius() : 0.0f;
}

// INIT PC1.2.1 0x00A129B0 XB1.2.1 ? PC1.2 0x00A00B30 PC1.1 0x009E4640 PC1.0 0x009D3010 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8144 XB1.2.1 ? PC1.2 0x00B9CB44 PC1.1 0x00B65770 PC1.0 0x00B4BAF8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkCylinderShape, bhkConvexShape);

// FUNCTION PC1.2.1 0x008C7FB0 XB1.2.1 0x827DBB10 PC1.2 0x00720290 PC1.1 0x00798DF0 PC1.0 0x00798FD0 XB1.0 ?.
bhkCylinderShape::bhkCylinderShape()
{
    ++iCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C8100 XB1.2.1 0x827DBD60 PC1.2 0x007203E0 PC1.1 0x00798F20 PC1.0 0x00799110 XB1.0 ?.
NiObject* bhkCylinderShape::CreateObject()
{
    return new bhkCylinderShape;
}

// FUNCTION PC1.2.1 0x008C83E0 XB1.2.1 ? PC1.2 0x007206C0 PC1.1 0x007991C0 PC1.0 0x007993B0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA8140 XB1.2.1 ? PC1.2 0x00B9CB40 PC1.1 0x00B6576C PC1.0 0x00B4BAF4 XB1.0 ?. Name src: OR PDB
UInt32 bhkCylinderShape::iCount;

// FUNCTION PC1.2.1 0x008C8010 XB1.2.1 0x827DBB80 PC1.2 0x007202F0 PC1.1 0x00798E50 PC1.0 0x00799040 XB1.0 ?.
bhkCylinderShape::~bhkCylinderShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C8080 XB1.2.1 0x827DBBF8 PC1.2 0x00720360 PC1.1 0x00798EB0 PC1.0 0x007990A0 XB1.0 ?.
void bhkCylinderShape::GetCinfo(hkCylinderShapeCinfo& arInfo)
{
    bhkConvexShape::GetCinfo(arInfo);
    arInfo.m_vertexA.FromHK(&GethkVertex(0));
    arInfo.m_vertexB.FromHK(&GethkVertex(1));
    arInfo.fCylinderRadius = GetCylinderRadius();
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C8170 XB1.2.1 0x827DBDA8 PC1.2 0x00720450 PC1.1 0x00798F80 PC1.0 0x00799170 XB1.0 ?.
NiObject* bhkCylinderShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkCylinderShape* pobj = new bhkCylinderShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// FUNCTION PC1.2.1 0x008C8390 XB1.2.1 0x827DC098 PC1.2 0x00720670 PC1.1 0x00799170 PC1.0 0x00799360 XB1.0 ?.
hkCylinderShapeCinfo::hkCylinderShapeCinfo()
    : fCylinderRadius(0.0f)
{
    m_vertexA.set(0.0f, 0.0f, 0.0f, 0.0f);
    m_vertexB.set(1.0f, 0.0f, 0.0f, 0.0f);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C8230 XB1.2.1 0x827DBE48 PC1.2 0x00720510 PC1.1 0x00799030 PC1.0 0x00799220 XB1.0 ?.
void bhkCylinderShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkCylinderShapeCinfo* pi = (hkCylinderShapeCinfo*)CreateCinfo(bcreated);
    if (pi)
    {
        float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        if (fscale != 1.0f)
        {
            pi->m_vertexA.mul4(fscale);
            pi->m_vertexB.mul4(fscale);
            pi->fCylinderRadius *= fscale;
        }
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C8400 XB1.2.1 ? PC1.2 0x007206E0 PC1.1 0x007991E0 PC1.0 0x007993D0 XB1.0 ?.
hkSerializableCinfo* bhkCylinderShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkCylinderShapeCinfo* pkInfo = new hkCylinderShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C8660 XB1.2.1 0x827DC3B0 PC1.2 0x00720940 PC1.1 0x00799410 PC1.0 0x00799600 XB1.0 ?.
void bhkCylinderShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    hkCylinderShapeCinfo ci;
    GetCinfo(ci);
    apStrings->Add(NiGetViewerString("RAD", ci.fCylinderRadius));
    NiPoint3 pnt;
    bhkVector4 hkv;
    hkv = ci.m_vertexA;
    HK2NINS(&pnt, &hkv.AsHk());
    apStrings->Add(pnt.GetViewerString("VA"));
    hkv = ci.m_vertexB;
    HK2NINS(&pnt, &hkv.AsHk());
    apStrings->Add(pnt.GetViewerString("VB"));
#else
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    hkCylinderShapeCinfo ci;
    GetCinfo(ci);
    apStrings->Add(NiGetViewerString("RAD", ci.fCylinderRadius));
    NiPoint3 pnt;
    __declspec(align(16)) char acCopy[sizeof(bhkVector4)];
    bhkVector4& hkv = *reinterpret_cast<bhkVector4*>(acCopy);
    hkv = ci.m_vertexA;
    HK2NINS(&pnt, &hkv.AsHk());
    apStrings->Add(pnt.GetViewerString("VA"));
    hkv = ci.m_vertexB;
    HK2NINS(&pnt, &hkv.AsHk());
    apStrings->Add(pnt.GetViewerString("VB"));
#endif
}

// Default convex radius of Havok shapes.

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C82D0 XB1.2.1 0x827DBF20 PC1.2 0x007205B0 PC1.1 0x007990D0 PC1.0 0x007992C0 XB1.0 ?.
void bhkCylinderShape::Init(const hkVector4& arTop, const hkVector4& arBottom, float afRad)
{
    hkCylinderShape* po = new hkCylinderShape(arTop, arBottom, afRad, hkConvexShapeDefaultRadius);
    SethkObject(po);
    po->removeReference();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C8460 XB1.2.1 0x827DC198 PC1.2 0x00720740 PC1.1 0x00799240 PC1.0 0x00799430 XB1.0 ?.
void bhkCylinderShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkCylinderShapeCinfo* pkInfo = (hkCylinderShapeCinfo*)apInfo;
        bhkVector4 hkvb = pkInfo->m_vertexB;
        hkVector4 hkva;
        pkInfo->m_vertexA.ToHK(hkva);
        Init(hkva, hkvb, pkInfo->fCylinderRadius);
    }
    PostInit(apInfo);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
void bhkCylinderShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkCylinderShapeCinfo* pi = (hkCylinderShapeCinfo*)pInfo;
        if (pi)
            g_formHeap.FreeIfNotNull((char*)pi - ((UInt8*)pi)[-1]);
        pInfo = 0;
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B6A30 XB1.2.1 ? PC1.2 F0x0071C1F0 PC1.1 F0x00766A70 PC1.0 F0x0075E240 XB1.0 ?.
void bhkCylinderShape::LoadBinary(NiStream& arStream)
{
    bhkConvexShape::LoadBinary(arStream);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C84F0 XB1.2.1 0x827DC260 PC1.2 0x007207D0 PC1.1 0x007992C0 PC1.0 0x007994B0 XB1.0 ?.
void bhkCylinderShape::BuildDisplayGeometry(NiNode* apNode)
{
    hkCylinderShapeCinfo ci;
    GetCinfo(ci);
    hkVector4 hkva;
    hkVector4 hkvb;
    hkDisplayCylinder* pcap = new hkDisplayCylinder(ci.m_vertexA.ToHK(hkva), ci.m_vertexB.ToHK(hkvb), ci.fCylinderRadius, 9, 1);
    pcap->buildGeometry();
    hkGeometry* pgeom = pcap->getGeometry();
    if (pgeom)
        BuildDisplayFromhkGeometry(apNode, pgeom, "bhkCylinderShape");
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkConvexTransformShape.cpp).
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkConvexTransformShape.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkcollide/shape/ConvexTransform/hkConvexTransformShape.h>
#include <intrin.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkConvexShape* bhkConvexTransformShape::GetChildhkShape()
{
    hkConvexTransformShape* ps = **this;
    return ps ? ps->getChildShape() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkTransform& bhkConvexTransformShape::GethkTransform()
{
    hkConvexTransformShape* ps = **this;
    return ps ? ps->getTransform() : hkTransform::getIdentity();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkConvexTransformShape::GetTransform(hkTransform& arTransform)
{
    hkConvexTransformShape* ps = **this;
    arTransform = ps ? ps->m_transform : hkTransform::getIdentity();
}

// INIT PC1.2.1 0x00A129F0 XB1.2.1 ? PC1.2 0x00A00B70 PC1.1 0x009E4680 PC1.0 0x009D3050 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA815C XB1.2.1 ? PC1.2 0x00B9CB5C PC1.1 0x00B65788 PC1.0 0x00B4BB10 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkConvexTransformShape, bhkConvexShape);

// Converts a Havok rotation to a Gamebryo matrix.

// Converts a Havok vector to a Gamebryo point.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008C93F0 XB1.2.1 0x827DD318 PC1.2 0x007216D0 PC1.1 0x0079A110 PC1.0 0x0079A300 XB1.0 ?.
NiObject* bhkConvexTransformShape::CreateObject()
{
    return new bhkConvexTransformShape;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C9AF0 XB1.2.1 0x827DDC18 PC1.2 0x00721DD0 PC1.1 0x0079A790 PC1.0 0x0079A9D0 XB1.0 ?.
void bhkConvexTransformShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    NiTransform nit;
    const hkTransform& kTransform = GethkTransform();
    HK2NI(&nit.m_Rotate, &kTransform);
    HK2NI(&nit.m_Translate, &kTransform.getTranslation());
    apStrings->Add(nit.m_Translate.GetViewerString("Trans"));
    apStrings->Add(nit.m_Rotate.GetViewerString("Rot"));
    bhkShape* ps = GetChildShape();
    if (ps)
        ps->GetViewerStrings(apStrings);
}

// FUNCTION PC1.2.1 0x008C92B0 XB1.2.1 0x827DD170 PC1.2 0x00721590 PC1.1 0x00799FF0 PC1.0 0x0079A240 XB1.0 ?.
bhkConvexTransformShape::bhkConvexTransformShape()
{
    ++iCount;
}

// FUNCTION PC1.2.1 0x008C98C0 XB1.2.1 ? PC1.2 0x00721BA0 PC1.1 0x0079A580 PC1.0 0x0079A760 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA8158 XB1.2.1 ? PC1.2 0x00B9CB58 PC1.1 0x00B65784 PC1.0 0x00B4BB0C XB1.0 ?. Name src: OR PDB
UInt32 bhkConvexTransformShape::iCount;

// FUNCTION PC1.2.1 0x008C9310 XB1.2.1 0x827DD1E0 PC1.2 0x007215F0 PC1.1 0x0079A050 PC1.0 0x0079A2A0 XB1.0 ?.
bhkConvexTransformShape::~bhkConvexTransformShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C9380 XB1.2.1 0x827DD258 PC1.2 0x00721660 PC1.1 0x0079A0B0 PC1.0 0x0079A780 XB1.0 ?.
void bhkConvexTransformShape::GetCinfo(hkConvexTransformShapeCinfo& arInfo)
{
    bhkConvexShape::GetCinfo(arInfo);
    arInfo.m_childShape = const_cast<hkConvexShape*>(GetChildhkShape());
    GetTransform(arInfo.m_transform);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C9460 XB1.2.1 0x827DD360 PC1.2 0x00721740 PC1.1 0x0079A170 PC1.0 0x0079A360 XB1.0 ?.
NiObject* bhkConvexTransformShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkConvexTransformShape* pobj = new bhkConvexTransformShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bhkShape* bhkConvexTransformShape::GetChildShape()
{
    hkConvexTransformShape* ps = **this;
    const hkShape* pChild = ps ? ps->m_childShape : 0;
    return (bhkShape*)(pChild ? pChild->getUserData() : 0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C9520 XB1.2.1 0x827DD400 PC1.2 0x00721800 PC1.1 0x0079A220 PC1.0 0x0079A410 XB1.0 ?.
void bhkConvexTransformShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    hkConvexTransformShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        bhkShape* ps = (bhkShape*)(pi->m_childShape ? pi->m_childShape->getUserData() : 0);
        float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        bool bcreated;
        if (fscale != 1.0f)
        {
            __m128 kScale = _mm_set_ss(fscale);
            kScale = _mm_shuffle_ps(kScale, kScale, 0);
            pi->m_transform.getTranslation().getQuad() = _mm_mul_ps(kScale, pi->m_transform.getTranslation().getQuad());
            bcreated = true;
        }
        else
        {
            bcreated = ps && !ps->CanShare(arCloneData);
        }
        if (bcreated)
        {
            bhkShape* pClone = (bhkShape*)ps->CreateClone(arCloneData);
            pi->m_childShape = pClone ? (hkConvexShape*)pClone->GethkObject() : 0;
        }
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C98E0 XB1.2.1 0x827DD9C0 PC1.2 0x00721BC0 PC1.1 0x0079A5A0 PC1.0 0x0079A7E0 XB1.0 ?.
hkSerializableCinfo* bhkConvexTransformShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkConvexTransformShapeCinfo* pkInfo = new hkConvexTransformShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
void bhkConvexTransformShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkConvexTransformShapeCinfo* pi = (hkConvexTransformShapeCinfo*)pInfo;
        if (pi)
            g_formHeap.FreeIfNotNull((char*)pi - ((UInt8*)pi)[-1]);
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C95F0 XB1.2.1 0x827DD518 PC1.2 0x007218D0 PC1.1 0x0079A2D0 PC1.0 0x0079A4C0 XB1.0 ?.
void bhkConvexTransformShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkConvexTransformShapeCinfo* pkInfo = (hkConvexTransformShapeCinfo*)apInfo;
        hkConvexTransformShape* po = new hkConvexTransformShape((hkConvexShape*)pkInfo->m_childShape, pkInfo->m_transform);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
        bhkShape* ps = GetChildShape();
        if (ps)
            eMaterial = ps->QMaterial();
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C96D0 XB1.2.1 0x827DD618 PC1.2 0x007219B0 PC1.1 0x0079A390 PC1.0 0x0079A580 XB1.0 ?.
void bhkConvexTransformShape::LoadBinary(NiStream& arStream)
{
    arStream.ReadLinkID();
    bhkConvexShape::LoadBinary(arStream);
    hkConvexTransformShapeCinfo* pi = QCinfoPtr();
    if (pi)
        pi->m_childShape = 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C9710 XB1.2.1 0x827DD698 PC1.2 0x007219F0 PC1.1 0x0079A3D0 PC1.0 0x0079A5C0 XB1.0 ?.
void bhkConvexTransformShape::LinkObject(NiStream& arStream)
{
    hkConvexTransformShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        bhkShape* ps = (bhkShape*)arStream.GetObjectFromLinkID();
        pi->m_childShape = ps ? (hkConvexShape*)ps->GethkObject() : 0;
    }
    bhkShape::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C9770 XB1.2.1 0x827DD700 PC1.2 0x00721A50 PC1.1 0x0079A420 PC1.0 0x0079A610 XB1.0 ?.
bool bhkConvexTransformShape::RegisterStreamables(NiStream& arStream)
{
    bhkShape* ps = GetChildShape();
    if (ps)
        ps->RegisterStreamables(arStream);
    return bhkConvexShape::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008C97B0 XB1.2.1 0x827DD788 PC1.2 0x00721A90 PC1.1 0x0079A460 PC1.0 0x0079A650 XB1.0 ?.
void bhkConvexTransformShape::SaveBinary(NiStream& arStream)
{
    arStream.SaveLinkID(GetChildShape());
    bhkShape::SaveBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008A1ED0 XB1.2.1 ? PC1.2 F0x006F9520 PC1.1 0x0079A4A0 PC1.0 F0x00757C80 XB1.0 ?.
bool bhkConvexTransformShape::IsEqual(NiObject* apObject)
{
    return bhkShape::IsEqual(apObject);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkConvexTransformShape::AddbhkShapeRef()
{
    bhkShape* psc = GetChildShape();
    if (psc)
        psc->IncRefCount();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkConvexTransformShape::RembhkShapeRef()
{
    bhkShape* psc = GetChildShape();
    if (psc)
        psc->DecRefCount();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C97F0 XB1.2.1 0x827DD880 PC1.2 0x00721AD0 PC1.1 0x0079A4B0 PC1.0 0x0079A690 XB1.0 ?.
void bhkConvexTransformShape::Link(bool abAttach)
{
    if (abAttach)
        AddbhkShapeRef();
    else
        RembhkShapeRef();
    bhkShape::Link(abAttach);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008C9880 XB1.2.1 0x827DD930 PC1.2 0x00721B60 PC1.1 0x0079A540 PC1.0 0x0079A720 XB1.0 ?.
bool bhkConvexTransformShape::CanShare(NiCloningProcess& arCloneData)
{
    bool bres = bhkShape::CanShare(arCloneData);
    if (bres)
    {
        bhkShape* ps = GetChildShape();
        if (ps)
            bres = ps->CanShare(arCloneData);
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008C9980 XB1.2.1 0x827DDAB8 PC1.2 0x00721C60 PC1.1 0x0079A640 PC1.0 0x0079A880 XB1.0 ?.
void bhkConvexTransformShape::BuildDisplayGeometry(NiNode* apNode)
{
    hkTransform kTransform;
    GetTransform(kTransform);
    NiTransform nit;
    HK2NI(&nit.m_Rotate, &kTransform);
    HK2NI(&nit.m_Translate, &kTransform.getTranslation());
    NiNode* pnode = new NiNode(0);
    pnode->SetName("bhkConvexTransformShape");
    apNode->AttachChild(pnode, false);
    pnode->SetTranslate(nit.m_Translate);
    pnode->SetRotate(nit.m_Rotate);
    bhkShape* ps = GetChildShape();
    if (ps)
        ps->BuildDisplayGeometry(pnode);
}


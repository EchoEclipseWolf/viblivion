// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkTransformShape.cpp).
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkcollide/shape/Transform/hkTransformShape.h>
#include <intrin.h>
#include "Types.h"

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkShape* bhkTransformShape::GetChildhkShape()
{
    hkTransformShape* ps = **this;
    return ps ? ps->getChildShape() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkTransform& bhkTransformShape::GethkTransform()
{
    hkTransformShape* ps = **this;
    return ps ? ps->getTransform() : hkTransform::getIdentity();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkTransformShape::GetTransform(hkTransform& arTransform)
{
    hkTransformShape* ps = **this;
    arTransform = ps ? ps->m_transform : hkTransform::getIdentity();
}

// INIT PC1.2.1 0x00A122C0 XB1.2.1 ? PC1.2 0x00A00440 PC1.1 0x009DD3F0 PC1.0 0x009CBDA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D68 XB1.2.1 0x82AEC4CC PC1.2 0x00B9C768 PC1.1 0x00B62F60 PC1.0 0x00B492E0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkTransformShape, bhkShape);

// FUNCTION PC1.2.1 0x00563B90 XB1.2.1 0x827DD1E0 PC1.2 0x00563B10 PC1.1 0x00557590 PC1.0 0x00557BE0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00563B80 XB1.2.1 0x827DD1D8 PC1.2 0x00563B00 PC1.1 0x00557580 PC1.0 0x00557BD0 XB1.0 ?.
UInt32 bhkTransformShape::QCinfoSize()
{
    return 0x50;
}

// GLOBAL PC1.2.1 0x00BA7D64 XB1.2.1 ? PC1.2 0x00B9C764 PC1.1 0x00B62F5C PC1.0 0x00B492DC XB1.0 ?. Name src: OR PDB
UInt32 bhkTransformShape::iCount;

// Converts a Havok rotation to a Gamebryo matrix.

// Converts a Havok vector to a Gamebryo point.

// FUNCTION PC1.2.1 0x008A1B10 XB1.2.1 0x827C6618 PC1.2 0x006F9F70 PC1.1 0x00733C40 PC1.0 0x00733DF0 XB1.0 ?.
bhkTransformShape::~bhkTransformShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A20A0 XB1.2.1 ? PC1.2 0x006FA4F0 PC1.1 0x007340F0 PC1.0 0x007342A0 XB1.0 ?.
void bhkTransformShape::GetCinfo(hkTransformShapeCinfo& arInfo)
{
    bhkShape::GetCinfo(*(hkSphereRepShapeCinfo*)&arInfo);
    arInfo.m_childShape = const_cast<hkShape*>(GetChildhkShape());
    hkTransform kTransform;
    GetTransform(kTransform);
    bhkTransform* pOut = &arInfo.m_transform;
    pOut->Rot.Col0.FromHK(&kTransform.getRotation().getColumn(0));
    pOut->Rot.Col1.FromHK(&kTransform.getRotation().getColumn(1));
    pOut->Rot.Col2.FromHK(&kTransform.getRotation().getColumn(2));
    pOut->Trans.FromHK(&kTransform.getTranslation());
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008A1B80 XB1.2.1 ? PC1.2 0x006F9FE0 PC1.1 0x00733CA0 PC1.0 0x00733E50 XB1.0 ?.
NiObject* bhkTransformShape::CreateObject()
{
    return new bhkTransformShape;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1C20 XB1.2.1 0x827DD360 PC1.2 0x006FA080 PC1.1 0x00733D30 PC1.0 0x00733EE0 XB1.0 ?.
NiObject* bhkTransformShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkTransformShape* pobj = new bhkTransformShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// FUNCTION PC1.2.1 0x00564B70 XB1.2.1 ? PC1.2 0x00564AD0 PC1.1 0x00557E00 PC1.0 0x00558450 XB1.0 ?.
hkTransformShapeCinfo::hkTransformShapeCinfo()
{
    m_childShape = 0;
    bhkVector4* pRotation = &m_transform.Rot.Col0;
    pRotation[0].fY = 0.0f; pRotation[0].fZ = 0.0f; pRotation[0].fW = 0.0f;
    pRotation[1].fX = 0.0f; pRotation[1].fY = 0.0f; pRotation[1].fZ = 0.0f; pRotation[1].fW = 0.0f;
    pRotation[2].fX = 0.0f; pRotation[2].fY = 0.0f; pRotation[2].fZ = 0.0f; pRotation[2].fW = 0.0f;
    m_transform.Rot.Col0.fX = 1.0f;
    m_transform.Rot.Col1.fY = 1.0f;
    m_transform.Rot.Col2.fZ = 1.0f;
    m_transform.Trans.set(0.0f, 0.0f, 0.0f, 0.0f);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bhkShape* bhkTransformShape::GetChildShape()
{
    hkTransformShape* ps = **this;
    hkShape* pChild = ps ? const_cast<hkShape*>(ps->m_childShape) : 0;
    bhkShape* pWrapper = (bhkShape*)(pChild ? pChild->getUserData() : 0);
    return pWrapper;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1D00 XB1.2.1 0x827C6890 PC1.2 0x006FA160 PC1.1 0x00733E00 PC1.0 0x00733FB0 XB1.0 ?.
void bhkTransformShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    hkTransformShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        bhkShape* ps = (bhkShape*)(pi->m_childShape ? pi->m_childShape->getUserData() : 0);
        float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        bool bcreated;
        if (fscale != 1.0f)
        {
            pi->m_transform.Trans.mul4(fscale);
            bcreated = true;
        }
        else
        {
            bcreated = ps && !ps->CanShare(arCloneData);
        }
        if (bcreated)
        {
            bhkShape* pnewS = (bhkShape*)ps->CreateClone(arCloneData);
            pi->m_childShape = pnewS ? (hkShape*)pnewS->GethkObject() : 0;
        }
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A23D0 XB1.2.1 0x827C70A0 PC1.2 0x006FA820 PC1.1 0x007343C0 PC1.0 0x00734570 XB1.0 ?.
hkSerializableCinfo* bhkTransformShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkTransformShapeCinfo* pkInfo = new hkTransformShapeCinfo;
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
void bhkTransformShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkTransformShapeCinfo* pi = (hkTransformShapeCinfo*)pInfo;
        if (pi)
            g_formHeap.FreeIfNotNull((char*)pi - ((UInt8*)pi)[-1]);
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2160 XB1.2.1 0x827C6E30 PC1.2 0x006FA5B0 PC1.1 0x00734190 PC1.0 0x00734340 XB1.0 ?.
void bhkTransformShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkTransformShapeCinfo* pkInfo = (hkTransformShapeCinfo*)apInfo;
        hkTransform hkt;
        hkTransformShape* po = new hkTransformShape(pkInfo->m_childShape, pkInfo->m_transform.ToHK(hkt));
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
        bhkShape* ps = GetChildShape();
        if (ps)
            eMaterial = ps->QMaterial();
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1DB0 XB1.2.1 ? PC1.2 0x006FA210 PC1.1 0x00733EA0 PC1.0 0x00734050 XB1.0 ?.
void bhkTransformShape::LoadBinary(NiStream& arStream)
{
    arStream.ReadLinkID();
    bhkShape::LoadBinary(arStream);
    hkTransformShapeCinfo* pi = QCinfoPtr();
    if (pi)
        pi->m_childShape = 0;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1DF0 XB1.2.1 0x827C6A40 PC1.2 0x006FA250 PC1.1 0x00733EE0 PC1.0 0x00734090 XB1.0 ?.
void bhkTransformShape::LinkObject(NiStream& arStream)
{
    hkTransformShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        bhkShape* ps = (bhkShape*)arStream.GetObjectFromLinkID();
        pi->m_childShape = ps ? (hkShape*)ps->GethkObject() : 0;
    }
    bhkShape::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1E50 XB1.2.1 0x827C6AA8 PC1.2 0x006FA2B0 PC1.1 0x00733F30 PC1.0 0x007340E0 XB1.0 ?.
bool bhkTransformShape::RegisterStreamables(NiStream& arStream)
{
    bhkShape* ps = GetChildShape();
    if (ps)
        ps->RegisterStreamables(arStream);
    return bhkShape::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A1E90 XB1.2.1 0x827C6B30 PC1.2 0x006FA2F0 PC1.1 0x00733F70 PC1.0 0x00734120 XB1.0 ?.
void bhkTransformShape::SaveBinary(NiStream& arStream)
{
    arStream.SaveLinkID(GetChildShape());
    bhkShape::SaveBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A1ED0 XB1.2.1 ? PC1.2 F0x006F9520 PC1.1 F0x0079A4A0 PC1.0 F0x00757C80 XB1.0 ?.
bool bhkTransformShape::IsEqual(NiObject* apObject)
{
    return bhkShape::IsEqual(apObject);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A2430 XB1.2.1 0x827C7140 PC1.2 0x006FA880 PC1.1 0x00734420 PC1.0 0x007345D0 XB1.0 ?.
void bhkTransformShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkShape::GetViewerStrings(apStrings);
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

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkTransformShape::AddbhkShapeRef()
{
    bhkShape* psc = GetChildShape();
    if (psc)
        psc->IncRefCount();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkTransformShape::RembhkShapeRef()
{
    bhkShape* psc = GetChildShape();
    if (psc)
        psc->DecRefCount();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A1EE0 XB1.2.1 0x827C6C28 PC1.2 0x006FA330 PC1.1 0x00733FB0 PC1.0 0x00734160 XB1.0 ?.
void bhkTransformShape::Link(bool abAttach)
{
    if (abAttach)
        AddbhkShapeRef();
    else
        RembhkShapeRef();
    bhkShape::Link(abAttach);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1F70 XB1.2.1 0x827C6CD8 PC1.2 0x006FA3C0 PC1.1 0x00734040 PC1.0 0x007341F0 XB1.0 ?.
bool bhkTransformShape::CanShare(NiCloningProcess& arCloneData)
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
// FUNCTION PC1.2.1 0x008A2260 XB1.2.1 0x827C6F40 PC1.2 0x006FA6B0 PC1.1 0x00734270 PC1.0 0x00734420 XB1.0 ?.
void bhkTransformShape::BuildDisplayGeometry(NiNode* apNode)
{
    hkTransform kTransform;
    GetTransform(kTransform);
    NiTransform nit;
    HK2NI(&nit.m_Rotate, &kTransform);
    HK2NI(&nit.m_Translate, &kTransform.getTranslation());
    NiNode* pnode = new NiNode(0);
    pnode->SetName("bhkTransformShape");
    apNode->AttachChild(pnode, false);
    pnode->SetTranslate(nit.m_Translate);
    pnode->SetRotate(nit.m_Rotate);
    bhkShape* ps = GetChildShape();
    if (ps)
        ps->BuildDisplayGeometry(pnode);
}


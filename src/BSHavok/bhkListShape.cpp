// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkListShape.cpp).
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkConvexVerticesShape.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkcollide/shape/ConvexList/hkConvexListShape.h>
#include <hkcollide/shape/List/hkListShape.h>
#include <intrin.h>
#include "BSHavok/bhkCharacterListener.h"

// INIT PC1.2.1 0x00A122A0 XB1.2.1 ? PC1.2 0x00A00420 PC1.1 0x009DD3D0 PC1.0 0x009CBD80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D5C XB1.2.1 0x82AEC5E4 PC1.2 0x00B9C75C PC1.1 0x00B62F54 PC1.0 0x00B492D4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkListShape, bhkShapeCollection);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008A0EF0 XB1.2.1 0x827D59C0 PC1.2 0x006F9340 PC1.1 0x007330B0 PC1.0 0x00733280 XB1.0 ?.
NiObject* bhkListShape::CreateObject()
{
    return new bhkListShape;
}

// FUNCTION PC1.2.1 0x008904C0 XB1.2.1 0x82798EE8 PC1.2 0x006E88B0 PC1.1 0x00719220 PC1.0 0x0071A4D0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA7D58 XB1.2.1 ? PC1.2 0x00B9C758 PC1.1 0x00B62F50 PC1.0 0x00B492D0 XB1.0 ?. Name src: OR PDB
UInt32 bhkListShape::iCount;

// FUNCTION PC1.2.1 0x008A0E80 XB1.2.1 0x827D5970 PC1.2 0x006F92D0 PC1.1 0x00733050 PC1.0 0x00733220 XB1.0 ?.
bhkListShape::~bhkListShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A16D0 XB1.2.1 0x827D5C68 PC1.2 0x006F9B30 PC1.1 0x00733800 PC1.0 0x007339D0 XB1.0 ?.
void bhkListShape::GetCinfo(hkListShapeCinfo& arInfo)
{
    bhkShapeCollection::GetCinfo(arInfo);
    UInt32 ishapes = GetNumChildShapes();
    arInfo.m_childShapes.clear();
    arInfo.m_childShapes.setSize(ishapes);
    arInfo.m_childShapeFilterInfo.setSize(ishapes);
    UInt32 key = GetFirstKey();
    for (UInt32 I = 0; I < ishapes; ++I)
    {
        arInfo.m_childShapes.m_data[I] = GetChildhkShape(I);
        arInfo.m_childShapeFilterInfo.m_data[I] = GetCollisionFilterInfo(key);
        key = GetNextKey(key);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A0FA0 XB1.2.1 0x827D5A38 PC1.2 0x006F93F0 PC1.1 0x00733140 PC1.0 0x00733310 XB1.0 ?.
NiObject* bhkListShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkListShape* pobj = new bhkListShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 bhkListShape::GetNumChildShapes()
{
    hkListShape* ps = **this;
    return ps ? ps->getNumChildShapes() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkShape* bhkListShape::GetChildhkShape(SInt32 aiAt)
{
    hkListShape* ps = **this;
    return ps ? const_cast<hkShape*>(ps->m_childInfo.m_data[aiAt].m_shape) : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bhkShape* bhkListShape::GetChildShape(SInt32 aiAt)
{
    hkShape* pShape = GetChildhkShape(aiAt);
    bhkShape* pResult = (bhkShape*)(pShape ? pShape->getUserData() : 0);
    return pResult;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsListChildKindOf(const NiRTTI* apType, NiObject* apObject)
{
    const NiRTTI* pRTTI = apObject->GetRTTI();
    while (pRTTI)
    {
        if (pRTTI == apType)
            return true;
        pRTTI = pRTTI->GetBaseRTTI();
    }
    return false;
}

// FUNCTION PC1.2.1 0x00893510 XB1.2.1 0x8279A070 PC1.2 0x006EB920 PC1.1 0x0071C160 PC1.0 0x0071D440 XB1.0 ?.
hkListShapeCinfo::~hkListShapeCinfo()
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A10D0 XB1.2.1 0x827D5AF8 PC1.2 0x006F9530 PC1.1 0x00733260 PC1.0 0x00733430 XB1.0 ?.
void bhkListShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    hkListShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        for (int I = 0; I < pi->m_childShapes.m_size; ++I)
        {
            hkShape* bcreated = pi->m_childShapes.m_data[I];
            bhkShape* ps = (bhkShape*)(bcreated ? bcreated->getUserData() : 0);
            if (ps && !ps->CanShare(arCloneData))
            {
                bhkShape* pnewS = (bhkShape*)ps->CreateClone(arCloneData);
                pi->m_childShapes.m_data[I] = pnewS ? (hkShape*)pnewS->GethkObject() : 0;
            }
        }
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A17E0 XB1.2.1 0x827D66C8 PC1.2 0x006F9C40 PC1.1 0x00733900 PC1.0 0x00733AD0 XB1.0 ?.
hkSerializableCinfo* bhkListShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkListShapeCinfo* pkInfo = new hkListShapeCinfo;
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
// FUNCTION PC1.2.1 0x008A1AE0 XB1.2.1 0x827D69C8 PC1.2 0x006F9F40 PC1.1 0x00733C20 PC1.0 0x00733DC0 XB1.0 ?.
void bhkListShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkListShapeCinfo* pi = (hkListShapeCinfo*)pInfo;
        if (pi)
            delete pi;
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A1170 XB1.2.1 0x827D5E20 PC1.2 0x006F95D0 PC1.1 0x007332F0 PC1.0 0x007334C0 XB1.0 ?.
void bhkListShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkListShapeCinfo* pkInfo = (hkListShapeCinfo*)apInfo;
        UInt32 ishapes = pkInfo->m_childShapes.m_size;
        hkShape** psp = pkInfo->m_childShapes.m_data;
        bool bConvex = true;
        for (UInt32 I = 0; I < ishapes; ++I)
        {
            hkShape* pShape = pkInfo->m_childShapes.m_data[I];
            bhkShape* ps = (bhkShape*)(pShape ? pShape->getUserData() : 0);
            if (ps && !IsListChildKindOf(&bhkConvexVerticesShape::ms_RTTI, ps) && !IsListChildKindOf(&bhkBoxShape::ms_RTTI, ps))
            {
                bConvex = false;
                break;
            }
        }
        hkListShape* po;
        if (bConvex)
            po = new hkConvexListShape((const hkConvexShape* const*)psp, ishapes);
        else
            po = new hkListShape((const hkShape* const*)psp, ishapes);
        UInt32 key = po->getFirstKey();
        UInt32 iFilters = pkInfo->m_childShapeFilterInfo.m_size;
        if (ishapes >= iFilters)
            ishapes = iFilters;
        for (UInt32 I = 0; I < ishapes; ++I)
        {
            po->setCollisionFilterInfo(key, pkInfo->m_childShapeFilterInfo.m_data[I]);
            po->getNextKey(key);
        }
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1090 XB1.2.1 0x827D5BF0 PC1.2 0x006F94E0 PC1.1 0x00733220 PC1.0 0x007333F0 XB1.0 ?.
void bhkListShape::LoadBinary(NiStream& arStream)
{
    arStream.ReadMultipleLinkIDs();
    bhkShape::LoadBinary(arStream);
    hkListShapeCinfo* pi = QCinfoPtr();
    if (pi)
        bhkStream::LoadBinary(arStream, pi->m_childShapeFilterInfo);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A15C0 XB1.2.1 0x827D6778 PC1.2 0x006F9A20 PC1.1 0x00733700 PC1.0 0x007338D0 XB1.0 ?.
void bhkListShape::LinkObject(NiStream& arStream)
{
    hkListShapeCinfo* pi = QCinfoPtr();
    UInt32 ilinks = arStream.GetLinkCount();
    if (pi)
    {
        pi->m_childShapes.clearAndDeallocate();
        pi->m_childShapes.reserve(ilinks);
        for (UInt32 i = 0; i < ilinks; i++)
        {
            bhkShape* ps = (bhkShape*)arStream.GetObjectFromLinkID();
            if (ps)
                pi->m_childShapes.pushBack((hkShape*)ps->GethkObject());
        }
    }
    bhkShape::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1320 XB1.2.1 0x827D6020 PC1.2 0x006F9780 PC1.1 0x00733480 PC1.0 0x00733650 XB1.0 ?.
bool bhkListShape::RegisterStreamables(NiStream& arStream)
{
    UInt32 icount = GetNumChildShapes();
    for (UInt32 I = 0; I < icount; ++I)
    {
        bhkShape* ps = GetChildShape(I);
        if (ps)
            ps->RegisterStreamables(arStream);
    }
    return bhkShapeCollection::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008A1850 XB1.2.1 0x827D60E0 PC1.2 0x006F9CB0 PC1.1 0x00733970 PC1.0 0x00733B40 XB1.0 ?.
void bhkListShape::SaveBinary(NiStream& arStream)
{
    hkListShapeCinfo* pi = QCinfoPtr();
    hkArray<hkShape*> shapes;
    hkArray<UInt32> filters;
    if (pi)
    {
        pi->m_childShapes.swap(shapes);
        pi->m_childShapeFilterInfo.swap(filters);
    }
    UInt32 ishapes = shapes.m_size;
    NiStreamSaveBinary(arStream, ishapes);
    for (UInt32 I = 0; I < ishapes; ++I)
    {
        hkShape* pShape = shapes[I];
        arStream.SaveLinkID(pShape ? (NiObject*)(uintptr_t)pShape->m_userData : 0);
    }
    bhkShape::SaveBinary(arStream);
    bhkStream::SaveBinary(arStream, filters);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008A1ED0 XB1.2.1 ? PC1.2 0x006F9520 PC1.1 F0x0079A4A0 PC1.0 F0x00757C80 XB1.0 ?.
bool bhkListShape::IsEqual(NiObject* apObject)
{
    return bhkShape::IsEqual(apObject);
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1A00 XB1.2.1 0x827D68C0 PC1.2 0x006F9E60 PC1.1 0x00733B10 PC1.0 0x00733CE0 XB1.0 ?.
void bhkListShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkShapeCollection::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    int ishapes = GetNumChildShapes();
    apStrings->Add(NiGetViewerString("Shapes", ishapes));
    char ptmp[32];
    for (int I = 0; I < ishapes; ++I)
        sprintf(ptmp, "Shape%d", I);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1390 XB1.2.1 0x827D6298 PC1.2 0x006F97F0 PC1.1 0x007334E0 PC1.0 0x007336B0 XB1.0 ?.
void bhkListShape::AddbhkShapeRef()
{
    SInt32 ishapes = GetNumChildShapes();
    while (ishapes)
    {
        --ishapes;
        bhkShape* psc = GetChildShape(ishapes);
        if (psc)
            psc->IncRefCount();
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A13E0 XB1.2.1 0x827D6350 PC1.2 0x006F9840 PC1.1 0x00733530 PC1.0 0x00733700 XB1.0 ?.
void bhkListShape::RembhkShapeRef()
{
    SInt32 ishapes = GetNumChildShapes();
    while (ishapes)
    {
        --ishapes;
        bhkShape* psc = GetChildShape(ishapes);
        if (psc)
            psc->DecRefCount();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A1440 XB1.2.1 0x827D6420 PC1.2 0x006F98A0 PC1.1 0x00733590 PC1.0 0x00733760 XB1.0 ?.
void bhkListShape::Link(bool abAttach)
{
    if (abAttach)
        AddbhkShapeRef();
    else
        RembhkShapeRef();
    bhkShape::Link(abAttach);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A1470 XB1.2.1 0x827D6478 PC1.2 0x006F98D0 PC1.1 0x007335C0 PC1.0 0x00733790 XB1.0 ?.
bool bhkListShape::CanShare(NiCloningProcess& arCloneData)
{
    bool bres = bhkShape::CanShare(arCloneData);
    if (bres)
    {
        int ishapes = GetNumChildShapes();
        for (int i = 0; bres && i < ishapes; ++i)
        {
            bhkShape* ps = GetChildShape(i);
            if (ps)
                bres &= ps->CanShare(arCloneData);
        }
    }
    return bres;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008A14F0 XB1.2.1 0x827D6558 PC1.2 0x006F9950 PC1.1 0x00733640 PC1.0 0x00733810 XB1.0 ?.
void bhkListShape::BuildDisplayGeometry(NiNode* apNode)
{
    int ishapes = GetNumChildShapes();
    for (int i = 0; i < ishapes; ++i)
    {
        bhkShape* ps = GetChildShape(i);
        if (ps)
            ps->BuildDisplayGeometry(apNode);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008A1560 XB1.2.1 0x827D6610 PC1.2 0x006F99C0 PC1.1 0x007336A0 PC1.0 0x00733870 XB1.0 ?.
MATERIAL_TYPE bhkListShape::QSubMaterial(UInt32 aiKey)
{
    if (aiKey != 0xFFFFFFFF && aiKey <= GetNumChildShapes())
    {
        bhkShape* ps = GetChildShape(aiKey);
        if (ps)
            return ps->QMaterial();
    }
    return (MATERIAL_TYPE)eMaterial;
}


// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkShapeKey bhkListShape::GetFirstKey()
{
    hkListShape* ps = **this;
    return ps ? ps->getFirstKey() : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkShapeKey bhkListShape::GetNextKey(hkShapeKey aiOldKey)
{
    hkListShape* ps = **this;
    return ps ? ps->getNextKey(aiOldKey) : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 bhkListShape::GetCollisionFilterInfo(hkShapeKey aiKey)
{
    hkListShape* ps = **this;
    return ps ? ps->getCollisionFilterInfo(aiKey) : 0;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBvTreeShape.cpp).
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkHeightFieldShape.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapeCollection.h"
#include "BSHavok/bhkSphereRepShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/shape/bvTree/hkBvTreeShape.h>
#include <intrin.h>

// FUNCTION PC1.2.1 0x00532CB0 XB1.2.1 0x82287CD0 PC1.2 0x00532910 PC1.1 0x00527630 PC1.0 0x00527B20 XB1.0 ?.

// INIT PC1.2.1 0x00A12500 XB1.2.1 ? PC1.2 0x00A00680 PC1.1 0x009DDBC0 PC1.0 0x009CC570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7F9C XB1.2.1 0x82AEC448 PC1.2 0x00B9C99C PC1.1 0x00B6348C PC1.0 0x00B4980C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkBvTreeShape, bhkShape);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008A1ED0 XB1.2.1 0x827DD158 PC1.2 F0x006F9520 PC1.1 F0x0079A4A0 PC1.0 0x00757C80 XB1.0 ?.
bool bhkBvTreeShape::IsEqual(NiObject* apObject)
{
    return bhkShape::IsEqual(apObject);
}

// GLOBAL PC1.2.1 0x00BA7F98 XB1.2.1 ? PC1.2 0x00B9C998 PC1.1 0x00B63488 PC1.0 0x00B49808 XB1.0 ?. Name src: OR PDB
UInt32 bhkBvTreeShape::iCount;

// FUNCTION PC1.2.1 0x008B0210 XB1.2.1 0x827BD1E0 PC1.2 0x00708660 PC1.1 0x00757AA0 PC1.0 0x00757AC0 XB1.0 ?.
bhkBvTreeShape::~bhkBvTreeShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B0280 XB1.2.1 0x827BD230 PC1.2 0x007086D0 PC1.1 0x00757B00 PC1.0 0x00757B20 XB1.0 ?.
void bhkBvTreeShape::GetCinfo(hkBvTreeShapeCinfo& arInfo)
{
    bhkShape::GetCinfo(*(hkSphereRepShapeCinfo*)&arInfo);
    arInfo.m_shapeCollection = GethkShapeCollection();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bhkShapeCollection* bhkBvTreeShape::GetShapeCollection()
{
    const hkShapeCollection* pc = GethkShapeCollection();
    return pc ? bhkShapeCollection::Getbhk(pc) : 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B02B0 XB1.2.1 0x827BD290 PC1.2 0x00708700 PC1.1 0x00757B30 PC1.0 0x00757B50 XB1.0 ?.
void bhkBvTreeShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    hkBvTreeShapeCinfo* pi = QCinfoPtr();
    if (pi)
    {
        bhkShape* ps = (bhkShape*)(pi->m_shapeCollection ? pi->m_shapeCollection->getUserData() : 0);
        if (ps && !ps->CanShare(arCloneData))
        {
            bhkShape* pnewS = (bhkShape*)ps->CreateClone(arCloneData);
            pi->m_shapeCollection = pnewS ? (hkShapeCollection*)pnewS->GethkObject() : 0;
        }
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008A1DB0 XB1.2.1 0x827BD358 PC1.2 F0x006FA210 PC1.1 F0x00733EA0 PC1.0 F0x00734050 XB1.0 ?.
void bhkBvTreeShape::LoadBinary(NiStream& arStream)
{
    arStream.ReadLinkID();
    bhkShape::LoadBinary(arStream);
    bool bCreated;
    hkBvTreeShapeCinfo* pi = (hkBvTreeShapeCinfo*)CreateCinfo(bCreated);
    if (pi)
        pi->m_shapeCollection = 0;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B0320 XB1.2.1 0x827BD3C8 PC1.2 0x00708770 PC1.1 0x00757BA0 PC1.0 0x00757BC0 XB1.0 ?.
void bhkBvTreeShape::LinkObject(NiStream& arStream)
{
    bool bCreated;
    hkBvTreeShapeCinfo* pi = (hkBvTreeShapeCinfo*)CreateCinfo(bCreated);
    NiObject* psc = arStream.GetObjectFromLinkID();
    if (psc)
        pi->m_shapeCollection = (const hkShapeCollection*)((bhkRefObject*)psc)->GethkObject();
    bhkShape::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B0360 XB1.2.1 0x827BD420 PC1.2 0x007087B0 PC1.1 0x00757BE0 PC1.0 0x00757C00 XB1.0 ?.
bool bhkBvTreeShape::RegisterStreamables(NiStream& arStream)
{
    bhkShape* psc = GetShapeCollection();
    if (psc)
        psc->RegisterStreamables(arStream);
    return bhkShape::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B03A0 XB1.2.1 0x827BD4A8 PC1.2 0x007087F0 PC1.1 0x00757C20 PC1.0 0x00757C40 XB1.0 ?.
void bhkBvTreeShape::SaveBinary(NiStream& arStream)
{
    bhkShape* psc = GetShapeCollection();
    if (psc)
        arStream.SaveLinkID(psc);
    bhkShape::SaveBinary(arStream);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B04D0 XB1.2.1 0x827BD6F0 PC1.2 0x00708920 PC1.1 0x00757D50 PC1.0 0x00757D80 XB1.0 ?.
void bhkBvTreeShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    bhkShapeCollection* psc = GetShapeCollection();
    if (psc)
        psc->GetViewerStrings(apStrings);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkBvTreeShape::AddbhkShapeRef()
{
    bhkShape* psc = GetShapeCollection();
    if (psc)
        psc->IncRefCount();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkBvTreeShape::RembhkShapeRef()
{
    bhkShape* psc = GetShapeCollection();
    if (psc)
        psc->DecRefCount();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B03E0 XB1.2.1 0x827BD5A8 PC1.2 0x00708830 PC1.1 0x00757C60 PC1.0 0x00757C90 XB1.0 ?.
void bhkBvTreeShape::Link(bool abAttach)
{
    if (abAttach)
        AddbhkShapeRef();
    else
        RembhkShapeRef();
    bhkShape::Link(abAttach);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B0470 XB1.2.1 0x827BD658 PC1.2 0x007088C0 PC1.1 0x00757CF0 PC1.0 0x00757D20 XB1.0 ?.
void bhkBvTreeShape::BuildDisplayGeometry(NiNode* apNode)
{
    bhkShape* psc = GetShapeCollection();
    if (psc)
        psc->BuildDisplayGeometry(apNode);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B04A0 XB1.2.1 0x827BD6A0 PC1.2 0x007088F0 PC1.1 0x00757D20 PC1.0 0x00757D50 XB1.0 ?.
bool bhkBvTreeShape::CanShare(NiCloningProcess& arCloneData)
{
    bhkShape* psc = GetShapeCollection();
    if (psc)
        return psc->CanShare(arCloneData);
    return bhkShape::CanShare(arCloneData);
}


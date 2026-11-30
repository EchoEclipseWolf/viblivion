// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkAabbPhantom.cpp).
#include "BSHavok/bhkAabbPhantom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include <intrin.h>
#include "BSHavok/bhkPhantom.h"
#include <hkbase/memory/hkMemory.h>
#include <hkdynamics/world/hkWorld.h>

// INIT PC1.2.1 0x00A126C0 XB1.2.1 ? PC1.2 0x00A00840 PC1.1 0x009DF0E0 PC1.0 0x009CDAB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8030 XB1.2.1 0x82AEC510 PC1.2 0x00B9CA30 PC1.1 0x00B63A74 PC1.0 0x00B49DFC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkAabbPhantom, bhkPhantom);

// FUNCTION PC1.2.1 0x00699D80 XB1.2.1 0x824570B8 PC1.2 0x006996E0 PC1.1 0x006821B0 PC1.0 0x006824C0 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA802C XB1.2.1 ? PC1.2 0x00B9CA2C PC1.1 0x00B63A70 PC1.0 0x00B49DF8 XB1.0 ?. Name src: OR PDB
UInt32 bhkAabbPhantom::iCount;

// FUNCTION PC1.2.1 0x008BA5E0 XB1.2.1 0x827CA638 PC1.2 0x00712970 PC1.1 0x007703E0 PC1.0 0x007706A0 XB1.0 ?.
bhkAabbPhantom::~bhkAabbPhantom()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BA6F0 XB1.2.1 0x827CA720 PC1.2 0x00712A80 PC1.1 0x007704D0 PC1.0 0x00770790 XB1.0 ?.
void bhkAabbPhantom::GetCinfo(hkAabbPhantomCinfo& arInfo)
{
    bhkWorldObject::GetCinfo(*(hkWorldObjectCinfo*)&arInfo);
    hkAabb bound;
    GetAabb(bound);
    arInfo.aabb.m_min = bound.m_min;
    arInfo.aabb.m_max = bound.m_max;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BA750 XB1.2.1 0x827CA788 PC1.2 0x00712AE0 PC1.1 0x00770510 PC1.0 0x007707D0 XB1.0 ?.
NiObject* bhkAabbPhantom::CreateObject()
{
    return new bhkAabbPhantom;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BA7F0 XB1.2.1 0x827CA808 PC1.2 0x00712B80 PC1.1 0x007705A0 PC1.0 0x00770860 XB1.0 ?.
NiObject* bhkAabbPhantom::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkAabbPhantom* pobj = new bhkAabbPhantom;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BA920 XB1.2.1 0x827CA938 PC1.2 0x00712CB0 PC1.1 0x007706D0 PC1.0 0x00770990 XB1.0 ?.
hkSerializableCinfo* bhkAabbPhantom::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkAabbPhantomCinfo* pkInfo = new hkAabbPhantomCinfo;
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
// FUNCTION PC1.2.1 0x008BA650 XB1.2.1 0x827CA688 PC1.2 0x007129E0 PC1.1 0x00770440 PC1.0 0x00770700 XB1.0 ?.
void bhkAabbPhantom::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkAabbPhantomCinfo* pkInfo = (hkAabbPhantomCinfo*)apInfo;
        hkAabbPhantom* po = new hkAabbPhantom(pkInfo->aabb, pkInfo->m_collisionFilterInfo);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BA8D0 XB1.2.1 0x827CA8C0 PC1.2 0x00712C60 PC1.1 0x00770680 PC1.0 0x00770940 XB1.0 ?.
void bhkAabbPhantom::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkPhantom::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0088D820 XB1.2.1 0x82795E00 PC1.2 0x006E5C50 PC1.1 0x00704E20 PC1.0 0x00705070 XB1.0 ?.
void bhkAabbPhantom::GetAabb(hkAabb& arB)
{
    hkAabb kAabb[1];
    hkAabbPhantom* pPhantom = this ? (hkAabbPhantom*)phkObject : 0;
    if (pPhantom)
    {
        MarkWrite();
        const hkAabb& kSrc = pPhantom->getAabb();
        arB.m_min = kSrc.m_min;
        arB.m_max = kSrc.m_max;
        MarkWrite();
    }
    else
    {
        kAabb[0].m_min = hkVector4Zero;
        kAabb[0].m_max = hkVector4Zero;
        arB = kAabb[0];
    }
}

// FUNCTION PC1.2.1 0x008BD600 XB1.2.1 0x827CEA40 PC1.2 0x00715960 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BD670 XB1.2.1 0x827CEAE0 PC1.2 0x007159D0 PC1.1 0x00770770 PC1.0 0x0078ED40 XB1.0 ?.
void bhkAabbPhantom::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkAabbPhantomCinfo* pi = (hkAabbPhantomCinfo*)pInfo;
        if (pi)
            delete pi;
        pInfo = 0;
    }
}

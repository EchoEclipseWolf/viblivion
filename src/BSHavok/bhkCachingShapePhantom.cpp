// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCachingShapePhantom.cpp).
#include "BSHavok/bhkCachingShapePhantom.h"
#include "BSHavok/bhkPhantom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkdynamics/Phantom/hkCachingShapePhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/Phantom/hkSimpleShapePhantom.h>
#include <new>

// INIT PC1.2.1 0x00A12720 XB1.2.1 ? PC1.2 0x00A008A0 PC1.1 0x009E43A0 PC1.0 0x009D2D70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8050 XB1.2.1 0x82AEC53C PC1.2 0x00B9CA50 PC1.1 0x00B6567C PC1.0 0x00B4BA04 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkCachingShapePhantom, bhkShapePhantom);

// FUNCTION PC1.2.1 0x008BD330 XB1.2.1 ? PC1.2 0x007156F0 PC1.1 0x0078E840 PC1.0 0x0078EB10 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA804C XB1.2.1 ? PC1.2 0x00B9CA4C PC1.1 0x00B65678 PC1.0 0x00B4BA00 XB1.0 ?. Name src: OR PDB
UInt32 bhkCachingShapePhantom::iCount;

// FUNCTION PC1.2.1 0x008BD250 XB1.2.1 0x827CE6B0 PC1.2 0x00715610 PC1.1 0x0078E770 PC1.0 0x0078EA50 XB1.0 ?.
bhkCachingShapePhantom::~bhkCachingShapePhantom()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BD350 XB1.2.1 0x827CE7A0 PC1.2 0x00715710 PC1.1 0x0078E860 PC1.0 0x0078EB30 XB1.0 ?.
NiObject* bhkCachingShapePhantom::CreateObject()
{
    return new bhkCachingShapePhantom;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BD3C0 XB1.2.1 0x827CE7E8 PC1.2 0x007074A0 PC1.1 0x0078E8C0 PC1.0 0x0078EB90 XB1.0 ?.
NiObject* bhkCachingShapePhantom::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkCachingShapePhantom* pobj = new bhkCachingShapePhantom;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BD5A0 XB1.2.1 0x827CE9A8 PC1.2 0x00707680 PC1.1 0x0078EA70 PC1.0 0x00756B40 XB1.0 ?.
hkSerializableCinfo* bhkCachingShapePhantom::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkCachingShapePhantomCinfo* pkInfo = new hkCachingShapePhantomCinfo;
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
// FUNCTION PC1.2.1 F0x008BD670 XB1.2.1 ? PC1.2 F0x007159D0 PC1.1 F0x00770770 PC1.0 F0x0078ED40 XB1.0 ?.
void bhkCachingShapePhantom::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkCachingShapePhantomCinfo* pi = (hkCachingShapePhantomCinfo*)pInfo;
        if (pi)
            delete pi;
        pInfo = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BD480 XB1.2.1 0x827CE880 PC1.2 0x00707560 PC1.1 0x0078E970 PC1.0 0x0078EC40 XB1.0 ?.
void bhkCachingShapePhantom::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkTransform hkt;
        hkCachingShapePhantom* po = new hkCachingShapePhantom((hkShape*)((hkShapePhantomCinfo*)apInfo)->m_shape, ((hkShapePhantomCinfo*)apInfo)->m_transform.ToHK(hkt), ((hkShapePhantomCinfo*)apInfo)->m_collisionFilterInfo);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BD550 XB1.2.1 0x827CE930 PC1.2 0x00707630 PC1.1 0x0078EA20 PC1.0 0x0078ECF0 XB1.0 ?.
void bhkCachingShapePhantom::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkShapePhantom::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}


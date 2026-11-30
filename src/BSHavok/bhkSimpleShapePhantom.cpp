// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSimpleShapePhantom.cpp).
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkPhantom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkbase/memory/hkMemory.h>
#include <hkdynamics/Phantom/hkCachingShapePhantom.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkdynamics/Phantom/hkSimpleShapePhantom.h>
#include <intrin.h>
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"
#include <xmmintrin.h>

// INIT PC1.2.1 0x00A124A0 XB1.2.1 ? PC1.2 0x00A00620 PC1.1 0x009DDB60 PC1.0 0x009CC510 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7F78 XB1.2.1 0x82AEC418 PC1.2 0x00B9C978 PC1.1 0x00B63468 PC1.0 0x00B497E8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkSimpleShapePhantom, bhkShapePhantom);

// FUNCTION PC1.2.1 0x00532070 XB1.2.1 0x82795938 PC1.2 0x00531C70 PC1.1 0x00526920 PC1.0 0x00526E90 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008BD2D0 XB1.2.1 0x82286DE8 PC1.2 0x00715690 PC1.1 0x0078E7E0 PC1.0 0x00526E80 XB1.0 ?.
UInt32 bhkSimpleShapePhantom::QCinfoSize()
{
    return 0x60;
}

// GLOBAL PC1.2.1 0x00BA7F74 XB1.2.1 ? PC1.2 0x00B9C974 PC1.1 0x00B63464 PC1.0 0x00B497E4 XB1.0 ?. Name src: OR PDB
UInt32 bhkSimpleShapePhantom::iCount;

// FUNCTION PC1.2.1 0x008AEFB0 XB1.2.1 0x827B7AD8 PC1.2 0x00707370 PC1.1 0x007568D0 PC1.0 0x00756880 XB1.0 ?.
bhkSimpleShapePhantom::~bhkSimpleShapePhantom()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008AF070 XB1.2.1 ? PC1.2 0x00707430 PC1.1 0x00756980 PC1.0 0x00756930 XB1.0 ?.
NiObject* bhkSimpleShapePhantom::CreateObject()
{
    return new bhkSimpleShapePhantom;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AF0E0 XB1.2.1 ? PC1.2 F0x007074A0 PC1.1 0x007569E0 PC1.0 0x00756990 XB1.0 ?.
NiObject* bhkSimpleShapePhantom::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkSimpleShapePhantom* pobj = new bhkSimpleShapePhantom;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BD5A0 XB1.2.1 ? PC1.2 F0x00707680 PC1.1 F0x0078EA70 PC1.0 F0x00756B40 XB1.0 ?.
hkSerializableCinfo* bhkSimpleShapePhantom::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkSimpleShapePhantomCinfo* pkInfo = new hkSimpleShapePhantomCinfo;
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
void bhkSimpleShapePhantom::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkSimpleShapePhantomCinfo* pi = (hkSimpleShapePhantomCinfo*)pInfo;
        if (pi)
            delete pi;
        pInfo = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008AF1A0 XB1.2.1 ? PC1.2 F0x00707560 PC1.1 0x00756A90 PC1.0 0x00756A40 XB1.0 ?.
void bhkSimpleShapePhantom::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkTransform hkt;
        hkSimpleShapePhantom* po = new hkSimpleShapePhantom((hkShape*)((hkShapePhantomCinfo*)apInfo)->m_shape, ((hkShapePhantomCinfo*)apInfo)->m_transform.ToHK(hkt), ((hkShapePhantomCinfo*)apInfo)->m_collisionFilterInfo);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008AF270 XB1.2.1 0x827B7DF8 PC1.2 F0x007070C0 PC1.1 0x00756B40 PC1.0 0x00756AF0 XB1.0 ?.
void bhkSimpleShapePhantom::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkShapePhantom::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00532210 XB1.2.1 ? PC1.2 0x00538C10 PC1.1 0x0052D530 PC1.0 0x0052DAC0 XB1.0 ?.
bhkMatrix3& bhkMatrix3::operator=(const bhkMatrix3& arSrc)
{
    Col0.m_quad = arSrc.Col0.m_quad;
    Col1.m_quad = arSrc.Col1.m_quad;
    UInt32* pDst = (UInt32*)&Col2;
    const UInt32* pSrc = (const UInt32*)&arSrc.Col2;
    pDst[0] = pSrc[0];
    pDst[1] = pSrc[1];
    pDst[2] = pSrc[2];
    pDst[3] = pSrc[3];
    return *this;
}


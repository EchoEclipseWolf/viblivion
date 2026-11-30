// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkBoxShape.cpp).
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkBoxShape.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "BSHavok/bhkConvexShape.h"
#include "BSHavok/bhkSerializable.h"
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSTestObjects.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#include <hkcollide/shape/Box/hkBoxShape.h>
#include <string.h>
#include "Types.h"

// INIT PC1.2.1 0x00A12620 XB1.2.1 ? PC1.2 0x00A007A0 PC1.1 0x009DEE10 PC1.0 0x009CD7E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7FF8 XB1.2.1 0x82AEC4D8 PC1.2 0x00B9C9F8 PC1.1 0x00B6394C PC1.0 0x00B49CD4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkBoxShape, bhkConvexShape);

// FUNCTION PC1.2.1 0x008B7D50 XB1.2.1 0x827C7300 PC1.2 0x00710130 PC1.1 0x00766860 PC1.0 0x00766B60 XB1.0 ?.
bhkBoxShape::bhkBoxShape()
{
    ++iCount;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008B7E10 XB1.2.1 0x827C7428 PC1.2 0x007101F0 PC1.1 0x00766910 PC1.0 0x00766C10 XB1.0 ?.
NiObject* bhkBoxShape::CreateObject()
{
    return new bhkBoxShape;
}

// FUNCTION PC1.2.1 0x00564CA0 XB1.2.1 0x822BC038 PC1.2 0x00564C00 PC1.1 0x00557F30 PC1.0 0x00558580 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008B6A30 XB1.2.1 0x827C7598 PC1.2 F0x0071C1F0 PC1.1 0x00766A70 PC1.0 F0x0075E240 XB1.0 ?.
void bhkBoxShape::LoadBinary(NiStream& arStream)
{
    bhkConvexShape::LoadBinary(arStream);
#ifdef XENON
    // Xbox 360 only: the cinfo is read little-endian and swapped in place.
    bool bCreated;
    hkBoxShapeCinfo* pkInfo = (hkBoxShapeCinfo*)CreateCinfo(bCreated);
    if (pkInfo)
    {
        char* pcVector = (char*)&pkInfo->m_halfExtents;
        NiEndian::Swap32(pcVector, 1);
        NiEndian::Swap32(pcVector + 4, 1);
        NiEndian::Swap32(pcVector + 8, 1);
        NiEndian::Swap32(pcVector + 12, 1);
    }
#endif
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008A2600 XB1.2.1 0x827B6D10 PC1.2 F0x006FAA50 PC1.1 F0x007345E0 PC1.0 F0x00734790 XB1.0 ?.
void bhkBoxShape::LinkObject(NiStream& arStream)
{
    bhkSerializable::LinkObject(arStream);
}

// GLOBAL PC1.2.1 0x00BA7FF4 XB1.2.1 ? PC1.2 0x00B9C9F4 PC1.1 0x00B63948 PC1.0 0x00B49CD0 XB1.0 ?. Name src: OR PDB
UInt32 bhkBoxShape::iCount;

// FUNCTION PC1.2.1 0x008B7DA0 XB1.2.1 0x827C72B0 PC1.2 0x00710180 PC1.1 0x007668B0 PC1.0 0x00766BB0 XB1.0 ?.
bhkBoxShape::~bhkBoxShape()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkBoxShape::GetCinfo(hkBoxShapeCinfo& arInfo)
{
    bhkConvexShape::GetCinfo(arInfo);
    arInfo.m_halfExtents.FromHK(&GethkHalfExtents());
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B7E80 XB1.2.1 0x827C7470 PC1.2 0x00710260 PC1.1 0x00766970 PC1.0 0x00766C70 XB1.0 ?.
NiObject* bhkBoxShape::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkBoxShape* pobj = new bhkBoxShape;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B7F40 XB1.2.1 0x827C7510 PC1.2 0x00710320 PC1.1 0x00766A20 PC1.0 0x00766D20 XB1.0 ?.
void bhkBoxShape::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkBoxShapeCinfo* pi = (hkBoxShapeCinfo*)CreateCinfo(bcreated);
    if (pi)
    {
        pi->m_halfExtents.mul4((static_cast<BSCloningProcess&>(arCloneData).Scale.x));
    }
    bhkShape::CopyMembers(apDest, arCloneData);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkVector4& bhkBoxShape::GethkHalfExtents()
{
    return (this && phkObject) ? Gethk()->getHalfExtents() : hkVector4Zero;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B8060 XB1.2.1 0x827C78C0 PC1.2 0x00710440 PC1.1 0x00766B20 PC1.0 0x00766E10 XB1.0 ?.
hkSerializableCinfo* bhkBoxShape::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkBoxShapeCinfo* pkInfo = new hkBoxShapeCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00564080 XB1.2.1 0x82285E68 PC1.2 0x00564000 PC1.1 0x005579E0 PC1.0 0x00558070 XB1.0 ?.
void bhkBoxShape::Init(const hkVector4& arInfo)
{
    hkBoxShapeCinfo kInfo;
    kInfo.m_halfExtents.FromHK(&arInfo);
    Init((hkSerializableCinfo*)&kInfo);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B8120 XB1.2.1 0x827C7618 PC1.2 0x00710500 PC1.1 0x00766BF0 PC1.0 0x00766EE0 XB1.0 ?.
void bhkBoxShape::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkBoxShapeCinfo* pkInfo = (hkBoxShapeCinfo*)apInfo;
        hkVector4 hkv;
        hkBoxShape* po = new hkBoxShape(pkInfo->m_halfExtents.ToHK(hkv), hkConvexShapeCinfo::fDefaultRadius);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Converts a Havok vector to a Gamebryo point.

// Name src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3 bhkBoxShape::GetHalfExtents()
{
    NiPoint3 niext;
    return *HK2NI(&niext, &GethkHalfExtents());
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
void bhkBoxShape::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkBoxShapeCinfo* pi = (hkBoxShapeCinfo*)pInfo;
        if (pi)
            g_formHeap.FreeIfNotNull((char*)pi - ((UInt8*)pi)[-1]);
        pInfo = 0;
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B8240 XB1.2.1 0x827C7998 PC1.2 0x00710620 PC1.1 0x00766CC0 PC1.0 0x00766FB0 XB1.0 ?.
void bhkBoxShape::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkConvexShape::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(GetHalfExtents().GetViewerString("Half Extent"));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008B7FA0 XB1.2.1 0x827C7718 PC1.2 0x00710380 PC1.1 0x00766A80 PC1.0 0x00766D70 XB1.0 ?.
void bhkBoxShape::BuildDisplayGeometry(NiNode* apNode)
{
    const hkVector4* pHalfExtents = &GethkHalfExtents();
    __m128 kHalfExtents = *(const __m128*)pHalfExtents;
    NiPoint3 bsHE;
    HK2NI(&bsHE, (const hkVector4*)&kHalfExtents);
    double dTwo = 2.0;
    bsHE.x = bsHE.x * dTwo;
    bsHE.y = bsHE.y * dTwo;
    bsHE.z = bsHE.z * dTwo;
    NiAVObject* pav = BSTestObjects::CreateBox(bsHE, 0);
    if (pav)
    {
        SetupColor(pav);
        pav->SetName("bhkBoxShape");
        apNode->AttachChild(pav, false);
    }
}

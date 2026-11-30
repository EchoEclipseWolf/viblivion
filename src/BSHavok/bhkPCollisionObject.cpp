// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkPCollisionObject.cpp).
#include "BSHavok/bhkAabbPhantom.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkdynamics/Phantom/hkAabbPhantom.h>
#include <xmmintrin.h>

// INIT PC1.2.1 0x00A12220 XB1.2.1 ? PC1.2 0x00A003A0 PC1.1 0x009DCF60 PC1.0 0x009CB910 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7D2C XB1.2.1 0x82AEC0C0 PC1.2 0x00B9C72C PC1.1 0x00B62A50 PC1.0 0x00B48DD0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkPCollisionObject, bhkNiCollisionObject);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089EFA0 XB1.2.1 0x827A88D0 PC1.2 0x006F73D0 PC1.1 0x0072D140 PC1.0 0x0072D410 XB1.0 ?.
bool bhkPCollisionObject::RegisterStreamables(NiStream& arStream)
{
    return bhkNiCollisionObject::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089EFB0 XB1.2.1 0x827A88D8 PC1.2 0x006F73E0 PC1.1 0x0072D150 PC1.0 0x0072D420 XB1.0 ?.
void bhkPCollisionObject::SaveBinary(NiStream& arStream)
{
    bhkNiCollisionObject::SaveBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0089EFC0 XB1.2.1 0x827A8940 PC1.2 0x006F73F0 PC1.1 0x0072D760 PC1.0 0x0072DA30 XB1.0 ?.
NiObject* bhkPCollisionObject::CreateObject()
{
    return new bhkPCollisionObject;
}

// Converts a Havok vector to a Gamebryo point (scales by the world scale).

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool bhkPCollisionObject::QKeyframe()
{
    return true;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0089F020 XB1.2.1 0x827A88E0 PC1.2 0x006F7450 PC1.1 0x0072D7B0 PC1.0 0x0072DA80 XB1.0 ?.
NiObject* bhkPCollisionObject::CreateClone(NiCloningProcess& arCloneData)
{
    bhkPCollisionObject* pobj = new bhkPCollisionObject;
    bhkNiCollisionObject::CopyMembers(pobj, arCloneData);
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkPCollisionObject::CopyMembers(bhkPCollisionObject* apDest, NiCloningProcess& arCloneData)
{
    bhkNiCollisionObject::CopyMembers(apDest, arCloneData);
}

// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0089E940 XB1.2.1 ? PC1.2 F0x006F73C0 PC1.1 F0x0072D120 PC1.0 F0x0072D3F0 XB1.0 ?.
void bhkPCollisionObject::LoadBinary(NiStream& arStream)
{
    bhkNiCollisionObject::LoadBinary(arStream);
}

// FUNCTION PC1.2.1 F0x00897B00 XB1.2.1 ? PC1.2 F0x006EFF50 PC1.1 F0x00720670 PC1.0 F0x007195C0 XB1.0 ?.
bhkPCollisionObject::~bhkPCollisionObject()
{
}

// Name src: Gamebryo 2.0. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0089EF90 XB1.2.1 ? PC1.2 F0x006F6D70 PC1.1 F0x0072D130 PC1.0 F0x0072D400 XB1.0 ?.
void bhkPCollisionObject::LinkObject(NiStream& arStream)
{
    bhkNiCollisionObject::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0089E950 XB1.2.1 ? PC1.2 F0x006F6D80 PC1.1 F0x0072D160 PC1.0 F0x0072D430 XB1.0 ?.
bool bhkPCollisionObject::IsEqual(NiObject* apObject)
{
    return bhkNiCollisionObject::IsEqual(apObject);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089F0A0 XB1.2.1 0x827A89A8 PC1.2 0x006F74D0 PC1.1 0x0072D830 PC1.0 0x0072DB00 XB1.0 ?.
void bhkPCollisionObject::hktoNiTransform()
{
    bhkWorldObject* pWorldObject = GetWorldObject();
    if (!pWorldObject || !pWorldObject->GethkObject())
        return;
    NiTransform nit;
    nit.m_Rotate.MakeIdentity();
    hkAabb vol;
    hkPhantom* pPhantom = (hkPhantom*)pWorldObject->GethkObject();
    nit.m_fScale = 1.0f;
    if (pPhantom)
        pPhantom->calcAabb(vol);
    vol.m_max.setSub4(vol.m_max, vol.m_min);
    vol.m_max.setMul4(0.5f, vol.m_max);
    vol.m_min.add4(vol.m_max);
    HK2NI(&nit.m_Translate, &vol.m_max);
    SetTransform(nit);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0089F150 XB1.2.1 0x827A8AE8 PC1.2 0x006F7580 PC1.1 0x0072D8D0 PC1.0 0x0072DBA0 XB1.0 ?.
void bhkPCollisionObject::NitohkTransform()
{
    bhkWorldObject* pWorldObject = GetWorldObject();
    if (!pWorldObject || !pWorldObject->GethkObject())
        return;
    NiAVObject* pobj = GetTargetObject();
    if (!pobj)
        return;
    NiTransform nit = pobj->GetWorldTransform();
    hkAabb vol;
    static_cast<bhkPhantom*>(pWorldObject)->CalcAabb(vol);

    hkVector4 hkv;
    hkv(0) = NI2HK(nit.m_Translate.x);
    hkv(1) = NI2HK(nit.m_Translate.y);
    hkv(2) = NI2HK(nit.m_Translate.z);
    hkVector4 kHalfExtents;
    kHalfExtents.setSub4(vol.m_max, vol.m_min);
    kHalfExtents.setMul4(0.5f, kHalfExtents);
    vol.m_min.setMul4(-1.0f, kHalfExtents);
    vol.m_min.add4(hkv);
    vol.m_max.setAdd4(kHalfExtents, hkv);

    KeyframeCrit.Lock();
    bhkAabbPhantom* pp = (bhkAabbPhantom*)pWorldObject;
    pp->SetAabb(vol);
    KeyframeCrit.Unlock();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void bhkPCollisionObject::SetMotionType(hkMotion::MotionType aeType, bhkWorldObject* apObject)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void bhkPCollisionObject::ClearVelocities()
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x0089F290 XB1.2.1 0x827A8C60 PC1.2 0x006F76C0 PC1.1 0x0072DA10 PC1.0 0x0072DCE0 XB1.0 ?.
void bhkPCollisionObject::AddViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkNiCollisionObject::AddViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

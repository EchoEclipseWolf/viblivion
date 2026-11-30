// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSPCollisionObject.cpp).
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkSPCollisionObject.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <hkdynamics/phantom/hkShapePhantom.h>

// INIT PC1.2.1 0x00A125E0 XB1.2.1 ? PC1.2 0x00A00760 PC1.1 0x009DEDD0 PC1.0 0x009CD7A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7FE0 XB1.2.1 0x82AEC4B4 PC1.2 0x00B9C9E0 PC1.1 0x00B63934 PC1.0 0x00B49CBC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkSPCollisionObject, bhkPCollisionObject);

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B7280 XB1.2.1 0x827C5828 PC1.2 0x0070F660 PC1.1 0x00765DE0 PC1.0 0x007660E0 XB1.0 ?.
NiObject* bhkSPCollisionObject::CreateClone(NiCloningProcess& arCloneData)
{
    bhkSPCollisionObject* pobj = new bhkSPCollisionObject;
    ((bhkCollisionObject*)this)->bhkCollisionObject::CopyMembers((bhkCollisionObject*)pobj, arCloneData);
    return pobj;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void bhkSPCollisionObject::ClearVelocities()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060CF60 XB1.2.1 ? PC1.2 F0x005A4610 PC1.1 F0x005A7320 PC1.0 F0x00597010 XB1.0 ?.
void bhkSPCollisionObject::SetMotionType(hkMotion::MotionType aeMotionType, bhkWorldObject* apObject)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkSPCollisionObject::CopyMembers(bhkSPCollisionObject* apDest, NiCloningProcess& arCloneData)
{
    bhkPCollisionObject::CopyMembers(apDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B7160 XB1.2.1 0x827C5808 PC1.2 0x0070F540 PC1.1 0x00765D00 PC1.0 0x00765FF0 XB1.0 ?.
void bhkSPCollisionObject::LoadBinary(NiStream& arStream)
{
    bhkPCollisionObject::LoadBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B7170 XB1.2.1 0x827C5810 PC1.2 0x0070F550 PC1.1 0x00765D10 PC1.0 0x00766000 XB1.0 ?.
void bhkSPCollisionObject::LinkObject(NiStream& arStream)
{
    bhkPCollisionObject::LinkObject(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B7180 XB1.2.1 ? PC1.2 0x0070F560 PC1.1 F0x00710400 PC1.0 0x00766010 XB1.0 ?.
bool bhkSPCollisionObject::RegisterStreamables(NiStream& arStream)
{
    return bhkPCollisionObject::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B7190 XB1.2.1 0x827C5818 PC1.2 0x0070F570 PC1.1 0x00765D20 PC1.0 0x00766020 XB1.0 ?.
void bhkSPCollisionObject::SaveBinary(NiStream& arStream)
{
    bhkPCollisionObject::SaveBinary(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B71A0 XB1.2.1 0x827C5820 PC1.2 0x0070F580 PC1.1 0x00765D30 PC1.0 0x00766030 XB1.0 ?.
bool bhkSPCollisionObject::IsEqual(NiObject* apObject)
{
    return bhkPCollisionObject::IsEqual(apObject);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008B71B0 XB1.2.1 0x827C5888 PC1.2 0x0070F590 PC1.1 0x00765D40 PC1.0 0x00766040 XB1.0 ?.
NiObject* bhkSPCollisionObject::CreateObject()
{
    return new bhkSPCollisionObject;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B7300 XB1.2.1 0x827C59D0 PC1.2 0x0070F6E0 PC1.1 0x00765E60 PC1.0 0x00766160 XB1.0 ?.
void bhkSPCollisionObject::hktoNiTransform()
{
    bhkWorldObject* pBody = GetWorldObject();
    if (pBody && pBody->phkObject)
    {
        NiTransform nit;
        bhkShapePhantom* psp = (bhkShapePhantom*)pBody;
        psp->GetTransform(nit);
        SetTransform(nit);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008B7330 XB1.2.1 0x827C5A50 PC1.2 0x0070F710 PC1.1 0x00765E90 PC1.0 0x00766190 XB1.0 ?.
void bhkSPCollisionObject::NitohkTransform()
{
    bhkWorldObject* psp = spWorldObject;
    if (psp && psp->phkObject)
    {
        NiAVObject* pobj = GetTargetObject();
        if (pobj)
        {
            NiTransform nit = pobj->GetWorldTransform();
            KeyframeCrit.Lock();
            psp->SetTransform(&nit);
            KeyframeCrit.Unlock();
        }
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008B73B0 XB1.2.1 0x827C5B00 PC1.2 0x0070F790 PC1.1 0x00765F20 PC1.0 0x00766220 XB1.0 ?.
void bhkSPCollisionObject::AddViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkPCollisionObject::AddViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008B7210 XB1.2.1 0x827C58F0 PC1.2 0x0070F5F0 PC1.1 0x00765D90 PC1.0 0x00766090 XB1.0 ?.
void bhkWorldObject::SetTransform(const NiTransform* apIn)
{
    hkTransform kTransform;
    hkTransform* pTransform = NI2HK(&kTransform, apIn);
    hkShapePhantom* pPhantom = this ? (hkShapePhantom*)phkObject : 0;
    if (pPhantom)
    {
        MarkWrite();
        pPhantom->setTransform(*pTransform);
        MarkWrite();
    }
}

// FUNCTION PC1.2.1 F0x00897B00 XB1.2.1 ? PC1.2 F0x006EFF50 PC1.1 F0x00720670 PC1.0 F0x007195C0 XB1.0 ?.
bhkSPCollisionObject::~bhkSPCollisionObject()
{
}

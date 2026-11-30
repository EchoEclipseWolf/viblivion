// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkAngularDashpotAction.cpp).
#include "BSHavok/bhkAngularDashpotAction.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "BSHavok/bhkBinaryAction.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkdynamics/action/hkBinaryAction.h>
#include <hkutilities/actions/angulardashpot/hkAngularDashpotAction.h>
#include <hkutilities/actions/dashpot/hkDashpotAction.h>
#include <hkutilities/actions/spring/hkSpringAction.h>

// INIT PC1.2.1 0x00A12760 XB1.2.1 ? PC1.2 0x00A008E0 PC1.1 0x009E43E0 PC1.0 0x009D2DB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8068 XB1.2.1 0x82AEC554 PC1.2 0x00B9CA68 PC1.1 0x00B65694 PC1.0 0x00B4BA1C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkAngularDashpotAction, bhkBinaryAction);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008BDCE0 XB1.2.1 0x827CF550 PC1.2 0x00716000 PC1.1 0x0078F070 PC1.0 0x0078F320 XB1.0 ?.
NiObject* bhkAngularDashpotAction::CreateObject()
{
    return new bhkAngularDashpotAction;
}

// FUNCTION PC1.2.1 0x008BDEE0 XB1.2.1 0x827CF408 PC1.2 0x007161F0 PC1.1 0x0078F240 PC1.0 0x0078F4E0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BDE70 XB1.2.1 0x827CF688 PC1.2 0x00716780 PC1.1 0x0078F1E0 PC1.0 F0x0078EFC0 XB1.0 ?.
void bhkAngularDashpotAction::LoadBinary(NiStream& arStream)
{
    bhkBinaryAction::LoadBinary(arStream);
#ifdef XENON
    // Xbox 360 only: the cinfo is read little-endian and swapped in place.
    bool bCreated;
    hkAngularDashpotActionCinfo* pkInfo = (hkAngularDashpotActionCinfo*)CreateCinfo(bCreated);
    if (pkInfo)
    {
        char* pcVector = (char*)&pkInfo->m_rotation;
        NiEndian::Swap32(pcVector, 1);
        NiEndian::Swap32(pcVector + 4, 1);
        NiEndian::Swap32(pcVector + 8, 1);
        NiEndian::Swap32(pcVector + 12, 1);
        char* pcFloats = (char*)&pkInfo->m_strength;
        NiEndian::Swap32(pcFloats, 1);
        NiEndian::Swap32(pcFloats + 4, 1);
    }
#endif
}

// GLOBAL PC1.2.1 0x00BA8064 XB1.2.1 ? PC1.2 0x00B9CA64 PC1.1 0x00B65690 PC1.0 0x00B4BA18 XB1.0 ?. Name src: OR PDB
UInt32 bhkAngularDashpotAction::iCount;

// FUNCTION PC1.2.1 0x008BDBF0 XB1.2.1 0x82833048 PC1.2 0x00715F10 PC1.1 0x0078EF90 PC1.0 0x0078F240 XB1.0 ?.
bhkAngularDashpotAction::~bhkAngularDashpotAction()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BDD80 XB1.2.1 0x827CF5C8 PC1.2 0x007160A0 PC1.1 0x0078F100 PC1.0 0x0078F3B0 XB1.0 ?.
NiObject* bhkAngularDashpotAction::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkAngularDashpotAction* pobj = new bhkAngularDashpotAction;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BDF50 XB1.2.1 0x827CF720 PC1.2 0x00716260 PC1.1 0x0078F2C0 PC1.0 0x0078F560 XB1.0 ?.
void bhkAngularDashpotAction::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkAngularDashpotAction* po = new hkAngularDashpotAction(((hkAngularDashpotActionCinfo*)apInfo)->m_bodyA, ((hkAngularDashpotActionCinfo*)apInfo)->m_bodyB, 0);
        po->m_strength = ((hkAngularDashpotActionCinfo*)apInfo)->m_strength;
        po->m_damping = ((hkAngularDashpotActionCinfo*)apInfo)->m_damping;
        hkQuaternion hkr;
        hkr.m_vec(0) = ((hkAngularDashpotActionCinfo*)apInfo)->m_rotation.fX;
        hkr.m_vec(1) = ((hkAngularDashpotActionCinfo*)apInfo)->m_rotation.fY;
        hkr.m_vec(2) = ((hkAngularDashpotActionCinfo*)apInfo)->m_rotation.fZ;
        hkr.m_vec(3) = ((hkAngularDashpotActionCinfo*)apInfo)->m_rotation.fW;
        po->m_rotation = hkr;
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Unit quaternion used when the action is missing.

// FUNCTION PC1.2.1 0x008BDE80 XB1.2.1 ? PC1.2 0x00716190 PC1.1 0x0078F1F0 PC1.0 0x0078F490 XB1.0 ?.
hkAngularDashpotActionCinfo::hkAngularDashpotActionCinfo()
{
    m_rotation = hkQuaternionIdentity.m_vec;
    m_strength = 0.1f;
    m_damping = 0.01f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkQuaternion& bhkAngularDashpotAction::GethkRotation()
{
    return (this && phkObject) ? (**this)->m_rotation : hkQuaternionIdentity;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkAngularDashpotAction::GetStrength()
{
    return (this && phkObject) ? (**this)->m_strength : 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkAngularDashpotAction::GetDamping()
{
    return (this && phkObject) ? (**this)->m_damping : 0.0f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BDC60 XB1.2.1 0x827CF480 PC1.2 0x00715F80 PC1.1 0x0078EFF0 PC1.0 0x0078F2A0 XB1.0 ?.
void bhkAngularDashpotAction::GetCinfo(hkAngularDashpotActionCinfo& arInfo)
{
    bhkBinaryAction::GetCinfo(arInfo);
    arInfo.m_damping = GetDamping();
    const hkQuaternion& rRotation = GethkRotation();
    arInfo.m_rotation.fX = rRotation(0);
    arInfo.m_rotation.fY = rRotation(1);
    arInfo.m_rotation.fZ = rRotation(2);
    arInfo.m_rotation.fW = rRotation(3);
    arInfo.m_strength = GetStrength();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BDF00 XB1.2.1 0x827CF830 PC1.2 0x00716210 PC1.1 0x0078F260 PC1.0 0x0078F500 XB1.0 ?.
hkSerializableCinfo* bhkAngularDashpotAction::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkAngularDashpotActionCinfo* pkInfo = new hkAngularDashpotActionCinfo;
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
// FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
void bhkAngularDashpotAction::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        operator delete(pInfo);
        pInfo = 0;
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BE060 XB1.2.1 0x827CF920 PC1.2 0x00716370 PC1.1 0x0078F3A0 PC1.0 0x0078F640 XB1.0 ?.
void bhkAngularDashpotAction::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkBinaryAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    hkAngularDashpotActionCinfo ci;
    GetCinfo(ci);
}

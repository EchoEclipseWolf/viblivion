// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkDashpotAction.cpp).
#include "BSHavok/bhkDashpotAction.h"
#include "BSHavok/bhkConvert.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkdynamics/action/hkBinaryAction.h>
#include <hkutilities/actions/angulardashpot/hkAngularDashpotAction.h>
#include <hkutilities/actions/dashpot/hkDashpotAction.h>
#include <hkutilities/actions/spring/hkSpringAction.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkDashpotAction::GetStrength()
{
    return (this && phkObject) ? (**this)->m_strength : 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkDashpotAction::GetDamping()
{
    return (this && phkObject) ? (**this)->m_damping : 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkDashpotAction::GetPoints(hkVector4& arA, hkVector4& arB)
{
    if (this && phkObject)
    {
        hkDashpotAction* pAction = static_cast<hkDashpotAction*>(phkObject);
        pAction->getPoints(arA, arB);
    }
}

// INIT PC1.2.1 0x00A12780 XB1.2.1 ? PC1.2 0x00A00900 PC1.1 0x009E4400 PC1.0 0x009D2DD0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8074 XB1.2.1 0x82AEC560 PC1.2 0x00B9CA74 PC1.1 0x00B656A0 PC1.0 0x00B4BA28 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkDashpotAction, bhkBinaryAction);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008BE240 XB1.2.1 0x827CFBD0 PC1.2 0x00716550 PC1.1 0x0078F560 PC1.0 0x0078F800 XB1.0 ?.
NiObject* bhkDashpotAction::CreateObject()
{
    return new bhkDashpotAction;
}

// FUNCTION PC1.2.1 0x008BE4D0 XB1.2.1 ? PC1.2 0x007167F0 PC1.1 0x0078F7F0 PC1.0 0x0078FA60 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA8070 XB1.2.1 ? PC1.2 0x00B9CA70 PC1.1 0x00B6569C PC1.0 0x00B4BA24 XB1.0 ?. Name src: OR PDB
UInt32 bhkDashpotAction::iCount;

// FUNCTION PC1.2.1 0x008BE120 XB1.2.1 0x827CF9F0 PC1.2 0x00716430 PC1.1 0x0078F460 PC1.0 0x0078F700 XB1.0 ?.
bhkDashpotAction::~bhkDashpotAction()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BE190 XB1.2.1 0x827CFA68 PC1.2 0x007164A0 PC1.1 0x0078F4C0 PC1.0 0x0078F760 XB1.0 ?.
void bhkDashpotAction::GetCinfo(hkDashpotActionCinfo& arInfo)
{
    bhkBinaryAction::GetCinfo(arInfo);
    hkVector4 kPivotA;
    hkVector4 pivb;
    GetPoints(kPivotA, pivb);
    arInfo.m_pivotA.FromHK(&kPivotA);
    arInfo.m_pivotA.FromHK(&pivb);
    arInfo.m_strength = (GetStrength());
    arInfo.m_damping = (GetDamping());
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BE2E0 XB1.2.1 0x827CFC48 PC1.2 0x007165F0 PC1.1 0x0078F5F0 PC1.0 0x0078F890 XB1.0 ?.
NiObject* bhkDashpotAction::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkDashpotAction* pobj = new bhkDashpotAction;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BE3D0 XB1.2.1 ? PC1.2 F0x007166E0 PC1.1 F0x0078F6D0 PC1.0 0x0078F970 XB1.0 ?.
void bhkDashpotAction::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkDashpotActionCinfo* pi = (hkDashpotActionCinfo*)CreateCinfo(bcreated);
    if (pi)
    {
        float fscale = static_cast<BSCloningProcess&>(arCloneData).Scale.x;
        if (fscale != 1.0f)
        {
            pi->m_pivotA.mul4(fscale);
            pi->m_pivotB.mul4(fscale);
        }
    }
    bhkBinaryAction::CopyMembers(apDest, arCloneData);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BDE70 XB1.2.1 ? PC1.2 F0x00716780 PC1.1 F0x0078F1E0 PC1.0 F0x0078EFC0 XB1.0 ?.
void bhkDashpotAction::LoadBinary(NiStream& arStream)
{
    bhkBinaryAction::LoadBinary(arStream);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BE4F0 XB1.2.1 0x827CFF18 PC1.2 0x00716810 PC1.1 0x0078F810 PC1.0 0x0078FA80 XB1.0 ?.
hkSerializableCinfo* bhkDashpotAction::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkDashpotActionCinfo* pkInfo = new hkDashpotActionCinfo;
        pInfo = pkInfo;
        if (phkObject)
            GetCinfo(*pkInfo);
        arCreated = true;
        return (hkSerializableCinfo*)pInfo;
    }
    arCreated = false;
    return (hkSerializableCinfo*)pInfo;
}

// FUNCTION PC1.2.1 0x008BE470 XB1.2.1 ? PC1.2 0x00716790 PC1.1 0x0078F7A0 PC1.0 0x0078FA10 XB1.0 ?.
hkDashpotActionCinfo::hkDashpotActionCinfo()
{
    m_pivotA.set(0.0f, 0.0f, 0.0f, 0.0f);
    m_pivotB.set(0.0f, 0.0f, 0.0f, 0.0f);
    m_strength = 0.1f;
    m_damping = 0.01f;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 F0x00716DA0 PC1.1 F0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
void bhkDashpotAction::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkDashpotActionCinfo* pi = (hkDashpotActionCinfo*)pInfo;
        if (pi)
            g_formHeap.FreeIfNotNull((char*)pi - ((UInt8*)pi)[-1]);
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BE550 XB1.2.1 0x827CFDD8 PC1.2 0x00716870 PC1.1 0x0078F870 PC1.0 0x0078FAE0 XB1.0 ?.
void bhkDashpotAction::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkDashpotActionCinfo* pkInfo = (hkDashpotActionCinfo*)apInfo;
        hkDashpotAction* po = new hkDashpotAction(pkInfo->m_bodyA, pkInfo->m_bodyB, 0);
        po->setPoints(bhkMakeVector4(pkInfo->m_pivotA(0), pkInfo->m_pivotA(1), pkInfo->m_pivotA(2), pkInfo->m_pivotA(3)), bhkMakeVector4(pkInfo->m_pivotB(0), pkInfo->m_pivotB(1), pkInfo->m_pivotB(2), pkInfo->m_pivotB(3)));
        po->m_strength = pkInfo->m_strength;
        po->m_damping = pkInfo->m_damping;
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BE680 XB1.2.1 0x827D0020 PC1.2 0x007169A0 PC1.1 0x0078F970 PC1.0 0x0078FBE0 XB1.0 ?.
void bhkDashpotAction::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkBinaryAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    hkDashpotActionCinfo ci;
    GetCinfo(ci);
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkSpringAction.cpp).
#include "BSHavok/bhkSpringAction.h"
#include "BSShared/BSCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/action/hkBinaryAction.h>
#include <hkutilities/actions/angulardashpot/hkAngularDashpotAction.h>
#include <hkutilities/actions/dashpot/hkDashpotAction.h>
#include <hkutilities/actions/spring/hkSpringAction.h>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A12740 XB1.2.1 ? PC1.2 0x00A008C0 PC1.1 0x009E43C0 PC1.0 0x009D2D90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA805C XB1.2.1 ? PC1.2 0x00B9CA5C PC1.1 0x00B65688 PC1.0 0x00B4BA10 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkSpringAction, bhkBinaryAction);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008BD780 XB1.2.1 0x827CEDD0 PC1.2 0x00715AE0 PC1.1 0x0078EBB0 PC1.0 0x0078EE50 XB1.0 ?.
NiObject* bhkSpringAction::CreateObject()
{
    return new bhkSpringAction;
}

// FUNCTION PC1.2.1 0x008BD9A0 XB1.2.1 0x827CEC10 PC1.2 0x00715CD0 PC1.1 0x0078ED80 PC1.0 0x0078F030 XB1.0 ?.

// GLOBAL PC1.2.1 0x00BA8058 XB1.2.1 ? PC1.2 0x00B9CA58 PC1.1 0x00B65684 PC1.0 0x00B4BA0C XB1.0 ?. Name src: OR PDB
UInt32 bhkSpringAction::iCount;

// FUNCTION PC1.2.1 0x008BD6B0 XB1.2.1 ? PC1.2 0x00715A10 PC1.1 0x0078EAF0 PC1.0 0x0078ED90 XB1.0 ?.
bhkSpringAction::~bhkSpringAction()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BD720 XB1.2.1 0x827CEC88 PC1.2 0x00715A80 PC1.1 0x0078EB50 PC1.0 0x0078EDF0 XB1.0 ?.
void bhkSpringAction::GetCinfo(hkSpringActionCinfo& arInfo)
{
    bhkBinaryAction::GetCinfo(arInfo);
    hkSpringAction* pa = **this;
    if (pa)
    {
        arInfo.m_restLength = pa->m_restLength;
        arInfo.m_strength = pa->m_strength;
        arInfo.m_damping = pa->m_damping;
        arInfo.m_pivotA.FromHK(&pa->m_positionAinA);
        arInfo.m_pivotB.FromHK(&pa->m_positionBinB);
        arInfo.m_onCompression = pa->getOnCompression();
        arInfo.m_onExtension = pa->getOnExtension();
    }
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BD820 XB1.2.1 0x827CEE48 PC1.2 0x00715B80 PC1.1 0x0078EC40 PC1.0 0x0078EEE0 XB1.0 ?.
NiObject* bhkSpringAction::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkSpringAction* pobj = new bhkSpringAction;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x008BE3D0 XB1.2.1 0x827CEF08 PC1.2 0x007166E0 PC1.1 0x0078F6D0 PC1.0 F0x0078F970 XB1.0 ?.
void bhkSpringAction::CopyMembers(bhkSerializable* apDest, NiCloningProcess& arCloneData)
{
    bool bcreated;
    hkSpringActionCinfo* pi = (hkSpringActionCinfo*)CreateCinfo(bcreated);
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

// FUNCTION PC1.2.1 0x008BD940 XB1.2.1 ? PC1.2 0x00715C70 PC1.1 0x0078ED20 PC1.0 0x0078EFD0 XB1.0 ?.
hkSpringActionCinfo::hkSpringActionCinfo()
{
    m_pivotA.set(0.0f, 0.0f, 0.0f, 0.0f);
    m_pivotB.set(0.0f, 0.0f, 0.0f, 0.0f);
    m_restLength = 1.0f;
    m_strength = 1000.0f;
    m_damping = 0.1f;
    m_onCompression = true;
    m_onExtension = true;
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x008BDE70 XB1.2.1 ? PC1.2 F0x00716780 PC1.1 F0x0078F1E0 PC1.0 0x0078EFC0 XB1.0 ?.
void bhkSpringAction::LoadBinary(NiStream& arStream)
{
    bhkBinaryAction::LoadBinary(arStream);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BD9C0 XB1.2.1 0x827CF280 PC1.2 0x00715CF0 PC1.1 0x0078EDA0 PC1.0 0x0078F050 XB1.0 ?.
hkSerializableCinfo* bhkSpringAction::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkSpringActionCinfo* pkInfo = new hkSpringActionCinfo;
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
// FUNCTION PC1.2.1 0x008BD910 XB1.2.1 0x827D7798 PC1.2 F0x00716DA0 PC1.1 0x0078F770 PC1.0 F0x0078FF90 XB1.0 ?.
void bhkSpringAction::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkSpringActionCinfo* pi = (hkSpringActionCinfo*)pInfo;
        if (pi)
            g_formHeap.FreeIfNotNull((char*)pi - ((UInt8*)pi)[-1]);
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BDA20 XB1.2.1 0x827CF090 PC1.2 0x00715D50 PC1.1 0x0078EE00 PC1.0 0x0078F0B0 XB1.0 ?.
void bhkSpringAction::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkSpringActionCinfo* pkInfo = (hkSpringActionCinfo*)apInfo;
        hkSpringAction* po = new hkSpringAction(pkInfo->m_bodyA, pkInfo->m_bodyB, 0);
        po->setStrength(pkInfo->m_strength);
        po->setDamping(pkInfo->m_damping);
        po->setRestLength(pkInfo->m_restLength);
        po->setOnCompression(pkInfo->m_onCompression);
        po->setOnExtension(pkInfo->m_onExtension);
        hkVector4 piva, pivb;
        po->setPositionsInBodySpace(pkInfo->m_pivotA.ToHK(piva), pkInfo->m_pivotB.ToHK(pivb));
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BDB60 XB1.2.1 0x827CF320 PC1.2 0x00715E90 PC1.1 0x0078EF10 PC1.0 0x0078F1C0 XB1.0 ?.
void bhkSpringAction::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkBinaryAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    hkSpringActionCinfo ci;
    GetCinfo(ci);
}

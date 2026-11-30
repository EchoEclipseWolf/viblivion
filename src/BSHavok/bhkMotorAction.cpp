// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkMotorAction.cpp).
#include "BSHavok/bhkMotorAction.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "BSHavok/bhkUnaryAction.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <hkcollide/agent/hkCollidable.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkutilities/actions/motor/hkMotorAction.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkMotorAction::GetSpinRate()
{
    return (this && phkObject) ? (**this)->getSpinRate() : 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float bhkMotorAction::GetGain()
{
    return (this && phkObject) ? (**this)->getGain() : 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkVector4& bhkMotorAction::GethkAxis()
{
    return (this && phkObject) ? (**this)->getAxis() : hkVector4Zero;
}

// INIT PC1.2.1 0x00A127A0 XB1.2.1 ? PC1.2 0x00A00920 PC1.1 0x009E4420 PC1.0 0x009D2DF0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA8080 XB1.2.1 0x82AEC56C PC1.2 0x00B9CA80 PC1.1 0x00B656AC PC1.0 0x00B4BA34 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkMotorAction, bhkUnaryAction);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008BE8E0 XB1.2.1 0x827D0340 PC1.2 0x00716C10 PC1.1 0x0078FBB0 PC1.0 0x0078FE20 XB1.0 ?.
NiObject* bhkMotorAction::CreateObject()
{
    return new bhkMotorAction;
}

// FUNCTION PC1.2.1 0x008BEAB0 XB1.2.1 0x827D01B0 PC1.2 0x00716E00 PC1.1 0x0078FD70 PC1.0 0x00790000 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BEA70 XB1.2.1 0x827D0468 PC1.2 F0x006F69E0 PC1.1 0x0078FD20 PC1.0 F0x0072BBD0 XB1.0 ?.
void bhkMotorAction::LoadBinary(NiStream& arStream)
{
    bhkUnaryAction::LoadBinary(arStream);
#ifdef XENON
    // Xbox 360 only: the cinfo is read little-endian and swapped in place.
    bool bCreated;
    hkMotorActionCinfo* pkInfo = (hkMotorActionCinfo*)CreateCinfo(bCreated);
    if (pkInfo)
    {
        char* pcVector = (char*)&pkInfo->m_axis;
        NiEndian::Swap32(pcVector, 1);
        NiEndian::Swap32(pcVector + 4, 1);
        NiEndian::Swap32(pcVector + 8, 1);
        NiEndian::Swap32(pcVector + 12, 1);
        char* pcFloats = (char*)&pkInfo->m_spinRate;
        NiEndian::Swap32(pcFloats, 1);
        NiEndian::Swap32(pcFloats + 4, 1);
    }
#endif
}

// GLOBAL PC1.2.1 0x00BA807C XB1.2.1 ? PC1.2 0x00B9CA7C PC1.1 0x00B656A8 PC1.0 0x00B4BA30 XB1.0 ?. Name src: OR PDB
UInt32 bhkMotorAction::iCount;

// FUNCTION PC1.2.1 0x008BE7F0 XB1.2.1 0x827D01B0 PC1.2 0x00716B20 PC1.1 0x0078FAE0 PC1.0 0x0078FD50 XB1.0 ?.
bhkMotorAction::~bhkMotorAction()
{
    bhkSerializable::Kill();
    --iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BE860 XB1.2.1 0x827D0228 PC1.2 0x00716B90 PC1.1 0x0078FB40 PC1.0 0x0078FDB0 XB1.0 ?.
void bhkMotorAction::GetCinfo(hkMotorActionCinfo& arInfo)
{
    bhkUnaryAction::GetCinfo(arInfo);
    arInfo.m_active = true;
    arInfo.m_axis.FromHK(&GethkAxis());
    float fValue = GetGain();
    arInfo.m_gain = fValue;
    fValue = GetSpinRate();
    arInfo.m_spinRate = fValue;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008BE980 XB1.2.1 0x827D03B8 PC1.2 0x00716CB0 PC1.1 0x0078FC40 PC1.0 0x0078FEB0 XB1.0 ?.
NiObject* bhkMotorAction::CreateClone(NiCloningProcess& arCloneData)
{
    CloneCrit.Lock();
    bhkMotorAction* pobj = new bhkMotorAction;
    CopyMembers(pobj, arCloneData);
    CloneCrit.Unlock();
    return pobj;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BEAD0 XB1.2.1 0x827D0670 PC1.2 0x00716E20 PC1.1 0x0078FD90 PC1.0 0x00790020 XB1.0 ?.
hkSerializableCinfo* bhkMotorAction::CreateCinfo(bool& arCreated)
{
    if (!pInfo)
    {
        hkMotorActionCinfo* pkInfo = new hkMotorActionCinfo;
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
// FUNCTION PC1.2.1 F0x008BD910 XB1.2.1 ? PC1.2 0x00716DA0 PC1.1 F0x0078F770 PC1.0 0x0078FF90 XB1.0 ?.
void bhkMotorAction::KillCinfo(bool abCreated)
{
    if (abCreated)
    {
        hkMotorActionCinfo* pi = (hkMotorActionCinfo*)pInfo;
        if (pi)
            g_formHeap.FreeIfNotNull((char*)pi - ((UInt8*)pi)[-1]);
        pInfo = 0;
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008BEB60 XB1.2.1 0x827D0500 PC1.2 0x00716EB0 PC1.1 0x0078FE20 PC1.0 0x007900B0 XB1.0 ?.
void bhkMotorAction::Init(hkSerializableCinfo* apInfo)
{
    if (apInfo)
    {
        hkMotorActionCinfo* pkInfo = (hkMotorActionCinfo*)apInfo;
        hkVector4 hkva;
        hkMotorAction* po = new hkMotorAction(pkInfo->m_body, pkInfo->m_axis.ToHK(hkva), pkInfo->m_spinRate, pkInfo->m_gain);
        SethkObject(po);
        po->removeReference();
        PostInit(apInfo);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x008BEC80 XB1.2.1 0x827D0740 PC1.2 0x00716FD0 PC1.1 0x0078FEF0 PC1.0 0x00790180 XB1.0 ?.
void bhkMotorAction::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    bhkUnaryAction::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    float fValue = GetSpinRate();
    apStrings->Add(NiGetViewerString("SpinRate", fValue));
    fValue = GetGain();
    apStrings->Add(NiGetViewerString("Gain", fValue));
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0078FD60 PC1.0 0x0078FFF0 XB1.0 ?.

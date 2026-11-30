// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotSpeedCtlr.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotSpeedCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysRotationModifier.h"

// INIT PC1.2.1 0x00A0D120 XB1.2.1 ? PC1.2 0x00A09140 PC1.1 0x009E5D30 PC1.0 0x009D4700 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4116C XB1.2.1 0x82A862E8 PC1.2 0x00BA5AF0 PC1.1 0x00B65E40 PC1.0 0x00B4C1C0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysInitialRotSpeedCtlr, NiPSysModifierFloatCtlr);

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00756A10 XB1.2.1 0x82652540 PC1.2 F0x0091BEC0 PC1.1 0x007AB990 PC1.0 0x007AA340 XB1.0 ?.
NiObject* NiPSysInitialRotSpeedCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysInitialRotSpeedCtlr* pkClone = new NiPSysInitialRotSpeedCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007569E0 XB1.2.1 0x826524B8 PC1.2 0x0091BF80 PC1.1 0x007AA150 PC1.0 0x007AA310 XB1.0 ?.
NiObject* NiPSysInitialRotSpeedCtlr::CreateObject()
{
    return new NiPSysInitialRotSpeedCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00756A60 XB1.2.1 0x82652620 PC1.2 F0x0091BF10 PC1.1 0x007AA1D0 PC1.0 0x007AA390 XB1.0 ?.
void NiPSysInitialRotSpeedCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysInitialRotSpeedCtlr::ms_RTTI
        .GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (-{; -}; m_kModifierName);NIASSERT(pkModifier -> m_pcModifierName).
// FUNCTION PC1.2.1 F0x007568B0 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AA370 PC1.0 F0x007AA1F0 XB1.0 ?.
bool NiPSysInitialRotSpeedCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
        return false;
    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    return NiIsKindOf(NiPSysRotationModifier, pkModifier);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x007569C0 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 F0x007AB7F0 PC1.0 F0x007AA300 XB1.0 ?.
void NiPSysInitialRotSpeedCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = static_cast<NiPSysRotationModifier*>(m_pkModifier)->GetInitialRotSpeed();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x007569D0 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 F0x007AB800 PC1.0 F0x007AB4E0 XB1.0 ?.
void NiPSysInitialRotSpeedCtlr::SetTargetFloatValue(float fValue)
{
    static_cast<NiPSysRotationModifier*>(m_pkModifier)->SetInitialRotSpeed(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysInitialRotSpeedCtlr::CopyMembers(NiPSysInitialRotSpeedCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(dest, cloning);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysInitialRotSpeedCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysInitialRotSpeedCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysInitialRotSpeedCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysInitialRotSpeedCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysInitialRotSpeedCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

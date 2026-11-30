// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotAngleVarCtlr.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotAngleVarCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysRotationModifier.h"

// INIT PC1.2.1 0x00A0D2B0 XB1.2.1 ? PC1.2 0x00A092D0 PC1.1 0x009E5EC0 PC1.0 0x009D4890 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B411AC XB1.2.1 0x82A862F0 PC1.2 0x00BA5B30 PC1.1 0x00B65EA4 PC1.0 0x00B4C224 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysInitialRotAngleVarCtlr, NiPSysModifierFloatCtlr);

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00756B10 XB1.2.1 0x82652728 PC1.2 F0x0091BEC0 PC1.1 F0x007AA3D0 PC1.0 0x007AA430 XB1.0 ?.
NiObject* NiPSysInitialRotAngleVarCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysInitialRotAngleVarCtlr* pkClone = new NiPSysInitialRotAngleVarCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00756AE0 XB1.2.1 ? PC1.2 0x0091C090 PC1.1 0x007AA240 PC1.0 0x007AA400 XB1.0 ?.
NiObject* NiPSysInitialRotAngleVarCtlr::CreateObject()
{
    return new NiPSysInitialRotAngleVarCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00756B60 XB1.2.1 0x82652788 PC1.2 F0x0091BF10 PC1.1 0x007AA2E0 PC1.0 0x007AA480 XB1.0 ?.
void NiPSysInitialRotAngleVarCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysInitialRotAngleVarCtlr::ms_RTTI
        .GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (-{; -}; m_kModifierName);NIASSERT(pkModifier -> m_pcModifierName).
// FUNCTION PC1.2.1 F0x007568B0 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AA370 PC1.0 F0x007AA1F0 XB1.0 ?.
bool NiPSysInitialRotAngleVarCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
        return false;
    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    return NiIsKindOf(NiPSysRotationModifier, pkModifier);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00756AC0 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 F0x007AB1B0 PC1.0 F0x007AB290 XB1.0 ?.
void NiPSysInitialRotAngleVarCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = static_cast<NiPSysRotationModifier*>(m_pkModifier)->GetInitialRotAngleVar();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00756AD0 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 F0x007AB1C0 PC1.0 F0x007AB2A0 XB1.0 ?.
void NiPSysInitialRotAngleVarCtlr::SetTargetFloatValue(float fValue)
{
    static_cast<NiPSysRotationModifier*>(m_pkModifier)->SetInitialRotAngleVar(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysInitialRotAngleVarCtlr::CopyMembers(NiPSysInitialRotAngleVarCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(dest, cloning);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysInitialRotAngleVarCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysInitialRotAngleVarCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysInitialRotAngleVarCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysInitialRotAngleVarCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysInitialRotAngleVarCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

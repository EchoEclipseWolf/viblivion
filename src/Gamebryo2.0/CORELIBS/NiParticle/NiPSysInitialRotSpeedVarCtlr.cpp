// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotSpeedVarCtlr.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotSpeedVarCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysRotationModifier.h"

// INIT PC1.2.1 0x00A0CF90 XB1.2.1 ? PC1.2 0x00A08FB0 PC1.1 0x009E5BA0 PC1.0 0x009D4570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41108 XB1.2.1 0x82A862E0 PC1.2 0x00BA5A8C PC1.1 0x00B65DDC PC1.0 0x00B4C15C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysInitialRotSpeedVarCtlr, NiPSysModifierFloatCtlr);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00756860 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 F0x007AB1B0 PC1.0 F0x007AB290 XB1.0 ?.
void NiPSysInitialRotSpeedVarCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = static_cast<NiPSysRotationModifier*>(m_pkModifier)->GetInitialRotSpeedVar();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00756870 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 F0x007AB1C0 PC1.0 F0x007AB2A0 XB1.0 ?.
void NiPSysInitialRotSpeedVarCtlr::SetTargetFloatValue(float fValue)
{
    static_cast<NiPSysRotationModifier*>(m_pkModifier)->SetInitialRotSpeedVar(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysInitialRotSpeedVarCtlr::CopyMembers(NiPSysInitialRotSpeedVarCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(dest, cloning);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00756910 XB1.2.1 0x826523E0 PC1.2 0x0091BEC0 PC1.1 0x007AA180 PC1.0 0x007AA250 XB1.0 ?.
NiObject* NiPSysInitialRotSpeedVarCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysInitialRotSpeedVarCtlr* pkClone = new NiPSysInitialRotSpeedVarCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00756880 XB1.2.1 0x82652358 PC1.2 0x0091BE80 PC1.1 0x007AA070 PC1.0 0x007AA1C0 XB1.0 ?.
NiObject* NiPSysInitialRotSpeedVarCtlr::CreateObject()
{
    return new NiPSysInitialRotSpeedVarCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00756960 XB1.2.1 0x82652440 PC1.2 0x0091BF10 PC1.1 0x007AA0F0 PC1.0 0x007AA2A0 XB1.0 ?.
void NiPSysInitialRotSpeedVarCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysInitialRotSpeedVarCtlr::ms_RTTI
        .GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (-{; -}; m_kModifierName);NIASSERT(pkModifier -> m_pcModifierName).
// FUNCTION PC1.2.1 0x007568B0 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AA370 PC1.0 0x007AA1F0 XB1.0 ?.
bool NiPSysInitialRotSpeedVarCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
        return false;
    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    return NiIsKindOf(NiPSysRotationModifier, pkModifier);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysInitialRotSpeedVarCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysInitialRotSpeedVarCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysInitialRotSpeedVarCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysInitialRotSpeedVarCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysInitialRotSpeedVarCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

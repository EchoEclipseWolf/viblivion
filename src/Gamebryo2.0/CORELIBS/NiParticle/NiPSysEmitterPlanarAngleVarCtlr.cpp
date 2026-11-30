// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterPlanarAngleVarCtlr.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterPlanarAngleVarCtlr.h"

// INIT PC1.2.1 0x00A0E0C0 XB1.2.1 ? PC1.2 0x00A0A0E0 PC1.1 0x009E6CD0 PC1.0 0x009D56A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41528 XB1.2.1 ? PC1.2 0x00BA5EAC PC1.1 0x00B66228 PC1.0 0x00B4C5A8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysEmitterPlanarAngleVarCtlr, NiPSysModifierFloatCtlr);

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00757150 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 0x007AB410 PC1.0 0x007AAA50 XB1.0 ?.
void NiPSysEmitterPlanarAngleVarCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysEmitter*) m_pkModifier)->GetPlanarAngleVar();
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00757160 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 0x007AB420 PC1.0 0x007AB5D0 XB1.0 ?.
void NiPSysEmitterPlanarAngleVarCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysEmitter*) m_pkModifier)->SetPlanarAngleVar(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysEmitterPlanarAngleVarCtlr::CopyMembers(NiPSysEmitterPlanarAngleVarCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(dest, cloning);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00757D50 XB1.2.1 ? PC1.2 F0x0091BEC0 PC1.1 0x007AB460 PC1.0 0x007AB610 XB1.0 ?.
NiObject* NiPSysEmitterPlanarAngleVarCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysEmitterPlanarAngleVarCtlr* pkClone = new NiPSysEmitterPlanarAngleVarCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00757D10 XB1.2.1 ? PC1.2 0x0091D370 PC1.1 0x007AB520 PC1.0 0x007AB5E0 XB1.0 ?.
NiObject* NiPSysEmitterPlanarAngleVarCtlr::CreateObject()
{
    return new NiPSysEmitterPlanarAngleVarCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00757DA0 XB1.2.1 ? PC1.2 F0x0091BF10 PC1.1 0x007AB5A0 PC1.0 0x007AB660 XB1.0 ?.
void NiPSysEmitterPlanarAngleVarCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysEmitterPlanarAngleVarCtlr::ms_RTTI
        .GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (-{; -}; m_kModifierName);NIASSERT(pkModifier -> m_pcModifierName).
// FUNCTION PC1.2.1 F0x00758250 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AB930 PC1.0 F0x007ABAE0 XB1.0 ?.
bool NiPSysEmitterPlanarAngleVarCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
        return false;
    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    return NiIsKindOf(NiPSysEmitter, pkModifier);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysEmitterPlanarAngleVarCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysEmitterPlanarAngleVarCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysEmitterPlanarAngleVarCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysEmitterPlanarAngleVarCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysEmitterPlanarAngleVarCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotAngleCtlr.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysInitialRotAngleCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysRotationModifier.h"

// INIT PC1.2.1 0x00A0D440 XB1.2.1 ? PC1.2 0x00A09460 PC1.1 0x009E6050 PC1.0 0x009D4A20 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41224 XB1.2.1 0x82A862F8 PC1.2 0x00BA5BA8 PC1.1 0x00B65F08 PC1.0 0x00B4C288 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysInitialRotAngleCtlr, NiPSysModifierFloatCtlr);

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 F0x007568B0 XB1.2.1 0x826525A0 PC1.2 0x0091C0C0 PC1.1 0x007AA370 PC1.0 F0x007AA1F0 XB1.0 ?.
bool NiPSysInitialRotAngleCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    assert(pkModifier);

    return NiPSysRotationModifier::IsKindOf(&NiPSysRotationModifier::ms_RTTI, pkModifier);
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00756BF0 XB1.2.1 0x82652888 PC1.2 F0x0091BEC0 PC1.1 0x007AA3D0 PC1.0 0x007AA510 XB1.0 ?.
NiObject* NiPSysInitialRotAngleCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysInitialRotAngleCtlr* pkClone = new NiPSysInitialRotAngleCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00756BC0 XB1.2.1 ? PC1.2 0x0091C1E0 PC1.1 0x007AA340 PC1.0 0x007AA4E0 XB1.0 ?.
NiObject* NiPSysInitialRotAngleCtlr::CreateObject()
{
    return new NiPSysInitialRotAngleCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00756C40 XB1.2.1 0x826528E8 PC1.2 F0x0091BF10 PC1.1 0x007AA420 PC1.0 0x007AA560 XB1.0 ?.
void NiPSysInitialRotAngleCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysInitialRotAngleCtlr::ms_RTTI
        .GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00757B40 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 F0x007AB310 PC1.0 F0x007AB3F0 XB1.0 ?.
void NiPSysInitialRotAngleCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = static_cast<NiPSysRotationModifier*>(m_pkModifier)->GetInitialRotAngle();
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00758210 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 F0x007AB320 PC1.0 F0x007ABAA0 XB1.0 ?.
void NiPSysInitialRotAngleCtlr::SetTargetFloatValue(float fValue)
{
    static_cast<NiPSysRotationModifier*>(m_pkModifier)->SetInitialRotAngle(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysInitialRotAngleCtlr::CopyMembers(NiPSysInitialRotAngleCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(dest, cloning);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysInitialRotAngleCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysInitialRotAngleCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysInitialRotAngleCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysInitialRotAngleCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysInitialRotAngleCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

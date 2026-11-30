// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldAttenuationCtlr.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldAttenuationCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"

// INIT PC1.2.1 0x00A0DDA0 XB1.2.1 ? PC1.2 0x00A09DC0 PC1.1 0x009E69B0 PC1.0 0x009D5380 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4146C XB1.2.1 ? PC1.2 0x00BA5DF0 PC1.1 0x00B66160 PC1.0 0x00B4C4E0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysFieldAttenuationCtlr, NiPSysModifierFloatCtlr);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPSysFieldModifier::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 F0x00757A30 XB1.2.1 0x82653C58 PC1.2 F0x0091C0C0 PC1.1 F0x007AB200 PC1.0 F0x007AB2E0 XB1.0 ?.
bool NiPSysFieldAttenuationCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    assert(pkModifier);

    return NiPSysFieldModifier::IsKindOf(&NiPSysFieldModifier::ms_RTTI, pkModifier);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757B80 XB1.2.1 ? PC1.2 F0x0091BEC0 PC1.1 0x007AB360 PC1.0 0x007AB430 XB1.0 ?.
NiObject* NiPSysFieldAttenuationCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysFieldAttenuationCtlr* pkClone = new NiPSysFieldAttenuationCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757B50 XB1.2.1 ? PC1.2 0x0091D190 PC1.1 0x007AB330 PC1.0 0x007AB400 XB1.0 ?.
NiObject* NiPSysFieldAttenuationCtlr::CreateObject()
{
    return new NiPSysFieldAttenuationCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00757BD0 XB1.2.1 ? PC1.2 F0x0091BF10 PC1.1 0x007AB3B0 PC1.0 0x007AB480 XB1.0 ?.
void NiPSysFieldAttenuationCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysFieldAttenuationCtlr::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00757B40 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 F0x007AB310 PC1.0 F0x007AB3F0 XB1.0 ?.
void NiPSysFieldAttenuationCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = static_cast<NiPSysFieldModifier*>(m_pkModifier)->GetAttenuation();
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00758210 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 F0x007AB320 PC1.0 F0x007ABAA0 XB1.0 ?.
void NiPSysFieldAttenuationCtlr::SetTargetFloatValue(float fValue)
{
    static_cast<NiPSysFieldModifier*>(m_pkModifier)->SetAttenuation(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysFieldAttenuationCtlr::CopyMembers(NiPSysFieldAttenuationCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(dest, cloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysFieldAttenuationCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysFieldAttenuationCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysFieldAttenuationCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysFieldAttenuationCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysFieldAttenuationCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

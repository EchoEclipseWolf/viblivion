// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterDeclinationCtlr.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterDeclinationCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterSpeedCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldMagnitudeCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysFieldModifier.h"

// INIT PC1.2.1 0x00A0E890 XB1.2.1 ? PC1.2 0x00A0A8B0 PC1.1 0x009E74A0 PC1.0 0x009D5E70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41708 XB1.2.1 ? PC1.2 0x00BA608C PC1.1 0x00B6641C PC1.0 0x00B4C79C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysEmitterDeclinationCtlr, NiPSysModifierFloatCtlr);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -assert(pkModifier);).
// FUNCTION PC1.2.1 F0x00758250 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AB930 PC1.0 F0x007ABAE0 XB1.0 ?.
bool NiPSysEmitterDeclinationCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
        return false;
    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    return NiIsKindOf(NiPSysEmitter, pkModifier);
}

// FUNCTION PC1.2.1 F0x00757E50 XB1.2.1 ? PC1.2 F0x0091BFB0 PC1.1 F0x00812030 PC1.0 F0x007B0910 XB1.0 ?.
// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPSysEmitter::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x00758250 XB1.2.1 0x82653F98 PC1.2 F0x0091C0C0 PC1.1 0x007AB930 PC1.0 0x007ABAE0 XB1.0 ?.
bool NiPSysEmitterSpeedCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    assert(pkModifier);

    return NiPSysEmitter::IsKindOf(&NiPSysEmitter::ms_RTTI, pkModifier);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757B40 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 0x007AB310 PC1.0 0x007AB3F0 XB1.0 ?.
void NiPSysEmitterDeclinationCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysEmitter*) m_pkModifier)->GetDeclination();
}

// FUNCTION PC1.2.1 F0x00757E50 XB1.2.1 ? PC1.2 F0x0091BFB0 PC1.1 F0x00812030 PC1.0 F0x007B0910 XB1.0 ?.
// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756860 XB1.2.1 ? PC1.2 0x0091D030 PC1.1 0x007AB1B0 PC1.0 0x007AB290 XB1.0 ?.
void NiPSysFieldMagnitudeCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysFieldModifier*) m_pkModifier)->GetMagnitude();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758210 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 0x007AB320 PC1.0 0x007ABAA0 XB1.0 ?.
void NiPSysEmitterDeclinationCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysEmitter*) m_pkModifier)->SetDeclination(fValue);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756870 XB1.2.1 ? PC1.2 0x0091BE70 PC1.1 0x007AB1C0 PC1.0 0x007AB2A0 XB1.0 ?.
void NiPSysFieldMagnitudeCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysFieldModifier*) m_pkModifier)->SetMagnitude(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysEmitterDeclinationCtlr::CopyMembers(NiPSysEmitterDeclinationCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(dest, cloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007582B0 XB1.2.1 ? PC1.2 F0x0091BEC0 PC1.1 0x007ABA70 PC1.0 0x007ABB40 XB1.0 ?.
NiObject* NiPSysEmitterDeclinationCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysEmitterDeclinationCtlr* pkClone = new NiPSysEmitterDeclinationCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758220 XB1.2.1 ? PC1.2 0x0091D8B0 PC1.1 0x007ABA40 PC1.0 0x007ABAB0 XB1.0 ?.
NiObject* NiPSysEmitterDeclinationCtlr::CreateObject()
{
    return new NiPSysEmitterDeclinationCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00758300 XB1.2.1 ? PC1.2 F0x0091BF10 PC1.1 0x007ABAC0 PC1.0 0x007ABB90 XB1.0 ?.
void NiPSysEmitterDeclinationCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysEmitterDeclinationCtlr::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysEmitterDeclinationCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysEmitterDeclinationCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysEmitterDeclinationCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysEmitterDeclinationCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysEmitterDeclinationCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

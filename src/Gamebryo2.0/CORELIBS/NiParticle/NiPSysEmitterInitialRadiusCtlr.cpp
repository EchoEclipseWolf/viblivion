// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterInitialRadiusCtlr.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterInitialRadiusCtlr.h"

// INIT PC1.2.1 0x00A0E570 XB1.2.1 ? PC1.2 0x00A0A590 PC1.1 0x009E7180 PC1.0 0x009D5B50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41658 XB1.2.1 ? PC1.2 0x00BA5FDC PC1.1 0x00B66354 PC1.0 0x00B4C6D4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysEmitterInitialRadiusCtlr, NiPSysModifierFloatCtlr);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758020 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 0x007AB6F0 PC1.0 0x007AB8B0 XB1.0 ?.
void NiPSysEmitterInitialRadiusCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysEmitter*) m_pkModifier)->GetInitialRadius();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758030 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 0x007AB700 PC1.0 0x007AB8C0 XB1.0 ?.
void NiPSysEmitterInitialRadiusCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysEmitter*) m_pkModifier)->SetInitialRadius(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysEmitterInitialRadiusCtlr::CopyMembers(NiPSysEmitterInitialRadiusCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(dest, cloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758070 XB1.2.1 0x82654730 PC1.2 F0x0091BEC0 PC1.1 0x007AB740 PC1.0 0x007AB900 XB1.0 ?.
NiObject* NiPSysEmitterInitialRadiusCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysEmitterInitialRadiusCtlr* pkClone =
        new NiPSysEmitterInitialRadiusCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00758040 XB1.2.1 ? PC1.2 0x0091D6C0 PC1.1 0x007AB810 PC1.0 0x007AB8D0 XB1.0 ?.
NiObject* NiPSysEmitterInitialRadiusCtlr::CreateObject()
{
    return new NiPSysEmitterInitialRadiusCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x007580C0 XB1.2.1 ? PC1.2 F0x0091BF10 PC1.1 0x007AB890 PC1.0 0x007AB950 XB1.0 ?.
void NiPSysEmitterInitialRadiusCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysEmitterInitialRadiusCtlr::ms_RTTI
        .GetName()));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -assert(pkModifier);).
// FUNCTION PC1.2.1 F0x00758250 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AB930 PC1.0 F0x007ABAE0 XB1.0 ?.
bool NiPSysEmitterInitialRadiusCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
        return false;
    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    return NiIsKindOf(NiPSysEmitter, pkModifier);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysEmitterInitialRadiusCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysEmitterInitialRadiusCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysEmitterInitialRadiusCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysEmitterInitialRadiusCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysEmitterInitialRadiusCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

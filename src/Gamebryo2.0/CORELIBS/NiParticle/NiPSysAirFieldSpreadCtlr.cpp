// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldSpreadCtlr.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldInheritVelocityCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldSpreadCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0F830 XB1.2.1 ? PC1.2 0x00A0B850 PC1.1 0x009E8440 PC1.0 0x009D6E10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41AC4 XB1.2.1 0x82A863A8 PC1.2 0x00BA6448 PC1.1 0x00B66804 PC1.0 0x00B4CB84 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysAirFieldSpreadCtlr, NiPSysModifierFloatCtlr);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075C090 XB1.2.1 0x82658870 PC1.2 0x009216D0 PC1.1 0x007AF680 PC1.0 0x007AF780 XB1.0 ?.
void NiPSysAirFieldSpreadCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysAirFieldModifier*) m_pkModifier)->GetSpread();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075C0A0 XB1.2.1 0x82658880 PC1.2 0x009216E0 PC1.1 0x007AF690 PC1.0 0x007AF790 XB1.0 ?.
void NiPSysAirFieldSpreadCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysAirFieldModifier*) m_pkModifier)->SetSpread(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysAirFieldSpreadCtlr::CopyMembers(NiPSysAirFieldSpreadCtlr* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075C120 XB1.2.1 0x826588B8 PC1.2 0x009217C0 PC1.1 0x007AF710 PC1.0 0x007AF870 XB1.0 ?.
NiObject* NiPSysAirFieldSpreadCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysAirFieldSpreadCtlr* pkClone = new NiPSysAirFieldSpreadCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075C0F0 XB1.2.1 ? PC1.2 0x00921730 PC1.1 0x007AF6E0 PC1.0 0x007AF7E0 XB1.0 ?.
NiObject* NiPSysAirFieldSpreadCtlr::CreateObject()
{
    return new NiPSysAirFieldSpreadCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075C170 XB1.2.1 0x82658918 PC1.2 0x00921810 PC1.1 0x007AF760 PC1.0 0x007AF8C0 XB1.0 ?.
void NiPSysAirFieldSpreadCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysAirFieldSpreadCtlr::ms_RTTI
        .GetName()));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -assert(pkModifier);).
// FUNCTION PC1.2.1 F0x0075D480 XB1.2.1 ? PC1.2 0x00921760 PC1.1 F0x007B07A0 PC1.0 0x007AF810 XB1.0 ?.
bool NiPSysAirFieldSpreadCtlr::InterpTargetIsCorrectType(
    NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
        return false;
    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    return NiIsKindOf(NiPSysAirFieldModifier, pkModifier);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysAirFieldSpreadCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysAirFieldSpreadCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysAirFieldSpreadCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysAirFieldSpreadCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysAirFieldSpreadCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

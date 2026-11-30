// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldAirFrictionCtlr.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldAirFrictionCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldInheritVelocityCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldSpreadCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"

// INIT PC1.2.1 0x00A0FCE0 XB1.2.1 ? PC1.2 0x00A0BD00 PC1.1 0x009E88F0 PC1.0 0x009D72C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41BF8 XB1.2.1 0x82A863C0 PC1.2 0x00BA657C PC1.1 0x00B66930 PC1.0 0x00B4CCB0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysAirFieldAirFrictionCtlr, NiPSysModifierFloatCtlr);

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysAirFieldAirFrictionCtlr::CopyMembers(
    NiPSysAirFieldAirFrictionCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(dest, cloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D3F0 XB1.2.1 0x82659D00 PC1.2 0x00922A80 PC1.1 0x007B08B0 PC1.0 0x007B09E0 XB1.0 ?.
void NiPSysAirFieldAirFrictionCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysAirFieldModifier*) m_pkModifier)->GetAirFriction();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D400 XB1.2.1 0x82659D10 PC1.2 0x00922A90 PC1.1 0x007B08C0 PC1.0 0x007B09F0 XB1.0 ?.
void NiPSysAirFieldAirFrictionCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysAirFieldModifier*) m_pkModifier)->SetAirFriction(fValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D4E0 XB1.2.1 ? PC1.2 0x00922B10 PC1.1 0x007B0950 PC1.0 0x007B0AC0 XB1.0 ?.
NiObject* NiPSysAirFieldAirFrictionCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysAirFieldAirFrictionCtlr* pkClone = new NiPSysAirFieldAirFrictionCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D450 XB1.2.1 0x82659C88 PC1.2 0x00922AE0 PC1.1 0x007B0910 PC1.0 0x007B0A40 XB1.0 ?.
NiObject* NiPSysAirFieldAirFrictionCtlr::CreateObject()
{
    return new NiPSysAirFieldAirFrictionCtlr;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 0x0091D8E0 PC1.1 0x007AA270 PC1.0 0x007B0A70 XB1.0 ?.
void NiPSysAirFieldAirFrictionCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 0x007AA280 PC1.0 0x007B0A80 XB1.0 ?.
void NiPSysAirFieldAirFrictionCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 0x0091D7E0 PC1.1 0x007AA950 PC1.0 0x007B0A90 XB1.0 ?.
bool NiPSysAirFieldAirFrictionCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 0x0091D070 PC1.1 0x007AA960 PC1.0 0x007B0AA0 XB1.0 ?.
void NiPSysAirFieldAirFrictionCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 0x007B0940 PC1.0 0x007B0AB0 XB1.0 ?.
bool NiPSysAirFieldAirFrictionCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075D530 XB1.2.1 0x82659E28 PC1.2 0x00922B60 PC1.1 0x007B09A0 PC1.0 0x007B0B10 XB1.0 ?.
void NiPSysAirFieldAirFrictionCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiPSysAirFieldAirFrictionCtlr::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x00757E50 XB1.2.1 0x826546D0 PC1.2 0x0091BFB0 PC1.1 0x00812030 PC1.0 0x007B0910 XB1.0 ?.

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -assert(pkModifier);).
// FUNCTION PC1.2.1 F0x0075D480 XB1.2.1 ? PC1.2 F0x00921760 PC1.1 F0x007B07A0 PC1.0 F0x007AF810 XB1.0 ?.
bool NiPSysAirFieldAirFrictionCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
        return false;
    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    return NiIsKindOf(NiPSysAirFieldModifier, pkModifier);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPSysAirFieldModifier::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x0075D480 XB1.2.1 0x82659DA8 PC1.2 F0x00921760 PC1.1 0x007B07A0 PC1.0 F0x007AF810 XB1.0 ?.
bool NiPSysAirFieldInheritVelocityCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    assert(pkModifier);

    return NiPSysAirFieldModifier::IsKindOf(&NiPSysAirFieldModifier::ms_RTTI, pkModifier);
}

// FUNCTION PC1.2.1 0x0075D580 XB1.2.1 ? PC1.2 0x00922BB0 PC1.1 0x007B09F0 PC1.0 0x007B0B60 XB1.0 ?.
template class NiTArray<NiTArray<NiPointer<NiAVObject > > * >;

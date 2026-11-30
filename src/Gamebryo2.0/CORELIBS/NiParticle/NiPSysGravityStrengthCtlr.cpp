// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityStrengthCtlr.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityStrengthCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"

// INIT PC1.2.1 0x00A0D760 XB1.2.1 ? PC1.2 0x00A09780 PC1.1 0x009E6370 PC1.0 0x009D4D40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B412EC XB1.2.1 0x82A86308 PC1.2 0x00BA5C70 PC1.1 0x00B65FD0 PC1.0 0x00B4C350 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysGravityStrengthCtlr, NiPSysModifierFloatCtlr);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysGravityStrengthCtlr::NiPSysGravityStrengthCtlr() {}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPSysGravityModifier::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x007571B0 XB1.2.1 0x82652FB8 PC1.2 0x0091C7C0 PC1.1 0x007AA970 PC1.0 0x007AAA90 XB1.0 ?.
bool NiPSysGravityStrengthCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    assert(pkModifier);

    return NiPSysGravityModifier::IsKindOf(&NiPSysGravityModifier::ms_RTTI, pkModifier);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757150 XB1.2.1 ? PC1.2 F0x0091D030 PC1.1 F0x007AB410 PC1.0 F0x007AAA50 XB1.0 ?.
void NiPSysGravityStrengthCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysGravityModifier*) m_pkModifier)->GetStrength();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757160 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 F0x007AB420 PC1.0 F0x007AB5D0 XB1.0 ?.
void NiPSysGravityStrengthCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysGravityModifier*) m_pkModifier)->SetStrength(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysGravityStrengthCtlr::CopyMembers(NiPSysGravityStrengthCtlr* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757210 XB1.2.1 ? PC1.2 0x0091C820 PC1.1 0x007AA9D0 PC1.0 0x007AAAF0 XB1.0 ?.
NiObject* NiPSysGravityStrengthCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysGravityStrengthCtlr* pkClone = new NiPSysGravityStrengthCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757170 XB1.2.1 0x82652ED0 PC1.2 0x0091C790 PC1.1 0x007AA920 PC1.0 0x007AAA60 XB1.0 ?.
NiObject* NiPSysGravityStrengthCtlr::CreateObject()
{
    return new NiPSysGravityStrengthCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00757260 XB1.2.1 0x82653038 PC1.2 0x0091C870 PC1.1 0x007AAA20 PC1.0 0x007AAB40 XB1.0 ?.
void NiPSysGravityStrengthCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysGravityStrengthCtlr::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysGravityStrengthCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysGravityStrengthCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysGravityStrengthCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysGravityStrengthCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// FUNCTION PC1.2.1 F0x0075E700 XB1.2.1 ? PC1.2 F0x00923CB0 PC1.1 F0x007B4AC0 PC1.0 F0x007B4BE0 XB1.0 ?.
NiPSysGravityStrengthCtlr::~NiPSysGravityStrengthCtlr()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysGravityStrengthCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

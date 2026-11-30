// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierActiveCtlr.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierActiveCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierBoolCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0CE00 XB1.2.1 ? PC1.2 0x00A08E20 PC1.1 0x009E5A10 PC1.0 0x009D43E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B410AC XB1.2.1 0x82A862D8 PC1.2 0x00BA5A30 PC1.1 0x00B65D78 PC1.0 0x00B4C0F8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysModifierActiveCtlr, NiPSysModifierBoolCtlr);

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756770 XB1.2.1 0x82652268 PC1.2 0x0091BD80 PC1.1 0x007A9F80 PC1.0 0x007AA0D0 XB1.0 ?.
bool NiPSysModifierActiveCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
    {
        return false;
    }

    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);

    if (pkModifier)
        return true;
    else
        return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756700 XB1.2.1 ? PC1.2 0x0091BD10 PC1.1 0x007A9F10 PC1.0 0x007AA060 XB1.0 ?.
void NiPSysModifierActiveCtlr::GetTargetBoolValue(bool& bValue)
{
    assert(m_pkModifier);
    bValue = m_pkModifier->GetActive();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756710 XB1.2.1 0x826521D8 PC1.2 0x0091BD20 PC1.1 0x007A9F20 PC1.0 0x007AA070 XB1.0 ?.
void NiPSysModifierActiveCtlr::SetTargetBoolValue(bool bValue)
{
    assert(m_pkModifier);
    if (m_pkModifier->GetActive() != bValue)
    {
        m_pkModifier->SetActive(bValue);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysModifierActiveCtlr::CopyMembers(
    NiPSysModifierActiveCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierBoolCtlr::CopyMembers(dest, cloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007567B0 XB1.2.1 0x82652208 PC1.2 0x0091BDC0 PC1.1 0x007A9FC0 PC1.0 0x007AA110 XB1.0 ?.
NiObject* NiPSysModifierActiveCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysModifierActiveCtlr* pkClone = new NiPSysModifierActiveCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756730 XB1.2.1 0x82652148 PC1.2 0x0091BD40 PC1.1 0x007A9F40 PC1.0 0x007AA090 XB1.0 ?.
NiObject* NiPSysModifierActiveCtlr::CreateObject()
{
    return new NiPSysModifierActiveCtlr;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00756760 XB1.2.1 ? PC1.2 0x0091BD70 PC1.1 0x007A9F70 PC1.0 0x007AA0C0 XB1.0 ?.
void NiPSysModifierActiveCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierBoolCtlr::LinkObject(kStream);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00756800 XB1.2.1 0x826522E0 PC1.2 0x0091BE10 PC1.1 0x007AA010 PC1.0 0x007AA160 XB1.0 ?.
void NiPSysModifierActiveCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierBoolCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysModifierActiveCtlr::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysModifierActiveCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierBoolCtlr::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysModifierActiveCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierBoolCtlr::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysModifierActiveCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierBoolCtlr::SaveBinary(kStream);
}

// FUNCTION PC1.2.1 F0x0075E700 XB1.2.1 ? PC1.2 F0x00923CB0 PC1.1 F0x007B4AC0 PC1.0 F0x007B4BE0 XB1.0 ?.
NiPSysModifierActiveCtlr::~NiPSysModifierActiveCtlr()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysModifierActiveCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierBoolCtlr::IsEqual(pkObject);
}

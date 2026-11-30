// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterPlanarAngleCtlr.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterPlanarAngleCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierFloatCtlr.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A0E250 XB1.2.1 ? PC1.2 0x00A0A270 PC1.1 0x009E6E60 PC1.0 0x009D5830 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41578 XB1.2.1 ? PC1.2 0x00BA5EFC PC1.1 0x00B6628C PC1.0 0x00B4C60C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysEmitterPlanarAngleCtlr, NiPSysModifierFloatCtlr);

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007578F0 XB1.2.1 ? PC1.2 F0x0091CF10 PC1.1 F0x007AB0A0 PC1.0 F0x007AB180 XB1.0 ?.
void NiPSysEmitterPlanarAngleCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = static_cast<NiPSysEmitter*>(m_pkModifier)->GetPlanarAngle();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysEmitterPlanarAngleCtlr::CopyMembers(
    NiPSysEmitterPlanarAngleCtlr* dest, NiCloningProcess& cloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(dest, cloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757E00 XB1.2.1 ? PC1.2 F0x0091BE70 PC1.1 0x007AA910 PC1.0 0x007AB6C0 XB1.0 ?.
void NiPSysEmitterPlanarAngleCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysEmitter*) m_pkModifier)->SetPlanarAngle(fValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757E70 XB1.2.1 ? PC1.2 F0x0091BEC0 PC1.1 0x007AB550 PC1.0 0x007AB700 XB1.0 ?.
NiObject* NiPSysEmitterPlanarAngleCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysEmitterPlanarAngleCtlr* pkClone = new NiPSysEmitterPlanarAngleCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00757E10 XB1.2.1 ? PC1.2 0x0091D460 PC1.1 0x007AB610 PC1.0 0x007AB6D0 XB1.0 ?.
NiObject* NiPSysEmitterPlanarAngleCtlr::CreateObject()
{
    return new NiPSysEmitterPlanarAngleCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00757EC0 XB1.2.1 ? PC1.2 F0x0091BF10 PC1.1 0x007AB690 PC1.0 0x007AB750 XB1.0 ?.
void NiPSysEmitterPlanarAngleCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysEmitterPlanarAngleCtlr::ms_RTTI
        .GetName()));
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}; -assert(pkModifier);).
// FUNCTION PC1.2.1 F0x00758250 XB1.2.1 ? PC1.2 F0x0091C0C0 PC1.1 F0x007AB930 PC1.0 F0x007ABAE0 XB1.0 ?.
bool NiPSysEmitterPlanarAngleCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiPSysModifierCtlr::InterpTargetIsCorrectType(pkTarget))
        return false;
    NiPSysModifier* pkModifier = ((NiParticleSystem*) pkTarget)
        ->GetModifierByName(m_pcModifierName);
    return NiIsKindOf(NiPSysEmitter, pkModifier);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysEmitterPlanarAngleCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysEmitterPlanarAngleCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysEmitterPlanarAngleCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysEmitterPlanarAngleCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// FUNCTION PC1.2.1 F0x0075E700 XB1.2.1 ? PC1.2 F0x00923CB0 PC1.1 F0x007B4AC0 PC1.0 F0x007B4BE0 XB1.0 ?.
NiPSysEmitterPlanarAngleCtlr::~NiPSysEmitterPlanarAngleCtlr()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysEmitterPlanarAngleCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

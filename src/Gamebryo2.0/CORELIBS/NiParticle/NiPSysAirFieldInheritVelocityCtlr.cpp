// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldInheritVelocityCtlr.cpp).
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

// INIT PC1.2.1 0x00A0FB50 XB1.2.1 ? PC1.2 0x00A0BB70 PC1.1 0x009E8760 PC1.0 0x009D7130 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41B78 XB1.2.1 ? PC1.2 0x00BA64FC PC1.1 0x00B668CC PC1.0 0x00B4CC4C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysAirFieldInheritVelocityCtlr, NiPSysModifierFloatCtlr);

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D2A0 XB1.2.1 0x82659B68 PC1.2 0x00922940 PC1.1 0x007B0710 PC1.0 0x007B0880 XB1.0 ?.
void NiPSysAirFieldInheritVelocityCtlr::GetTargetFloatValue(float& fValue)
{
    fValue = ((NiPSysAirFieldModifier*) m_pkModifier)->GetInheritVelocity();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D2B0 XB1.2.1 0x82659B78 PC1.2 0x00922950 PC1.1 0x007B0720 PC1.0 0x007B0890 XB1.0 ?.
void NiPSysAirFieldInheritVelocityCtlr::SetTargetFloatValue(float fValue)
{
    ((NiPSysAirFieldModifier*) m_pkModifier)->SetInheritVelocity(fValue);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysAirFieldInheritVelocityCtlr::CopyMembers(NiPSysAirFieldInheritVelocityCtlr* pkDest, NiCloningProcess& kCloning)
{
    NiPSysModifierFloatCtlr::CopyMembers(pkDest, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D340 XB1.2.1 0x82659BB0 PC1.2 0x009229D0 PC1.1 0x007B0800 PC1.0 0x007B0930 XB1.0 ?.
NiObject* NiPSysAirFieldInheritVelocityCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysAirFieldInheritVelocityCtlr* pkClone = new NiPSysAirFieldInheritVelocityCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D300 XB1.2.1 0x82659AE8 PC1.2 0x009229A0 PC1.1 0x007B0770 PC1.0 0x007B08E0 XB1.0 ?.
NiObject* NiPSysAirFieldInheritVelocityCtlr::CreateObject()
{
    return new NiPSysAirFieldInheritVelocityCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075D390 XB1.2.1 ? PC1.2 0x00922A20 PC1.1 0x007B0850 PC1.0 0x007B0980 XB1.0 ?.
void NiPSysAirFieldInheritVelocityCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiPSysModifierFloatCtlr::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(
        NiPSysAirFieldInheritVelocityCtlr::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757D40 XB1.2.1 ? PC1.2 F0x0091D8E0 PC1.1 F0x007AA270 PC1.0 F0x007B0A70 XB1.0 ?.
void NiPSysAirFieldInheritVelocityCtlr::LoadBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00757E40 XB1.2.1 ? PC1.2 F0x0091CF70 PC1.1 F0x007AA280 PC1.0 F0x007B0A80 XB1.0 ?.
void NiPSysAirFieldInheritVelocityCtlr::LinkObject(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00758150 XB1.2.1 ? PC1.2 F0x0091D7E0 PC1.1 F0x007AA950 PC1.0 F0x007B0A90 XB1.0 ?.
bool NiPSysAirFieldInheritVelocityCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiPSysModifierFloatCtlr::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075D330 XB1.2.1 ? PC1.2 F0x0091D070 PC1.1 F0x007AA960 PC1.0 F0x007B0AA0 XB1.0 ?.
void NiPSysAirFieldInheritVelocityCtlr::SaveBinary(NiStream& kStream)
{
    NiPSysModifierFloatCtlr::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x007571A0 XB1.2.1 ? PC1.2 F0x0091BEB0 PC1.1 F0x007B0940 PC1.0 F0x007B0AB0 XB1.0 ?.
bool NiPSysAirFieldInheritVelocityCtlr::IsEqual(NiObject* pkObject)
{
    return NiPSysModifierFloatCtlr::IsEqual(pkObject);
}

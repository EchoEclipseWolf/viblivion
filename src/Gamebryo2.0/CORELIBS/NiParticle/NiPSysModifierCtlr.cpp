// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.cpp).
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
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierBoolCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifierCtlr.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>

// INIT PC1.2.1 0x00A101C0 XB1.2.1 ? PC1.2 0x00A0C1E0 PC1.1 0x009E8FB0 PC1.0 0x009D7980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B41E14 XB1.2.1 0x82A86280 PC1.2 0x00BA6794 PC1.1 0x00B66CF0 PC1.0 0x00B4D070 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysModifierCtlr, NiSingleInterpController);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E540 XB1.2.1 0x8264D7A8 PC1.2 0x00923AF0 PC1.1 0x007B4920 PC1.0 0x007B4A40 XB1.0 ?.
NiPSysModifierCtlr::NiPSysModifierCtlr() : m_pcModifierName(NULL),
    m_pkModifier(NULL)
{
}

#define DEFINE_NIPSYS_MODIFIER_CTLR_VIEWER(name, base) \
void name::GetViewerStrings(NiViewerStringsArray* strings) \
{ \
    base::GetViewerStrings(strings); \
    strings->Add( \
        NiGetViewerString(ms_RTTI.GetName())); \
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E700 XB1.2.1 0x8264D8B0 PC1.2 0x00923CB0 PC1.1 0x007B4AC0 PC1.0 0x007B4BE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0075E570 XB1.2.1 0x8264D800 PC1.2 0x00923B20 PC1.1 0x007B4950 PC1.0 0x007B4A70 XB1.0 ?.
NiPSysModifierCtlr::~NiPSysModifierCtlr()
{
    delete[] m_pcModifierName;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E5C0 XB1.2.1 0x8264D918 PC1.2 0x00923B70 PC1.1 0x007B4990 PC1.0 0x007B4AB0 XB1.0 ?.
void NiPSysModifierCtlr::SetTarget(NiObjectNET* pkTarget)
{
    // Clear the modifier pointer.
    m_pkModifier = NULL;

    // Call the base class SetTarget.
    NiSingleInterpController::SetTarget(pkTarget);

    // If the target was set to something other than NULL, retreive the
    // modifier pointer using the name.
    if (m_pTarget)
    {
        GetModifierPointerFromName();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiParticleSystem::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x0075E600 XB1.2.1 0x8264D980 PC1.2 0x00923BB0 PC1.1 0x007B49D0 PC1.0 0x007B4AF0 XB1.0 ?.
bool NiPSysModifierCtlr::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{  
    if (!NiParticleSystem::IsKindOf(&NiParticleSystem::ms_RTTI, pkTarget) || !m_pcModifierName)
    {
        return false;
    }

    if (m_pTarget)
    {
        if (((NiParticleSystem*) pkTarget)->GetModifierByName(
            m_pcModifierName))
        {
            return true;
        }
    }

    return false;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiPSysModifierCtlr::HandleReset()
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x0075E670 XB1.2.1 0x8264D848 PC1.2 0x00923C20 PC1.1 0x007B4A30 PC1.0 0x007B4B50 XB1.0 ?.
void NiPSysModifierCtlr::ProcessClone(NiCloningProcess& kCloning)
{
    NiSingleInterpController::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bSuccess = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bSuccess);
    NiPSysModifierCtlr* pkDest = (NiPSysModifierCtlr*) pkClone;

    if (m_pTarget && pkDest->m_pTarget)
    {
        assert(m_pkModifier);

        (kCloning.m_pkCloneMap->GetAt(m_pkModifier, pkClone));

        pkDest->m_pkModifier = (NiPSysModifier*) pkClone;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E6C0 XB1.2.1 0x8264DA28 PC1.2 0x00923C70 PC1.1 0x007B4A80 PC1.0 0x007B4BA0 XB1.0 ?.
void NiPSysModifierCtlr::PostLinkObject(NiStream& kStream)
{
    NiSingleInterpController::PostLinkObject(kStream);
    if (m_pTarget)
    {
        GetModifierPointerFromName();
    }
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; m_kModifierName -> m_pcModifierName; m_kModifierName -> m_pcModifierName).
// FUNCTION PC1.2.1 0x0075E760 XB1.2.1 0x8264DA88 PC1.2 0x00923D10 PC1.1 0x007B4B20 PC1.0 0x007B4C40 XB1.0 ?.
void NiPSysModifierCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiSingleInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysModifierCtlr::ms_RTTI.GetName()));

    assert(m_pcModifierName);
    pkStrings->Add(NiGetViewerString("Modifier Name", 
        (const char*)m_pcModifierName));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C3680 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x007BBC80 PC1.0 F0x006FF210 XB1.0 ?.
bool NiPSysModifierCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiSingleInterpController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0075E410 XB1.2.1 ? PC1.2 F0x009874A0 PC1.1 F0x007DE260 PC1.0 F0x007B4910 XB1.0 ?.
void NiPSysModifierCtlr::CopyMembers(NiPSysModifierCtlr* pkDest,
    NiCloningProcess& kCloning)
{
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
    operator delete(pkDest->m_pcModifierName);
    if (!m_pcModifierName)
    {
        pkDest->m_pcModifierName = 0;
        return;
    }
    const size_t length = strlen(m_pcModifierName) + 1;
    pkDest->m_pcModifierName = static_cast<char*>(FormHeap_Allocate(length));
    NiStrcpy(pkDest->m_pcModifierName, length, m_pcModifierName);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E460 XB1.2.1 0x8264D5C0 PC1.2 0x009239F0 PC1.1 0x007DE290 PC1.0 0x007B4940 XB1.0 ?.
void NiPSysModifierCtlr::LoadBinary(NiStream& kStream)
{
    NiSingleInterpController::LoadBinary(kStream);

    kStream.LoadCString(m_pcModifierName);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006ECCB0 XB1.2.1 0x82695A88 PC1.2 F0x00987510 PC1.1 F0x007DE2E0 PC1.0 0x007B4970 XB1.0 ?.
void NiPSysModifierCtlr::SaveBinary(NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);

    assert(m_pcModifierName);
    kStream.SaveCString(m_pcModifierName);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E490 XB1.2.1 0x8264D608 PC1.2 0x00923A10 PC1.1 0x007B4870 PC1.0 0x007B4990 XB1.0 ?.
bool NiPSysModifierCtlr::IsEqual(NiObject* pkObject)
{
    if (!NiSingleInterpController::IsEqual(pkObject))
    {
        return false;
    }

    NiPSysModifierCtlr* pkDest = (NiPSysModifierCtlr*) pkObject;

    if ((m_pkModifier && !pkDest->m_pkModifier) ||
        (!m_pkModifier && pkDest->m_pkModifier) ||
        (m_pkModifier && pkDest->m_pkModifier && 
            !m_pkModifier->IsEqual(pkDest->m_pkModifier)))
    {
        return false;
    }

    if ((m_pcModifierName && !pkDest->m_pcModifierName) ||
        (!m_pcModifierName && pkDest->m_pcModifierName) ||
        (m_pcModifierName && pkDest->m_pcModifierName &&
            strcmp(m_pcModifierName, pkDest->m_pcModifierName) != 0))
    {
        return false;
    }

    return true;
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006ECC80 XB1.2.1 ? PC1.2 F0x0051C110 PC1.1 F0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
const char* NiPSysModifierCtlr::GetCtlrID()
{
    return m_pcModifierName;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075E480 XB1.2.1 ? PC1.2 F0x00987360 PC1.1 F0x007DE2B0 PC1.0 0x007B4960 XB1.0 ?.
void NiPSysModifierCtlr::LinkObject(NiStream& kStream)
{
    NiSingleInterpController::LinkObject(kStream);
}

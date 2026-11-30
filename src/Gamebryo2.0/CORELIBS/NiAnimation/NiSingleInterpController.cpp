// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSingleInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE210 XB1.2.1 ? PC1.2 0x00968F60 PC1.1 0x007274E0 PC1.0 0x00727730 XB1.0 ?.
void NiSingleInterpController::SetInterpolator(NiInterpolator* pkInterpolator,
    unsigned short usIndex)
{
    assert(usIndex == 0);
    assert(!pkInterpolator || InterpolatorIsCorrectType(pkInterpolator,
        usIndex));
    m_spInterpolator = pkInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE1B0 XB1.2.1 0x826711E0 PC1.2 0x00968F10 PC1.1 0x00727480 PC1.0 0x007276D0 XB1.0 ?.
bool NiSingleInterpController::TargetIsRequiredType() const
{
    return InterpTargetIsCorrectType(m_pTarget);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE1A0 XB1.2.1 ? PC1.2 0x00968F00 PC1.1 0x00727470 PC1.0 0x007276C0 XB1.0 ?.
UInt16 NiSingleInterpController::GetInterpolatorIndex(const char* pcID) const
{
    return 0;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE200 XB1.2.1 ? PC1.2 0x00968F50 PC1.1 0x007274D0 PC1.0 0x00727720 XB1.0 ?.
NiInterpolator* NiSingleInterpController::GetInterpolator(
    unsigned short usIndex) const
{
    assert(usIndex == 0);
    return m_spInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE190 XB1.2.1 ? PC1.2 F0x009759B0 PC1.1 F0x00727460 PC1.0 F0x00787F50 XB1.0 ?.
UInt16 NiSingleInterpController::GetInterpolatorCount() const
{
    return 1;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
const char* NiSingleInterpController::GetInterpolatorID(UInt16 usIndex)
{
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE260 XB1.2.1 0x82671258 PC1.2 0x00968FB0 PC1.1 0x00727530 PC1.0 0x00727780 XB1.0 ?.
void NiSingleInterpController::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_spInterpolator)
    {
        m_spInterpolator->GuaranteeTimeRange(fStartTime, 
            fEndTime);
    }
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006CE290 XB1.2.1 0x82671278 PC1.2 0x00968FE0 PC1.1 0x00727550 PC1.0 0x007277A0 XB1.0 ?.
void NiSingleInterpController::ResetTimeExtrema()
{
    if (GetManagerControlled())
    {
        // Do nothing if this controller is being controlled by a manager.
        return;
    }

    NiInterpController::ResetTimeExtrema();
    if (m_spInterpolator)
    {
        m_spInterpolator->GetActiveTimeRange(m_fLoKeyTime, m_fHiKeyTime);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE2F0 XB1.2.1 0x82671328 PC1.2 0x00969040 PC1.1 0x007275E0 PC1.0 0x00727830 XB1.0 ?.
void NiSingleInterpController::ProcessClone(NiCloningProcess& kCloning)
{
    NiInterpController::ProcessClone(kCloning);

    if (m_spInterpolator)
    {
        m_spInterpolator->ProcessClone(kCloning);
    }
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006CE3F0 XB1.2.1 0x82671548 PC1.2 0x00969140 PC1.1 0x00727720 PC1.0 0x00727970 XB1.0 ?.
void NiSingleInterpController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiSingleInterpController::ms_RTTI
        .GetName()));

    if (m_spInterpolator)
    {
        m_spInterpolator->GetViewerStrings(pkStrings);
    }
}

// INIT PC1.2.1 0x00A02B80 XB1.2.1 ? PC1.2 0x00A0F480 PC1.1 0x009DC930 PC1.0 0x009CB2E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CCB0 XB1.2.1 0x82A864CC PC1.2 0x00BA78B8 PC1.1 0x00B626FC PC1.0 0x00B48A94 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiSingleInterpController, NiInterpController);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE1D0 XB1.2.1 0x826711F8 PC1.2 0x00968F20 PC1.1 0x007274A0 PC1.0 0x007276F0 XB1.0 ?.
NiSingleInterpController::NiSingleInterpController()
{
}

// Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006CE2C0 XB1.2.1 0x826712E0 PC1.2 0x00969010 PC1.1 0x00727580 PC1.0 0x007277D0 XB1.0 ?.
void NiSingleInterpController::CopyMembers(NiSingleInterpController* pkDest, NiCloningProcess& kCloning)
{
    NiInterpController::CopyMembers(pkDest, kCloning);

    if (m_spInterpolator)
    {
        pkDest->m_spInterpolator = (NiInterpolator*) m_spInterpolator
            ->CreateSharedClone(kCloning);
    }
}

// FUNCTION PC1.2.1 0x006C3A40 XB1.2.1 0x8264D728 PC1.2 F0x006A7010 PC1.1 0x006FF3F0 PC1.0 0x006FF600 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE320 XB1.2.1 0x82671380 PC1.2 0x00969070 PC1.1 0x00727600 PC1.0 0x00727850 XB1.0 ?.
void NiSingleInterpController::LoadBinary(NiStream& kStream)
{
    NiInterpController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }

    m_spInterpolator = (NiInterpolator*) kStream.ResolveLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE350 XB1.2.1 0x826713E0 PC1.2 0x009690A0 PC1.1 0x00727660 PC1.0 0x007278B0 XB1.0 ?.
bool NiSingleInterpController::RegisterStreamables(NiStream& kStream)
{
    if (!NiInterpController::RegisterStreamables(kStream))
    {
        return false;
    }

    if (m_spInterpolator)
    {
        m_spInterpolator->RegisterStreamables(kStream);
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE380 XB1.2.1 0x82671450 PC1.2 0x009690D0 PC1.1 0x00727690 PC1.0 0x007278E0 XB1.0 ?.
void NiSingleInterpController::SaveBinary(NiStream& kStream)
{
    NiInterpController::SaveBinary(kStream);

    kStream.SaveLinkID(m_spInterpolator);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE3A0 XB1.2.1 0x826714A0 PC1.2 0x009690F0 PC1.1 0x007276B0 PC1.0 0x00727900 XB1.0 ?.
bool NiSingleInterpController::IsEqual(NiObject* pkObject)
{
    if (!NiInterpController::IsEqual(pkObject))
    {
        return false;
    }

    NiSingleInterpController* pkDest = (NiSingleInterpController*) pkObject;

    if ((m_spInterpolator && !pkDest->m_spInterpolator) ||
        (!m_spInterpolator && pkDest->m_spInterpolator) ||
        (m_spInterpolator &&
            !m_spInterpolator->IsEqual(pkDest->m_spInterpolator)))
    {
        return false;
    }

    return true;
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 2.6.0.0. Body src: Gamebryo 2.6.0.0 (verbatim).
// FUNCTION PC1.2.1 0x006CE1C0 XB1.2.1 ? PC1.2 F0x0096AB90 PC1.1 0x00727490 PC1.0 0x007276E0 XB1.0 ?.
void NiSingleInterpController::LinkObject(NiStream& kStream)
{
    NiInterpController::LinkObject(kStream);
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiExtraDataController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiExtraData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <string.h>

// INIT PC1.2.1 0x00A09460 XB1.2.1 ? PC1.2 0x00A15D60 PC1.1 0x009EA360 PC1.0 0x009D8D10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EF5C XB1.2.1 0x82A87040 PC1.2 0x00BA9B5C PC1.1 0x00B67004 PC1.0 0x00B4D37C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiExtraDataController, NiSingleInterpController);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECD20 XB1.2.1 0x82695CD0 PC1.2 0x00987580 PC1.1 0x007DE350 PC1.0 0x007DE300 XB1.0 ?.
NiExtraDataController::NiExtraDataController() : m_pcExtraDataName(NULL)
{
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECD50 XB1.2.1 0x82695D18 PC1.2 0x009875B0 PC1.1 0x007DE380 PC1.0 0x007DE330 XB1.0 ?.
NiExtraDataController::~NiExtraDataController()
{
    delete[] m_pcExtraDataName;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECDE0 XB1.2.1 0x82695DB0 PC1.2 0x00987640 PC1.1 0x007DE400 PC1.0 0x007DE3B0 XB1.0 ?.
void NiExtraDataController::SetTarget(NiObjectNET* pkTarget)
{
    // Clear the extra data pointer.
    m_spExtraData = NULL;

    // Call the base class SetTarget.
    NiSingleInterpController::SetTarget(pkTarget);

    // If the target was set to something other than NULL, retreive the extra
    // data pointer using the name.
    if (m_pTarget)
    {
        GetExtraDataPointerFromName();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiObjectNET::IsKindOf; +&; +::ms_RTTI).
// FUNCTION PC1.2.1 0x006ECE30 XB1.2.1 0x82695E08 PC1.2 0x00987690 PC1.1 0x007DE450 PC1.0 0x007DE400 XB1.0 ?.
bool NiExtraDataController::InterpTargetIsCorrectType(NiObjectNET* pkTarget) const
{
    if (!NiObjectNET::IsKindOf(&NiObjectNET::ms_RTTI, pkTarget) || !m_pcExtraDataName)
    {
        return false;
    }

    if (pkTarget)
    {
        for (unsigned int ui = 0 ; ui < pkTarget->GetExtraDataSize(); ui++)
        {
            NiExtraData* pkExtraData = pkTarget->GetExtraDataAt(ui);
            const char* pcExtraDataName = pkExtraData->GetName();

            if (pcExtraDataName &&
                strcmp(m_pcExtraDataName, pcExtraDataName) == 0)
            {
                return true;
            }
        }
    }

    return false;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0075E410 XB1.2.1 0x82695AD0 PC1.2 0x009874A0 PC1.1 0x007DE260 PC1.0 0x007B4910 XB1.0 ?.
void NiExtraDataController::CopyMembers(NiExtraDataController* pkDest, NiCloningProcess& kCloning)
{
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
    pkDest->SetExtraDataName(m_pcExtraDataName);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006ECEE0 XB1.2.1 0x82695B40 PC1.2 0x00987740 PC1.1 0x007DE4F0 PC1.0 0x007DE4A0 XB1.0 ?.
void NiExtraDataController::ProcessClone(NiCloningProcess& kCloning)
{
    NiCloningProcess* cloning = &kCloning;
    NiSingleInterpController::ProcessClone(kCloning);
    NiObject* cloneObject;
    cloning->m_pkCloneMap->GetAt(this, cloneObject);
    if (m_pTarget)
    {
        if (static_cast<NiExtraDataController*>(cloneObject)->m_pTarget)
        {
            NiExtraDataController* pkClone =
                static_cast<NiExtraDataController*>(cloneObject);
            cloning->m_pkCloneMap->GetAt(m_spExtraData, cloneObject);
            pkClone->m_spExtraData = static_cast<NiExtraData*>(cloneObject);
        }
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECF30 XB1.2.1 0x82695EE0 PC1.2 0x00987790 PC1.1 0x007DE550 PC1.0 0x007DE500 XB1.0 ?.
void NiExtraDataController::PostLinkObject(NiStream& kStream)
{
    NiSingleInterpController::PostLinkObject(kStream);

    if (m_pTarget)
    {
        GetExtraDataPointerFromName();
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECC90 XB1.2.1 0x82695A58 PC1.2 0x009874F0 PC1.1 0x007DE2C0 PC1.0 0x007DE290 XB1.0 ?.
bool NiExtraDataController::RegisterStreamables(NiStream& kStream)
{
    if (!NiSingleInterpController::RegisterStreamables(kStream))
    {
        return false;
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECF50 XB1.2.1 0x82695BA8 PC1.2 0x009877B0 PC1.1 0x007DE570 PC1.0 0x007DE520 XB1.0 ?.
bool NiExtraDataController::IsEqual(NiObject* pkObject)
{
    if (!NiSingleInterpController::IsEqual(pkObject))
    {
        return false;
    }

    NiExtraDataController* pkControl = (NiExtraDataController*) pkObject;

    if ((m_spExtraData && !pkControl->m_spExtraData) ||
        (!m_spExtraData && pkControl->m_spExtraData) ||
        (m_spExtraData && pkControl->m_spExtraData && 
            !m_spExtraData->IsEqual(pkControl->m_spExtraData)))
    {
        return false;
    }

    if ((m_pcExtraDataName && !pkControl->m_pcExtraDataName) ||
        (!m_pcExtraDataName && pkControl->m_pcExtraDataName) ||
        (m_pcExtraDataName && pkControl->m_pcExtraDataName &&
            strcmp(m_pcExtraDataName, pkControl->m_pcExtraDataName) != 0))
    {
        return false;
    }

    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006ECC80 XB1.2.1 ? PC1.2 F0x0051C110 PC1.1 F0x007B4860 PC1.0 F0x004A7AF0 XB1.0 ?.
const char* NiExtraDataController::GetCtlrID()
{
    return m_pcExtraDataName;
}

// Name src: EXE. Args src: OR PDB. Body src: Gamebryo 2.3.0.1 (NIASSERT -> assert; m_kExtraDataName -> m_pcExtraDataName; m_kExtraDataName -> m_pcExtraDataName).
// FUNCTION PC1.2.1 0x006ED000 XB1.2.1 0x82695F30 PC1.2 0x00987880 PC1.1 0x007DE640 PC1.0 0x007DE5F0 XB1.0 ?.
void NiExtraDataController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiSingleInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiExtraDataController::ms_RTTI
        .GetName()));

    assert(m_pcExtraDataName);
    pkStrings->Add(NiGetViewerString("Extra Data Name", (const char*)
        m_pcExtraDataName));
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075E460 XB1.2.1 ? PC1.2 F0x009239F0 PC1.1 F0x007DE290 PC1.0 F0x007B4940 XB1.0 ?.
void NiExtraDataController::LoadBinary(NiStream& kStream)
{
    NiSingleInterpController::LoadBinary(kStream);

    kStream.LoadCString(m_pcExtraDataName);
}

// NiExtraDataController primary vtable slot 10.
// Name src: Gamebryo 2.0. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (-);assert(m_pcExtraDataName).
// FUNCTION PC1.2.1 0x006ECCB0 XB1.2.1 ? PC1.2 0x00987510 PC1.1 0x007DE2E0 PC1.0 F0x007B4970 XB1.0 ?.
void NiExtraDataController::SaveBinary(NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);

    kStream.SaveCString(m_pcExtraDataName);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075E480 XB1.2.1 ? PC1.2 F0x00987360 PC1.1 F0x007DE2B0 PC1.0 F0x007B4960 XB1.0 ?.
void NiExtraDataController::LinkObject(NiStream& kStream)
{
    NiSingleInterpController::LinkObject(kStream);
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatController.cpp).
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatData.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A09160 XB1.2.1 ? PC1.2 0x00A15A60 PC1.1 0x009EA060 PC1.0 0x009D8A10 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EEA8 XB1.2.1 0x82A87030 PC1.2 0x00BA9AA8 PC1.1 0x00B66F7C PC1.0 0x00B4D2F4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFloatController, NiTimeController);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC810 XB1.2.1 0x826954E0 PC1.2 0x00987020 PC1.1 0x007DDD80 PC1.0 0x007DDD50 XB1.0 ?.
NiFloatController::~NiFloatController()
{
    m_spFloatData = 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC8C0 XB1.2.1 ? PC1.2 0x009870D0 PC1.1 0x007DDE20 PC1.0 0x007DDDF0 XB1.0 ?.
NiFloatKey* NiFloatController::GetAnim(UInt32& uiNumKeys, NiAnimationKey::KeyType& eType, UInt8& ucSize) const
{
    if ( m_spFloatData )
        return m_spFloatData->GetAnim(uiNumKeys,eType,ucSize);

    uiNumKeys = 0;
    eType = NiAnimationKey::NOINTERP;
    ucSize = 0;
    return 0;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC910 XB1.2.1 0x826957A8 PC1.2 0x00987120 PC1.1 0x007DDE70 PC1.0 0x007DDE40 XB1.0 ?.
void NiFloatController::CopyMembers(NiFloatController* pDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pDest, kCloning);

    if (m_spFloatData)
    {
        // NOTE.  By calling CreateClone() rather than passing m_spModelData
        // directly, this allows any change in what "clone" means to be
        // encapsulated by the CreateClone() call and does not require
        // changing the code here.
        pDest->SetFloatData((NiFloatData*) m_spFloatData->CreateClone(
            kCloning));
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC950 XB1.2.1 0x826955D0 PC1.2 0x00987160 PC1.1 0x007DDED0 PC1.0 0x007DDEA0 XB1.0 ?.
void NiFloatController::ProcessClone(NiCloningProcess& kCloning)
{
    NiTimeController::ProcessClone(kCloning);

    if (m_spFloatData)
    {
        m_spFloatData->ProcessClone(kCloning);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC7A0 XB1.2.1 0x826954A8 PC1.2 0x00986FB0 PC1.1 0x007DDD60 PC1.0 0x007DDD30 XB1.0 ?.
void NiFloatController::LoadBinary(NiStream& stream)
{
    NiTimeController::LoadBinary(stream);
    stream.ReadLinkID();
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC980 XB1.2.1 0x82695628 PC1.2 0x00987190 PC1.1 0x007DDEF0 PC1.0 0x007DDEC0 XB1.0 ?.
void NiFloatController::LinkObject(NiStream& stream)
{
    NiTimeController::LinkObject(stream);

    m_spFloatData = (NiFloatData*) stream.GetObjectFromLinkID();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC9E0 XB1.2.1 0x82695678 PC1.2 0x009871F0 PC1.1 0x007DDF50 PC1.0 0x007DDF20 XB1.0 ?.
bool NiFloatController::RegisterStreamables(NiStream& stream)
{
    if (!NiTimeController::RegisterStreamables(stream))
        return false;
    m_spFloatData->RegisterStreamables(stream);
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECA10 XB1.2.1 0x826956E0 PC1.2 0x00987220 PC1.1 0x007DDF80 PC1.0 0x007DDF50 XB1.0 ?.
void NiFloatController::SaveBinary(NiStream& stream)
{
    NiTimeController::SaveBinary(stream);
    stream.SaveLinkID(m_spFloatData);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECA30 XB1.2.1 0x82695730 PC1.2 0x00987240 PC1.1 0x007DDFA0 PC1.0 0x007DDF70 XB1.0 ?.
bool NiFloatController::IsEqual(NiObject* pObject)
{
    if ( !NiTimeController::IsEqual(pObject) )
        return false;

    NiFloatController* pControl = (NiFloatController*) pObject;

    if ( !m_spFloatData->IsEqual(pControl->m_spFloatData) )
        return false;

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006ECA60 XB1.2.1 0x826957F8 PC1.2 0x00987270 PC1.1 0x007DDFD0 PC1.0 0x007DDFA0 XB1.0 ?.
void NiFloatController::GetViewerStrings(NiViewerStringsArray* pStrings)
{
    NiTimeController::GetViewerStrings(pStrings);

    pStrings->Add(NiGetViewerString(NiFloatController::ms_RTTI.GetName()));
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x006D9180 XB1.2.1 0x82680B60 PC1.2 0x00975760 PC1.1 0x00779440 PC1.0 0x007819A0 XB1.0 ?.

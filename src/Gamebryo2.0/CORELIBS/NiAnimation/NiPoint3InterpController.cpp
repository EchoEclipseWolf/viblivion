// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3InterpController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3InterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A092E0 XB1.2.1 ? PC1.2 0x00A15BE0 PC1.1 0x009EA1E0 PC1.0 0x009D8B90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EEFC XB1.2.1 0x82A87038 PC1.2 0x00BA9AFC PC1.1 0x00B66FA4 PC1.0 0x00B4D31C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPoint3InterpController, NiSingleInterpController);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECC00 XB1.2.1 0x82695900 PC1.2 F0x008F40A0 PC1.1 0x007DE1E0 PC1.0 0x007DE1A0 XB1.0 ?.
NiPoint3InterpController::NiPoint3InterpController()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006ECB60 XB1.2.1 ? PC1.2 F0x00986DC0 PC1.1 F0x007DE130 PC1.0 F0x007BBBE0 XB1.0 ?.
void NiPoint3InterpController::CopyMembers(NiPoint3InterpController* pkDest, NiCloningProcess& kCloning)
{
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075E480 XB1.2.1 ? PC1.2 F0x00987360 PC1.1 F0x007DE2B0 PC1.0 F0x007B4960 XB1.0 ?.
void NiPoint3InterpController::LinkObject(NiStream& kStream)
{
    NiSingleInterpController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}

namespace
{
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3Interpolator* DynamicCastPoint3(
    NiInterpolator* object)
{
    if (!object)
        return 0;
    bool isKind = object->IsKindOf(&NiPoint3Interpolator::ms_RTTI);
    return isKind ? static_cast<NiPoint3Interpolator*>(object) : 0;
}
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECAB0 XB1.2.1 0x82695890 PC1.2 0x009872C0 PC1.1 0x007DE020 PC1.0 0x007DDFF0 XB1.0 ?.
NiInterpolator* NiPoint3InterpController::CreatePoseInterpolator(UInt16 usIndex)
{
    assert(usIndex == 0);
    NiPoint3 kValue;
    GetTargetPoint3Value(kValue);
    return new NiPoint3Interpolator(kValue);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006ECB80 XB1.2.1 0x82695950 PC1.2 0x00987380 PC1.1 0x007DE160 PC1.0 0x007DE120 XB1.0 ?.
void NiPoint3InterpController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, UInt16 usIndex)
{
    NiPoint3Interpolator* pkPoint3Interp;
    if (!pkInterp)
        pkPoint3Interp = 0;
    else
    {
        bool bKind = pkInterp->IsKindOf(&NiPoint3Interpolator::ms_RTTI);
        pkPoint3Interp = bKind ? static_cast<NiPoint3Interpolator*>(pkInterp) : 0;
    }

    assert(usIndex == 0);
    assert(pkPoint3Interp);
    NiPoint3 kValue;
    GetTargetPoint3Value(kValue);
    pkPoint3Interp->SetPoseValue(kValue);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006ECC30 XB1.2.1 0x826959D8 PC1.2 0x00987450 PC1.1 0x007DE210 PC1.0 0x007DE1D0 XB1.0 ?.
void NiPoint3InterpController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiSingleInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPoint3InterpController::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006ECB70 XB1.2.1 ? PC1.2 F0x00986DD0 PC1.1 F0x007DE140 PC1.0 F0x007DE100 XB1.0 ?.
void NiPoint3InterpController::LoadBinary(NiStream& kStream)
{
    NiSingleInterpController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC5C0 XB1.2.1 ? PC1.2 F0x0096CF10 PC1.1 F0x007BBC90 PC1.0 F0x007DE110 XB1.0 ?.
bool NiPoint3InterpController::IsEqual(NiObject* pkObject)
{
    return NiSingleInterpController::IsEqual(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C3680 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x007BBC80 PC1.0 F0x006FF210 XB1.0 ?.
bool NiPoint3InterpController::RegisterStreamables(NiStream& kStream)
{
    return NiSingleInterpController::RegisterStreamables(kStream);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC5B0 XB1.2.1 ? PC1.2 F0x0097CC60 PC1.1 F0x007DE150 PC1.0 F0x006FF220 XB1.0 ?.
void NiPoint3InterpController::SaveBinary(NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006ECB50 XB1.2.1 ? PC1.2 F0x0097EC20 PC1.1 F0x007DE120 PC1.0 F0x007DE0F0 XB1.0 ?.
bool NiPoint3InterpController::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, UInt16 usIndex) const
{
    return pkInterpolator->IsPoint3ValueSupported();
}

// FUNCTION PC1.2.1 F0x006C3A40 XB1.2.1 ? PC1.2 F0x006A7010 PC1.1 F0x006FF3F0 PC1.0 F0x006FF600 XB1.0 ?.
NiPoint3InterpController::~NiPoint3InterpController()
{
}

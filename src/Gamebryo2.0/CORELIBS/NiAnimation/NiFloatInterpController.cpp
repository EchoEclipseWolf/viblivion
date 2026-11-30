// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A08B80 XB1.2.1 ? PC1.2 0x00A15480 PC1.1 0x009E9330 PC1.0 0x009D7CE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3ED14 XB1.2.1 0x82A87018 PC1.2 0x00BA9914 PC1.1 0x00B66D44 PC1.0 0x00B4D0BC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiFloatInterpController, NiSingleInterpController);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC1B0 XB1.2.1 ? PC1.2 F0x00987430 PC1.1 F0x00706050 PC1.0 F0x00703B70 XB1.0 ?.
// FUNCTION PC1.2.1 0x006EC180 XB1.2.1 0x82694CC8 PC1.2 0x009869E0 PC1.1 0x007BBD00 PC1.0 0x007BBC50 XB1.0 ?.
NiFloatInterpController::NiFloatInterpController()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D0680 XB1.2.1 ? PC1.2 0x0097F1C0 PC1.1 0x0072E470 PC1.0 0x00782C80 XB1.0 ?.
bool NiFloatInterpController::InterpolatorIsCorrectType(
    NiInterpolator* pkInterpolator, unsigned short usIndex) const
{
    assert(usIndex == 0);
    return pkInterpolator->IsFloatValueSupported();
}

namespace
{
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatInterpolator* DynamicCastFloat(NiInterpolator* object)
{
    NiFloatInterpolator* result = static_cast<NiFloatInterpolator*>(object);
    if (object)
    {
        bool isKind = object->IsKindOf(&NiFloatInterpolator::ms_RTTI);
        result = isKind ? static_cast<NiFloatInterpolator*>(object) : 0;
    }
    return result;
}
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC080 XB1.2.1 0x82694C60 PC1.2 0x009868D0 PC1.1 0x007BBBA0 PC1.0 0x007BBB00 XB1.0 ?.
NiInterpolator* NiFloatInterpController::CreatePoseInterpolator(UInt16 usIndex)
{
    assert(usIndex == 0);
    float fValue;
    GetTargetFloatValue(fValue);
    return new NiFloatInterpolator(fValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006EC110 XB1.2.1 0x82694D18 PC1.2 0x00986970 PC1.1 0x007BBCA0 PC1.0 0x007BBBF0 XB1.0 ?.
void NiFloatInterpController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, UInt16 usIndex)
{
    NiFloatInterpolator* pkFloatInterp = DynamicCastFloat(pkInterp);
    float fValue;
    GetTargetFloatValue(fValue);
    pkFloatInterp->SetPoseValue(fValue);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006ECB60 XB1.2.1 ? PC1.2 F0x00986DC0 PC1.1 F0x007DE130 PC1.0 0x007BBBE0 XB1.0 ?.
void NiFloatInterpController::CopyMembers(NiFloatInterpController* pkDest, NiCloningProcess& kCloning)
{
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006ECB70 XB1.2.1 ? PC1.2 F0x00986DD0 PC1.1 F0x007DE140 PC1.0 F0x007DE100 XB1.0 ?.
void NiFloatInterpController::LoadBinary(NiStream& kStream)
{
    NiSingleInterpController::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075E480 XB1.2.1 ? PC1.2 F0x00987360 PC1.1 F0x007DE2B0 PC1.0 F0x007B4960 XB1.0 ?.
void NiFloatInterpController::LinkObject(NiStream& kStream)
{
    NiSingleInterpController::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC5C0 XB1.2.1 ? PC1.2 F0x0096CF10 PC1.1 F0x007BBC90 PC1.0 F0x007DE110 XB1.0 ?.
bool NiFloatInterpController::IsEqual(NiObject* pkObject)
{
    return NiSingleInterpController::IsEqual(pkObject);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006EC1D0 XB1.2.1 0x82694D98 PC1.2 0x00986A10 PC1.1 0x007BBD30 PC1.0 0x007BBC80 XB1.0 ?.
void NiFloatInterpController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiSingleInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(
        NiGetViewerString(NiFloatInterpController::ms_RTTI.GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E2F90 XB1.2.1 0x8268BE80 PC1.2 0x0097F140 PC1.1 0x00782EF0 PC1.0 0x007830E0 XB1.0 ?.
NiBlendInterpolator* NiFloatInterpController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
     assert(usIndex == 0);
     return new NiBlendFloatInterpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C3680 XB1.2.1 ? PC1.2 F0x00924B80 PC1.1 F0x007BBC80 PC1.0 F0x006FF210 XB1.0 ?.
bool NiFloatInterpController::RegisterStreamables(NiStream& kStream)
{
    return NiSingleInterpController::RegisterStreamables(kStream);
}

// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC5B0 XB1.2.1 ? PC1.2 F0x0097CC60 PC1.1 F0x007DE150 PC1.0 F0x006FF220 XB1.0 ?.
void NiFloatInterpController::SaveBinary(NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);
}

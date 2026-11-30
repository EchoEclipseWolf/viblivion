// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpController.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"

// INIT PC1.2.1 0x00A08E80 XB1.2.1 ? PC1.2 0x00A15780 PC1.1 0x009E9D80 PC1.0 0x009D8730 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EDD4 XB1.2.1 0x82A87028 PC1.2 0x00BA99D4 PC1.1 0x00B66E8C PC1.0 0x00B4D204 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBoolInterpController, NiSingleInterpController);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC630 XB1.2.1 0x826951F8 PC1.2 0x00986E40 PC1.1 0x007DDBE0 PC1.0 0x007DDBB0 XB1.0 ?.
NiBoolInterpController::NiBoolInterpController()
{
}

namespace
{
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBoolInterpolator* DynamicCastBool(NiInterpolator* object)
{
    NiBoolInterpolator* result = static_cast<NiBoolInterpolator*>(object);
    if (object)
    {
        bool isKind = object->IsKindOf(&NiBoolInterpolator::ms_RTTI);
        result = isKind ? static_cast<NiBoolInterpolator*>(object) : 0;
    }
    return result;
}
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC4B0 XB1.2.1 0x82695128 PC1.2 0x00986CC0 PC1.1 0x007DDA90 PC1.0 0x007DDA60 XB1.0 ?.
NiInterpolator* NiBoolInterpController::CreatePoseInterpolator(UInt16 usIndex)
{
    assert(usIndex == 0);
    bool bValue;
    GetTargetBoolValue(bValue);
    return new NiBoolInterpolator(bValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006EC5D0 XB1.2.1 0x82695248 PC1.2 0x00986DE0 PC1.1 0x007DDB80 PC1.0 0x007DDB50 XB1.0 ?.
void NiBoolInterpController::SynchronizePoseInterpolator(NiInterpolator* pkInterp, UInt16 usIndex)
{
    NiBoolInterpolator* pkBoolInterp = DynamicCastBool(pkInterp);
    bool bValue;
    GetTargetBoolValue(bValue);
    pkBoolInterp->SetPoseValue(bValue);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC530 XB1.2.1 0x82695188 PC1.2 0x00986D40 PC1.1 0x007DDB00 PC1.0 0x007DDAD0 XB1.0 ?.
NiBlendInterpolator* NiBoolInterpController::CreateBlendInterpolator(
    unsigned short usIndex, bool bManagerControlled, bool bAccumulateAnimations,
    float fWeightThreshold, unsigned char ucArraySize) const
{
    assert (usIndex == 0);
    return new NiBlendBoolInterpolator(bManagerControlled, fWeightThreshold,
        ucArraySize);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006EC660 XB1.2.1 0x826952C8 PC1.2 F0x00970DE0 PC1.1 0x007DDC10 PC1.0 0x007DDBE0 XB1.0 ?.
void NiBoolInterpController::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiSingleInterpController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBoolInterpController::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECB60 XB1.2.1 ? PC1.2 0x00986DC0 PC1.1 0x007DE130 PC1.0 F0x007BBBE0 XB1.0 ?.
void NiBoolInterpController::CopyMembers(NiBoolInterpController* pkDest, NiCloningProcess& kCloning)
{
    NiSingleInterpController::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006ECB70 XB1.2.1 0x826958F8 PC1.2 0x00986DD0 PC1.1 0x007DE140 PC1.0 0x007DE100 XB1.0 ?.
void NiBoolInterpController::LoadBinary(NiStream& kStream)
{
    NiSingleInterpController::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x0075E480 XB1.2.1 0x82695A50 PC1.2 0x00987360 PC1.1 0x007DE2B0 PC1.0 F0x007B4960 XB1.0 ?.
void NiBoolInterpController::LinkObject(NiStream& kStream)
{
    NiSingleInterpController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC5C0 XB1.2.1 0x82695888 PC1.2 F0x0096CF10 PC1.1 0x007BBC90 PC1.0 0x007DE110 XB1.0 ?.
bool NiBoolInterpController::IsEqual(NiObject* pkObject)
{
    return NiSingleInterpController::IsEqual(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006C3680 XB1.2.1 0x8266F258 PC1.2 0x00987370 PC1.1 0x007BBC80 PC1.0 F0x006FF210 XB1.0 ?.
bool NiBoolInterpController::RegisterStreamables(NiStream& kStream)
{
    return NiSingleInterpController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EC5B0 XB1.2.1 0x826951F0 PC1.2 F0x0097CC60 PC1.1 0x007DE150 PC1.0 F0x006FF220 XB1.0 ?.
void NiBoolInterpController::SaveBinary(NiStream& kStream)
{
    NiSingleInterpController::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0075F350 XB1.2.1 ? PC1.2 F0x00924900 PC1.1 0x007DDB70 PC1.0 0x007DDB40 XB1.0 ?.
bool NiBoolInterpController::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator, UInt16 usIndex) const
{
    return pkInterpolator->IsBoolValueSupported();
}

// FUNCTION PC1.2.1 F0x006C3A40 XB1.2.1 ? PC1.2 F0x006A7010 PC1.1 F0x006FF3F0 PC1.0 F0x006FF600 XB1.0 ?.
NiBoolInterpController::~NiBoolInterpController()
{
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 ? PC1.0 0x006FF220 XB1.0 ?.

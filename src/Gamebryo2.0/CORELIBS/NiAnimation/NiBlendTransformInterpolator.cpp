// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendTransformInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <limits.h>

// GLOBAL PC1.2.1 0x00B3CBD0 XB1.2.1 ? PC1.2 0x00BA77D8 PC1.1 0x00B62600 PC1.0 0x00B48998 XB1.0 ?. Name src: OR PDB
bool NiBlendTransformInterpolator::bsAlwaysBlend;

// INIT PC1.2.1 0x00A02880 XB1.2.1 ? PC1.2 0x00A0F180 PC1.1 0x009DC5F0 PC1.0 0x009CAFA0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CBF8 XB1.2.1 0x82A864B4 PC1.2 0x00BA7800 PC1.1 0x00B6263C PC1.0 0x00B489D4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBlendTransformInterpolator, NiBlendInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CBC60 XB1.2.1 0x8266FD78 PC1.2 0x009669B0 PC1.1 0x007239C0 PC1.0 0x00723C40 XB1.0 ?.
NiBlendTransformInterpolator::NiBlendTransformInterpolator(bool bManagerControlled, float fWeightThreshold, UInt8 ucArraySize) : NiBlendInterpolator(bManagerControlled,
    fWeightThreshold, ucArraySize)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CC400 XB1.2.1 0x8266FF28 PC1.2 0x00967150 PC1.1 0x00724150 PC1.0 0x007243B0 XB1.0 ?.
NiObject* NiBlendTransformInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBlendTransformInterpolator* pkClone = new NiBlendTransformInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendTransformInterpolator::CopyMembers(
    NiBlendTransformInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiBlendInterpolator::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CC480 XB1.2.1 ? PC1.2 0x009671D0 PC1.1 0x007241D0 PC1.0 0x00724430 XB1.0 ?.
void NiBlendTransformInterpolator::CreateCloneInPlace(NiBlendTransformInterpolator* pkClone, NiCloningProcess& kCloning)
{
    CopyMembers(pkClone, kCloning);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CBD40 XB1.2.1 0x8266FF90 PC1.2 0x00966A90 PC1.1 0x00723A80 PC1.0 0x00723D00 XB1.0 ?.
void NiBlendTransformInterpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 110))
    {
        NiQuatTransform kValue;
        kValue.LoadBinary(kStream);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: FNV PDB.
// FUNCTION PC1.2.1 0x006CBDF0 XB1.2.1 0x82670038 PC1.2 0x00966B40 PC1.1 0x00723B50 PC1.0 0x00723DB0 XB1.0 ?.
bool NiBlendTransformInterpolator::StoreSingleValue(
    float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    if (!GetSingleUpdateTime(fTime))
    {
        kValue.m_kTranslate.x = -NI_INFINITY;
        kValue.m_kRotate.m_fX = -NI_INFINITY;
        kValue.m_fScale = -NI_INFINITY;
        return false;
    }
    if (m_pkSingleInterpolator->Update(fTime, pkInterpTarget, kValue))
    {
        if (kValue.IsRotateValid())
        {
            NiQuaternion rot = kValue.GetRotate();
            rot.Normalize();
            kValue.SetRotate(rot);
        }
        return true;
    }
    kValue.m_kTranslate.x = -NI_INFINITY;
    kValue.m_kRotate.m_fX = -NI_INFINITY;
    kValue.m_fScale = -NI_INFINITY;
    return false;
}

// Set by the actor animation code while a single-interpolator blend must use
// the manager's time.

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CBEE0 XB1.2.1 0x82670168 PC1.2 0x00966C30 PC1.1 0x00723C30 PC1.0 0x00723E90 XB1.0 ?.
bool NiBlendTransformInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    float fTotalScaleWeight = 1.0f;
    float fTotalTransWeight = 1.0f;
    NiPoint3 kFinalTranslate = NiPoint3::ZERO;
    NiQuaternion kFinalRotate(0.0f, 0.0f, 0.0f, 0.0f);
    float fFinalScale = 0.0f;
    bool bTransChanged = false;
    bool bRotChanged = false;
    bool bScaleChanged = false;
    bool bFirstRotation = true;

    for (UInt8 uc = 0; uc < m_ucArraySize; ++uc)
    {
        InterpArrayItem& kItem = m_pkInterpArray[uc];
        if (!kItem.m_spInterpolator || !(kItem.m_fNormalizedWeight > 0.0f))
            continue;

        float fUpdateTime = fTime;
        bool bSuccess;
        if (NiBlendTransformInterpolator::bsAlwaysBlend && m_ucInterpCount == 1)
        {
            if (GetManagerControlled())
                fUpdateTime = m_fSingleTime;
            bSuccess = fUpdateTime != INVALID_TIME;
        }
        else
            bSuccess = GetUpdateTimeForItem(fUpdateTime, kItem);
        if (!bSuccess)
        {
            fTotalTransWeight -= kItem.m_fNormalizedWeight;
            fTotalScaleWeight -= kItem.m_fNormalizedWeight;
            continue;
        }
        {
            NiQuatTransform kTransform;
            if (!kItem.m_spInterpolator->Update(fUpdateTime, pkInterpTarget, kTransform))
            {
                fTotalTransWeight -= kItem.m_fNormalizedWeight;
                fTotalScaleWeight -= kItem.m_fNormalizedWeight;
                continue;
            }

            if (kTransform.IsTranslateValid())
            {
                kFinalTranslate += kTransform.GetTranslate() * kItem.m_fNormalizedWeight;
                bTransChanged = true;
            }
            else
            {
                fTotalTransWeight -= kItem.m_fNormalizedWeight;
            }

            if (kTransform.IsRotateValid())
            {
                NiQuaternion kRotValue = kTransform.GetRotate();
                if (!(bFirstRotation))
                {
                    float fCos = NiQuaternion::Dot(kRotValue, kFinalRotate);
                    if (fCos < 0.0f)
                        kRotValue = -kRotValue;
                }
                else
                {
                    bFirstRotation = false;
                }
                kRotValue = kRotValue * kItem.m_fNormalizedWeight;
                bRotChanged = true;
                kFinalRotate.m_fW = kFinalRotate.m_fW + kRotValue.m_fW;
                kFinalRotate.m_fX += kRotValue.m_fX;
                kFinalRotate.m_fY += kRotValue.m_fY;
                kFinalRotate.m_fZ += kRotValue.m_fZ;
            }
                // we don't need to remove the weight of invalid rotations
                // since we are re-normalizing at the end. It's just extra
                // work.

                // Add in the current interpolator's weighted

            if (kTransform.IsScaleValid())
            {
                bScaleChanged = true;
                fFinalScale += kTransform.GetScale() * kItem.m_fNormalizedWeight;
            }
            else
            {
                fTotalScaleWeight -= kItem.m_fNormalizedWeight;
            }
        }
    }

    // If any of the channels were animated, the final
    // transform needs to be updated
    kValue.MakeInvalid();
    if (bTransChanged || bRotChanged || bScaleChanged)
    {
        if (fTotalTransWeight == 0.0f)
            bTransChanged = false;
        if (fTotalScaleWeight < 0.0001)
            bScaleChanged = false;

        if (bTransChanged)
        {
            // weighted sum
            assert(fTotalTransWeight != 0.0f);
            kFinalTranslate /= fTotalTransWeight;
            kValue.SetTranslate(kFinalTranslate);
        }
        if (bRotChanged)
        {
            kFinalRotate.Normalize();
            kValue.SetRotate(kFinalRotate);
        }
        if (bScaleChanged)
        {
            fFinalScale /= fTotalScaleWeight;
            kValue.SetScale(fFinalScale);
        }
    }
    if (kValue.IsTransformInvalid())
        return false;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CC3A0 XB1.2.1 0x826706C0 PC1.2 0x009670F0 PC1.1 0x007240F0 PC1.0 0x00724350 XB1.0 ?.
bool NiBlendTransformInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    // Do not use the TimeHasChanged check here, because blend interpolators
    // should always update their interpolators.

    bool bReturnValue = false;
    if (m_ucInterpCount == 1)
    {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, kValue);
    }
    else if (m_ucInterpCount > 0)
    {
        ComputeNormalizedWeights();
        bReturnValue = BlendValues(fTime, pkInterpTarget, kValue);
    }
    
    m_fLastTime = fTime;
    return bReturnValue;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CBDC0 XB1.2.1 ? PC1.2 0x00966B10 PC1.1 0x00723B10 PC1.0 0x00723D80 XB1.0 ?.
void NiBlendTransformInterpolator::SaveBinary(NiStream& kStream)
{
    NiBlendInterpolator::SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CBDD0 XB1.2.1 0x8266FE68 PC1.2 0x00966B20 PC1.1 0x00723B20 PC1.0 0x00723D90 XB1.0 ?.
bool NiBlendTransformInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBlendInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006CC490 XB1.2.1 0x82670740 PC1.2 0x009671E0 PC1.1 0x007241E0 PC1.0 0x00724440 XB1.0 ?.
void NiBlendTransformInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBlendInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBlendTransformInterpolator::ms_RTTI
        .GetName()));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CBCD0 XB1.2.1 ? PC1.2 0x00966A20 PC1.1 0x00723A20 PC1.0 0x00723CA0 XB1.0 ?.
bool NiBlendTransformInterpolator::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const
{
    return pkInterpolator->IsTransformValueSupported();
}

// FUNCTION PC1.2.1 0x006D0110 XB1.2.1 0x82675EA0 PC1.2 0x0096AE50 PC1.1 0x007298E0 PC1.0 0x00729B50 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CBCB0 XB1.2.1 ? PC1.2 0x00966A00 PC1.1 0x00723A00 PC1.0 0x00723C80 XB1.0 ?.
NiBlendTransformInterpolator::NiBlendTransformInterpolator()
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CBCE0 XB1.2.1 0x8266FDF8 PC1.2 0x00966A30 PC1.1 0x00723A30 PC1.0 0x00723CB0 XB1.0 ?.
NiObject* NiBlendTransformInterpolator::CreateObject()
{
    return new NiBlendTransformInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBlendTransformInterpolator::LinkObject(NiStream& kStream)
{
    NiBlendInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 F0x009857C0 PC1.1 0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
bool NiBlendTransformInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBlendTransformInterpolator::IsTransformValueSupported() const
{
    return true;
}

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00723B40 PC1.0 ? XB1.0 ?.

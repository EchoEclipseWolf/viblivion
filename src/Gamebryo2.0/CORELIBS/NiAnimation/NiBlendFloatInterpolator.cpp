// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.cpp).
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendFloatInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <limits.h>

// INIT PC1.2.1 0x00A03600 XB1.2.1 ? PC1.2 0x00A0FF00 PC1.1 0x009DDE00 PC1.0 0x009CC7B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CF5C XB1.2.1 0x82A8650C PC1.2 0x00BA7B64 PC1.1 0x00B634F4 PC1.0 0x00B49874 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBlendFloatInterpolator, NiBlendInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2480 XB1.2.1 0x826774F0 PC1.2 0x0096D180 PC1.1 0x0075E870 PC1.0 0x0075E8C0 XB1.0 ?.
NiBlendFloatInterpolator::NiBlendFloatInterpolator(bool bManagerControlled, float fWeightThreshold, UInt8 ucArraySize) : 
    NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize),
    m_fFloatValue(INVALID_FLOAT)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D24D0 XB1.2.1 0x8265C130 PC1.2 0x0096D1D0 PC1.1 0x0075E8B0 PC1.0 0x0075E900 XB1.0 ?.
bool NiBlendFloatInterpolator::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const
{
    return pkInterpolator->IsFloatValueSupported();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2740 XB1.2.1 0x826778C8 PC1.2 0x0096D440 PC1.1 0x0075EB10 PC1.0 0x0075EBB0 XB1.0 ?.
bool NiBlendFloatInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, float& fValue)
{
    // Do not use the TimeHasChanged check here, because blend interpolators
    // should always update their interpolators.

    bool bReturnValue = false;
    if (m_ucInterpCount == 1)
    {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, fValue);
    }
    else if (m_ucInterpCount > 0)
    {
        ComputeNormalizedWeights();
       
        bReturnValue = BlendValues(fTime, pkInterpTarget, fValue);
    }
    
    m_fLastTime = fTime;
    return bReturnValue;

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D27A0 XB1.2.1 0x82677618 PC1.2 0x0096D4A0 PC1.1 0x0075EB70 PC1.0 0x0075EC10 XB1.0 ?.
NiObject* NiBlendFloatInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBlendFloatInterpolator* pkClone = new NiBlendFloatInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBlendFloatInterpolator::CopyMembers(NiBlendFloatInterpolator* dest,
    NiCloningProcess& cloning)
{
    NiBlendInterpolator::CopyMembers(dest, cloning);
    dest->m_fFloatValue = m_fFloatValue;
}

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D2580 XB1.2.1 0x82677688 PC1.2 0x0096D280 PC1.1 0x0075E950 PC1.0 0x0075E9F0 XB1.0 ?.
bool NiBlendFloatInterpolator::StoreSingleValue(
    float fTime, NiObjectNET* pkInterpTarget, float& fValue)
{
    if (!GetSingleUpdateTime(fTime))
        return false;
    if (m_pkSingleInterpolator &&
        m_pkSingleInterpolator->Update(fTime, pkInterpTarget, m_fFloatValue))
    {
        fValue = m_fFloatValue;
        return true;
    }
    m_fFloatValue = INVALID_FLOAT;
    fValue = INVALID_FLOAT;
    return false;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2600 XB1.2.1 0x82677738 PC1.2 0x0096D300 PC1.1 0x0075E9D0 PC1.0 0x0075EA70 XB1.0 ?.
bool NiBlendFloatInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, float& fValue)
{
    bool bModifiedValue = false;
    m_fFloatValue = 0.0f;
    float fTotalNormalizedWeight = 1.0f;
    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        NiInterpolator* pkInterpolator = m_pkInterpArray[uc].m_spInterpolator;
        if (pkInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > 0.0f)
        {
            float fValue;
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime, m_pkInterpArray[uc]))
            {
                fTotalNormalizedWeight -= m_pkInterpArray[uc]
                    .m_fNormalizedWeight;
                continue;
            }

            bool bSuccess = pkInterpolator->Update(fUpdateTime, pkInterpTarget, 
                fValue);

            if (bSuccess)
            {
                m_fFloatValue += fValue * m_pkInterpArray[uc]
                    .m_fNormalizedWeight;
                bModifiedValue = true;
            }
            else
            {
                fTotalNormalizedWeight -= m_pkInterpArray[uc]
                    .m_fNormalizedWeight;
            }
        }
    }

    // If we encountered any Update failures, we 
    // need to correct the final value for those
    // failures.
    m_fFloatValue /= fTotalNormalizedWeight;

    if (!bModifiedValue)
    {
        m_fFloatValue = fValue = INVALID_FLOAT;
        return false;
    }

    fValue = m_fFloatValue;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D24E0 XB1.2.1 0x82677538 PC1.2 0x0096D1E0 PC1.1 0x0075E8C0 PC1.0 0x0075E910 XB1.0 ?.
NiObject* NiBlendFloatInterpolator::CreateObject()
{
    return new NiBlendFloatInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2830 XB1.2.1 0x82677948 PC1.2 0x0096D530 PC1.1 0x0075EBF0 PC1.0 0x0075EC90 XB1.0 ?.
void NiBlendFloatInterpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_fFloatValue);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2870 XB1.2.1 0x826779A8 PC1.2 0x0096D570 PC1.1 0x0075EC30 PC1.0 0x0075ECD0 XB1.0 ?.
void NiBlendFloatInterpolator::SaveBinary(NiStream& kStream)
{
    NiBlendInterpolator::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_fFloatValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D2550 XB1.2.1 0x826775A8 PC1.2 0x0096D250 PC1.1 0x0075E920 PC1.0 0x0075E990 XB1.0 ?.
bool NiBlendFloatInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBlendInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBlendFloatInterpolator* pkDest = (NiBlendFloatInterpolator*) pkObject;

    if (m_fFloatValue != pkDest->m_fFloatValue)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006D28B0 XB1.2.1 0x82677A08 PC1.2 0x0096D5B0 PC1.1 0x0075EC70 PC1.0 0x0075ED10 XB1.0 ?.
void NiBlendFloatInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBlendInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBlendFloatInterpolator::ms_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("m_fFloatValue", m_fFloatValue));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBlendFloatInterpolator::LinkObject(NiStream& kStream)
{
    NiBlendInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 F0x009857C0 PC1.1 F0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
bool NiBlendFloatInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBlendFloatInterpolator::IsFloatValueSupported() const
{
    return true;
}

// FUNCTION PC1.2.1 F0x006CCF50 XB1.2.1 ? PC1.2 F0x00967CA0 PC1.1 F0x007262D0 PC1.0 0x0075E9E0 XB1.0 ?.
NiBlendFloatInterpolator::~NiBlendFloatInterpolator()
{
}

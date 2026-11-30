// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendPoint3Interpolator.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendPoint3Interpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <limits.h>

// INIT PC1.2.1 0x00A08220 XB1.2.1 ? PC1.2 0x00A14CA0 PC1.1 0x009E3EA0 PC1.0 0x009D2870 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E980 XB1.2.1 0x82A86DF8 PC1.2 0x00BA95E8 PC1.1 0x00B65510 PC1.0 0x00B4B898 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBlendPoint3Interpolator, NiBlendInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA850 XB1.2.1 0x82693458 PC1.2 0x009856C0 PC1.1 0x0078A570 PC1.0 0x0078A7F0 XB1.0 ?.
NiBlendPoint3Interpolator::NiBlendPoint3Interpolator(bool bManagerControlled, float fWeightThreshold, UInt8 ucArraySize) : 
    NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize),
    m_kPoint3Value(INVALID_POINT3), m_bValidValue(false)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA8B0 XB1.2.1 ? PC1.2 0x00985720 PC1.1 0x0078A5D0 PC1.0 0x0078A850 XB1.0 ?.
bool NiBlendPoint3Interpolator::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const
{
    return pkInterpolator->IsPoint3ValueSupported();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EABE0 XB1.2.1 0x82693950 PC1.2 0x00985A60 PC1.1 0x0078A8E0 PC1.0 0x0078AB60 XB1.0 ?.
bool NiBlendPoint3Interpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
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

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EAC40 XB1.2.1 0x826935D0 PC1.2 0x00985AC0 PC1.1 0x0078A940 PC1.0 0x0078ABC0 XB1.0 ?.
NiObject* NiBlendPoint3Interpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBlendPoint3Interpolator* pkClone = new NiBlendPoint3Interpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBlendPoint3Interpolator::CopyMembers(NiBlendPoint3Interpolator* dest,
    NiCloningProcess& cloning)
{
    NiBlendInterpolator::CopyMembers(dest, cloning);
    dest->m_kPoint3Value = m_kPoint3Value;
    dest->m_bValidValue = m_bValidValue;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA8C0 XB1.2.1 ? PC1.2 0x00985730 PC1.1 0x0078A5E0 PC1.0 0x0078A860 XB1.0 ?.
NiObject* NiBlendPoint3Interpolator::CreateObject()
{
    return new NiBlendPoint3Interpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (-{; -}).
// FUNCTION PC1.2.1 0x006EAD00 XB1.2.1 0x826939D0 PC1.2 0x00985B80 PC1.1 0x0078A9F0 PC1.0 0x0078AC70 XB1.0 ?.
void NiBlendPoint3Interpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);
    m_kPoint3Value.LoadBinary(kStream);
    if (m_kPoint3Value != INVALID_POINT3)
        m_bValidValue = true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA970 XB1.2.1 0x82693648 PC1.2 0x009857F0 PC1.1 0x0078A690 PC1.0 0x0078A910 XB1.0 ?.
bool NiBlendPoint3Interpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    if (!GetSingleUpdateTime(fTime))
        return false;

    assert(m_pkSingleInterpolator != NULL);
    if (m_pkSingleInterpolator->Update(fTime, pkInterpTarget, m_kPoint3Value))
    {
       kValue = m_kPoint3Value;
       return true;
    }
    else
    {
       kValue = m_kPoint3Value = INVALID_POINT3;
       return false;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EAA10 XB1.2.1 0x82693738 PC1.2 0x00985890 PC1.1 0x0078A730 PC1.0 0x0078A9B0 XB1.0 ?.
bool NiBlendPoint3Interpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, NiPoint3& kValue)
{
    m_bValidValue = false;
    m_kPoint3Value = NiPoint3::ZERO;
    float fTotalNormalizedWeight = 1.0f;

    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        NiInterpolator* pkInterpolator = m_pkInterpArray[uc].m_spInterpolator;
        if (pkInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > 0.0f)
        {
            NiPoint3 kValue;
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime, m_pkInterpArray[uc]))
            {
                fTotalNormalizedWeight -=  m_pkInterpArray[uc]
                    .m_fNormalizedWeight;
                continue;
            }

            bool bSuccess = pkInterpolator->Update(fUpdateTime, pkInterpTarget, 
                kValue);
            if (bSuccess)
            {
                m_kPoint3Value += kValue * m_pkInterpArray[uc]
                    .m_fNormalizedWeight;
                m_bValidValue = true;
            }
            else
            {
                fTotalNormalizedWeight -=  m_pkInterpArray[uc]
                    .m_fNormalizedWeight;
            }
        }
    }

    if (!m_bValidValue)
    {
        kValue = m_kPoint3Value = INVALID_POINT3;
        return false;
    }

    // If we encountered any Update failures, we 
    // need to correct the final value for those
    // failures.
    m_kPoint3Value /= fTotalNormalizedWeight;
    
    kValue = m_kPoint3Value;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA950 XB1.2.1 0x82693578 PC1.2 0x009857D0 PC1.1 0x0078A670 PC1.0 0x0078A8F0 XB1.0 ?.
void NiBlendPoint3Interpolator::SaveBinary(NiStream& kStream)
{
    NiBlendInterpolator::SaveBinary(kStream);

    m_kPoint3Value.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EAD60 XB1.2.1 0x82693A60 PC1.2 0x00985BE0 PC1.1 0x0078AA50 PC1.0 0x0078ACD0 XB1.0 ?.
bool NiBlendPoint3Interpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBlendInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBlendPoint3Interpolator* pkDest = (NiBlendPoint3Interpolator*) pkObject;

    if (m_kPoint3Value != pkDest->m_kPoint3Value)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006EAD90 XB1.2.1 0x82693AF8 PC1.2 0x00985C10 PC1.1 0x0078AA80 PC1.0 0x0078AD00 XB1.0 ?.
void NiBlendPoint3Interpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBlendInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBlendPoint3Interpolator::ms_RTTI
        .GetName()));

    pkStrings->Add(m_kPoint3Value.GetViewerString("m_kPoint3Value"));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBlendPoint3Interpolator::LinkObject(NiStream& kStream)
{
    NiBlendInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 0x009857C0 PC1.1 F0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
bool NiBlendPoint3Interpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBlendPoint3Interpolator::IsPoint3ValueSupported() const
{
    return true;
}

// FUNCTION PC1.2.1 F0x006CCF50 XB1.2.1 ? PC1.2 F0x00967CA0 PC1.1 F0x007262D0 PC1.0 F0x00726530 XB1.0 ?.
NiBlendPoint3Interpolator::~NiBlendPoint3Interpolator()
{
}

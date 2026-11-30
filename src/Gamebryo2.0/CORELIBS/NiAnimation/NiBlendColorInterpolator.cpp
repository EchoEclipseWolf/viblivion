// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendColorInterpolator.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendColorInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <limits.h>

// INIT PC1.2.1 0x00A083A0 XB1.2.1 ? PC1.2 0x00A14E20 PC1.1 0x009E4020 PC1.0 0x009D29F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3E9C4 XB1.2.1 0x82A86E00 PC1.2 0x00BA962C PC1.1 0x00B6554C PC1.0 0x00B4B8D4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBlendColorInterpolator, NiBlendInterpolator);

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EAE20 XB1.2.1 0x82693BA0 PC1.2 0x00985CA0 PC1.1 0x0078AB10 PC1.0 0x0078AD90 XB1.0 ?.
NiBlendColorInterpolator::NiBlendColorInterpolator(bool bManagerControlled, float fWeightThreshold, UInt8 ucArraySize) : 
    NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize),
    m_kColorValue(INVALID_COLORA), m_bValidValue(false)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EAE80 XB1.2.1 0x82693C90 PC1.2 0x00985D00 PC1.1 0x0078AB70 PC1.0 0x0078ADF0 XB1.0 ?.
bool NiBlendColorInterpolator::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const
{
    return pkInterpolator->IsColorAValueSupported();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB230 XB1.2.1 0x826941E0 PC1.2 0x009860B0 PC1.1 0x0078AED0 PC1.0 0x0078B150 XB1.0 ?.
bool NiBlendColorInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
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
// FUNCTION PC1.2.1 0x006EB290 XB1.2.1 0x82693D98 PC1.2 0x00986110 PC1.1 0x0078AF30 PC1.0 0x0078B1B0 XB1.0 ?.
NiObject* NiBlendColorInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBlendColorInterpolator* pkClone = new NiBlendColorInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBlendColorInterpolator::CopyMembers(NiBlendColorInterpolator* dest,
    NiCloningProcess& cloning)
{
    NiBlendInterpolator::CopyMembers(dest, cloning);
    dest->m_kColorValue = m_kColorValue;
    dest->m_bValidValue = m_bValidValue;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EAF50 XB1.2.1 0x82693E18 PC1.2 0x00985DD0 PC1.1 0x0078AC30 PC1.0 0x0078AEB0 XB1.0 ?.
bool NiBlendColorInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
{
    if (!GetSingleUpdateTime(fTime))
        return false;

    assert(m_pkSingleInterpolator != NULL);
    if (m_pkSingleInterpolator->Update(fTime, pkInterpTarget, m_kColorValue))
    {
       kValue = m_kColorValue;
       return true;
    }
    else
    {
       m_kColorValue = kValue = INVALID_COLORA;
       return false;
    }
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006EB000 XB1.2.1 0x82693F20 PC1.2 0x00985E80 PC1.1 0x0078ACE0 PC1.0 0x0078AF60 XB1.0 ?.
bool NiBlendColorInterpolator::BlendValues(
    float fTime, NiObjectNET* pkInterpTarget, NiColorA& kValue)
{
    float totalNormalizedWeights = 1.0f;
    m_bValidValue = false;
    m_kColorValue = NiColorA::BLACK;
    for (UInt8 i = 0; i < m_ucArraySize; ++i)
    {
        NiInterpolator* pkInterpolator = m_pkInterpArray[i].m_spInterpolator;
        if (pkInterpolator && m_pkInterpArray[i].m_fNormalizedWeight > 0.0f)
        {
            NiColorA itemValue;
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime, m_pkInterpArray[i]))
            {
                totalNormalizedWeights -=
                    m_pkInterpArray[i].m_fNormalizedWeight;
                continue;
            }
            if (pkInterpolator->Update(fUpdateTime, pkInterpTarget, itemValue))
            {
                const float weight = m_pkInterpArray[i].m_fNormalizedWeight;
                m_kColorValue += itemValue * weight;
                m_bValidValue = true;
            }
            else
                totalNormalizedWeights -=
                    m_pkInterpArray[i].m_fNormalizedWeight;
        }
    }
    if (!m_bValidValue)
    {
        m_kColorValue = INVALID_COLORA;
        kValue = m_kColorValue;
        return false;
    }
    m_kColorValue.r /= totalNormalizedWeights;
    m_kColorValue.g /= totalNormalizedWeights;
    m_kColorValue.b /= totalNormalizedWeights;
    m_kColorValue.a /= totalNormalizedWeights;
    kValue = m_kColorValue;
    return true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EAE90 XB1.2.1 0x82693CA8 PC1.2 0x00985D10 PC1.1 0x0078AB80 PC1.0 0x0078AE00 XB1.0 ?.
NiObject* NiBlendColorInterpolator::CreateObject()
{
    return new NiBlendColorInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB360 XB1.2.1 0x82694260 PC1.2 0x009861E0 PC1.1 0x0078AFF0 PC1.0 0x0078B270 XB1.0 ?.
void NiBlendColorInterpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);

    m_kColorValue.LoadBinary(kStream);
    if (m_kColorValue != INVALID_COLORA)
    {
        m_bValidValue = true;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EAF30 XB1.2.1 0x82693CF0 PC1.2 0x00985DB0 PC1.1 0x0078AC10 PC1.0 0x0078AE90 XB1.0 ?.
void NiBlendColorInterpolator::SaveBinary(NiStream& kStream)
{
    NiBlendInterpolator::SaveBinary(kStream);

    m_kColorValue.SaveBinary(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB3A0 XB1.2.1 0x82694300 PC1.2 0x00986220 PC1.1 0x0078B030 PC1.0 0x0078B2B0 XB1.0 ?.
bool NiBlendColorInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBlendInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBlendColorInterpolator* pkDest = (NiBlendColorInterpolator*) pkObject;

    if (m_kColorValue != pkDest->m_kColorValue)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006EB3D0 XB1.2.1 0x826943A8 PC1.2 0x00986250 PC1.1 0x0078B060 PC1.0 0x0078B2E0 XB1.0 ?.
void NiBlendColorInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBlendInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBlendColorInterpolator::ms_RTTI
        .GetName()));

    pkStrings->Add(m_kColorValue.GetViewerString("m_kColorValue"));
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBlendColorInterpolator::LinkObject(NiStream& kStream)
{
    NiBlendInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 F0x009857C0 PC1.1 F0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
bool NiBlendColorInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBlendInterpolator::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBlendColorInterpolator::IsColorAValueSupported() const
{
    return true;
}

// FUNCTION PC1.2.1 F0x006CCF50 XB1.2.1 ? PC1.2 F0x00967CA0 PC1.1 F0x007262D0 PC1.0 F0x00726530 XB1.0 ?.
NiBlendColorInterpolator::~NiBlendColorInterpolator()
{
}

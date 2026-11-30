// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendBoolInterpolator.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendBoolInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiKeyframeManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffect.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiOldScreenSpace.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <limits.h>

// INIT PC1.2.1 0x00A08520 XB1.2.1 ? PC1.2 0x00A10940 PC1.1 0x009E41A0 PC1.0 0x009D2B70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EA50 XB1.2.1 0x82A86524 PC1.2 0x00BA8504 PC1.1 0x00B655C4 PC1.0 0x00B4B94C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBlendBoolInterpolator, NiBlendInterpolator);

#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
// INIT PC1.2.1 0x00A086A0 XB1.2.1 ? PC1.2 0x00A14FA0 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A26890 XB1.2.1 ? PC1.2 0x00A278E0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3EB00 XB1.2.1 ? PC1.2 0x00BA9700 PC1.1 - PC1.0 - XB1.0 ?. Name src: inferred
NiCriticalSection g_kBlendBoolCriticalSection;
#endif

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB460 XB1.2.1 0x82678C18 PC1.2 0x0096F6D0 PC1.1 0x0078B0F0 PC1.0 0x0078B370 XB1.0 ?.
NiBlendBoolInterpolator::NiBlendBoolInterpolator(bool bManagerControlled, float fWeightThreshold, UInt8 ucArraySize) : 
    NiBlendInterpolator(bManagerControlled, fWeightThreshold, ucArraySize),
    m_bBoolValue(INVALID_BOOL)
{
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB4B0 XB1.2.1 0x8265BE08 PC1.2 0x0096F720 PC1.1 0x0078B130 PC1.0 0x0078B3B0 XB1.0 ?.
bool NiBlendBoolInterpolator::InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const
{
    return pkInterpolator->IsBoolValueSupported();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB750 XB1.2.1 0x82679020 PC1.2 0x0096F9B0 PC1.1 0x0078B3C0 PC1.0 0x0078B620 XB1.0 ?.
bool NiBlendBoolInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue)
{
    // Do not use the TimeHasChanged check here, because blend interpolators
    // should always update their interpolators.

    bool bReturnValue = false;
    if (m_ucInterpCount == 1)
    {
        bReturnValue = StoreSingleValue(fTime, pkInterpTarget, bValue);
    }
    else if (m_ucInterpCount > 0)
    {
        ComputeNormalizedWeights();
       
        bReturnValue = BlendValues(fTime, pkInterpTarget, bValue);
    }
    
    m_fLastTime = fTime;
    return bReturnValue;

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB7B0 XB1.2.1 0x82678D40 PC1.2 0x0096FA10 PC1.1 0x0078B420 PC1.0 0x0078B680 XB1.0 ?.
NiObject* NiBlendBoolInterpolator::CreateClone(NiCloningProcess& kCloning)
{
    NiBlendBoolInterpolator* pkClone = new NiBlendBoolInterpolator;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBlendBoolInterpolator::CopyMembers(NiBlendBoolInterpolator* dest,
    NiCloningProcess& cloning)
{
    NiBlendInterpolator::CopyMembers(dest, cloning);
    dest->m_bBoolValue = m_bBoolValue;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB570 XB1.2.1 0x82678DB0 PC1.2 0x0096F7D0 PC1.1 0x0078B1F0 PC1.0 0x0078B450 XB1.0 ?.
bool NiBlendBoolInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, bool& bValue)
{
    if (!GetSingleUpdateTime(fTime))
        return false;

    assert(m_pkSingleInterpolator != NULL);
    bool bSuccess = m_pkSingleInterpolator->Update(fTime, pkInterpTarget, 
        bValue);
    if (bSuccess)
    {
       m_bBoolValue = NiBool(bValue);
       return true;
    }
    else
    {
       bValue = false;
       m_bBoolValue = INVALID_BOOL;
       return false;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB5E0 XB1.2.1 0x82678E68 PC1.2 0x0096F840 PC1.1 0x0078B260 PC1.0 0x0078B4C0 XB1.0 ?.
bool NiBlendBoolInterpolator::BlendValues(float fTime, NiObjectNET* pkInterpTarget, bool& bValue)
{
    bool bModifiedValue = false;
    float fBlendValue = 0.0f;
    float fTotalNormalizedWeights = 1.0f;
    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        NiInterpolator* pkInterpolator = m_pkInterpArray[uc].m_spInterpolator;
        if (pkInterpolator && m_pkInterpArray[uc].m_fNormalizedWeight > 0.0f)
        {
            bool bValue;
            float fUpdateTime = fTime;
            if (!GetUpdateTimeForItem(fUpdateTime, m_pkInterpArray[uc]))
            {
                fTotalNormalizedWeights -= m_pkInterpArray[uc]
                    .m_fNormalizedWeight;
                continue;
            }

            bool bSuccess = pkInterpolator->Update(fUpdateTime, pkInterpTarget, 
                bValue);

            if (bSuccess)
            {
                float fValue = (float) bValue;
                fBlendValue += fValue * m_pkInterpArray[uc]
                    .m_fNormalizedWeight;
                bModifiedValue = true;
            }
            else
            {
                fTotalNormalizedWeights -= m_pkInterpArray[uc]
                    .m_fNormalizedWeight;
            }
        }
    }

    // If we encountered any Update failures, we 
    // need to correct the final value for those
    // failures.
    fBlendValue /= fTotalNormalizedWeights;

    if (!bModifiedValue)
    {
        bValue = false;
        m_bBoolValue = INVALID_BOOL;
        return false;
    }
    else if (fBlendValue < 0.5f)
    {
        m_bBoolValue = NiBool(false);
        bValue = false;
        return true;
    }
    else
    {
        m_bBoolValue = NiBool(true);
        bValue = true;
        return true;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB840 XB1.2.1 0x826790A0 PC1.2 0x0096FAA0 PC1.1 0x0078B4A0 PC1.0 0x0078B700 XB1.0 ?.
void NiBlendBoolInterpolator::LoadBinary(NiStream& kStream)
{
    NiBlendInterpolator::LoadBinary(kStream);

    NiStreamLoadBinary(kStream, m_bBoolValue);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB880 XB1.2.1 0x82679100 PC1.2 0x0096FAE0 PC1.1 0x0078B4E0 PC1.0 0x0078B740 XB1.0 ?.
void NiBlendBoolInterpolator::SaveBinary(NiStream& kStream)
{
    NiBlendInterpolator::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_bBoolValue);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB540 XB1.2.1 0x82678CD0 PC1.2 0x0096F7A0 PC1.1 0x0078B1A0 PC1.0 0x0078B420 XB1.0 ?.
bool NiBlendBoolInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiBlendInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBlendBoolInterpolator* pkDest = (NiBlendBoolInterpolator*) pkObject;

    if (m_bBoolValue != pkDest->m_bBoolValue)
    {
        return false;
    }

    return true;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x006EB8C0 XB1.2.1 0x82679160 PC1.2 0x0096FB20 PC1.1 0x0078B520 PC1.0 0x0078B780 XB1.0 ?.
void NiBlendBoolInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiBlendInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBlendBoolInterpolator::ms_RTTI
        .GetName()));

    pkStrings->Add(NiGetViewerString("m_bBoolValue", m_bBoolValue));
}

// FUNCTION PC1.2.1 0x006CBCA0 XB1.2.1 ? PC1.2 0x009669F0 PC1.1 0x007862D0 PC1.0 F0x00781010 XB1.0 ?.
// FUNCTION PC1.2.1 0x006EA320 XB1.2.1 0x82693D48 PC1.2 0x00968B00 PC1.1 0x00786740 PC1.0 0x00781280 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB4C0 XB1.2.1 0x82678C60 PC1.2 0x0096F730 PC1.1 0x0078B140 PC1.0 0x0078B3C0 XB1.0 ?.
NiObject* NiBlendBoolInterpolator::CreateObject()
{
    return new NiBlendBoolInterpolator;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EB530 XB1.2.1 ? PC1.2 F0x008E6390 PC1.1 F0x00786710 PC1.0 F0x0075E970 XB1.0 ?.
void NiBlendBoolInterpolator::LinkObject(NiStream& kStream)
{
    NiBlendInterpolator::LinkObject(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006CE700 XB1.2.1 ? PC1.2 F0x009857C0 PC1.1 F0x00723B00 PC1.0 F0x0075E980 XB1.0 ?.
bool NiBlendBoolInterpolator::RegisterStreamables(NiStream& kStream)
{
    return NiBlendInterpolator::RegisterStreamables(kStream);
}



// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool NiBlendBoolInterpolator::IsBoolValueSupported() const
{
    return true;
}

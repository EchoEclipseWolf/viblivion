// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiAnimationPCH.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include <limits.h>

// Globals the code reaches by their executable address.
// GLOBAL PC1.2.1 0x00B3CC30 XB1.2.1 ? PC1.2 0x00BA7838 PC1.1 0x00B62694 PC1.0 0x00B48A2C XB1.0 ?. Name src: OR PDB
NiControllerManager* pLastViewerStringsControllerManager[2];

// INIT PC1.2.1 0x00A02A00 XB1.2.1 ? PC1.2 0x00A0F300 PC1.1 0x009DC7B0 PC1.0 0x009CB160 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3CC5C XB1.2.1 0x82A864DC PC1.2 0x00BA7864 PC1.1 0x00B626D4 PC1.0 0x00B48A6C XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiBlendInterpolator, NiInterpolator);

#define PRIMARY_CONTROLLER_MANAGER (pLastViewerStringsControllerManager[0])
#define SECONDARY_CONTROLLER_MANAGER (pLastViewerStringsControllerManager[1])

// GLOBAL PC1.2.1 0x00B242A0 XB1.2.1 0x82A50068 PC1.2 0x00B3035C PC1.1 0x00AE61E0 PC1.0 0x00AD0BD0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
UInt8 NiBlendInterpolator::ms_ucArrayGrowBy = 2;

// GLOBAL PC1.2.1 0x00A79F00 XB1.2.1 0x8204D780 PC1.2 0x00AA24D0 PC1.1 0x00A4E670 PC1.0 0x00A3DAE0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const float NiBlendInterpolator::INVALID_TIME = -FLT_MAX;

// GLOBAL PC1.2.1 0x00A79EFC XB1.2.1 0x8204D77C PC1.2 0x00AA24CC PC1.1 0x00A4E66C PC1.0 0x00A3DADC XB1.0 ?. Name src: Gamebryo 1.2.2.6
const UInt8 NiBlendInterpolator::INVALID_INDEX = 0xFF;

// FUNCTION PC1.2.1 0x006CC4E0 XB1.2.1 0x826715C8 PC1.2 0x00967230 PC1.1 0x007258B0 PC1.0 0x00725B10 XB1.0 ?.
NiBlendInterpolator::NiBlendInterpolator()
    : m_uFlags(0), m_ucArraySize(0), m_ucInterpCount(0),
      m_ucSingleIdx(0xFF), m_cHighPriority(-128),
      m_cNextHighPriority(-128), m_pkInterpArray(0),
      m_pkSingleInterpolator(0), m_fWeightThreshold(0.0f),
      m_fSingleTime(INVALID_TIME), m_fHighSumOfWeights(-NI_INFINITY),
      m_fNextHighSumOfWeights(-NI_INFINITY),
      m_fHighEaseSpinner(-NI_INFINITY)
{
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x006CCE40 XB1.2.1 0x82672740 PC1.2 0x00967B90 PC1.1 0x007261E0 PC1.0 0x00726440 XB1.0 ?.
NiBlendInterpolator::NiBlendInterpolator(bool bManagerControlled,
    float fWeightThreshold, UInt8 ucArraySize)
    : m_uFlags(0), m_ucArraySize(ucArraySize), m_ucInterpCount(0),
    m_ucSingleIdx(INVALID_INDEX), m_cHighPriority(SCHAR_MIN),
    m_cNextHighPriority(SCHAR_MIN), m_pkInterpArray(NULL),
    m_pkSingleInterpolator(NULL), m_fWeightThreshold(fWeightThreshold),
    m_fSingleTime(INVALID_TIME), m_fHighSumOfWeights(-NI_INFINITY),
    m_fNextHighSumOfWeights(-NI_INFINITY), m_fHighEaseSpinner(-NI_INFINITY)
{
    SetManagerControlled(bManagerControlled);
    if (m_ucArraySize > 0)
        m_pkInterpArray = new InterpArrayItem[m_ucArraySize];
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CCF50 XB1.2.1 0x826720B8 PC1.2 0x00967CA0 PC1.1 0x007262D0 PC1.0 0x00726530 XB1.0 ?.
NiBlendInterpolator::~NiBlendInterpolator()
{
    delete[] m_pkInterpArray;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006CC5C0 XB1.2.1 0x82671708 PC1.2 0x00967310 PC1.1 0x00725980 PC1.0 0x00725BE0 XB1.0 ?.
UInt8 NiBlendInterpolator::AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority, float fEaseSpinner)
{
    UInt8 ucIndex;
    for (ucIndex = 0; ucIndex < m_ucArraySize; ++ucIndex)
    {
        if (m_pkInterpArray[ucIndex].m_spInterpolator == NULL)
            break;
    }
    if (ucIndex == m_ucArraySize && !ReallocateArrays())
        return 0xFF;

    InterpArrayItem& kNewItem = m_pkInterpArray[ucIndex];
    kNewItem.m_spInterpolator = pkInterpolator;
    kNewItem.m_fWeight = fWeight;
    kNewItem.m_cPriority = cPriority;
    kNewItem.m_fEaseSpinner = fEaseSpinner;

    if (cPriority > m_cNextHighPriority)
    {
        if (cPriority > m_cHighPriority)
        {
            m_cNextHighPriority = m_cHighPriority;
            m_cHighPriority = cPriority;
        }
        else if (cPriority != m_cHighPriority)
        {
            m_cNextHighPriority = cPriority;
        }
    }

    // Set single index.
    if (++m_ucInterpCount == 1)
    {
        m_ucSingleIdx = ucIndex;
        m_pkSingleInterpolator = pkInterpolator;
    }
    else
    {
        m_ucSingleIdx = INVALID_INDEX;
        m_pkSingleInterpolator = NULL;
        m_fSingleTime = INVALID_TIME;
    }

    m_fHighSumOfWeights = -NI_INFINITY;
    m_fNextHighSumOfWeights = -NI_INFINITY;
    m_fHighEaseSpinner = -NI_INFINITY;
    m_uFlags |= 4;
    return ucIndex;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006CC6E0 XB1.2.1 0x82672108 PC1.2 0x00967430 PC1.1 0x00725AA0 PC1.0 0x00725D00 XB1.0 ?.
NiPointer<NiInterpolator> NiBlendInterpolator::RemoveInterpInfo(UInt8 ucIndex)
{
    assert(ucIndex < m_ucArraySize);
    InterpArrayItem& kItem = m_pkInterpArray[ucIndex];

    // Remove interp info.
    NiPointer<NiInterpolator> spInterpolator = kItem.m_spInterpolator;
    char cPriority = kItem.m_cPriority;
    kItem.ClearValues();

    // Update high priorities and weight sums.
    if (cPriority == m_cHighPriority ||
        cPriority == m_cNextHighPriority)
    {
        // Determine highest priority.
        m_cHighPriority = m_cNextHighPriority = SCHAR_MIN;
        for (UInt8 uc = 0; uc < m_ucArraySize; ++uc)
        {
            InterpArrayItem& kTempItem = m_pkInterpArray[uc];
            if (kTempItem.m_spInterpolator != NULL)
            {
                if (kTempItem.m_cPriority > m_cNextHighPriority)
                {
                    if (kTempItem.m_cPriority > m_cHighPriority)
                    {
                        m_cNextHighPriority = m_cHighPriority;
                        m_cHighPriority = kTempItem.m_cPriority;
                    }
                    else if (kTempItem.m_cPriority < m_cHighPriority)
                    {
                        m_cNextHighPriority = kTempItem.m_cPriority;
                    }
                }
            }
        }
    }

    // Set single index.
    if (--m_ucInterpCount == 1)
    {
        if (m_ucArraySize == 2)
        {
            if (ucIndex == 0)
                m_ucSingleIdx = 1;
            else
                m_ucSingleIdx = 0;
        }
        else
        {
            for (UInt8 uc = 0; uc < m_ucArraySize; ++uc)
            {
                if (m_pkInterpArray[uc].m_spInterpolator != NULL)
                    m_ucSingleIdx = uc;
            }
        }
        m_pkSingleInterpolator =
            m_pkInterpArray[m_ucSingleIdx].m_spInterpolator;
        m_fSingleTime = m_pkInterpArray[m_ucSingleIdx].m_fUpdateTime;
    }
    else if (m_ucInterpCount == 0)
    {
        m_ucSingleIdx = INVALID_INDEX;
        m_pkSingleInterpolator = NULL;
        m_fSingleTime = INVALID_TIME;
    }

    ClearWeightSums();
    SetComputeNormalizedWeights(true);

    return spInterpolator;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006CC550 XB1.2.1 0x82671670 PC1.2 0x009672A0 PC1.1 0x00725920 PC1.0 0x00725B80 XB1.0 ?.
UInt8 NiBlendInterpolator::GetHighestWeightedIndex() const
{
    if (m_ucInterpCount == 1)
        return m_ucSingleIdx;
    float fHighestWeight = 0.0f;
    UInt8 ucHighIndex = 0xFF;
    for (UInt8 uc = 0; uc < m_ucArraySize; ++uc)
    {
        if (m_pkInterpArray[uc].m_fNormalizedWeight > fHighestWeight)
        {
            ucHighIndex = uc;
            fHighestWeight = m_pkInterpArray[uc].m_fNormalizedWeight;
        }
    }
    if (ucHighIndex != 0xFF)
        return ucHighIndex;
    return 0xFF;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CCFD0 XB1.2.1 0x82672910 PC1.2 0x00967D20 PC1.1 0x00726340 PC1.0 0x007265A0 XB1.0 ?.
bool NiBlendInterpolator::ReallocateArrays()
{
    if (ms_ucArrayGrowBy == 0)
    {
        return false;
    }

    // Allocate new array.
    unsigned char uiNewArraySize = m_ucArraySize + ms_ucArrayGrowBy;
    
    // There is a chance that the math could overflow. This assert should
    // catch the overflow condition.
    assert(uiNewArraySize > m_ucArraySize);
    
    InterpArrayItem* pkNewInterpArray = new InterpArrayItem[uiNewArraySize];

    // Copy existing data.
    unsigned char uc;
    for (uc = 0; uc < m_ucArraySize; uc++)
    {
        pkNewInterpArray[uc] = m_pkInterpArray[uc];
    }

    // Delete existing data.
    delete[] m_pkInterpArray;

    // Update variables.
    m_ucArraySize = uiNewArraySize;
    m_pkInterpArray = pkNewInterpArray;

    return true;
}

// Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x006CD0F0 XB1.2.1 0x82672370 PC1.2 0x00967E40 PC1.1 0x00726440 PC1.0 0x007266A0 XB1.0 ?.
void NiBlendInterpolator::ComputeNormalizedWeights()
{
    if (!GetComputeNormalizedWeights())
        return;
    SetComputeNormalizedWeights(false);
    if (m_ucInterpCount == 1)
    {
        m_pkInterpArray[m_ucSingleIdx].m_fNormalizedWeight = 1.0f;
        return;
    }
    else if (m_ucInterpCount == 2)
    {
        ComputeNormalizedWeightsFor2();
        return;
    }
    int ihighCount = 0;
    if (m_fHighSumOfWeights == -NI_INFINITY)
    {
        // Compute sum of weights for highest and next highest priorities,
        // along with highest ease spinner for the highest priority.
        m_fHighSumOfWeights = 0.0f;
        m_fNextHighSumOfWeights = 0.0f;
        m_fHighEaseSpinner = 0.0f;
        for (UInt8 uc = 0; uc < m_ucArraySize; ++uc)
        {
            InterpArrayItem& kItem = m_pkInterpArray[uc];
            if (kItem.m_spInterpolator != NULL)
            {
                float fRealWeight = kItem.m_fWeight * kItem.m_fEaseSpinner;
                if (kItem.m_cPriority == m_cHighPriority)
                {
                    m_fHighSumOfWeights += fRealWeight;
                    if (kItem.m_fEaseSpinner > m_fHighEaseSpinner)
                        m_fHighEaseSpinner = kItem.m_fEaseSpinner;
                    ++ihighCount;
                }
                else if (kItem.m_cPriority == m_cNextHighPriority)
                    m_fNextHighSumOfWeights += fRealWeight;
            }
        }
        if (ihighCount > 1 && m_fHighSumOfWeights != 0.0f)
            m_fNextHighSumOfWeights = 0.0f;
    }
    float fOneMinusHighEaseSpinner = 1.0f - m_fHighEaseSpinner;
    float fTotalSumOfWeights = m_fHighEaseSpinner * m_fHighSumOfWeights +
        m_fNextHighSumOfWeights * fOneMinusHighEaseSpinner;
    float fOneOverTotalSumOfWeights = fTotalSumOfWeights > 0.0f ? 1.0f / fTotalSumOfWeights : 0.0f;
    for (UInt8 uc = 0; uc < m_ucArraySize; ++uc)
    {
        InterpArrayItem& kItem = m_pkInterpArray[uc];
        if (kItem.m_spInterpolator != NULL)
        {
            if (kItem.m_cPriority == m_cHighPriority)
                kItem.m_fNormalizedWeight = m_fHighEaseSpinner * kItem.m_fWeight *
                    kItem.m_fEaseSpinner * fOneOverTotalSumOfWeights;
            else if (kItem.m_cPriority == m_cNextHighPriority &&
                m_fNextHighSumOfWeights != 0.0f)
                kItem.m_fNormalizedWeight = fOneMinusHighEaseSpinner * kItem.m_fWeight *
                    kItem.m_fEaseSpinner * fOneOverTotalSumOfWeights;
            else
                kItem.m_fNormalizedWeight = 0.0f;
        }
    }
    float fSumOfNormalizedWeights = 1.0f;
    if (m_fWeightThreshold > 0.0f)
    {
        fSumOfNormalizedWeights = 0.0f;
        for (UInt8 uc = 0; uc < m_ucArraySize; ++uc)
        {
            InterpArrayItem& kItem = m_pkInterpArray[uc];
            if (kItem.m_spInterpolator != NULL && kItem.m_fNormalizedWeight != 0.0f)
            {
                if (kItem.m_fNormalizedWeight < m_fWeightThreshold)
                    kItem.m_fNormalizedWeight = 0.0f;
                fSumOfNormalizedWeights += kItem.m_fNormalizedWeight;
            }
        }
    }

    // Renormalize weights if any were excluded earlier.
    if (fSumOfNormalizedWeights != 1.0f)
    {
        float fOneOverSumOfNormalizedWeights = fSumOfNormalizedWeights > 0.0f ? 1.0f / fSumOfNormalizedWeights : 0.0f;
        for (UInt8 uc = 0; uc < m_ucArraySize; ++uc)
        {
            InterpArrayItem& kItem = m_pkInterpArray[uc];
            if (kItem.m_fNormalizedWeight != 0.0f)
                kItem.m_fNormalizedWeight *= fOneOverSumOfNormalizedWeights;
        }
    }
    if (GetOnlyUseHighestWeight())
    {
        float fHighest = -1.0f;
        UInt8 ucHighIndex = 0xFF;
        for (UInt8 uc = 0; uc < m_ucArraySize; ++uc)
        {
            if (m_pkInterpArray[uc].m_fNormalizedWeight > fHighest)
            {
                ucHighIndex = uc;
                fHighest = m_pkInterpArray[uc].m_fNormalizedWeight;
            }
            m_pkInterpArray[uc].m_fNormalizedWeight = 0.0f;
        }
        m_pkInterpArray[ucHighIndex].m_fNormalizedWeight = 1.0f;
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x006CC900 XB1.2.1 ? PC1.2 0x00967650 PC1.1 0x00725CF0 PC1.0 0x00725F50 XB1.0 ?.
void NiBlendInterpolator::ComputeNormalizedWeightsFor2()
{
    InterpArrayItem* pkItem1 = 0;
    InterpArrayItem* pkItem2 = 0;
    for (UInt8 uc = 0; uc < m_ucArraySize; ++uc)
    {
        if (m_pkInterpArray[uc].m_spInterpolator)
        {
            if (!pkItem1)
                pkItem1 = &m_pkInterpArray[uc];
            else
            {
                pkItem2 = &m_pkInterpArray[uc];
                break;
            }
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    // 1.2 change: returns early when fewer than two interpolators are set.
    if (!pkItem1 || !pkItem2)
        return;
#endif
    float fRealWeight1 = pkItem1->m_fWeight * pkItem1->m_fEaseSpinner;
    float fRealWeight2 = pkItem2->m_fWeight * pkItem2->m_fEaseSpinner;
    if (fRealWeight1 == 0.0f && fRealWeight2 == 0.0f)
    {
        pkItem1->m_fNormalizedWeight = 0.0f;
        pkItem2->m_fNormalizedWeight = 0.0f;
        return;
    }

    // Compute normalized weights.
    if (pkItem1->m_cPriority > pkItem2->m_cPriority)
    {
        if (pkItem1->m_fEaseSpinner == 1.0f)
        {
            pkItem1->m_fNormalizedWeight = 1.0f;
            pkItem2->m_fNormalizedWeight = 0.0f;
            return;
        }

        float fOneMinusEaseSpinner = 1.0f - pkItem1->m_fEaseSpinner;
        float fOneOverSumOfWeights = 1.0f / (pkItem1->m_fEaseSpinner *
            fRealWeight1 + fOneMinusEaseSpinner * fRealWeight2);
        pkItem1->m_fNormalizedWeight = pkItem1->m_fEaseSpinner * fRealWeight1
            * fOneOverSumOfWeights;
        pkItem2->m_fNormalizedWeight = fOneMinusEaseSpinner * fRealWeight2 *
            fOneOverSumOfWeights;
    }
    else if (pkItem1->m_cPriority < pkItem2->m_cPriority)
    {
        if (pkItem2->m_fEaseSpinner == 1.0f)
        {
            pkItem1->m_fNormalizedWeight = 0.0f;
            pkItem2->m_fNormalizedWeight = 1.0f;
            return;
        }

        float fOneMinusEaseSpinner = 1.0f - pkItem2->m_fEaseSpinner;
        float fOneOverSumOfWeights = 1.0f / (pkItem2->m_fEaseSpinner *
            fRealWeight2 + fOneMinusEaseSpinner * fRealWeight1);
        pkItem1->m_fNormalizedWeight = fOneMinusEaseSpinner * fRealWeight1 *
            fOneOverSumOfWeights;
        pkItem2->m_fNormalizedWeight = pkItem2->m_fEaseSpinner * fRealWeight2
            * fOneOverSumOfWeights;
    }
    else
    {
        float fOneOverSumOfWeights = 1.0f / (fRealWeight1 + fRealWeight2);
        pkItem1->m_fNormalizedWeight = fRealWeight1 * fOneOverSumOfWeights;
        pkItem2->m_fNormalizedWeight = fRealWeight2 * fOneOverSumOfWeights;
    }

    // Only use the highest weight, if so desired.
    if (GetOnlyUseHighestWeight())
    {
        if (pkItem1->m_fNormalizedWeight >= pkItem2->m_fNormalizedWeight)
        {
            pkItem1->m_fNormalizedWeight = 1.0f;
            pkItem2->m_fNormalizedWeight = 0.0f;
        }
        else
        {
            pkItem1->m_fNormalizedWeight = 0.0f;
            pkItem2->m_fNormalizedWeight = 1.0f;
        }
        return;
    }

    // Exclude weights below threshold.
    if (m_fWeightThreshold > 0.0f)
    {
        bool bReduced1 = false;
        if (pkItem1->m_fNormalizedWeight < m_fWeightThreshold)
        {
            pkItem1->m_fNormalizedWeight = 0.0f;
            bReduced1 = true;
        }

        bool bReduced2 = false;
        if (pkItem2->m_fNormalizedWeight < m_fWeightThreshold)
        {
            pkItem2->m_fNormalizedWeight = 0.0f;
            // Preserve the retail routine's flag assignment.
            bReduced1 = true;
        }
        if (bReduced1 && !false)
            pkItem2->m_fNormalizedWeight = 1.0f;
        else if (false && !bReduced1)
            pkItem1->m_fNormalizedWeight = 1.0f;
            return;
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006EC2D0 XB1.2.1 ? PC1.2 F0x00986AF0 PC1.1 F0x007DEE90 PC1.0 F0x007E51D0 XB1.0 ?.
void NiBlendInterpolator::LinkObject(NiStream& kStream)
{
    NiInterpolator::LinkObject(kStream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CCB00 XB1.2.1 0x82671AA0 PC1.2 0x00967850 PC1.1 0x00725EC0 PC1.0 0x00726120 XB1.0 ?.
void NiBlendInterpolator::Collapse()
{
    if (m_ucInterpCount == 1)
    {
        // Use the cached interpolator pointer for a single interpolator.
        m_pkSingleInterpolator->Collapse();
        return;
    }

    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        InterpArrayItem& kItem = m_pkInterpArray[uc];
        if (kItem.m_spInterpolator != NULL)
        {
            kItem.m_spInterpolator->Collapse();
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CCB50 XB1.2.1 0x82671B50 PC1.2 0x009678A0 PC1.1 0x00725F10 PC1.0 0x00726170 XB1.0 ?.
void NiBlendInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_ucInterpCount == 1)
    {
        // Use the cached interpolator pointer for a single interpolator.
        m_pkSingleInterpolator->GuaranteeTimeRange(fStartTime, fEndTime);
        return;
    }

    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        InterpArrayItem& kItem = m_pkInterpArray[uc];
        if (kItem.m_spInterpolator != NULL)
        {
            kItem.m_spInterpolator->GuaranteeTimeRange(fStartTime, fEndTime);
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CD3D0 XB1.2.1 0x82672A78 PC1.2 0x00968120 PC1.1 0x007266F0 PC1.0 0x00726950 XB1.0 ?.
void NiBlendInterpolator::CopyMembers(NiBlendInterpolator* pkDest, NiCloningProcess& kCloning)
{
    NiInterpolator::CopyMembers(pkDest, kCloning);

    pkDest->m_uFlags = m_uFlags;
    pkDest->m_ucArraySize = m_ucArraySize;
    pkDest->m_pkInterpArray = new InterpArrayItem[m_ucArraySize];
    pkDest->m_fWeightThreshold = m_fWeightThreshold;

    if (!GetManagerControlled())
    {
        for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
        {
            InterpArrayItem& kItem = m_pkInterpArray[uc];
            InterpArrayItem& kDestItem = pkDest->m_pkInterpArray[uc];
            if (kItem.m_spInterpolator)
            {
                kDestItem.m_spInterpolator = (NiInterpolator*)
                    kItem.m_spInterpolator->CreateClone(kCloning);
            }
            kDestItem.m_fWeight = kItem.m_fWeight;
            kDestItem.m_fNormalizedWeight = kItem.m_fNormalizedWeight;
            kDestItem.m_cPriority = kItem.m_cPriority;
            kDestItem.m_fEaseSpinner = kItem.m_fEaseSpinner;
            kDestItem.m_fUpdateTime = kItem.m_fUpdateTime;
        }

        pkDest->m_ucInterpCount = m_ucInterpCount;
        pkDest->m_ucSingleIdx = m_ucSingleIdx;
        pkDest->m_fSingleTime = m_fSingleTime;

        pkDest->m_cHighPriority = m_cHighPriority;
        pkDest->m_cNextHighPriority = m_cNextHighPriority;
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CCBC0 XB1.2.1 0x82671C20 PC1.2 0x00967910 PC1.1 0x00725F70 PC1.0 0x007261D0 XB1.0 ?.
void NiBlendInterpolator::ProcessClone(NiCloningProcess& kCloning)
{
    NiInterpolator::ProcessClone(kCloning);

    NiObject* pkClone;
    bool bCloned = kCloning.m_pkCloneMap->GetAt(this, pkClone);
    assert(bCloned);
    NiBlendInterpolator* pkDest = (NiBlendInterpolator*) pkClone;

    for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
    {
        NiInterpolator* pkInterpolator = m_pkInterpArray[uc].m_spInterpolator;
        if (pkInterpolator)
        {
            pkInterpolator->ProcessClone(kCloning);
        }
    }

    if (m_pkSingleInterpolator)
    {
        NiInterpolator* pkClonedInterpolator;
        bCloned = kCloning.m_pkCloneMap->GetAt(m_pkSingleInterpolator,
            pkClone);
        if (bCloned)
        {
            pkClonedInterpolator = (NiInterpolator*) pkClone;
        }
        else
        {
            pkClonedInterpolator = m_pkSingleInterpolator;
        }
        pkDest->m_pkSingleInterpolator = pkClonedInterpolator;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006CC890 XB1.2.1 ? PC1.2 0x009675E0 PC1.1 0x00725C80 PC1.0 0x00725EE0 XB1.0 ?.
NiBlendInterpolator::InterpArrayItem&
NiBlendInterpolator::InterpArrayItem::operator=(const InterpArrayItem& other)
{
    m_spInterpolator = other.m_spInterpolator;
    m_fWeight = other.m_fWeight;
    m_fNormalizedWeight = other.m_fNormalizedWeight;
    m_cPriority = other.m_cPriority;
    m_fEaseSpinner = other.m_fEaseSpinner;
    m_fUpdateTime = other.m_fUpdateTime;
    return *this;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CD570 XB1.2.1 0x82672C20 PC1.2 0x009682C0 PC1.1 0x00726860 PC1.0 0x00726AC0 XB1.0 ?.
void NiBlendInterpolator::InterpArrayItem::LoadBinary(NiStream& kStream)
{
    m_spInterpolator = (NiInterpolator*) kStream.ResolveLinkID();
    NiStreamLoadBinary(kStream, m_fWeight);
    NiStreamLoadBinary(kStream, m_fNormalizedWeight);
    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 110))
    {
        int iPriority;
        NiStreamLoadBinary(kStream, iPriority);
        if (iPriority == INT_MIN)
            m_cPriority = SCHAR_MIN;
        else
            m_cPriority = (char) iPriority;
    
    }
    else
    {
        NiStreamLoadBinary(kStream, m_cPriority);
    }

    NiStreamLoadBinary(kStream, m_fEaseSpinner);
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CD680 XB1.2.1 0x82672D38 PC1.2 0x009683D0 PC1.1 0x00726960 PC1.0 0x00726BC0 XB1.0 ?.
void NiBlendInterpolator::InterpArrayItem::SaveBinary(NiStream& kStream)
{
    kStream.SaveLinkID(m_spInterpolator);
    NiStreamSaveBinary(kStream, m_fWeight);
    NiStreamSaveBinary(kStream, m_fNormalizedWeight);
    NiStreamSaveBinary(kStream, m_cPriority);
    NiStreamSaveBinary(kStream, m_fEaseSpinner);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiBlendInterpolator::InterpArrayItem::RegisterStreamables(NiStream& stream)
{
    if (m_spInterpolator)
        m_spInterpolator->RegisterStreamables(stream);
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CCC50 XB1.2.1 0x82671CD8 PC1.2 0x009679A0 PC1.1 0x00726000 PC1.0 0x00726260 XB1.0 ?.
bool NiBlendInterpolator::InterpArrayItem::IsEqual(InterpArrayItem& kDest)
{
    if ((m_spInterpolator && !kDest.m_spInterpolator) ||
        (!m_spInterpolator && kDest.m_spInterpolator))
    {
        return false;
    }
    if (m_spInterpolator &&
        !m_spInterpolator->IsEqual(kDest.m_spInterpolator))
    {
        return false;
    }

    if (m_fWeight != kDest.m_fWeight ||
        m_fNormalizedWeight != kDest.m_fNormalizedWeight ||
        m_cPriority != kDest.m_cPriority ||
        m_fEaseSpinner != kDest.m_fEaseSpinner)
    {
        return false;
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CD720 XB1.2.1 0x82672E08 PC1.2 0x00968470 PC1.1 0x00726A00 PC1.0 0x00726C60 XB1.0 ?.
void NiBlendInterpolator::LoadBinary(NiStream& kStream)
{
    NiInterpolator::LoadBinary(kStream);

    if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 112))
    {
        NiStreamLoadBinary(kStream, m_uFlags);

        // The ComputeNormalizedWeights flag really should not be streamed.
        // However, it is part of m_uFlags. Thus, override its streamed value
        // here.
        SetComputeNormalizedWeights(false);
    }

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 110))
    {
        unsigned short usArraySize;
        NiStreamLoadBinary(kStream, usArraySize);
        // These asserts confirm the assumption about old data fitting in
        // the range of a char
        assert(usArraySize <= 255);
        m_ucArraySize = (unsigned char) usArraySize;
        unsigned short usArrayGrowBy;
        NiStreamLoadBinary(kStream, usArrayGrowBy);
        assert(usArrayGrowBy <= 255);
    }
    else
    {
        NiStreamLoadBinary(kStream, m_ucArraySize);
    }

    m_pkInterpArray = new InterpArrayItem[m_ucArraySize];

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 112))
    {
        for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
        {
            m_pkInterpArray[uc].LoadBinary(kStream);
        }

        NiBool bManagerControlled;
        NiStreamLoadBinary(kStream, bManagerControlled);
        SetManagerControlled(bManagerControlled != 0);

        NiStreamLoadBinary(kStream, m_fWeightThreshold);

        NiBool bOnlyUseHighestWeight;
        NiStreamLoadBinary(kStream, bOnlyUseHighestWeight);
        SetOnlyUseHighestWeight(bOnlyUseHighestWeight != 0);

        if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 110))
        {
            // These asserts confirm the assumption about old data fitting in
            // the range of a char
            unsigned short usInterpCount;
            NiStreamLoadBinary(kStream, usInterpCount);
            assert(usInterpCount <= 255);
            m_ucInterpCount = (unsigned char)usInterpCount;

            unsigned short usSingleIndex;
            NiStreamLoadBinary(kStream, usSingleIndex);
            assert(usSingleIndex <= 255);
            m_ucSingleIdx = (unsigned char)usSingleIndex;
        }
        else
        {
            NiStreamLoadBinary(kStream, m_ucInterpCount);
            NiStreamLoadBinary(kStream, m_ucSingleIdx);
        }

        if (kStream.GetFileVersion() >= NiStream::GetVersion(10, 1, 0, 108))
        {
            m_pkSingleInterpolator = (NiInterpolator*) kStream.ResolveLinkID();
            NiStreamLoadBinary(kStream, m_fSingleTime);
        }

        if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 110))
        {
            int iHighPriority;
            NiStreamLoadBinary(kStream, iHighPriority);
            // These asserts confirm the assumption about old data fitting in
            // the range of a char
            assert(iHighPriority < 128);
            assert(iHighPriority > -128 || iHighPriority == INT_MIN);

            if (iHighPriority == INT_MIN)
                m_cHighPriority = SCHAR_MIN;
            else
                m_cHighPriority = (char) iHighPriority;

            int iNextHighPriority;
            NiStreamLoadBinary(kStream, iNextHighPriority);
            assert(iNextHighPriority < 128);
            assert(iNextHighPriority > -128 || iNextHighPriority == INT_MIN);

            if (iNextHighPriority == INT_MIN)
                m_cNextHighPriority = SCHAR_MIN;
            else
                m_cNextHighPriority = (char) iNextHighPriority;
        }
        else
        {
            NiStreamLoadBinary(kStream, m_cHighPriority);
            NiStreamLoadBinary(kStream, m_cNextHighPriority);
        }
    }
    else
    {
        NiStreamLoadBinary(kStream, m_fWeightThreshold);

        if (!GetManagerControlled())
        {
            NiStreamLoadBinary(kStream, m_ucInterpCount);
            NiStreamLoadBinary(kStream, m_ucSingleIdx);
            NiStreamLoadBinary(kStream, m_cHighPriority);
            NiStreamLoadBinary(kStream, m_cNextHighPriority);

            NiStreamLoadBinary(kStream, m_fSingleTime);
            NiStreamLoadBinary(kStream, m_fHighSumOfWeights);
            NiStreamLoadBinary(kStream, m_fNextHighSumOfWeights);
            NiStreamLoadBinary(kStream, m_fHighEaseSpinner);

            for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
            {
                m_pkInterpArray[uc].LoadBinary(kStream);
            }
            m_pkSingleInterpolator = (NiInterpolator*) kStream
                .ResolveLinkID();
        }
    }

}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CCCC0 XB1.2.1 0x82671DA0 PC1.2 0x00967A10 PC1.1 0x00726070 PC1.0 0x007262D0 XB1.0 ?.
bool NiBlendInterpolator::RegisterStreamables(NiStream& kStream)
{
    if (!NiInterpolator::RegisterStreamables(kStream))
    {
        return false;
    }

    if (!GetManagerControlled())
    {
        for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
        {
            m_pkInterpArray[uc].RegisterStreamables(kStream);
        }
    }

    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CDC10 XB1.2.1 0x82673410 PC1.2 0x00968960 PC1.1 0x00726EE0 PC1.0 0x00727140 XB1.0 ?.
void NiBlendInterpolator::SaveBinary(NiStream& kStream)
{
    NiInterpolator::SaveBinary(kStream);

    NiStreamSaveBinary(kStream, m_uFlags);
    NiStreamSaveBinary(kStream, m_ucArraySize);
    NiStreamSaveBinary(kStream, m_fWeightThreshold);

    if (!GetManagerControlled())
    {
        NiStreamSaveBinary(kStream, m_ucInterpCount);
        NiStreamSaveBinary(kStream, m_ucSingleIdx);
        NiStreamSaveBinary(kStream, m_cHighPriority);
        NiStreamSaveBinary(kStream, m_cNextHighPriority);

        NiStreamSaveBinary(kStream, m_fSingleTime);
        NiStreamSaveBinary(kStream, m_fHighSumOfWeights);
        NiStreamSaveBinary(kStream, m_fNextHighSumOfWeights);
        NiStreamSaveBinary(kStream, m_fHighEaseSpinner);

        for (unsigned char uc = 0; uc < m_ucArraySize; uc++)
        {
            m_pkInterpArray[uc].SaveBinary(kStream);
        }
        kStream.SaveLinkID(m_pkSingleInterpolator);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CCD10 XB1.2.1 0x82671E40 PC1.2 0x00967A60 PC1.1 0x007260C0 PC1.0 0x00726320 XB1.0 ?.
bool NiBlendInterpolator::IsEqual(NiObject* pkObject)
{
    if (!NiInterpolator::IsEqual(pkObject))
    {
        return false;
    }

    NiBlendInterpolator* pkDest = (NiBlendInterpolator*) pkObject;

    if (m_ucArraySize != pkDest->m_ucArraySize ||
        ms_ucArrayGrowBy != pkDest->ms_ucArrayGrowBy)
    {
        return false;
    }

    unsigned char us;
    for (us = 0; us < m_ucArraySize; us++)
    {
        if (!m_pkInterpArray[us].IsEqual(pkDest->m_pkInterpArray[us]))
        {
            return false;
        }
    }

    if (m_uFlags != pkDest->m_uFlags ||
         m_fWeightThreshold != pkDest->m_fWeightThreshold ||
         m_ucInterpCount != pkDest->m_ucInterpCount ||
         m_ucSingleIdx != pkDest->m_ucSingleIdx ||
         ((m_pkSingleInterpolator != NULL &&
        !m_pkSingleInterpolator->IsEqual(pkDest->m_pkSingleInterpolator)) ||
         m_pkSingleInterpolator != pkDest->m_pkSingleInterpolator ) ||
         m_fSingleTime != pkDest->m_fSingleTime)
    {
        return false;
    }

    if (m_cHighPriority != pkDest->m_cHighPriority ||
        m_cNextHighPriority != pkDest->m_cNextHighPriority)
    {
        return false;
    }
    
    return true;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006CDDB0 XB1.2.1 0x82673638 PC1.2 0x00968B20 PC1.1 0x00727090 PC1.0 0x007272F0 XB1.0 ?.
void NiBlendInterpolator::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiInterpolator::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiBlendInterpolator::ms_RTTI.GetName()));

    pkStrings->Add(NiGetViewerString("m_ucArraySize", m_ucArraySize));
    pkStrings->Add(NiGetViewerString("ms_ucArrayGrowBy", ms_ucArrayGrowBy));
    pkStrings->Add(NiGetViewerString("ManagerControlled",
        GetManagerControlled()));

    pkStrings->Add(NiGetViewerString("m_fWeightThreshold",
        m_fWeightThreshold));
    pkStrings->Add(NiGetViewerString("m_bOnlyUseHighestWeight",
        GetOnlyUseHighestWeight()));

    pkStrings->Add(NiGetViewerString("m_ucInterpCount", m_ucInterpCount));
    pkStrings->Add(NiGetViewerString("m_ucSingleIdx", m_ucSingleIdx));

    for (UInt32 n = 0; n < m_ucArraySize; ++n)
    {
        NiInterpolator* interpolator = m_pkInterpArray[n].m_spInterpolator;
        if (!interpolator)
            continue;
        NiControllerSequence* pseq;
        {
            NiControllerManager* manager = PRIMARY_CONTROLLER_MANAGER;
            if (!manager)
                continue;
            pseq = manager->FindControllerSequence(interpolator, true);
        }
        if (!pseq)
        {
            NiControllerManager* manager = SECONDARY_CONTROLLER_MANAGER;
            if (!manager)
                continue;
            pseq = manager->FindControllerSequence(
                m_pkInterpArray[n].m_spInterpolator, true);
            if (!pseq)
                continue;
        }

        char* sequenceString = NiGetViewerString("NiControllerSequence",
            pseq->GetName());
        pkStrings->Add(sequenceString);
        pkStrings->Add(NiGetViewerString("m_cPriority",
            static_cast<unsigned char>(m_pkInterpArray[n].m_cPriority)));
        pkStrings->Add(NiGetViewerString("m_fWeight",
            m_pkInterpArray[n].m_fWeight));
        pkStrings->Add(NiGetViewerString("m_fNormalizedWeight",
            m_pkInterpArray[n].m_fNormalizedWeight));
        pkStrings->Add(NiGetViewerString("m_fEaseSpinner",
            m_pkInterpArray[n].m_fEaseSpinner));
    }
}

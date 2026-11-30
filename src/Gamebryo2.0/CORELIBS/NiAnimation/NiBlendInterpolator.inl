// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendInterpolator.inl).
// Inline functions of NiBlendInterpolator.h; included at its end, like Gamebryo's NiBlendInterpolator.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::SetOnlyUseHighestWeight(bool value)
{
    SetBit(value, 2);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::SetWeight(float weight, UInt8 index)
{
    if (m_ucInterpCount != 1 || index != m_ucSingleIdx)
    {
        m_pkInterpArray[index].m_fWeight = weight;
        MarkWeightsDirty();
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::SetEaseSpinner(float easeSpinner, UInt8 index)
{
    if (m_ucInterpCount != 1 || index != m_ucSingleIdx)
    {
        m_pkInterpArray[index].m_fEaseSpinner = easeSpinner;
        MarkWeightsDirty();
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::SetTime(float time, UInt8 index)
{
    if (m_ucInterpCount != 1 || index != m_ucSingleIdx)
        m_pkInterpArray[index].m_fUpdateTime = time;
    else
        m_fSingleTime = time;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt8 NiBlendInterpolator::GetArraySize() const
{
    return m_ucArraySize;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt8 NiBlendInterpolator::GetArrayGrowBy()
{
    return ms_ucArrayGrowBy;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::SetArrayGrowBy(UInt8 growBy)
{
    ms_ucArrayGrowBy = growBy;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBlendInterpolator::GetWeight(UInt8 index) const
{
    return m_pkInterpArray[index].m_fWeight;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBlendInterpolator::GetNormalizedWeight(UInt8 index) const
{
    return m_pkInterpArray[index].m_fNormalizedWeight;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char NiBlendInterpolator::GetPriority(UInt8 index) const
{
    return m_pkInterpArray[index].m_cPriority;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 NiBlendInterpolator::GetHighestPriority()
{
    return m_cHighPriority;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBlendInterpolator::GetEaseSpinner(UInt8 index) const
{
    if (m_ucInterpCount == 1 && index == m_ucSingleIdx)
        return 1.0f;
    return m_pkInterpArray[index].m_fEaseSpinner;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiBlendInterpolator::GetOnlyUseHighestWeight() const
{
    return GetBit(2);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiBlendInterpolator::GetWeightThreshold() const
{
    return m_fWeightThreshold;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::SetWeightThreshold(float threshold)
{
    m_fWeightThreshold = threshold; MarkWeightsDirty();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiBlendInterpolator::GetComputeNormalizedWeights() const
{
    return GetBit(4);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiBlendInterpolator::GetManagerControlled() const
{
    return GetBit(1);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::SetManagerControlled(bool value)
{
    SetBit(value, 1);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::SetComputeNormalizedWeights(bool value)
{
    SetBit(value, 4);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendInterpolator::MarkWeightsDirty()
{
    m_fHighSumOfWeights = -NI_INFINITY;
    m_fNextHighSumOfWeights = -NI_INFINITY;
    m_fHighEaseSpinner = -NI_INFINITY;
    SetBit(true, 4);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiBlendInterpolator::GetSingleUpdateTime(float& time)
{
    if (GetManagerControlled())
        time = m_fSingleTime;
    if (time == INVALID_TIME)
        return false;
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiBlendInterpolator::GetUpdateTimeForItem(float& time, InterpArrayItem& item)
{
    if (!item.m_spInterpolator || item.m_fNormalizedWeight == 0.0f)
        return false;
    if (GetManagerControlled())
        time = item.m_fUpdateTime;
    if (time == INVALID_TIME)
        return false;
    return true;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CCDE0 XB1.2.1 ? PC1.2 0x00967B30 PC1.1 0x007261A0 PC1.0 0x00726400 XB1.0 ?.
inline NiBlendInterpolator::InterpArrayItem::InterpArrayItem()
{
    ClearValues();
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0074F7F0 XB1.2.1 ? PC1.2 0x00914C70 PC1.1 0x00764A30 PC1.0 0x00764B70 XB1.0 ?.
inline float NiBlendInterpolator::GetTime(UInt8 ucIndex) const
{
    assert(ucIndex < m_ucArraySize);

    if (m_ucInterpCount == 1 && ucIndex == m_ucSingleIdx)
    {
        // Return the cached time for a single interpolator.
        return m_fSingleTime;
    }

    return m_pkInterpArray[ucIndex].m_fUpdateTime;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBlendAccumTransformInterpolator.inl).
// Inline functions of NiBlendAccumTransformInterpolator.h; included at the end of it, like Gamebryo's NiBlendAccumTransformInterpolator.inl.

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00471640 XB1.2.1 0x821A2530 PC1.2 0x00471550 PC1.1 0x0046A4B0 PC1.0 0x0046A540 XB1.0 ?.
inline void NiBlendAccumTransformInterpolator::ClearAccumulatedTransform()
{
    if (m_ucInterpCount == 1)
    {
        NiQuatTransform kEmpty;
        m_kAccumulatedTransformValue = kEmpty;
    }
    else
    {
        m_kAccumulatedTransformValue.SetTranslate(NiPoint3::ZERO);
        m_kAccumulatedTransformValue.SetRotate(NiQuaternion::IDENTITY);
        m_kAccumulatedTransformValue.SetScale(1.0f);
    }
    m_bReset = true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBlendAccumTransformInterpolator::SetAccumulatedTransform(
    const NiQuatTransform& kTransform)
{
    if (kTransform.IsTranslateValid())
    {
        m_kAccumulatedTransformValue.SetTranslate(kTransform.GetTranslate());
    }
    if (kTransform.IsRotateValid())
    {
        m_kAccumulatedTransformValue.SetRotate(kTransform.GetRotate());
    }
    if (kTransform.IsScaleValid())
    {
        m_kAccumulatedTransformValue.SetScale(kTransform.GetScale());
    }
    m_bReset = true;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C3500 XB1.2.1 ? PC1.2 0x0095E750 PC1.1 0x006FEF00 PC1.0 0x006FF0B0 XB1.0 ?.
inline void NiBlendAccumTransformInterpolator::AccumArrayItem::ClearValues()
{
    m_fLastTime = -NI_INFINITY;
    m_kLastValue.MakeInvalid();
    m_kDeltaValue.MakeInvalid();
    m_kRefFrame = NiMatrix3::IDENTITY;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C3730 XB1.2.1 ? PC1.2 0x0095E900 PC1.1 0x006FF100 PC1.0 0x006FF310 XB1.0 ?.
inline NiBlendAccumTransformInterpolator::AccumArrayItem::AccumArrayItem()
{
    ClearValues();
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006C37D0 XB1.2.1 0x8266F588 PC1.2 0x0095E9A0 PC1.1 0x006FF1B0 PC1.0 0x006FF3C0 XB1.0 ?.
inline NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator(bool bManagerControlled, float fWeightThreshold, UInt8 ucArraySize) : NiBlendInterpolator(bManagerControlled,
    fWeightThreshold, ucArraySize),m_pkAccumArray(NULL),  m_bReset(false)
{
    if (m_ucArraySize > 0)
    {
        // Allocate memory for array.
        m_pkAccumArray = new AccumArrayItem[m_ucArraySize];
    }
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CE4C0 XB1.2.1 0x82673B90 PC1.2 0x00969210 PC1.1 0x007277F0 PC1.0 0x00727A40 XB1.0 ?.
inline NiBlendAccumTransformInterpolator::NiBlendAccumTransformInterpolator() : m_pkAccumArray(NULL), m_bReset(false)
{
}

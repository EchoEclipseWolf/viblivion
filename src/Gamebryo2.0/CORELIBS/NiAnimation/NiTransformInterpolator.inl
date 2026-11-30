// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTransformInterpolator.inl).
// Inline functions of NiTransformInterpolator.h; included at the end of it, like Gamebryo's NiTransformInterpolator.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C3910 XB1.2.1 0x8266F6E8 PC1.2 0x0095EAE0 PC1.1 0x006FF2D0 PC1.0 0x006FF4E0 XB1.0 ?.
inline void NiTransformInterpolator::SetPoseScale(float scale)
{
    if (!_isnan(scale) && _finite(scale))
        m_kTransformValue.m_fScale = scale;
    if (m_spData)
        m_spData->ReplaceScaleAnim(0, 0, NiAnimationKey::NOINTERP);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C3960 XB1.2.1 0x8266F758 PC1.2 0x0095EB30 PC1.1 0x006FF320 PC1.0 0x006FF530 XB1.0 ?.
inline void NiTransformInterpolator::SetPoseValue(NiQuatTransform kPoseValue)
{
    if (kPoseValue.IsRotateValid())
    {
        NiQuaternion kRotate = kPoseValue.GetRotate();
        SetPoseRotate(kRotate);
    }
    if (kPoseValue.IsScaleValid())
        SetPoseScale(kPoseValue.GetScale());
    if (kPoseValue.IsTranslateValid())
    {
        NiPoint3 kTranslate = kPoseValue.GetTranslate();
        SetPoseTranslate(kTranslate);
    }
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D5AD0 XB1.2.1 ? PC1.2 0x009744F0 PC1.1 0x00777F20 PC1.0 0x00778190 XB1.0 ?.
inline void NiTransformInterpolator::SetTransformData(NiTransformData* pkData)
{
    m_spData = pkData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTransformData* NiTransformInterpolator::GetTransformData() const
{
    return m_spData;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D3AA0 XB1.2.1 ? PC1.2 0x009701C0 PC1.1 0x00773D30 PC1.0 0x00773FD0 XB1.0 ?.
inline NiPosKey* NiTransformInterpolator::GetPosData(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const
{
    if (m_spData)
        return m_spData->GetPosAnim(numKeys, type, size);
    numKeys = 0;
    type = NiAnimationKey::NOINTERP;
    size = 0;
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006D3AF0 XB1.2.1 ? PC1.2 0x00970210 PC1.1 0x00773D80 PC1.0 0x00774020 XB1.0 ?.
inline NiFloatKey* NiTransformInterpolator::GetScaleData(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const
{
    if (m_spData)
        return m_spData->GetScaleAnim(numKeys, type, size);
    numKeys = 0;
    type = NiAnimationKey::NOINTERP;
    size = 0;
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiRotKey* NiTransformInterpolator::GetRotData(UInt32& numKeys, NiAnimationKey::KeyType& type, UInt8& size) const
{
    if (m_spData)
        return m_spData->GetRotAnim(numKeys, type, size);
    numKeys = 0;
    type = NiAnimationKey::NOINTERP;
    size = 0;
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTransformInterpolator::SetPoseTranslate(NiPoint3 arTranslate)
{
    m_kTransformValue.SetTranslate(arTranslate);
    if (m_spData)
        m_spData->ReplacePosAnim(0, 0, NiAnimationKey::NOINTERP);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTransformInterpolator::SetPoseRotate(NiQuaternion arRotate)
{
    m_kTransformValue.SetRotate(arRotate);
    if (m_spData)
        m_spData->ReplaceRotAnim(0, 0, NiAnimationKey::NOINTERP);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiTransformInterpolator::GetNumPosKeys() const
{
    if (m_spData)
        return m_spData->GetNumPosKeys();
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiTransformInterpolator::GetNumRotKeys() const
{
    if (m_spData)
        return m_spData->GetNumRotKeys();
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 NiTransformInterpolator::GetNumScaleKeys() const
{
    if (m_spData)
        return m_spData->GetNumScaleKeys();
    return 0;
}

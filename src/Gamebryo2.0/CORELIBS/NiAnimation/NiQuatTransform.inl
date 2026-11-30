// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.inl).
// Inline functions of NiQuatTransform.h; included at the end of it, like Gamebryo's NiQuatTransform.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuatTransform::SetTranslateValid(bool bValid)
{
    if (!bValid)
        m_kTranslate.x = -NI_INFINITY;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuatTransform::SetRotateValid(bool bValid)
{
    if (!bValid)
        m_kRotate.SetX(-NI_INFINITY);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiQuatTransform::SetScaleValid(bool bValid)
{
    if (!bValid)
        m_fScale = -NI_INFINITY;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00471390 XB1.2.1 0x821A2630 PC1.2 0x004712A0 PC1.1 0x0046A270 PC1.0 0x0046A300 XB1.0 ?.
inline void NiQuatTransform::SetTranslate(const NiPoint3& kTranslate)
{
    if (!_isnan(kTranslate.x) && _finite(kTranslate.x) &&
        !_isnan(kTranslate.y) && _finite(kTranslate.y) &&
        !_isnan(kTranslate.z) && _finite(kTranslate.z))
    {
        m_kTranslate = kTranslate;
    SetTranslateValid(true);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiQuaternion& NiQuatTransform::GetRotate() const
{
    return m_kRotate;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiQuatTransform::GetScale() const
{
    return m_fScale;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiQuatTransform::GetTranslate() const
{
    return m_kTranslate;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00470AB0 XB1.2.1 ? PC1.2 0x004709A0 PC1.1 0x00469BA0 PC1.0 0x00469C80 XB1.0 ?.
inline NiQuatTransform::NiQuatTransform()
    : m_kTranslate(INVALID_TRANSLATE), m_kRotate(INVALID_ROTATE), m_fScale(INVALID_SCALE)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiQuatTransform::NiQuatTransform(const NiPoint3& translate, const NiQuaternion& rotate, float scale)
    : m_kTranslate(translate), m_kRotate(rotate), m_fScale(scale)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiQuatTransform::operator!=(const NiQuatTransform& other) const
{
    return !(*this == other);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00470B00 XB1.2.1 ? PC1.2 0x004709F0 PC1.1 0x00469BF0 PC1.0 0x00469CD0 XB1.0 ?.
inline bool NiQuatTransform::IsTranslateValid() const
{
    return m_kTranslate.x != -NI_INFINITY;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiQuatTransform::IsRotateValid() const
{
    return m_kRotate.m_fX != -NI_INFINITY;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiQuatTransform::IsScaleValid() const
{
    return m_fScale != -NI_INFINITY;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006CBC10 XB1.2.1 0x8266FE98 PC1.2 0x00966960 PC1.1 0x00723980 PC1.0 0x00723C00 XB1.0 ?.
inline bool NiQuatTransform::IsTransformInvalid() const
{
    return !(IsScaleValid() || IsRotateValid() || IsTranslateValid());
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006C34D0 XB1.2.1 ? PC1.2 0x0095E720 PC1.1 0x006FEED0 PC1.0 0x006FF080 XB1.0 ?.
inline void NiQuatTransform::MakeInvalid()
{
    m_kTranslate.x = -NI_INFINITY;
    m_kRotate.m_fX = -NI_INFINITY;
    m_fScale = -NI_INFINITY;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00471560 XB1.2.1 0x821A2858 PC1.2 0x00471470 PC1.1 0x0046A3F0 PC1.0 0x0046A480 XB1.0 ?.
inline void NiQuatTransform::SetScale(float fScale)
{
    if (!_isnan(fScale) && _finite(fScale))
        m_fScale = fScale;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00471430 XB1.2.1 0x821A2720 PC1.2 0x00471340 PC1.1 0x0046A310 PC1.0 0x0046A3A0 XB1.0 ?.
inline void NiQuatTransform::SetRotate(const NiQuaternion& kRotate)
{
    if (!_isnan(kRotate.GetX()) && _finite(kRotate.GetX()) &&
        !_isnan(kRotate.GetY()) && _finite(kRotate.GetY()) &&
        !_isnan(kRotate.GetZ()) && _finite(kRotate.GetZ()) &&
        !_isnan(kRotate.GetW()) && _finite(kRotate.GetW()))
    {
        m_kRotate = kRotate;
        SetRotateValid(true);
    }
}

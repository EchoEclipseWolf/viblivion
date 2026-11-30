// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.inl).
// Inline functions of NiTexturingProperty.h; included at the end of it, like Gamebryo's NiTexturingProperty.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiTexturingProperty::GetShaderMapCount() const
{
    if (!m_pkShaderMaps)
        return 0;

    return m_pkShaderMaps->GetEffectiveSize();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiTexturingProperty::IsEqualFast(
    const NiTexturingProperty& kProp) const
{
    // For now, return that any two distinct properties are different.
    return this == &kProp;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiTexturingProperty::GetType()
{
    return NiProperty::TEXTURING;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty *NiTexturingProperty::GetDefault()
{
    return ms_spDefault;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x0047B1B0 PC1.0 0x0047B2F0 XB1.0 ?.
inline NiTexture* NiTexturingProperty::GetBaseTexture() const
{
    Map* pkBaseMap = m_kMaps.GetAt(0);
    if (pkBaseMap)
        return pkBaseMap->GetTexture();
    else
        return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::ClampMode NiTexturingProperty::GetBaseClampMode() 
    const
{
    Map* pkBaseMap = m_kMaps.GetAt(0);
    if (pkBaseMap)
        return pkBaseMap->GetClampMode();
    else
        return WRAP_S_WRAP_T;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiTexturingProperty::GetBaseTextureIndex() const
{
    Map* pkBaseMap = m_kMaps.GetAt(0);
    if (pkBaseMap)
        return pkBaseMap->GetTextureIndex();
    else
        return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTextureTransform* NiTexturingProperty::GetBaseTextureTransform() 
    const
{
    Map* pkBaseMap = m_kMaps.GetAt(0);
    if (pkBaseMap)
        return pkBaseMap->GetTextureTransform();
    else
        return NULL;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetBaseTextureTransform(
    NiTextureTransform* pkTransform)
{
    Map* pkBaseMap = m_kMaps.GetAt(0);
    if (!pkBaseMap)
    {
        pkBaseMap = new Map;
        m_kMaps.SetAt(0, pkBaseMap);
    }

    pkBaseMap->SetTextureTransform(pkTransform);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
inline int NiTexturingProperty::Type() const
{
    return TEXTURING;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::ApplyMode NiTexturingProperty::GetApplyMode() const
{
    return (ApplyMode)GetField(APPLYMODE_MASK, APPLYMODE_POS);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetApplyMode(ApplyMode eMode)
{
    SetField(eMode, APPLYMODE_MASK, APPLYMODE_POS);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiTexturingProperty::IsMultiTexture() const
{
    return GetBit(MULTITEXTURE_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiTexturingProperty::GetDecalMapCount() const
{
    return GetField(DECALCOUNT_MASK, DECALCOUNT_POS);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::IncrementDecalCount()
{
    unsigned int uiCount = GetDecalMapCount();
    SetField(++uiCount, DECALCOUNT_MASK, DECALCOUNT_POS);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::InitializeDecalCount()
{
    SetField(0, DECALCOUNT_MASK, DECALCOUNT_POS);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::DecrementDecalCount()
{
    unsigned int uiCount = GetDecalMapCount();
    SetField(--uiCount, DECALCOUNT_MASK, DECALCOUNT_POS);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::Map* NiTexturingProperty::GetMapAt(UInt32 index) const
{
    return index < m_kMaps.m_usSize ? m_kMaps.m_pBase[index] : 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::Map* NiTexturingProperty::GetDecalMap(unsigned int uiIndex)
{
    return m_kMaps.m_pBase[uiIndex + DECAL_BASE];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTexturingProperty::Map* NiTexturingProperty::GetDecalMap(unsigned int uiIndex) const
{
    return m_kMaps.m_pBase[uiIndex + DECAL_BASE];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::Map* NiTexturingProperty::GetBaseMap()
{
    return m_kMaps.m_pBase[BASE_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTexturingProperty::Map* NiTexturingProperty::GetBaseMap() const
{
    return m_kMaps.m_pBase[BASE_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x821FF5C0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTexturingProperty::SetBaseMap(Map* pkMap)
{
    if (pkMap != GetBaseMap())
    {
        delete GetBaseMap();
        m_kMaps.SetAt(BASE_INDEX, pkMap);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::Map* NiTexturingProperty::GetDarkMap()
{
    return m_kMaps.m_pBase[DARK_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTexturingProperty::Map* NiTexturingProperty::GetDarkMap() const
{
    return m_kMaps.m_pBase[DARK_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::Map* NiTexturingProperty::GetDetailMap()
{
    return m_kMaps.m_pBase[DETAIL_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTexturingProperty::Map* NiTexturingProperty::GetDetailMap() const
{
    return m_kMaps.m_pBase[DETAIL_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::Map* NiTexturingProperty::GetGlossMap()
{
    return m_kMaps.m_pBase[GLOSS_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTexturingProperty::Map* NiTexturingProperty::GetGlossMap() const
{
    return m_kMaps.m_pBase[GLOSS_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::Map* NiTexturingProperty::GetGlowMap()
{
    return m_kMaps.m_pBase[GLOW_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTexturingProperty::Map* NiTexturingProperty::GetGlowMap() const
{
    return m_kMaps.m_pBase[GLOW_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiTexturingProperty::BumpMap* NiTexturingProperty::GetBumpMap()
{
    return (BumpMap*)m_kMaps.m_pBase[BUMP_INDEX];
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTexturingProperty::BumpMap* NiTexturingProperty::GetBumpMap() const
{
    return (const BumpMap*)m_kMaps.m_pBase[BUMP_INDEX];
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1920 XB1.2.1 ? PC1.2 0x008B0390 PC1.1 0x0073DEB0 PC1.0 0x0073E060 XB1.0 ?.
inline NiTexturingProperty::ShaderMap* NiTexturingProperty::GetShaderMap(UInt32 uiIndex)
{
    if (!m_pkShaderMaps || (uiIndex >= m_pkShaderMaps->GetSize()))
        return 0;
    return m_pkShaderMaps->GetAt(uiIndex);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiTexturingProperty::ShaderMap* NiTexturingProperty::GetShaderMap(UInt32 uiIndex) const
{
    if (!m_pkShaderMaps || (uiIndex >= m_pkShaderMaps->GetSize()))
        return 0;
    return m_pkShaderMaps->GetAt(uiIndex);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D1950 XB1.2.1 ? PC1.2 0x0096C610 PC1.1 - PC1.0 - XB1.0 ?.
inline UInt32 NiTexturingProperty::GetShaderArrayCount() const
{
    if (!m_pkShaderMaps) return 0; return m_pkShaderMaps->GetSize();
}

// Sets the base map texture, creating the map on first use.
// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x004057B0 XB1.2.1 0x8211B608 PC1.2 0x00405770 PC1.1 0x004050E0 PC1.0 0x00405130 XB1.0 ?.
inline void NiTexturingProperty::SetBaseTexture(NiTexture* pkTexture)
{
    Map* pkBaseMap = m_kMaps.GetAt(0);
    if (!pkBaseMap)
    {
        pkBaseMap = new Map;
        m_kMaps.SetAt(0, (pkBaseMap));
    }

    pkBaseMap->SetTexture(pkTexture);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00405870 XB1.2.1 0x8211B498 PC1.2 0x00405830 PC1.1 0x004051A0 PC1.0 0x004051F0 XB1.0 ?.
inline void NiTexturingProperty::SetBaseClampMode(
    NiTexturingProperty::ClampMode eMode)
{
    Map* pkBaseMap = m_kMaps.GetAt(0);
    if (!pkBaseMap)
    {
        pkBaseMap = new Map;
        m_kMaps.SetAt(0, pkBaseMap);
    }

    pkBaseMap->SetClampMode(eMode);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00405900 XB1.2.1 0x8211B518 PC1.2 0x004058C0 PC1.1 0x00405230 PC1.0 0x00405280 XB1.0 ?.
inline void NiTexturingProperty::SetBaseFilterMode(
    NiTexturingProperty::FilterMode eMode)
{
    Map* pkBaseMap = m_kMaps.GetAt(0);
    if (!pkBaseMap)
    {
        pkBaseMap = new Map;
        m_kMaps.SetAt(0, pkBaseMap);
    }

    pkBaseMap->SetFilterMode(eMode);
}

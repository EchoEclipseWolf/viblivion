// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.inl).
// Inline functions of NiVertexColorProperty.h; included at the end of it, like Gamebryo's NiVertexColorProperty.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiVertexColorProperty::GetType ()
{
    return NiProperty::VERTEX_COLOR;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiVertexColorProperty *NiVertexColorProperty::GetDefault ()
{
    return ms_spDefault;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiVertexColorProperty::IsEqualFast(const NiVertexColorProperty& kProp) const
{
    return m_uFlags == kProp.m_uFlags;
}

// FUNCTION PC1.2.1 0x00405990 XB1.2.1 ? PC1.2 0x00405950 PC1.1 0x004052C0 PC1.0 0x00405310 XB1.0 ?.
inline NiVertexColorProperty::NiVertexColorProperty()
{
    m_uFlags = 0x0008;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x004059C0 XB1.2.1 ? PC1.2 F0x004129A0 PC1.1 F0x00412350 PC1.0 F0x0079F2E0 XB1.0 ?.
inline int NiVertexColorProperty::Type() const
{
    return 7;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004045C0 PC1.0 0x00404530 XB1.0 ?.
inline void NiVertexColorProperty::SetSourceMode(SourceVertexMode eSource)
{
    SetField(eSource, SOURCEVERTEXMODE_MASK, SOURCEVERTEXMODE_POS);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiVertexColorProperty::SourceVertexMode NiVertexColorProperty::GetSourceMode() const
{
    return (SourceVertexMode)
        GetField(SOURCEVERTEXMODE_MASK, SOURCEVERTEXMODE_POS);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004045F0 PC1.0 0x00404560 XB1.0 ?.
inline void NiVertexColorProperty::SetLightingMode(LightingMode eLighting)
{
    SetField(eLighting, LIGHTINGMODE_MASK, LIGHTINGMODE_POS);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiVertexColorProperty::LightingMode NiVertexColorProperty::GetLightingMode() const
{
    return (LightingMode)GetField(LIGHTINGMODE_MASK, LIGHTINGMODE_POS);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiVertexColorProperty::CopyMembers(NiVertexColorProperty* dest, NiCloningProcess& cloning)
{
    NiProperty::CopyMembers(dest, cloning);
    dest->m_uFlags = m_uFlags;
}

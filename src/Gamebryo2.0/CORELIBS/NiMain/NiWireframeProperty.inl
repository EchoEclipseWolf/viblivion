// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.inl).
// Inline functions of NiWireframeProperty.h; included at the end of it, like Gamebryo's NiWireframeProperty.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiWireframeProperty::IsEqualFast(const NiWireframeProperty& kProp)
    const
{
    return m_uFlags == kProp.m_uFlags;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiWireframeProperty::GetType()
{
    return NiProperty::WIREFRAME;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiWireframeProperty* NiWireframeProperty::GetDefault()
{
    return ms_spDefault;
}

// FUNCTION PC1.2.1 0x004059D0 XB1.2.1 ? PC1.2 0x00405980 PC1.1 0x004052F0 PC1.0 0x00405340 XB1.0 ?.
inline NiWireframeProperty::NiWireframeProperty()
{
    m_uFlags = 0;
}

// Shared with other `return 8` functions.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00419750 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
inline int NiWireframeProperty::Type() const
{
    return 8;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiWireframeProperty::SetWireframe(bool bWireframe)
{
    SetBit(bWireframe, WIREFRAME_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiWireframeProperty::GetWireframe() const
{
    return GetBit(WIREFRAME_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiWireframeProperty::CopyMembers(NiWireframeProperty* dest, NiCloningProcess& cloning)
{
    NiProperty::CopyMembers(dest, cloning);
    dest->m_uFlags = m_uFlags;
}

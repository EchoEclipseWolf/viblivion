// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiTextKey.inl).
// Inline functions of NiTextKey.h; included at the end of it, like Gamebryo's NiTextKey.inl.

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006D73E0 XB1.2.1 ? PC1.2 0x00973A80 PC1.1 0x00777560 PC1.0 0x007777F0 XB1.0 ?.
inline NiTextKey::NiTextKey()
{
    m_pText = 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiTextKey::SetTime(float v)
{
    m_fTime = v;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiTextKey::GetTime() const
{
    return m_fTime;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline char* NiTextKey::GetText() const
{
    return m_pText;
}

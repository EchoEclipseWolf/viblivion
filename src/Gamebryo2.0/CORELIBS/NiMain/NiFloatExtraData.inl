// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiFloatExtraData.inl).
// Inline functions of NiFloatExtraData.h; included at its end, like Gamebryo's NiFloatExtraData.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiFloatExtraData::GetValue() const
{
    return m_fValue;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiFloatExtraData::SetValue(float v)
{
    m_fValue = v;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatExtraData::NiFloatExtraData()
{
    m_fValue = 0.0f;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiFloatExtraData::NiFloatExtraData(float fValue)
{
    m_fValue = fValue;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004986B0 PC1.0 0x00498B00 XB1.0 ?.
inline NiFloatExtraData::~NiFloatExtraData()
{
}


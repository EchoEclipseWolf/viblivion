// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.inl).
// Inline functions of NiZBufferProperty.h; included at the end of it, like Gamebryo's NiZBufferProperty.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiZBufferProperty::IsEqualFast(const NiZBufferProperty& kProp) 
    const
{
    return m_uFlags == kProp.m_uFlags && m_uFlags == kProp.m_uFlags;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiZBufferProperty::GetType()
{
    return NiProperty::ZBUFFER;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiZBufferProperty* NiZBufferProperty::GetDefault()
{
    return ms_spDefault;
}

// FUNCTION PC1.2.1 0x00405A00 XB1.2.1 ? PC1.2 0x004059B0 PC1.1 0x00405320 PC1.0 0x00405370 XB1.0 ?.
inline NiZBufferProperty::NiZBufferProperty()
{
    m_uFlags = 0x000F;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007EB240 XB1.2.1 0x82834A78 PC1.2 0x00800CD0 PC1.1 0x00405350 PC1.0 0x00802580 XB1.0 ?.
inline int NiZBufferProperty::Type() const
{
    return 9;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiZBufferProperty::CopyMembers(NiZBufferProperty* dest, NiCloningProcess& cloning)
{
    NiProperty::CopyMembers(dest, cloning);
    dest->m_uFlags = m_uFlags;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiZBufferProperty::SetZBufferTest(bool bZBufferTest)
{
    SetBit(bZBufferTest, ZBUFFERTEST_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiZBufferProperty::GetZBufferTest() const
{
    return GetBit(ZBUFFERTEST_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiZBufferProperty::SetZBufferWrite(bool bZBufferWrite)
{
    SetBit(bZBufferWrite, ZBUFFERWRITE_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiZBufferProperty::GetZBufferWrite() const
{
    return GetBit(ZBUFFERWRITE_MASK);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiZBufferProperty::SetTestFunction(TestFunction eTest)
{
    SetField(eTest, TESTFUNCTION_MASK, TESTFUNCTION_POS);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiZBufferProperty::TestFunction NiZBufferProperty::GetTestFunction() const
{
    return (TestFunction)GetField(TESTFUNCTION_MASK, TESTFUNCTION_POS);
}

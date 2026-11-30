// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysBoundUpdateModifier.inl).
// Inline functions of NiPSysBoundUpdateModifier.h; included at the end of it, like Gamebryo's NiPSysBoundUpdateModifier.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysBoundUpdateModifier::ResetUpdateSkipBounds()
{
    short sUpdateSkip = NiMax(m_sUpdateSkip, 1);

    // Initialize the bounds
    for(int iLoop = 0; iLoop < sUpdateSkip; iLoop++)
    {
        m_pkSkipBounds[iLoop].SetCenterAndRadius(NiPoint3::ZERO, 0.0f);
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0075A870 XB1.2.1 0x82656C50 PC1.2 0x0091FEB0 PC1.1 0x007ADFA0 PC1.0 0x007AE070 XB1.0 ?.
inline void NiPSysBoundUpdateModifier::SetUpdateSkip(SInt16 sUpdateSkip)
{
    m_sUpdateSkip = sUpdateSkip;

    delete[] m_pkSkipBounds;

    // Always have at least 1
    sUpdateSkip = NiMax(sUpdateSkip, 1);

    m_pkSkipBounds = new NiBound[sUpdateSkip];

    // Initialize the bounds
    for(int iLoop = 0; iLoop < sUpdateSkip; iLoop++)
    {
        m_pkSkipBounds[iLoop].SetCenterAndRadius(NiPoint3::ZERO, 0.0f);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt16 NiPSysBoundUpdateModifier::GetUpdateSkip() const
{
    return m_sUpdateSkip;
}

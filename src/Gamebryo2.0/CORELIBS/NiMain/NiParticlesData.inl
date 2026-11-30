// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiParticlesData.inl).
// Inline functions of NiParticlesData.h; included at the end of it, like Gamebryo's NiParticlesData.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiParticlesData::SetRadiiData(float* pfRadii)
{
    m_pfRadii = pfRadii;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiParticlesData::SetSizesData(float* pfSizes)
{
    m_pfSizes = pfSizes;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiParticlesData::SetRotationsData(NiQuaternion* pkRotations)
{
    m_pkRotations = m_pkRotations;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiQuaternion* NiParticlesData::GetRotations()
{
    return m_pkRotations;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiQuaternion* NiParticlesData::GetRotations() const
{
    return m_pkRotations;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt16 NiParticlesData::GetNumParticles() const
{
    return m_usActive;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt16 NiParticlesData::GetMaxParticles() const
{
    return GetVertexCount();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float* NiParticlesData::GetRadii()
{
    return m_pfRadii;
}
//---------------------------------------------------------------------------
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const float* NiParticlesData::GetRadii() const
{
    return m_pfRadii;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float* NiParticlesData::GetSizes()
{
    return m_pfSizes;
}
//---------------------------------------------------------------------------
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const float* NiParticlesData::GetSizes() const
{
    return m_pfSizes;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float* NiParticlesData::GetRotationAngles()
{
    return m_pfRotationAngles;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3* NiParticlesData::GetRotationAxes()
{
    return m_pkRotationAxes;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073EE50 XB1.2.1 0x82633080 PC1.2 0x00907E90 PC1.1 0x007ACF00 PC1.0 0x007ACFB0 XB1.0 ?.
inline void NiParticlesData::SetActiveVertexCount(UInt16 usActive)
{
    if (usActive <= m_usVertices)
        m_usActive = usActive;
    else
        m_usActive = m_usVertices;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x0073EE70 XB1.2.1 0x826330A8 PC1.2 0x00907EB0 PC1.1 0x007ACF20 PC1.0 0x007ACFD0 XB1.0 ?.
inline UInt16 NiParticlesData::GetActiveVertexCount() const
{
    return m_usActive;
}

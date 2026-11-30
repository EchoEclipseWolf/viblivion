// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysGravityFieldModifier.inl).
// Inline functions of NiPSysGravityFieldModifier.h; included at the end of it, like Gamebryo's NiPSysGravityFieldModifier.inl.

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysGravityFieldModifier::SetDirection(const NiPoint3& kDirection)
{
    m_kDirection = kDirection;
    m_kUnitDirection = kDirection;
    m_kUnitDirection.Unitize();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiPSysGravityFieldModifier::GetDirection() const
{
    return m_kDirection;
}

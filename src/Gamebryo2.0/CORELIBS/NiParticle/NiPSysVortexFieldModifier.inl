// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysVortexFieldModifier.inl).
// Inline functions of NiPSysVortexFieldModifier.h; included at the end of it, like Gamebryo's NiPSysVortexFieldModifier.inl.

// Name & args & locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00753280 XB1.2.1 ? PC1.2 0x00918890 PC1.1 0x007A6E70 PC1.0 0x007A6FC0 XB1.0 ?.
inline NiPoint3 NiPSysVortexFieldModifier::VortexDirection(NiPoint3& kVortexPos, NiPoint3& kDirection, NiPoint3& kParticle)
{
    NiPoint3 kDiff = kParticle - kVortexPos;
    float fSegParam = kDirection.Dot(kDiff);

    kDiff -= fSegParam * kDirection;

    // Check for Near Zero
    if (kDiff.x == NiPoint3::ZERO.x && kDiff.y == NiPoint3::ZERO.y &&
        kDiff.z == NiPoint3::ZERO.z)
        return kDiff;

    return kDirection.UnitCross(kDiff);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiPSysVortexFieldModifier::GetDirection() const
{
    return m_kDirection;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysVortexFieldModifier::SetDirection(const NiPoint3& v)
{
    m_kDirection = v;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysAirFieldModifier.inl).
// Inline functions of NiPSysAirFieldModifier.h; included at the end of it, like Gamebryo's NiPSysAirFieldModifier.inl.

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0075C1C0 XB1.2.1 0x82658998 PC1.2 0x00921860 PC1.1 0x007AF7B0 PC1.0 0x007AF910 XB1.0 ?.
inline void NiPSysAirFieldModifier::SetDirection(const NiPoint3& kDirection)
{
    m_kDirection = kDirection;
    NiPoint3& unitDirection = m_kUnitDirection;
    unitDirection = kDirection;
    unitDirection.Unitize();

    if (unitDirection.x == NiPoint3::ZERO.x &&
        unitDirection.y == NiPoint3::ZERO.y &&
        unitDirection.z == NiPoint3::ZERO.z)
    {
        m_kUnitDirection = NiPoint3::UNIT_X;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiPSysAirFieldModifier::GetLastFieldPosition() const
{
    return m_kLastFieldPosition;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysAirFieldModifier::SetLastFieldPosition(const NiPoint3& v)
{
    m_kLastFieldPosition = v;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const NiPoint3& NiPSysAirFieldModifier::GetDirection() const
{
    return m_kDirection;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPSysAirFieldModifier::GetAirFriction() const
{
    return m_fAirFriction;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysAirFieldModifier::SetAirFriction(float fAirFriction)
{
    // Verify we are in the range 0.0 - 1.0
    fAirFriction = NiMax(0.0f, fAirFriction);
    fAirFriction = NiMin(1.0f, fAirFriction);
    m_fAirFriction = fAirFriction;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPSysAirFieldModifier::GetInheritVelocity() const
{
    return m_fInheritVelocity;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysAirFieldModifier::SetInheritVelocity(float fInherit)
{
    // Verify we are in the range 0.0 - 1.0
    fInherit = NiMax(0.0f, fInherit);
    fInherit = NiMin(1.0f, fInherit);
    m_fInheritVelocity = fInherit;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiPSysAirFieldModifier::GetInheritRotation() const
{
    return m_bInheritRotation;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysAirFieldModifier::SetInheritRotation(bool v)
{
    m_bInheritRotation = v;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiPSysAirFieldModifier::GetComponentOnly() const
{
    return m_bComponentOnly;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysAirFieldModifier::SetComponentOnly(bool v)
{
    m_bComponentOnly = v;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiPSysAirFieldModifier::GetEnableSpread() const
{
    return m_bEnableSpread;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysAirFieldModifier::SetEnableSpread(bool v)
{
    m_bEnableSpread = v;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiPSysAirFieldModifier::GetSpread() const
{
    return m_fSpread;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiPSysAirFieldModifier::SetSpread(float fSpread)
{
    // Verify we are in the range 0.0 - 1.0
    fSpread = NiMax(0.0f, fSpread);
    fSpread = NiMin(1.0f, fSpread);
    m_fSpread = fSpread;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/castutil/hkWorldRayCastOutput.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkWorldRayCastOutput::reset()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    m_rootCollidable = HK_NULL;
    m_hitFraction = 1.0f;
#else
    m_hitFraction = 1.0f;
    m_rootCollidable = HK_NULL;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkWorldRayCastOutput::hkWorldRayCastOutput()
{
    m_hitFraction = 1.0f;
    m_rootCollidable = HK_NULL;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBool hkWorldRayCastOutput::hasHit() const { return m_rootCollidable != HK_NULL; }

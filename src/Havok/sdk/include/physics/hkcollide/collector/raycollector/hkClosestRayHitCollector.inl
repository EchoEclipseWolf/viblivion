// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/raycollector/hkClosestRayHitCollector.inl).
// Inline functions of hkClosestRayHitCollector.h; included at the end of it, like the Havok SDK's hkClosestRayHitCollector.inl.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBool hkClosestRayHitCollector::hasHit() const { return m_rayHit.hasHit(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkWorldRayCastOutput& hkClosestRayHitCollector::getHit() const { return m_rayHit; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkClosestRayHitCollector::hkClosestRayHitCollector()
{
    reset();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkClosestRayHitCollector::reset()
{
    m_rayHit.reset();
    hkRayHitCollector::reset();
}

// FUNCTION PC1.2.1 F0x005359E0 XB1.2.1 ? PC1.2 F0x00535990 PC1.1 F0x007F22D0 PC1.0 F0x007F21E0 XB1.0 ?.
inline hkClosestRayHitCollector::~hkClosestRayHitCollector()
{
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/raycollector/hkAllRayHitCollector.inl).
// Inline functions of hkAllRayHitCollector.h; included at the end of it, like the Havok SDK's hkAllRayHitCollector.inl.

// FUNCTION PC1.2.1 0x00538C00 XB1.2.1 ? PC1.2 0x00538C50 PC1.1 0x0052D560 PC1.0 0x0052DAF0 XB1.0 ?.
inline hkAllRayHitCollector::hkAllRayHitCollector()
{
    reset();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkAllRayHitCollector::reset()
{
    m_hits.clear(); hkRayHitCollector::reset();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkAllRayHitCollector::~hkAllRayHitCollector()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkArray<hkWorldRayCastOutput>& hkAllRayHitCollector::getHits() const
{
    return m_hits;
}

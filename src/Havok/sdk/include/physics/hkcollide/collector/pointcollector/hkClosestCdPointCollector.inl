// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/pointcollector/hkClosestCdPointCollector.inl).
// Inline functions of hkClosestCdPointCollector.h; included at the end of it, like the Havok SDK's hkClosestCdPointCollector.inl.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkClosestCdPointCollector::hkClosestCdPointCollector() { reset(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkClosestCdPointCollector::reset() { m_hitPoint.m_rootCollidableA = HK_NULL; m_hitPoint.m_contact.setDistance(HK_REAL_MAX); hkCdPointCollector::reset(); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkClosestCdPointCollector::~hkClosestCdPointCollector() {}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkBool hkClosestCdPointCollector::hasHit() const { return m_hitPoint.m_rootCollidableA != HK_NULL; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const hkContactPoint& hkClosestCdPointCollector::getHitContact() const { return m_hitPoint.m_contact; }

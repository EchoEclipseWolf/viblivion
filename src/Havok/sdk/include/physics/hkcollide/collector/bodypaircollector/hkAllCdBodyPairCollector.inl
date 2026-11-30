// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/bodypaircollector/hkAllCdBodyPairCollector.inl).
// Inline functions of hkAllCdBodyPairCollector.h; included at the end of it, like the Havok SDK's hkAllCdBodyPairCollector.inl.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00536F90 XB1.2.1 0x8228B470 PC1.2 0x00536E70 PC1.1 0x0052BB10 PC1.0 0x0052C080 XB1.0 ?.
inline hkAllCdBodyPairCollector::~hkAllCdBodyPairCollector()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline hkAllCdBodyPairCollector::hkAllCdBodyPairCollector()
{
    reset();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkAllCdBodyPairCollector::reset()
{
    m_hits.clear(); hkCdBodyPairCollector::reset();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkArray<hkRootCdBodyPair>& hkAllCdBodyPairCollector::getHits() const
{
    return m_hits;
}

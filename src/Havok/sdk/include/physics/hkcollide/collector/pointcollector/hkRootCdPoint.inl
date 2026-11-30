// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkcollide/collector/pointcollector/hkRootCdPoint.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBool hkRootCdPoint::operator<(const hkRootCdPoint& b) const
{ return m_contact.getDistance() < b.m_contact.getDistance(); }

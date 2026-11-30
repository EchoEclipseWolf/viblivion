// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/physics/hkutilities/actions/dashpot/hkDashpotAction.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkDashpotAction::getPoints(hkVector4& pointA, hkVector4& pointB) { pointA = m_point[0]; pointB = m_point[1]; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkDashpotAction::setPoints(const hkVector4& pointA, const hkVector4& pointB) { m_point[0] = pointA; m_point[1] = pointB; }

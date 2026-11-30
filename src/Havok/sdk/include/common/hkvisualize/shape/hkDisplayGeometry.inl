// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkvisualize/shape/hkDisplayGeometry.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkGeometry* hkDisplayGeometry::getGeometry() { return m_geometry; }

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkTransform& hkDisplayGeometry::getTransform() const { return m_transform; }

// Name src: TDU PDB; body from 5.1 hkDisplayGeometry.inl.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkTransform& hkDisplayGeometry::getTransform() { return m_transform; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkDisplayGeometryType hkDisplayGeometry::getType() const { return m_type; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkDisplayGeometry::hkDisplayGeometry(hkDisplayGeometryType type)
{ m_geometry = 0; m_type = type; m_transform.setIdentity(); }

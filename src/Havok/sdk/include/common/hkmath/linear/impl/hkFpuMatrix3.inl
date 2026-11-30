// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/impl/hkFpuMatrix3.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkVector4& hkMatrix3::getColumn(int x) { return (&m_col0)[x]; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkVector4& hkMatrix3::getColumn(int x) const { return (&m_col0)[x]; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkMatrix3::operator=(const hkMatrix3& o) { m_col0 = o.m_col0; m_col1 = o.m_col1; m_col2 = o.m_col2; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkMatrix3::setCols(const hkVector4& r0, const hkVector4& r1, const hkVector4& r2) { m_col0 = r0; m_col1 = r1; m_col2 = r2; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkMatrix3::setIdentity()
{ setZero(); hkReal one = 1.0f; getColumn(0)(0) = one; getColumn(1)(1) = one; getColumn(2)(2) = one; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkMatrix3::setZero()
{ getColumn(0).setZero4(); getColumn(1).setZero4(); getColumn(2).setZero4(); }

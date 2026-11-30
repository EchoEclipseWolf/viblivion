// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/basetypes/hkContactPoint.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkContactPoint::setNormal(const hkVector4& n)
{ m_separatingNormal.getQuad() = _mm_shuffle_ps(n.getQuad(), _mm_unpackhi_ps(n.getQuad(), m_separatingNormal.getQuad()), _MM_SHUFFLE(3, 0, 1, 0)); }


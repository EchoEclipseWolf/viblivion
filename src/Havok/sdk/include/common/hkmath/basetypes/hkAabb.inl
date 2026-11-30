// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/basetypes/hkAabb.inl).

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkAabb::hkAabb() {}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkAabb::hkAabb(const hkVector4& min, const hkVector4& max) : m_min(min), m_max(max) {}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBool hkAabb::overlaps(const hkAabb& o) const
{
	int mincomp = o.m_min.compareLessThanEqual4(m_max);
	int maxcomp = m_min.compareLessThanEqual4(o.m_max);
	return ((mincomp & maxcomp) & 7) == 7;
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkBool hkAabb::contains(const hkAabb& other) const
{
	int mincomp = m_min.compareLessThanEqual4(other.m_min);
	int maxcomp = other.m_max.compareLessThanEqual4(m_max);
	return ((mincomp & maxcomp) & HK_VECTOR3_COMPARE_MASK_XYZ) == HK_VECTOR3_COMPARE_MASK_XYZ;
}

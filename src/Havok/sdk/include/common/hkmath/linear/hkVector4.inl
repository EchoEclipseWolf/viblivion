// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkVector4.inl).

#ifdef XENON
/* Xbox 360: lanes where epsilon < |diff| (vcmpgtfp128), xyz or all four */
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HK_FORCE_INLINE hkBool hkVector4::equals3(const hkVector4& v, hkReal epsilon) const
{
	hkVector4 diff; diff.setSub4(*this, v); diff.setAbs4(diff);
	hkVector4 eps; eps.setAll(epsilon);
	return (eps.compareLessThan4(diff) & HK_VECTOR3_COMPARE_MASK_XYZ) == 0;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
HK_FORCE_INLINE hkBool hkVector4::equals4(const hkVector4& v, hkReal epsilon) const
{
	hkVector4 diff; diff.setSub4(*this, v); diff.setAbs4(diff);
	hkVector4 eps; eps.setAll(epsilon);
	return eps.compareLessThan4(diff) == 0;
}
#else
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
HK_FORCE_INLINE hkBool hkVector4::equals3(const hkVector4& v, hkReal epsilon) const
{
	const hkQuadReal diff = _mm_and_ps(_mm_sub_ps(m_quad, v.m_quad), *reinterpret_cast<const hkQuadReal*>(hkVectorAbsMask));
	const hkQuadReal eps = _mm_set_ps1(epsilon);
	return (_mm_movemask_ps(_mm_cmplt_ps(eps, diff)) & 7) == 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
HK_FORCE_INLINE hkBool hkVector4::equals4(const hkVector4& v, hkReal epsilon) const
{
	const hkQuadReal diff = _mm_and_ps(_mm_sub_ps(m_quad, v.m_quad), *reinterpret_cast<const hkQuadReal*>(hkVectorAbsMask));
	const hkQuadReal eps = _mm_set_ps1(epsilon);
	return _mm_movemask_ps(_mm_cmplt_ps(eps, diff)) == 0;
}
#endif

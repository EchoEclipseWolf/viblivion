// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/impl/hkSseVector4.inl).
// hkVector4 bodies. Included by hkMath.h.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkVector4::hkVector4(hkReal a, hkReal b, hkReal c, hkReal d) { set(a, b, c, d); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkVector4::hkVector4(const hkQuadReal& q) { m_quad = q; }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkVector4::hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
#endif
// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::operator=(const hkVector4& v) { m_quad = v.m_quad; }
// Per-component stores in 3.1.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::set(hkReal a, hkReal b, hkReal c, hkReal d) { (*this)(0) = a; (*this)(1) = b; (*this)(2) = c; (*this)(3) = d; }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setAll(hkReal a) { m_quad = _mm_set_ps1(a); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setAll3(hkReal a) { m_quad = _mm_set_ps1(a); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setZero4() { m_quad = _mm_setzero_ps(); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setInt24W(int value) { (reinterpret_cast<hkUint32*>(this))[3] = value | 0x3f000000; }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkVector4::getInt24W() const { return (reinterpret_cast<const hkUint32*>(this))[3] & ~0x3f000000; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::add4(const hkVector4& v) { m_quad = _mm_add_ps(m_quad, v.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::add3clobberW(const hkVector4& v) { m_quad = _mm_add_ps(m_quad, v.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setAdd4(const hkVector4& a, const hkVector4& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::sub4(const hkVector4& v) { m_quad = _mm_sub_ps(m_quad, v.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::sub3clobberW(const hkVector4& v) { m_quad = _mm_sub_ps(m_quad, v.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setSub4(const hkVector4& a, const hkVector4& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::mul4(const hkVector4& v) { m_quad = _mm_mul_ps(m_quad, v.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::mul4(hkSimdRealParameter s) { m_quad = _mm_mul_ps(s.broadcast(), m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setMul4(const hkVector4& a, const hkVector4& b) { m_quad = _mm_mul_ps(a.m_quad, b.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setMul4(hkSimdRealParameter r, const hkVector4& v) { m_quad = _mm_mul_ps(r.broadcast(), v.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::neg3()
{
	static HK_ALIGN16(const hkUint32 negateMask[4]) = { 0x80000000, 0x80000000, 0x80000000, 0x00000000 };
	m_quad = _mm_xor_ps(m_quad, *(const hkQuadReal*)&negateMask);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::zeroElement(int i)
{
	static HK_ALIGN16(const hkUint32 cx[4]) = { 0x00000000, 0xffffffff, 0xffffffff, 0xffffffff };
	static HK_ALIGN16(const hkUint32 cy[4]) = { 0xffffffff, 0x00000000, 0xffffffff, 0xffffffff };
	static HK_ALIGN16(const hkUint32 cz[4]) = { 0xffffffff, 0xffffffff, 0x00000000, 0xffffffff };
	static HK_ALIGN16(const hkUint32 cw[4]) = { 0xffffffff, 0xffffffff, 0xffffffff, 0x00000000 };
	if (i == 0)
	{
		m_quad = _mm_and_ps(m_quad, *(const hkQuadReal*)&cx);
	}
	else if (i == 1)
	{
		m_quad = _mm_and_ps(m_quad, *(const hkQuadReal*)&cy);
	}
	else if (i == 2)
	{
		m_quad = _mm_and_ps(m_quad, *(const hkQuadReal*)&cz);
	}
	else
	{
		m_quad = _mm_and_ps(m_quad, *(const hkQuadReal*)&cw);
	}
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::addMul4(hkSimdRealParameter r, const hkVector4& v) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(r.broadcast(), v.m_quad)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::subMul4(hkSimdRealParameter r, const hkVector4& v) { m_quad = _mm_sub_ps(m_quad, _mm_mul_ps(r.broadcast(), v.m_quad)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setAddMul4(const hkVector4& a, const hkVector4& b, hkSimdRealParameter r) { m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(r.broadcast(), b.m_quad)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setCross(const hkVector4& v0, const hkVector4& v1)
{
	hkQuadReal cross0 = _mm_mul_ps(_mm_shuffle_ps(v0.m_quad, v0.m_quad, _MM_SHUFFLE(3, 0, 2, 1)), _mm_shuffle_ps(v1.m_quad, v1.m_quad, _MM_SHUFFLE(3, 1, 0, 2)));
	hkQuadReal cross1 = _mm_mul_ps(_mm_shuffle_ps(v0.m_quad, v0.m_quad, _MM_SHUFFLE(3, 1, 0, 2)), _mm_shuffle_ps(v1.m_quad, v1.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
	m_quad = _mm_sub_ps(cross0, cross1);
}

// GLOBAL PC1.2.1 0x00A6DFE0 XB1.2.1 0x8205BBB0 PC1.2 0x00A6E2A0 PC1.1 0x00A3B460 PC1.0 0x00A2A7D0 XB1.0 ? hkQuadReal1111. Name src: Havok 3.1
extern __declspec(selectany) const hkQuadReal hkQuadReal1111 = { 1.0f, 1.0f, 1.0f, 1.0f };

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setInterpolate4(const hkVector4& v0, const hkVector4& v1, hkSimdRealParameter tIn)
{
	hkQuadReal t = tIn.broadcast();
	hkQuadReal s = _mm_sub_ps(hkQuadReal1111, t);
	m_quad = _mm_add_ps(_mm_mul_ps(s, v0.m_quad), _mm_mul_ps(t, v1.m_quad));
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkVector4::compareLessThan4(const hkVector4& a) const { return _mm_movemask_ps(_mm_cmplt_ps(m_quad, a.m_quad)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkVector4::compareLessThanEqual4(const hkVector4& a) const { return _mm_movemask_ps(_mm_cmple_ps(m_quad, a.m_quad)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkVector4::compareLessThanZero4() const { return _mm_movemask_ps(_mm_cmplt_ps(m_quad, _mm_setzero_ps())); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setNeg4(const hkVector4& v)
{
	static HK_ALIGN16(const hkUint32 negateMask[4]) = { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };
	m_quad = _mm_xor_ps(v.m_quad, *(const hkQuadReal*)&negateMask);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setAbs4(const hkVector4& v)
{
	m_quad = _mm_and_ps(v.m_quad, *reinterpret_cast<const hkQuadReal*>(hkVectorAbsMask));
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setMin4(const hkVector4& a, const hkVector4& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setMax4(const hkVector4& a, const hkVector4& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setMul3(const hkMatrix3& a, const hkVector4& b)
{
	const hkQuadReal b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
	const hkQuadReal r0 = _mm_mul_ps(a.getColumn(0).m_quad, b0);
	const hkQuadReal b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
	const hkQuadReal r1 = _mm_mul_ps(a.getColumn(1).m_quad, b1);
	const hkQuadReal b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
	const hkQuadReal r2 = _mm_mul_ps(a.getColumn(2).m_quad, b2);
	m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setMul4(const hkMatrix3& r, const hkVector4& v) { _setMul3(r, v); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setRotatedDir(const hkRotation& r, const hkVector4& v) { _setMul3(r, v); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setRotatedInverseDir(const hkRotation& r, const hkVector4& b)
{
	hkQuadReal c0 = r.getColumn(0).m_quad;
	hkQuadReal c1 = r.getColumn(1).m_quad;
	hkQuadReal c2 = r.getColumn(2).m_quad;
	hkQuadReal c3 = r.getColumn(2).m_quad;
	_MM_TRANSPOSE4_PS(c0, c1, c2, c3);
	const hkQuadReal b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
	const hkQuadReal r0 = _mm_mul_ps(c0, b0);
	const hkQuadReal b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
	const hkQuadReal r1 = _mm_mul_ps(c1, b1);
	const hkQuadReal b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
	const hkQuadReal r2 = _mm_mul_ps(c2, b2);
	m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setTransformedPos(const hkTransform& t, const hkVector4& b)
{
	const hkRotation& r = t.getRotation();
	hkQuadReal b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
	hkQuadReal r0 = _mm_mul_ps(r.getColumn(0).m_quad, b0);
	hkQuadReal b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
	hkQuadReal r1 = _mm_mul_ps(r.getColumn(1).m_quad, b1);
	hkQuadReal b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
	hkQuadReal r2 = _mm_mul_ps(r.getColumn(2).m_quad, b2);
	m_quad = _mm_add_ps(_mm_add_ps(r0, r1), _mm_add_ps(r2, t.getTranslation().m_quad));
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setMul4xyz1(const hkTransform& t, const hkVector4& v) { _setTransformedPos(t, v); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setTransformedInversePos(const hkTransform& a, const hkVector4& b)
{
	hkVector4 t0; t0.setSub4(b, a.getTranslation());
	_setRotatedInverseDir(a.getRotation(), t0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::dot3(const hkVector4& a) const
{
	hkQuadReal x2 = _mm_mul_ps(m_quad, a.m_quad);
	hkQuadReal xySum = _mm_add_ss(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)), x2);
	return _mm_add_ss(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2)), xySum);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkReal hkVector4::dot3fpu(const hkVector4& a) const
{
	const hkVector4& t = *this;
	return (t(0) * a(0)) + (t(1) * a(1)) + (t(2) * a(2));
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::dot4(const hkVector4& a) const
{
	hkQuadReal x2 = _mm_mul_ps(m_quad, a.m_quad);
	hkQuadReal sum0 = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 0, 3, 2)), x2);
	hkQuadReal sum1 = _mm_shuffle_ps(sum0, sum0, _MM_SHUFFLE(2, 3, 0, 1));
	return _mm_add_ps(sum0, sum1);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::dot4xyz1(const hkVector4& a) const
{
	hkQuadReal x2 = _mm_mul_ps(m_quad, a.m_quad);
	hkQuadReal xySum = _mm_add_ss(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)), x2);
	hkQuadReal zwSum = _mm_add_ss(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2)), _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(3, 3, 3, 3)));
	return _mm_add_ps(xySum, zwSum);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::horizontalAdd3() const
{
	hkQuadReal xySum = _mm_add_ss(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 1, 1, 1)), m_quad);
	return _mm_add_ss(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(2, 2, 2, 2)), xySum);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::horizontalAdd4() const
{
	hkQuadReal sum0 = _mm_add_ps(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 0, 3, 2)), m_quad);
	hkQuadReal sum1 = _mm_shuffle_ps(sum0, sum0, _MM_SHUFFLE(2, 3, 0, 1));
	return _mm_add_ps(sum0, sum1);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::length3() const { return _mm_sqrt_ss(this->dot3(*this).getQuad()); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::lengthSquared3() const { return this->dot3(*this); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::lengthInverse3() const
{
	const hkQuadReal half = _mm_set_ss(0.5f);
	const hkQuadReal three = _mm_set_ss(3.0f);
	hkQuadReal len2 = this->dot3(*this).getQuad();
	hkQuadReal approx = _mm_rsqrt_ss(len2);
	return _mm_mul_ss(_mm_mul_ss(half, approx), _mm_sub_ss(three, _mm_mul_ss(_mm_mul_ss(len2, approx), approx)));
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::length4() const { return _mm_sqrt_ss(this->dot4(*this).getQuad()); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::lengthSquared4() const { return this->dot4(*this); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::lengthInverse4() const
{
	const hkQuadReal half = _mm_set_ss(0.5f);
	const hkQuadReal three = _mm_set_ss(3.0f);
	hkQuadReal len2 = this->dot4(*this).getQuad();
	hkQuadReal approx = _mm_rsqrt_ss(len2);
	return _mm_mul_ss(_mm_mul_ss(half, approx), _mm_sub_ss(three, _mm_mul_ss(_mm_mul_ss(len2, approx), approx)));
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::normalize3() { hkQuadReal lenInv = lengthInverse3().broadcast(); m_quad = _mm_mul_ps(lenInv, m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::normalizeWithLength3()
{
	const hkQuadReal half = _mm_set_ss(0.5f);
	const hkQuadReal three = _mm_set_ss(3.0f);
	hkQuadReal len2 = this->dot3(*this).getQuad();
	hkQuadReal approx = _mm_rsqrt_ss(len2);
	hkQuadReal lenInv = _mm_mul_ss(_mm_mul_ss(half, approx), _mm_sub_ss(three, _mm_mul_ss(_mm_mul_ss(len2, approx), approx)));
	lenInv = _mm_shuffle_ps(lenInv, lenInv, _MM_SHUFFLE(0, 0, 0, 0));
	m_quad = _mm_mul_ps(lenInv, m_quad);
	return _mm_mul_ss(len2, lenInv);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004D6830 XB1.2.1 ? PC1.2 0x004D6840 PC1.1 0x004CCFE0 PC1.0 0x004CD1A0 XB1.0 ?.
inline
void hkVector4::normalize4() { hkQuadReal lenInv = lengthInverse4().broadcast(); m_quad = _mm_mul_ps(lenInv, m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::normalizeWithLength4()
{
	const hkQuadReal half = _mm_set_ss(0.5f);
	const hkQuadReal three = _mm_set_ss(3.0f);
	hkQuadReal len2 = this->dot4(*this).getQuad();
	hkQuadReal approx = _mm_rsqrt_ss(len2);
	hkQuadReal lenInv = _mm_mul_ss(_mm_mul_ss(half, approx), _mm_sub_ss(three, _mm_mul_ss(_mm_mul_ss(len2, approx), approx)));
	lenInv = _mm_shuffle_ps(lenInv, lenInv, _MM_SHUFFLE(0, 0, 0, 0));
	m_quad = _mm_mul_ps(lenInv, m_quad);
	return _mm_mul_ss(len2, lenInv);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::fastNormalize3()
{
	hkQuadReal len2 = this->dot3(*this).getQuad();
	hkQuadReal approx = _mm_rsqrt_ss(len2);
	m_quad = _mm_mul_ps(m_quad, _mm_shuffle_ps(approx, approx, 0));
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkVector4::getMajorAxis() const
{
	hkVector4 tmp; tmp.setAbs4(*this);
	return tmp(0) < tmp(1) ? (tmp(1) < tmp(2) ? 2 : 1) : (tmp(0) < tmp(2) ? 2 : 0);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::broadcast(int i)
{
	switch (i)
	{
	case 3: m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(3, 3, 3, 3)); break;
	case 2: m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(2, 2, 2, 2)); break;
	case 1: m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 1, 1, 1)); break;
	default: m_quad = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(0, 0, 0, 0)); break;
	}
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setBroadcast(const hkVector4& v, int i)
{
	if (i == 0) m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
	else if (i == 1) m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
	else if (i == 2) m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
	else m_quad = _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(3, 3, 3, 3));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setRotatedDir(const hkQuaternion& quat, const hkVector4& direction)
{
	const hkReal qreal = quat.m_vec(3);
	const hkReal q2minus1 = 2.0f * qreal * qreal - 1.0f;
	hkVector4 ret;
	ret.setMul4(q2minus1, direction);
	hkVector4 imag = quat.m_vec;
	imag(3) = 0.0f;
	const hkReal imagDotDir = imag.dot3(direction) * 2.0f;
	ret.addMul4(imagDotDir, imag);
	hkVector4 imagCrossDir;
	imagCrossDir.setCross(imag, direction);
	ret.addMul4(qreal * 2.0f, imagCrossDir);
	*this = ret;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setRotatedInverseDir(const hkQuaternion& quat, const hkVector4& direction)
{
	const hkReal qreal = quat.m_vec(3);
	const hkReal q2minus1 = qreal * (qreal * 2.0f) - 1.0f;
	hkVector4 imag = quat.m_vec;
	imag(3) = 0.0f;
	const hkReal imagDotDir = imag.dot3(direction) * 2.0f;
	hkVector4 imagCrossDir;
	imagCrossDir.setCross(imag, direction);
	imagCrossDir.mul4(-qreal * 2.0f);
	hkVector4 ret;
	ret.setMul4(q2minus1, direction);
	ret.addMul4(imagDotDir, imag);
	setAdd4(imagCrossDir, ret);
}

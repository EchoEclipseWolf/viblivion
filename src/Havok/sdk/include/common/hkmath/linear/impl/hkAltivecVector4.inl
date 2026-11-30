// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/linear/impl/hkaltivecvector4.inl).
// Havok 3.1.1 Xbox 360 hkVector4 bodies. Included by hkMath.h.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkVector4::hkVector4(hkReal x, hkReal y, hkReal z, hkReal w)
{
	hkQuadRealUnion u;
	u.r[0] = x; u.r[1] = y; u.r[2] = z; u.r[3] = w;
	m_quad = u.q;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkVector4::hkVector4(const hkQuadReal& q) { m_quad = q; }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkVector4::hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
#endif
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::operator=(const hkVector4& v) { m_quad = v.m_quad; }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::set(hkReal x, hkReal y, hkReal z, hkReal w)
{
	hkQuadRealUnion u;
	u.r[0] = x; u.r[1] = y; u.r[2] = z; u.r[3] = w;
	m_quad = u.q;
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setAll(hkReal x) { (*this)(0) = x; m_quad = __vspltw(m_quad, 0); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setAll3(hkReal x) { m_quad = __vspltw(__lvlx(&x, 0), 0); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setZero4() { m_quad = __vxor(m_quad, m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setInt24W(int value) { (reinterpret_cast<hkUint32*>(this))[3] = value | 0x3f000000; }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkVector4::getInt24W() const { return (reinterpret_cast<const hkUint32*>(this))[3] & ~0x3f000000; }

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::add4(const hkVector4& a) { m_quad = __vaddfp(m_quad, a.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::add3clobberW(const hkVector4& a) { m_quad = __vaddfp(m_quad, a.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setAdd4(const hkVector4& a, const hkVector4& b) { m_quad = __vaddfp(a.m_quad, b.m_quad); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::sub4(const hkVector4& a) { m_quad = __vsubfp(m_quad, a.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::sub3clobberW(const hkVector4& a) { m_quad = __vsubfp(m_quad, a.m_quad); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setSub4(const hkVector4& x, const hkVector4& y) { m_quad = __vsubfp(x.m_quad, y.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::mul4(const hkVector4& a) { m_quad = __vmulfp(m_quad, a.m_quad); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::mul4(hkSimdRealParameter s) { m_quad = __vmulfp(m_quad, s.getQuad()); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setMul4(const hkVector4& a, const hkVector4& b) { m_quad = __vmulfp(a.m_quad, b.m_quad); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setMul4(hkSimdRealParameter r, const hkVector4& x) { m_quad = __vmulfp(x.m_quad, r.getQuad()); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::neg3()
{
	static HK_ALIGN16(const hkUint32 negateMask[4]) = { 0x80000000, 0x80000000, 0x80000000, 0x00000000 };
	m_quad = __vxor(m_quad, *(const hkQuadReal*)&negateMask);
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
		m_quad = __vand(m_quad, *(const hkQuadReal*)&cx);
	}
	else if (i == 1)
	{
		m_quad = __vand(m_quad, *(const hkQuadReal*)&cy);
	}
	else if (i == 2)
	{
		m_quad = __vand(m_quad, *(const hkQuadReal*)&cz);
	}
	else
	{
		m_quad = __vand(m_quad, *(const hkQuadReal*)&cw);
	}
}
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::addMul4(hkSimdRealParameter r, const hkVector4& x) { m_quad = __vmaddfp(x.m_quad, r.getQuad(), m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::subMul4(hkSimdRealParameter r, const hkVector4& a) { m_quad = __vsubfp(m_quad, __vmulfp(a.m_quad, r.getQuad())); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setAddMul4(const hkVector4& a, const hkVector4& b, hkSimdRealParameter r) { m_quad = __vmaddfp(b.m_quad, r.getQuad(), a.m_quad); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setCross(const hkVector4& x, const hkVector4& y)
{
	const hkQuadReal cross0 = __vmulfp(__vpermwi(x.m_quad, VPERMWI_CONST(1, 2, 0, 3)), __vpermwi(y.m_quad, VPERMWI_CONST(2, 0, 1, 3)));
	const hkQuadReal cross1 = __vmulfp(__vpermwi(x.m_quad, VPERMWI_CONST(2, 0, 1, 3)), __vpermwi(y.m_quad, VPERMWI_CONST(1, 2, 0, 3)));
	m_quad = __vsubfp(cross0, cross1);
}
extern const hkQuadReal hkQuadReal1111;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setInterpolate4(const hkVector4& a, const hkVector4& b, hkSimdRealParameter t)
{
	const hkQuadReal s = __vsubfp(hkQuadReal1111, t.getQuad());
	m_quad = __vmaddfp(t.getQuad(), b.m_quad, __vmulfp(s, a.m_quad));
}
#define HK_ALTIVEC_LANE_MASK(cmp) \
	hkQuadRealUnion u; u.q = (cmp); \
	const hkUint32* m = reinterpret_cast<const hkUint32*>(u.r); \
	return (m[0] & 1) | (m[1] & 2) | (m[2] & 4) | (m[3] & 8)
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkVector4::compareLessThan4(const hkVector4& a) const { HK_ALTIVEC_LANE_MASK(__vcmpgtfp(a.m_quad, m_quad)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkVector4::compareLessThanEqual4(const hkVector4& a) const { HK_ALTIVEC_LANE_MASK(__vcmpgefp(a.m_quad, m_quad)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE int hkVector4::compareLessThanZero4() const { HK_ALTIVEC_LANE_MASK(__vcmpgtfp(__vzero(), m_quad)); }
#undef HK_ALTIVEC_LANE_MASK
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setNeg4(const hkVector4& a)
{
	static HK_ALIGN16(const hkUint32 negateMask[4]) = { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };
	m_quad = __vxor(a.m_quad, *(const hkQuadReal*)&negateMask);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setAbs4(const hkVector4& a)
{
	m_quad = __vand(a.m_quad, *reinterpret_cast<const hkQuadReal*>(hkVectorAbsMask));
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setMin4(const hkVector4& a, const hkVector4& b) { m_quad = __vminfp(a.m_quad, b.m_quad); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setMax4(const hkVector4& a, const hkVector4& b) { m_quad = __vmaxfp(a.m_quad, b.m_quad); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setMul3(const hkMatrix3& a, const hkVector4& b)
{
	const hkQuadReal b0 = __vspltw(b.m_quad, 0);
	const hkQuadReal b1 = __vspltw(b.m_quad, 1);
	const hkQuadReal b2 = __vspltw(b.m_quad, 2);
	const hkQuadReal r0 = __vmulfp(a.getColumn(0).m_quad, b0);
	const hkQuadReal r1 = __vmaddfp(a.getColumn(1).m_quad, b1, r0);
	m_quad = __vmaddfp(a.getColumn(2).m_quad, b2, r1);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setMul4(const hkMatrix3& r, const hkVector4& v) { _setMul3(r, v); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setRotatedDir(const hkRotation& r, const hkVector4& v) { _setMul3(r, v); }
// Three vmsum3fp128 dots, merged (x, z) and (y, 0) then interleaved: w is zero.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setRotatedInverseDir(const hkRotation& r, const hkVector4& b)
{
	const hkQuadReal x = __vmsum3fp(r.getColumn(0).m_quad, b.m_quad);
	const hkQuadReal y = __vmsum3fp(r.getColumn(1).m_quad, b.m_quad);
	const hkQuadReal z = __vmsum3fp(r.getColumn(2).m_quad, b.m_quad);
	const hkQuadReal xz = __vmrghw(x, z);
	const hkQuadReal y0 = __vmrghw(y, hkVector4::getZero().m_quad);
	m_quad = __vmrghw(xz, y0);
}
// Rotate, store, then add the translation.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::_setTransformedPos(const hkTransform& t, const hkVector4& b)
{
	_setMul3(t.getRotation(), b);
	add4(t.getTranslation());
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

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::dot3(const hkVector4& x) const { return hkSimdReal(__vmsum3fp(m_quad, x.m_quad)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkReal hkVector4::dot3fpu(const hkVector4& a) const
{
	const hkVector4& t = *this;
	return (t(0) * a(0)) + (t(1) * a(1)) + (t(2) * a(2));
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::dot4(const hkVector4& a) const { return hkSimdReal(__vmsum4fp(m_quad, a.m_quad)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::dot4xyz1(const hkVector4& a) const { return hkSimdReal(__vaddfp(__vspltw(m_quad, 3), __vmsum3fp(m_quad, a.m_quad))); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::horizontalAdd3() const { return hkSimdReal(__vmsum3fp(m_quad, hkQuadReal1111)); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::horizontalAdd4() const { return hkSimdReal(__vmsum4fp(m_quad, hkQuadReal1111)); }
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::length3() const
{
	hkQuadRealUnion u;
	u.q = __vmsum3fp(m_quad, m_quad);
	const hkReal len = hkMath::sqrt(u.r[0]);
	return hkSimdReal(len);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::lengthSquared3() const { return this->dot3(*this); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::lengthInverse3() const
{
	hkQuadRealUnion u;
	u.q = __vmsum3fp(m_quad, m_quad);
	const hkReal lenInv = hkMath::sqrtInverse(u.r[0]);
	return hkSimdReal(lenInv);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::length4() const
{
	hkQuadRealUnion u;
	u.q = __vmsum4fp(m_quad, m_quad);
	const hkReal len = hkMath::sqrt(u.r[0]);
	return hkSimdReal(len);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::lengthSquared4() const { return this->dot4(*this); }
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::lengthInverse4() const
{
	hkQuadRealUnion u;
	u.q = __vmsum4fp(m_quad, m_quad);
	const hkReal lenInv = hkMath::sqrtInverse(u.r[0]);
	return hkSimdReal(lenInv);
}
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::normalize3()
{
	hkQuadRealUnion u;
	u.q = __vmsum3fp(m_quad, m_quad);
	hkQuadRealUnion v;
	v.r[0] = hkMath::sqrtInverse(u.r[0]);
	v.q = __vspltw(v.q, 0);
	m_quad = __vmulfp(m_quad, v.q);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::normalizeWithLength3()
{
	hkQuadRealUnion u;
	u.q = __vmsum3fp(m_quad, m_quad);
	const hkReal len = hkMath::sqrt(u.r[0]);
	u.r[0] = 1.0f / len;
	m_quad = __vmulfp(m_quad, __vspltw(u.q, 0));
	return hkSimdReal(len);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void hkVector4::normalize4()
{
	hkQuadRealUnion u;
	u.q = __vmsum4fp(m_quad, m_quad);
	u.r[0] = hkMath::sqrtInverse(u.r[0]);
	m_quad = __vmulfp(m_quad, __vspltw(u.q, 0));
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkSimdReal hkVector4::normalizeWithLength4()
{
	hkQuadRealUnion u;
	u.q = __vmsum4fp(m_quad, m_quad);
	const hkReal len = hkMath::sqrt(u.r[0]);
	u.r[0] = 1.0f / len;
	m_quad = __vmulfp(m_quad, __vspltw(u.q, 0));
	return hkSimdReal(len);
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::fastNormalize3() { m_quad = __vmulfp(m_quad, __vrsqrtefp(__vmsum3fp(m_quad, m_quad))); }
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
	case 3: m_quad = __vspltw(m_quad, 3); break;
	case 2: m_quad = __vspltw(m_quad, 2); break;
	case 1: m_quad = __vspltw(m_quad, 1); break;
	default: m_quad = __vspltw(m_quad, 0); break;
	}
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setBroadcast(const hkVector4& v, int i)
{
	if (i == 0) m_quad = __vspltw(v.m_quad, 0);
	else if (i == 1) m_quad = __vspltw(v.m_quad, 1);
	else if (i == 2) m_quad = __vspltw(v.m_quad, 2);
	else m_quad = __vspltw(v.m_quad, 3);
}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkVector4::setRotatedDir(const hkQuaternion& q, const hkVector4& v)
{
	const hkReal qreal = q.m_vec(3);
	const hkReal q2minus1 = qreal * qreal * 2.0f - 1.0f;
	hkVector4 ret;
	ret.setMul4(q2minus1, v);
	hkVector4 imag = q.m_vec;
	imag(3) = 0.0f;
	const hkReal imagDotDir = imag.dot3(v);
	ret.addMul4(imagDotDir * 2.0f, imag);
	hkVector4 imagCrossDir;
	imagCrossDir.setCross(imag, v);
	ret.addMul4(qreal * 2.0f, imagCrossDir);
	*this = ret;
}

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/impl/hkFpuQuaternion.inl).

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkQuaternion::hkQuaternion() {}

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkQuaternion::hkQuaternion(hkReal x, hkReal y, hkReal z, hkReal w) { m_vec.set(x, y, z, w); }

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkQuaternion::hkQuaternion(const hkQuaternion& q) { m_vec = q.m_vec; }

// Name src: TDU PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkQuaternion::hkQuaternion(const hkRotation& r) { set(r); }

// Name src: TDU PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE hkQuaternion::hkQuaternion(const hkVector4& axis, hkReal angle) { setAxisAngle(axis, angle); }
#endif

// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkQuaternion::set(hkReal x, hkReal y, hkReal z, hkReal w) { m_vec.set(x, y, z, w); }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkQuaternion::setIdentity() { m_vec.setZero4(); m_vec(3) = 1.0f; }

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkQuaternion::setInverse(const hkQuaternion& q)
{
	m_vec.setNeg4(q.m_vec);
	m_vec(3) = q.m_vec(3);
}
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00889470 XB1.2.1 ? PC1.2 0x006E18A0 PC1.1 0x006F41F0 PC1.0 0x006F4410 XB1.0 ?.
inline void hkQuaternion::setMul(const hkQuaternion& q0, const hkQuaternion& q1)
{
	hkVector4 vec;
	vec.setCross(q0.getImag(), q1.getImag());
	vec.addMul4(q0.m_vec.getSimdAt(3), q1.getImag());
	vec.addMul4(q1.m_vec.getSimdAt(3), q0.getImag());

	hkReal real = q0.getReal() * q1.getReal() - hkReal(q0.m_vec.dot3(q1.m_vec));
	m_vec = vec;
	m_vec(3) = real;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A2B40 XB1.2.1 ? PC1.2 0x006FAF90 PC1.1 0x00734B10 PC1.0 0x00734CC0 XB1.0 ?.
inline void hkQuaternion::setMulInverse(const hkQuaternion& q0, const hkQuaternion& q1)
{
	m_vec.setCross(q1.getImag(), q0.getImag());
	m_vec.subMul4(q0.m_vec.getSimdAt(3), q1.getImag());
	m_vec.addMul4(q1.m_vec.getSimdAt(3), q0.getImag());
	m_vec(3) = q0.m_vec.dot4(q1.m_vec);
}

// hkQuaternion.inl.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void hkQuaternion::normalize()
{
	m_vec.mul4(m_vec.lengthInverse4());
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A2C70 XB1.2.1 ? PC1.2 0x006FB0C0 PC1.1 0x00734C10 PC1.0 0x00734DC0 XB1.0 ?.
inline void hkQuaternion::getAxis(hkVector4& axis) const
{
    axis = m_vec;
    axis.normalize3();
    if (m_vec(3) < 0.0f)
    {
        axis.setNeg4(axis);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008A2C00 XB1.2.1 ? PC1.2 0x006FB050 PC1.1 0x00734BC0 PC1.0 0x00734D70 XB1.0 ?.
inline hkReal hkQuaternion::getAngle() const
{
    hkReal angle = hkMath::fabs(m_vec(3));
    angle = hkMath::acos(angle);
    angle *= 2.0f;
    return angle;
}

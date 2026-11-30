// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkQuaternion.h).
#ifndef HK_MATH_QUATERNION_H
#define HK_MATH_QUATERNION_H
#include <hkmath/linear/hkVector4.h>
class hkRotation;
HK_CLASSALIGN16(class) hkQuaternion
{
public:
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
	HK_FORCE_INLINE hkQuaternion();
	HK_FORCE_INLINE hkQuaternion(hkReal x, hkReal y, hkReal z, hkReal w);
	HK_FORCE_INLINE hkQuaternion(const hkQuaternion& q);
	HK_FORCE_INLINE hkQuaternion(const hkRotation& r);
	HK_FORCE_INLINE hkQuaternion(const hkVector4& axis, hkReal angle);
#endif
	// Name src: EXE.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void operator=(const hkQuaternion& q) { m_vec = q.m_vec; }
	HK_FORCE_INLINE void set(hkReal x, hkReal y, hkReal z, hkReal w);
	void set(const hkRotation& r);
	HK_FORCE_INLINE void setIdentity();
	static const hkQuaternion& getIdentity();
	void setInverse(const hkQuaternion& q);
	HK_FORCE_INLINE void normalize();
	void setMul(const hkQuaternion& a, const hkQuaternion& b);
	void setMul(const hkSimdReal& r, const hkQuaternion& q);
	void setMulInverse(const hkQuaternion& a, const hkQuaternion& b);
	void setAxisAngle(const hkVector4& axis, hkReal angle);
	void setSlerp(const hkQuaternion& q0, const hkQuaternion& q1, hkReal t);
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setReal(hkReal r) { m_vec(3) = r; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal getReal() const { return m_vec(3); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifdef XENON
	HK_FORCE_INLINE void setImag(const hkVector4& i) { m_vec.getQuad() = __vrlimi(m_vec.getQuad(), i.getQuad(), 0xE, 0); }
#else
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	HK_FORCE_INLINE void setImag(const hkVector4& i) { m_vec.getQuad() = _mm_shuffle_ps(i.getQuad(), _mm_unpackhi_ps(i.getQuad(), m_vec.getQuad()), _MM_SHUFFLE(3, 0, 1, 0)); }
#endif
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkVector4& getImag() const { return m_vec; }
	hkReal getAngle() const;
	void getAxis(hkVector4& axis) const;
	HK_FORCE_INLINE hkReal& operator()(int i) { return m_vec(i); }
	HK_FORCE_INLINE const hkReal& operator()(int i) const { return m_vec(i); }
	hkBool isOk() const;
	hkVector4 m_vec;
public:
	void addMul(const hkSimdReal&, const hkQuaternion&);
public:
	void mul(const hkQuaternion&);
public:
	void estimateAngleTo(const hkQuaternion&, hkVector4&) const;
public:
	void removeAxisComponent(const hkVector4&);
public:
	void decomposeAxisRest(const hkVector4&, hkReal&, hkQuaternion&) const;
public:
	void decomposeRestAxis(const hkVector4&, hkQuaternion&, hkReal&) const;
};

extern const hkQuaternion hkQuaternionIdentity;

#endif

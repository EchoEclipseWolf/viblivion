// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkTransform.h).
#ifndef HK_MATH_TRANSFORM_H
#define HK_MATH_TRANSFORM_H
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkRotation.h>
extern HK_ALIGN16( hkReal hkTransformIdentity[] );
HK_CLASSALIGN16(class) hkTransform
{
public:
	HK_FORCE_INLINE hkTransform();
	HK_FORCE_INLINE hkTransform(const hkTransform& t);
	HK_FORCE_INLINE hkTransform(const hkRotation& r, const hkVector4& t);
	HK_FORCE_INLINE hkTransform(const hkQuaternion& q, const hkVector4& t);
	// Name src: EXE.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	inline hkTransform& operator=(const hkTransform& t) { m_rotation = t.m_rotation; m_translation = t.m_translation; return *this; }
	HK_FORCE_INLINE hkReal& operator()(int r, int c) { return c == 3 ? m_translation(r) : m_rotation(r, c); }
	HK_FORCE_INLINE const hkReal& operator()(int r, int c) const { return c == 3 ? m_translation(r) : m_rotation(r, c); }
	HK_FORCE_INLINE void set(const hkQuaternion& q, const hkVector4& t);
	HK_FORCE_INLINE void setIdentity();
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE const hkTransform& getIdentity() { return reinterpret_cast<const hkTransform&>(hkTransformIdentity); }
	hkBool isApproximatelyEqual(const hkTransform& t, hkReal zero = 1e-6f) const;
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkVector4& getTranslation() const { return m_translation; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkVector4& getTranslation() { return m_translation; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setTranslation(const hkVector4& t) { m_translation = t; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkRotation& getRotation() const { return m_rotation; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkRotation& getRotation() { return m_rotation; }
	HK_FORCE_INLINE void setRotation(const hkRotation& r);
	HK_FORCE_INLINE void setRotation(const hkQuaternion& q);
	void setInverse(const hkTransform& t);
	void setMul(const hkTransform& a, const hkTransform& b);
	void setMulInverseMul(const hkTransform& a, const hkTransform& b);
	void setMulEq(const hkTransform& b);
	void get4x4ColumnMajor(hkReal* p) const;
	void set4x4ColumnMajor(const hkReal* p);
	void setRows4(const hkVector4& r0, const hkVector4& r1, const hkVector4& r2, const hkVector4& r3);
	void setMulMulInverse(const hkTransform& a, const hkTransform& b);
	hkBool isOk() const;
	hkBool isOrthonormal() const;
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkVector4& getColumn(int i) const { return m_rotation.getColumn(i); }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkVector4& getColumn(int i) { return m_rotation.getColumn(i); }
private:
	hkRotation m_rotation;
	hkVector4 m_translation;
};
#include <hkmath/linear/hkTransform.inl>

#endif

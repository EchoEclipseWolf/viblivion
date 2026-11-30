// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkMatrix3.h).
#ifndef HK_MATH_MATRIX3_H
#define HK_MATH_MATRIX3_H
#include <hkmath/linear/hkVector4.h>
class hkRotation;
HK_CLASSALIGN16(class) hkMatrix3
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkMatrix3() {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkMatrix3(const hkMatrix3& o) { m_col0 = o.m_col0; m_col1 = o.m_col1; m_col2 = o.m_col2; }
	HK_FORCE_INLINE void operator=(const hkMatrix3& o);
	HK_FORCE_INLINE hkVector4& getColumn(int i);
	HK_FORCE_INLINE const hkVector4& getColumn(int i) const;
	HK_FORCE_INLINE hkReal& operator()(int r, int c) { return (&m_col0)[c](r); }
	HK_FORCE_INLINE const hkReal& operator()(int r, int c) const { return (&m_col0)[c](r); }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void getRow(int row, hkVector4& r) const { r.set(m_col0(row), m_col1(row), m_col2(row)); }
	HK_FORCE_INLINE void setCols(const hkVector4& c0, const hkVector4& c1, const hkVector4& c2);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setRows(const hkVector4& r0, const hkVector4& r1, const hkVector4& r2)
	{
		m_col0.set(r0(0), r1(0), r2(0), 0.0f);
		m_col1.set(r0(1), r1(1), r2(1), 0.0f);
		m_col2.set(r0(2), r1(2), r2(2), 0.0f);
	}
	HK_FORCE_INLINE void setZero();
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setDiagonal(hkReal m00, hkReal m11, hkReal m22)
	{
		m_col0.setZero4();
		m_col1.setZero4();
		m_col2.setZero4();
		m_col0(0) = m00;
		m_col1(1) = m11;
		m_col2(2) = m22;
	}
	HK_FORCE_INLINE void setIdentity();
	hkBool isApproximatelyEqual(const hkMatrix3& m, hkReal zero = 1e-6f) const;
	void setCrossSkewSymmetric(const hkVector4& r);
	hkResult invert(hkReal epsilon);
	void invertSymmetric();
	void transpose();
	void setTranspose(const hkMatrix3& s);
	void setMul(const hkSimdReal& scale, const hkMatrix3& a);
	void setMul(const hkMatrix3& a, const hkMatrix3& b);
	void setMulInverse(const hkMatrix3& a, const hkRotation& b);
	void changeBasis(const hkRotation& r);
	void add(const hkMatrix3& a);
	void sub(const hkMatrix3& a);
	void mul(const hkSimdReal& scale);
	void mul(const hkMatrix3& a);
	hkBool isOk() const;
protected:
	hkVector4 m_col0;
	hkVector4 m_col1;
	hkVector4 m_col2;
public:
	void getRows(hkVector4&, hkVector4&, hkVector4&) const;
public:
	void getCols(hkVector4&, hkVector4&, hkVector4&) const;
};
#include <hkmath/linear/impl/hkFpuMatrix3.inl>

#endif

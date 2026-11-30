// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkVector4.h).
#ifndef HK_MATH_VECTOR4_H
#define HK_MATH_VECTOR4_H

#include <hkbase/types/hkBaseTypes.h>

// GLOBAL PC1.2.1 0x00A372D0 XB1.2.1 0x820888B0 PC1.2 0x00A37340 PC1.1 0x00A03C10 PC1.0 0x009F2E80 XB1.0 ? hkVectorAbsMask. Name src: Havok 3.1
extern "C" __declspec(selectany) HK_ALIGN16( const hkUint32 hkVectorAbsMask[4] ) = { 0x7fffffff, 0x7fffffff, 0x7fffffff, 0x7fffffff };

class hkMatrix3;
class hkRotation;
class hkTransform;
class hkQuaternion;
class hkQsTransform;

#ifdef XENON
#include <hkmath/impl/hkAltivecMathTypes.inl>
#else
#include <hkmath/impl/hkSseMathTypes.inl>
#endif

// Name and values src: OR PDB.
// Type location src: inferred.
enum hkVector4CompareMask
{
	HK_VECTOR3_COMPARE_MASK_NONE = 0,
	HK_VECTOR3_COMPARE_MASK_X = 1,
	HK_VECTOR3_COMPARE_MASK_Y = 2,
	HK_VECTOR3_COMPARE_MASK_XY = 3,
	HK_VECTOR3_COMPARE_MASK_Z = 4,
	HK_VECTOR3_COMPARE_MASK_XZ = 5,
	HK_VECTOR3_COMPARE_MASK_YZ = 6,
	HK_VECTOR3_COMPARE_MASK_XYZ = 7,
	HK_VECTOR3_COMPARE_MASK_W = 8,
	HK_VECTOR3_COMPARE_MASK_XW = 9,
	HK_VECTOR3_COMPARE_MASK_YW = 10,
	HK_VECTOR3_COMPARE_MASK_XYW = 11,
	HK_VECTOR3_COMPARE_MASK_ZW = 12,
	HK_VECTOR3_COMPARE_MASK_XZW = 13,
	HK_VECTOR3_COMPARE_MASK_YZW = 14,
	HK_VECTOR3_COMPARE_MASK_XYZW = 15
};

HK_CLASSALIGN16(class) hkVector4
{
public:
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkVector4() {}
	HK_FORCE_INLINE hkVector4(hkReal x, hkReal y, hkReal z, hkReal w = 0);
	HK_FORCE_INLINE hkVector4(const hkQuadReal& q);
	HK_FORCE_INLINE hkVector4(const hkVector4& v);
#endif
	HK_FORCE_INLINE void operator=(const hkVector4& v);
	HK_FORCE_INLINE void set(hkReal x, hkReal y, hkReal z, hkReal w = 0);
	HK_FORCE_INLINE void setAll(hkReal x);
	HK_FORCE_INLINE void setAll3(hkReal x);
	HK_FORCE_INLINE void setZero4();
	HK_FORCE_INLINE void setInt24W(int value);
	HK_FORCE_INLINE int getInt24W() const;

	HK_FORCE_INLINE void add4(const hkVector4& a);
	HK_FORCE_INLINE void add3clobberW(const hkVector4& a);
	HK_FORCE_INLINE void setAdd4(const hkVector4& a, const hkVector4& b);
	HK_FORCE_INLINE void sub4(const hkVector4& a);
	HK_FORCE_INLINE void sub3clobberW(const hkVector4& a);
	HK_FORCE_INLINE void setSub4(const hkVector4& a, const hkVector4& b);
	HK_FORCE_INLINE void mul4(hkSimdRealParameter a);
	HK_FORCE_INLINE void mul4(const hkVector4& a);
	HK_FORCE_INLINE void setMul4(hkSimdRealParameter r, const hkVector4& a);
	HK_FORCE_INLINE void setMul4(const hkVector4& a, const hkVector4& b);
	HK_FORCE_INLINE void neg3();
	HK_FORCE_INLINE void addMul4(hkSimdRealParameter r, const hkVector4& a);
	HK_FORCE_INLINE void subMul4(hkSimdRealParameter r, const hkVector4& a);
	HK_FORCE_INLINE void setAddMul4(const hkVector4& a, const hkVector4& b, hkSimdRealParameter r);
	HK_FORCE_INLINE void setCross(const hkVector4& a, const hkVector4& b);
	HK_FORCE_INLINE void setInterpolate4(const hkVector4& a, const hkVector4& b, hkSimdRealParameter t);
	HK_FORCE_INLINE hkBool equals3(const hkVector4& a, hkReal epsilon = 1e-3f) const;
	HK_FORCE_INLINE hkBool equals4(const hkVector4& a, hkReal epsilon = 1e-3f) const;
	hkBool isNormalized3(hkReal epsilon = 1e-3f) const;
	HK_FORCE_INLINE int compareLessThan4(const hkVector4& a) const;
	HK_FORCE_INLINE int compareLessThanEqual4(const hkVector4& a) const;
	HK_FORCE_INLINE int compareLessThanZero4() const;
	HK_FORCE_INLINE void setNeg4(const hkVector4& a);
	HK_FORCE_INLINE void setAbs4(const hkVector4& a);
	HK_FORCE_INLINE void setMin4(const hkVector4& a, const hkVector4& b);
	HK_FORCE_INLINE void setMax4(const hkVector4& a, const hkVector4& b);

	void setMul3(const hkMatrix3& a, const hkVector4& b);
	void setRotatedDir(const hkQuaternion& q, const hkVector4& v);
	void setRotatedDir(const hkRotation& r, const hkVector4& v);
	void setRotatedInverseDir(const hkQuaternion& q, const hkVector4& v);
	void setRotatedInverseDir(const hkRotation& r, const hkVector4& v);
	void setTransformedPos(const hkQsTransform& t, const hkVector4& v);
	void setTransformedPos(const hkTransform& t, const hkVector4& v);
	void setTransformedInversePos(const hkQsTransform& t, const hkVector4& v);
	void setTransformedInversePos(const hkTransform& t, const hkVector4& v);
	HK_FORCE_INLINE void _setMul3(const hkMatrix3& a, const hkVector4& b);
	HK_FORCE_INLINE void _setMul4(const hkMatrix3& a, const hkVector4& b);
	HK_FORCE_INLINE void _setMul4xyz1(const hkTransform& t, const hkVector4& v);
	HK_FORCE_INLINE void _setRotatedDir(const hkRotation& r, const hkVector4& v);
	HK_FORCE_INLINE void _setRotatedInverseDir(const hkRotation& r, const hkVector4& v);
	HK_FORCE_INLINE void _setTransformedPos(const hkTransform& t, const hkVector4& v);
	HK_FORCE_INLINE void _setTransformedPos(const hkQsTransform& t, const hkVector4& v);
	HK_FORCE_INLINE void _setTransformedInversePos(const hkTransform& t, const hkVector4& v);
	HK_FORCE_INLINE void _setTransformedInversePos(const hkQsTransform& t, const hkVector4& v);

	HK_FORCE_INLINE hkSimdReal dot3(const hkVector4& a) const;
	HK_FORCE_INLINE hkReal dot3fpu(const hkVector4& a) const;
	HK_FORCE_INLINE hkSimdReal dot4(const hkVector4& a) const;
	HK_FORCE_INLINE hkSimdReal dot4xyz1(const hkVector4& a) const;
	HK_FORCE_INLINE hkSimdReal horizontalAdd3() const;
	HK_FORCE_INLINE hkSimdReal horizontalAdd4() const;
	HK_FORCE_INLINE hkSimdReal length3() const;
	HK_FORCE_INLINE hkSimdReal lengthSquared3() const;
	HK_FORCE_INLINE hkSimdReal lengthInverse3() const;
	HK_FORCE_INLINE hkSimdReal length4() const;
	HK_FORCE_INLINE hkSimdReal lengthSquared4() const;
	HK_FORCE_INLINE hkSimdReal lengthInverse4() const;
	HK_FORCE_INLINE void normalize3();
	HK_FORCE_INLINE hkSimdReal normalizeWithLength3();
	inline void normalize4();
	HK_FORCE_INLINE hkSimdReal normalizeWithLength4();
	HK_FORCE_INLINE void fastNormalize3();
	HK_FORCE_INLINE int getMajorAxis() const;

	HK_FORCE_INLINE hkReal& operator()(int i) { return reinterpret_cast<hkReal*>(&m_quad)[i]; }
	HK_FORCE_INLINE const hkReal& operator()(int i) const { return reinterpret_cast<const hkReal*>(&m_quad)[i]; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifdef XENON
	HK_FORCE_INLINE hkSimdReal getSimdAt(int i) const
	{
		switch (i)
		{
		case 3: return hkSimdReal(__vspltw(m_quad, 3));
		case 2: return hkSimdReal(__vspltw(m_quad, 2));
		case 1: return hkSimdReal(__vspltw(m_quad, 1));
		default: return hkSimdReal(__vspltw(m_quad, 0));
		}
	}
#else
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	HK_FORCE_INLINE hkSimdReal getSimdAt(int i) const
	{
		switch (i)
		{
		case 3: return hkSimdReal(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(3, 3, 3, 3)));
		case 2: return hkSimdReal(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(2, 2, 2, 2)));
		case 1: return hkSimdReal(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 1, 1, 1)));
		default: return hkSimdReal(m_quad);
		}
	}
#endif
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkQuadReal& getQuad() { return m_quad; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkQuadReal& getQuad() const { return m_quad; }
	HK_FORCE_INLINE void broadcast(int i);
	HK_FORCE_INLINE void setBroadcast(const hkVector4& v, int i);
	// Name src: TDU PDB; body: 5.1 hkSseVector4.inl.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void setBroadcast3clobberW(const hkVector4& v, int i) { setBroadcast(v, i); }
	// Name src: TDU PDB; body: 5.1 hkSseVector4.inl.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
#ifdef XENON
	HK_FORCE_INLINE void storeUncached(void* dest) { __stvx(m_quad, dest, 0); }
#else
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	HK_FORCE_INLINE void storeUncached(void* dest) { _mm_stream_ps(reinterpret_cast<float*>(dest), m_quad); }
#endif

	static HK_FORCE_INLINE const hkVector4& getZero();

private:
	hkQuadReal m_quad;
public:
	hkSimdReal fastNormalizeWithLength3();
public:
	hkBool isOk3() const;
public:
	hkBool isOk4() const;
public:
	hkBool isNormalized4(hkReal) const;
public:
	HK_FORCE_INLINE void zeroElement(int i);
};
typedef const hkVector4& hkVector4Parameter;
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
extern const hkVector4 hkVector4Zero;
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE const hkVector4& hkVector4::getZero() { return hkVector4Zero; }

#endif

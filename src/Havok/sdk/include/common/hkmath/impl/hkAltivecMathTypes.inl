// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/impl/hkaltivecmathtypes.inl).
// Havok 3.1.1 Xbox 360 math types.

// Type location src: inferred.
union hkQuadRealUnion
{
public:
    float r[4];  // +0x0. Name src: TDU PDB
    __vector4 q;  // +0x0. Name src: TDU PDB
};


// Type location src: inferred.
class hkSimdReal
{
public:
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSimdReal() {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSimdReal(const __vector4& x) : m_real(x) {}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSimdReal(const hkReal& x) { m_real = __vspltw(__lvlx(&x, 0), 0); }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE operator hkReal() const { hkReal s; __stvewx(m_real, &s, 0); return s; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkQuadReal broadcast() const { return m_real; }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const __vector4& getQuad() const { return m_real; }
private:
	__vector4 m_real;  // Name src: OR PDB
};
typedef const hkSimdReal& hkSimdRealParameter;

#include <math.h>

namespace hkMath
{
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal sqrt(hkReal r) { return __fsqrts(r); }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal sqrtInverse(hkReal r) { return 1.0f / __fsqrts(r); }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE int hkToIntFast(hkReal r) { return static_cast<int>(r); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal fabs(hkReal r) { return static_cast<hkReal>(::fabs(r)); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal sin(hkReal r) { return static_cast<hkReal>(::sin(r)); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal cos(hkReal r) { return static_cast<hkReal>(::cos(r)); }
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	inline hkReal acos(hkReal r)
	{
		if (::fabs(r) >= 1.0f)
		{
			hkReal res = r > 0.0f ? 0.0f : HK_REAL_PI;
			return res;
		}
		return static_cast<hkReal>(::acos(r));
	}
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE int isNegative(hkSimdReal r0) { return hkReal(r0) < 0.0f; }
}

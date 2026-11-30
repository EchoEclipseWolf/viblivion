// File src: inferred.
#ifndef HK_MATH_SIMD_REAL_OPERATORS_INL
#define HK_MATH_SIMD_REAL_OPERATORS_INL

#include <hkmath/linear/hkVector4.h>

#ifdef XENON
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline const hkSimdReal HK_CALL operator+(hkSimdReal r, hkSimdReal s)
{
	return __vaddfp(r.getQuad(), s.getQuad());
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline const hkSimdReal HK_CALL operator-(hkSimdReal r, hkSimdReal s)
{
	return __vsubfp(r.getQuad(), s.getQuad());
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
inline const hkSimdReal HK_CALL operator/(hkSimdReal r, hkSimdReal s)
{
	return __vmulfp(r.getQuad(), __vrefp(s.getQuad()));
}
#else
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
inline hkSimdReal HK_CALL operator+(hkSimdRealParameter r, hkSimdRealParameter s)
{
	return _mm_add_ss(r.getQuad(), s.getQuad());
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
inline hkSimdReal HK_CALL operator-(hkSimdRealParameter r, hkSimdRealParameter s)
{
	return _mm_sub_ss(r.getQuad(), s.getQuad());
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
inline hkSimdReal HK_CALL operator/(hkSimdRealParameter r, hkSimdRealParameter s)
{
	return _mm_div_ss(r.getQuad(), s.getQuad());
}
#endif

#endif

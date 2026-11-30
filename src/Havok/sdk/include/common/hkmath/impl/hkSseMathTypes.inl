// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/impl/hkSseMathTypes.inl).

// hkQuadRealUnion: formerly the inferred hkmath/hkQuadRealUnion.h; Havok declares it with the SSE math types.
// Type location src: inferred.
union hkQuadRealUnion
{
public:
    float r[4];  // +0x0. Name src: TDU PDB
    __m128 q;  // +0x0. Name src: TDU PDB
};


// Type location src: inferred.
class hkSimdReal
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkSimdReal() {}  // Name src: TDU PDB.
	HK_FORCE_INLINE hkSimdReal(const hkQuadReal& x) : m_real(x) {}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	inline hkSimdReal(hkReal x) { m_real = _mm_set_ss(x); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE operator hkReal() const { hkReal s; _mm_store_ss(&s, m_real); return s; }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkQuadReal broadcast() const { return _mm_shuffle_ps(m_real, m_real, 0); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE const hkQuadReal& getQuad() const { return m_real; }
private:
	hkQuadReal m_real;  // Name src: OR PDB
};
typedef const hkSimdReal& hkSimdRealParameter;

#include <math.h>

namespace hkMath
{
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal sqrt(hkReal r) { return ::sqrtf(r); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal fabs(hkReal r) { return ::fabsf(r); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal sin(hkReal r) { return static_cast<hkReal>(::sin(r)); }
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkReal cos(hkReal r) { return static_cast<hkReal>(::cos(r)); }
	// Name src: OR PDB. Args src: FNV PDB.
	// FUNCTION PC1.2.1 0x008A2AF0 XB1.2.1 0x827ABE90 PC1.2 0x006FAF40 PC1.1 0x00734AD0 PC1.0 0x00734C80 XB1.0 ?.
	inline hkReal HK_CALL acos(hkReal r)
	{
		if (::fabs(r) >= 1.0f)
		{
			hkReal res = r > 0.0f ? 0.0f : HK_REAL_PI;
			return res;
		}
		return ::acosf(r);
	}
	// Name src: TDU PDB; body and x86 const& parameter from 5.1 hkSseMathTypes.inl (MASK_X = 1); TDU is the Xbox 360 build, which passes it by value.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE int HK_CALL isNegative(hkSimdRealParameter r0) { return _mm_movemask_ps(r0.getQuad()) & 1; }
}

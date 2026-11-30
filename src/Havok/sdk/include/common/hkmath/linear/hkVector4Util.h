// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkVector4Util.h).
#ifndef HK_MATH_VECTOR4UTIL_H
#define HK_MATH_VECTOR4UTIL_H

#include <hkbase/hkBase.h>
#include <hkmath/hkMath.h>
#include <hkmath/linear/hkMatrix3.h>
#include <hkmath/linear/hkTransform.h>


/* a namespace in 3.1 (getFloatToInt16FloorCorrection mangles as ?...@hkVector4Util@@YAMXZ) */
// hkIntUnion64: formerly the inferred hkmath/vector/hkIntUnion64.h; hkVector4Util's int conversion helpers use it.
// Type location src: inferred.
union hkIntUnion64
{
public:
    __int64 i64;  // +0x0. Name src: OR PDB
    unsigned __int64 u64;  // +0x0. Name src: OR PDB
    int i32[2];  // +0x0. Name src: OR PDB
    unsigned int u32[2];  // +0x0. Name src: OR PDB
    short i16[4];  // +0x0. Name src: OR PDB
    unsigned short u16[4];  // +0x0. Name src: OR PDB
    signed char i8[8];  // +0x0. Name src: OR PDB
    unsigned char u8[8];  // +0x0. Name src: OR PDB
};


namespace hkVector4Util
{
#ifndef XENON  /* Xbox 360 bodies: impl/hkAltivecVector4Util.inl */
	// Columns loaded once, then one 3-shuffle multiply-add per point.
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	static HK_FORCE_INLINE void HK_CALL rotatePoints(const hkMatrix3& m, const hkVector4* vectorsIn, int numVectors, hkVector4* vectorsOut)
	{
		hkMatrix3 unaliased = m;
		while (--numVectors >= 0)
		{
			vectorsOut->_setMul3(unaliased, *vectorsIn);
			++vectorsIn;
			++vectorsOut;
		}
	}

	// Transposed columns computed once, then the rotatePoints loop.
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	static HK_FORCE_INLINE void HK_CALL rotateInversePoints(const hkMatrix3& m, const hkVector4* vectorsIn, int numVectors, hkVector4* vectorsOut)
	{
		hkQuadReal c0 = m.getColumn(0).getQuad();
		hkQuadReal c1 = m.getColumn(1).getQuad();
		hkQuadReal c2 = m.getColumn(2).getQuad();
		hkQuadReal c3 = m.getColumn(2).getQuad();
		_MM_TRANSPOSE4_PS(c0, c1, c2, c3);
		for (int i = 0; i < numVectors; ++i)
		{
			const hkQuadReal& v = vectorsIn->getQuad();
			vectorsOut->getQuad() = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, _mm_shuffle_ps(v, v, 0x00)), _mm_mul_ps(c1, _mm_shuffle_ps(v, v, 0x55))),
				_mm_mul_ps(c2, _mm_shuffle_ps(v, v, 0xAA)));
			++vectorsIn;
			++vectorsOut;
		}
	}

#endif
	// Inout ^= (signs & sign bits).
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL mulSigns4(hkVector4& inout, const hkVector4& signs);
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL transformPoints(const hkTransform& t, const hkVector4* vectorsIn, int numVectors, hkVector4* vectorsOut);

#ifndef XENON  /* Xbox 360 bodies: impl/hkAltivecVector4Util.inl */
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	static HK_FORCE_INLINE void HK_CALL transformSpheres(const hkTransform& t, const hkVector4* vectorsIn, int numVectors, hkVector4* vectorsOut)
	{
		hkTransform unaliased = t;
		do
		{
			const hkReal radius = (*vectorsIn)(3);
			vectorsOut->_setTransformedPos(unaliased, *vectorsIn);
			(*vectorsOut)(3) = radius;
			++vectorsOut;
			++vectorsIn;
		}
		while (--numVectors > 0);
	}

	/* three dot products at once: the products are transposed and summed (impl/hkSseVector4Util.inl) */
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	static HK_FORCE_INLINE void HK_CALL dot3_3vs3(const hkVector4& a0, const hkVector4& b0, const hkVector4& a1, const hkVector4& b1, const hkVector4& a2, const hkVector4& b2, hkVector4& dotsOut)
	{
		hkQuadReal c0 = _mm_mul_ps(a0.getQuad(), b0.getQuad());
		hkQuadReal c1 = _mm_mul_ps(a1.getQuad(), b1.getQuad());
		hkQuadReal c2 = _mm_mul_ps(a2.getQuad(), b2.getQuad());
		hkQuadReal c3 = c2;
		_MM_TRANSPOSE4_PS(c0, c1, c2, c3);
		dotsOut.getQuad() = _mm_add_ps(_mm_add_ps(c0, c1), c2);
	}

	// Four dot products of one vector against four.
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	static HK_FORCE_INLINE void HK_CALL dot3_1vs4(const hkVector4& vectorIn, const hkVector4& a0, const hkVector4& a1, const hkVector4& a2, const hkVector4& a3, hkVector4& dotsOut)
	{
		hkQuadReal c0 = _mm_mul_ps(a0.getQuad(), vectorIn.getQuad());
		hkQuadReal c1 = _mm_mul_ps(a1.getQuad(), vectorIn.getQuad());
		hkQuadReal c2 = _mm_mul_ps(a2.getQuad(), vectorIn.getQuad());
		hkQuadReal c3 = _mm_mul_ps(a3.getQuad(), vectorIn.getQuad());
		_MM_TRANSPOSE4_PS(c0, c1, c2, c3);
		dotsOut.getQuad() = _mm_add_ps(_mm_add_ps(c0, c1), c2);
	}

	// A0.b0, a0.b1, a2.b0, a2.b1.
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
	static HK_FORCE_INLINE void HK_CALL dot3_2vs2(const hkVector4& a0, const hkVector4& a2, const hkVector4& b0, const hkVector4& b1, hkVector4& dotsOut)
	{
		hkQuadReal c0 = _mm_mul_ps(a0.getQuad(), b0.getQuad());
		hkQuadReal c1 = _mm_mul_ps(a0.getQuad(), b1.getQuad());
		hkQuadReal c2 = _mm_mul_ps(a2.getQuad(), b0.getQuad());
		hkQuadReal c3 = _mm_mul_ps(a2.getQuad(), b1.getQuad());
		_MM_TRANSPOSE4_PS(c0, c1, c2, c3);
		dotsOut.getQuad() = _mm_add_ps(_mm_add_ps(c0, c1), c2);
	}

#endif
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void HK_CALL convertToUint16(const hkVector4& in, const hkVector4& offset, const hkVector4& scale, hkIntUnion64& out);

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void HK_CALL convertToUint16WithClip(const hkVector4& in, const hkVector4& offset, const hkVector4& scale, const hkVector4& min, const hkVector4& max, hkIntUnion64& out)
	{
		HK_ALIGN16(static const hkReal magic[4]) = { 65536.0f, 65536.0f, 65536.0f, 65536.0f };
		hkVector4 t;
		t.setAdd4(in, offset);
		t.mul4(scale);
		t.setMin4(t, max);
		t.setMax4(t, min);
		t.add4(reinterpret_cast<const hkVector4&>(magic));
		union { hkQuadReal q; hkUint32 i[4]; } u;
		u.q = t.getQuad();
		out.u16[0] = static_cast<hkUint16>(u.i[0] >> 7);
		out.u16[1] = static_cast<hkUint16>(u.i[1] >> 7);
		out.u16[2] = static_cast<hkUint16>(u.i[2] >> 7);
		out.u16[3] = static_cast<hkUint16>(u.i[3] >> 7);
	}

	HK_FORCE_INLINE void HK_CALL calculatePerpendicularVector(const hkVector4& vectorIn, hkVector4& biVectorOut);

	HK_FORCE_INLINE void HK_CALL buildOrthonormal(const hkVector4& dir, hkMatrix3& out);

	hkReal HK_CALL getFloatToInt16FloorCorrection();
}

#ifdef XENON
#include <hkmath/linear/impl/hkAltivecVector4Util.inl>
#else
#include <hkmath/linear/impl/hkSseVector4Util.inl>
#endif
#include <hkmath/linear/hkVector4Util.inl>

#endif

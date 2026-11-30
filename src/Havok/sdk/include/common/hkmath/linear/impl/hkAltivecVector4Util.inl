// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/linear/impl/hkaltivecvector4util.inl).
// Havok 3.1.1 Xbox 360 hkVector4Util bodies. Dots are vmsum3fp128 per pair, merged x/y/z with vmrghw + vsldoi.

namespace hkVector4Util
{
	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void rotatePoints(const hkMatrix3& m, const hkVector4* vectorsIn, int numVectors, hkVector4* vectorsOut)
	{
		const hkQuadReal c0 = m.getColumn(0).getQuad();
		const hkQuadReal c1 = m.getColumn(1).getQuad();
		const hkQuadReal c2 = m.getColumn(2).getQuad();
		for (int i = 0; i < numVectors; ++i)
		{
			const hkQuadReal v = vectorsIn->getQuad();
			const hkQuadReal r0 = __vmulfp(c0, __vspltw(v, 0));
			const hkQuadReal r1 = __vmaddfp(c1, __vspltw(v, 1), r0);
			vectorsOut->getQuad() = __vmaddfp(c2, __vspltw(v, 2), r1);
			++vectorsIn;
			++vectorsOut;
		}
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void rotateInversePoints(const hkMatrix3& m, const hkVector4* vectorsIn, int numVectors, hkVector4* vectorsOut)
	{
		const hkQuadReal c0 = m.getColumn(0).getQuad();
		const hkQuadReal c1 = m.getColumn(1).getQuad();
		const hkQuadReal c2 = m.getColumn(2).getQuad();
		for (int i = 0; i < numVectors; ++i)
		{
			const hkQuadReal v = vectorsIn->getQuad();
			const hkQuadReal xy = __vmrghw(__vmsum3fp(c0, v), __vmsum3fp(c1, v));
			vectorsOut->getQuad() = __vsldoi(xy, __vmsum3fp(c2, v), 8);
			++vectorsIn;
			++vectorsOut;
		}
	}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void mulSigns4(hkVector4& inout, const hkVector4& signs)
	{
		static HK_ALIGN16(const hkUint32 signmask[4]) = { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };
		inout.getQuad() = __vxor(inout.getQuad(), __vand(signs.getQuad(), *(const hkQuadReal*)&signmask));
	}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void transformPoints(const hkTransform& t, const hkVector4* vectorsIn, int numVectors, hkVector4* vectorsOut)
	{
		const hkQuadReal c0 = t.getColumn(0).getQuad();
		const hkQuadReal c1 = t.getColumn(1).getQuad();
		const hkQuadReal c2 = t.getColumn(2).getQuad();
		const hkQuadReal translation = t.getTranslation().getQuad();
		do
		{
			const hkQuadReal v = vectorsIn->getQuad();
			const hkQuadReal r0 = __vmaddfp(c0, __vspltw(v, 0), translation);
			const hkQuadReal r1 = __vmaddfp(c1, __vspltw(v, 1), r0);
			vectorsOut->getQuad() = __vmaddfp(c2, __vspltw(v, 2), r1);
			++vectorsIn;
			++vectorsOut;
		}
		while (--numVectors > 0);
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void transformSpheres(const hkTransform& t, const hkVector4* vectorsIn, int numVectors, hkVector4* vectorsOut)
	{
		const hkQuadReal c0 = t.getColumn(0).getQuad();
		const hkQuadReal c1 = t.getColumn(1).getQuad();
		const hkQuadReal c2 = t.getColumn(2).getQuad();
		const hkQuadReal translation = t.getTranslation().getQuad();
		do
		{
			const hkQuadReal v = vectorsIn->getQuad();
			const hkQuadReal r0 = __vmaddfp(c0, __vspltw(v, 0), translation);
			const hkQuadReal r1 = __vmaddfp(c1, __vspltw(v, 1), r0);
			const hkQuadReal p = __vmaddfp(c2, __vspltw(v, 2), r1);
			vectorsOut->getQuad() = __vrlimi(p, v, 0x1, 0);  /* w (radius) unchanged */
			++vectorsIn;
			++vectorsOut;
		}
		while (--numVectors > 0);
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void dot3_3vs3(const hkVector4& a0, const hkVector4& b0, const hkVector4& a1, const hkVector4& b1, const hkVector4& a2, const hkVector4& b2, hkVector4& dotsOut)
	{
		const hkQuadReal xy = __vmrghw(__vmsum3fp(a0.getQuad(), b0.getQuad()), __vmsum3fp(a1.getQuad(), b1.getQuad()));
		dotsOut.getQuad() = __vsldoi(xy, __vmsum3fp(a2.getQuad(), b2.getQuad()), 8);
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void dot3_1vs4(const hkVector4& vectorIn, const hkVector4& a0, const hkVector4& a1, const hkVector4& a2, const hkVector4& a3, hkVector4& dotsOut)
	{
		const hkQuadReal xy = __vmrghw(__vmsum3fp(a0.getQuad(), vectorIn.getQuad()), __vmsum3fp(a1.getQuad(), vectorIn.getQuad()));
		const hkQuadReal zw = __vmrghw(__vmsum3fp(a2.getQuad(), vectorIn.getQuad()), __vmsum3fp(a3.getQuad(), vectorIn.getQuad()));
		dotsOut.getQuad() = __vsldoi(xy, zw, 8);
	}

	// Name src: TDU PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	static HK_FORCE_INLINE void dot3_2vs2(const hkVector4& a0, const hkVector4& a2, const hkVector4& b0, const hkVector4& b1, hkVector4& dotsOut)
	{
		const hkQuadReal xy = __vmrghw(__vmsum3fp(a0.getQuad(), b0.getQuad()), __vmsum3fp(a0.getQuad(), b1.getQuad()));
		const hkQuadReal zw = __vmrghw(__vmsum3fp(a2.getQuad(), b0.getQuad()), __vmsum3fp(a2.getQuad(), b1.getQuad()));
		dotsOut.getQuad() = __vsldoi(xy, zw, 8);
	}

	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE void convertToUint16(const hkVector4& in, const hkVector4& offset, const hkVector4& scale, hkIntUnion64& out)
	{
		HK_ALIGN16(static const hkReal magic[4]) = { 196608.0f, 196608.0f, 196608.0f, 196608.0f };
		hkVector4 t;
		t.setAdd4(in, offset);
		t.mul4(scale);
		t.add4(reinterpret_cast<const hkVector4&>(magic));
		union { hkQuadReal q; hkUint32 i[4]; } u;
		u.q = t.getQuad();
		out.i16[0] = static_cast<hkInt16>(u.i[0] >> 6);
		out.i16[1] = static_cast<hkInt16>(u.i[1] >> 6);
		out.i16[2] = static_cast<hkInt16>(u.i[2] >> 6);
		out.i16[3] = static_cast<hkInt16>(u.i[3] >> 6);
	}
}

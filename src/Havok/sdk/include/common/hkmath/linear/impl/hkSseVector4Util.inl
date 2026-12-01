// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/impl/hkSseVector4Util.inl).

/* columns and translation loaded once, the output addressed by a byte offset from the input (impl/hkSseVector4Util.inl;
   hkCapsuleTriangleAgent3, hkSphereTriangleAgent). Two separately incremented pointers instead drop 0x900420 97.4% -> 35.9%. */
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkVector4Util::mulSigns4(hkVector4& inout, const hkVector4& signs)
{
	static HK_ALIGN16(const hkUint32 signmask[4]) = { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };
	inout.getQuad() = _mm_xor_ps(inout.getQuad(), _mm_and_ps(signs.getQuad(), *(const hkQuadReal*)&signmask));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkVector4Util::transformPoints(const hkTransform& t, const hkVector4* vectorsIn, int numVectors, hkVector4* vectorsOut)
{
	const hkQuadReal c0 = t.getColumn(0).getQuad();
	const hkQuadReal c1 = t.getColumn(1).getQuad();
	const hkQuadReal c2 = t.getColumn(2).getQuad();
	const hkQuadReal translation = t.getTranslation().getQuad();
	const hkLong outputOffset = (char*)vectorsOut - (const char*)vectorsIn;   // port: was int (wraps on x64)
	do
	{
		const hkQuadReal v = vectorsIn->getQuad();
		const hkQuadReal rx = _mm_mul_ps(c0, _mm_shuffle_ps(v, v, _MM_SHUFFLE(0,0,0,0)));
		const hkQuadReal ry = _mm_mul_ps(c1, _mm_shuffle_ps(v, v, _MM_SHUFFLE(1,1,1,1)));
		const hkQuadReal rz = _mm_mul_ps(c2, _mm_shuffle_ps(v, v, _MM_SHUFFLE(2,2,2,2)));
		hkVector4* const output = (hkVector4*)((char*)vectorsIn + outputOffset);
		output->getQuad() = _mm_add_ps(_mm_add_ps(rx, ry), _mm_add_ps(rz, translation));
		++vectorsIn;
	}
	while (--numVectors > 0);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkVector4Util::convertToUint16(const hkVector4& in, const hkVector4& offset, const hkVector4& scale, hkIntUnion64& out)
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

// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkmath/linear/hkVector4Util.inl).

// 3.1 zeroes the min and w components instead of setZero4 and the game expands it at every call site.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkVector4Util::calculatePerpendicularVector(const hkVector4& vectorIn, hkVector4& biVectorOut)
{
	int min = 0;
	int ok1 = 1;
	int ok2 = 2;
	hkReal a0 = hkMath::fabs(vectorIn(0));
	hkReal a1 = hkMath::fabs(vectorIn(1));
	hkReal a2 = hkMath::fabs(vectorIn(2));
	if (a1 < a0) { ok1 = 0; min = 1; a0 = a1; }
	if (a2 < a0) { ok2 = min; min = 2; }
	biVectorOut(min) = 0.0f;
	biVectorOut(3) = 0.0f;
	biVectorOut(ok1) = vectorIn(ok2);
	biVectorOut(ok2) = -vectorIn(ok1);
}

// Name src: TDU PDB. Body: Havok 5.1 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
HK_FORCE_INLINE void HK_CALL hkVector4Util::buildOrthonormal(const hkVector4& dir, hkMatrix3& out)
{
	out.getColumn(0) = dir;
	calculatePerpendicularVector(dir, out.getColumn(1));
	out.getColumn(1).normalize3();
	out.getColumn(2).setCross(dir, out.getColumn(1));
}

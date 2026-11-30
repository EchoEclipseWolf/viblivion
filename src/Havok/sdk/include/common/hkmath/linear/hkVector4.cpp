// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/linear/hkvector4.h).
#include <hkmath/hkMath.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0088FCC0 XB1.2.1 0x827A8698 PC1.2 0x006E80C0 PC1.1 0x00718AB0 PC1.0 0x00718D20 XB1.0 ?.
void hkVector4::setTransformedPos(const hkTransform& t, const hkVector4& v)
{
	_setTransformedPos(t, v);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0088FD10 XB1.2.1 0x827A86E0 PC1.2 0x006E8110 PC1.1 0x00718B00 PC1.0 0x00718D70 XB1.0 ?.
void hkVector4::setTransformedInversePos(const hkTransform& t, const hkVector4& v)
{
	_setTransformedInversePos(t, v);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088FD90 XB1.2.1 ? PC1.2 0x006E81E0 PC1.1 0x00718BD0 PC1.0 0x00718E40 XB1.0 ?.
void hkVector4::setRotatedInverseDir(const hkRotation& q, const hkVector4& v)
{
	_setRotatedInverseDir(q, v);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0088FE00 XB1.2.1 0x827A8778 PC1.2 0x006E8190 PC1.1 0x00718B80 PC1.0 0x00718DF0 XB1.0 ?.
void hkVector4::setRotatedDir(const hkRotation& q, const hkVector4& v)
{
	_setRotatedDir(q, v);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x0088FC30 XB1.2.1 ? PC1.2 0x006E8030 PC1.1 0x00718A20 PC1.0 0x00718C90 XB1.0 ?.
hkBool hkVector4::isNormalized3(hkReal eps) const
{
	bool ok = true;
	for (int i = 0; i < 3; i++)
	{
		if ((*this)(i) != (*this)(i))
		{
			ok = false;
			break;
		}
	}
	if (ok)
	{
		const hkReal l = lengthSquared3();
		return hkMath::fabs(l - 1.0f) < eps;
	}
	return false;
}

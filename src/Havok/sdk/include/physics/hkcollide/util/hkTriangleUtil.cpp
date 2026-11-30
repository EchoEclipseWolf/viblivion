// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkcollide/hkTriangleUtil.obj).

#include <hkcollide/util/hkTriangleUtil.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00950B10 XB1.2.1 0x8287EAE8 PC1.2 0x007A8EB0 PC1.1 0x008426D0 PC1.0 0x008425B0 XB1.0 ?.
hkBool hkTriangleUtil::isNonDegenerate(const hkVector4& a, const hkVector4& b, const hkVector4& c, hkReal tolerance)
{
	hkVector4 ab; ab.setSub4(a, b);
	hkVector4 ac; ac.setSub4(a, c);
	hkVector4 n0; n0.setCross(ab, ac);
	hkVector4 ba; ba.setSub4(b, a);
	hkVector4 bc; bc.setSub4(b, c);
	hkVector4 n1; n1.setCross(ba, bc);
	if (!(n0.lengthSquared3() < tolerance))
	{
		if (!(n1.lengthSquared3() < tolerance))
		{
			return true;
		}
	}
	return false;
}

// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/linear/hkvector4util.h).

#include <hkmath/linear/hkVector4Util.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0092B470 XB1.2.1 ? PC1.2 0x007837A0 PC1.1 0x0081E3A0 PC1.0 0x0081E330 XB1.0 ?.
hkReal HK_CALL hkVector4Util::getFloatToInt16FloorCorrection()
{
	hkReal l = 10.0f;
	hkReal h = 11.0f;
	hkVector4 one;
	one.setAll(1.0f);
	for (int i = 0; i < 23; i++)
	{
		hkReal m = (l + h) * 0.5f;
		hkVector4 p;
		p.setAll(m);
		hkIntUnion64 out;
		convertToUint16(p, hkVector4::getZero(), one, out);
		if (out.u16[0] < 11)
		{
			l = m;
		}
		else
		{
			h = m;
		}
	}
	return (l + h) * 0.5f - 11.0f;
}

// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/linear/hktransform.h).

#include <hkmath/hkMath.h>
#include <hkmath/linear/hkVector4Util.h>

// GLOBAL PC1.2.1 0x00B2F090 XB1.2.1 0x82A515B0 PC1.2 0x00B24EA0 PC1.1 0x00AE68F0 PC1.0 0x00AD12E0 XB1.0 ?. Name src: OR PDB
HK_ALIGN16( hkReal hkTransformIdentity[] ) = { 1.0f, 0.0f, 0.0f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f,  0.0f, 0.0f, 1.0f, 0.0f,  0.0f, 0.0f, 0.0f, 1.0f };

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1F10 XB1.2.1 0x827BF008 PC1.2 0x0070A350 PC1.1 0x00759700 PC1.0 0x00759700 XB1.0 ?.
void hkTransform::setInverse(const hkTransform& t)
{
	m_rotation.setTranspose(t.m_rotation);
	hkVector4 tr;
	tr.setNeg4(t.m_translation);
	m_translation._setRotatedDir(m_rotation, tr);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1F70 XB1.2.1 0x827BF090 PC1.2 0x0070A3B0 PC1.1 0x00759760 PC1.0 0x00759760 XB1.0 ?.
void hkTransform::setMul(const hkTransform& aTb, const hkTransform& bTc)
{
	const hkRotation r = aTb.m_rotation;
	for (int i = 0; i < 4; ++i)
	{
		getColumn(i)._setRotatedDir(r, bTc.getColumn(i));
	}
	m_translation.add4(aTb.m_translation);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008B1FF0 XB1.2.1 0x827BF0F8 PC1.2 0x0070A430 PC1.1 0x007597E0 PC1.0 0x007597E0 XB1.0 ?.
void hkTransform::setMulInverseMul(const hkTransform& bTa, const hkTransform& bTc)
{
	hkVector4Util::rotateInversePoints(bTa.m_rotation, &bTc.getColumn(0), 3, &getColumn(0));
	hkVector4 h;
	h.setSub4(bTc.m_translation, bTa.m_translation);
	m_translation._setRotatedInverseDir(bTa.m_rotation, h);
}

// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/havok3.1.1/include/common/hkmath/linear/hkswepttransform.h).

#include <hkmath/hkMath.h>
#include <hkmath/linear/hkQuaternion.h>
#include <hkmath/linear/hkSweptTransform.h>

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008E79A0 XB1.2.1 ? PC1.2 0x0073FB70 PC1.1 0x007B3800 PC1.0 0x007B3970 XB1.0 ?.
void hkSweptTransform::initSweptTransform(const hkVector4& position, const hkQuaternion& rotation)
{
	m_centerOfMass0 = position;
	m_centerOfMass1 = position;
	m_centerOfMass0(3) = 0.0f;
	m_centerOfMass1(3) = 0.0f;
	m_rotation0 = rotation;
	m_rotation1 = rotation;
	m_centerOfMassLocal.setZero4();
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x008E79E0 XB1.2.1 ? PC1.2 0x0073FBB0 PC1.1 0x007B3840 PC1.0 0x007B39B0 XB1.0 ?.
void hkSweptTransform::approxTransformAt(hkReal time, hkTransform& transformOut) const
{
	hkReal r = getInterpolationValue(time);
	hkQuaternion q;
	q.m_vec.setInterpolate4(m_rotation0.m_vec, m_rotation1.m_vec, r);
	q.m_vec.mul4(q.m_vec.lengthInverse4());
	transformOut.setRotation(q);
	transformOut.getTranslation().setInterpolate4(m_centerOfMass0, m_centerOfMass1, r);
	hkVector4 centerShift;
	centerShift._setRotatedDir(transformOut.getRotation(), m_centerOfMassLocal);
	transformOut.getTranslation().sub4(centerShift);
}
